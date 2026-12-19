#include "_batt_plat.h"
#include "mod_util__list__T_text.h"

#ifndef _BATT_OPT_text
#define _BATT_OPT_text
typedef struct batt_opt_text { bool ok; batt_text value; } batt_opt_text;
#endif

#ifndef _BATT_OP_mut_pop_text
#define _BATT_OP_mut_pop_text
static inline batt_opt_text _batt_mut_slice_pop_text(batt_mut_slice_text s) {
    if (s->len == 0) { return (batt_opt_text){ .ok = false }; }
    s->len--;
    batt_text v = s->ptr[s->len];
    memset(&s->ptr[s->len], 0, sizeof(batt_text));
    return (batt_opt_text){ .ok = true, .value = v };
}
#endif


int64_t batt_m_util__list__T_text_List_len(batt_arena *, const batt_m_util__list__T_text_List *self) {
    {
        int64_t _batt_result = (int64_t)self->data->len;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((_batt_result >= INT64_C(0)), "ensures failed: len");
#endif
        return _batt_result;
    }
}

batt_m_util__list__T_text_List batt_m_util__list__T_text_make(batt_arena *arena) {
    batt_mut_slice_text empty = _batt_new_slice_empty_text(arena);
    {
        batt_m_util__list__T_text_List _batt_result = (batt_m_util__list__T_text_List){ .data = empty };
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((batt_m_util__list__T_text_List_len(arena, (const batt_m_util__list__T_text_List[1]){ _batt_result }) == INT64_C(0)), "ensures failed: make");
#endif
        return _batt_result;
    }
}

void batt_m_util__list__T_text_List_push(batt_arena *arena, batt_m_util__list__T_text_List *self, batt_text v) {
    if ((int64_t)self->data->len == (int64_t)self->data->cap) {
        int64_t next_cap = INT64_C(16);
        if ((int64_t)self->data->cap > INT64_C(0)) {
            next_cap = batt_mul_i64((int64_t)self->data->cap, INT64_C(2));
        }
        batt_mut_slice_text next = _batt_new_slice_cap_text(arena, next_cap, __FILE__, __LINE__);
        {
            batt_mut_slice_text _batt_it_0 = self->data;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_text prev = _batt_it_0->ptr[_batt_i_0];
                _batt_mut_slice_push_text(next, prev, __FILE__, __LINE__);
            }
        }
        self->data = next;
    }
    _batt_mut_slice_push_text(self->data, v, __FILE__, __LINE__);
}

batt_text batt_m_util__list__T_text_List_pop(batt_arena *, batt_m_util__list__T_text_List *self) {
    batt_opt_text _batt_m_0 = _batt_mut_slice_pop_text(self->data);
    if (!_batt_m_0.ok) {
        return _batt_mut_slice_get_text(self->data, INT64_C(0), __FILE__, __LINE__);
    }
    batt_text v = _batt_m_0.value;
    return v;
}

void batt_m_util__list__T_text_List_drop(batt_arena *arena, batt_m_util__list__T_text_List *self) {
    _batt_call_fn_batt_m_util__list__T_text_List_pop(arena, self, __FILE__, __LINE__);
}

#ifdef BATT_NO_CONTRACTS
batt_slice_text batt_m_util__list__T_text_List_slice(batt_arena *, const batt_m_util__list__T_text_List *self) {
#else
batt_slice_text batt_m_util__list__T_text_List_slice(batt_arena *arena, const batt_m_util__list__T_text_List *self) {
#endif
    {
        batt_slice_text _batt_result = _batt_as_ro_slice_text(self->data);
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((int64_t)_batt_result->len == batt_m_util__list__T_text_List_len(arena, self)), "ensures failed: slice");
#endif
        return _batt_result;
    }
}
