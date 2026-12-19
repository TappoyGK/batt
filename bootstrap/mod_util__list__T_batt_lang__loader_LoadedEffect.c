#include "_batt_plat.h"
#include "mod_util__list__T_batt_lang__loader_LoadedEffect.h"
#include "mod_batt_lang__loader.h"


static inline batt_m_util__list__T_batt_lang__loader_LoadedEffect_Chunk *_batt_new_m_util__list__T_batt_lang__loader_LoadedEffect_Chunk(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_LoadedEffect_Chunk val) {
    batt_m_util__list__T_batt_lang__loader_LoadedEffect_Chunk *p = BATT_ARENA_NEW(arena, batt_m_util__list__T_batt_lang__loader_LoadedEffect_Chunk);
    *p = val;
    return p;
}

int64_t batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_len(batt_arena *, const batt_m_util__list__T_batt_lang__loader_LoadedEffect_List *self) {
    {
        int64_t _batt_result = self->count;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((_batt_result >= INT64_C(0)), "ensures failed: len");
#endif
        return _batt_result;
    }
}

#ifdef BATT_NO_CONTRACTS
batt_m_util__list__T_batt_lang__loader_LoadedEffect_List batt_m_util__list__T_batt_lang__loader_LoadedEffect_make(batt_arena *) {
#else
batt_m_util__list__T_batt_lang__loader_LoadedEffect_List batt_m_util__list__T_batt_lang__loader_LoadedEffect_make(batt_arena *arena) {
#endif
    {
        batt_m_util__list__T_batt_lang__loader_LoadedEffect_List _batt_result = (batt_m_util__list__T_batt_lang__loader_LoadedEffect_List){ .head = ((batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_None }), .tail = ((batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_None }), .count = INT64_C(0) };
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_len(arena, (const batt_m_util__list__T_batt_lang__loader_LoadedEffect_List[1]){ _batt_result }) == INT64_C(0)), "ensures failed: make");
#endif
        return _batt_result;
    }
}

void batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_push(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_LoadedEffect_List *self, batt_m_batt_lang__loader_LoadedEffect v) {
    {
        batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk *_batt_m_0 = &self->tail;
        switch (_batt_m_0->tag) {
        case batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_Some: {
            batt_m_util__list__T_batt_lang__loader_LoadedEffect_Chunk *t = _batt_m_0->data.Some;
            if ((int64_t)(*(&t->items))->len < (int64_t)(*(&t->items))->cap) {
                _batt_mut_slice_push_m_batt_lang__loader_LoadedEffect(*(&t->items), v, __FILE__, __LINE__);
                self->count = batt_add_i64(self->count, INT64_C(1));
                return;
            }
            int64_t next_cap = batt_mul_i64((int64_t)(*(&t->items))->cap, INT64_C(2));
            if (next_cap > INT64_C(1024)) {
                next_cap = INT64_C(1024);
            }
            batt_mut_slice_m_batt_lang__loader_LoadedEffect buf = _batt_new_slice_cap_m_batt_lang__loader_LoadedEffect(arena, next_cap, __FILE__, __LINE__);
            _batt_mut_slice_push_m_batt_lang__loader_LoadedEffect(buf, v, __FILE__, __LINE__);
            batt_m_util__list__T_batt_lang__loader_LoadedEffect_Chunk *nc = _batt_new_m_util__list__T_batt_lang__loader_LoadedEffect_Chunk(arena, (batt_m_util__list__T_batt_lang__loader_LoadedEffect_Chunk){ .items = buf, .prev = (batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_Some, .data = { .Some = t } }, .next = ((batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_None }) });
            t->next = (batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_Some, .data = { .Some = nc } };
            self->tail = (batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_Some, .data = { .Some = nc } };
            self->count = batt_add_i64(self->count, INT64_C(1));
            break;
        }
        case batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_None: {
            batt_mut_slice_m_batt_lang__loader_LoadedEffect buf = _batt_new_slice_cap_m_batt_lang__loader_LoadedEffect(arena, INT64_C(16), __FILE__, __LINE__);
            _batt_mut_slice_push_m_batt_lang__loader_LoadedEffect(buf, v, __FILE__, __LINE__);
            batt_m_util__list__T_batt_lang__loader_LoadedEffect_Chunk *nc = _batt_new_m_util__list__T_batt_lang__loader_LoadedEffect_Chunk(arena, (batt_m_util__list__T_batt_lang__loader_LoadedEffect_Chunk){ .items = buf, .prev = ((batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_None }), .next = ((batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_None }) });
            self->head = (batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_Some, .data = { .Some = nc } };
            self->tail = (batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_Some, .data = { .Some = nc } };
            self->count = INT64_C(1);
            break;
        }
        }
    }
}

