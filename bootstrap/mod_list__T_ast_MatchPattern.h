#pragma once
#include "_batt_plat.h"
#include "mod_ast.h"

typedef struct batt_m_list__T_ast_MatchPattern_List batt_m_list__T_ast_MatchPattern_List;
BATT_DECLARE_SLICE(m_list__T_ast_MatchPattern_List, batt_m_list__T_ast_MatchPattern_List)
struct batt_m_list__T_ast_MatchPattern_List {
    batt_mut_slice_m_ast_MatchPattern data;
    int64_t used;
    batt_m_ast_MatchPattern dummy;
};

extern batt_m_list__T_ast_MatchPattern_List batt_m_list__T_ast_MatchPattern_make(batt_arena *arena, int64_t cap, batt_m_ast_MatchPattern dummy);
extern void batt_m_list__T_ast_MatchPattern_List_push(batt_arena *arena, batt_m_list__T_ast_MatchPattern_List *self, batt_m_ast_MatchPattern v);
extern batt_m_ast_MatchPattern batt_m_list__T_ast_MatchPattern_List_pop(batt_arena *arena, batt_m_list__T_ast_MatchPattern_List *self);
extern int64_t batt_m_list__T_ast_MatchPattern_List_len(batt_arena *arena, const batt_m_list__T_ast_MatchPattern_List *self);
extern batt_slice_m_ast_MatchPattern batt_m_list__T_ast_MatchPattern_List_slice(batt_arena *arena, const batt_m_list__T_ast_MatchPattern_List *self);

