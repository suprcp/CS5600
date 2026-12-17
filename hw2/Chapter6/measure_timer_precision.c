/*
 * Measurement Homework - Part 0: gettimeofday() precision
 *
 * Before measuring anything, we need to know how precise gettimeofday()
 * actually is. We do this by calling it back-to-back many times and
 * recording the smallest non-zero difference we observe between
 * consecutive calls. That tells us the timer's real resolution.
 *
 * Compile: gcc -O2 measure_timer_precision.c -o measure_timer_precision
 * Run:     ./measure_timer_precision
 */
#include <stdio.h>
#include <sys/time.h>

#define N 1000000

int main(void) {
    struct timeval t1, t2;
    long min_diff = -1;
    long zero_count = 0;

    gettimeofday(&t1, NULL);
    for (int i = 0; i < N; i++) {
        gettimeofday(&t2, NULL);
        long diff = (t2.tv_sec - t1.tv_sec) * 1000000L + (t2.tv_usec - t1.tv_usec);
        if (diff == 0) {
            zero_count++;
        } else if (diff > 0 && (min_diff == -1 || diff < min_diff)) {
            min_diff = diff;
        }
        t1 = t2;
    }

    printf("Out of %d back-to-back calls:\n", N);
    printf("  calls where consecutive reading was IDENTICAL (diff=0): %ld (%.1f%%)\n",
           zero_count, 100.0 * zero_count / N);
    printf("  smallest NONZERO difference observed: %ld microseconds\n", min_diff);
    printf("\n=> This is roughly the real resolution of gettimeofday() on this machine.\n");
    printf("   To get a trustworthy average per-syscall cost, our null-syscall loop\n");
    printf("   must run long enough that the TOTAL elapsed time is >> this resolution\n");
    printf("   (e.g. at least a few thousand times bigger), otherwise rounding noise\n");
    printf("   dominates the measurement.\n");

    return 0;
}
