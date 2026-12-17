#define _POSIX_C_SOURCE 200809L
#define _DARWIN_C_SOURCE 1

#include "sys.h"

#include <dirent.h>
#include <errno.h>
#include <limits.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

struct batt_Cli {
    int argc;
    char **argv;
};

struct batt_Fs {
    int unused;
};

struct batt_Proc {
    int unused;
};

struct batt_Env {
    int unused;
};

static char *text_to_cstr(batt_text t) {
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

/* ---- Cli ---- */

batt_text batt_Cli_program_name(batt_arena *, const batt_Cli *self) {
    if (self->argc <= 0 || self->argv[0] == nullptr) {
        return BATT_TEXT("");
    }
    return batt_text_from_cstr(self->argv[0]);
}

int64_t batt_Cli_arg_count(batt_arena *, const batt_Cli *self) {
    return self->argc > 1 ? (int64_t)(self->argc - 1) : 0;
}

batt_text batt_Cli_arg(batt_arena *, const batt_Cli *self, int64_t index) {
    if (index < 0 || index >= batt_Cli_arg_count(nullptr, self)) {
        return BATT_TEXT("");
    }
    return batt_text_from_cstr(self->argv[index + 1]);
}

void batt_Cli_print(batt_arena *, batt_Cli *, batt_text value) {
    if (value.len > 0) {
        fwrite(value.ptr, 1, value.len, stdout);
    }
}

void batt_Cli_println(batt_arena *, batt_Cli *, batt_text line) {
    if (line.len > 0) {
        fwrite(line.ptr, 1, line.len, stdout);
    }
    fputc('\n', stdout);
}

void batt_Cli_eprint(batt_arena *, batt_Cli *, batt_text value) {
    if (value.len > 0) {
        fwrite(value.ptr, 1, value.len, stderr);
    }
}

void batt_Cli_eprintln(batt_arena *, batt_Cli *, batt_text line) {
    if (line.len > 0) {
        fwrite(line.ptr, 1, line.len, stderr);
    }
    fputc('\n', stderr);
}

/* ---- Fs ---- */

batt_PathKind batt_Fs_stat(batt_arena *, const batt_Fs *, batt_text path) {
    char *cpath = text_to_cstr(path);
    if (cpath == nullptr) {
        return batt_PathKind_Missing;
    }
    struct stat st;
    int rc = stat(cpath, &st);
    free(cpath);
    if (rc != 0) {
        return batt_PathKind_Missing;
    }
    if (S_ISREG(st.st_mode)) {
        return batt_PathKind_File;
    }
    if (S_ISDIR(st.st_mode)) {
        return batt_PathKind_Dir;
    }
    return batt_PathKind_Other;
}

batt_ReadResult batt_Fs_read_file(batt_arena *arena, batt_Fs *, batt_text path) {
    char *cpath = text_to_cstr(path);
    if (cpath == nullptr) {
        return (batt_ReadResult){ .tag = batt_ReadResult_tag_IoError };
    }
    FILE *fp = fopen(cpath, "rb");
    free(cpath);
    if (fp == nullptr) {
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
        return (batt_ReadResult){
            .tag = batt_ReadResult_tag_Ok,
            .data = { .Ok = BATT_TEXT("") },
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
        .data = { .Ok = batt_text_from_bytes(buf, nread) },
    };
}

batt_IoStatus batt_Fs_write_file(batt_arena *, batt_Fs *, batt_text path, batt_text content) {
    char *cpath = text_to_cstr(path);
    if (cpath == nullptr) {
        return batt_IoStatus_Err;
    }
    FILE *fp = fopen(cpath, "wb");
    free(cpath);
    if (fp == nullptr) {
        return batt_IoStatus_Err;
    }
    if (content.len > 0) {
        size_t written = fwrite(content.ptr, 1, content.len, fp);
        if (written != content.len) {
            fclose(fp);
            return batt_IoStatus_Err;
        }
    }
    if (fclose(fp) != 0) {
        return batt_IoStatus_Err;
    }
    return batt_IoStatus_Ok;
}

static int cmp_cstr_ptr(const void *a, const void *b) {
    const char *sa = *(const char *const *)a;
    const char *sb = *(const char *const *)b;
    return strcmp(sa, sb);
}

batt_DirListResult batt_Fs_list_dir(batt_arena *arena, batt_Fs *, batt_text path) {
    char *cpath = text_to_cstr(path);
    if (cpath == nullptr) {
        return (batt_DirListResult){ .tag = batt_DirListResult_tag_IoError };
    }
    DIR *dir = opendir(cpath);
    free(cpath);
    if (dir == nullptr) {
        if (errno == ENOENT) {
            return (batt_DirListResult){ .tag = batt_DirListResult_tag_NotFound };
        }
        return (batt_DirListResult){ .tag = batt_DirListResult_tag_IoError };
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
                return (batt_DirListResult){ .tag = batt_DirListResult_tag_IoError };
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
            return (batt_DirListResult){ .tag = batt_DirListResult_tag_IoError };
        }
        names[count++] = dup;
    }
    closedir(dir);

    if (count > 1) {
        qsort((void *)names, count, sizeof(char *), cmp_cstr_ptr);
    }

    batt_slice_text out = { .ptr = nullptr, .len = count };
    if (count > 0) {
        batt_text *items = (batt_text *)batt_arena_alloc(arena, count * sizeof(batt_text), alignof(batt_text));
        for (size_t i = 0; i < count; i++) {
            items[i] = batt_arena_copy_text(arena, names[i], strlen(names[i]));
            free(names[i]);
        }
        out.ptr = items;
    }
    free((void *)names);
    return (batt_DirListResult){
        .tag = batt_DirListResult_tag_Ok,
        .data = { .Ok = out },
    };
}

batt_IoStatus batt_Fs_mkdir_all(batt_arena *, batt_Fs *, batt_text path) {
    char *cpath = text_to_cstr(path);
    if (cpath == nullptr || cpath[0] == '\0') {
        free(cpath);
        return batt_IoStatus_Err;
    }
    size_t len = strlen(cpath);
    for (size_t i = 1; i < len; i++) {
        if (cpath[i] == '/') {
            cpath[i] = '\0';
            if (mkdir(cpath, 0755) != 0 && errno != EEXIST) {
                free(cpath);
                return batt_IoStatus_Err;
            }
            cpath[i] = '/';
        }
    }
    if (mkdir(cpath, 0755) != 0 && errno != EEXIST) {
        free(cpath);
        return batt_IoStatus_Err;
    }
    free(cpath);
    return batt_IoStatus_Ok;
}

batt_PathResult batt_Fs_mkdir_temp(batt_arena *arena, batt_Fs *, batt_text prefix) {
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
        return (batt_PathResult){ .tag = batt_PathResult_tag_IoError };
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
        return (batt_PathResult){ .tag = batt_PathResult_tag_IoError };
    }
    batt_text res = batt_arena_copy_text(arena, created, strlen(created));
    free(tmpl);
    return (batt_PathResult){
        .tag = batt_PathResult_tag_Ok,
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

batt_IoStatus batt_Fs_remove_all(batt_arena *, batt_Fs *, batt_text path) {
    char *cpath = text_to_cstr(path);
    if (cpath == nullptr) {
        return batt_IoStatus_Err;
    }
    int rc = remove_tree(cpath);
    free(cpath);
    return rc == 0 ? batt_IoStatus_Ok : batt_IoStatus_Err;
}

batt_PathResult batt_Fs_cwd(batt_arena *arena, const batt_Fs *) {
    char buf[PATH_MAX];
    if (getcwd(buf, sizeof(buf)) == nullptr) {
        return (batt_PathResult){ .tag = batt_PathResult_tag_IoError };
    }
    batt_text res = batt_arena_copy_text(arena, buf, strlen(buf));
    return (batt_PathResult){
        .tag = batt_PathResult_tag_Ok,
        .data = { .Ok = res },
    };
}

batt_PathResult batt_Fs_abs_path(batt_arena *arena, const batt_Fs *, batt_text path) {
    char *cpath = text_to_cstr(path);
    if (cpath == nullptr) {
        return (batt_PathResult){ .tag = batt_PathResult_tag_IoError };
    }
    char resolved[PATH_MAX];
    if (realpath(cpath, resolved) != nullptr) {
        free(cpath);
        batt_text res = batt_arena_copy_text(arena, resolved, strlen(resolved));
        return (batt_PathResult){
            .tag = batt_PathResult_tag_Ok,
            .data = { .Ok = res },
        };
    }
    /* Path may not exist yet: resolve parent directory if possible, or prepend cwd. */
    if (cpath[0] == '/') {
        batt_text res = batt_arena_copy_text(arena, cpath, strlen(cpath));
        free(cpath);
        return (batt_PathResult){
            .tag = batt_PathResult_tag_Ok,
            .data = { .Ok = res },
        };
    }
    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) == nullptr) {
        free(cpath);
        return (batt_PathResult){ .tag = batt_PathResult_tag_IoError };
    }
    size_t clen = strlen(cwd);
    size_t plen = strlen(cpath);
    size_t total = clen + 1 + plen;
    uint8_t *buf = (uint8_t *)batt_arena_alloc(arena, total, 1);
    memcpy(buf, cwd, clen);
    buf[clen] = '/';
    memcpy(buf + clen + 1, cpath, plen);
    free(cpath);
    return (batt_PathResult){
        .tag = batt_PathResult_tag_Ok,
        .data = { .Ok = batt_text_from_bytes(buf, total) },
    };
}

