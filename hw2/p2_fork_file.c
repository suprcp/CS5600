/*
 * Code Homework - Question 2
 *
 * Write a program that opens a file (with open()) and then calls fork()
 * to create a new process. Can both the child and parent access the file
 * descriptor returned by open()? What happens when they write to the file
 * concurrently?
 *
 *
 * Answer:
 *   Yes, both the parent and child can access the file descriptor after fork(). The child gets a copy of the parent’s file descriptor table, and both file descriptors refer to the same open file. In this program, both the parent and child can write to the file. Since they are running at the same time, the order of their writes is not fixed, so sometimes the parent may write first and sometimes the child may write first. Since the file is opened with O_APPEND, their writes are added to the end of the file instead of overwriting the existing content.
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>

int main(int argc, char *argv[]) {
    // open the file
    int fd = open("./p2_output.txt", O_CREAT | O_WRONLY | O_APPEND, 0644);
    if (fd < 0) {
        fprintf(stderr, "open failed\n");
        exit(1);
    }

    printf("before fork: fd = %d\n", fd);

    int rc = fork();

    if (rc < 0) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if (rc == 0) {
        for (int i = 0; i < 5; i++) {
            char buf[128];
            snprintf(buf, sizeof(buf), "child  (pid %d) writes line %d\n", (int) getpid(), i);
            write(fd, buf, strlen(buf));
        }
    } else {
        for (int i = 0; i < 5; i++) {
            char buf[128];
            snprintf(buf, sizeof(buf), "parent (pid %d) writes line %d\n", (int) getpid(), i);
            write(fd, buf, strlen(buf));
        }
        wait(NULL);
    }

    close(fd);
    return 0;
}
