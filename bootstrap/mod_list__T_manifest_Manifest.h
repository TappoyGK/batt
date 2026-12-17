#pragma once
#include "_batt_plat.h"
#include "mod_manifest.h"

typedef struct batt_m_list__T_manifest_Manifest_List batt_m_list__T_manifest_Manifest_List;
BATT_DECLARE_SLICE(m_list__T_manifest_Manifest_List, batt_m_list__T_manifest_Manifest_List)
struct batt_m_list__T_manifest_Manifest_List {
    batt_mut_slice_m_manifest_Manifest data;
    int64_t used;
    batt_m_manifest_Manifest dummy;
};

extern batt_m_list__T_manifest_Manifest_List batt_m_list__T_manifest_Manifest_make(batt_arena *arena, int64_t cap, batt_m_manifest_Manifest dummy);
extern void batt_m_list__T_manifest_Manifest_List_push(batt_arena *arena, batt_m_list__T_manifest_Manifest_List *self, batt_m_manifest_Manifest v);
extern batt_m_manifest_Manifest batt_m_list__T_manifest_Manifest_List_pop(batt_arena *arena, batt_m_list__T_manifest_Manifest_List *self);
extern int64_t batt_m_list__T_manifest_Manifest_List_len(batt_arena *arena, const batt_m_list__T_manifest_Manifest_List *self);
extern batt_slice_m_manifest_Manifest batt_m_list__T_manifest_Manifest_List_slice(batt_arena *arena, const batt_m_list__T_manifest_Manifest_List *self);

