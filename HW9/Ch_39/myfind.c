// myfind.c - OSTEP Ch39 Homework Q4
// Usage: ./myfind [directory] [-name PATTERN] [-type f|d|l] [-maxdepth N]
//
// Prints every file and directory in the tree rooted at `directory`
// (default: current working directory). Extra options work like find(1):
//   -name PATTERN   only print entries whose name matches the shell glob
//   -type f|d|l     only print regular files / directories / symlinks
//   -maxdepth N     do not descend more than N levels below the start
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <fnmatch.h>
#include <limits.h>
#include <sys/stat.h>
#include <sys/types.h>

static const char *name_pat = NULL;
static char type_filter = 0;
static int max_depth = -1;   // -1 = unlimited

static const char *basename_of(const char *path) {
    const char *slash = strrchr(path, '/');
    return (slash && slash[1] != '\0') ? slash + 1 : path;
}

static int matches(const char *path, const struct stat *sb) {
    if (name_pat && fnmatch(name_pat, basename_of(path), 0) != 0) return 0;
    if (type_filter == 'f' && !S_ISREG(sb->st_mode)) return 0;
    if (type_filter == 'd' && !S_ISDIR(sb->st_mode)) return 0;
    if (type_filter == 'l' && !S_ISLNK(sb->st_mode)) return 0;
    return 1;
}

static void walk(const char *path, int depth) {
    struct stat sb;
    // lstat: do not follow symlinks, so a link to a parent can't loop forever
    if (lstat(path, &sb) != 0) { perror(path); return; }

    if (matches(path, &sb)) printf("%s\n", path);

    if (!S_ISDIR(sb.st_mode)) return;
    if (max_depth >= 0 && depth >= max_depth) return;

    DIR *dp = opendir(path);
    if (dp == NULL) { perror(path); return; }

    struct dirent *d;
    while ((d = readdir(dp)) != NULL) {
        if (strcmp(d->d_name, ".") == 0 || strcmp(d->d_name, "..") == 0)
            continue;
        char child[PATH_MAX];
        size_t len = strlen(path);
        if (len > 0 && path[len - 1] == '/')
            snprintf(child, sizeof(child), "%s%s", path, d->d_name);
        else
            snprintf(child, sizeof(child), "%s/%s", path, d->d_name);
        walk(child, depth + 1);
    }
    closedir(dp);
}

static void usage(const char *prog) {
    fprintf(stderr,
            "usage: %s [directory] [-name PATTERN] [-type f|d|l] [-maxdepth N]\n",
            prog);
    exit(1);
}

int main(int argc, char *argv[]) {
    const char *root = NULL;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-name") == 0 && i + 1 < argc) {
            name_pat = argv[++i];
        } else if (strcmp(argv[i], "-type") == 0 && i + 1 < argc) {
            type_filter = argv[++i][0];
            if (strchr("fdl", type_filter) == NULL) usage(argv[0]);
        } else if (strcmp(argv[i], "-maxdepth") == 0 && i + 1 < argc) {
            max_depth = atoi(argv[++i]);
        } else if (argv[i][0] != '-' && root == NULL) {
            root = argv[i];
        } else {
            usage(argv[0]);
        }
    }
    // Like find(1), print paths relative to "." when no directory is given.
    walk(root ? root : ".", 0);
    return 0;
}
