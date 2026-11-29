// Author - Pranava Kumar
// mode 2: play a folder of frames like a video, with a sound if there is one.
// still in progress, so it isn't built yet. to turn it on: move play.c and sound.c
// into src/ and sound.h into include/, then add the -s folder, -f fps, -l and -a file.wav
// options back into main.c (and folder, fps, loop and sound into struct options)
#include "pgm.h"
#include "sound.h"
#include "viewer.h"
#include "window.h"

#include <stdio.h>

// makes the file name for a frame (frame 0 is 00001.pgm)
static void frame_path(char *path, const char *folder, int number){
    snprintf(path, PATH_SIZE, "%s/%05d.pgm", folder, number + 1);
}

// counts frames by opening 00001.pgm, 00002.pgm, ... until one is missing
static int count_frames(const char *folder){
    char path[PATH_SIZE];
    int count = 0;
    int found = 1;
    while( found ){
        frame_path(path, folder, count);
        FILE *file = fopen(path, "rb");
        if( file == NULL ){
            found = 0;
        }else{
            fclose(file);
            count++;
        }
    }
    return count;
}

// times for the report at the end
struct stats{
    int shown;
    int skipped;
    double load_ms;     // totals for all shown frames
    double convert_ms;
    double draw_ms;
    double slowest_ms;
};

// how far into the video we are. if there's sound we follow the sound,
// so the video and the sound stay together
static double video_seconds(Uint32 start){
    double heard = sound_seconds();
    if( heard >= 0 ){
        return heard;
    }
    return (SDL_GetTicks() - start) / 1000.0;
}

// loads one frame, draws it, and adds its times to the stats
static int show_frame(struct window *win, struct image *frame, struct options *opt,
                      int number, struct stats *stats){
    char path[PATH_SIZE];
    double convert_ms;
    double draw_ms;

    // 1. load it
    frame_path(path, opt->folder, number);
    double start = now_ms();
    pgm_free(frame);
    if( pgm_load(path, frame) != 0 ){
        return -1;
    }
    double load_ms = now_ms() - start;

    // 2. convert it and draw it
    if( window_draw(win, frame, opt->threads, &convert_ms, &draw_ms) != 0 ){
        return -1;
    }

    // 3. add up the times
    double total = load_ms + convert_ms + draw_ms;
    stats->shown++;
    stats->load_ms += load_ms;
    stats->convert_ms += convert_ms;
    stats->draw_ms += draw_ms;
    if( total > stats->slowest_ms ){
        stats->slowest_ms = total;
    }
    return 0;
}

// the main loop. each time around we figure out which frame should be on screen
// right now, so if we're too slow it skips frames instead of falling behind
static int play_loop(struct window *win, struct image *frame, struct options *opt,
                     int count, struct stats *stats){
    int shown = -1;  // the frame on the screen right now
    int running = 1;
    int result = 0;
    Uint32 start = SDL_GetTicks();
    while( running ){
        // 1. check the keyboard and the window
        SDL_Event event;
        while( SDL_PollEvent(&event) ){
            if( window_quit(&event) ){
                running = 0;
            }else if( event.type == SDL_WINDOWEVENT ){
                window_redraw(win);
            }
        }

        // 2. which frame should be on the screen right now?
        int want = (int)(video_seconds(start) * opt->fps);

        // 3. the end, a new frame, or nothing to do yet
        if( !running ){
            // the user quit
        }else if( want >= count ){
            stats->skipped += count - shown - 1;  // frames at the end we were too slow for
            if( opt->loop ){
                start = SDL_GetTicks();
                shown = -1;
                sound_restart();
            }else{
                running = 0;
            }
        }else if( want > shown ){
            stats->skipped += want - shown - 1;  // frames we were too slow for
            if( show_frame(win, frame, opt, want, stats) != 0 ){
                result = -1;
                running = 0;
            }
            shown = want;
        }else{
            SDL_Delay(1);
        }
    }
    return result;
}

// prints how the video went
static void print_stats(struct stats *stats, int fps){
    double load = stats->load_ms / stats->shown;
    double convert = stats->convert_ms / stats->shown;
    double draw = stats->draw_ms / stats->shown;
    fprintf( stdout, "frames shown: %d, skipped: %d\n", stats->shown, stats->skipped );
    fprintf( stdout, "average per frame: load %.3f ms + convert %.3f ms + draw %.3f ms = %.3f ms\n",
             load, convert, draw, load + convert + draw );
    fprintf( stdout, "slowest frame: %.3f ms (one frame at %d fps is %.2f ms)\n",
             stats->slowest_ms, fps, 1000.0 / fps );
}

// plays a folder of frames, with sound if we have it
int play_frames(struct options *opt){
    struct image frame = { 0 };
    struct window win = { 0 };
    struct stats stats = { 0 };
    char path[PATH_SIZE];
    double convert_ms;
    double draw_ms;

    // 1. count the frames
    int count = count_frames(opt->folder);
    if( count == 0 ){
        fprintf( stderr, "pgmview: no frames found (looked for %s/00001.pgm)\n", opt->folder );
        return -1;
    }

    // 2. load the sound
    if( opt->sound != NULL && sound_load(opt->sound) != 0 ){
        return -1;
    }

    // 3. load the first frame
    frame_path(path, opt->folder, 0);
    if( pgm_load(path, &frame) != 0 ){
        sound_stop();
        return -1;
    }

    // 4. open a window the size of the frames
    snprintf(path, PATH_SIZE, "pgmview - %s", opt->folder);
    if( window_open(&win, path, frame.width, frame.height) != 0 ){
        window_close(&win);
        pgm_free(&frame);
        sound_stop();
        return -1;
    }

    // 5. draw the first frame and let the window finish opening before we start the
    //    clock, because both are slow the first time and would make us skip frames
    if( window_draw(&win, &frame, opt->threads, &convert_ms, &draw_ms) != 0 ){
        window_close(&win);
        pgm_free(&frame);
        sound_stop();
        return -1;
    }
    SDL_PumpEvents();

    // 6. play
    fprintf( stdout, "playing %d frames of %d x %d at %d fps with %d threads\n",
             count, frame.width, frame.height, opt->fps, opt->threads );
    fflush(stdout);
    if( opt->sound != NULL ){
        sound_start();
    }
    int result = play_loop(&win, &frame, opt, count, &stats);
    if( stats.shown > 0 ){
        print_stats(&stats, opt->fps);
    }

    // 7. clean up
    sound_stop();
    window_close(&win);
    pgm_free(&frame);
    return result;
}
