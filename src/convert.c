// Author - Pranava Kumar
#include "convert.h"

// the rows that one thread works on
struct job{
    struct image *img;
    void *out;       // the color pixels for the texture
    int pitch;       // bytes in one row of out
    int first_row;
    int last_row;    // the thread stops before this row
};

// converts one job's rows from gray to color. each thread gets its own rows,
// so they never write to the same spot and we don't need a lock
static int convert_rows(void *data){
    struct job *job = data;
    struct image *img = job->img;
    for( int y = job->first_row; y < job->last_row; y++ ){
        unsigned char *in = img->pixels + y * img->width;
        Uint32 *out = (Uint32 *)((Uint8 *)job->out + y * job->pitch);
        for( int x = 0; x < img->width; x++ ){
            Uint32 gray = in[x];
            if( gray > (Uint32)img->maxval ){
                gray = img->maxval;
            }
            // stretch 0..maxval to 0..255
            gray = gray * 255 / img->maxval;
            // same value for red, green and blue makes gray
            out[x] = 0xFF000000 | (gray << 16) | (gray << 8) | gray;
        }
    }
    return 0;
}

// splits the image into bands of rows and converts each band on its own thread
void convert_image(struct image *img, void *out, int pitch, int threads){
    struct job jobs[MAX_THREADS];
    SDL_Thread *workers[MAX_THREADS];

    // split the image into bands of rows, one band per thread
    for( int i = 0; i < threads; i++ ){
        jobs[i].img = img;
        jobs[i].out = out;
        jobs[i].pitch = pitch;
        jobs[i].first_row = img->height * i / threads;
        jobs[i].last_row = img->height * (i + 1) / threads;
    }

    // with one thread we just do the work here
    if( threads == 1 ){
        convert_rows(&jobs[0]);
        return;
    }

    // start all the threads, then wait for every one of them to finish
    for( int i = 0; i < threads; i++ ){
        workers[i] = SDL_CreateThread(convert_rows, "convert", &jobs[i]);
    }
    for( int i = 0; i < threads; i++ ){
        SDL_WaitThread(workers[i], NULL);
    }
}
