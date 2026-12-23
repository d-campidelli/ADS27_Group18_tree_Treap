#!/usr/bin/env bash
# Builds the project, runs the benchmark and draws the plots
set -euo pipefail
cd "$(dirname "$0")/.."

REPS="${1:-5}"
MAXLOG="${2:-20}"

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

mkdir -p results
{
  echo "# date: $(date -u +%Y-%m-%dT%H:%M:%SZ)"
  echo "# compiler: $(g++ --version | head -1)"
  echo "# cpu: $(grep -m1 'model name' /proc/cpuinfo 2>/dev/null | cut -d: -f2 | sed 's/^ //' || sysctl -n machdep.cpu.brand_string 2>/dev/null || echo unknown)"
  echo "# os: $(uname -srm)"
  echo "# reps: $REPS, n = 2^10 .. 2^$MAXLOG"
} > results/environment.txt

./build/treap_bench "$REPS" "$MAXLOG" > results/results.csv
python3 bench/plot.py results/results.csv results
cat results/environment.txt
