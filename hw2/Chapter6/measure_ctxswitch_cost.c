/*
 * Measurement Homework - Part 2: cost of a context switch
 *
 * Two processes ping-pong a single byte back and forth through two
 * pipes. Each time one process blocks waiting to read, the OS must
 * context-switch to the other process. By timing many round trips and
 * dividing appropriately, we estimate the cost of ONE context switch.
 *
 * Both processes are pinned to the SAME CPU core with
 * sched_setaffinity(), so we are actually measuring the OS switching
 * between two processes on one core -- not just IPC latency across
 * different cores.
 *
 * Compile: gcc -O2 measure_ctxswitch_cost.c -o measure_ctxswitch_cost
 * Run:     ./measure_ctxswitch_cost
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <string.h>

#define ROUNDS 100000

static void pin_to_cpu0(void) {
    cpu_set_t set;
    CPU_ZERO(&set);
    CPU_SET(0, &set);
    if (sched_setaffinity(0, sizeof(set), &set) != 0) {
        fprintf(stderr, "warning: sched_setaffinity failed (continuing anyway)\n");
    }
}

int main(void) {
    int p1[2]; // parent -> child
    int p2[2]; // child  -> parent
    if (pipe(p1) < 0 || pipe(p2) < 0) {
        fprintf(stderr, "pipe failed\n");
        exit(1);
    }

    pid_t pid = fork();
    if (pid < 0) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    }

    pin_to_cpu0(); // both parent and child try to pin to CPU 0

    char byte = 'x';

    if (pid == 0) {
        // child: read from p1, write to p2, repeat
        close(p1[1]);
        close(p2[0]);
        for (int i = 0; i < ROUNDS; i++) {
            if (read(p1[0], &byte, 1) != 1) { fprintf(stderr, "child read error\n"); exit(1); }
            if (write(p2[1], &byte, 1) != 1) { fprintf(stderr, "child write error\n"); exit(1); }
        }
        close(p1[0]);
        close(p2[1]);
        exit(0);
    } else {
        // parent: write to p1, read from p2, repeat -- and time it
        close(p1[0]);
        close(p2[1]);

        struct timeval start, end;
        gettimeofday(&start, NULL);

        for (int i = 0; i < ROUNDS; i++) {
            if (write(p1[1], &byte, 1) != 1) { fprintf(stderr, "parent write error\n"); exit(1); }
            if (read(p2[0], &byte, 1) != 1) { fprintf(stderr, "parent read error\n"); exit(1); }
        }

        gettimeofday(&end, NULL);
        close(p1[1]);
        close(p2[0]);
        waitpid(pid, NULL, 0);

        double elapsed_usec = (end.tv_sec - start.tv_sec) * 1000000.0 +
                              (end.tv_usec - start.tv_usec);

        // Each "round" involves the parent blocking (switch to child),
        // then the child blocking (switch back to parent) -- i.e.
        // roughly 2 context switches per round trip.
        double switches = ROUNDS * 2.0;
        double per_switch_usec = elapsed_usec / switches;

        printf("Performed %d ping-pong round trips (2 pipes, pinned to CPU 0)\n", ROUNDS);
        printf("Total elapsed time: %.2f microseconds (%.4f seconds)\n",
               elapsed_usec, elapsed_usec / 1e6);
        printf("Estimated context switches: %.0f\n", switches);
        printf("Average cost per context switch: %.4f microseconds (%.1f nanoseconds)\n",
               per_switch_usec, per_switch_usec * 1000);
    }

    return 0;
}
