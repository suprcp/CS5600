// myls.c - OSTEP Ch39 Homework Q2
// Usage: ./myls [-l] [directory]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <unistd.h>
#include <limits.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <pwd.h>
#include <grp.h>

static void perm_string(mode_t m, char *out) {
    out[0] = S_ISDIR(m) ? 'd' : S_ISLNK(m) ? 'l' : S_ISCHR(m) ? 'c' :
             S_ISBLK(m) ? 'b' : S_ISFIFO(m) ? 'p' : S_ISSOCK(m) ? 's' : '-';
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

static void print_long(const char *dir, const char *name) {
    char path[PATH_MAX + 256];
    snprintf(path, sizeof(path), "%s/%s", dir, name);

    struct stat sb;
    if (lstat(path, &sb) != 0) {
        perror(path);
        return;
    }
    char perms[11];
    perm_string(sb.st_mode, perms);

    struct passwd *pw = getpwuid(sb.st_uid);
    struct group  *gr = getgrgid(sb.st_gid);
    char owner[32], group[32];
    if (pw) snprintf(owner, sizeof(owner), "%s", pw->pw_name);
    else    snprintf(owner, sizeof(owner), "%u", (unsigned) sb.st_uid);
    if (gr) snprintf(group, sizeof(group), "%s", gr->gr_name);
    else    snprintf(group, sizeof(group), "%u", (unsigned) sb.st_gid);

    char tbuf[32];
    strftime(tbuf, sizeof(tbuf), "%b %e %H:%M", localtime(&sb.st_mtime));

    printf("%s %3lu %-8s %-8s %8lld %s %s",
           perms, (unsigned long) sb.st_nlink, owner, group,
           (long long) sb.st_size, tbuf, name);

    if (S_ISLNK(sb.st_mode)) {
        char target[PATH_MAX];
        ssize_t n = readlink(path, target, sizeof(target) - 1);
        if (n >= 0) {
            target[n] = '\0';
            printf(" -> %s", target);
        }
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    int long_fmt = 0;
    const char *dir = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-l") == 0) long_fmt = 1;
        else if (dir == NULL)           dir = argv[i];
        else {
            fprintf(stderr, "usage: %s [-l] [directory]\n", argv[0]);
            return 1;
        }
    }

    char cwd[PATH_MAX];
    if (dir == NULL) {
        if (getcwd(cwd, sizeof(cwd)) == NULL) {
            perror("getcwd");
            return 1;
        }
        dir = cwd;
    }

    DIR *dp = opendir(dir);
    if (dp == NULL) {
        perror(dir);
        return 1;
    }

    struct dirent *d;
    while ((d = readdir(dp)) != NULL) {
        if (long_fmt) print_long(dir, d->d_name);
        else          printf("%s\n", d->d_name);
    }
    closedir(dp);
    return 0;
}
