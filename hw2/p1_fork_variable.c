/*
 * Code Homework - Question 1
 *
 * Write a program that calls fork(). Before calling fork(), have the main
 * process access a variable (x) and set its value to 100. What value is
 * the variable in the child process? What happens to the variable when
 * both the child and parent change the value of x?
 *
 * Answer:
 *   - The child gets x = 100 after fork() because it gets a copy of the parent’s address space. After the fork, the parent and child have their own copies of x, so changing x in one process does not affect the other.
 *
 */
#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int x = 100;
    printf("before fork: x = %d (pid %d)\n", x, (int) getpid());

    int rc = fork();

    if (rc < 0) {
        fprintf(stderr, "fork failed\n");
        return 1;
    } else if (rc == 0) {
        printf("child (pid %d): x = %d\n", (int) getpid(), x);
        x = x + 50;
        printf("child (pid %d): after change, x = %d\n", (int) getpid(), x);
    } else {
        printf("parent (pid %d): x = %d\n", (int) getpid(), x);
        x = x - 50;
        printf("parent (pid %d): after change, x = %d\n", (int) getpid(), x);
    }

    return 0;
}