/* ---- Proc ---- */

typedef struct {
    uint8_t *data;
    size_t len;
    size_t cap;
} dyn_buf;

static void dyn_buf_append(dyn_buf *b, const uint8_t *src, size_t n) {
    if (n == 0) {
        return;
    }
    if (b->len + n > b->cap) {
        size_t next_cap = b->cap == 0 ? 1024 : b->cap * 2;
        while (next_cap < b->len + n) {
            next_cap *= 2;
        }
        uint8_t *next = (uint8_t *)realloc(b->data, next_cap);
        if (next == nullptr) {
            return;
        }
        b->data = next;
        b->cap = next_cap;
    }
    memcpy(b->data + b->len, src, n);
    b->len += n;
}

static char **argv_from_slice(batt_slice_text argv) {
    char **out = (char **)calloc(argv.len + 1, sizeof(char *));
    if (out == nullptr) {
        return nullptr;
    }
    for (size_t i = 0; i < argv.len; i++) {
        out[i] = text_to_cstr(argv.ptr[i]);
        if (out[i] == nullptr) {
            for (size_t j = 0; j < i; j++) {
                free(out[j]);
            }
            free((void *)out);
            return nullptr;
        }
    }
    out[argv.len] = nullptr;
    return out;
}

static void argv_free(char **argv, size_t len) {
    if (argv == nullptr) {
        return;
    }
    for (size_t i = 0; i < len; i++) {
        free(argv[i]);
    }
    free((void *)argv);
}

