// platform_sfml.cpp - desktop back-end: implements gfx.h with the SFML library.
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "gfx.h"
#include "config.h"

static sf::RenderWindow window;
static sf::View view;
static sf::Font font;
static sf::Clock clk;
static sf::SoundBuffer sndBuf[8];
static sf::Sound snd[8];
float evX, evY;

static sf::Color sfc(Color c) { return sf::Color(COL_R(c), COL_G(c), COL_B(c), COL_A(c)); }

// Keep the 1050x700 picture undistorted when the window is resized (black bars instead of stretching).
static void applyView()
{
    sf::Vector2u s = window.getSize();
    if (s.x == 0 || s.y == 0) return;
    bool wantPortrait = s.y > s.x;                  // phone held upright: use the portrait layout
    if (wantPortrait != portrait) setLayout(wantPortrait);
    float winRatio = (float)s.x / s.y, ratio = W / H, sx = 1, sy = 1;
    if (winRatio > ratio) sx = ratio / winRatio; else sy = winRatio / ratio;
    view.setSize(W, H);
    view.setCenter(W / 2, H / 2);
    view.setViewport(sf::FloatRect((1 - sx) / 2, (1 - sy) / 2, sx, sy));
    window.setView(view);
}

bool platformInit(const char *title)
{
    window.create(sf::VideoMode(1050, 700), title);
    window.setFramerateLimit(60);
    applyView();
    const char *fonts[] = {"assets/DejaVuSans.ttf", "../assets/DejaVuSans.ttf", "DejaVuSans.ttf",
                           "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", "C:/Windows/Fonts/arial.ttf",
                           "/System/Library/Fonts/Supplemental/Arial.ttf"};
    for (int i = 0; i < 6; i++) if (font.loadFromFile(fonts[i])) break;
    return true;
}

void platformLoadSound(int id, const short *samples, int count)
{
    if (sndBuf[id].loadFromSamples(samples, count, 1, 22050)) snd[id].setBuffer(sndBuf[id]);
}
void platformPlay(int id) { snd[id].play(); }

void platformRun(void (*frame)()) { while (window.isOpen()) frame(); }
void platformQuit() { window.close(); }
double platformTime() { return clk.getElapsedTime().asSeconds(); }

void platformMouse(float *x, float *y)
{
    sf::Vector2f m = window.mapPixelToCoords(sf::Mouse::getPosition(window), view);
    *x = m.x; *y = m.y;
}

int platformPollEvent()
{
    sf::Event e;
    while (window.pollEvent(e))
    {
        if (e.type == sf::Event::Closed) return EV_QUIT;
        if (e.type == sf::Event::Resized) { applyView(); continue; }
        if (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::Escape) return EV_ESCAPE;
        if (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::Space) return EV_SPACE;
        if (e.type == sf::Event::MouseButtonPressed && e.mouseButton.button == sf::Mouse::Left)
        {
            sf::Vector2f m = window.mapPixelToCoords(sf::Vector2i(e.mouseButton.x, e.mouseButton.y), view);
            evX = m.x; evY = m.y;
            return EV_CLICK;
        }
    }
    return EV_NONE;
}

void gfxClear(Color c) { window.clear(sfc(c)); }
void gfxPresent() { window.display(); }

void gfxGradient(Color top, Color bottom)
{
    sf::VertexArray v(sf::Quads, 4);
    v[0] = sf::Vertex(sf::Vector2f(0, 0), sfc(top));    v[1] = sf::Vertex(sf::Vector2f(W, 0), sfc(top));
    v[2] = sf::Vertex(sf::Vector2f(W, H), sfc(bottom)); v[3] = sf::Vertex(sf::Vector2f(0, H), sfc(bottom));
    window.draw(v);
}

void gfxPolygon(const float *xy, int n, Color fill, Color line, float lineWidth)
{
    sf::ConvexShape s(n);
    for (int i = 0; i < n; i++) s.setPoint(i, sf::Vector2f(xy[i * 2], xy[i * 2 + 1]));
    s.setFillColor(sfc(fill)); s.setOutlineColor(sfc(line)); s.setOutlineThickness(lineWidth);
    window.draw(s);
}

void gfxCircle(float cx, float cy, float r, Color fill, Color line, float lineWidth)
{
    sf::CircleShape s(r);
    s.setOrigin(r, r); s.setPosition(cx, cy);
    s.setFillColor(sfc(fill)); s.setOutlineColor(sfc(line)); s.setOutlineThickness(lineWidth);
    window.draw(s);
}

void gfxText(const char *str, float x, float y, int size, Color c, int align, bool bold)
{
    sf::Text t(str, font, size);
    sf::FloatRect b = t.getLocalBounds();
    t.setOrigin(align == 0 ? b.left : align == 2 ? b.left + b.width : b.left + b.width / 2, align == 3 ? b.top + b.height / 2 : 0);
    t.setPosition(x, y); t.setFillColor(sfc(c));
    if (bold) t.setStyle(sf::Text::Bold);
    window.draw(t);
}
