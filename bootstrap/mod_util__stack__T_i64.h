#pragma once
#include "_batt_plat.h"

typedef struct batt_m_util__stack__T_i64_Stack batt_m_util__stack__T_i64_Stack;
BATT_DECLARE_SLICE(m_util__stack__T_i64_Stack, batt_m_util__stack__T_i64_Stack)
struct batt_m_util__stack__T_i64_Stack {
    batt_mut_slice_i64 data;
    int64_t count;
};
BATT_DEFINE_SLICE_OPS(m_util__stack__T_i64_Stack, batt_m_util__stack__T_i64_Stack)

extern batt_m_util__stack__T_i64_Stack batt_m_util__stack__T_i64_make(batt_arena *arena);
extern void batt_m_util__stack__T_i64_Stack_push(batt_arena *arena, batt_m_util__stack__T_i64_Stack *self, int64_t v);
extern batt_opt_i64 batt_m_util__stack__T_i64_Stack_pop(batt_arena *arena, batt_m_util__stack__T_i64_Stack *self);

