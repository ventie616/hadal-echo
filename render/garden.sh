set -eo pipefail
g++ -Ofast -march=native -fopenmp -Wno-narrowing render/coral.cpp -o /tmp/stem
/tmp/stem 1280 1 |convert -size 1280x1280 -depth 8 rgb:- -quality 96 ./bloom.webp
/tmp/stem 960 192 |ffmpeg -v error -f rawvideo -s 960x960 -r 24 -pix_fmt rgb24 -i - -c:v libx264 -threads 3 -preset fast -b:v 3900k -pix_fmt yuv420p -movflags faststart -y ./bloom.mp4
