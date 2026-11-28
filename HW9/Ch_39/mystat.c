// mystat.c - OSTEP Ch39 Homework Q1
// Usage: ./mystat <file-or-directory> [more ...]
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <pwd.h>
#include <grp.h>

static const char *file_type(mode_t m) {
    if (S_ISREG(m))  return "regular file";
    if (S_ISDIR(m))  return "directory";
    if (S_ISLNK(m))  return "symbolic link";
    if (S_ISCHR(m))  return "character device";
    if (S_ISBLK(m))  return "block device";
    if (S_ISFIFO(m)) return "FIFO/pipe";
    if (S_ISSOCK(m)) return "socket";
    return "unknown";
}

static void perm_string(mode_t m, char *out) {
    out[0] = S_ISDIR(m) ? 'd' : S_ISLNK(m) ? 'l' : '-';
    out[1] = (m & S_IRUSR) ? 'r' : '-';
    out[2] = (m & S_IWUSR) ? 'w' : '-';
    out[3] = (m & S_IXUSR) ? 'x' : '-';
    out[4] = (m & S_IRGRP) ? 'r' : '-';
    out[5] = (m & S_IWGRP) ? 'w' : '-';
    out[6] = (m & S_IXGRP) ? 'x' : '-';
    out[7] = (m & S_IROTH) ? 'r' : '-';
    out[8] = (m & S_IWOTH) ? 'w' : '-';
    out[9] = (m & S_IXOTH) ? 'x' : '-';
    out[10] = '\0';
}

static void print_time(const char *label, time_t t) {
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&t));
    printf("  %-8s %s\n", label, buf);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <file> [file ...]\n", argv[0]);
        return 1;
    }
    int status = 0;
    for (int i = 1; i < argc; i++) {
        struct stat sb;
        // lstat so that a symlink itself is reported, like the real stat(1)
        if (lstat(argv[i], &sb) != 0) {
            perror(argv[i]);
            status = 1;
            continue;
        }
        char perms[11];
        perm_string(sb.st_mode, perms);
        struct passwd *pw = getpwuid(sb.st_uid);
        struct group  *gr = getgrgid(sb.st_gid);

        printf("  File:    %s\n", argv[i]);
        printf("  Type:    %s\n", file_type(sb.st_mode));
        printf("  Size:    %lld bytes\n", (long long) sb.st_size);
        printf("  Blocks:  %lld (512-byte units)\n", (long long) sb.st_blocks);
        printf("  IO Blk:  %ld\n", (long) sb.st_blksize);
        printf("  Device:  %lu\n", (unsigned long) sb.st_dev);
        printf("  Inode:   %lu\n", (unsigned long) sb.st_ino);
        printf("  Links:   %lu\n", (unsigned long) sb.st_nlink);
        printf("  Access:  (%04o/%s)\n", (unsigned) (sb.st_mode & 07777), perms);
        printf("  Uid:     %u (%s)\n", (unsigned) sb.st_uid, pw ? pw->pw_name : "?");
        printf("  Gid:     %u (%s)\n", (unsigned) sb.st_gid, gr ? gr->gr_name : "?");
        print_time("Access:", sb.st_atime);
        print_time("Modify:", sb.st_mtime);
        print_time("Change:", sb.st_ctime);
        if (i + 1 < argc) printf("\n");
    }
    return status;
}
