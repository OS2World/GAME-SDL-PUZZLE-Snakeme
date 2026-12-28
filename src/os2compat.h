/*
 * os2compat.h -- SDL 1.2 style calls used by SnakeMe, on SDL3 (ArcaOS/OS2)
 *
 * Force-included via -include src/os2compat.h in Makefile.os2.
 */
#ifndef OS2COMPAT_H
#define OS2COMPAT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <SDL3/SDL.h>
#include "sdl3_mixer_compat.h"

/* Global window and 640x480 logical back-buffer -- defined in src/SnakeMe.cpp */
extern SDL_Window  *snakeme_window;
extern SDL_Surface *snakeme_logical;
extern void snakeme_update_window(void);

/* SDL 1.2 surface flags */
#define SDL_SWSURFACE   0
#define SDL_HWSURFACE   0
#define SDL_ANYFORMAT   0
#define SDL_SRCCOLORKEY 1
#define SDL_SRCALPHA    0x00010000

#define SDL_UpdateRect(s, x, y, w, h)  snakeme_update_window()

#define SDL_DEFAULT_REPEAT_DELAY    500
#define SDL_DEFAULT_REPEAT_INTERVAL 30
#define SDL_EnableUNICODE(x)        ((void)0)
#define SDL_EnableKeyRepeat(a, b)   ((void)0)
#define SDL_SetTimer(interval, cb)  ((void)0)

typedef SDL_Keycode SDLKey;

#undef SDL_INIT_TIMER
#define SDL_INIT_TIMER 0
#define SDL_NumJoysticks snakeme_NumJoysticks
static inline int snakeme_NumJoysticks(void)
{
    int n = 0;
    SDL_free(SDL_GetJoysticks(&n));
    return n;
}

static inline SDL_Joystick *snakeme_OpenJoystick(int index)
{
    int n = 0;
    SDL_JoystickID *ids = SDL_GetJoysticks(&n);
    SDL_Joystick *joy = (ids && index < n) ? SDL_OpenJoystick(ids[index]) : NULL;
    SDL_free(ids);
    return joy;
}

/* The bitmap font only covers printable ASCII */
static inline char *SDL_GetKeyName_compat(SDL_Keycode key)
{
    static char buf[64];
    const char *name = SDL_GetKeyName(key);
    int j = 0;
    for (int i = 0; name[i] && j < 62; i++) {
        unsigned char c = (unsigned char)name[i];
        if (c >= 32 && c < 127) buf[j++] = (char)c;
    }
    if (j == 0) { buf[0] = '?'; buf[1] = '\0'; }
    else buf[j] = '\0';
    return buf;
}
#define SDL_GetKeyName SDL_GetKeyName_compat

/* Pixel mapping from a surface's format value */
inline Uint32 SDL_MapRGB(SDL_PixelFormat format, Uint8 r, Uint8 g, Uint8 b)
{
    return SDL_MapRGB(SDL_GetPixelFormatDetails(format), NULL, r, g, b);
}

inline void SDL_GetRGB(Uint32 pixel, SDL_PixelFormat format, Uint8 *r, Uint8 *g, Uint8 *b)
{
    SDL_GetRGB(pixel, SDL_GetPixelFormatDetails(format), NULL, r, g, b);
}

static inline SDL_Surface *snakeme_CreateRGBSurface(Uint32 flags, int w, int h, int depth,
                                                    Uint32 rm, Uint32 gm, Uint32 bm, Uint32 am)
{
    SDL_PixelFormat format;
    (void)flags;
    if (!rm && !gm && !bm && !am && depth == 32)
        format = SDL_PIXELFORMAT_XRGB8888;
    else if (!rm && !gm && !bm && !am && depth == 16)
        format = SDL_PIXELFORMAT_RGB565;
    else
        format = SDL_GetPixelFormatForMasks(depth, rm, gm, bm, am);
    return SDL_CreateSurface(w, h, format);
}

