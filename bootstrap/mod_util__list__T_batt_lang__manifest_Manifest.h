#pragma once
#include "_batt_plat.h"
#include "mod_batt_lang__manifest.h"

typedef struct batt_m_util__list__T_batt_lang__manifest_Manifest_Chunk batt_m_util__list__T_batt_lang__manifest_Manifest_Chunk;
typedef struct batt_m_util__list__T_batt_lang__manifest_Manifest_List batt_m_util__list__T_batt_lang__manifest_Manifest_List;
typedef struct batt_m_util__list__T_batt_lang__manifest_Manifest_OptChunk batt_m_util__list__T_batt_lang__manifest_Manifest_OptChunk;
typedef struct batt_m_util__list__T_batt_lang__manifest_Manifest_OptRoChunk batt_m_util__list__T_batt_lang__manifest_Manifest_OptRoChunk;
BATT_DECLARE_SLICE(m_util__list__T_batt_lang__manifest_Manifest_Chunk, batt_m_util__list__T_batt_lang__manifest_Manifest_Chunk)
BATT_DECLARE_SLICE(m_util__list__T_batt_lang__manifest_Manifest_List, batt_m_util__list__T_batt_lang__manifest_Manifest_List)
BATT_DECLARE_SLICE(m_util__list__T_batt_lang__manifest_Manifest_OptChunk, batt_m_util__list__T_batt_lang__manifest_Manifest_OptChunk)
BATT_DECLARE_SLICE(m_util__list__T_batt_lang__manifest_Manifest_OptRoChunk, batt_m_util__list__T_batt_lang__manifest_Manifest_OptRoChunk)
typedef enum batt_m_util__list__T_batt_lang__manifest_Manifest_OptChunk_tag : int32_t {
    batt_m_util__list__T_batt_lang__manifest_Manifest_OptChunk_tag_None = 0,
    batt_m_util__list__T_batt_lang__manifest_Manifest_OptChunk_tag_Some = 1,
} batt_m_util__list__T_batt_lang__manifest_Manifest_OptChunk_tag;
struct batt_m_util__list__T_batt_lang__manifest_Manifest_OptChunk {
    batt_m_util__list__T_batt_lang__manifest_Manifest_OptChunk_tag tag;
    union {
        batt_m_util__list__T_batt_lang__manifest_Manifest_Chunk *Some;
    } data;
};
typedef enum batt_m_util__list__T_batt_lang__manifest_Manifest_OptRoChunk_tag : int32_t {
    batt_m_util__list__T_batt_lang__manifest_Manifest_OptRoChunk_tag_None = 0,
    batt_m_util__list__T_batt_lang__manifest_Manifest_OptRoChunk_tag_Some = 1,
} batt_m_util__list__T_batt_lang__manifest_Manifest_OptRoChunk_tag;
struct batt_m_util__list__T_batt_lang__manifest_Manifest_OptRoChunk {
    batt_m_util__list__T_batt_lang__manifest_Manifest_OptRoChunk_tag tag;
    union {
        const batt_m_util__list__T_batt_lang__manifest_Manifest_Chunk *Some;
    } data;
};
struct batt_m_util__list__T_batt_lang__manifest_Manifest_Chunk {
    batt_mut_slice_m_batt_lang__manifest_Manifest items;
    batt_m_util__list__T_batt_lang__manifest_Manifest_OptRoChunk next;
    batt_m_util__list__T_batt_lang__manifest_Manifest_OptChunk prev;
};
struct batt_m_util__list__T_batt_lang__manifest_Manifest_List {
    batt_m_util__list__T_batt_lang__manifest_Manifest_OptRoChunk head;
    batt_m_util__list__T_batt_lang__manifest_Manifest_OptChunk tail;
    int64_t count;
};

extern int64_t batt_m_util__list__T_batt_lang__manifest_Manifest_List_len(batt_arena *arena, const batt_m_util__list__T_batt_lang__manifest_Manifest_List *self);
extern batt_m_util__list__T_batt_lang__manifest_Manifest_List batt_m_util__list__T_batt_lang__manifest_Manifest_make(batt_arena *arena);
extern void batt_m_util__list__T_batt_lang__manifest_Manifest_List_push(batt_arena *arena, batt_m_util__list__T_batt_lang__manifest_Manifest_List *self, batt_m_batt_lang__manifest_Manifest v);
extern batt_m_batt_lang__manifest_Manifest batt_m_util__list__T_batt_lang__manifest_Manifest_List_pop(batt_arena *arena, batt_m_util__list__T_batt_lang__manifest_Manifest_List *self);
extern void batt_m_util__list__T_batt_lang__manifest_Manifest_List_drop(batt_arena *arena, batt_m_util__list__T_batt_lang__manifest_Manifest_List *self);
extern batt_slice_m_batt_lang__manifest_Manifest batt_m_util__list__T_batt_lang__manifest_Manifest_List_slice(batt_arena *arena, const batt_m_util__list__T_batt_lang__manifest_Manifest_List *self);

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__manifest_Manifest _batt_call_fn_batt_m_util__list__T_batt_lang__manifest_Manifest_List_pop(batt_arena *arena, batt_m_util__list__T_batt_lang__manifest_Manifest_List *self, const char *, int) {
    return batt_m_util__list__T_batt_lang__manifest_Manifest_List_pop(arena, self);
}
#else
static inline batt_m_batt_lang__manifest_Manifest _batt_call_fn_batt_m_util__list__T_batt_lang__manifest_Manifest_List_pop(batt_arena *arena, batt_m_util__list__T_batt_lang__manifest_Manifest_List *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__list__T_batt_lang__manifest_Manifest_List_len(arena, self) > INT64_C(0)), "requires failed: pop", _batt_file, _batt_line);
    return batt_m_util__list__T_batt_lang__manifest_Manifest_List_pop(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_util__list__T_batt_lang__manifest_Manifest_List_drop(batt_arena *arena, batt_m_util__list__T_batt_lang__manifest_Manifest_List *self, const char *, int) {
    batt_m_util__list__T_batt_lang__manifest_Manifest_List_drop(arena, self);
}
#else
static inline void _batt_call_fn_batt_m_util__list__T_batt_lang__manifest_Manifest_List_drop(batt_arena *arena, batt_m_util__list__T_batt_lang__manifest_Manifest_List *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__list__T_batt_lang__manifest_Manifest_List_len(arena, self) > INT64_C(0)), "requires failed: drop", _batt_file, _batt_line);
    batt_m_util__list__T_batt_lang__manifest_Manifest_List_drop(arena, self);
}
#endif

