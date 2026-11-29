// Author - Pranava Kumar
// the SDL window: open it, draw an image in it, close it
#include "convert.h"
#include "viewer.h"
#include "window.h"

#include <stdio.h>

// opens a window with a texture the same size as the image
int window_open(struct window *win, const char *title, int width, int height){
    // big images get a smaller window so they fit on the screen
    int w = width;
    int h = height;
    while( w > 1280 || h > 720 ){
        w = w / 2;
        h = h / 2;
    }
    win->width = width;
    win->height = height;

    // 1. the window
    win->window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                   w, h, SDL_WINDOW_RESIZABLE);
    if( win->window == NULL ){
        fprintf( stderr, "pgmview: cannot open a window: %s\n", SDL_GetError() );
        return -1;
    }

    // 2. the renderer (it draws in the window)
    win->renderer = SDL_CreateRenderer(win->window, -1, 0);
    if( win->renderer == NULL ){
        fprintf( stderr, "pgmview: cannot draw in the window: %s\n", SDL_GetError() );
        return -1;
    }
    // keep the shape of the image when the window is resized
    SDL_RenderSetLogicalSize(win->renderer, width, height);

    // 3. the texture (the image on the graphics card)
    win->texture = SDL_CreateTexture(win->renderer, SDL_PIXELFORMAT_ARGB8888,
                                     SDL_TEXTUREACCESS_STREAMING, width, height);
    if( win->texture == NULL ){
        fprintf( stderr, "pgmview: cannot make a texture: %s\n", SDL_GetError() );
        return -1;
    }
    return 0;
}

// converts the image into the texture and shows it, timing both parts
int window_draw(struct window *win, struct image *img, int threads, double *convert_ms, double *draw_ms){
    if( img->width != win->width || img->height != win->height ){
        fprintf( stderr, "pgmview: all frames have to be the same size\n" );
        return -1;
    }

    // 1. get the texture's pixels
    void *pixels;
    int pitch;
    double start = now_ms();
    if( SDL_LockTexture(win->texture, NULL, &pixels, &pitch) != 0 ){
        fprintf( stderr, "pgmview: cannot lock the texture: %s\n", SDL_GetError() );
        return -1;
    }

    // 2. convert the gray pixels into them
    double locked = now_ms();
    convert_image(img, pixels, pitch, threads);
    double converted = now_ms();

    // 3. give the texture back and show it
    SDL_UnlockTexture(win->texture);
    window_redraw(win);

    *convert_ms = converted - locked;
    *draw_ms = (locked - start) + (now_ms() - converted);
    return 0;
}

// puts the texture on the screen again (like after a resize)
void window_redraw(struct window *win){
    SDL_RenderClear(win->renderer);
    SDL_RenderCopy(win->renderer, win->texture, NULL, NULL);
    SDL_RenderPresent(win->renderer);
}

// true if the user closed the window or pressed esc or q
int window_quit(SDL_Event *event){
    if( event->type == SDL_QUIT ){
        return 1;
    }
    if( event->type == SDL_KEYDOWN ){
        SDL_Keycode key = event->key.keysym.sym;
        return key == SDLK_ESCAPE || key == SDLK_q;
    }
    return 0;
}

// closes the window and everything in it
void window_close(struct window *win){
    if( win->texture != NULL ){
        SDL_DestroyTexture(win->texture);
    }
    if( win->renderer != NULL ){
        SDL_DestroyRenderer(win->renderer);
    }
    if( win->window != NULL ){
        SDL_DestroyWindow(win->window);
    }
}