static inline bool SDL_SetAlpha(SDL_Surface *surface, Uint32 flag, Uint8 alpha)
{
    if (flag) {
        SDL_SetSurfaceBlendMode(surface, SDL_BLENDMODE_BLEND);
        return SDL_SetSurfaceAlphaMod(surface, alpha);
    }
    return SDL_SetSurfaceBlendMode(surface, SDL_BLENDMODE_NONE);
}

/* The game works in 640x480, stretched to the window keeping its shape */
static inline SDL_Rect snakeme_view(int w, int h)
{
    SDL_Rect r;
    r.w = w;
    r.h = w * 480 / 640;
    if (r.h > h) {
        r.h = h;
        r.w = h * 640 / 480;
    }
    r.x = (w - r.w) / 2;
    r.y = (h - r.h) / 2;
    return r;
}

static inline SDL_Rect snakeme_window_view(void)
{
    int w = 960, h = 720;
    SDL_GetWindowSize(snakeme_window, &w, &h);
    return snakeme_view(w, h);
}

#define SNAKEME_TO_LOGICAL_X(v) ((int)(((v) - snakeme_window_view().x) * 640 / snakeme_window_view().w))
#define SNAKEME_TO_LOGICAL_Y(v) ((int)(((v) - snakeme_window_view().y) * 480 / snakeme_window_view().h))

static inline Uint32 snakeme_GetMouseState(int *x, int *y)
{
    float fx, fy;
    Uint32 state = SDL_GetMouseState(&fx, &fy);
    if (x) *x = SNAKEME_TO_LOGICAL_X(fx);
    if (y) *y = SNAKEME_TO_LOGICAL_Y(fy);
    return state;
}

static inline void snakeme_scale_mouse_event(SDL_Event *ev)
{
    if (!ev) return;
    switch (ev->type) {
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    case SDL_EVENT_MOUSE_BUTTON_UP:
        ev->button.x = (float)SNAKEME_TO_LOGICAL_X(ev->button.x);
        ev->button.y = (float)SNAKEME_TO_LOGICAL_Y(ev->button.y);
        break;
    case SDL_EVENT_MOUSE_MOTION:
        ev->motion.x    = (float)SNAKEME_TO_LOGICAL_X(ev->motion.x);
        ev->motion.y    = (float)SNAKEME_TO_LOGICAL_Y(ev->motion.y);
        ev->motion.xrel = (float)SNAKEME_TO_LOGICAL_X(ev->motion.xrel);
        ev->motion.yrel = (float)SNAKEME_TO_LOGICAL_Y(ev->motion.yrel);
        break;
    default:
        break;
    }
}

/* Alt+Enter toggles full screen; the game never sees the key */
static inline bool snakeme_alt_enter(const SDL_Event *ev)
{
    if (!ev || ev->type != SDL_EVENT_KEY_DOWN || !(ev->key.mod & SDL_KMOD_ALT) ||
        (ev->key.key != SDLK_RETURN && ev->key.key != SDLK_KP_ENTER))
        return false;
    if (!ev->key.repeat) {
        SDL_SetWindowFullscreen(snakeme_window,
            !(SDL_GetWindowFlags(snakeme_window) & SDL_WINDOW_FULLSCREEN));
        SDL_SyncWindow(snakeme_window);
        snakeme_update_window();
    }
    return true;
}

static inline bool snakeme_WaitEvent(SDL_Event *ev)
{
    bool ret;
    do {
        ret = SDL_WaitEvent(ev);
    } while (ret && snakeme_alt_enter(ev));
    if (ret) snakeme_scale_mouse_event(ev);
    return ret;
}

static inline bool snakeme_PollEvent(SDL_Event *ev)
{
    bool ret;
    do {
        ret = SDL_PollEvent(ev);
    } while (ret && snakeme_alt_enter(ev));
    if (ret) snakeme_scale_mouse_event(ev);
    return ret;
}

/* #defines come after the inline bodies so those call the real SDL functions */
#define SDL_GetMouseState  snakeme_GetMouseState
#define SDL_WaitEvent      snakeme_WaitEvent
#define SDL_PollEvent      snakeme_PollEvent

#endif /* OS2COMPAT_H */
