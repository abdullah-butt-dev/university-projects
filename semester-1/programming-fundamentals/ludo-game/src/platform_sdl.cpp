// platform_sdl.cpp - SDL2 back-end: implements gfx.h with SDL2.
// This is the back-end compiled to WebAssembly with Emscripten (browser / itch.io).
// It also builds natively, which makes it easy to test. Text is drawn with the
// single-file stb_truetype library, so no extra SDL_ttf library is needed.
#include <SDL.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <emscripten/html5.h>
#endif
#define STB_TRUETYPE_IMPLEMENTATION
#include "../third_party/stb_truetype.h"
#include "gfx.h"
#include "config.h"

static SDL_Window *win;
static SDL_Renderer *ren;
static float scale = 1, offX = 0, offY = 0;       // game coordinates -> window pixels (keeps the aspect ratio)
static bool running = true;
float evX, evY;

// ---------------------------------------------------------------- batched triangles
static SDL_Vertex vb[3000];
static int vn = 0;
static SDL_Texture *curTex = 0;

static void flush()
{
    if (vn > 0) SDL_RenderGeometry(ren, curTex, vb, vn, NULL, 0);
    vn = 0;
}
static void useTex(SDL_Texture *t) { if (t != curTex) { flush(); curTex = t; } }

static void vtx(float x, float y, Color c, float u = 0, float v = 0)
{
    SDL_Vertex &p = vb[vn++];
    p.position.x = x * scale + offX; p.position.y = y * scale + offY;
    p.color.r = COL_R(c); p.color.g = COL_G(c); p.color.b = COL_B(c); p.color.a = COL_A(c);
    p.tex_coord.x = u; p.tex_coord.y = v;
}
static void vtxRaw(float x, float y, Color c, float u, float v)   // position already in window pixels
{
    SDL_Vertex &p = vb[vn++];
    p.position.x = x; p.position.y = y;
    p.color.r = COL_R(c); p.color.g = COL_G(c); p.color.b = COL_B(c); p.color.a = COL_A(c);
    p.tex_coord.x = u; p.tex_coord.y = v;
}
static void tri(float x1, float y1, float x2, float y2, float x3, float y3, Color c)
{
    if (vn > 2990) flush();
    vtx(x1, y1, c); vtx(x2, y2, c); vtx(x3, y3, c);
}

// ---------------------------------------------------------------- window and events
static void freeAtlases();

static void updateScale()
{
    int ow, oh;
    float old = scale;
    SDL_GetRendererOutputSize(ren, &ow, &oh);
    bool wantPortrait = oh > ow;                    // phone held upright: use the portrait layout
    if (wantPortrait != portrait) setLayout(wantPortrait);
    scale = fminf(ow / W, oh / H);
    offX = (ow - W * scale) / 2; offY = (oh - H * scale) / 2;
    if (fabsf(scale - old) > 0.001f) freeAtlases();     // text is re-baked at the new pixel size (stays sharp)
}

static void toGame(int mx, int my, float *gx, float *gy)
{
    int ww, wh, ow, oh;
    SDL_GetWindowSize(win, &ww, &wh);
    SDL_GetRendererOutputSize(ren, &ow, &oh);
    float k = ww > 0 ? (float)ow / ww : 1;
    *gx = (mx * k - offX) / scale; *gy = (my * k - offY) / scale;
}

#ifdef __EMSCRIPTEN__
// In the browser the canvas is drawn at the real screen resolution (CSS size x device pixel ratio),
// so everything stays sharp on phones. Mouse and touch are read straight from the page.
static float webMouseX = 0, webMouseY = 0, webClickX = 0, webClickY = 0;
static bool webClick = false;

static void webToCanvas(double tx, double ty, float *cx, float *cy)
{
    double cw, ch;
    int w, h;
    emscripten_get_element_css_size("#canvas", &cw, &ch);
    emscripten_get_canvas_element_size("#canvas", &w, &h);
    *cx = (float)(tx * (cw > 0 ? w / cw : 1));
    *cy = (float)(ty * (ch > 0 ? h / ch : 1));
}
static EM_BOOL onMouseDown(int, const EmscriptenMouseEvent *e, void *)
{
    if (e->button == 0) { webToCanvas(e->targetX, e->targetY, &webClickX, &webClickY); webMouseX = webClickX; webMouseY = webClickY; webClick = true; }
    return EM_TRUE;
}
static EM_BOOL onMouseMove(int, const EmscriptenMouseEvent *e, void *)
{
    webToCanvas(e->targetX, e->targetY, &webMouseX, &webMouseY);
    return EM_FALSE;
}
static EM_BOOL onTouchStart(int, const EmscriptenTouchEvent *e, void *)
{
    if (e->numTouches > 0)
    {
        webToCanvas(e->touches[0].targetX, e->touches[0].targetY, &webClickX, &webClickY);
        webMouseX = webClickX; webMouseY = webClickY; webClick = true;
    }
    return EM_TRUE;                                  // also stops the browser from scrolling or zooming
}

