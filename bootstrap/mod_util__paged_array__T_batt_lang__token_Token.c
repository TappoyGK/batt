#include "_batt_plat.h"
#include "mod_util__paged_array__T_batt_lang__token_Token.h"
#include "mod_batt_lang__token.h"

static int64_t batt_m_util__paged_array__T_batt_lang__token_Token_fn_page_len(batt_arena *arena);
static void batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_add_page(batt_arena *arena, batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray *self);

batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray batt_m_util__paged_array__T_batt_lang__token_Token_make(batt_arena *arena) {
    {
        batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray _batt_result = (batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray){
            .pages = _batt_new_slice_empty_m_util__paged_array__T_batt_lang__token_Token_Page(arena),
            .count = INT64_C(0),
        };
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_len(arena, (const batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray[1]){ _batt_result }) == INT64_C(0)), "ensures failed: make");
#endif
        return _batt_result;
    }
}

int64_t batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_len(batt_arena *, const batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray *self) {
    {
        int64_t _batt_result = self->count;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((_batt_result >= INT64_C(0)), "ensures failed: len");
#endif
        return _batt_result;
    }
}

void batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(batt_arena *arena, batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray *self, batt_m_batt_lang__token_Token v) {
    if (self->count == batt_mul_i64((int64_t)(*(&self->pages))->len, batt_m_util__paged_array__T_batt_lang__token_Token_fn_page_len(arena))) {
        batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_add_page(arena, self);
    }
    _batt_mut_slice_push_m_batt_lang__token_Token(*(&_batt_mut_slice_ptr_m_util__paged_array__T_batt_lang__token_Token_Page(self->pages, batt_div_i64(self->count, batt_m_util__paged_array__T_batt_lang__token_Token_fn_page_len(arena)), __FILE__, __LINE__)->items), v, __FILE__, __LINE__);
    self->count = batt_add_i64(self->count, INT64_C(1));
}

const batt_m_batt_lang__token_Token * batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_at(batt_arena *arena, const batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray *self, int64_t i) {
    return _batt_slice_ptr_m_batt_lang__token_Token(_batt_slice_ptr_m_util__paged_array__T_batt_lang__token_Token_Page(self->pages, batt_div_i64(i, batt_m_util__paged_array__T_batt_lang__token_Token_fn_page_len(arena)), __FILE__, __LINE__)->items, batt_mod_i64(i, batt_m_util__paged_array__T_batt_lang__token_Token_fn_page_len(arena)), __FILE__, __LINE__);
}

static int64_t batt_m_util__paged_array__T_batt_lang__token_Token_fn_page_len(batt_arena *) {
    return INT64_C(256);
}

static void batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_add_page(batt_arena *arena, batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray *self) {
    if ((int64_t)(*(&self->pages))->len == (int64_t)(*(&self->pages))->cap) {
        batt_mut_slice_m_util__paged_array__T_batt_lang__token_Token_Page table = _batt_new_slice_cap_m_util__paged_array__T_batt_lang__token_Token_Page(arena, batt_add_i64(batt_mul_i64((int64_t)(*(&self->pages))->cap, INT64_C(2)), INT64_C(4)), __FILE__, __LINE__);
        {
            int64_t _batt_e_0 = (int64_t)(*(&self->pages))->len;
            for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
                _batt_mut_slice_push_m_util__paged_array__T_batt_lang__token_Token_Page(table, _batt_mut_slice_get_m_util__paged_array__T_batt_lang__token_Token_Page(self->pages, i, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->pages = table;
    }
    _batt_mut_slice_push_m_util__paged_array__T_batt_lang__token_Token_Page(*(&self->pages), (batt_m_util__paged_array__T_batt_lang__token_Token_Page){
        .items = _batt_new_slice_cap_m_batt_lang__token_Token(arena, batt_m_util__paged_array__T_batt_lang__token_Token_fn_page_len(arena), __FILE__, __LINE__),
    }, __FILE__, __LINE__);
}
