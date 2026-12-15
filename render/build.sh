#!/bin/bash
# Run from the repository root. Requires g++, ffmpeg, ImageMagick, NumPy and SciPy.
set -eo pipefail
mkdir -p .
for layer in water jelly ray garden whale;do
  bash "render/$layer.sh"
done
ffmpeg -v error -i ./bell.mp4 -vf 'fps=6,scale=176:220:flags=lanczos,tile=9x6' -frames:v 1 -quality 88 -y ./swarm.webp
python3 render/score.py
for track in call tide;do
  ffmpeg -v error -i "/tmp/$track.wav" -b:a 160k -y "./$track.mp3"
done
