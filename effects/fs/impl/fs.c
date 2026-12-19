#define _POSIX_C_SOURCE 200809L
#define _DARWIN_C_SOURCE 1

#include "eff_fs.h"

#include <dirent.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

struct batt_fs_Fs {
    int unused;
};

static char *fs_text_to_cstr(batt_text t) {
    char *buf = (char *)malloc(t.len + 1);
    if (buf == nullptr) {
        return nullptr;
    }
    if (t.len > 0) {
        memcpy(buf, t.ptr, t.len);
    }
    buf[t.len] = '\0';
    return buf;
}

batt_fs_Fs *batt_fs_create() {
    batt_fs_Fs *fs = (batt_fs_Fs *)calloc(1, sizeof(batt_fs_Fs));
    if (fs == nullptr) {
        abort();
    }
    return fs;
}

void batt_fs_destroy(batt_fs_Fs *fs) {
    free(fs);
}

batt_fs_PathKind batt_fs_Fs_stat(batt_arena *, const batt_fs_Fs *, batt_text path) {
    char *cpath = fs_text_to_cstr(path);
    if (cpath == nullptr) {
        return batt_fs_PathKind_Missing;
    }
    struct stat st;
    int rc = stat(cpath, &st);
    free(cpath);
    if (rc != 0) {
        return batt_fs_PathKind_Missing;
    }
    if (S_ISREG(st.st_mode)) {
        return batt_fs_PathKind_File;
    }
    if (S_ISDIR(st.st_mode)) {
        return batt_fs_PathKind_Dir;
    }
    return batt_fs_PathKind_Other;
}

batt_fs_ReadResult batt_fs_Fs_read_file(batt_arena *arena, batt_fs_Fs *, batt_text path) {
    char *cpath = fs_text_to_cstr(path);
    if (cpath == nullptr) {
        return (batt_fs_ReadResult){ .tag = batt_fs_ReadResult_tag_IoError };
    }
    FILE *fp = fopen(cpath, "rb");
    free(cpath);
    if (fp == nullptr) {
        if (errno == ENOENT) {
            return (batt_fs_ReadResult){ .tag = batt_fs_ReadResult_tag_NotFound };
        }
        return (batt_fs_ReadResult){ .tag = batt_fs_ReadResult_tag_IoError };
    }
    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return (batt_fs_ReadResult){ .tag = batt_fs_ReadResult_tag_IoError };
    }
    long size = ftell(fp);
    if (size < 0 || fseek(fp, 0, SEEK_SET) != 0) {
        fclose(fp);
        return (batt_fs_ReadResult){ .tag = batt_fs_ReadResult_tag_IoError };
    }
    if (size == 0) {
        fclose(fp);
        return (batt_fs_ReadResult){
            .tag = batt_fs_ReadResult_tag_Ok,
            .data = { .Ok = BATT_TEXT("") },
        };
    }
    uint8_t *buf = (uint8_t *)batt_arena_alloc(arena, (size_t)size, 1);
    size_t nread = fread(buf, 1, (size_t)size, fp);
    fclose(fp);
    if (nread != (size_t)size) {
        return (batt_fs_ReadResult){ .tag = batt_fs_ReadResult_tag_IoError };
    }
    return (batt_fs_ReadResult){
        .tag = batt_fs_ReadResult_tag_Ok,
        .data = { .Ok = batt_text_from_bytes(buf, nread) },
    };
}

batt_fs_IoStatus batt_fs_Fs_write_file(batt_arena *, batt_fs_Fs *, batt_text path, batt_text content) {
    char *cpath = fs_text_to_cstr(path);
    if (cpath == nullptr) {
        return batt_fs_IoStatus_Err;
    }
    FILE *fp = fopen(cpath, "wb");
    free(cpath);
    if (fp == nullptr) {
        return batt_fs_IoStatus_Err;
    }
    if (content.len > 0) {
        size_t written = fwrite(content.ptr, 1, content.len, fp);
        if (written != content.len) {
            fclose(fp);
            return batt_fs_IoStatus_Err;
        }
    }
    if (fclose(fp) != 0) {
        return batt_fs_IoStatus_Err;
    }
    return batt_fs_IoStatus_Ok;
}

static int cmp_cstr_ptr(const void *a, const void *b) {
    const char *sa = *(const char *const *)a;
    const char *sb = *(const char *const *)b;
    return strcmp(sa, sb);
}

