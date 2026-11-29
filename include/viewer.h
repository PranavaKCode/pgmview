// Author - Pranava Kumar
// things that all the viewer files share
#ifndef VIEWER_H
#define VIEWER_H

#include <SDL.h>

#define PATH_SIZE 1000

// settings from the command line
struct options{
    char *file;    // the image to show
    int threads;   // -t: threads that convert the pixels
    int bench;     // -b: time the loading and converting instead of showing
};

// the modes
int show_image(struct options *opt);   // show.c
int run_bench(struct options *opt);    // bench.c

// small helpers (utils.c)
double now_ms(void);

#endif
