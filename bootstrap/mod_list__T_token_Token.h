#pragma once
#include "_batt_plat.h"
#include "mod_token.h"

typedef struct batt_m_list__T_token_Token_List batt_m_list__T_token_Token_List;
BATT_DECLARE_SLICE(m_list__T_token_Token_List, batt_m_list__T_token_Token_List)
struct batt_m_list__T_token_Token_List {
    batt_mut_slice_m_token_Token data;
    int64_t used;
    batt_m_token_Token dummy;
};

extern batt_m_list__T_token_Token_List batt_m_list__T_token_Token_make(batt_arena *arena, int64_t cap, batt_m_token_Token dummy);
extern void batt_m_list__T_token_Token_List_push(batt_arena *arena, batt_m_list__T_token_Token_List *self, batt_m_token_Token v);
extern batt_m_token_Token batt_m_list__T_token_Token_List_pop(batt_arena *arena, batt_m_list__T_token_Token_List *self);
extern int64_t batt_m_list__T_token_Token_List_len(batt_arena *arena, const batt_m_list__T_token_Token_List *self);
extern batt_slice_m_token_Token batt_m_list__T_token_Token_List_slice(batt_arena *arena, const batt_m_list__T_token_Token_List *self);

