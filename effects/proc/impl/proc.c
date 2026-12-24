#define _POSIX_C_SOURCE 200809L
#define _DARWIN_C_SOURCE 1

#include "eff_proc.h"

#include <errno.h>
#include <poll.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

typedef struct {
    uint8_t *data;
    size_t len;
    size_t cap;
} dyn_buf;

typedef struct {
    dyn_buf obuf;
    dyn_buf ebuf;
    pid_t pid;
    int out_fd;
    int err_fd;
    bool active;
} proc_child;

struct batt_proc_Proc {
    proc_child *children;
    size_t child_cap;
};

static char *proc_text_to_cstr(batt_text t) {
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

batt_proc_Proc *batt_proc_create() {
    batt_proc_Proc *proc = (batt_proc_Proc *)calloc(1, sizeof(batt_proc_Proc));
    if (proc == nullptr) {
        abort();
    }
    return proc;
}

void batt_proc_destroy(batt_proc_Proc *proc) {
    if (proc == nullptr) {
        return;
    }
    for (size_t i = 0; i < proc->child_cap; i++) {
        if (proc->children[i].active) {
            if (proc->children[i].out_fd >= 0) {
                close(proc->children[i].out_fd);
            }
            if (proc->children[i].err_fd >= 0) {
                close(proc->children[i].err_fd);
            }
            int status = 0;
            while (waitpid(proc->children[i].pid, &status, 0) < 0 && errno == EINTR) {
            }
            proc->children[i].active = false;
            free(proc->children[i].obuf.data);
            free(proc->children[i].ebuf.data);
        }
    }
    free(proc->children);
    free(proc);
}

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
    char **out = (char **)calloc(argv->len + 1, sizeof(char *));
    if (out == nullptr) {
        return nullptr;
    }
    for (size_t i = 0; i < argv->len; i++) {
        out[i] = proc_text_to_cstr(argv->ptr[i]);
        if (out[i] == nullptr) {
            for (size_t j = 0; j < i; j++) {
                free(out[j]);
            }
            free((void *)out);
            return nullptr;
        }
    }
    out[argv->len] = nullptr;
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

static batt_proc_ProcOutput proc_finish_child(batt_arena *arena, proc_child *ch) {
    if (ch->out_fd >= 0) {
        close(ch->out_fd);
        ch->out_fd = -1;
    }
    if (ch->err_fd >= 0) {
        close(ch->err_fd);
        ch->err_fd = -1;
    }
    int status = 0;
    while (waitpid(ch->pid, &status, 0) < 0 && errno == EINTR) {
    }
    int64_t code = -1;
    if (WIFEXITED(status)) {
        code = (int64_t)WEXITSTATUS(status);
    } else if (WIFSIGNALED(status)) {
        code = (int64_t)128 + (int64_t)WTERMSIG(status);
    }

    batt_text out_t = ch->obuf.len > 0 ? batt_arena_copy_text(arena, ch->obuf.data, ch->obuf.len) : BATT_TEXT("");
    batt_text err_t = ch->ebuf.len > 0 ? batt_arena_copy_text(arena, ch->ebuf.data, ch->ebuf.len) : BATT_TEXT("");
    free(ch->obuf.data);
    free(ch->ebuf.data);
    *ch = (proc_child){ .obuf = {0}, .ebuf = {0}, .pid = -1, .out_fd = -1, .err_fd = -1, .active = false };
    return (batt_proc_ProcOutput){
        .exit_code = code,
        .out = out_t,
        .err = err_t,
    };
}

static int64_t now_ms() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ((int64_t)ts.tv_sec * 1000) + ((int64_t)ts.tv_nsec / 1000000);
}

// The time left until 'deadline' as a timeout for poll(); -1 waits forever.
static int poll_timeout(int64_t deadline) {
    if (deadline < 0) {
        return -1;
    }
    int64_t left = deadline - now_ms();
    if (left < 0) {
        return 0;
    }
    return left > 1000000 ? 1000000 : (int)left;
}

