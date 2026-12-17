#pragma once
#include "_batt_plat.h"
#include "mod_ast.h"

typedef struct batt_m_list__T_ast_EnumDecl_List batt_m_list__T_ast_EnumDecl_List;
BATT_DECLARE_SLICE(m_list__T_ast_EnumDecl_List, batt_m_list__T_ast_EnumDecl_List)
struct batt_m_list__T_ast_EnumDecl_List {
    batt_mut_slice_m_ast_EnumDecl data;
    int64_t used;
    batt_m_ast_EnumDecl dummy;
};

extern batt_m_list__T_ast_EnumDecl_List batt_m_list__T_ast_EnumDecl_make(batt_arena *arena, int64_t cap, batt_m_ast_EnumDecl dummy);
extern void batt_m_list__T_ast_EnumDecl_List_push(batt_arena *arena, batt_m_list__T_ast_EnumDecl_List *self, batt_m_ast_EnumDecl v);
extern batt_m_ast_EnumDecl batt_m_list__T_ast_EnumDecl_List_pop(batt_arena *arena, batt_m_list__T_ast_EnumDecl_List *self);
extern int64_t batt_m_list__T_ast_EnumDecl_List_len(batt_arena *arena, const batt_m_list__T_ast_EnumDecl_List *self);
extern batt_slice_m_ast_EnumDecl batt_m_list__T_ast_EnumDecl_List_slice(batt_arena *arena, const batt_m_list__T_ast_EnumDecl_List *self);

