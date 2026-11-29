# pgmview

A C program that opens grayscale PGM images with our own decoder and shows them in an SDL2 window.

By Pranava Kumar and Krish Sapovadia.

## Build

You need gcc, make and SDL2.

- Windows (MSYS2): `pacman -S mingw-w64-ucrt-x86_64-SDL2`, then `mingw32-make`
- Linux: `sudo apt install libsdl2-dev`, then `make`

## Use

```bash
./pgmview picture.pgm        # show an image
./pgmview -t 4 picture.pgm   # same, with 4 threads
./pgmview -b picture.pgm     # time it with 1 to 16 threads
./pgmview -h                 # all the options
```

Esc or q quits. `./test.sh` tries a bunch of good and broken files.

## How it works

- **Decoder** (`pgm.c`): reads a binary PGM file and decodes its header and pixel data. It supports the binary PGM P5 format with 8-bit grayscale pixels, using one byte per pixel, and a maximum gray value of 255. The header is read with fscanf and the pixels with one fread.
- **Threads** (`convert.c`): SDL can't show 8-bit gray, so every pixel gets turned into a 32-bit color. With `-t N`, SDL2 worker threads process different parts of the image, each one getting its own band of rows. We use SDL2 for the thread creation to keep libraries consistent throughout the project. `-b` compares the single-threaded version with more threads, timing file loading and pixel conversion to see where the benefit levels off.

## Results

Average time to convert one frame on our laptop (22 cores):

| image | 1 thread | 4 threads | 8 threads | 16 threads |
|---|---|---|---|---|
| 480x360 | 0.41 ms | 0.55 ms | 0.74 ms | 1.12 ms |
| 1920x1080 | 5.62 ms | 2.67 ms | 2.23 ms | 2.53 ms |
| 3840x2160 | 21.8 ms | 12.9 ms | 9.8 ms | 8.1 ms |

## Coming next

Video and sound. The code is in the `in_progress` folder and isn't built yet.

- **Video** (`play.c`): reads each file in sequence and outputs the frames to an SDL2 GUI, as a short GIF-style animation (`-l`) or a longer video targeting 60 fps. The whole frame processing time stays under ~17ms, which is needed to achieve 60fps.
- **Sound** (`sound.c`): plays an uncompressed PCM WAV (loaded with SDL_LoadWAV) and syncs the sound output to the image to create a full video output.
- `make_frames.sh` turns a video into frames (needs ffmpeg).