// Reads what the child writes until it closes both pipes. Returns false when
// 'deadline' (in now_ms() time, -1 for none) comes first.
static bool proc_drain_child(proc_child *ch, int64_t deadline) {
    struct pollfd pfds[2];
    pfds[0].fd = ch->out_fd;
    pfds[0].events = POLLIN;
    pfds[1].fd = ch->err_fd;
    pfds[1].events = POLLIN;
    int open_cnt = (ch->out_fd >= 0 ? 1 : 0) + (ch->err_fd >= 0 ? 1 : 0);
    uint8_t chunk[4096];

    while (open_cnt > 0) {
        if (deadline >= 0 && now_ms() >= deadline) {
            return false;
        }
        int ready = poll(pfds, 2, poll_timeout(deadline));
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
                    dyn_buf_append(i == 0 ? &ch->obuf : &ch->ebuf, chunk, (size_t)n);
                } else if (n == 0 || errno != EINTR) {
                    close(pfds[i].fd);
                    pfds[i].fd = -1;
                    if (i == 0) {
                        ch->out_fd = -1;
                    } else {
                        ch->err_fd = -1;
                    }
                    open_cnt--;
                }
            }
        }
    }
    return true;
}

static batt_proc_ProcOutput proc_drain_and_wait_child(batt_arena *arena, proc_child *ch) {
    proc_drain_child(ch, -1);
    return proc_finish_child(arena, ch);
}

// Waits for the child to exit, but leaves its status for proc_finish_child.
static bool proc_exits_by(pid_t pid, int64_t deadline) {
    while (true) {
        siginfo_t info = { .si_pid = 0 };
        if (waitid(P_PID, (id_t)pid, &info, WEXITED | WNOHANG | WNOWAIT) != 0 && errno != EINTR) {
            return true;
        }
        if (info.si_pid == pid) {
            return true;
        }
        if (now_ms() >= deadline) {
            return false;
        }
        struct timespec pause = { .tv_sec = 0, .tv_nsec = 2000000 };
        nanosleep(&pause, nullptr);
    }
}

static bool proc_fork_exec_piped(batt_slice_text argv, batt_slice_text envs, pid_t *out_pid, int *out_fd, int *err_fd) {
    if (argv->len == 0) {
        return false;
    }
    char **cargv = argv_from_slice(argv);
    if (cargv == nullptr) {
        return false;
    }
    char **cenvs = nullptr;
    if (envs->len > 0) {
        cenvs = argv_from_slice(envs);
        if (cenvs == nullptr) {
            argv_free(cargv, argv->len);
            return false;
        }
    }
    int out_pipe[2];
    int err_pipe[2];
    if (pipe(out_pipe) != 0) {
        argv_free(cenvs, envs->len);
        argv_free(cargv, argv->len);
        return false;
    }
    if (pipe(err_pipe) != 0) {
        close(out_pipe[0]);
        close(out_pipe[1]);
        argv_free(cenvs, envs->len);
        argv_free(cargv, argv->len);
        return false;
    }
    pid_t pid = fork();
    if (pid < 0) {
        close(out_pipe[0]);
        close(out_pipe[1]);
        close(err_pipe[0]);
        close(err_pipe[1]);
        argv_free(cenvs, envs->len);
        argv_free(cargv, argv->len);
        return false;
    }
    if (pid == 0) {
        dup2(out_pipe[1], STDOUT_FILENO);
        dup2(err_pipe[1], STDERR_FILENO);
        close(out_pipe[0]);
        close(out_pipe[1]);
        close(err_pipe[0]);
        close(err_pipe[1]);
        for (size_t i = 0; i < envs->len; i++) {
            char *eq = strchr(cenvs[i], '=');
            if (eq != nullptr && eq != cenvs[i]) {
                *eq = '\0';
                setenv(cenvs[i], eq + 1, 1);
            }
        }
        execvp(cargv[0], cargv);
        _exit(127);
    }
    close(out_pipe[1]);
    close(err_pipe[1]);
    argv_free(cenvs, envs->len);
    argv_free(cargv, argv->len);
    *out_pid = pid;
    *out_fd = out_pipe[0];
    *err_fd = err_pipe[0];
    return true;
}

