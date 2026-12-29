// 短い版の検査で、起動したプログラムを続けて使う。macOS の起動は並列にしても 1 回 1 ミリ秒ほどかかる。
// DYLD_INSERT_LIBRARIES で読み込む。main の前で要求を待ち、要求ごとに fork した子が main を呼ぶ。
// 要求は、長さと、作業フォルダーと引数を NUL で区切ったもの。答えは、終了コード、出力と誤りの長さ、その中身。
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static void need(int ok) {
    if (!ok) {
        perror("serve");
        _exit(125);
    }
}

static int whole(int f, char *at, size_t n) {
    while (n) {
        ssize_t got = read(f, at, n);
        if (got < 0 && errno == EINTR) continue;
        if (got <= 0) return 0;
        at += got;
        n -= (size_t)got;
    }
    return 1;
}

static void put(int f, const char *at, size_t n) {
    while (n) {
        ssize_t done = write(f, at, n);
        if (done < 0 && errno == EINTR) continue;
        need(done > 0);
        at += done;
        n -= (size_t)done;
    }
}

static int scratch(void) {
    char name[] = "/tmp/wheel-serve-XXXXXX";
    int f = mkstemp(name);
    need(f >= 0 && !unlink(name) && fcntl(f, F_SETFD, FD_CLOEXEC) == 0);
    return f;
}

__attribute__((constructor)) static void serve(void) {
    if (!getenv("WH_SERVE")) return;
    unsetenv("WH_SERVE");
    unsetenv("DYLD_INSERT_LIBRARIES");
    int (*start)(int, char **) = (int (*)(int, char **))dlsym(RTLD_MAIN_ONLY, "main");
    need(start != NULL);
    int file[2] = { scratch(), scratch() };
    uint32_t size;
    while (whole(0, (char *)&size, sizeof size)) {
        char *text = malloc(size);
        need(text && whole(0, text, size));
        pid_t child = fork();
        need(child >= 0);
        if (!child) {
            char **args = calloc(size + 1, sizeof *args);
            int n = 0;
            for (char *x = text + strlen(text) + 1; x < text + size; x += strlen(x) + 1) args[n++] = x;
            int none = open("/dev/null", O_RDONLY);
            need(!chdir(text) && dup2(none, 0) == 0 && dup2(file[0], 1) == 1 && dup2(file[1], 2) == 2);
            exit(start(n, args));
        }
        free(text);
        int status;
        while (waitpid(child, &status, 0) < 0) need(errno == EINTR);
        int32_t head[3] = { WIFEXITED(status) ? WEXITSTATUS(status) : -WTERMSIG(status) };
        for (int i = 0; i < 2; i++) head[i + 1] = (int32_t)lseek(file[i], 0, SEEK_END);
        put(1, (char *)head, sizeof head);
        for (int i = 0; i < 2; i++) {
            char block[65536];
            lseek(file[i], 0, SEEK_SET);
            for (ssize_t got; (got = read(file[i], block, sizeof block)) > 0;) put(1, block, (size_t)got);
            need(!ftruncate(file[i], 0));
            lseek(file[i], 0, SEEK_SET);
        }
    }
    _exit(0);
}
