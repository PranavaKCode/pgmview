// Author - Pranava Kumar
#ifndef CONVERT_H
#define CONVERT_H

#include "pgm.h"

#include <SDL.h>

#define MAX_THREADS 16

void convert_image(struct image *img, void *out, int pitch, int threads);

#endif
