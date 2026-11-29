// Author - Pranava Kumar
// plays a wav file on the sound card and tells us how much has played.
// SDL's own wav loader (SDL_LoadWAV) reads the file for us.
// still in progress, so it isn't built yet (see the top of play.c)
#include "sound.h"

#include <SDL.h>
#include <stdio.h>

static SDL_AudioDeviceID audio = 0;  // the sound card (0 means no sound)
static SDL_AudioSpec spec;           // what kind of sound it is (rate, channels, bits)
static Uint8 *samples = NULL;
static Uint32 length = 0;            // bytes in samples

// loads a wav file, -1 if it can't
int sound_load(const char *path){
    if( SDL_LoadWAV(path, &spec, &samples, &length) == NULL ){
        fprintf( stderr, "pgmview: %s: %s\n", path, SDL_GetError() );
        return -1;
    }
    return 0;
}

// opens the sound card and starts playing
void sound_start(void){
    spec.samples = 512;    // small pieces, so we know more exactly how much has played
    spec.callback = NULL;  // we give SDL all the samples with SDL_QueueAudio instead
    if( SDL_InitSubSystem(SDL_INIT_AUDIO) != 0 ){
        fprintf( stderr, "pgmview: no sound: %s\n", SDL_GetError() );
        return;
    }
    audio = SDL_OpenAudioDevice(NULL, 0, &spec, NULL, 0);
    if( audio == 0 ){
        fprintf( stderr, "pgmview: no sound: %s\n", SDL_GetError() );
        return;
    }
    sound_restart();
}

// plays the sound from the start by giving the whole thing to the sound card
void sound_restart(void){
    if( audio != 0 ){
        SDL_ClearQueuedAudio(audio);
        SDL_QueueAudio(audio, samples, length);
        SDL_PauseAudioDevice(audio, 0);
    }
}

// how many seconds of sound have played. the sound card takes bytes out of the queue
// as it plays them, so played = all bytes - bytes still waiting. -1 if there's no sound
double sound_seconds(void){
    if( audio == 0 ){
        return -1;
    }
    Uint32 waiting = SDL_GetQueuedAudioSize(audio);
    if( waiting == 0 ){
        return -1;
    }
    double bytes_per_second = spec.freq * spec.channels * SDL_AUDIO_BITSIZE(spec.format) / 8.0;
    return (length - waiting) / bytes_per_second;
}

// stops the sound and frees it
void sound_stop(void){
    if( audio != 0 ){
        SDL_CloseAudioDevice(audio);
        audio = 0;
    }
    if( samples != NULL ){
        SDL_FreeWAV(samples);
        samples = NULL;
    }
}
