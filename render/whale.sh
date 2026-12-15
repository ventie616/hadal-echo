set -eo pipefail
g++ -Ofast -march=native -fopenmp -Wno-narrowing render/song.cpp -o /tmp/whale
/tmp/whale 1632 1 .01|convert -size 1632x918 -depth 8 rgb:- -quality 96 ./wake.webp
/tmp/whale 1376 288 .01|ffmpeg -v error -f rawvideo -s 1376x774 -r 24 -pix_fmt rgb24 -i - -c:v libx264 -pix_fmt yuv420p -preset fast -b:v 4300k -threads 4 -movflags +faststart -y ./wake.mp4
