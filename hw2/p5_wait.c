/*
 * Code Homework - Question 5
 *
 * Write a program that uses wait() to wait for the child process to
 * finish in the parent. What does wait() return? What happens if you
 * use wait() in the child?
 *
 * When the parent calls `wait(NULL)`, it waits until the child process finishes, and then `wait()` returns the PID of that child.If the child calls `wait()`, it returns `-1` immediately because the child does not have any child processes of its own, so there is nothing for it to wait for.
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>

int main(int argc, char *argv[]) {
    int rc = fork();
    if (rc < 0) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if (rc == 0) {
        // child: has no children
        printf("child (pid %d): about to call wait() on my own (no children)\n", (int) getpid());
        int child_wait_rc = wait(NULL);
        printf("child (pid %d): wait() returned %d, errno = %d (%s)\n",
               (int) getpid(), child_wait_rc, errno, strerror(errno));
    } else {
        // parent: waits for the real child to finish
        int wait_rc = wait(NULL);
        printf("parent (pid %d): my child was pid %d; wait() returned %d\n",
               (int) getpid(), rc, wait_rc);
    }
    return 0;
}
