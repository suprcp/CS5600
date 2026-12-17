/*
 * Code Homework - Question 7
 *
 * Create a child process; in the child, close standard output
 * (STDOUT_FILENO). What happens if the child calls printf() afterward?
 *
 * Answer:
 *  Nothing will be printed to the terminal because stdout (fd 1) has been closed. printf() cannot write its output, so the text is simply lost.
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    int rc = fork();
    if (rc < 0) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if (rc == 0) {
        // child
        close(STDOUT_FILENO);

        int printf_rc = printf("this should NOT appear on the terminal\n");
        fflush(stdout); // force the buffer out now so we can see the failure
        fprintf(stderr, "child: printf() returned %d, errno = %d (%s)\n",
                printf_rc, errno, strerror(errno));
    } else {
        int status;
        wait(&status);
        printf("parent: child finished\n");
    }
    return 0;
}