static void syncCanvasSize()                         // make the canvas as many pixels as the screen shows
{
    double cw, ch;
    emscripten_get_element_css_size("#canvas", &cw, &ch);
    double dpr = emscripten_get_device_pixel_ratio();
    int tw = (int)(cw * dpr + 0.5), th = (int)(ch * dpr + 0.5);
    if (tw < 2 || th < 2) return;
    if (tw > 2600) { th = th * 2600 / tw; tw = 2600; }
    int w, h;
    emscripten_get_canvas_element_size("#canvas", &w, &h);
    if (w != tw || h != th) { SDL_SetWindowSize(win, tw, th); updateScale(); }
}
#endif

// ---- sound: a tiny mixer. Every sound id is one "voice"; playing it again restarts it.
static const short *vData[8];
static int vLen[8], vPos[8];
static SDL_AudioDeviceID audioDev = 0;

static void audioCallback(void *, Uint8 *stream, int len)
{
    short *out = (short *)stream;
    for (int i = 0; i < len / 2; i++)
    {
        int sum = 0;
        for (int v = 0; v < 8; v++) if (vPos[v] < vLen[v]) sum += vData[v][vPos[v]++];
        out[i] = (short)(sum > 32767 ? 32767 : sum < -32768 ? -32768 : sum);
    }
}

static void openAudio()
{
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) return;
    SDL_AudioSpec want, have;
    SDL_zero(want);
    want.freq = 22050; want.format = AUDIO_S16SYS; want.channels = 1; want.samples = 1024; want.callback = audioCallback;
    audioDev = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
    if (audioDev) SDL_PauseAudioDevice(audioDev, 0);
}

void platformLoadSound(int id, const short *samples, int count)
{
    vData[id] = samples; vLen[id] = count; vPos[id] = count;      // idle
}

void platformPlay(int id)
{
    if (!audioDev || !vData[id]) return;
    SDL_LockAudioDevice(audioDev);
    vPos[id] = 0;
    SDL_UnlockAudioDevice(audioDev);
}

static unsigned char *fontData = 0;

bool platformInit(const char *title)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return false;
    openAudio();
#ifdef __EMSCRIPTEN__
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);   // smooth (anti-aliased) edges in the browser
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 4);
#endif
    win = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1050, 700, SDL_WINDOW_RESIZABLE);
    if (!win) return false;
    ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!ren) ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
    if (!ren) return false;
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
    updateScale();
#ifdef __EMSCRIPTEN__
    emscripten_set_mousedown_callback("#canvas", 0, 1, onMouseDown);
    emscripten_set_mousemove_callback("#canvas", 0, 1, onMouseMove);
    emscripten_set_touchstart_callback("#canvas", 0, 1, onTouchStart);
    syncCanvasSize();
#endif

    const char *fonts[] = {"assets/DejaVuSans.ttf", "../assets/DejaVuSans.ttf", "DejaVuSans.ttf",
                           "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", "C:/Windows/Fonts/arial.ttf",
                           "/System/Library/Fonts/Supplemental/Arial.ttf"};
    for (int i = 0; i < 6 && !fontData; i++)
    {
        FILE *f = fopen(fonts[i], "rb");
        if (!f) continue;
        fseek(f, 0, SEEK_END); long len = ftell(f); fseek(f, 0, SEEK_SET);
        fontData = (unsigned char *)malloc(len);
        if (fread(fontData, 1, len, f) != (size_t)len) { free(fontData); fontData = 0; }
        fclose(f);
    }
    if (!fontData) fprintf(stderr, "ERROR: no font found. Put DejaVuSans.ttf in the assets folder.\n");
    return true;
}

void platformQuit()
{
#ifdef __EMSCRIPTEN__
    emscripten_run_script("location.reload()");      // in the browser "exit" simply restarts the game
#else
    running = false;
#endif
}

void platformRun(void (*frame)())
{
#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop(frame, 0, 1);
#else
    while (running) frame();
    SDL_Quit();
#endif
}

double platformTime() { return SDL_GetTicks() / 1000.0; }

void platformMouse(float *x, float *y)
{
#ifdef __EMSCRIPTEN__
    *x = (webMouseX - offX) / scale; *y = (webMouseY - offY) / scale;
#else
    int mx, my;
    SDL_GetMouseState(&mx, &my);
    toGame(mx, my, x, y);
#endif
}