batt_proc_ProcOutput batt_proc_Proc_exec_env(batt_arena *arena, batt_proc_Proc *, batt_slice_text argv, batt_slice_text envs) {
    pid_t pid = -1;
    int out_fd = -1;
    int err_fd = -1;
    if (!proc_fork_exec_piped(argv, envs, &pid, &out_fd, &err_fd)) {
        return (batt_proc_ProcOutput){ .exit_code = -1, .out = BATT_TEXT(""), .err = BATT_TEXT("") };
    }
    proc_child ch = {
        .obuf = {0},
        .ebuf = {0},
        .pid = pid,
        .out_fd = out_fd,
        .err_fd = err_fd,
        .active = true,
    };
    return proc_drain_and_wait_child(arena, &ch);
}

batt_proc_ProcOutput batt_proc_Proc_exec(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv) {
    static const batt_slice_hdr_text empty = { .ptr = nullptr, .len = 0, .cap = 0 };
    return batt_proc_Proc_exec_env(arena, self, argv, &empty);
}

batt_opt_e_proc_ProcOutput batt_proc_Proc_exec_within(batt_arena *arena, batt_proc_Proc *, batt_slice_text argv, int64_t seconds) {
    static const batt_slice_hdr_text no_envs = { .ptr = nullptr, .len = 0, .cap = 0 };
    static const int64_t max_seconds = 1000000000;
    proc_child ch = { .obuf = {0}, .ebuf = {0}, .pid = -1, .out_fd = -1, .err_fd = -1, .active = true };
    if (!proc_fork_exec_piped(argv, &no_envs, &ch.pid, &ch.out_fd, &ch.err_fd)) {
        return (batt_opt_e_proc_ProcOutput){
            .ok = true,
            .value = { .exit_code = -1, .out = BATT_TEXT(""), .err = BATT_TEXT("") },
        };
    }
    int64_t deadline = now_ms() + ((seconds < max_seconds ? seconds : max_seconds) * 1000);
    bool in_time = proc_drain_child(&ch, deadline) && proc_exits_by(ch.pid, deadline);
    if (!in_time) {
        kill(ch.pid, SIGKILL);
    }
    batt_proc_ProcOutput output = proc_finish_child(arena, &ch);
    if (!in_time) {
        return (batt_opt_e_proc_ProcOutput){ .ok = false };
    }
    return (batt_opt_e_proc_ProcOutput){ .ok = true, .value = output };
}

int64_t batt_proc_Proc_cpu_count(batt_arena *, batt_proc_Proc *) {
    long n = sysconf(_SC_NPROCESSORS_ONLN);
    return n >= 1 ? (int64_t)n : 1;
}

int64_t batt_proc_Proc_pid(batt_arena *, batt_proc_Proc *) {
    return (int64_t)getpid();
}

int64_t batt_proc_Proc_spawn_env(batt_arena *, batt_proc_Proc *self, batt_slice_text argv, batt_slice_text envs) {
    size_t slot = self->child_cap;
    for (size_t i = 0; i < self->child_cap; i++) {
        if (!self->children[i].active) {
            slot = i;
            break;
        }
    }
    if (slot == self->child_cap) {
        size_t next_cap = self->child_cap == 0 ? 16 : self->child_cap * 2;
        proc_child *next = (proc_child *)realloc(self->children, next_cap * sizeof(proc_child));
        if (next == nullptr) {
            return -1;
        }
        for (size_t i = self->child_cap; i < next_cap; i++) {
            next[i] = (proc_child){ .obuf = {0}, .ebuf = {0}, .pid = -1, .out_fd = -1, .err_fd = -1, .active = false };
        }
        self->children = next;
        self->child_cap = next_cap;
    }
    pid_t pid = -1;
    int out_fd = -1;
    int err_fd = -1;
    if (!proc_fork_exec_piped(argv, envs, &pid, &out_fd, &err_fd)) {
        return -1;
    }
    self->children[slot] = (proc_child){
        .obuf = {0},
        .ebuf = {0},
        .pid = pid,
        .out_fd = out_fd,
        .err_fd = err_fd,
        .active = true,
    };
    return (int64_t)slot;
}

int64_t batt_proc_Proc_spawn(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv) {
    static const batt_slice_hdr_text empty = { .ptr = nullptr, .len = 0, .cap = 0 };
    return batt_proc_Proc_spawn_env(arena, self, argv, &empty);
}

