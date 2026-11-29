// Author - Pranava Kumar
#ifndef WINDOW_H
#define WINDOW_H

#include "pgm.h"

#include <SDL.h>

// the window and the texture we draw the image into
struct window{
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    int width;   // size of the image, not the window
    int height;
};

int window_open(struct window *win, const char *title, int width, int height);
int window_draw(struct window *win, struct image *img, int threads, double *convert_ms, double *draw_ms);
void window_redraw(struct window *win);
int window_quit(SDL_Event *event);
void window_close(struct window *win);

#endif
