// Author - Pranava Kumar
// small helpers that more than one mode uses
#include "viewer.h"

// current time in ms from the precise timer, for measuring stuff
double now_ms(void){
    return SDL_GetPerformanceCounter() * 1000.0 / SDL_GetPerformanceFrequency();
}
