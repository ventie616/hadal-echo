set -eo pipefail
g++ -Ofast -march=native -fopenmp -Wno-narrowing render/medusa.cpp -o /tmp/medusa
/tmp/medusa 1280 1 .09 | convert -size 1280x1600 -depth 8 rgb:- -quality 96 ./bell.webp
/tmp/medusa 960 216 .09 |ffmpeg -v error -f rawvideo -s 960x1200 -r 24 -pix_fmt rgb24 -i - -c:v libx264 -threads 4 -preset fast -b:v 5200k -pix_fmt yuv420p -movflags faststart -y ./bell.mp4
ls -lh .
