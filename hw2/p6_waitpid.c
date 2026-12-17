/*
 * Code Homework - Question 6
 *
 * Slight modification of Question 5, using waitpid() instead of wait().
 * When would waitpid() be useful?
 *
 * Answer:`waitpid()` is more flexible than `wait()` because it allows the parent to wait for a specific child process. This is useful when the parent has multiple children and wants to control which child to wait for.It can also use `WNOHANG` to check whether a child has finished without blocking the parent. This is useful when the parent still needs to do other work while checking the child process.
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    pid_t c1 = fork();
    if (c1 == 0) {
        printf("child1 (pid %d): sleeping 1 sec\n", (int) getpid());
        sleep(1);
        printf("child1 (pid %d): done\n", (int) getpid());
        exit(11);
    }

    pid_t c2 = fork();
    if (c2 == 0) {
        printf("child2 (pid %d): exiting immediately\n", (int) getpid());
        exit(22);
    }

    int status;
    pid_t done = waitpid(c2, &status, 0);
    printf("parent: waitpid(c2=%d) returned %d, exit code = %d\n",
           c2, done, WEXITSTATUS(status));

    done = waitpid(c1, &status, 0);
    printf("parent: waitpid(c1=%d) returned %d, exit code = %d\n",
           c1, done, WEXITSTATUS(status));

    return 0;
}
