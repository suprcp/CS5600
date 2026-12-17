/*
 * Measurement Homework - Part 1: cost of a system call
 *
 * We repeatedly perform a 0-byte read() (a "null" system call -- it does
 * essentially no real work, so almost all of the measured time is just
 * the cost of trapping into the kernel and back).
 *
 * Compile: gcc -O2 measure_syscall_cost.c -o measure_syscall_cost
 * Run:     ./measure_syscall_cost
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/time.h>

#define ITERATIONS 1000000

int main(void) {
    int fd = open("/dev/zero", O_RDONLY);
    if (fd < 0) {
        fprintf(stderr, "open failed\n");
        exit(1);
    }
    char buf[1];

    struct timeval start, end;
    gettimeofday(&start, NULL);

    for (long i = 0; i < ITERATIONS; i++) {
        ssize_t __attribute__((unused)) rc = read(fd, buf, 0);   // 0-byte read: does (almost) no real work
    }

    gettimeofday(&end, NULL);
    close(fd);

    double elapsed_usec = (end.tv_sec - start.tv_sec) * 1000000.0 +
                          (end.tv_usec - start.tv_usec);
    double per_call_usec = elapsed_usec / ITERATIONS;

    printf("Performed %d null read() system calls\n", ITERATIONS);
    printf("Total elapsed time: %.2f microseconds (%.4f seconds)\n",
           elapsed_usec, elapsed_usec / 1e6);
    printf("Average cost per system call: %.4f microseconds (%.1f nanoseconds)\n",
           per_call_usec, per_call_usec * 1000);

    return 0;
}
