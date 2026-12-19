#include "_batt_plat.h"
#include "mod_util__list__T_batt_lang__ast_ContractClause.h"
#include "mod_batt_lang__ast.h"

#ifndef _BATT_OPT_m_batt_lang__ast_ContractClause
#define _BATT_OPT_m_batt_lang__ast_ContractClause
typedef struct batt_opt_m_batt_lang__ast_ContractClause { bool ok; batt_m_batt_lang__ast_ContractClause value; } batt_opt_m_batt_lang__ast_ContractClause;
#endif

#ifndef _BATT_OP_new_empty_m_batt_lang__ast_ContractClause
#define _BATT_OP_new_empty_m_batt_lang__ast_ContractClause
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__ast_ContractClause, batt_m_batt_lang__ast_ContractClause)
#endif
#ifndef _BATT_OP_new_cap_m_batt_lang__ast_ContractClause
#define _BATT_OP_new_cap_m_batt_lang__ast_ContractClause
BATT_DEFINE_NEW_SLICE_CAP(m_batt_lang__ast_ContractClause, batt_m_batt_lang__ast_ContractClause)
#endif
#ifndef _BATT_OP_mut_push_m_batt_lang__ast_ContractClause
#define _BATT_OP_mut_push_m_batt_lang__ast_ContractClause
BATT_DEFINE_MUT_SLICE_PUSH(m_batt_lang__ast_ContractClause, batt_m_batt_lang__ast_ContractClause)
#endif
#ifndef _BATT_OP_mut_pop_m_batt_lang__ast_ContractClause
#define _BATT_OP_mut_pop_m_batt_lang__ast_ContractClause
static inline batt_opt_m_batt_lang__ast_ContractClause _batt_mut_slice_pop_m_batt_lang__ast_ContractClause(batt_mut_slice_m_batt_lang__ast_ContractClause s) {
    if (s->len == 0) { return (batt_opt_m_batt_lang__ast_ContractClause){ .ok = false }; }
    s->len--;
    batt_m_batt_lang__ast_ContractClause v = s->ptr[s->len];
    memset(&s->ptr[s->len], 0, sizeof(batt_m_batt_lang__ast_ContractClause));
    return (batt_opt_m_batt_lang__ast_ContractClause){ .ok = true, .value = v };
}
#endif
#ifndef _BATT_OP_mut_get_m_batt_lang__ast_ContractClause
#define _BATT_OP_mut_get_m_batt_lang__ast_ContractClause
BATT_DEFINE_MUT_SLICE_GET(m_batt_lang__ast_ContractClause, batt_m_batt_lang__ast_ContractClause)
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__ast_ContractClause
#define _BATT_OP_as_ro_m_batt_lang__ast_ContractClause
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__ast_ContractClause, batt_m_batt_lang__ast_ContractClause)
#endif


int64_t batt_m_util__list__T_batt_lang__ast_ContractClause_List_len(batt_arena *, const batt_m_util__list__T_batt_lang__ast_ContractClause_List *self) {
    {
        int64_t _batt_result = (int64_t)self->data->len;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((_batt_result >= INT64_C(0)), "ensures failed: len");
#endif
        return _batt_result;
    }
}

batt_m_util__list__T_batt_lang__ast_ContractClause_List batt_m_util__list__T_batt_lang__ast_ContractClause_make(batt_arena *arena) {
    batt_mut_slice_m_batt_lang__ast_ContractClause empty = _batt_new_slice_empty_m_batt_lang__ast_ContractClause(arena);
    {
        batt_m_util__list__T_batt_lang__ast_ContractClause_List _batt_result = (batt_m_util__list__T_batt_lang__ast_ContractClause_List){ .data = empty };
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((batt_m_util__list__T_batt_lang__ast_ContractClause_List_len(arena, (const batt_m_util__list__T_batt_lang__ast_ContractClause_List[1]){ _batt_result }) == INT64_C(0)), "ensures failed: make");
#endif
        return _batt_result;
    }
}

void batt_m_util__list__T_batt_lang__ast_ContractClause_List_push(batt_arena *arena, batt_m_util__list__T_batt_lang__ast_ContractClause_List *self, batt_m_batt_lang__ast_ContractClause v) {
    if ((int64_t)self->data->len == (int64_t)self->data->cap) {
        int64_t next_cap = INT64_C(16);
        if ((int64_t)self->data->cap > INT64_C(0)) {
            next_cap = batt_mul_i64((int64_t)self->data->cap, INT64_C(2));
        }
        batt_mut_slice_m_batt_lang__ast_ContractClause next = _batt_new_slice_cap_m_batt_lang__ast_ContractClause(arena, next_cap, __FILE__, __LINE__);
        {
            batt_mut_slice_m_batt_lang__ast_ContractClause _batt_it_0 = self->data;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_batt_lang__ast_ContractClause prev = _batt_it_0->ptr[_batt_i_0];
                _batt_mut_slice_push_m_batt_lang__ast_ContractClause(next, prev, __FILE__, __LINE__);
            }
        }
        self->data = next;
    }
    _batt_mut_slice_push_m_batt_lang__ast_ContractClause(self->data, v, __FILE__, __LINE__);
}

batt_m_batt_lang__ast_ContractClause batt_m_util__list__T_batt_lang__ast_ContractClause_List_pop(batt_arena *, batt_m_util__list__T_batt_lang__ast_ContractClause_List *self) {
    batt_opt_m_batt_lang__ast_ContractClause _batt_m_0 = _batt_mut_slice_pop_m_batt_lang__ast_ContractClause(self->data);
    if (!_batt_m_0.ok) {
        return _batt_mut_slice_get_m_batt_lang__ast_ContractClause(self->data, INT64_C(0), __FILE__, __LINE__);
    }
    batt_m_batt_lang__ast_ContractClause v = _batt_m_0.value;
    return v;
}

void batt_m_util__list__T_batt_lang__ast_ContractClause_List_drop(batt_arena *arena, batt_m_util__list__T_batt_lang__ast_ContractClause_List *self) {
    _batt_call_fn_batt_m_util__list__T_batt_lang__ast_ContractClause_List_pop(arena, self, __FILE__, __LINE__);
}

#ifdef BATT_NO_CONTRACTS
batt_slice_m_batt_lang__ast_ContractClause batt_m_util__list__T_batt_lang__ast_ContractClause_List_slice(batt_arena *, const batt_m_util__list__T_batt_lang__ast_ContractClause_List *self) {
#else
batt_slice_m_batt_lang__ast_ContractClause batt_m_util__list__T_batt_lang__ast_ContractClause_List_slice(batt_arena *arena, const batt_m_util__list__T_batt_lang__ast_ContractClause_List *self) {
#endif
    {
        batt_slice_m_batt_lang__ast_ContractClause _batt_result = _batt_as_ro_slice_m_batt_lang__ast_ContractClause(self->data);
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((int64_t)_batt_result->len == batt_m_util__list__T_batt_lang__ast_ContractClause_List_len(arena, self)), "ensures failed: slice");
#endif
        return _batt_result;
    }
}
