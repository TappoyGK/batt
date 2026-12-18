#pragma once
#include "_batt_plat.h"
#include "mod_batt_lang__loader.h"

typedef struct batt_m_util__list__T_batt_lang__loader_SourceEntry_List batt_m_util__list__T_batt_lang__loader_SourceEntry_List;
BATT_DECLARE_SLICE(m_util__list__T_batt_lang__loader_SourceEntry_List, batt_m_util__list__T_batt_lang__loader_SourceEntry_List)
struct batt_m_util__list__T_batt_lang__loader_SourceEntry_List {
    batt_mut_slice_m_batt_lang__loader_SourceEntry data;
    int64_t used;
    batt_m_batt_lang__loader_SourceEntry dummy;
};

extern int64_t batt_m_util__list__T_batt_lang__loader_SourceEntry_List_len(batt_arena *arena, const batt_m_util__list__T_batt_lang__loader_SourceEntry_List *self);
extern batt_m_util__list__T_batt_lang__loader_SourceEntry_List batt_m_util__list__T_batt_lang__loader_SourceEntry_make(batt_arena *arena, int64_t cap, batt_m_batt_lang__loader_SourceEntry dummy);
extern void batt_m_util__list__T_batt_lang__loader_SourceEntry_List_push(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_SourceEntry_List *self, batt_m_batt_lang__loader_SourceEntry v);
extern batt_m_batt_lang__loader_SourceEntry batt_m_util__list__T_batt_lang__loader_SourceEntry_List_pop(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_SourceEntry_List *self);
extern void batt_m_util__list__T_batt_lang__loader_SourceEntry_List_drop(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_SourceEntry_List *self);
extern batt_slice_m_batt_lang__loader_SourceEntry batt_m_util__list__T_batt_lang__loader_SourceEntry_List_slice(batt_arena *arena, const batt_m_util__list__T_batt_lang__loader_SourceEntry_List *self);

#ifdef BATT_NO_CONTRACTS
static inline batt_m_util__list__T_batt_lang__loader_SourceEntry_List _batt_call_fn_batt_m_util__list__T_batt_lang__loader_SourceEntry_make(batt_arena *arena, int64_t cap, batt_m_batt_lang__loader_SourceEntry dummy, const char *, int) {
    return batt_m_util__list__T_batt_lang__loader_SourceEntry_make(arena, cap, dummy);
}
#else
static inline batt_m_util__list__T_batt_lang__loader_SourceEntry_List _batt_call_fn_batt_m_util__list__T_batt_lang__loader_SourceEntry_make(batt_arena *arena, int64_t cap, batt_m_batt_lang__loader_SourceEntry dummy, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((cap >= INT64_C(0)), "requires failed: make", _batt_file, _batt_line);
    return batt_m_util__list__T_batt_lang__loader_SourceEntry_make(arena, cap, dummy);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__loader_SourceEntry _batt_call_fn_batt_m_util__list__T_batt_lang__loader_SourceEntry_List_pop(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_SourceEntry_List *self, const char *, int) {
    return batt_m_util__list__T_batt_lang__loader_SourceEntry_List_pop(arena, self);
}
#else
static inline batt_m_batt_lang__loader_SourceEntry _batt_call_fn_batt_m_util__list__T_batt_lang__loader_SourceEntry_List_pop(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_SourceEntry_List *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__list__T_batt_lang__loader_SourceEntry_List_len(arena, self) > INT64_C(0)), "requires failed: pop", _batt_file, _batt_line);
    return batt_m_util__list__T_batt_lang__loader_SourceEntry_List_pop(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_util__list__T_batt_lang__loader_SourceEntry_List_drop(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_SourceEntry_List *self, const char *, int) {
    batt_m_util__list__T_batt_lang__loader_SourceEntry_List_drop(arena, self);
}
#else
static inline void _batt_call_fn_batt_m_util__list__T_batt_lang__loader_SourceEntry_List_drop(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_SourceEntry_List *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__list__T_batt_lang__loader_SourceEntry_List_len(arena, self) > INT64_C(0)), "requires failed: drop", _batt_file, _batt_line);
    batt_m_util__list__T_batt_lang__loader_SourceEntry_List_drop(arena, self);
}
#endif

