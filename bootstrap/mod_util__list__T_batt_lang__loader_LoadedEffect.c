#include "_batt_plat.h"
#include "mod_util__list__T_batt_lang__loader_LoadedEffect.h"
#include "mod_batt_lang__loader.h"

#ifndef _BATT_OP_new_fill_m_batt_lang__loader_LoadedEffect
#define _BATT_OP_new_fill_m_batt_lang__loader_LoadedEffect
BATT_DEFINE_NEW_SLICE_FILL(m_batt_lang__loader_LoadedEffect, batt_m_batt_lang__loader_LoadedEffect)
#endif
#ifndef _BATT_OP_mut_get_m_batt_lang__loader_LoadedEffect
#define _BATT_OP_mut_get_m_batt_lang__loader_LoadedEffect
BATT_DEFINE_MUT_SLICE_GET(m_batt_lang__loader_LoadedEffect, batt_m_batt_lang__loader_LoadedEffect)
#endif
#ifndef _BATT_OP_mut_set_m_batt_lang__loader_LoadedEffect
#define _BATT_OP_mut_set_m_batt_lang__loader_LoadedEffect
BATT_DEFINE_MUT_SLICE_SET(m_batt_lang__loader_LoadedEffect, batt_m_batt_lang__loader_LoadedEffect)
#endif
#ifndef _BATT_OP_mut_sub_m_batt_lang__loader_LoadedEffect
#define _BATT_OP_mut_sub_m_batt_lang__loader_LoadedEffect
BATT_DEFINE_MUT_SLICE_SUB(m_batt_lang__loader_LoadedEffect, batt_m_batt_lang__loader_LoadedEffect)
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__loader_LoadedEffect
#define _BATT_OP_as_ro_m_batt_lang__loader_LoadedEffect
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__loader_LoadedEffect, batt_m_batt_lang__loader_LoadedEffect)
#endif


int64_t batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_len(batt_arena *, const batt_m_util__list__T_batt_lang__loader_LoadedEffect_List *self) {
    {
        int64_t _batt_result = self->used;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((_batt_result >= INT64_C(0)), "ensures failed: len");
#endif
        return _batt_result;
    }
}

batt_m_util__list__T_batt_lang__loader_LoadedEffect_List batt_m_util__list__T_batt_lang__loader_LoadedEffect_make(batt_arena *arena, int64_t cap, batt_m_batt_lang__loader_LoadedEffect dummy) {
    int64_t init_cap = cap;
    if (init_cap < INT64_C(4)) {
        init_cap = INT64_C(4);
    }
    {
        batt_m_util__list__T_batt_lang__loader_LoadedEffect_List _batt_result = (batt_m_util__list__T_batt_lang__loader_LoadedEffect_List){ .data = _batt_new_slice_fill_m_batt_lang__loader_LoadedEffect(arena, dummy, init_cap, __FILE__, __LINE__), .used = INT64_C(0), .dummy = dummy };
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_len(arena, (const batt_m_util__list__T_batt_lang__loader_LoadedEffect_List[1]){ _batt_result }) == INT64_C(0)), "ensures failed: make");
#endif
        return _batt_result;
    }
}

void batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_push(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_LoadedEffect_List *self, batt_m_batt_lang__loader_LoadedEffect v) {
    if (self->used == (int64_t)self->data.len) {
        batt_mut_slice_m_batt_lang__loader_LoadedEffect next = _batt_new_slice_fill_m_batt_lang__loader_LoadedEffect(arena, self->dummy, batt_mul_i64((int64_t)self->data.len, INT64_C(2)), __FILE__, __LINE__);
        {
            int64_t _batt_e_0 = self->used;
            for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
                _batt_mut_slice_set_m_batt_lang__loader_LoadedEffect(next, i, _batt_mut_slice_get_m_batt_lang__loader_LoadedEffect(self->data, i, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->data = next;
    }
    _batt_mut_slice_set_m_batt_lang__loader_LoadedEffect(self->data, self->used, v, __FILE__, __LINE__);
    self->used = batt_add_i64(self->used, INT64_C(1));
}

batt_m_batt_lang__loader_LoadedEffect batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_pop(batt_arena *, batt_m_util__list__T_batt_lang__loader_LoadedEffect_List *self) {
    self->used = batt_sub_i64(self->used, INT64_C(1));
    return _batt_mut_slice_get_m_batt_lang__loader_LoadedEffect(self->data, self->used, __FILE__, __LINE__);
}

void batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_drop(batt_arena *, batt_m_util__list__T_batt_lang__loader_LoadedEffect_List *self) {
    self->used = batt_sub_i64(self->used, INT64_C(1));
}

#ifdef BATT_NO_CONTRACTS
batt_slice_m_batt_lang__loader_LoadedEffect batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_slice(batt_arena *, const batt_m_util__list__T_batt_lang__loader_LoadedEffect_List *self) {
#else
batt_slice_m_batt_lang__loader_LoadedEffect batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_slice(batt_arena *arena, const batt_m_util__list__T_batt_lang__loader_LoadedEffect_List *self) {
#endif
    {
        batt_slice_m_batt_lang__loader_LoadedEffect _batt_result = _batt_as_ro_slice_m_batt_lang__loader_LoadedEffect(_batt_mut_slice_sub_m_batt_lang__loader_LoadedEffect(self->data, INT64_C(0), true, self->used, __FILE__, __LINE__));
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((int64_t)_batt_result.len == batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_len(arena, self)), "ensures failed: slice");
#endif
        return _batt_result;
    }
}
