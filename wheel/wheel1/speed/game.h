// 対戦ゲームの測定で、共通のホストと、手書き版と生成版が共有する操作。
#pragma once
#include <stddef.h>
#include <stdint.h>

enum { IDLE, A, B, C };
enum { PAPER, MUTED, BLUE, RED, GOLD, SLATE, INDIGO, ROSE };

// RANGED は、整数に範囲を付けた版（ranged.py）。
#ifdef RANGED
typedef int16_t Sample;
typedef int32_t Mixed;
#else
typedef int32_t Sample;
typedef int64_t Mixed;
#endif

// ホストが受け取る描画命令。文字列は、呼び出しの間だけ読める。
void box(int64_t x, int64_t y, int64_t w, int64_t h, int ink);
void label(int64_t x, int64_t y, const char *text, size_t bytes, int ink);
void restart(int64_t x, int64_t y, int64_t w, int64_t h, const char *text, size_t bytes);

// 進めている状態と、取得した状態を一つずつ持つ。取得した後に進めても、取得した状態と発音は変わらない。
void begin(void);                                            // 新しい対戦。取得していない発音は捨てる
void update(int left, int right);
void take(void);                                             // 状態と、前の取得より後の発音を取得する
void mix(const Sample *block, size_t n, Mixed *out);         // 取得した状態で合成する。結果はあふれない
void draw(void);                                             // 進めている状態を描く
void end(void);                                              // 持っている領域をすべて手放す
