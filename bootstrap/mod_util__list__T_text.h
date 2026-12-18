#pragma once
#include "_batt_plat.h"

typedef struct batt_m_util__list__T_text_List batt_m_util__list__T_text_List;
BATT_DECLARE_SLICE(m_util__list__T_text_List, batt_m_util__list__T_text_List)
struct batt_m_util__list__T_text_List {
    batt_mut_slice_text data;
    int64_t used;
    batt_text dummy;
};

extern batt_m_util__list__T_text_List batt_m_util__list__T_text_make(batt_arena *arena, int64_t cap, batt_text dummy);
extern void batt_m_util__list__T_text_List_push(batt_arena *arena, batt_m_util__list__T_text_List *self, batt_text v);
extern batt_text batt_m_util__list__T_text_List_pop(batt_arena *arena, batt_m_util__list__T_text_List *self);
extern int64_t batt_m_util__list__T_text_List_len(batt_arena *arena, const batt_m_util__list__T_text_List *self);
extern batt_slice_text batt_m_util__list__T_text_List_slice(batt_arena *arena, const batt_m_util__list__T_text_List *self);

