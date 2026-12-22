#pragma once
#include "_batt_plat.h"
#include "mod_batt_lang__ast.h"

typedef struct batt_m_util__list__T_batt_lang__ast_Param_Chunk batt_m_util__list__T_batt_lang__ast_Param_Chunk;
typedef struct batt_m_util__list__T_batt_lang__ast_Param_List batt_m_util__list__T_batt_lang__ast_Param_List;
typedef struct batt_m_util__list__T_batt_lang__ast_Param_OptChunk batt_m_util__list__T_batt_lang__ast_Param_OptChunk;
BATT_DECLARE_SLICE(m_util__list__T_batt_lang__ast_Param_Chunk, batt_m_util__list__T_batt_lang__ast_Param_Chunk)
BATT_DECLARE_SLICE(m_util__list__T_batt_lang__ast_Param_List, batt_m_util__list__T_batt_lang__ast_Param_List)
BATT_DECLARE_SLICE(m_util__list__T_batt_lang__ast_Param_OptChunk, batt_m_util__list__T_batt_lang__ast_Param_OptChunk)
typedef enum batt_m_util__list__T_batt_lang__ast_Param_OptChunk_tag : int32_t {
    batt_m_util__list__T_batt_lang__ast_Param_OptChunk_tag_None = 0,
    batt_m_util__list__T_batt_lang__ast_Param_OptChunk_tag_Some = 1,
} batt_m_util__list__T_batt_lang__ast_Param_OptChunk_tag;
struct batt_m_util__list__T_batt_lang__ast_Param_OptChunk {
    batt_m_util__list__T_batt_lang__ast_Param_OptChunk_tag tag;
    union {
        batt_m_util__list__T_batt_lang__ast_Param_Chunk *Some;
    } data;
};
struct batt_m_util__list__T_batt_lang__ast_Param_Chunk {
    batt_mut_slice_m_batt_lang__ast_Param data;
    int64_t used;
    batt_m_util__list__T_batt_lang__ast_Param_OptChunk prev_chunk;
    batt_m_util__list__T_batt_lang__ast_Param_OptChunk next_chunk;
};
struct batt_m_util__list__T_batt_lang__ast_Param_List {
    batt_m_util__list__T_batt_lang__ast_Param_OptChunk head;
    batt_m_util__list__T_batt_lang__ast_Param_OptChunk tail;
    int64_t count;
};
BATT_DEFINE_SLICE_OPS(m_util__list__T_batt_lang__ast_Param_Chunk, batt_m_util__list__T_batt_lang__ast_Param_Chunk)
BATT_DEFINE_SLICE_OPS(m_util__list__T_batt_lang__ast_Param_List, batt_m_util__list__T_batt_lang__ast_Param_List)
BATT_DEFINE_SLICE_OPS(m_util__list__T_batt_lang__ast_Param_OptChunk, batt_m_util__list__T_batt_lang__ast_Param_OptChunk)

#ifndef _BATT_OPT_ptr_m_batt_lang__ast_Param
#define _BATT_OPT_ptr_m_batt_lang__ast_Param
typedef struct batt_opt_ptr_m_batt_lang__ast_Param { bool ok; const batt_m_batt_lang__ast_Param *value; } batt_opt_ptr_m_batt_lang__ast_Param;
#endif
#ifndef _BATT_OPT_ptr_m_util__list__T_batt_lang__ast_Param_Chunk
#define _BATT_OPT_ptr_m_util__list__T_batt_lang__ast_Param_Chunk
typedef struct batt_opt_ptr_m_util__list__T_batt_lang__ast_Param_Chunk { bool ok; const batt_m_util__list__T_batt_lang__ast_Param_Chunk *value; } batt_opt_ptr_m_util__list__T_batt_lang__ast_Param_Chunk;
#endif

extern int64_t batt_m_util__list__T_batt_lang__ast_Param_List_len(batt_arena *arena, const batt_m_util__list__T_batt_lang__ast_Param_List *self);
extern batt_m_util__list__T_batt_lang__ast_Param_List batt_m_util__list__T_batt_lang__ast_Param_make(batt_arena *arena);
extern void batt_m_util__list__T_batt_lang__ast_Param_List_push(batt_arena *arena, batt_m_util__list__T_batt_lang__ast_Param_List *self, batt_m_batt_lang__ast_Param v);
extern batt_m_batt_lang__ast_Param batt_m_util__list__T_batt_lang__ast_Param_List_pop(batt_arena *arena, batt_m_util__list__T_batt_lang__ast_Param_List *self);
extern void batt_m_util__list__T_batt_lang__ast_Param_List_drop(batt_arena *arena, batt_m_util__list__T_batt_lang__ast_Param_List *self);
extern batt_opt_ptr_m_batt_lang__ast_Param batt_m_util__list__T_batt_lang__ast_Param_List_last(batt_arena *arena, const batt_m_util__list__T_batt_lang__ast_Param_List *self);
extern batt_opt_ptr_m_util__list__T_batt_lang__ast_Param_Chunk batt_m_util__list__T_batt_lang__ast_Param_List_first_chunk(batt_arena *arena, const batt_m_util__list__T_batt_lang__ast_Param_List *self);
extern batt_slice_m_batt_lang__ast_Param batt_m_util__list__T_batt_lang__ast_Param_Chunk_items(batt_arena *arena, const batt_m_util__list__T_batt_lang__ast_Param_Chunk *self);
extern batt_opt_ptr_m_util__list__T_batt_lang__ast_Param_Chunk batt_m_util__list__T_batt_lang__ast_Param_Chunk_next(batt_arena *arena, const batt_m_util__list__T_batt_lang__ast_Param_Chunk *self);
extern batt_slice_m_batt_lang__ast_Param batt_m_util__list__T_batt_lang__ast_Param_List_slice(batt_arena *arena, const batt_m_util__list__T_batt_lang__ast_Param_List *self);

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__ast_Param _batt_call_fn_batt_m_util__list__T_batt_lang__ast_Param_List_pop(batt_arena *arena, batt_m_util__list__T_batt_lang__ast_Param_List *self, const char *, int) {
    return batt_m_util__list__T_batt_lang__ast_Param_List_pop(arena, self);
}
#else
static inline batt_m_batt_lang__ast_Param _batt_call_fn_batt_m_util__list__T_batt_lang__ast_Param_List_pop(batt_arena *arena, batt_m_util__list__T_batt_lang__ast_Param_List *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__list__T_batt_lang__ast_Param_List_len(arena, self) > INT64_C(0)), "requires failed: pop", _batt_file, _batt_line);
    return batt_m_util__list__T_batt_lang__ast_Param_List_pop(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_util__list__T_batt_lang__ast_Param_List_drop(batt_arena *arena, batt_m_util__list__T_batt_lang__ast_Param_List *self, const char *, int) {
    batt_m_util__list__T_batt_lang__ast_Param_List_drop(arena, self);
}
#else
static inline void _batt_call_fn_batt_m_util__list__T_batt_lang__ast_Param_List_drop(batt_arena *arena, batt_m_util__list__T_batt_lang__ast_Param_List *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__list__T_batt_lang__ast_Param_List_len(arena, self) > INT64_C(0)), "requires failed: drop", _batt_file, _batt_line);
    batt_m_util__list__T_batt_lang__ast_Param_List_drop(arena, self);
}
#endif

