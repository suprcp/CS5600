/*
 * Code Homework - Question 3
 *
 * Write another program using fork(). The child process should print
 * "hello"; the parent process should print "goodbye". Ensure the child
 * always prints first -- without calling wait() in the parent.
 *
 * The parent and child have separate address spaces after `fork()`, so I cannot use a normal variable to control the order. Instead, I use `mmap()` to create a shared variable before calling `fork()`. The child prints `"hello"` first and then changes the shared variable to 1. The parent keeps checking this variable and only prints `"goodbye"` after it becomes 1. In this way, the child always prints first without using `wait()`.
 *
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>

int main(int argc, char *argv[]) {
    // shared memory flag, visible to both parent and child after fork()
    volatile int *ready = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE,
                                MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (ready == MAP_FAILED) {
        fprintf(stderr, "mmap failed\n");
        exit(1);
    }
    *ready = 0;

    int rc = fork();
    if (rc < 0) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if (rc == 0) {
        // child
        printf("hello\n");
        *ready = 1;   // signal parent that we're done
    } else {
        while (*ready == 0) {
            ;
        }
        printf("goodbye\n");
    }

    munmap((void *) ready, sizeof(int));
    return 0;
}
