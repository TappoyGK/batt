#include "_batt_plat.h"
#include "mod_util__list__T_batt_lang__loader_ModuleSource.h"
#include "mod_batt_lang__loader.h"

#ifndef _BATT_OPT_m_batt_lang__loader_ModuleSource
#define _BATT_OPT_m_batt_lang__loader_ModuleSource
typedef struct batt_opt_m_batt_lang__loader_ModuleSource { bool ok; batt_m_batt_lang__loader_ModuleSource value; } batt_opt_m_batt_lang__loader_ModuleSource;
#endif

#ifndef _BATT_OP_mut_push_m_batt_lang__loader_ModuleSource
#define _BATT_OP_mut_push_m_batt_lang__loader_ModuleSource
BATT_DEFINE_MUT_SLICE_PUSH(m_batt_lang__loader_ModuleSource, batt_m_batt_lang__loader_ModuleSource)
#endif
#ifndef _BATT_OP_new_cap_m_batt_lang__loader_ModuleSource
#define _BATT_OP_new_cap_m_batt_lang__loader_ModuleSource
BATT_DEFINE_NEW_SLICE_CAP(m_batt_lang__loader_ModuleSource, batt_m_batt_lang__loader_ModuleSource)
#endif
#ifndef _BATT_OP_mut_get_m_batt_lang__loader_ModuleSource
#define _BATT_OP_mut_get_m_batt_lang__loader_ModuleSource
BATT_DEFINE_MUT_SLICE_GET(m_batt_lang__loader_ModuleSource, batt_m_batt_lang__loader_ModuleSource)
#endif
#ifndef _BATT_OP_mut_pop_m_batt_lang__loader_ModuleSource
#define _BATT_OP_mut_pop_m_batt_lang__loader_ModuleSource
static inline batt_opt_m_batt_lang__loader_ModuleSource _batt_mut_slice_pop_m_batt_lang__loader_ModuleSource(batt_mut_slice_m_batt_lang__loader_ModuleSource s) {
    if (s->len == 0) { return (batt_opt_m_batt_lang__loader_ModuleSource){ .ok = false }; }
    s->len--;
    batt_m_batt_lang__loader_ModuleSource v = s->ptr[s->len];
    memset(&s->ptr[s->len], 0, sizeof(batt_m_batt_lang__loader_ModuleSource));
    return (batt_opt_m_batt_lang__loader_ModuleSource){ .ok = true, .value = v };
}
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__loader_ModuleSource
#define _BATT_OP_as_ro_m_batt_lang__loader_ModuleSource
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__loader_ModuleSource, batt_m_batt_lang__loader_ModuleSource)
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
        batt_m_util__list__T_batt_lang__loader_ModuleSource_List _batt_result = (batt_m_util__list__T_batt_lang__loader_ModuleSource_List){ .head = ((batt_m_util__list__T_batt_lang__loader_ModuleSource_OptRoChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptRoChunk_tag_None }), .tail = ((batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_None }), .count = INT64_C(0) };
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((batt_m_util__list__T_batt_lang__loader_ModuleSource_List_len(arena, (const batt_m_util__list__T_batt_lang__loader_ModuleSource_List[1]){ _batt_result }) == INT64_C(0)), "ensures failed: make");
#endif
        return _batt_result;
    }
}

void batt_m_util__list__T_batt_lang__loader_ModuleSource_List_push(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_ModuleSource_List *self, batt_m_batt_lang__loader_ModuleSource v) {
    {
        batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk _batt_m_0 = self->tail;
        if (_batt_m_0.tag == batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_Some) {
            batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *t = _batt_m_0.data.Some;
            if ((int64_t)t->items->len < (int64_t)t->items->cap) {
                _batt_mut_slice_push_m_batt_lang__loader_ModuleSource(t->items, v, __FILE__, __LINE__);
                self->count = batt_add_i64(self->count, INT64_C(1));
                return;
            }
        }
    }
    batt_mut_slice_m_batt_lang__loader_ModuleSource items = _batt_new_slice_cap_m_batt_lang__loader_ModuleSource(arena, INT64_C(16), __FILE__, __LINE__);
    _batt_mut_slice_push_m_batt_lang__loader_ModuleSource(items, v, __FILE__, __LINE__);
    batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *nc = _batt_new_m_util__list__T_batt_lang__loader_ModuleSource_Chunk(arena, (batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk){ .items = items, .next = ((batt_m_util__list__T_batt_lang__loader_ModuleSource_OptRoChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptRoChunk_tag_None }), .prev = self->tail });
    {
        batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk _batt_m_1 = self->tail;
        switch (_batt_m_1.tag) {
        case batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_Some: {
            batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *t = _batt_m_1.data.Some;
            t->next = (batt_m_util__list__T_batt_lang__loader_ModuleSource_OptRoChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptRoChunk_tag_Some, .data = { .Some = nc } };
            break;
        }
        case batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_None: {
            self->head = (batt_m_util__list__T_batt_lang__loader_ModuleSource_OptRoChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptRoChunk_tag_Some, .data = { .Some = nc } };
            break;
        }
        }
    }
    self->tail = (batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_Some, .data = { .Some = nc } };
    self->count = batt_add_i64(self->count, INT64_C(1));
}

