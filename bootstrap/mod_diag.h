#pragma once
#include "_batt_plat.h"

typedef struct batt_m_diag_Pos batt_m_diag_Pos;
typedef struct batt_m_diag_Diag batt_m_diag_Diag;
BATT_DECLARE_SLICE(m_diag_Pos, batt_m_diag_Pos)
BATT_DECLARE_SLICE(m_diag_Diag, batt_m_diag_Diag)
struct batt_m_diag_Pos {
    batt_text file;
    int64_t line;
    int64_t col;
};
struct batt_m_diag_Diag {
    batt_m_diag_Pos pos;
    batt_text message;
};
BATT_DEFINE_SLICE_OPS(m_diag_Pos, batt_m_diag_Pos)
BATT_DEFINE_SLICE_OPS(m_diag_Diag, batt_m_diag_Diag)

extern batt_m_diag_Pos batt_m_diag_make_pos(batt_arena *arena, batt_text file, int64_t line, int64_t col);
extern batt_m_diag_Diag batt_m_diag_make(batt_arena *arena, batt_m_diag_Pos pos, batt_text message);
extern batt_text batt_m_diag_format(batt_arena *arena, batt_m_diag_Diag d);

