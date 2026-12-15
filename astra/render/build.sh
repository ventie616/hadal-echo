#!/bin/bash
# Run from the astra directory in a disposable Linux build environment.
# Requires g++, ffmpeg (libass/libx264), ImageMagick, Python (NumPy and SciPy),
# DejaVu Sans and Noto Sans CJK SC. Runtime media are already in this directory.
set -euo pipefail
dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT
for a in land stars film;do
 sed "s|/tmp/|$dir/|g" render/$a.cpp | g++ -Ofast -march=native -fopenmp -Wno-narrowing -x c++ - -o "$dir/$a"
done
"$dir/land" 20 | convert -size 5400x1420 -depth 8 rgba:- -resize 2800 -quality 95 ./ridge.webp
ffmpeg -v error -i ./ridge.webp -vf scale=2800:740 -pix_fmt rgba -f rawvideo -y "$dir/land.rgba"
"$dir/stars" 1664 0 1 |convert -size 1664x1664 -depth 8 rgb:- -quality 95 ./orb.webp
"$dir/stars" 1152 0 288 |ffmpeg -loglevel error -f rawvideo -pix_fmt rgb24 -s 1152x1152 -r 24 -i - -c:v libx264 -pix_fmt yuv420p -threads 4 -crf 18 -preset fast -movflags +faststart -y "$dir/large.mp4"
ffmpeg -v error -i "$dir/large.mp4" -vf 'scale=928:928:flags=lanczos,format=yuv420p' -c:v libx264 -b:v 4200k -threads 5 -preset fast -movflags +faststart -y ./light.mp4
ffmpeg -v error -i "$dir/large.mp4" -pix_fmt rgb24 -f rawvideo -y "$dir/balls.raw"
sed "s|/tmp/|$dir/|g" render/music.py | OPENBLAS_NUM_THREADS=1 python
ffmpeg -v error -i "$dir/theme.wav" -b:a 160k -y ./sky.mp3
cp render/sub.ass "$dir"
$dir/film | ffmpeg -v error -f rawvideo -pix_fmt rgb24 -s 1536x720 -r 24 -i - -i $dir/film.wav -vf "ass=$dir/sub.ass,format=yuv420p" -c:v libx264 -b:v 3550k -threads 4 -preset fast -c:a aac -b:a 192k -movflags +faststart -y ./astra.mp4
$dir/film $(seq 0 211) | ffmpeg -v error -f rawvideo -pix_fmt rgb24 -s 1536x720 -r 24 -i - -i $dir/fx.wav -vf 'scale=960:450,format=yuv420p' -c:v libx264 -g 12 -crf 19 -threads 3 -preset fast -c:a aac -b:a 128k -shortest -movflags +faststart -y ./strike.mp4
ls -lh .
ffmpeg -v error -ss 4.47 -i ./strike.mp4 -frames:v 1 -quality 95 -y ./strike.webp