int platformPollEvent()
{
#ifdef __EMSCRIPTEN__
    syncCanvasSize();
    if (webClick) { webClick = false; evX = (webClickX - offX) / scale; evY = (webClickY - offY) / scale; return EV_CLICK; }
#endif
    SDL_Event e;
    while (SDL_PollEvent(&e))
    {
        if (e.type == SDL_QUIT) return EV_QUIT;
        if (e.type == SDL_WINDOWEVENT && (e.window.event == SDL_WINDOWEVENT_SIZE_CHANGED || e.window.event == SDL_WINDOWEVENT_RESIZED)) updateScale();
        if (e.type == SDL_KEYDOWN && !e.key.repeat)
        {
            if (e.key.keysym.sym == SDLK_ESCAPE) return EV_ESCAPE;
            if (e.key.keysym.sym == SDLK_SPACE) return EV_SPACE;
        }
#ifndef __EMSCRIPTEN__
        if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT)
        {
            toGame(e.button.x, e.button.y, &evX, &evY);
            return EV_CLICK;
        }
#endif
    }
    return EV_NONE;
}

// ---------------------------------------------------------------- drawing
void gfxClear(Color c)
{
    SDL_SetRenderDrawColor(ren, COL_R(c), COL_G(c), COL_B(c), 255);
    SDL_RenderClear(ren);
}

void gfxPresent()
{
    flush();
    SDL_RenderPresent(ren);
}

void gfxGradient(Color top, Color bottom)
{
    useTex(0);
    if (vn > 2990) flush();
    vtx(0, 0, top); vtx(W, 0, top); vtx(W, H, bottom);
    vtx(0, 0, top); vtx(W, H, bottom); vtx(0, H, bottom);
}

void gfxPolygon(const float *xy, int n, Color fill, Color line, float lw)
{
    useTex(0);
    float cx = 0, cy = 0;
    for (int i = 0; i < n; i++) { cx += xy[i * 2]; cy += xy[i * 2 + 1]; }
    cx /= n; cy /= n;
    if (COL_A(fill))
        for (int i = 0; i < n; i++)
        {
            int j = (i + 1) % n;
            tri(cx, cy, xy[i * 2], xy[i * 2 + 1], xy[j * 2], xy[j * 2 + 1], fill);
        }
    if (COL_A(line) && lw != 0)                      // outline: points pushed along the corner normals
    {
        float qx[64], qy[64];
        for (int i = 0; i < n; i++)
        {
            int a = (i + n - 1) % n, b = (i + 1) % n;
            float n1x = 0, n1y = 0, n2x = 0, n2y = 0;
            float ex = xy[i * 2] - xy[a * 2], ey = xy[i * 2 + 1] - xy[a * 2 + 1], l = std::sqrt(ex * ex + ey * ey);
            if (l > 1e-6f) { n1x = ey / l; n1y = -ex / l; }
            if (n1x * ((xy[i * 2] + xy[a * 2]) / 2 - cx) + n1y * ((xy[i * 2 + 1] + xy[a * 2 + 1]) / 2 - cy) < 0) { n1x = -n1x; n1y = -n1y; }
            ex = xy[b * 2] - xy[i * 2]; ey = xy[b * 2 + 1] - xy[i * 2 + 1]; l = std::sqrt(ex * ex + ey * ey);
            if (l > 1e-6f) { n2x = ey / l; n2y = -ex / l; }
            if (n2x * ((xy[i * 2] + xy[b * 2]) / 2 - cx) + n2y * ((xy[i * 2 + 1] + xy[b * 2 + 1]) / 2 - cy) < 0) { n2x = -n2x; n2y = -n2y; }
            float f = 1 + n1x * n2x + n1y * n2y;
            if (f < 0.2f) f = 0.2f;
            qx[i] = xy[i * 2] + (n1x + n2x) / f * lw;
            qy[i] = xy[i * 2 + 1] + (n1y + n2y) / f * lw;
        }
        for (int i = 0; i < n; i++)
        {
            int j = (i + 1) % n;
            tri(xy[i * 2], xy[i * 2 + 1], xy[j * 2], xy[j * 2 + 1], qx[j], qy[j], line);
            tri(xy[i * 2], xy[i * 2 + 1], qx[j], qy[j], qx[i], qy[i], line);
        }
    }
}

