#ifndef APP_H_
#define APP_H_

#include <stdint.h>
#include <stdbool.h>

#if defined(__linux__)
#include <X11/Xlib.h>
#elif defined(_WIN32)
#include <windows.h>
#endif

#include "colour.h"

typedef struct {
    uint32_t width;
    uint32_t height;
    char* title;
    colour_t background_colour;
#if defined(__linux__)
    Display* display;
    Window window;
    GC gc;
#elif defined(_WIN32)
    HWND hwnd;
    HDC hdc;
#endif
} app_t;

bool app_init( app_t* app );
extern void app_draw( app_t* app );
void app_update( app_t* app );
bool app_handle_events( app_t* app );
void app_free( app_t* app );

/* Drawing functions */
void draw_background(app_t* app);
void draw_line(app_t* app, float x1, float y1, float x2, float y2, colour_t colour);
void draw_rectangle(app_t* app, float x, float y, float width, float height, colour_t colour);
void draw_filled_rectangle(app_t* app, float x, float y, float width, float height, colour_t colour);
void draw_circle(app_t* app, float x, float y, float radius, colour_t colour);
void draw_filled_circle(app_t* app, float x, float y, float radius, colour_t colour);

#endif /* APP_H_ */