batt_m_batt_lang__loader_LoadedEffect batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_pop(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_LoadedEffect_List *self) {
    batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk *_batt_m_0 = &self->tail;
    if (_batt_m_0->tag != batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_Some) {
        batt_mut_slice_m_batt_lang__loader_LoadedEffect empty = _batt_new_slice_empty_m_batt_lang__loader_LoadedEffect(arena);
        return _batt_mut_slice_get_m_batt_lang__loader_LoadedEffect(empty, INT64_C(0), __FILE__, __LINE__);
    }
    batt_m_util__list__T_batt_lang__loader_LoadedEffect_Chunk *t = _batt_m_0->data.Some;
    batt_opt_m_batt_lang__loader_LoadedEffect _batt_m_1 = _batt_mut_slice_pop_m_batt_lang__loader_LoadedEffect(*(&t->items));
    if (!_batt_m_1.ok) {
        batt_mut_slice_m_batt_lang__loader_LoadedEffect empty = _batt_new_slice_empty_m_batt_lang__loader_LoadedEffect(arena);
        return _batt_mut_slice_get_m_batt_lang__loader_LoadedEffect(empty, INT64_C(0), __FILE__, __LINE__);
    }
    batt_m_batt_lang__loader_LoadedEffect v = _batt_m_1.value;
    self->count = batt_sub_i64(self->count, INT64_C(1));
    if ((*(&t->items))->len == 0) {
        {
            batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk *_batt_m_2 = &t->prev;
            switch (_batt_m_2->tag) {
            case batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_Some: {
                batt_m_util__list__T_batt_lang__loader_LoadedEffect_Chunk *p = _batt_m_2->data.Some;
                p->next = ((batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_None });
                self->tail = (batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_Some, .data = { .Some = p } };
                break;
            }
            case batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_None: {
                self->head = ((batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_None });
                self->tail = ((batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_None });
                break;
            }
            }
        }
    }
    return v;
}

void batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_drop(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_LoadedEffect_List *self) {
    _batt_call_fn_batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_pop(arena, self, __FILE__, __LINE__);
}

batt_slice_m_batt_lang__loader_LoadedEffect batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_slice(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_LoadedEffect_List *self) {
    if (self->count == INT64_C(0)) {
        {
            batt_slice_m_batt_lang__loader_LoadedEffect _batt_result = _batt_as_ro_slice_m_batt_lang__loader_LoadedEffect(_batt_new_slice_empty_m_batt_lang__loader_LoadedEffect(arena));
#ifndef BATT_NO_CONTRACTS
            _BATT_CONTRACT(((int64_t)_batt_result->len == batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_len(arena, self)), "ensures failed: slice");
#endif
            return _batt_result;
        }
    }
    batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk *_batt_m_0 = &self->head;
    if (_batt_m_0->tag != batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_Some) {
        {
            batt_slice_m_batt_lang__loader_LoadedEffect _batt_result = _batt_as_ro_slice_m_batt_lang__loader_LoadedEffect(_batt_new_slice_empty_m_batt_lang__loader_LoadedEffect(arena));
#ifndef BATT_NO_CONTRACTS
            _BATT_CONTRACT(((int64_t)_batt_result->len == batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_len(arena, self)), "ensures failed: slice");
#endif
            return _batt_result;
        }
    }
    batt_m_util__list__T_batt_lang__loader_LoadedEffect_Chunk *h = _batt_m_0->data.Some;
    {
        batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk *_batt_m_1 = &h->next;
        if (_batt_m_1->tag == batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_None) {
            {
                batt_slice_m_batt_lang__loader_LoadedEffect _batt_result = _batt_as_ro_slice_m_batt_lang__loader_LoadedEffect(h->items);
#ifndef BATT_NO_CONTRACTS
                _BATT_CONTRACT(((int64_t)_batt_result->len == batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_len(arena, self)), "ensures failed: slice");
#endif
                return _batt_result;
            }
        }
    }
    batt_mut_slice_m_batt_lang__loader_LoadedEffect out = _batt_new_slice_cap_m_batt_lang__loader_LoadedEffect(arena, self->count, __FILE__, __LINE__);
    batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk cur = self->head;
    while (true) {
        {
            batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk _batt_m_2 = cur;
            if (_batt_m_2.tag == batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_Some) {
                batt_m_util__list__T_batt_lang__loader_LoadedEffect_Chunk *c = _batt_m_2.data.Some;
                {
                    batt_mut_slice_m_batt_lang__loader_LoadedEffect _batt_it_3 = c->items;
                    for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                        batt_m_batt_lang__loader_LoadedEffect item = _batt_it_3->ptr[_batt_i_3];
                        _batt_mut_slice_push_m_batt_lang__loader_LoadedEffect(out, item, __FILE__, __LINE__);
                    }
                }
                cur = c->next;
            }
            if (_batt_m_2.tag == batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_None) {
                break;
            }
        }
    }
    batt_m_util__list__T_batt_lang__loader_LoadedEffect_Chunk *single = _batt_new_m_util__list__T_batt_lang__loader_LoadedEffect_Chunk(arena, (batt_m_util__list__T_batt_lang__loader_LoadedEffect_Chunk){ .items = out, .prev = ((batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_None }), .next = ((batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_None }) });
    self->head = (batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_Some, .data = { .Some = single } };
    self->tail = (batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_LoadedEffect_OptChunk_tag_Some, .data = { .Some = single } };
    {
        batt_slice_m_batt_lang__loader_LoadedEffect _batt_result = _batt_as_ro_slice_m_batt_lang__loader_LoadedEffect(out);
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((int64_t)_batt_result->len == batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_len(arena, self)), "ensures failed: slice");
#endif
        return _batt_result;
    }
}
