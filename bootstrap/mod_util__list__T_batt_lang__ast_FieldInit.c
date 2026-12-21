#include "_batt_plat.h"
#include "mod_util__list__T_batt_lang__ast_FieldInit.h"
#include "mod_batt_lang__ast.h"

#ifndef _BATT_OPT_ptr_m_batt_lang__ast_FieldInit
#define _BATT_OPT_ptr_m_batt_lang__ast_FieldInit
typedef struct batt_opt_ptr_m_batt_lang__ast_FieldInit { bool ok; const batt_m_batt_lang__ast_FieldInit *value; } batt_opt_ptr_m_batt_lang__ast_FieldInit;
#endif
#ifndef _BATT_OPT_ptr_m_util__list__T_batt_lang__ast_FieldInit_Chunk
#define _BATT_OPT_ptr_m_util__list__T_batt_lang__ast_FieldInit_Chunk
typedef struct batt_opt_ptr_m_util__list__T_batt_lang__ast_FieldInit_Chunk { bool ok; const batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk *value; } batt_opt_ptr_m_util__list__T_batt_lang__ast_FieldInit_Chunk;
#endif


static inline batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk *_batt_new_m_util__list__T_batt_lang__ast_FieldInit_Chunk(batt_arena *arena, batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk val) {
    batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk *p = BATT_ARENA_NEW(arena, batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk);
    *p = val;
    return p;
}

int64_t batt_m_util__list__T_batt_lang__ast_FieldInit_List_len(batt_arena *, const batt_m_util__list__T_batt_lang__ast_FieldInit_List *self) {
    {
        int64_t _batt_result = self->count;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((_batt_result >= INT64_C(0)), "ensures failed: len");
#endif
        return _batt_result;
    }
}