batt_ProcOutput batt_Proc_exec(batt_arena *arena, batt_Proc *, batt_slice_text argv) {
    batt_ProcOutput fail = { .exit_code = -1, .out = BATT_TEXT(""), .err = BATT_TEXT("") };
    if (argv.len == 0) {
        return fail;
    }
    char **cargv = argv_from_slice(argv);
    if (cargv == nullptr) {
        return fail;
    }
    int out_pipe[2];
    int err_pipe[2];
    if (pipe(out_pipe) != 0) {
        argv_free(cargv, argv.len);
        return fail;
    }
    if (pipe(err_pipe) != 0) {
        close(out_pipe[0]);
        close(out_pipe[1]);
        argv_free(cargv, argv.len);
        return fail;
    }
    pid_t pid = fork();
    if (pid < 0) {
        close(out_pipe[0]);
        close(out_pipe[1]);
        close(err_pipe[0]);
        close(err_pipe[1]);
        argv_free(cargv, argv.len);
        return fail;
    }
    if (pid == 0) {
        dup2(out_pipe[1], STDOUT_FILENO);
        dup2(err_pipe[1], STDERR_FILENO);
        close(out_pipe[0]);
        close(out_pipe[1]);
        close(err_pipe[0]);
        close(err_pipe[1]);
        execvp(cargv[0], cargv);
        _exit(127);
    }
    close(out_pipe[1]);
    close(err_pipe[1]);
    argv_free(cargv, argv.len);

    dyn_buf obuf = {0};
    dyn_buf ebuf = {0};
    struct pollfd pfds[2];
    pfds[0].fd = out_pipe[0];
    pfds[0].events = POLLIN;
    pfds[1].fd = err_pipe[0];
    pfds[1].events = POLLIN;
    int open_cnt = 2;
    uint8_t chunk[4096];

    while (open_cnt > 0) {
        int ready = poll(pfds, 2, -1);
        if (ready < 0) {
            if (errno == EINTR) {
                continue;
            }
            break;
        }
        for (int i = 0; i < 2; i++) {
            if (pfds[i].fd < 0) {
                continue;
            }
            if (((unsigned int)pfds[i].revents & (unsigned int)(POLLIN | POLLHUP | POLLERR)) != 0U) {
                ssize_t n = read(pfds[i].fd, chunk, sizeof(chunk));
                if (n > 0) {
                    dyn_buf_append(i == 0 ? &obuf : &ebuf, chunk, (size_t)n);
                } else if (n == 0 || errno != EINTR) {
                    close(pfds[i].fd);
                    pfds[i].fd = -1;
                    open_cnt--;
                }
            }
        }
    }
    if (pfds[0].fd >= 0) {
        close(pfds[0].fd);
    }
    if (pfds[1].fd >= 0) {
        close(pfds[1].fd);
    }

    int status = 0;
    while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {
    }
    int64_t code = -1;
    if (WIFEXITED(status)) {
        code = (int64_t)WEXITSTATUS(status);
    } else if (WIFSIGNALED(status)) {
        code = (int64_t)128 + (int64_t)WTERMSIG(status);
    }

    batt_text out_t = obuf.len > 0 ? batt_arena_copy_text(arena, obuf.data, obuf.len) : BATT_TEXT("");
    batt_text err_t = ebuf.len > 0 ? batt_arena_copy_text(arena, ebuf.data, ebuf.len) : BATT_TEXT("");
    free(obuf.data);
    free(ebuf.data);
    return (batt_ProcOutput){
        .exit_code = code,
        .out = out_t,
        .err = err_t,
    };
}

