#pragma once
#include "_batt_plat.h"

typedef struct batt_m_util__chunk_chain__T_i64_Chunk batt_m_util__chunk_chain__T_i64_Chunk;
typedef struct batt_m_util__chunk_chain__T_i64_ChunkChain batt_m_util__chunk_chain__T_i64_ChunkChain;
typedef struct batt_m_util__chunk_chain__T_i64_OptChunk batt_m_util__chunk_chain__T_i64_OptChunk;
BATT_DECLARE_SLICE(m_util__chunk_chain__T_i64_Chunk, batt_m_util__chunk_chain__T_i64_Chunk)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_i64_ChunkChain, batt_m_util__chunk_chain__T_i64_ChunkChain)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_i64_OptChunk, batt_m_util__chunk_chain__T_i64_OptChunk)
typedef enum batt_m_util__chunk_chain__T_i64_OptChunk_tag : int32_t {
    batt_m_util__chunk_chain__T_i64_OptChunk_tag_None = 0,
    batt_m_util__chunk_chain__T_i64_OptChunk_tag_Some = 1,
} batt_m_util__chunk_chain__T_i64_OptChunk_tag;
struct batt_m_util__chunk_chain__T_i64_OptChunk {
    batt_m_util__chunk_chain__T_i64_OptChunk_tag tag;
    union {
        batt_m_util__chunk_chain__T_i64_Chunk *Some;
    } data;
};
struct batt_m_util__chunk_chain__T_i64_Chunk {
    batt_mut_slice_i64 data;
    int64_t used;
    batt_m_util__chunk_chain__T_i64_OptChunk prev_chunk;
    batt_m_util__chunk_chain__T_i64_OptChunk next_chunk;
};
struct batt_m_util__chunk_chain__T_i64_ChunkChain {
    batt_m_util__chunk_chain__T_i64_OptChunk head;
    batt_m_util__chunk_chain__T_i64_OptChunk tail;
    int64_t count;
};
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_i64_Chunk, batt_m_util__chunk_chain__T_i64_Chunk)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_i64_ChunkChain, batt_m_util__chunk_chain__T_i64_ChunkChain)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_i64_OptChunk, batt_m_util__chunk_chain__T_i64_OptChunk)

#ifndef _BATT_OPT_ptr_i64
#define _BATT_OPT_ptr_i64
typedef struct batt_opt_ptr_i64 { bool ok; const int64_t *value; } batt_opt_ptr_i64;
#endif
#ifndef _BATT_OPT_ptr_m_util__chunk_chain__T_i64_Chunk
#define _BATT_OPT_ptr_m_util__chunk_chain__T_i64_Chunk
typedef struct batt_opt_ptr_m_util__chunk_chain__T_i64_Chunk { bool ok; const batt_m_util__chunk_chain__T_i64_Chunk *value; } batt_opt_ptr_m_util__chunk_chain__T_i64_Chunk;
#endif

extern int64_t batt_m_util__chunk_chain__T_i64_ChunkChain_len(batt_arena *arena, const batt_m_util__chunk_chain__T_i64_ChunkChain *self);
extern batt_m_util__chunk_chain__T_i64_ChunkChain batt_m_util__chunk_chain__T_i64_make(batt_arena *arena);
extern void batt_m_util__chunk_chain__T_i64_ChunkChain_push(batt_arena *arena, batt_m_util__chunk_chain__T_i64_ChunkChain *self, int64_t v);
extern int64_t batt_m_util__chunk_chain__T_i64_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_i64_ChunkChain *self);
extern void batt_m_util__chunk_chain__T_i64_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_i64_ChunkChain *self);
extern batt_opt_ptr_i64 batt_m_util__chunk_chain__T_i64_ChunkChain_last(batt_arena *arena, const batt_m_util__chunk_chain__T_i64_ChunkChain *self);
extern batt_opt_ptr_m_util__chunk_chain__T_i64_Chunk batt_m_util__chunk_chain__T_i64_ChunkChain_first_chunk(batt_arena *arena, const batt_m_util__chunk_chain__T_i64_ChunkChain *self);
extern batt_slice_i64 batt_m_util__chunk_chain__T_i64_Chunk_as_slice(batt_arena *arena, const batt_m_util__chunk_chain__T_i64_Chunk *self);
extern batt_opt_ptr_m_util__chunk_chain__T_i64_Chunk batt_m_util__chunk_chain__T_i64_Chunk_next(batt_arena *arena, const batt_m_util__chunk_chain__T_i64_Chunk *self);
extern batt_slice_i64 batt_m_util__chunk_chain__T_i64_ChunkChain_to_slice(batt_arena *arena, const batt_m_util__chunk_chain__T_i64_ChunkChain *self);

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_util__chunk_chain__T_i64_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_i64_ChunkChain *self, const char *, int) {
    return batt_m_util__chunk_chain__T_i64_ChunkChain_pop(arena, self);
}
#else
static inline int64_t _batt_call_fn_batt_m_util__chunk_chain__T_i64_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_i64_ChunkChain *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__chunk_chain__T_i64_ChunkChain_len(arena, self) > INT64_C(0)), "requires failed: pop", _batt_file, _batt_line);
    return batt_m_util__chunk_chain__T_i64_ChunkChain_pop(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_util__chunk_chain__T_i64_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_i64_ChunkChain *self, const char *, int) {
    batt_m_util__chunk_chain__T_i64_ChunkChain_drop(arena, self);
}
#else
static inline void _batt_call_fn_batt_m_util__chunk_chain__T_i64_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_i64_ChunkChain *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__chunk_chain__T_i64_ChunkChain_len(arena, self) > INT64_C(0)), "requires failed: drop", _batt_file, _batt_line);
    batt_m_util__chunk_chain__T_i64_ChunkChain_drop(arena, self);
}
#endif

