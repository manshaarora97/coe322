#!/bin/bash
OUT=timings_raw.txt
echo "Machine: $(uname -sm)" > $OUT
for n in 1000000 10000000 100000000; do
  for run in 1 2 3; do
    ./walk_vec -n $n | tee -a $OUT
    ./walk_array -n $n | tee -a $OUT
  done
done
echo "Saved to $OUT"