batt_fs_DirListResult batt_fs_Fs_list_dir(batt_arena *arena, batt_fs_Fs *, batt_text path) {
    char *cpath = fs_text_to_cstr(path);
    if (cpath == nullptr) {
        return (batt_fs_DirListResult){ .tag = batt_fs_DirListResult_tag_IoError };
    }
    DIR *dir = opendir(cpath);
    free(cpath);
    if (dir == nullptr) {
        if (errno == ENOENT) {
            return (batt_fs_DirListResult){ .tag = batt_fs_DirListResult_tag_NotFound };
        }
        return (batt_fs_DirListResult){ .tag = batt_fs_DirListResult_tag_IoError };
    }
    char **names = nullptr;
    size_t count = 0;
    size_t cap = 0;
    const struct dirent *ent = nullptr;
    while ((ent = readdir(dir)) != nullptr) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) {
            continue;
        }
        if (count == cap) {
            size_t next_cap = cap == 0 ? 16 : cap * 2;
            char **next = (char **)realloc((void *)names, next_cap * sizeof(char *));
            if (next == nullptr) {
                for (size_t i = 0; i < count; i++) {
                    free(names[i]);
                }
                free((void *)names);
                closedir(dir);
                return (batt_fs_DirListResult){ .tag = batt_fs_DirListResult_tag_IoError };
            }
            names = next;
            cap = next_cap;
        }
        char *dup = strdup(ent->d_name);
        if (dup == nullptr) {
            for (size_t i = 0; i < count; i++) {
                free(names[i]);
            }
            free((void *)names);
            closedir(dir);
            return (batt_fs_DirListResult){ .tag = batt_fs_DirListResult_tag_IoError };
        }
        names[count++] = dup;
    }
    closedir(dir);

    if (count > 1) {
        qsort((void *)names, count, sizeof(char *), cmp_cstr_ptr);
    }

    batt_slice_hdr_text *out = BATT_ARENA_NEW(arena, batt_slice_hdr_text);
    batt_text *items = nullptr;
    if (count > 0) {
        items = (batt_text *)batt_arena_alloc(arena, count * sizeof(batt_text), alignof(batt_text));
        for (size_t i = 0; i < count; i++) {
            items[i] = batt_arena_copy_text(arena, names[i], strlen(names[i]));
            free(names[i]);
        }
        batt_arena_record_slice_span(arena, items, count * sizeof(batt_text));
    }
    *out = (batt_slice_hdr_text){ .ptr = items, .len = count, .cap = count };
    free((void *)names);
    return (batt_fs_DirListResult){
        .tag = batt_fs_DirListResult_tag_Ok,
        .data = { .Ok = out },
    };
}

batt_fs_IoStatus batt_fs_Fs_mkdir_all(batt_arena *, batt_fs_Fs *, batt_text path) {
    char *cpath = fs_text_to_cstr(path);
    if (cpath == nullptr || cpath[0] == '\0') {
        free(cpath);
        return batt_fs_IoStatus_Err;
    }
    size_t len = strlen(cpath);
    for (size_t i = 1; i < len; i++) {
        if (cpath[i] == '/') {
            cpath[i] = '\0';
            if (mkdir(cpath, 0755) != 0 && errno != EEXIST) {
                free(cpath);
                return batt_fs_IoStatus_Err;
            }
            cpath[i] = '/';
        }
    }
    if (mkdir(cpath, 0755) != 0 && errno != EEXIST) {
        free(cpath);
        return batt_fs_IoStatus_Err;
    }
    free(cpath);
    return batt_fs_IoStatus_Ok;
}

batt_fs_PathResult batt_fs_Fs_mkdir_temp(batt_arena *arena, batt_fs_Fs *, batt_text prefix) {
    const char *tmp = getenv("TMPDIR");
    if (tmp == nullptr || tmp[0] == '\0') {
        tmp = "/tmp";
    }
    size_t tlen = strlen(tmp);
    while (tlen > 1 && tmp[tlen - 1] == '/') {
        tlen--;
    }
    size_t total = tlen + 1 + prefix.len + 6 + 1;
    char *tmpl = (char *)malloc(total);
    if (tmpl == nullptr) {
        return (batt_fs_PathResult){ .tag = batt_fs_PathResult_tag_IoError };
    }
    memcpy(tmpl, tmp, tlen);
    size_t off = tlen;
    tmpl[off++] = '/';
    if (prefix.len > 0) {
        memcpy(tmpl + off, prefix.ptr, prefix.len);
        off += prefix.len;
    }
    memcpy(tmpl + off, "XXXXXX", 7);

    const char *created = mkdtemp(tmpl);
    if (created == nullptr) {
        free(tmpl);
        return (batt_fs_PathResult){ .tag = batt_fs_PathResult_tag_IoError };
    }
    batt_text res = batt_arena_copy_text(arena, created, strlen(created));
    free(tmpl);
    return (batt_fs_PathResult){
        .tag = batt_fs_PathResult_tag_Ok,
        .data = { .Ok = res },
    };
}

