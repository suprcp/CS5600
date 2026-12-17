/*
 * Code Homework - Question 4
 *
 * Write a program that calls fork() and then some form of exec() to run
 * /bin/ls. Try all the Linux variants: execl(), execle(), execlp(),
 * execv(), execvp(), execvpe(). Why so many variants?
 *
 *
 * There are different versions of `exec()` because they provide different ways to pass arguments, find the program, and set the environment.
     - `l` means the arguments are passed as a list.
     - `v` means the arguments are passed as an array.
     - `p` means the program can be found using `PATH`, so we do not need to provide the full path.
     - `e` means we can provide a specific environment instead of using the current one.

     For example, `execl()` uses a list of arguments, while `execv()` uses an array. `execlp()` and `execvp()` can find the program through `PATH`. `execle()` and `execvpe()` also allow us to provide the environment.So there are multiple versions because we may need different combinations depending on how we want to run the program.
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

extern char **environ; // process's current environment

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s <execl|execle|execlp|execv|execvp|execvpe>\n", argv[0]);
        exit(1);
    }
    char *which = argv[1];

    int rc = fork();
    if (rc < 0) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if (rc == 0) {
        // child: exec one of the variants
        char *my_argv[] = {"ls", "-l", "/mnt/user-data/outputs", NULL};
        char *my_envp[] = {"MY_VAR=hello", NULL};

        if (strcmp(which, "execl") == 0) {
            execl("/bin/ls", "ls", "-l", "/mnt/user-data/outputs", NULL);
        } else if (strcmp(which, "execle") == 0) {
            execle("/bin/ls", "ls", "-l", "/mnt/user-data/outputs", NULL, my_envp);
        } else if (strcmp(which, "execlp") == 0) {
            execlp("ls", "ls", "-l", "/mnt/user-data/outputs", NULL);
        } else if (strcmp(which, "execv") == 0) {
            execv("/bin/ls", my_argv);
        } else if (strcmp(which, "execvp") == 0) {
            execvp("ls", my_argv);
        } else if (strcmp(which, "execvpe") == 0) {
            execvpe("ls", my_argv, my_envp);
        } else {
            fprintf(stderr, "unknown variant: %s\n", which);
            exit(1);
        }
        // only reached if exec failed
        fprintf(stderr, "exec failed\n");
        exit(1);
    } else {
        // parent
        wait(NULL);
        printf("(parent) child using %s finished\n", which);
    }

    return 0;
}
