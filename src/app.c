#if defined(__linux__)
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#elif defined(_WIN32)
#include <windows.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "app.h"

bool app_init(app_t* app)
{
#if defined(__linux__)
    int screen;
    Window root;
    XSetWindowAttributes attributes;

    // Open connection to X server
    app->display = XOpenDisplay(NULL);
    if (app->display == NULL) {
        fprintf(stderr, "Cannot open display\n");
        return false;
    }

    // Get the default screen
    screen = DefaultScreen(app->display);
    root = RootWindow(app->display, screen);

    // Set window attributes
    attributes.background_pixel = WhitePixel(app->display, screen);
    attributes.border_pixel = BlackPixel(app->display, screen);

    // Create the window
    app->window = XCreateWindow(app->display, root,
                                100, 100,      // x, y position
                                app->width, app->height,  // width, height
                                2,             // border width
                                DefaultDepth(app->display, screen),
                                InputOutput,
                                DefaultVisual(app->display, screen),
                                CWBackPixel | CWBorderPixel,
                                &attributes);

    // Set window properties
    XStoreName(app->display, app->window, app->title);

    // Select events
    XSelectInput(app->display, app->window, ExposureMask | KeyPressMask | ButtonPressMask);

    // Map (display) the window
    XMapWindow(app->display, app->window);

    // Create graphics context
    app->gc = XCreateGC(app->display, app->window, 0, NULL);
    XSetForeground(app->display, app->gc, BlackPixel(app->display, screen));

    return true;
#elif defined(_WIN32)
    // Windows implementation placeholder
    return false;
#endif
}

bool app_handle_events(app_t* app)
{
#if defined(__linux__)
    XEvent event;

    while (XPending(app->display) > 0) {
        XNextEvent(app->display, &event);
        
        switch (event.type) {
            case KeyPress:
                return false;  // Exit on key press
            case ButtonPress:
                // Handle mouse button press
                break;
            case Expose:
                // Handle window expose (redraw)
                break;
            default:
                break;
        }
    }

    return true;
#elif defined(_WIN32)
    // Windows implementation placeholder
    return true;
#endif
}

void app_update(app_t* app)
{
    // Clear the window with the background color
#if defined(__linux__)
    XFlush(app->display);
#endif
}

void app_free(app_t* app)
{
#if defined(__linux__)
    if (app->display != NULL) {
        if (app->gc != NULL) {
            XFreeGC(app->display, app->gc);
        }
        XDestroyWindow(app->display, app->window);
        XCloseDisplay(app->display);
    }
#elif defined(_WIN32)
    // Windows cleanup placeholder
#endif
}

/* Drawing functions */
void draw_background(app_t* app)
{
#if defined(__linux__)
    XSetForeground(app->display, app->gc, app->background_colour);
    XFillRectangle(app->display, app->window, app->gc, 0, 0, app->width, app->height);
#endif
}

void draw_line(app_t* app, float x1, float y1, float x2, float y2, colour_t color)
{
#if defined(__linux__)
    XSetForeground(app->display, app->gc, color);
    XDrawLine(app->display, app->window, app->gc, (int)x1, (int)y1, (int)x2, (int)y2);
#elif defined(_WIN32)
    // Windows implementation
#endif
}

void draw_rectangle(app_t* app, float x, float y, float width, float height, colour_t color)
{
#if defined(__linux__)
    XSetForeground(app->display, app->gc, color);
    XDrawRectangle(app->display, app->window, app->gc, (int)x, (int)y, (unsigned int)width, (unsigned int)height);
#elif defined(_WIN32)
    // Windows implementation
#endif
}

void draw_filled_rectangle(app_t* app, float x, float y, float width, float height, colour_t color)
{
#if defined(__linux__)
    XSetForeground(app->display, app->gc, color);
    XFillRectangle(app->display, app->window, app->gc, (int)x, (int)y, (unsigned int)width, (unsigned int)height);
#elif defined(_WIN32)
    // Windows implementation
#endif
}

void draw_circle(app_t* app, float x, float y, float radius, colour_t color)
{
#if defined(__linux__)
    XSetForeground(app->display, app->gc, color);
    XDrawArc(app->display, app->window, app->gc, (int)(x - radius), (int)(y - radius), 
             (unsigned int)(radius * 2), (unsigned int)(radius * 2), 0, 360 * 64);
#elif defined(_WIN32)
    // Windows implementation
#endif
}

void draw_filled_circle(app_t* app, float x, float y, float radius, colour_t color)
{
#if defined(__linux__)
    XSetForeground(app->display, app->gc, color);
    XFillArc(app->display, app->window, app->gc, (int)(x - radius), (int)(y - radius),
             (unsigned int)(radius * 2), (unsigned int)(radius * 2), 0, 360 * 64);
#elif defined(_WIN32)
    // Windows implementation
#endif
}