static int remove_tree(const char *path) {
    struct stat st;
    if (lstat(path, &st) != 0) {
        return errno == ENOENT ? 0 : -1;
    }
    if (!S_ISDIR(st.st_mode)) {
        return unlink(path);
    }
    DIR *dir = opendir(path);
    if (dir == nullptr) {
        return -1;
    }
    int err = 0;
    const struct dirent *ent = nullptr;
    while ((ent = readdir(dir)) != nullptr) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) {
            continue;
        }
        size_t plen = strlen(path);
        size_t nlen = strlen(ent->d_name);
        char *child = (char *)malloc(plen + 1 + nlen + 1);
        if (child == nullptr) {
            err = -1;
            break;
        }
        memcpy(child, path, plen);
        child[plen] = '/';
        memcpy(child + plen + 1, ent->d_name, nlen + 1);
        if (remove_tree(child) != 0) {
            err = -1;
        }
        free(child);
    }
    closedir(dir);
    if (err != 0) {
        return -1;
    }
    return rmdir(path);
}

batt_fs_IoStatus batt_fs_Fs_remove_all(batt_arena *, batt_fs_Fs *, batt_text path) {
    char *cpath = fs_text_to_cstr(path);
    if (cpath == nullptr) {
        return batt_fs_IoStatus_Err;
    }
    int rc = remove_tree(cpath);
    free(cpath);
    return rc == 0 ? batt_fs_IoStatus_Ok : batt_fs_IoStatus_Err;
}

batt_fs_PathResult batt_fs_Fs_cwd(batt_arena *arena, const batt_fs_Fs *) {
    char buf[PATH_MAX];
    if (getcwd(buf, sizeof(buf)) == nullptr) {
        return (batt_fs_PathResult){ .tag = batt_fs_PathResult_tag_IoError };
    }
    batt_text res = batt_arena_copy_text(arena, buf, strlen(buf));
    return (batt_fs_PathResult){
        .tag = batt_fs_PathResult_tag_Ok,
        .data = { .Ok = res },
    };
}

batt_fs_PathResult batt_fs_Fs_abs_path(batt_arena *arena, const batt_fs_Fs *, batt_text path) {
    char *cpath = fs_text_to_cstr(path);
    if (cpath == nullptr) {
        return (batt_fs_PathResult){ .tag = batt_fs_PathResult_tag_IoError };
    }
    char resolved[PATH_MAX];
    if (realpath(cpath, resolved) != nullptr) {
        free(cpath);
        batt_text res = batt_arena_copy_text(arena, resolved, strlen(resolved));
        return (batt_fs_PathResult){
            .tag = batt_fs_PathResult_tag_Ok,
            .data = { .Ok = res },
        };
    }
    if (cpath[0] == '/') {
        batt_text res = batt_arena_copy_text(arena, cpath, strlen(cpath));
        free(cpath);
        return (batt_fs_PathResult){
            .tag = batt_fs_PathResult_tag_Ok,
            .data = { .Ok = res },
        };
    }
    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) == nullptr) {
        free(cpath);
        return (batt_fs_PathResult){ .tag = batt_fs_PathResult_tag_IoError };
    }
    size_t clen = strlen(cwd);
    size_t plen = strlen(cpath);
    size_t total = clen + 1 + plen;
    uint8_t *buf = (uint8_t *)batt_arena_alloc(arena, total, 1);
    memcpy(buf, cwd, clen);
    buf[clen] = '/';
    memcpy(buf + clen + 1, cpath, plen);
    free(cpath);
    return (batt_fs_PathResult){
        .tag = batt_fs_PathResult_tag_Ok,
        .data = { .Ok = batt_text_from_bytes(buf, total) },
    };
}

batt_fs_IoStatus batt_fs_Fs_rename(batt_arena *, batt_fs_Fs *, batt_text src, batt_text dst) {
    char *csrc = fs_text_to_cstr(src);
    if (csrc == nullptr) {
        return batt_fs_IoStatus_Err;
    }
    char *cdst = fs_text_to_cstr(dst);
    if (cdst == nullptr) {
        free(csrc);
        return batt_fs_IoStatus_Err;
    }
    int rc = rename(csrc, cdst);
    free(csrc);
    free(cdst);
    return rc == 0 ? batt_fs_IoStatus_Ok : batt_fs_IoStatus_Err;
}
