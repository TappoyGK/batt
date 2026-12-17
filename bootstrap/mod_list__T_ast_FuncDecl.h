#pragma once
#include "_batt_plat.h"
#include "mod_ast.h"

typedef struct batt_m_list__T_ast_FuncDecl_List batt_m_list__T_ast_FuncDecl_List;
BATT_DECLARE_SLICE(m_list__T_ast_FuncDecl_List, batt_m_list__T_ast_FuncDecl_List)
struct batt_m_list__T_ast_FuncDecl_List {
    batt_mut_slice_m_ast_FuncDecl data;
    int64_t used;
    batt_m_ast_FuncDecl dummy;
};

extern batt_m_list__T_ast_FuncDecl_List batt_m_list__T_ast_FuncDecl_make(batt_arena *arena, int64_t cap, batt_m_ast_FuncDecl dummy);
extern void batt_m_list__T_ast_FuncDecl_List_push(batt_arena *arena, batt_m_list__T_ast_FuncDecl_List *self, batt_m_ast_FuncDecl v);
extern batt_m_ast_FuncDecl batt_m_list__T_ast_FuncDecl_List_pop(batt_arena *arena, batt_m_list__T_ast_FuncDecl_List *self);
extern int64_t batt_m_list__T_ast_FuncDecl_List_len(batt_arena *arena, const batt_m_list__T_ast_FuncDecl_List *self);
extern batt_slice_m_ast_FuncDecl batt_m_list__T_ast_FuncDecl_List_slice(batt_arena *arena, const batt_m_list__T_ast_FuncDecl_List *self);

