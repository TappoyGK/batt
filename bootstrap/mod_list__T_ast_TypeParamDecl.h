#pragma once
#include "_batt_plat.h"
#include "mod_ast.h"

typedef struct batt_m_list__T_ast_TypeParamDecl_List batt_m_list__T_ast_TypeParamDecl_List;
BATT_DECLARE_SLICE(m_list__T_ast_TypeParamDecl_List, batt_m_list__T_ast_TypeParamDecl_List)
struct batt_m_list__T_ast_TypeParamDecl_List {
    batt_mut_slice_m_ast_TypeParamDecl data;
    int64_t used;
    batt_m_ast_TypeParamDecl dummy;
};

extern batt_m_list__T_ast_TypeParamDecl_List batt_m_list__T_ast_TypeParamDecl_make(batt_arena *arena, int64_t cap, batt_m_ast_TypeParamDecl dummy);
extern void batt_m_list__T_ast_TypeParamDecl_List_push(batt_arena *arena, batt_m_list__T_ast_TypeParamDecl_List *self, batt_m_ast_TypeParamDecl v);
extern batt_m_ast_TypeParamDecl batt_m_list__T_ast_TypeParamDecl_List_pop(batt_arena *arena, batt_m_list__T_ast_TypeParamDecl_List *self);
extern int64_t batt_m_list__T_ast_TypeParamDecl_List_len(batt_arena *arena, const batt_m_list__T_ast_TypeParamDecl_List *self);
extern batt_slice_m_ast_TypeParamDecl batt_m_list__T_ast_TypeParamDecl_List_slice(batt_arena *arena, const batt_m_list__T_ast_TypeParamDecl_List *self);

