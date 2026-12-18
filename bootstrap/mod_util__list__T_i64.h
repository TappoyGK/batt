#pragma once
#include "_batt_plat.h"

typedef struct batt_m_util__list__T_i64_List batt_m_util__list__T_i64_List;
BATT_DECLARE_SLICE(m_util__list__T_i64_List, batt_m_util__list__T_i64_List)
struct batt_m_util__list__T_i64_List {
    batt_mut_slice_i64 data;
    int64_t used;
    int64_t dummy;
};

extern batt_m_util__list__T_i64_List batt_m_util__list__T_i64_make(batt_arena *arena, int64_t cap, int64_t dummy);
extern void batt_m_util__list__T_i64_List_push(batt_arena *arena, batt_m_util__list__T_i64_List *self, int64_t v);
extern int64_t batt_m_util__list__T_i64_List_pop(batt_arena *arena, batt_m_util__list__T_i64_List *self);
extern int64_t batt_m_util__list__T_i64_List_len(batt_arena *arena, const batt_m_util__list__T_i64_List *self);
extern batt_slice_i64 batt_m_util__list__T_i64_List_slice(batt_arena *arena, const batt_m_util__list__T_i64_List *self);

