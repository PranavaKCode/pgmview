// Author - Pranava Kumar
// mode 1: show one image until the window is closed
#include "pgm.h"
#include "viewer.h"
#include "window.h"

#include <stdio.h>

// loads one image and shows it until the user quits
int show_image(struct options *opt){
    struct image img = { 0 };
    struct window win = { 0 };
    char title[PATH_SIZE];
    double convert_ms = 0;
    double draw_ms = 0;

    // 1. load the image
    double start = now_ms();
    if( pgm_load(opt->file, &img) != 0 ){
        return -1;
    }
    double load_ms = now_ms() - start;

    // 2. open a window the size of the image
    snprintf(title, PATH_SIZE, "pgmview - %s", opt->file);
    if( window_open(&win, title, img.width, img.height) != 0 ){
        window_close(&win);
        pgm_free(&img);
        return -1;
    }

    // 3. convert it and draw it
    if( window_draw(&win, &img, opt->threads, &convert_ms, &draw_ms) != 0 ){
        window_close(&win);
        pgm_free(&img);
        return -1;
    }
    fprintf( stdout, "%s: %d x %d pixels, maxval %d\n", opt->file, img.width, img.height, img.maxval );
    fprintf( stdout, "load %.3f ms, convert %.3f ms (%d threads), draw %.3f ms\n",
             load_ms, convert_ms, opt->threads, draw_ms );
    fflush(stdout);

    // 4. wait until the user quits
    SDL_Event event;
    int running = 1;
    while( running && SDL_WaitEvent(&event) ){
        if( window_quit(&event) ){
            running = 0;
        }else if( event.type == SDL_WINDOWEVENT ){
            window_redraw(&win);
        }
    }

    // 5. clean up
    window_close(&win);
    pgm_free(&img);
    return 0;
}
