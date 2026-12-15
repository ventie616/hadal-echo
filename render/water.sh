set -eo pipefail
g++ -Ofast -fopenmp -march=native -Wno-narrowing render/water.cpp -o /tmp/water
for a in 0 1 2 3;do
 /tmp/water $a 2560 |convert -size 2560x1600 -depth 8 rgb:- -quality 94 ./water$a.webp
done
