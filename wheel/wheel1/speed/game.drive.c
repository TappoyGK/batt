// 両方の版に同じ操作を渡し、結果を書き出すか、時間とメモリを測る共通のホスト。
//   play                   標準入力の台本（wheel/wheel1/check_game.py と同じ形）を動かし、描画と音声を書く
//   pulse                  音声の基準波形を書く
//   time <組> <反復>       (A, A) の 240 回を反復する。全体のナノ秒と、消費した結果の和
//   peak <組> <反復>       同じことをして、プロセスの最大常駐バイト数と和
//   part <操作> <反復>     一つの操作だけのナノ秒。判定には使わず、費用の内訳を見る
#include "game.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <time.h>

enum { FRAMES = 240, SAMPLES = 800 };
static uint64_t total;
static bool writes;
static const char *inks[] = { "Paper", "Muted", "Blue", "Red", "Gold", "Slate", "Indigo", "Rose" };

static void add(uint64_t n) { total = total * 31 + n; }

static void words(const char *text, size_t bytes) {
    add(bytes);
    for (size_t i = 0; i < bytes; i++) total += (uint64_t)(unsigned char)text[i] << i % 8;
}

void box(int64_t x, int64_t y, int64_t w, int64_t h, int ink) {
    if (writes) printf("Box %lld %lld %lld %lld %s; ", x, y, w, h, inks[ink]);
    else add((uint64_t)(x + 3 * y + 5 * w + 7 * h + 11 * ink));
}

void label(int64_t x, int64_t y, const char *text, size_t bytes, int ink) {
    if (writes) printf("Label %lld %lld '%.*s' %s; ", x, y, (int)bytes, text, inks[ink]);
    else add((uint64_t)(x + 3 * y + 11 * ink)), words(text, bytes);
}

void restart(int64_t x, int64_t y, int64_t w, int64_t h, const char *text, size_t bytes) {
    if (writes) printf("Restart %lld %lld %lld %lld '%.*s'; ", x, y, w, h, (int)bytes, text);
    else add((uint64_t)(x + 3 * y + 5 * w + 7 * h)), words(text, bytes);
}

static void sounded(const Mixed *out, size_t n) {
    uint64_t t = 0;
    for (size_t i = 0; i < n; i++) t += (uint64_t)out[i] * (2 * i + 1);
    add(t);
}

static Sample pulse[SAMPLES];
static Mixed out[SAMPLES];

static void prepare(void) {
    for (int i = 0; i < SAMPLES; i++) {
        double x = i / 800.0;
        pulse[i] = (Sample)nearbyint(1100 * sin(2 * M_PI * (9.0 * i / 800 - 3 * (x * x))) * ((1 - x) * (1 - x)));
    }
}

static void match(void) {
    begin();
    for (int i = 0; i < FRAMES; i++) {
        update(A, A);
        take();
        mix(pulse, SAMPLES, out);
        sounded(out, SAMPLES);
        draw();
    }
    end();
}

static int button(char c) { return c == 'I' ? IDLE : c == 'A' ? A : c == 'B' ? B : C; }

static int play(void) {
    static char s[4096];
    writes = true;
    begin();
    while (fgets(s, sizeof s, stdin) != nullptr)
        switch (*s) {
            case 'n': begin(); break;
            case 'u': for (int k = atoi(s + 3); k > 0; k--) update(button(s[1]), button(s[2])); break;
            case 'd': draw(), printf("\n"); break;
            case 'a': take(); break;
            case 'm': {
                Sample block[64];
                size_t n = 0;
                for (char *p = strtok(s + 1, " \n"); p != nullptr && n < 64; p = strtok(nullptr, " \n")) block[n++] = (Sample)atoll(p);
                mix(block, n, out);
                for (size_t i = 0; i < n; i++) printf("%lld ", (long long)out[i]);
                printf("\n");
                break;
            }
            default: return 8;
        }
    end();
    return 0;
}

static uint64_t clocked(void) { return clock_gettime_nsec_np(CLOCK_UPTIME_RAW); }

int main(int argc, char **argv) {
    prepare();
    if (argc == 2 && strcmp(argv[1], "play") == 0) return play();
    if (argc == 2 && strcmp(argv[1], "pulse") == 0) {
        for (int i = 0; i < SAMPLES; i++) printf("%d\n", pulse[i]);
        return 0;
    }
    if (argc != 4) return 2;
    size_t times = strtoull(argv[3], nullptr, 10);
    uint64_t start;
    if (strcmp(argv[1], "part") == 0) {
        begin();
        for (int i = 0; i < FRAMES / 2; i++) update(A, A);
        take();
        start = clocked();
        if (strcmp(argv[2], "update") == 0)
            for (size_t i = 0; i < times; i++) {
                if (i % FRAMES == 0) begin();
                update(A, A);
                take();
            }
        else if (strcmp(argv[2], "mix") == 0)
            for (size_t i = 0; i < times; i++) mix(pulse, SAMPLES, out), sounded(out, SAMPLES);
        else
            for (size_t i = 0; i < times; i++) draw();
        printf("%llu %llu\n", clocked() - start, total);
        end();
        return 0;
    }
    match();
    start = clocked();
    for (size_t i = 0; i < times; i++) match();
    uint64_t taken = clocked() - start;
    struct rusage use;
    if (getrusage(RUSAGE_SELF, &use) != 0) return 1;
    printf("%llu %llu\n", strcmp(argv[1], "time") == 0 ? taken : (unsigned long long)use.ru_maxrss, (unsigned long long)total);
    return 0;
}