batt_proc_ProcOutput batt_proc_Proc_wait(batt_arena *arena, batt_proc_Proc *self, int64_t handle) {
    batt_proc_ProcOutput fail = { .exit_code = -1, .out = BATT_TEXT(""), .err = BATT_TEXT("") };
    if (handle < 0 || (size_t)handle >= self->child_cap || !self->children[handle].active) {
        return fail;
    }
    return proc_drain_and_wait_child(arena, &self->children[handle]);
}

batt_proc_WaitResult batt_proc_Proc_wait_any(batt_arena *arena, batt_proc_Proc *self) {
    batt_proc_WaitResult empty = {
        .handle = -1,
        .output = { .exit_code = -1, .out = BATT_TEXT(""), .err = BATT_TEXT("") },
    };
    size_t active_cnt = 0;
    for (size_t i = 0; i < self->child_cap; i++) {
        if (self->children[i].active) {
            if (self->children[i].out_fd < 0 && self->children[i].err_fd < 0) {
                return (batt_proc_WaitResult){
                    .handle = (int64_t)i,
                    .output = proc_finish_child(arena, &self->children[i]),
                };
            }
            active_cnt++;
        }
    }
    if (active_cnt == 0) {
        return empty;
    }

    size_t max_fds = active_cnt * 2;
    struct pollfd *pfds = (struct pollfd *)malloc(max_fds * sizeof(struct pollfd));
    size_t *slot_map = (size_t *)malloc(max_fds * sizeof(size_t));
    bool *is_err_map = (bool *)malloc(max_fds * sizeof(bool));
    if (pfds == nullptr || slot_map == nullptr || is_err_map == nullptr) {
        free(pfds);
        free(slot_map);
        free(is_err_map);
        return empty;
    }

    uint8_t chunk[4096];
    int64_t done_slot = -1;
    while (done_slot < 0) {
        size_t nfds = 0;
        for (size_t i = 0; i < self->child_cap; i++) {
            if (!self->children[i].active) {
                continue;
            }
            if (self->children[i].out_fd >= 0) {
                pfds[nfds].fd = self->children[i].out_fd;
                pfds[nfds].events = POLLIN;
                pfds[nfds].revents = 0;
                slot_map[nfds] = i;
                is_err_map[nfds] = false;
                nfds++;
            }
            if (self->children[i].err_fd >= 0) {
                pfds[nfds].fd = self->children[i].err_fd;
                pfds[nfds].events = POLLIN;
                pfds[nfds].revents = 0;
                slot_map[nfds] = i;
                is_err_map[nfds] = true;
                nfds++;
            }
        }
        if (nfds == 0) {
            break;
        }
        int ready = poll(pfds, (nfds_t)nfds, -1);
        if (ready < 0) {
            if (errno == EINTR) {
                continue;
            }
            break;
        }
        for (size_t k = 0; k < nfds; k++) {
            if (((unsigned int)pfds[k].revents & (unsigned int)(POLLIN | POLLHUP | POLLERR)) == 0U) {
                continue;
            }
            size_t s = slot_map[k];
            bool is_err = is_err_map[k];
            ssize_t n = read(pfds[k].fd, chunk, sizeof(chunk));
            if (n > 0) {
                dyn_buf_append(is_err ? &self->children[s].ebuf : &self->children[s].obuf, chunk, (size_t)n);
            } else if (n == 0 || errno != EINTR) {
                close(pfds[k].fd);
                if (is_err) {
                    self->children[s].err_fd = -1;
                } else {
                    self->children[s].out_fd = -1;
                }
                if (self->children[s].out_fd < 0 && self->children[s].err_fd < 0 && done_slot < 0) {
                    done_slot = (int64_t)s;
                }
            }
        }
    }

    free(pfds);
    free(slot_map);
    free(is_err_map);

    if (done_slot < 0) {
        return empty;
    }
    return (batt_proc_WaitResult){
        .handle = done_slot,
        .output = proc_finish_child(arena, &self->children[done_slot]),
    };
}

int64_t batt_proc_Proc_run_passthrough(batt_arena *, batt_proc_Proc *, batt_slice_text argv) {
    if (argv->len == 0) {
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
        argv_free(cargv, argv->len);
        return -1;
    }
    if (pid == 0) {
        execvp(cargv[0], cargv);
        _exit(127);
    }
    argv_free(cargv, argv->len);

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
