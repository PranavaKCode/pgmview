// Author - Pranava Kumar
#include "pgm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// skips any # comment lines (and the spaces around them) in the header
static void skip_comments(FILE *file){
    int c = fgetc(file);
    while( c == '#' || c == ' ' || c == '\t' || c == '\n' || c == '\r' ){
        if( c == '#' ){
            while( c != '\n' && c != EOF ){
                c = fgetc(file);
            }
        }
        c = fgetc(file);
    }
    ungetc(c, file);
}

// prints the error, closes the file and returns -1
static int fail(FILE *file, const char *path, const char *reason){
    fprintf( stderr, "pgm: %s: %s\n", path, reason );
    fclose(file);
    return -1;
}

// reads a binary pgm (P5) into img: a header like "P5 640 480 255", then one byte per pixel.
// returns -1 and says why if the file is bad
int pgm_load(const char *path, struct image *img){
    char magic[3];
    int width;
    int height;
    int maxval;

    FILE *file = fopen(path, "rb");
    if( file == NULL ){
        fprintf( stderr, "pgm: cannot open %s\n", path );
        return -1;
    }

    // 1. the header: P5, the width, the height and the biggest gray value
    if( fscanf( file, "%2s", magic ) != 1 || strncmp(magic, "P5", 3) != 0 ){
        return fail(file, path, "not a binary pgm file (it should start with P5)");
    }
    skip_comments(file);
    if( fscanf( file, "%d", &width ) != 1 ){
        return fail(file, path, "bad width");
    }
    skip_comments(file);
    if( fscanf( file, "%d", &height ) != 1 ){
        return fail(file, path, "bad height");
    }
    skip_comments(file);
    if( fscanf( file, "%d", &maxval ) != 1 ){
        return fail(file, path, "bad maxval");
    }
    fgetc(file);  // the one space or newline before the pixels

    // 2. check the numbers
    if( width < 1 || height < 1 || width > 16384 || height > 16384 ){
        return fail(file, path, "bad width or height");
    }
    if( maxval < 1 || maxval > 255 ){
        return fail(file, path, "maxval must be 1 to 255 (16-bit pgm files are not supported)");
    }

    // 3. the pixels: one byte each, row by row
    long size = (long)width * height;
    unsigned char *pixels = malloc(size);
    if( pixels == NULL ){
        return fail(file, path, "not enough memory");
    }
    long got = fread(pixels, 1, size, file);
    if( got != size ){
        free(pixels);
        return fail(file, path, "the file ends before all the pixels");
    }
    fclose(file);

    img->width = width;
    img->height = height;
    img->maxval = maxval;
    img->pixels = pixels;
    return 0;
}

// frees the pixels
void pgm_free(struct image *img){
    free(img->pixels);
    img->pixels = NULL;
}