batt_m_batt_lang__loader_ModuleSource batt_m_util__list__T_batt_lang__loader_ModuleSource_List_pop(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_ModuleSource_List *self) {
    batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk _batt_m_0 = self->tail;
    if (_batt_m_0.tag != batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_Some) {
        batt_mut_slice_m_batt_lang__loader_ModuleSource empty = _batt_new_slice_cap_m_batt_lang__loader_ModuleSource(arena, INT64_C(0), __FILE__, __LINE__);
        return _batt_mut_slice_get_m_batt_lang__loader_ModuleSource(empty, INT64_C(0), __FILE__, __LINE__);
    }
    batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *t = _batt_m_0.data.Some;
    batt_opt_m_batt_lang__loader_ModuleSource _batt_m_1 = _batt_mut_slice_pop_m_batt_lang__loader_ModuleSource(t->items);
    if (!_batt_m_1.ok) {
        batt_mut_slice_m_batt_lang__loader_ModuleSource empty = _batt_new_slice_cap_m_batt_lang__loader_ModuleSource(arena, INT64_C(0), __FILE__, __LINE__);
        return _batt_mut_slice_get_m_batt_lang__loader_ModuleSource(empty, INT64_C(0), __FILE__, __LINE__);
    }
    batt_m_batt_lang__loader_ModuleSource v = _batt_m_1.value;
    self->count = batt_sub_i64(self->count, INT64_C(1));
    if (t->items->len == 0) {
        self->tail = t->prev;
        {
            batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk _batt_m_2 = self->tail;
            switch (_batt_m_2.tag) {
            case batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_Some: {
                batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *p = _batt_m_2.data.Some;
                p->next = ((batt_m_util__list__T_batt_lang__loader_ModuleSource_OptRoChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptRoChunk_tag_None });
                break;
            }
            case batt_m_util__list__T_batt_lang__loader_ModuleSource_OptChunk_tag_None: {
                self->head = ((batt_m_util__list__T_batt_lang__loader_ModuleSource_OptRoChunk){ .tag = batt_m_util__list__T_batt_lang__loader_ModuleSource_OptRoChunk_tag_None });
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

batt_slice_m_batt_lang__loader_ModuleSource batt_m_util__list__T_batt_lang__loader_ModuleSource_List_slice(batt_arena *arena, const batt_m_util__list__T_batt_lang__loader_ModuleSource_List *self) {
    batt_mut_slice_m_batt_lang__loader_ModuleSource out = _batt_new_slice_cap_m_batt_lang__loader_ModuleSource(arena, self->count, __FILE__, __LINE__);
    batt_m_util__list__T_batt_lang__loader_ModuleSource_OptRoChunk cur = self->head;
    while (true) {
        batt_m_util__list__T_batt_lang__loader_ModuleSource_OptRoChunk _batt_m_0 = cur;
        if (_batt_m_0.tag != batt_m_util__list__T_batt_lang__loader_ModuleSource_OptRoChunk_tag_Some) {
            break;
        }
        const batt_m_util__list__T_batt_lang__loader_ModuleSource_Chunk *c = _batt_m_0.data.Some;
        {
            batt_mut_slice_m_batt_lang__loader_ModuleSource _batt_it_1 = c->items;
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                batt_m_batt_lang__loader_ModuleSource v = _batt_it_1->ptr[_batt_i_1];
                _batt_mut_slice_push_m_batt_lang__loader_ModuleSource(out, v, __FILE__, __LINE__);
            }
        }
        cur = c->next;
    }
    {
        batt_slice_m_batt_lang__loader_ModuleSource _batt_result = _batt_as_ro_slice_m_batt_lang__loader_ModuleSource(out);
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((int64_t)_batt_result->len == batt_m_util__list__T_batt_lang__loader_ModuleSource_List_len(arena, self)), "ensures failed: slice");
#endif
        return _batt_result;
    }
}
