#!/bin/sh
set -eu
cd "$(dirname "$0")"
CXX=${CXX:-g++}
N=${THREADS:-4}
# This optional reconstruction uses OpenMP. It writes over 1 GB of scratch data.
for src in enum trim gate mine; do
  "$CXX" -std=c++17 -O3 -fopenmp "$src.cpp" -o "$src"
done
./enum 64 1 64 "$N" broad.bin
./trim 180 "$N" broad.bin mid.bin
./trim 900 "$N" mid.bin long.bin
./gate 1536 "$N" long.bin gate.tsv
./mine gate.tsv reproduced.tsv "$N"
LC_ALL=C sort reproduced.tsv > ordered.tsv
cmp ordered.tsv rules.tsv
grep '^1RB0LD_0LC0LB_0RE0RD_1LB1LA_1RE1RA ' ordered.tsv
