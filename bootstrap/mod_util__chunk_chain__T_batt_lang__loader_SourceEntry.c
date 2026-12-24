#include "_batt_plat.h"
#include "mod_util__chunk_chain__T_batt_lang__loader_SourceEntry.h"
#include "mod_batt_lang__loader.h"

#ifndef _BATT_OPT_ptr_m_batt_lang__loader_SourceEntry
#define _BATT_OPT_ptr_m_batt_lang__loader_SourceEntry
typedef struct batt_opt_ptr_m_batt_lang__loader_SourceEntry { bool ok; const batt_m_batt_lang__loader_SourceEntry *value; } batt_opt_ptr_m_batt_lang__loader_SourceEntry;
#endif
#ifndef _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk
#define _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk
typedef struct batt_opt_ptr_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk { bool ok; const batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk *value; } batt_opt_ptr_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk;
#endif

static void batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk_put(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk *self, batt_m_batt_lang__loader_SourceEntry v);

static inline batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk *_batt_new_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk val) {
    batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk *p = BATT_ARENA_NEW(arena, batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk);
    *p = val;
    return p;
}

int64_t batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain_len(batt_arena *, const batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain *self) {
    {
        int64_t _batt_result = self->count;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((_batt_result >= INT64_C(0)), "ensures failed: len");
#endif
        return _batt_result;
    }
}

#ifdef BATT_NO_CONTRACTS
batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_make(batt_arena *) {
#else
batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_make(batt_arena *arena) {
#endif
    {
        batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain _batt_result = (batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain){
            .head = ((batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk){ .tag = batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk_tag_None }),
            .tail = ((batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk){ .tag = batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk_tag_None }),
            .count = INT64_C(0),
        };
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain_len(arena, (const batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain[1]){ _batt_result }) == INT64_C(0)), "ensures failed: make");
#endif
        return _batt_result;
    }
}

void batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain_push(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain *self, batt_m_batt_lang__loader_SourceEntry v) {
    int64_t cap = INT64_C(4);
    {
        batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk *_batt_m_0 = &self->tail;
        if (_batt_m_0->tag == batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk_tag_Some) {
            batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk *t = _batt_m_0->data.Some;
            if (t->used < (int64_t)(*(&t->data))->cap) {
                batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk_put(arena, t, v);
                self->count = batt_add_i64(self->count, INT64_C(1));
                return;
            }
            {
                batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk *_batt_m_1 = &t->next_chunk;
                if (_batt_m_1->tag == batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk_tag_Some) {
                    batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk *spare = _batt_m_1->data.Some;
                    batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk_put(arena, spare, v);
                    self->tail = t->next_chunk;
                    self->count = batt_add_i64(self->count, INT64_C(1));
                    return;
                }
            }
            cap = batt_mul_i64((int64_t)(*(&t->data))->cap, INT64_C(2));
            if (cap > INT64_C(1024)) {
                cap = INT64_C(1024);
            }
        }
    }
    batt_mut_slice_m_batt_lang__loader_SourceEntry buf = _batt_new_slice_cap_m_batt_lang__loader_SourceEntry(arena, cap, __FILE__, __LINE__);
    _batt_mut_slice_push_m_batt_lang__loader_SourceEntry(buf, v, __FILE__, __LINE__);
    batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk *nc = _batt_new_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk(arena, (batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk){
        .data = buf,
        .used = INT64_C(1),
        .prev_chunk = self->tail,
        .next_chunk = ((batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk){ .tag = batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk_tag_None }),
    });
    {
        batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk *_batt_m_2 = &self->tail;
        switch (_batt_m_2->tag) {
        case batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk_tag_Some: {
            batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk *t = _batt_m_2->data.Some;
            t->next_chunk = (batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk){ .tag = batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk_tag_Some, .data = { .Some = nc } };
            break;
        }
        case batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk_tag_None: {
            self->head = (batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk){ .tag = batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk_tag_Some, .data = { .Some = nc } };
            break;
        }
        }
    }
    self->tail = (batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk){ .tag = batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk_tag_Some, .data = { .Some = nc } };
    self->count = batt_add_i64(self->count, INT64_C(1));
}

batt_m_batt_lang__loader_SourceEntry batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain *self) {
    batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk *_batt_m_0 = &self->tail;
    if (_batt_m_0->tag != batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk_tag_Some) {
        batt_mut_slice_m_batt_lang__loader_SourceEntry empty = _batt_new_slice_empty_m_batt_lang__loader_SourceEntry(arena);
        return _batt_mut_slice_get_m_batt_lang__loader_SourceEntry(empty, INT64_C(0), __FILE__, __LINE__);
    }
    batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk *t = _batt_m_0->data.Some;
    batt_m_batt_lang__loader_SourceEntry v = _batt_mut_slice_get_m_batt_lang__loader_SourceEntry(t->data, batt_sub_i64(t->used, INT64_C(1)), __FILE__, __LINE__);
    t->used = batt_sub_i64(t->used, INT64_C(1));
    self->count = batt_sub_i64(self->count, INT64_C(1));
    if (t->used == INT64_C(0)) {
        {
            batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk *_batt_m_1 = &t->prev_chunk;
            if (_batt_m_1->tag == batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk_tag_Some) {
                self->tail = t->prev_chunk;
            }
        }
    }
    return v;
}

void batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain *self) {
    _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain_pop(arena, self, __FILE__, __LINE__);
}

batt_opt_ptr_m_batt_lang__loader_SourceEntry batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain_last(batt_arena *, const batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain *self) {
    const batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk *_batt_m_0 = &self->tail;
    if (_batt_m_0->tag != batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk_tag_Some) {
        return (batt_opt_ptr_m_batt_lang__loader_SourceEntry){ .ok = false };
    }
    const batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk *t = _batt_m_0->data.Some;
    if (t->used == INT64_C(0)) {
        return (batt_opt_ptr_m_batt_lang__loader_SourceEntry){ .ok = false };
    }
    return (batt_opt_ptr_m_batt_lang__loader_SourceEntry){ .ok = true, .value = _batt_slice_ptr_m_batt_lang__loader_SourceEntry(t->data, batt_sub_i64(t->used, INT64_C(1)), __FILE__, __LINE__) };
}

batt_opt_ptr_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain_first_chunk(batt_arena *, const batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain *self) {
    const batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk *_batt_m_0 = &self->head;
    if (_batt_m_0->tag != batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk_tag_Some) {
        return (batt_opt_ptr_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk){ .ok = false };
    }
    const batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk *h = _batt_m_0->data.Some;
    if (h->used == INT64_C(0)) {
        return (batt_opt_ptr_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk){ .ok = false };
    }
    return (batt_opt_ptr_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk){ .ok = true, .value = h };
}

batt_slice_m_batt_lang__loader_SourceEntry batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk_as_slice(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk *self) {
    return _batt_slice_sub_m_batt_lang__loader_SourceEntry(arena, self->data, INT64_C(0), true, self->used, __FILE__, __LINE__);
}

batt_opt_ptr_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk_next(batt_arena *, const batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk *self) {
    const batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk *_batt_m_0 = &self->next_chunk;
    if (_batt_m_0->tag != batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_OptChunk_tag_Some) {
        return (batt_opt_ptr_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk){ .ok = false };
    }
    const batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk *n = _batt_m_0->data.Some;
    if (n->used == INT64_C(0)) {
        return (batt_opt_ptr_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk){ .ok = false };
    }
    return (batt_opt_ptr_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk){ .ok = true, .value = n };
}

batt_slice_m_batt_lang__loader_SourceEntry batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain_to_slice(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain *self) {
    batt_opt_ptr_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk _batt_m_0 = batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain_first_chunk(arena, self);
    if (!_batt_m_0.ok) {
        {
            batt_slice_m_batt_lang__loader_SourceEntry _batt_result = _batt_as_ro_slice_m_batt_lang__loader_SourceEntry(_batt_new_slice_empty_m_batt_lang__loader_SourceEntry(arena));
#ifndef BATT_NO_CONTRACTS
            _BATT_CONTRACT(((int64_t)_batt_result->len == batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain_len(arena, self)), "ensures failed: to_slice");
#endif
            return _batt_result;
        }
    }
    const batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk *first = _batt_m_0.value;
    batt_mut_slice_m_batt_lang__loader_SourceEntry out = _batt_new_slice_cap_m_batt_lang__loader_SourceEntry(arena, self->count, __FILE__, __LINE__);
    const batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk *cur = first;
    while (true) {
        {
            int64_t _batt_e_1 = cur->used;
            for (int64_t i = INT64_C(0); i < _batt_e_1; i++) {
                _batt_mut_slice_push_m_batt_lang__loader_SourceEntry(out, _batt_slice_get_m_batt_lang__loader_SourceEntry(cur->data, i, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        batt_opt_ptr_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk _batt_m_2 = batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk_next(arena, cur);
        if (!_batt_m_2.ok) {
            break;
        }
        const batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk *nxt = _batt_m_2.value;
        cur = nxt;
    }
    {
        batt_slice_m_batt_lang__loader_SourceEntry _batt_result = _batt_as_ro_slice_m_batt_lang__loader_SourceEntry(out);
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((int64_t)_batt_result->len == batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_ChunkChain_len(arena, self)), "ensures failed: to_slice");
#endif
        return _batt_result;
    }
}

static void batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk_put(batt_arena *, batt_m_util__chunk_chain__T_batt_lang__loader_SourceEntry_Chunk *self, batt_m_batt_lang__loader_SourceEntry v) {
    if (self->used < (int64_t)(*(&self->data))->len) {
        _batt_mut_slice_set_m_batt_lang__loader_SourceEntry(self->data, self->used, v, __FILE__, __LINE__);
    } else {
        _batt_mut_slice_push_m_batt_lang__loader_SourceEntry(*(&self->data), v, __FILE__, __LINE__);
    }
    self->used = batt_add_i64(self->used, INT64_C(1));
}
