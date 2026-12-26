#include "_batt_plat.h"
#include "mod_util__stack__T_i64.h"


batt_m_util__stack__T_i64_Stack batt_m_util__stack__T_i64_make(batt_arena *arena) {
    return (batt_m_util__stack__T_i64_Stack){
        .data = _batt_new_slice_cap_i64(arena, INT64_C(16), __FILE__, __LINE__),
        .count = INT64_C(0),
    };
}

void batt_m_util__stack__T_i64_Stack_push(batt_arena *arena, batt_m_util__stack__T_i64_Stack *self, int64_t v) {
    if (self->count < (int64_t)(*(&self->data))->len) {
        _batt_mut_slice_set_i64(self->data, self->count, v, __FILE__, __LINE__);
        self->count = batt_add_i64(self->count, INT64_C(1));
        return;
    }
    if ((int64_t)(*(&self->data))->len == (int64_t)(*(&self->data))->cap) {
        batt_mut_slice_i64 next = _batt_new_slice_cap_i64(arena, batt_mul_i64((int64_t)(*(&self->data))->cap, INT64_C(2)), __FILE__, __LINE__);
        {
            batt_mut_slice_i64 _batt_it_0 = self->data;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                int64_t x = _batt_it_0->ptr[_batt_i_0];
                _batt_mut_slice_push_i64(next, x, __FILE__, __LINE__);
            }
        }
        self->data = next;
    }
    _batt_mut_slice_push_i64(*(&self->data), v, __FILE__, __LINE__);
    self->count = batt_add_i64(self->count, INT64_C(1));
}

batt_opt_i64 batt_m_util__stack__T_i64_Stack_pop(batt_arena *, batt_m_util__stack__T_i64_Stack *self) {
    if (self->count == INT64_C(0)) {
        return (batt_opt_i64){ .ok = false };
    }
    self->count = batt_sub_i64(self->count, INT64_C(1));
    return (batt_opt_i64){ .ok = true, .value = _batt_mut_slice_get_i64(self->data, self->count, __FILE__, __LINE__) };
}
