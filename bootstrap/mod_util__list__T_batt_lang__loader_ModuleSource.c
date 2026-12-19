#include "_batt_plat.h"
#include "mod_util__list__T_batt_lang__loader_ModuleSource.h"
#include "mod_batt_lang__loader.h"

#ifndef _BATT_OPT_ptr_m_util__list__T_batt_lang__loader_ModuleSource_Chunk
#define _BATT_OPT_ptr_m_util__list__T_batt_lang__loader_ModuleSource_Chunk
typedef struct batt_opt_ptr_m_util__list__T_batt_lang__loader_ModuleSource_Chunk { bool ok; const batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *value; } batt_opt_ptr_m_util__list__T_batt_lang__loader_ModuleSource_Chunk;
#endif
#ifndef _BATT_OPT_ptr_m_batt_lang__loader_ModuleSource
#define _BATT_OPT_ptr_m_batt_lang__loader_ModuleSource
typedef struct batt_opt_ptr_m_batt_lang__loader_ModuleSource { bool ok; const batt_m_batt_lang__loader_ModuleSource *value; } batt_opt_ptr_m_batt_lang__loader_ModuleSource;
#endif


static inline batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *_batt_new_m_util__list__T_batt_lang__loader_ModuleSource_Chunk(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk val) {
    batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *p = BATT_ARENA_NEW(arena, batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk);
    *p = val;
    return p;
}

int64_t batt_m_util__list__T_batt_lang__loader_ModuleSource_List_len(batt_arena *, const batt_m_util__list__T_batt_lang__loader_ModuleSource_List *self) {
    {
        int64_t _batt_result = self->count;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((_batt_result >= INT64_C(0)), "ensures failed: len");
#endif
        return _batt_result;
    }
}

