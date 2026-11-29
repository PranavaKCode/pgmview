// Author - Pranava Kumar
// pgmview: reads the command line and starts one of the modes
//   show.c  - show one image
//   bench.c - time loading and converting an image with more and more threads
#include "convert.h"
#include "viewer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// prints how to use the program
static void usage(FILE *stream){
    fprintf( stream, "usage: pgmview [options] image.pgm\n"
             "options:\n"
             "  -t threads   threads that convert the pixels, 1 to 16 (default 1)\n"
             "  -b           benchmark: time loading and converting with 1 to 16 threads\n"
             "  -h           show this help\n"
             "keys: esc or q quits\n" );
}

// reads the command line into opt. returns 1 for -h and -1 if something's wrong
static int read_options(int argc, char *argv[], struct options *opt){
    opt->file = NULL;
    opt->threads = 1;
    opt->bench = 0;

    for( int i = 1; i < argc; i++ ){
        if( strncmp(argv[i], "-h", 3) == 0 ){
            return 1;
        }else if( strncmp(argv[i], "-b", 3) == 0 ){
            opt->bench = 1;
        }else if( strncmp(argv[i], "-t", 3) == 0 && i + 1 < argc ){
            i++;
            opt->threads = atoi(argv[i]);
        }else if( argv[i][0] != '-' && opt->file == NULL ){
            opt->file = argv[i];
        }else{
            fprintf( stderr, "pgmview: don't understand %s\n", argv[i] );
            return -1;
        }
    }

    // check that the settings make sense
    if( opt->threads < 1 || opt->threads > MAX_THREADS ){
        fprintf( stderr, "pgmview: threads must be 1 to %d\n", MAX_THREADS );
        return -1;
    }
    if( opt->file == NULL ){
        fprintf( stderr, "pgmview: give an image to show\n" );
        return -1;
    }
    return 0;
}

// reads the options, starts SDL and runs one of the modes
int main(int argc, char *argv[]){
    // 1. read the command line
    struct options opt;
    int status = read_options(argc, argv, &opt);
    if( status == 1 ){
        usage(stdout);
        return 0;
    }
    if( status == -1 ){
        usage(stderr);
        return 1;
    }

    // 2. start SDL (the benchmark doesn't need a window)
    Uint32 parts = SDL_INIT_VIDEO;
    if( opt.bench ){
        parts = 0;
    }
    if( SDL_Init(parts) != 0 ){
        fprintf( stderr, "pgmview: cannot start SDL: %s\n", SDL_GetError() );
        return 1;
    }

    // 3. run the mode
    int result = 0;
    if( opt.bench ){
        result = run_bench(&opt);
    }else{
        result = show_image(&opt);
    }

    // 4. stop SDL
    SDL_Quit();
    if( result != 0 ){
        return 1;
    }
    return 0;
}
