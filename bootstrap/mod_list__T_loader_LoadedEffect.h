#pragma once
#include "_batt_plat.h"
#include "mod_loader.h"

typedef struct batt_m_list__T_loader_LoadedEffect_List batt_m_list__T_loader_LoadedEffect_List;
BATT_DECLARE_SLICE(m_list__T_loader_LoadedEffect_List, batt_m_list__T_loader_LoadedEffect_List)
struct batt_m_list__T_loader_LoadedEffect_List {
    batt_mut_slice_m_loader_LoadedEffect data;
    int64_t used;
    batt_m_loader_LoadedEffect dummy;
};

extern batt_m_list__T_loader_LoadedEffect_List batt_m_list__T_loader_LoadedEffect_make(batt_arena *arena, int64_t cap, batt_m_loader_LoadedEffect dummy);
extern void batt_m_list__T_loader_LoadedEffect_List_push(batt_arena *arena, batt_m_list__T_loader_LoadedEffect_List *self, batt_m_loader_LoadedEffect v);
extern batt_m_loader_LoadedEffect batt_m_list__T_loader_LoadedEffect_List_pop(batt_arena *arena, batt_m_list__T_loader_LoadedEffect_List *self);
extern int64_t batt_m_list__T_loader_LoadedEffect_List_len(batt_arena *arena, const batt_m_list__T_loader_LoadedEffect_List *self);
extern batt_slice_m_loader_LoadedEffect batt_m_list__T_loader_LoadedEffect_List_slice(batt_arena *arena, const batt_m_list__T_loader_LoadedEffect_List *self);

