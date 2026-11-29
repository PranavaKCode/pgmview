#!/bin/sh
# Author - Pranava Kumar
# turns a video into numbered pgm frames and a wav file with ffmpeg, so pgmview can play it
# usage: ./make_frames.sh video.mp4 folder [fps] [width] [seconds]

if [ $# -lt 2 ]; then
    echo "usage: $0 video.mp4 folder [fps] [width] [seconds]" >&2
    exit 1
fi
video=$1
folder=$2
fps=${3:-60}
width=${4:-480}
seconds=${5:-}

# only take the first few seconds if we were asked to
length=""
if [ -n "$seconds" ]; then
    length="-t $seconds"
fi

mkdir -p "$folder"
rm -f "$folder"/*.pgm "$folder"/sound.wav

# frames: gray, 8 bits, named 00001.pgm, 00002.pgm, ... (the height keeps the shape)
ffmpeg -loglevel error -i "$video" $length -vf "fps=$fps,scale=$width:-2,format=gray" "$folder/%05d.pgm" || exit 1

# sound: plain 16-bit pcm, stereo, 44100 samples per second
ffmpeg -loglevel error -i "$video" $length -vn -ac 2 -ar 44100 -c:a pcm_s16le "$folder/sound.wav" \
    || echo "(the video has no sound)"

echo "made $(ls "$folder" | grep -c pgm) frames in $folder"
echo "play it with: ./pgmview -s $folder -f $fps -a $folder/sound.wav"