void gfxCircle(float cx, float cy, float r, Color fill, Color line, float lw)
{
    useTex(0);
    int seg = (int)fmaxf(20, fminf(120, (r + (lw > 0 ? lw : 0)) * scale * 0.9f));
    if (COL_A(fill))
        for (int i = 0; i < seg; i++)
        {
            float a = 2 * PI * i / seg, b = 2 * PI * (i + 1) / seg;
            tri(cx, cy, cx + r * cosf(a), cy + r * sinf(a), cx + r * cosf(b), cy + r * sinf(b), fill);
        }
    if (COL_A(line) && lw != 0)                      // ring between r and r + lw (negative = inside)
    {
        float r2 = r + lw;
        for (int i = 0; i < seg; i++)
        {
            float a = 2 * PI * i / seg, b = 2 * PI * (i + 1) / seg;
            float x1 = cx + r * cosf(a), y1 = cy + r * sinf(a), x2 = cx + r * cosf(b), y2 = cy + r * sinf(b);
            float x3 = cx + r2 * cosf(b), y3 = cy + r2 * sinf(b), x4 = cx + r2 * cosf(a), y4 = cy + r2 * sinf(a);
            tri(x1, y1, x2, y2, x3, y3, line);
            tri(x1, y1, x3, y3, x4, y4, line);
        }
    }
}

// ---- text: one glyph atlas per pixel size, baked on first use with stb_truetype.
// Glyphs are baked at the real on-screen pixel size, so text stays sharp on phones.
static stbtt_bakedchar cdata[161][96];
static SDL_Texture *atlas[161];
static int atlasW[161];

static void freeAtlases()
{
    for (int i = 0; i < 161; i++)
        if (atlas[i]) { SDL_DestroyTexture(atlas[i]); atlas[i] = 0; }
}

static bool ensureAtlas(int size)
{
    if (atlas[size]) return true;
    for (int aw = 256; aw <= 2048; aw *= 2)
    {
        unsigned char *bmp = (unsigned char *)malloc(aw * aw);
        // 1.164 = (ascent + descent) / em of the font, so that "size" means the em size like in SFML
        int r = stbtt_BakeFontBitmap(fontData, 0, size * 1.164f, bmp, aw, aw, 32, 96, cdata[size]);
        if (r > 0)
        {
            unsigned int *px = (unsigned int *)malloc(aw * aw * 4);
            for (int i = 0; i < aw * aw; i++) px[i] = 0x00FFFFFFu | ((unsigned int)bmp[i] << 24);
            atlas[size] = SDL_CreateTexture(ren, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC, aw, aw);
            SDL_UpdateTexture(atlas[size], NULL, px, aw * 4);
            SDL_SetTextureBlendMode(atlas[size], SDL_BLENDMODE_BLEND);
            atlasW[size] = aw;
            free(px); free(bmp);
            return true;
        }
        free(bmp);
    }
    return false;
}

void gfxText(const char *s, float x, float y, int size, Color c, int align, bool bold)
{
    if (!fontData || !*s) return;
    int P = (int)(size * scale + 0.5f);                 // glyph size in real screen pixels
    float f = 1;                                        // only very large text is scaled up from the biggest atlas
    if (P < 6) P = 6;
    if (P > 160) { f = P / 160.0f; P = 160; }
    if (!ensureAtlas(P)) return;

    float w = 0;
    for (const char *t = s; *t; t++)
        if ((unsigned char)*t >= 32 && (unsigned char)*t < 128) w += cdata[P][(unsigned char)*t - 32].xadvance;
    w *= f;
    float sx = x * scale + offX;
    float left = align == 0 ? sx : align == 2 ? sx - w : sx - w / 2;
    float base = (align == 3 ? y + 0.365f * size : y + size) * scale + offY;   // baseline (matches the SFML look)
    float bo = bold ? (size * 0.03f + 0.4f) * scale : 0;                         // bold = draw twice, slightly shifted

    useTex(atlas[P]);
    for (int pass = 0; pass < (bold ? 2 : 1); pass++)
    {
        float xp = 0, yp = 0;
        for (const char *t = s; *t; t++)
        {
            int ch = (unsigned char)*t;
            if (ch < 32 || ch >= 128) continue;
            stbtt_aligned_quad q;
            stbtt_GetBakedQuad(cdata[P], atlasW[P], atlasW[P], ch - 32, &xp, &yp, &q, 1);
            if (vn > 2990) flush();
            float x0 = left + pass * bo + q.x0 * f, x1 = left + pass * bo + q.x1 * f, y0 = base + q.y0 * f, y1 = base + q.y1 * f;
            vtxRaw(x0, y0, c, q.s0, q.t0); vtxRaw(x1, y0, c, q.s1, q.t0); vtxRaw(x1, y1, c, q.s1, q.t1);
            vtxRaw(x0, y0, c, q.s0, q.t0); vtxRaw(x1, y1, c, q.s1, q.t1); vtxRaw(x0, y1, c, q.s0, q.t1);
        }
    }
}
