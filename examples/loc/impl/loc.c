#include "loc.h"

#include <dirent.h>
#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

struct batt_Cli {
    int argc;
    char **argv;
};

struct batt_Fs {
    char **paths;
    size_t path_count;
    size_t path_cap;
};

static void fs_clear_paths(batt_Fs *fs) {
    for (size_t i = 0; i < fs->path_count; i++) {
        free(fs->paths[i]);
    }
    free(fs->paths);
    fs->paths = NULL;
    fs->path_count = 0;
    fs->path_cap = 0;
}

static void fs_push_path(batt_Fs *fs, const char *p) {
    if (fs->path_count == fs->path_cap) {
        size_t new_cap = fs->path_cap == 0 ? 16 : fs->path_cap * 2;
        char **next = realloc(fs->paths, new_cap * sizeof(char *));
        if (next == NULL) {
            return;
        }
        fs->paths = next;
        fs->path_cap = new_cap;
    }
    char *copy = strdup(p);
    if (copy != NULL) {
        fs->paths[fs->path_count++] = copy;
    }
}

static void fs_walk(batt_Fs *fs, const char *path) {
    struct stat st;
    if (stat(path, &st) != 0) {
        fs_push_path(fs, path);
        return;
    }
    if (S_ISREG(st.st_mode)) {
        fs_push_path(fs, path);
        return;
    }
    if (!S_ISDIR(st.st_mode)) {
        return;
    }
    DIR *dir = opendir(path);
    if (dir == NULL) {
        return;
    }
    struct dirent *ent;
    while ((ent = readdir(dir)) != NULL) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0 ||
            strcmp(ent->d_name, ".git") == 0 || strcmp(ent->d_name, "tmp") == 0) {
            continue;
        }
        size_t plen = strlen(path);
        size_t nlen = strlen(ent->d_name);
        bool has_slash = plen > 0 && path[plen - 1] == '/';
        char *child = malloc(plen + (has_slash ? 0 : 1) + nlen + 1);
        if (child == NULL) {
            continue;
        }
        memcpy(child, path, plen);
        size_t off = plen;
        if (!has_slash) {
            child[off++] = '/';
        }
        memcpy(child + off, ent->d_name, nlen + 1);
        fs_walk(fs, child);
        free(child);
    }
    closedir(dir);
}

batt_ArgCount batt_Cli_arg_count(batt_arena *arena, const batt_Cli *cli) {
    (void)arena;
    return cli->argc > 1 ? (batt_ArgCount)(cli->argc - 1) : 0;
}

batt_text batt_Cli_arg(batt_arena *arena, const batt_Cli *cli, batt_ArgIndex index) {
    (void)arena;
    if (index < 0 || index >= batt_Cli_arg_count(arena, cli)) {
        static const uint8_t empty[] = "";
        return (batt_text){ .ptr = empty, .len = 0 };
    }
    const char *s = cli->argv[index + 1];
    return (batt_text){
        .ptr = (const uint8_t *)s,
        .len = strlen(s),
    };
}

void batt_Cli_print_header(batt_arena *arena, batt_Cli *cli) {
    (void)arena;
    (void)cli;
    printf("%-10s %6s %8s %8s %8s %8s\n", "Language", "Files", "Code", "Blank", "Comment", "Total");
    printf("--------------------------------------------------------\n");
}

void batt_Cli_print_stats(batt_arena *arena, batt_Cli *cli, batt_text label, batt_FileCount files, batt_FileStats stats) {
    (void)arena;
    (void)cli;
    int64_t total = stats.code + stats.blank + stats.comment;
    printf("%-10.*s %6" PRId64 " %8" PRId64 " %8" PRId64 " %8" PRId64 " %8" PRId64 "\n",
           (int)label.len, (const char *)label.ptr, files, stats.code, stats.blank, stats.comment, total);
}

void batt_Cli_eprintln(batt_arena *arena, batt_Cli *cli, batt_text line) {
    (void)arena;
    (void)cli;
    if (line.len > 0) {
        fwrite(line.ptr, 1, line.len, stderr);
    }
    fputc('\n', stderr);
}

batt_FileCount batt_Fs_collect(batt_arena *arena, batt_Fs *fs, batt_text path) {
    (void)arena;
    fs_clear_paths(fs);
    char *cpath = malloc(path.len + 1);
    if (cpath == NULL) {
        return 0;
    }
    if (path.len > 0) {
        memcpy(cpath, path.ptr, path.len);
    }
    cpath[path.len] = '\0';
    fs_walk(fs, cpath);
    free(cpath);
    return (batt_FileCount)fs->path_count;
}

batt_text batt_Fs_collected_path(batt_arena *arena, const batt_Fs *fs, batt_ArgIndex index) {
    (void)arena;
    if (index < 0 || (size_t)index >= fs->path_count) {
        static const uint8_t empty[] = "";
        return (batt_text){ .ptr = empty, .len = 0 };
    }
    const char *p = fs->paths[index];
    return (batt_text){ .ptr = (const uint8_t *)p, .len = strlen(p) };
}

batt_ReadResult batt_Fs_read_file(batt_arena *arena, batt_Fs *fs, batt_text path) {
    (void)fs;
    char *cpath = malloc(path.len + 1);
    if (cpath == NULL) {
        return (batt_ReadResult){ .tag = batt_ReadResult_tag_IoError };
    }
    if (path.len > 0) {
        memcpy(cpath, path.ptr, path.len);
    }
    cpath[path.len] = '\0';

    FILE *fp = fopen(cpath, "rb");
    free(cpath);
    if (fp == NULL) {
        if (errno == ENOENT) {
            return (batt_ReadResult){ .tag = batt_ReadResult_tag_NotFound };
        }
        return (batt_ReadResult){ .tag = batt_ReadResult_tag_IoError };
    }

    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return (batt_ReadResult){ .tag = batt_ReadResult_tag_IoError };
    }
    long size = ftell(fp);
    if (size < 0 || fseek(fp, 0, SEEK_SET) != 0) {
        fclose(fp);
        return (batt_ReadResult){ .tag = batt_ReadResult_tag_IoError };
    }

    if (size == 0) {
        fclose(fp);
        static const uint8_t empty[] = "";
        return (batt_ReadResult){
            .tag = batt_ReadResult_tag_Ok,
            .data = { .Ok = { .ptr = empty, .len = 0 } },
        };
    }

    uint8_t *buf = (uint8_t *)batt_arena_alloc(arena, (size_t)size, 1);
    size_t nread = fread(buf, 1, (size_t)size, fp);
    fclose(fp);
    if (nread != (size_t)size) {
        return (batt_ReadResult){ .tag = batt_ReadResult_tag_IoError };
    }

    return (batt_ReadResult){
        .tag = batt_ReadResult_tag_Ok,
        .data = { .Ok = { .ptr = buf, .len = nread } },
    };
}

int main(int argc, char **argv) {
    batt_arena arena = batt_arena_init_growable(64 * 1024);
    batt_Cli cli = { .argc = argc, .argv = argv };
    batt_Fs fs = {0};
    batt_LocStatus status = batt_loc_main(&arena, &cli, &fs);
    fs_clear_paths(&fs);
    batt_arena_destroy(&arena);
    return (int)status;
}
