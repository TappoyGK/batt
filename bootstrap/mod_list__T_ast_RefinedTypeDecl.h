#pragma once
#include "_batt_plat.h"
#include "mod_ast.h"

typedef struct batt_m_list__T_ast_RefinedTypeDecl_List batt_m_list__T_ast_RefinedTypeDecl_List;
BATT_DECLARE_SLICE(m_list__T_ast_RefinedTypeDecl_List, batt_m_list__T_ast_RefinedTypeDecl_List)
struct batt_m_list__T_ast_RefinedTypeDecl_List {
    batt_mut_slice_m_ast_RefinedTypeDecl data;
    int64_t used;
    batt_m_ast_RefinedTypeDecl dummy;
};

extern batt_m_list__T_ast_RefinedTypeDecl_List batt_m_list__T_ast_RefinedTypeDecl_make(batt_arena *arena, int64_t cap, batt_m_ast_RefinedTypeDecl dummy);
extern void batt_m_list__T_ast_RefinedTypeDecl_List_push(batt_arena *arena, batt_m_list__T_ast_RefinedTypeDecl_List *self, batt_m_ast_RefinedTypeDecl v);
extern batt_m_ast_RefinedTypeDecl batt_m_list__T_ast_RefinedTypeDecl_List_pop(batt_arena *arena, batt_m_list__T_ast_RefinedTypeDecl_List *self);
extern int64_t batt_m_list__T_ast_RefinedTypeDecl_List_len(batt_arena *arena, const batt_m_list__T_ast_RefinedTypeDecl_List *self);
extern batt_slice_m_ast_RefinedTypeDecl batt_m_list__T_ast_RefinedTypeDecl_List_slice(batt_arena *arena, const batt_m_list__T_ast_RefinedTypeDecl_List *self);

