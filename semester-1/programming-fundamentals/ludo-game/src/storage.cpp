// storage.cpp - small persistent storage used for the save game and settings.
// Desktop: a text file in the current folder.  Browser (WebAssembly): localStorage.
#include <cstdio>
#include <cstring>
#include "gfx.h"
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#ifdef __EMSCRIPTEN__
void platformStore(const char *key, const char *text)      // text only contains digits, spaces and letters
{
    char js[700];
    snprintf(js, sizeof(js), "try{localStorage.setItem('ludo_%s','%s');}catch(e){}", key, text);
    emscripten_run_script(js);
}

bool platformLoad(const char *key, char *buf, int cap)
{
    char js[100];
    snprintf(js, sizeof(js), "(function(){try{return localStorage.getItem('ludo_%s')||'';}catch(e){return '';}})()", key);
    const char *r = emscripten_run_script_string(js);
    if (!r || !*r) return false;
    snprintf(buf, cap, "%s", r);
    return true;
}
#else
void platformStore(const char *key, const char *text)
{
    char name[64];
    snprintf(name, sizeof(name), "ludo_%s.txt", key);
    FILE *f = fopen(name, "w");
    if (f) { fputs(text, f); fclose(f); }
}

bool platformLoad(const char *key, char *buf, int cap)
{
    char name[64];
    snprintf(name, sizeof(name), "ludo_%s.txt", key);
    FILE *f = fopen(name, "r");
    if (!f) return false;
    size_t n = fread(buf, 1, cap - 1, f);
    fclose(f);
    buf[n] = 0;
    return n > 0;
}
#endif
