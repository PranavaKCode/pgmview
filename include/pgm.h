// Author - Pranava Kumar
#ifndef PGM_H
#define PGM_H

// a grayscale image read from a binary pgm (P5) file
struct image{
    int width;
    int height;
    int maxval;             // the brightest gray value in the file (1 to 255)
    unsigned char *pixels;  // width * height gray values, one byte each, top row first
};

int pgm_load(const char *path, struct image *img);
void pgm_free(struct image *img);

#endif
