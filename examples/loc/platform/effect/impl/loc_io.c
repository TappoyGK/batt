#include "eff_loc_io.h"

#include <dirent.h>
#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

struct batt_loc_io_Cli {
    int argc;
    char **argv;
};

struct batt_loc_io_Fs {
    char **paths;
    size_t path_count;
    size_t path_cap;
};

static void fs_clear_paths(batt_loc_io_Fs *fs) {
    for (size_t i = 0; i < fs->path_count; i++) {
        free(fs->paths[i]);
    }
    free((void *)fs->paths);
    fs->paths = nullptr;
    fs->path_count = 0;
    fs->path_cap = 0;
}

batt_loc_io_Cli *batt_loc_io_cli_create(int argc, char **argv) {
    batt_loc_io_Cli *cli = (batt_loc_io_Cli *)malloc(sizeof(batt_loc_io_Cli));
    if (cli == nullptr) {
        abort();
    }
    cli->argc = argc;
    cli->argv = argv;
    return cli;
}

void batt_loc_io_cli_destroy(batt_loc_io_Cli *cli) {
    free(cli);
}

batt_loc_io_Fs *batt_loc_io_fs_create() {
    batt_loc_io_Fs *fs = (batt_loc_io_Fs *)calloc(1, sizeof(batt_loc_io_Fs));
    if (fs == nullptr) {
        abort();
    }
    return fs;
}

void batt_loc_io_fs_destroy(batt_loc_io_Fs *fs) {
    if (fs == nullptr) {
        return;
    }
    fs_clear_paths(fs);
    free(fs);
}

static void fs_push_path(batt_loc_io_Fs *fs, const char *p) {
    if (fs->path_count == fs->path_cap) {
        size_t new_cap = fs->path_cap == 0 ? 16 : fs->path_cap * 2;
        char **next = (char **)realloc((void *)fs->paths, new_cap * sizeof(char *));
        if (next == nullptr) {
            return;
        }
        fs->paths = next;
        fs->path_cap = new_cap;
    }
    char *copy = strdup(p);
    if (copy != nullptr) {
        fs->paths[fs->path_count++] = copy;
    }
}

static void fs_walk(batt_loc_io_Fs *fs, const char *path) {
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
    if (dir == nullptr) {
        return;
    }
    const struct dirent *ent = nullptr;
    while ((ent = readdir(dir)) != nullptr) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0 ||
            strcmp(ent->d_name, ".git") == 0 || strcmp(ent->d_name, "tmp") == 0) {
            continue;
        }
        size_t plen = strlen(path);
        size_t nlen = strlen(ent->d_name);
        bool has_slash = plen > 0 && path[plen - 1] == '/';
        char *child = (char *)malloc(plen + (has_slash ? 0 : 1) + nlen + 1);
        if (child == nullptr) {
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

batt_loc_io_ArgCount batt_loc_io_Cli_arg_count(batt_arena *, const batt_loc_io_Cli *self) {
    return self->argc > 1 ? (batt_loc_io_ArgCount)(self->argc - 1) : 0;
}

batt_text batt_loc_io_Cli_arg(batt_arena *arena, const batt_loc_io_Cli *self, batt_loc_io_ArgIndex index) {
    if (index < 0 || index >= batt_loc_io_Cli_arg_count(arena, self)) {
        return BATT_TEXT("");
    }
    return batt_text_from_cstr(self->argv[index + 1]);
}

void batt_loc_io_Cli_print_header(batt_arena *, batt_loc_io_Cli *) {
    printf("%-10s %6s %8s %8s %8s %8s\n", "Language", "Files", "Code", "Blank", "Comment", "Total");
    printf("--------------------------------------------------------\n");
}

void batt_loc_io_Cli_print_stats(batt_arena *, batt_loc_io_Cli *, batt_text label, batt_loc_io_FileCount files, batt_loc_io_FileStats stats) {
    int64_t total = stats.code + stats.blank + stats.comment;
    printf("%-10.*s %6" PRId64 " %8" PRId64 " %8" PRId64 " %8" PRId64 " %8" PRId64 "\n",
           (int)label.len, (const char *)label.ptr, files, stats.code, stats.blank, stats.comment, total);
}

void batt_loc_io_Cli_eprintln(batt_arena *, batt_loc_io_Cli *, batt_text line) {
    if (line.len > 0) {
        fwrite(line.ptr, 1, line.len, stderr);
    }
    fputc('\n', stderr);
}

batt_loc_io_FileCount batt_loc_io_Fs_collect(batt_arena *, batt_loc_io_Fs *self, batt_text path) {
    fs_clear_paths(self);
    char *cpath = (char *)malloc(path.len + 1);
    if (cpath == nullptr) {
        return 0;
    }
    if (path.len > 0) {
        memcpy(cpath, path.ptr, path.len);
    }
    cpath[path.len] = '\0';
    fs_walk(self, cpath);
    free(cpath);
    return (batt_loc_io_FileCount)self->path_count;
}

batt_text batt_loc_io_Fs_collected_path(batt_arena *, const batt_loc_io_Fs *self, batt_loc_io_ArgIndex index) {
    if (index < 0 || (size_t)index >= self->path_count) {
        return BATT_TEXT("");
    }
    return batt_text_from_cstr(self->paths[index]);
}

batt_loc_io_ReadResult batt_loc_io_Fs_read_file(batt_arena *arena, batt_loc_io_Fs *, batt_text path) {
    char *cpath = (char *)malloc(path.len + 1);
    if (cpath == nullptr) {
        return (batt_loc_io_ReadResult){ .tag = batt_loc_io_ReadResult_tag_IoError };
    }
    if (path.len > 0) {
        memcpy(cpath, path.ptr, path.len);
    }
    cpath[path.len] = '\0';

    FILE *fp = fopen(cpath, "rb");
    free(cpath);
    if (fp == nullptr) {
        if (errno == ENOENT) {
            return (batt_loc_io_ReadResult){ .tag = batt_loc_io_ReadResult_tag_NotFound };
        }
        return (batt_loc_io_ReadResult){ .tag = batt_loc_io_ReadResult_tag_IoError };
    }

    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return (batt_loc_io_ReadResult){ .tag = batt_loc_io_ReadResult_tag_IoError };
    }
    long size = ftell(fp);
    if (size < 0 || fseek(fp, 0, SEEK_SET) != 0) {
        fclose(fp);
        return (batt_loc_io_ReadResult){ .tag = batt_loc_io_ReadResult_tag_IoError };
    }

    if (size == 0) {
        fclose(fp);
        return (batt_loc_io_ReadResult){
            .tag = batt_loc_io_ReadResult_tag_Ok,
            .data = { .Ok = BATT_TEXT("") },
        };
    }

    uint8_t *buf = (uint8_t *)batt_arena_alloc(arena, (size_t)size, 1);
    size_t nread = fread(buf, 1, (size_t)size, fp);
    fclose(fp);
    if (nread != (size_t)size) {
        return (batt_loc_io_ReadResult){ .tag = batt_loc_io_ReadResult_tag_IoError };
    }

    return (batt_loc_io_ReadResult){
        .tag = batt_loc_io_ReadResult_tag_Ok,
        .data = { .Ok = batt_text_from_bytes(buf, nread) },
    };
}
