set -eo pipefail
g++ -Ofast -march=native -fopenmp -Wno-narrowing render/ray.cpp -o /tmp/manta
/tmp/manta 48 | ffmpeg -v error -f rawvideo -s 1040x1040 -pix_fmt rgba -i - -vf 'scale=496:496:flags=lanczos,tile=8x6:color=black@0.0' -frames:v 1 -quality 93 -y ./fins.webp
