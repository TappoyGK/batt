int main() {
    size_t n = sizeof(batt_tests) / sizeof(batt_tests[0]);
    size_t passed = 0;
    size_t failed = 0;
    for (size_t i = 0; i < n; i++) {
        const batt_test_case tc = batt_tests[i];
        const char *kind = tc.kind == 1 ? "smoke" : (tc.kind == 2 ? "trap" : "test");
        int pipefd[2] = {-1, -1};
        if (tc.kind == 2 && pipe(pipefd) < 0) {
            fprintf(stderr, "error: pipe failed\n");
            return 1;
        }
        fflush(stdout);
        fflush(stderr);
        pid_t pid = fork();
        if (pid < 0) {
            if (tc.kind == 2) {
                close(pipefd[0]);
                close(pipefd[1]);
            }
            fprintf(stderr, "error: fork failed\n");
            return 1;
        }
        if (pid == 0) {
            if (tc.kind == 2) {
                close(pipefd[0]);
                if (pipefd[1] != STDERR_FILENO) {
                    if (dup2(pipefd[1], STDERR_FILENO) < 0) { _exit(1); }
                    close(pipefd[1]);
                }
            }
            batt_arena arena = batt_arena_init_growable(65536);
            tc.fn(&arena);
            batt_arena_destroy(&arena);
            fflush(stderr);
            _exit(0);
        }
        char errbuf[4096];
        size_t errlen = 0;
        if (tc.kind == 2) {
            close(pipefd[1]);
            for (;;) {
                char tmp[512];
                ssize_t r = read(pipefd[0], tmp, sizeof(tmp));
                if (r < 0) {
                    if (errno == EINTR) { continue; }
                    break;
                }
                if (r == 0) { break; }
                size_t avail = sizeof(errbuf) - 1 - errlen;
                size_t take = (size_t)r < avail ? (size_t)r : avail;
                if (take > 0) {
                    memcpy(errbuf + errlen, tmp, take);
                    errlen += take;
                }
            }
            close(pipefd[0]);
        }
        errbuf[errlen] = '\0';
        int status = 0;
        pid_t w = -1;
        do {
            w = waitpid(pid, &status, 0);
        } while (w < 0 && errno == EINTR);
        if (w < 0) {
            fprintf(stderr, "error: waitpid failed\n");
            return 1;
        }
        if (tc.kind == 2) {
            bool is_abrt = WIFSIGNALED(status) && WTERMSIG(status) == SIGABRT;
            if (is_abrt && strstr(errbuf, tc.expect_msg) != nullptr) {
                printf("  PASS [%-5s] %s\n", kind, tc.name);
                passed++;
            } else {
                if (WIFEXITED(status)) {
                    fprintf(stderr, "%s:%lld: expected trap (SIGABRT) containing '%s', but exited normally (%d)\n", tc.file, (long long)tc.line, tc.expect_msg, WEXITSTATUS(status));
                } else if (WIFSIGNALED(status) && WTERMSIG(status) != SIGABRT) {
                    fprintf(stderr, "%s:%lld: expected trap (SIGABRT), but killed by signal %d\n", tc.file, (long long)tc.line, WTERMSIG(status));
                } else {
                    fprintf(stderr, "%s:%lld: trap message mismatch: expected '%s', got '%s'\n", tc.file, (long long)tc.line, tc.expect_msg, errbuf);
                }
                printf("  FAIL [%-5s] %s (%s:%lld)\n", kind, tc.name, tc.file, (long long)tc.line);
                failed++;
            }
        } else if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            printf("  PASS [%-5s] %s\n", kind, tc.name);
            passed++;
        } else {
            printf("  FAIL [%-5s] %s (%s:%lld)\n", kind, tc.name, tc.file, (long long)tc.line);
            failed++;
        }
    }
    printf("\nSummary: %zu passed, %zu failed\n", passed, failed);
    return failed == 0 ? 0 : 1;
}
