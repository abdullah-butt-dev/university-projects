#include <cmath>
#include <cstdlib>
#include "config.h"
#include "state.h"
#include "savegame.h"
#include "sound.h"

const int RATE = 22050;                            // samples per second

// Adds a decaying tone to a sound buffer. wave 0 = smooth, 1 = buzzy.
static void tone(short *buf, int len, float startSec, float sec, float f0, float f1, float vol, int wave)
{
    int s = (int)(startSec * RATE), n = (int)(sec * RATE);
    float phase = 0;
    for (int i = 0; i < n && s + i < len; i++)
    {
        float k = (float)i / n, f = f0 + (f1 - f0) * k;
        float env = std::pow(1 - k, 1.5f) * (i < 80 ? i / 80.0f : 1.0f);
        phase += 2 * PI * f / RATE;
        float v = std::sin(phase);
        if (wave == 1) v = 0.5f * v + 0.5f * (v > 0 ? 1.0f : -1.0f);
        int mixed = buf[s + i] + (int)(vol * env * v * 32000);
        buf[s + i] = (short)(mixed > 32767 ? 32767 : mixed < -32768 ? -32768 : mixed);
    }
}

// Adds a short burst of noise (the rattle of the dice).
static void noise(short *buf, int len, float startSec, float sec, float vol)
{
    int s = (int)(startSec * RATE), n = (int)(sec * RATE);
    for (int i = 0; i < n && s + i < len; i++)
    {
        float env = std::pow(1 - (float)i / n, 2.0f);
        int mixed = buf[s + i] + (int)(vol * env * ((rand() % 2001) - 1000) * 32.0f);
        buf[s + i] = (short)(mixed > 32767 ? 32767 : mixed < -32768 ? -32768 : mixed);
    }
}

static short *make(int id, float sec)
{
    int len = (int)(sec * RATE);
    short *buf = (short *)calloc(len, sizeof(short));
    if (id == SND_CLICK) tone(buf, len, 0, 0.05f, 1000, 800, 0.4f, 0);
    if (id == SND_ROLL)
        for (int k = 0; k < 6; k++) { noise(buf, len, k * 0.055f, 0.035f, 0.6f); tone(buf, len, k * 0.055f, 0.04f, 190 + k * 12, 150, 0.35f, 0); }
    if (id == SND_MOVE) tone(buf, len, 0, 0.1f, 520, 780, 0.5f, 0);
    if (id == SND_CAPTURE) { tone(buf, len, 0, 0.28f, 700, 160, 0.5f, 1); noise(buf, len, 0, 0.08f, 0.4f); }
    if (id == SND_HOME) { tone(buf, len, 0, 0.14f, 523, 523, 0.45f, 0); tone(buf, len, 0.1f, 0.14f, 659, 659, 0.45f, 0); tone(buf, len, 0.2f, 0.25f, 784, 784, 0.45f, 0); }
    if (id == SND_WIN)
    {
        float n[4] = {523, 659, 784, 1047};
        for (int i = 0; i < 4; i++) tone(buf, len, i * 0.16f, i == 3 ? 0.55f : 0.2f, n[i], n[i], 0.5f, 0);
    }
    platformLoadSound(id, buf, len);               // the buffer stays allocated while the game runs
    return buf;
}

void initSound()
{
    const float secs[SND_COUNT] = {0.06f, 0.36f, 0.12f, 0.3f, 0.5f, 0.8f};
    for (int i = 0; i < SND_COUNT; i++) make(i, secs[i]);
}

void playSound(int id) { if (soundOn) platformPlay(id); }

void toggleSound()
{
    soundOn = !soundOn;
    saveSettings();
    playSound(SND_CLICK);
}
