#pragma once
#include "_batt_plat.h"

typedef struct batt_m_util__diag_Pos batt_m_util__diag_Pos;
typedef struct batt_m_util__diag_Diag batt_m_util__diag_Diag;
BATT_DECLARE_SLICE(m_util__diag_Pos, batt_m_util__diag_Pos)
BATT_DECLARE_SLICE(m_util__diag_Diag, batt_m_util__diag_Diag)
struct batt_m_util__diag_Pos {
    batt_text file;
    int64_t line;
    int64_t col;
};
struct batt_m_util__diag_Diag {
    batt_m_util__diag_Pos pos;
    batt_text message;
};
BATT_DEFINE_SLICE_OPS(m_util__diag_Pos, batt_m_util__diag_Pos)
BATT_DEFINE_SLICE_OPS(m_util__diag_Diag, batt_m_util__diag_Diag)

extern batt_m_util__diag_Pos batt_m_util__diag_make_pos(batt_arena *arena, batt_text file, int64_t line, int64_t col);
extern batt_m_util__diag_Diag batt_m_util__diag_make(batt_arena *arena, batt_m_util__diag_Pos pos, batt_text message);
extern batt_text batt_m_util__diag_format(batt_arena *arena, batt_m_util__diag_Diag d);

#ifdef BATT_NO_CONTRACTS
static inline batt_m_util__diag_Pos _batt_call_fn_batt_m_util__diag_make_pos(batt_arena *arena, batt_text file, int64_t line, int64_t col, const char *, int) {
    return batt_m_util__diag_make_pos(arena, file, line, col);
}
#else
static inline batt_m_util__diag_Pos _batt_call_fn_batt_m_util__diag_make_pos(batt_arena *arena, batt_text file, int64_t line, int64_t col, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((line >= INT64_C(0)) && (col >= INT64_C(0))), "requires failed: make_pos", _batt_file, _batt_line);
    return batt_m_util__diag_make_pos(arena, file, line, col);
}
#endif