#ifdef BATT_NO_CONTRACTS
batt_m_util__list__T_batt_lang__loader_ModuleSource_List batt_m_util__list__T_batt_lang__loader_ModuleSource_make(batt_arena *) {
#else
batt_m_util__list__T_batt_lang__loader_ModuleSource_List batt_m_util__list__T_batt_lang__loader_ModuleSource_make(batt_arena *arena) {
#endif
    {
        batt_m_util__list__T_batt_lang__loader_ModuleSource_List _batt_result = (batt_m_util__list__T_batt_lang__loader_ModuleSource_List){ .head = ((batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_None }), .tail = ((batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_None }), .count = INT64_C(0) };
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((batt_m_util__list__T_batt_lang__loader_ModuleSource_List_len(arena, (const batt_m_util__list__T_batt_lang__loader_ModuleSource_List[1]){ _batt_result }) == INT64_C(0)), "ensures failed: make");
#endif
        return _batt_result;
    }
}

void batt_m_util__list__T_batt_lang__loader_ModuleSource_List_push(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_ModuleSource_List *self, batt_m_batt_lang__loader_ModuleSource v) {
    {
        batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk *_batt_m_0 = &self->tail;
        switch (_batt_m_0->tag) {
        case batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_Some: {
            batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *t = _batt_m_0->data.Some;
            if ((int64_t)(*(&t->data))->len < (int64_t)(*(&t->data))->cap) {
                _batt_mut_slice_push_m_batt_lang__loader_ModuleSource(*(&t->data), v, __FILE__, __LINE__);
                self->count = batt_add_i64(self->count, INT64_C(1));
                return;
            }
            int64_t next_cap = batt_mul_i64((int64_t)(*(&t->data))->cap, INT64_C(2));
            if (next_cap > INT64_C(1024)) {
                next_cap = INT64_C(1024);
            }
            batt_mut_slice_m_batt_lang__loader_ModuleSource buf = _batt_new_slice_cap_m_batt_lang__loader_ModuleSource(arena, next_cap, __FILE__, __LINE__);
            _batt_mut_slice_push_m_batt_lang__loader_ModuleSource(buf, v, __FILE__, __LINE__);
            batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *nc = _batt_new_m_util__list__T_batt_lang__loader_ModuleSource_Chunk(arena, (batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk){ .data = buf, .prev_chunk = (batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_Some, .data = { .Some = t } }, .next_chunk = ((batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_None }) });
            t->next_chunk = (batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_Some, .data = { .Some = nc } };
            self->tail = (batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_Some, .data = { .Some = nc } };
            self->count = batt_add_i64(self->count, INT64_C(1));
            break;
        }
        case batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_None: {
            batt_mut_slice_m_batt_lang__loader_ModuleSource buf = _batt_new_slice_cap_m_batt_lang__loader_ModuleSource(arena, INT64_C(16), __FILE__, __LINE__);
            _batt_mut_slice_push_m_batt_lang__loader_ModuleSource(buf, v, __FILE__, __LINE__);
            batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *nc = _batt_new_m_util__list__T_batt_lang__loader_ModuleSource_Chunk(arena, (batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk){ .data = buf, .prev_chunk = ((batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_None }), .next_chunk = ((batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_None }) });
            self->head = (batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_Some, .data = { .Some = nc } };
            self->tail = (batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_Some, .data = { .Some = nc } };
            self->count = INT64_C(1);
            break;
        }
        }
    }
}

batt_m_batt_lang__loader_ModuleSource batt_m_util__list__T_batt_lang__loader_ModuleSource_List_pop(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_ModuleSource_List *self) {
    batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk *_batt_m_0 = &self->tail;
    if (_batt_m_0->tag != batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_Some) {
        batt_mut_slice_m_batt_lang__loader_ModuleSource empty = _batt_new_slice_empty_m_batt_lang__loader_ModuleSource(arena);
        return _batt_mut_slice_get_m_batt_lang__loader_ModuleSource(empty, INT64_C(0), __FILE__, __LINE__);
    }
    batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *t = _batt_m_0->data.Some;
    batt_opt_m_batt_lang__loader_ModuleSource _batt_m_1 = _batt_mut_slice_pop_m_batt_lang__loader_ModuleSource(*(&t->data));
    if (!_batt_m_1.ok) {
        batt_mut_slice_m_batt_lang__loader_ModuleSource empty = _batt_new_slice_empty_m_batt_lang__loader_ModuleSource(arena);
        return _batt_mut_slice_get_m_batt_lang__loader_ModuleSource(empty, INT64_C(0), __FILE__, __LINE__);
    }
    batt_m_batt_lang__loader_ModuleSource v = _batt_m_1.value;
    self->count = batt_sub_i64(self->count, INT64_C(1));
    if ((*(&t->data))->len == 0) {
        {
            batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk *_batt_m_2 = &t->prev_chunk;
            switch (_batt_m_2->tag) {
            case batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_Some: {
                batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *p = _batt_m_2->data.Some;
                p->next_chunk = ((batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_None });
                self->tail = (batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_Some, .data = { .Some = p } };
                break;
            }
            case batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_None: {
                self->head = ((batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_None });
                self->tail = ((batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_None });
                break;
            }
            }
        }
    }
    return v;
}

void batt_m_util__list__T_batt_lang__loader_ModuleSource_List_drop(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_ModuleSource_List *self) {
    _batt_call_fn_batt_m_util__list__T_batt_lang__loader_ModuleSource_List_pop(arena, self, __FILE__, __LINE__);
}

batt_opt_ptr_m_util__list__T_batt_lang__loader_ModuleSource_Chunk batt_m_util__list__T_batt_lang__loader_ModuleSource_List_first_chunk(batt_arena *, const batt_m_util__list__T_batt_lang__loader_ModuleSource_List *self) {
    {
        const batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk *_batt_m_0 = &self->head;
        switch (_batt_m_0->tag) {
        case batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_Some: {
            const batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *h = _batt_m_0->data.Some;
            return (batt_opt_ptr_m_util__list__T_batt_lang__loader_ModuleSource_Chunk){ .ok = true, .value = h };
        }
        case batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_None: {
            return (batt_opt_ptr_m_util__list__T_batt_lang__loader_ModuleSource_Chunk){ .ok = false };
        }
        }
    }
}

batt_opt_ptr_m_batt_lang__loader_ModuleSource batt_m_util__list__T_batt_lang__loader_ModuleSource_List_last(batt_arena *, const batt_m_util__list__T_batt_lang__loader_ModuleSource_List *self) {
    const batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk *_batt_m_0 = &self->tail;
    if (_batt_m_0->tag != batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_Some) {
        return (batt_opt_ptr_m_batt_lang__loader_ModuleSource){ .ok = false };
    }
    const batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *t = _batt_m_0->data.Some;
    if ((*(&t->data))->len == 0) {
        return (batt_opt_ptr_m_batt_lang__loader_ModuleSource){ .ok = false };
    }
    return (batt_opt_ptr_m_batt_lang__loader_ModuleSource){ .ok = true, .value = _batt_slice_ptr_m_batt_lang__loader_ModuleSource(t->data, batt_sub_i64((int64_t)(*(&t->data))->len, INT64_C(1)), __FILE__, __LINE__) };
}

batt_slice_m_batt_lang__loader_ModuleSource batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk_items(batt_arena *, const batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *self) {
    return self->data;
}

batt_opt_ptr_m_util__list__T_batt_lang__loader_ModuleSource_Chunk batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk_next(batt_arena *, const batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *self) {
    {
        const batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk *_batt_m_0 = &self->next_chunk;
        switch (_batt_m_0->tag) {
        case batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_Some: {
            const batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *n = _batt_m_0->data.Some;
            return (batt_opt_ptr_m_util__list__T_batt_lang__loader_ModuleSource_Chunk){ .ok = true, .value = n };
        }
        case batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_None: {
            return (batt_opt_ptr_m_util__list__T_batt_lang__loader_ModuleSource_Chunk){ .ok = false };
        }
        }
    }
}

batt_slice_m_batt_lang__loader_ModuleSource batt_m_util__list__T_batt_lang__loader_ModuleSource_List_slice(batt_arena *arena, const batt_m_util__list__T_batt_lang__loader_ModuleSource_List *self) {
    if (self->count == INT64_C(0)) {
        {
            batt_slice_m_batt_lang__loader_ModuleSource _batt_result = _batt_as_ro_slice_m_batt_lang__loader_ModuleSource(_batt_new_slice_empty_m_batt_lang__loader_ModuleSource(arena));
#ifndef BATT_NO_CONTRACTS
            _BATT_CONTRACT(((int64_t)_batt_result->len == batt_m_util__list__T_batt_lang__loader_ModuleSource_List_len(arena, self)), "ensures failed: slice");
#endif
            return _batt_result;
        }
    }
    const batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk *_batt_m_0 = &self->head;
    if (_batt_m_0->tag != batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_Some) {
        {
            batt_slice_m_batt_lang__loader_ModuleSource _batt_result = _batt_as_ro_slice_m_batt_lang__loader_ModuleSource(_batt_new_slice_empty_m_batt_lang__loader_ModuleSource(arena));
#ifndef BATT_NO_CONTRACTS
            _BATT_CONTRACT(((int64_t)_batt_result->len == batt_m_util__list__T_batt_lang__loader_ModuleSource_List_len(arena, self)), "ensures failed: slice");
#endif
            return _batt_result;
        }
    }
    const batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *h = _batt_m_0->data.Some;
    {
        const batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk *_batt_m_1 = &h->next_chunk;
        if (_batt_m_1->tag == batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_None) {
            {
                batt_slice_m_batt_lang__loader_ModuleSource _batt_result = h->data;
#ifndef BATT_NO_CONTRACTS
                _BATT_CONTRACT(((int64_t)_batt_result->len == batt_m_util__list__T_batt_lang__loader_ModuleSource_List_len(arena, self)), "ensures failed: slice");
#endif
                return _batt_result;
            }
        }
    }
    batt_mut_slice_m_batt_lang__loader_ModuleSource out = _batt_new_slice_cap_m_batt_lang__loader_ModuleSource(arena, self->count, __FILE__, __LINE__);
    bool has_cur = true;
    const batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *cur = h;
    while (has_cur) {
        {
            batt_slice_m_batt_lang__loader_ModuleSource _batt_it_2 = cur->data;
            for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                batt_m_batt_lang__loader_ModuleSource item = _batt_it_2->ptr[_batt_i_2];
                _batt_mut_slice_push_m_batt_lang__loader_ModuleSource(out, item, __FILE__, __LINE__);
            }
        }
        {
            const batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk *_batt_m_3 = &cur->next_chunk;
            switch (_batt_m_3->tag) {
            case batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_Some: {
                const batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *nxt = _batt_m_3->data.Some;
                cur = nxt;
                break;
            }
            case batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_None: {
                has_cur = false;
                break;
            }
            }
        }
    }
    {
        batt_slice_m_batt_lang__loader_ModuleSource _batt_result = _batt_as_ro_slice_m_batt_lang__loader_ModuleSource(out);
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((int64_t)_batt_result->len == batt_m_util__list__T_batt_lang__loader_ModuleSource_List_len(arena, self)), "ensures failed: slice");
#endif
        return _batt_result;
    }
}