int64_t batt_Proc_run_passthrough(batt_arena *, batt_Proc *, batt_slice_text argv) {
    if (argv.len == 0) {
        return -1;
    }
    char **cargv = argv_from_slice(argv);
    if (cargv == nullptr) {
        return -1;
    }
    fflush(stdout);
    fflush(stderr);
    pid_t pid = fork();
    if (pid < 0) {
        argv_free(cargv, argv.len);
        return -1;
    }
    if (pid == 0) {
        execvp(cargv[0], cargv);
        _exit(127);
    }
    argv_free(cargv, argv.len);

    int status = 0;
    while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {
    }
    if (WIFEXITED(status)) {
        return (int64_t)WEXITSTATUS(status);
    }
    if (WIFSIGNALED(status)) {
        return (int64_t)128 + (int64_t)WTERMSIG(status);
    }
    return -1;
}

/* ---- Env ---- */

batt_EnvResult batt_Env_get(batt_arena *arena, const batt_Env *, batt_text name) {
    char *cname = text_to_cstr(name);
    if (cname == nullptr) {
        return (batt_EnvResult){ .tag = batt_EnvResult_tag_NotFound };
    }
    const char *val = getenv(cname);
    free(cname);
    if (val == nullptr) {
        return (batt_EnvResult){ .tag = batt_EnvResult_tag_NotFound };
    }
    batt_text res = batt_arena_copy_text(arena, val, strlen(val));
    return (batt_EnvResult){
        .tag = batt_EnvResult_tag_Found,
        .data = { .Found = res },
    };
}

batt_text batt_Env_os_name(batt_arena *, const batt_Env *) {
#ifdef __APPLE__
    return BATT_TEXT("darwin");
#elifdef __linux__
    return BATT_TEXT("linux");
#elifdef _WIN32
    return BATT_TEXT("windows");
#else
    return BATT_TEXT("other");
#endif
}

/* ---- Entry ---- */

int main(int argc, char **argv) {
    batt_arena arena = batt_arena_init_growable((size_t)256 * (size_t)1024);
    batt_Cli cli = { .argc = argc, .argv = argv };
    batt_Fs fs = {0};
    batt_Proc proc = {0};
    batt_Env env = {0};
    int64_t code = batt_app_main(&arena, &cli, &fs, &proc, &env);
    batt_arena_destroy(&arena);
    return (int)code;
}
