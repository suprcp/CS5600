#!/bin/bash
# Chapter 8, Question 1
# Run a few randomly-generated MLFQ problems with 2 jobs and 2 queues.
# Job length is limited to under 20 (-m 20) and I/O is turned off (-M 0).
# Each seed generates a different random workload; -c prints the solution.

for seed in 0 1 2
do
    echo "=================================================="
    echo " Seed $seed"
    echo "=================================================="
    python3 mlfq.py -s "$seed" -n 2 -j 2 -m 20 -M 0 -c
    echo
done
