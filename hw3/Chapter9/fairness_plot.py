#! /usr/bin/env python3
# Reproduce OSTEP Figure 9.2 (Lottery Fairness Study) using lottery.py,
# and compare it with a stride scheduler.
#
# Two jobs, each with 100 tickets and the same length R.
# Fairness F = (finish time of first job) / (finish time of second job).
# For each R we run 30 trials (seeds) and average F.

import re
import subprocess
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

LENGTHS = [1, 2, 5, 10, 20, 50, 100, 200, 500, 1000]
TRIALS = 30


def lottery_fairness(length, seed):
    """Run lottery.py once and return F for this run."""
    cmd = ["python3", "lottery.py",
           "-l", f"{length}:100,{length}:100",
           "-s", str(seed), "-c"]
    out = subprocess.run(cmd, capture_output=True, text=True).stdout
    times = [int(t) for t in re.findall(r"DONE at time (\d+)", out)]
    return times[0] / times[1]


def stride_fairness(length, tickets=(100, 100), big=10000):
    """Simulate stride scheduling for two jobs and return F."""
    stride = [big // t for t in tickets]
    passv = [0, 0]
    left = [length, length]
    clock = 0
    done = []
    while len(done) < 2:
        # pick the unfinished job with the lowest pass value (ties -> lower id)
        cand = [j for j in range(2) if left[j] > 0]
        j = min(cand, key=lambda k: (passv[k], k))
        left[j] -= 1
        passv[j] += stride[j]
        clock += 1
        if left[j] == 0:
            done.append(clock)
    return done[0] / done[1]


lottery_avg = []
for R in LENGTHS:
    fs = [lottery_fairness(R, s) for s in range(TRIALS)]
    lottery_avg.append(sum(fs) / len(fs))
    print(f"R = {R:5d}   lottery F = {lottery_avg[-1]:.3f}")

stride_vals = [stride_fairness(R) for R in LENGTHS]
for R, f in zip(LENGTHS, stride_vals):
    print(f"R = {R:5d}   stride  F = {f:.3f}")

plt.figure(figsize=(6, 4))
plt.plot(LENGTHS, lottery_avg, "o-", label="Lottery (avg of 30 trials)")
plt.plot(LENGTHS, stride_vals, "s--", label="Stride")
plt.xscale("log")
plt.ylim(0, 1.05)
plt.xlabel("Job Length")
plt.ylabel("Fairness")
plt.title("Lottery vs. Stride Fairness")
plt.legend()
plt.grid(True, alpha=0.3)
plt.tight_layout()
plt.savefig("fairness.png", dpi=150)
print("saved fairness.png")