#ifdef BATT_NO_CONTRACTS
batt_m_util__list__T_batt_lang__ast_FieldInit_List batt_m_util__list__T_batt_lang__ast_FieldInit_make(batt_arena *) {
#else
batt_m_util__list__T_batt_lang__ast_FieldInit_List batt_m_util__list__T_batt_lang__ast_FieldInit_make(batt_arena *arena) {
#endif
    {
        batt_m_util__list__T_batt_lang__ast_FieldInit_List _batt_result = (batt_m_util__list__T_batt_lang__ast_FieldInit_List){
        .head = ((batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk){ .tag = batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk_tag_None }),
        .tail = ((batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk){ .tag = batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk_tag_None }),
        .count = INT64_C(0),
    };
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((batt_m_util__list__T_batt_lang__ast_FieldInit_List_len(arena, (const batt_m_util__list__T_batt_lang__ast_FieldInit_List[1]){ _batt_result }) == INT64_C(0)), "ensures failed: make");
#endif
        return _batt_result;
    }
}

void batt_m_util__list__T_batt_lang__ast_FieldInit_List_push(batt_arena *arena, batt_m_util__list__T_batt_lang__ast_FieldInit_List *self, batt_m_batt_lang__ast_FieldInit v) {
    int64_t cap = INT64_C(16);
    {
        batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk *_batt_m_0 = &self->tail;
        if (_batt_m_0->tag == batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk_tag_Some) {
            batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk *t = _batt_m_0->data.Some;
            if ((int64_t)(*(&t->data))->len < (int64_t)(*(&t->data))->cap) {
                _batt_mut_slice_push_m_batt_lang__ast_FieldInit(*(&t->data), v, __FILE__, __LINE__);
                self->count = batt_add_i64(self->count, INT64_C(1));
                return;
            }
            {
                batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk *_batt_m_1 = &t->next_chunk;
                if (_batt_m_1->tag == batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk_tag_Some) {
                    batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk *spare = _batt_m_1->data.Some;
                    _batt_mut_slice_push_m_batt_lang__ast_FieldInit(*(&spare->data), v, __FILE__, __LINE__);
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
    batt_mut_slice_m_batt_lang__ast_FieldInit buf = _batt_new_slice_cap_m_batt_lang__ast_FieldInit(arena, cap, __FILE__, __LINE__);
    _batt_mut_slice_push_m_batt_lang__ast_FieldInit(buf, v, __FILE__, __LINE__);
    batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk *nc = _batt_new_m_util__list__T_batt_lang__ast_FieldInit_Chunk(arena, (batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk){
        .data = buf,
        .prev_chunk = self->tail,
        .next_chunk = ((batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk){ .tag = batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk_tag_None }),
    });
    {
        batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk *_batt_m_2 = &self->tail;
        switch (_batt_m_2->tag) {
        case batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk_tag_Some: {
            batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk *t = _batt_m_2->data.Some;
            t->next_chunk = (batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk){ .tag = batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk_tag_Some, .data = { .Some = nc } };
            break;
        }
        case batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk_tag_None: {
            self->head = (batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk){ .tag = batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk_tag_Some, .data = { .Some = nc } };
            break;
        }
        }
    }
    self->tail = (batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk){ .tag = batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk_tag_Some, .data = { .Some = nc } };
    self->count = batt_add_i64(self->count, INT64_C(1));
}

batt_m_batt_lang__ast_FieldInit batt_m_util__list__T_batt_lang__ast_FieldInit_List_pop(batt_arena *arena, batt_m_util__list__T_batt_lang__ast_FieldInit_List *self) {
    batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk *_batt_m_0 = &self->tail;
    if (_batt_m_0->tag != batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk_tag_Some) {
        batt_mut_slice_m_batt_lang__ast_FieldInit empty = _batt_new_slice_empty_m_batt_lang__ast_FieldInit(arena);
        return _batt_mut_slice_get_m_batt_lang__ast_FieldInit(empty, INT64_C(0), __FILE__, __LINE__);
    }
    batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk *t = _batt_m_0->data.Some;
    batt_opt_m_batt_lang__ast_FieldInit _batt_m_1 = _batt_mut_slice_pop_m_batt_lang__ast_FieldInit(*(&t->data));
    if (!_batt_m_1.ok) {
        return _batt_mut_slice_get_m_batt_lang__ast_FieldInit(t->data, INT64_C(0), __FILE__, __LINE__);
    }
    batt_m_batt_lang__ast_FieldInit v = _batt_m_1.value;
    self->count = batt_sub_i64(self->count, INT64_C(1));
    if ((*(&t->data))->len == 0) {
        {
            batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk *_batt_m_2 = &t->prev_chunk;
            if (_batt_m_2->tag == batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk_tag_Some) {
                self->tail = t->prev_chunk;
            }
        }
    }
    return v;
}

void batt_m_util__list__T_batt_lang__ast_FieldInit_List_drop(batt_arena *arena, batt_m_util__list__T_batt_lang__ast_FieldInit_List *self) {
    _batt_call_fn_batt_m_util__list__T_batt_lang__ast_FieldInit_List_pop(arena, self, __FILE__, __LINE__);
}

batt_opt_ptr_m_batt_lang__ast_FieldInit batt_m_util__list__T_batt_lang__ast_FieldInit_List_last(batt_arena *, const batt_m_util__list__T_batt_lang__ast_FieldInit_List *self) {
    const batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk *_batt_m_0 = &self->tail;
    if (_batt_m_0->tag != batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk_tag_Some) {
        return (batt_opt_ptr_m_batt_lang__ast_FieldInit){ .ok = false };
    }
    const batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk *t = _batt_m_0->data.Some;
    if ((*(&t->data))->len == 0) {
        return (batt_opt_ptr_m_batt_lang__ast_FieldInit){ .ok = false };
    }
    return (batt_opt_ptr_m_batt_lang__ast_FieldInit){ .ok = true, .value = _batt_slice_ptr_m_batt_lang__ast_FieldInit(t->data, batt_sub_i64((int64_t)(*(&t->data))->len, INT64_C(1)), __FILE__, __LINE__) };
}

batt_opt_ptr_m_util__list__T_batt_lang__ast_FieldInit_Chunk batt_m_util__list__T_batt_lang__ast_FieldInit_List_first_chunk(batt_arena *, const batt_m_util__list__T_batt_lang__ast_FieldInit_List *self) {
    const batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk *_batt_m_0 = &self->head;
    if (_batt_m_0->tag != batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk_tag_Some) {
        return (batt_opt_ptr_m_util__list__T_batt_lang__ast_FieldInit_Chunk){ .ok = false };
    }
    const batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk *h = _batt_m_0->data.Some;
    if ((*(&h->data))->len == 0) {
        return (batt_opt_ptr_m_util__list__T_batt_lang__ast_FieldInit_Chunk){ .ok = false };
    }
    return (batt_opt_ptr_m_util__list__T_batt_lang__ast_FieldInit_Chunk){ .ok = true, .value = h };
}

batt_slice_m_batt_lang__ast_FieldInit batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk_items(batt_arena *, const batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk *self) {
    return self->data;
}

batt_opt_ptr_m_util__list__T_batt_lang__ast_FieldInit_Chunk batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk_next(batt_arena *, const batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk *self) {
    const batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk *_batt_m_0 = &self->next_chunk;
    if (_batt_m_0->tag != batt_m_util__list__T_batt_lang__ast_FieldInit_OptChunk_tag_Some) {
        return (batt_opt_ptr_m_util__list__T_batt_lang__ast_FieldInit_Chunk){ .ok = false };
    }
    const batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk *n = _batt_m_0->data.Some;
    if ((*(&n->data))->len == 0) {
        return (batt_opt_ptr_m_util__list__T_batt_lang__ast_FieldInit_Chunk){ .ok = false };
    }
    return (batt_opt_ptr_m_util__list__T_batt_lang__ast_FieldInit_Chunk){ .ok = true, .value = n };
}

batt_slice_m_batt_lang__ast_FieldInit batt_m_util__list__T_batt_lang__ast_FieldInit_List_slice(batt_arena *arena, const batt_m_util__list__T_batt_lang__ast_FieldInit_List *self) {
    batt_opt_ptr_m_util__list__T_batt_lang__ast_FieldInit_Chunk _batt_m_0 = batt_m_util__list__T_batt_lang__ast_FieldInit_List_first_chunk(arena, self);
    if (!_batt_m_0.ok) {
        {
            batt_slice_m_batt_lang__ast_FieldInit _batt_result = _batt_as_ro_slice_m_batt_lang__ast_FieldInit(_batt_new_slice_empty_m_batt_lang__ast_FieldInit(arena));
#ifndef BATT_NO_CONTRACTS
            _BATT_CONTRACT(((int64_t)_batt_result->len == batt_m_util__list__T_batt_lang__ast_FieldInit_List_len(arena, self)), "ensures failed: slice");
#endif
            return _batt_result;
        }
    }
    const batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk *first = _batt_m_0.value;
    if ((int64_t)(*(&first->data))->len == self->count) {
        {
            batt_slice_m_batt_lang__ast_FieldInit _batt_result = first->data;
#ifndef BATT_NO_CONTRACTS
            _BATT_CONTRACT(((int64_t)_batt_result->len == batt_m_util__list__T_batt_lang__ast_FieldInit_List_len(arena, self)), "ensures failed: slice");
#endif
            return _batt_result;
        }
    }
    batt_mut_slice_m_batt_lang__ast_FieldInit out = _batt_new_slice_cap_m_batt_lang__ast_FieldInit(arena, self->count, __FILE__, __LINE__);
    const batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk *cur = first;
    while (true) {
        {
            batt_slice_m_batt_lang__ast_FieldInit _batt_it_1 = cur->data;
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                batt_m_batt_lang__ast_FieldInit item = _batt_it_1->ptr[_batt_i_1];
                _batt_mut_slice_push_m_batt_lang__ast_FieldInit(out, item, __FILE__, __LINE__);
            }
        }
        batt_opt_ptr_m_util__list__T_batt_lang__ast_FieldInit_Chunk _batt_m_2 = batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk_next(arena, cur);
        if (!_batt_m_2.ok) {
            break;
        }
        const batt_m_util__list__T_batt_lang__ast_FieldInit_Chunk *nxt = _batt_m_2.value;
        cur = nxt;
    }
    {
        batt_slice_m_batt_lang__ast_FieldInit _batt_result = _batt_as_ro_slice_m_batt_lang__ast_FieldInit(out);
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((int64_t)_batt_result->len == batt_m_util__list__T_batt_lang__ast_FieldInit_List_len(arena, self)), "ensures failed: slice");
#endif
        return _batt_result;
    }
}
