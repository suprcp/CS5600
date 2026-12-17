/*
 * Code Homework - Question 8
 *
 * Create two children and connect the standard output of one to the
 * standard input of the other, using pipe(). (This is essentially how a
 * shell implements "cmd1 | cmd2".)
 *
 *This example uses a pipe to connect two processes. The first child runs `ls -l`, and the second child runs `wc -l` using the output from the first child as its input.
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    int fds[2];
    if (pipe(fds) < 0) {
        fprintf(stderr, "pipe failed\n");
        exit(1);
    }
    int read_end = fds[0];
    int write_end = fds[1];

    pid_t p1 = fork();
    if (p1 < 0) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if (p1 == 0) {
        close(read_end);
        dup2(write_end, STDOUT_FILENO);
        close(write_end);
        execlp("ls", "ls", "-l", "/mnt/user-data/outputs", NULL);
        fprintf(stderr, "exec ls failed\n");
        exit(1);
    }

    pid_t p2 = fork();
    if (p2 < 0) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if (p2 == 0) {
        close(write_end);
        dup2(read_end, STDIN_FILENO);
        close(read_end);
        execlp("wc", "wc", "-l", NULL);
        fprintf(stderr, "exec wc failed\n");
        exit(1);
    }

    close(read_end);
    close(write_end);
    waitpid(p1, NULL, 0);
    waitpid(p2, NULL, 0);

    printf("parent: both children finished (equivalent to: ls -l ... | wc -l)\n");
    return 0;
}
