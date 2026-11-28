// mytail.c - OSTEP Ch39 Homework Q3
// Usage: ./mytail -n file      (e.g. ./mytail -5 notes.txt)
//
// Efficient: seeks to the end of the file and reads backwards block by
// block, counting newlines, instead of reading the whole file from the start.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define BUFSZ 4096

int main(int argc, char *argv[]) {
    if (argc != 3 || argv[1][0] != '-') {
        fprintf(stderr, "usage: %s -n file\n", argv[0]);
        return 1;
    }
    char *end;
    long n = strtol(argv[1] + 1, &end, 10);
    if (*end != '\0' || n < 0) {
        fprintf(stderr, "invalid line count: %s\n", argv[1]);
        return 1;
    }

    int fd = open(argv[2], O_RDONLY);
    if (fd < 0) { perror(argv[2]); return 1; }

    struct stat sb;
    if (fstat(fd, &sb) != 0) { perror("fstat"); close(fd); return 1; }
    off_t size = sb.st_size;
    if (n == 0 || size == 0) { close(fd); return 0; }

    char buf[BUFSZ];

    // If the file ends with '\n', that newline terminates the last line;
    // it is not a line separator we should count.
    off_t scan_end = size;
    if (lseek(fd, size - 1, SEEK_SET) < 0 || read(fd, buf, 1) != 1) {
        perror("read"); close(fd); return 1;
    }
    if (buf[0] == '\n') scan_end = size - 1;

    // Walk backwards in BUFSZ chunks looking for the n-th newline.
    off_t start = 0;          // offset of the first byte to print
    off_t pos = scan_end;
    long count = 0;
    int found = 0;
    while (pos > 0 && !found) {
        off_t chunk = pos < BUFSZ ? pos : BUFSZ;
        pos -= chunk;
        if (lseek(fd, pos, SEEK_SET) < 0) { perror("lseek"); close(fd); return 1; }
        ssize_t got = read(fd, buf, chunk);
        if (got != chunk) { perror("read"); close(fd); return 1; }
        for (off_t i = chunk - 1; i >= 0; i--) {
            if (buf[i] == '\n' && ++count == n) {
                start = pos + i + 1;
                found = 1;
                break;
            }
        }
    }
    // If fewer than n lines exist, start stays 0 and we print the whole file.

    // Print from start to end of file.
    if (lseek(fd, start, SEEK_SET) < 0) { perror("lseek"); close(fd); return 1; }
    ssize_t r;
    while ((r = read(fd, buf, BUFSZ)) > 0) {
        if (write(STDOUT_FILENO, buf, r) != r) { perror("write"); break; }
    }
    close(fd);
    return 0;
}
