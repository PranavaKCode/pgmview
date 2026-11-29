// Author - Pranava Kumar
// mode 3: time loading and converting one image with 1, 2, 4, 8 and 16 threads (no window)
#include "convert.h"
#include "pgm.h"
#include "viewer.h"

#include <stdio.h>
#include <stdlib.h>

#define BENCH_LOADS 100

// loads and converts the image BENCH_LOADS times for each number of threads
// and prints a table of the average times
int run_bench(struct options *opt){
    struct image img = { 0 };

    // 1. load the image once to get its size, and make room for the color pixels
    if( pgm_load(opt->file, &img) != 0 ){
        return -1;
    }
    Uint32 *out = malloc((size_t)img.width * img.height * 4);
    if( out == NULL ){
        fprintf( stderr, "pgmview: not enough memory\n" );
        pgm_free(&img);
        return -1;
    }
    fprintf( stdout, "benchmark: %s, %d x %d pixels, %d loads per row, %d cpu cores\n",
             opt->file, img.width, img.height, BENCH_LOADS, SDL_GetCPUCount() );
    fprintf( stdout, "threads   load ms   convert ms   total ms   convert speedup\n" );

    // 2. time each number of threads
    double one_thread = 0;
    for( int threads = 1; threads <= MAX_THREADS; threads = threads * 2 ){
        double load_ms = 0;
        double convert_ms = 0;
        for( int i = 0; i < BENCH_LOADS; i++ ){
            double start = now_ms();
            pgm_free(&img);
            pgm_load(opt->file, &img);
            double loaded = now_ms();
            convert_image(&img, out, img.width * 4, threads);
            load_ms += loaded - start;
            convert_ms += now_ms() - loaded;
        }
        load_ms = load_ms / BENCH_LOADS;
        convert_ms = convert_ms / BENCH_LOADS;
        if( threads == 1 ){
            one_thread = convert_ms;
        }
        fprintf( stdout, "%7d %9.3f %12.3f %10.3f %16.2fx\n", threads, load_ms, convert_ms,
                 load_ms + convert_ms, one_thread / convert_ms );
    }
    fprintf( stdout, "(one frame at 60 fps is 16.67 ms)\n" );

    // 3. clean up
    free(out);
    pgm_free(&img);
    return 0;
}
