#!/bin/bash
# Chapter 8, Question 2
# Reproduce each example (figure) in the MLFQ chapter with mlfq.py.

# Each entry: "description|parameters for mlfq.py"
examples=(
  "Figure 8.2: A single long-running job|-n 3 -q 10 -l 0,200,0"
  "Figure 8.3 (left): Along came a short job|-n 3 -q 10 -l 0,180,0:100,20,0"
  "Figure 8.3 (right): What about I/O?|-n 3 -q 10 -l 0,175,0:50,25,1 -i 5 -S"
  "Figure 8.4 (left): Without priority boost|-n 3 -q 10 -l 0,120,0:100,50,1:100,50,1 -i 1 -S"
  "Figure 8.4 (right): With priority boost|-n 3 -q 10 -l 0,120,0:100,50,1:100,50,1 -i 1 -S -B 100"
  "Figure 8.5 (left): Without gaming tolerance|-n 3 -q 10 -i 1 -S -l 0,200,0:80,100,9"
  "Figure 8.5 (right): With gaming tolerance|-n 3 -q 10 -i 1 -l 0,200,0:80,100,9"
  "Figure 8.6: Lower priority, longer quanta|-n 3 -a 2 -Q 10,20,40 -l 0,200,0:0,200,0"
)

for entry in "${examples[@]}"
do
    desc="${entry%%|*}"      # text before the |
    params="${entry#*|}"     # text after the |
    echo "=================================================="
    echo " $desc"
    echo " python3 mlfq.py $params -c"
    echo "=================================================="
    python3 mlfq.py $params -c
    echo
done
