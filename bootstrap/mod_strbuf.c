#include "_batt_plat.h"
#include "mod_strbuf.h"

static void batt_m_strbuf_fn_ensure_cap(batt_arena *arena, batt_m_strbuf_StrBuf *b, int64_t add);
static bool batt_m_strbuf_fn_is_ws(batt_arena *arena, uint8_t b);

static inline void _batt_call_fn_batt_m_strbuf_fn_ensure_cap(batt_arena *arena, batt_m_strbuf_StrBuf *b, int64_t add, const char *_batt_file, int _batt_line) {
    (void)_batt_file;
    (void)_batt_line;
#ifndef BATT_NO_CONTRACTS
    _BATT_CONTRACT_AT((add >= INT64_C(0)), "requires failed: ensure_cap", _batt_file, _batt_line);
#endif
    batt_m_strbuf_fn_ensure_cap(arena, b, add);
}

batt_m_strbuf_StrBuf batt_m_strbuf_make(batt_arena *arena) {
    (void)arena;
    return _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(64), __FILE__, __LINE__);
}

batt_m_strbuf_StrBuf batt_m_strbuf_with_cap(batt_arena *arena, int64_t cap) {
    (void)arena;
    int64_t init_cap = cap;
    if (init_cap < INT64_C(16)) {
        init_cap = INT64_C(16);
    }
    return ((batt_m_strbuf_StrBuf){ .data = _batt_new_slice_fill_u8(arena, ((uint8_t)0), init_cap, __FILE__, __LINE__), .used = INT64_C(0) });
}

void batt_m_strbuf_StrBuf_push_byte(batt_arena *arena, batt_m_strbuf_StrBuf *self, uint8_t b) {
    (void)arena;
    (void)self;
    _batt_call_fn_batt_m_strbuf_fn_ensure_cap(arena, self, INT64_C(1), __FILE__, __LINE__);
    _batt_mut_slice_set_u8(self->data, (self->used), b, __FILE__, __LINE__);
    self->used = batt_add_i64((self->used), INT64_C(1));
}

void batt_m_strbuf_StrBuf_push_text(batt_arena *arena, batt_m_strbuf_StrBuf *self, batt_text s) {
    (void)arena;
    (void)self;
    int64_t n = batt_text_len(s);
    if (n == INT64_C(0)) {
        return;
    }
    _batt_call_fn_batt_m_strbuf_fn_ensure_cap(arena, self, n, __FILE__, __LINE__);
    {
        batt_text _batt_it_0 = s;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0.len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            uint8_t ch = _batt_it_0.ptr[_batt_i_0];
            _batt_mut_slice_set_u8(self->data, batt_add_i64((self->used), i), ch, __FILE__, __LINE__);
        }
    }
    self->used = batt_add_i64((self->used), n);
}

void batt_m_strbuf_StrBuf_push_line(batt_arena *arena, batt_m_strbuf_StrBuf *self, batt_text s) {
    (void)arena;
    (void)self;
    batt_m_strbuf_StrBuf_push_text(arena, self, s);
    batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)10));
}

void batt_m_strbuf_StrBuf_push_i64(batt_arena *arena, batt_m_strbuf_StrBuf *self, int64_t n) {
    (void)arena;
    (void)self;
    if (n == INT64_C(0)) {
        batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)48));
        return;
    }
    if (n == batt_sub_i64(batt_neg_i64(INT64_C(9223372036854775807)), INT64_C(1))) {
        batt_m_strbuf_StrBuf_push_text(arena, self, BATT_TEXT("-9223372036854775808"));
        return;
    }
    int64_t v = n;
    if (v < INT64_C(0)) {
        batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)45));
        v = batt_neg_i64(v);
    }
    batt_mut_slice_u8 digits = _batt_new_slice_fill_u8(arena, ((uint8_t)0), INT64_C(24), __FILE__, __LINE__);
    int64_t count = INT64_C(0);
    while (v > INT64_C(0)) {
        int64_t d = batt_mod_i64(v, INT64_C(10));
        _batt_mut_slice_set_u8(digits, count, batt_i64_to_u8((batt_add_i64(INT64_C(48), d))), __FILE__, __LINE__);
        count = batt_add_i64(count, INT64_C(1));
        v = batt_div_i64(v, INT64_C(10));
    }
    _batt_call_fn_batt_m_strbuf_fn_ensure_cap(arena, self, count, __FILE__, __LINE__);
    int64_t i = batt_sub_i64(count, INT64_C(1));
    while (i >= INT64_C(0)) {
        _batt_mut_slice_set_u8(self->data, (self->used), _batt_mut_slice_get_u8(digits, i, __FILE__, __LINE__), __FILE__, __LINE__);
        self->used = batt_add_i64((self->used), INT64_C(1));
        i = batt_sub_i64(i, INT64_C(1));
    }
}

void batt_m_strbuf_StrBuf_push_c_escaped(batt_arena *arena, batt_m_strbuf_StrBuf *self, batt_text s) {
    (void)arena;
    (void)self;
    {
        batt_text _batt_it_1 = s;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1.len; _batt_i_1++) {
            uint8_t ch = _batt_it_1.ptr[_batt_i_1];
            if (ch == ((uint8_t)92)) {
                batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)92));
                batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)92));
            } else if (ch == ((uint8_t)34)) {
                batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)92));
                batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)34));
            } else if (ch == ((uint8_t)10)) {
                batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)92));
                batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)110));
            } else if (ch == ((uint8_t)13)) {
                batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)92));
                batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)114));
            } else if (ch == ((uint8_t)9)) {
                batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)92));
                batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)116));
            } else if (ch == ((uint8_t)0)) {
                batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)92));
                batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)48));
            } else {
                batt_m_strbuf_StrBuf_push_byte(arena, self, ch);
            }
        }
    }
}

batt_text batt_m_strbuf_StrBuf_to_text(batt_arena *arena, const batt_m_strbuf_StrBuf *self) {
    (void)arena;
    (void)self;
    if ((self->used) == INT64_C(0)) {
        return BATT_TEXT("");
    }
    return batt_mut_u8_slice_to_text(arena, _batt_mut_slice_sub_u8((self->data), INT64_C(0), true, (self->used), __FILE__, __LINE__));
}

int64_t batt_m_strbuf_StrBuf_len(batt_arena *arena, const batt_m_strbuf_StrBuf *self) {
    (void)arena;
    (void)self;
    {
        int64_t _batt_result = (self->used);
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((_batt_result >= INT64_C(0)), "ensures failed: len");
#endif
        return _batt_result;
    }
}

batt_text batt_m_strbuf_i64_to_text(batt_arena *arena, int64_t n) {
    (void)arena;
    batt_m_strbuf_StrBuf b = _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(24), __FILE__, __LINE__);
    batt_m_strbuf_StrBuf_push_i64(arena, &(b), n);
    return batt_m_strbuf_StrBuf_to_text(arena, &(b));
}

batt_text batt_m_strbuf_text_trim(batt_arena *arena, batt_text s) {
    (void)arena;
    int64_t n = batt_text_len(s);
    int64_t start = INT64_C(0);
    while ((start < n) && batt_m_strbuf_fn_is_ws(arena, batt_text_byte(s, start))) {
        start = batt_add_i64(start, INT64_C(1));
    }
    int64_t end = n;
    while ((end > start) && batt_m_strbuf_fn_is_ws(arena, batt_text_byte(s, batt_sub_i64(end, INT64_C(1))))) {
        end = batt_sub_i64(end, INT64_C(1));
    }
    return batt_text_sub(s, start, true, end);
}

int64_t batt_m_strbuf_text_index_byte(batt_arena *arena, batt_text s, uint8_t b) {
    (void)arena;
    {
        batt_text _batt_it_2 = s;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2.len; _batt_i_2++) {
            int64_t i = (int64_t)_batt_i_2;
            uint8_t ch = _batt_it_2.ptr[_batt_i_2];
            if (ch == b) {
                return i;
            }
        }
    }
    return batt_neg_i64(INT64_C(1));
}

int64_t batt_m_strbuf_text_last_index_byte(batt_arena *arena, batt_text s, uint8_t b) {
    (void)arena;
    int64_t i = batt_sub_i64(batt_text_len(s), INT64_C(1));
    while (i >= INT64_C(0)) {
        if (batt_text_byte(s, i) == b) {
            return i;
        }
        i = batt_sub_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

batt_text batt_m_strbuf_path_join(batt_arena *arena, batt_text a, batt_text b) {
    (void)arena;
    if ((batt_text_len(a) == INT64_C(0)) || batt_text_eq(a, BATT_TEXT("."))) {
        return b;
    }
    if (batt_text_len(b) == INT64_C(0)) {
        return a;
    }
    if (batt_text_byte(b, INT64_C(0)) == ((uint8_t)47)) {
        return b;
    }
    if (batt_text_byte(a, batt_sub_i64(batt_text_len(a), INT64_C(1))) == ((uint8_t)47)) {
        return batt_text_concat(arena, a, b);
    }
    batt_m_strbuf_StrBuf buf = _batt_call_fn_batt_m_strbuf_with_cap(arena, batt_add_i64(batt_add_i64(batt_text_len(a), INT64_C(1)), batt_text_len(b)), __FILE__, __LINE__);
    batt_m_strbuf_StrBuf_push_text(arena, &(buf), a);
    batt_m_strbuf_StrBuf_push_byte(arena, &(buf), ((uint8_t)47));
    batt_m_strbuf_StrBuf_push_text(arena, &(buf), b);
    return batt_m_strbuf_StrBuf_to_text(arena, &(buf));
}

batt_text batt_m_strbuf_path_dir(batt_arena *arena, batt_text p) {
    (void)arena;
    int64_t idx = batt_m_strbuf_text_last_index_byte(arena, p, ((uint8_t)47));
    if (idx < INT64_C(0)) {
        return BATT_TEXT(".");
    }
    if (idx == INT64_C(0)) {
        return BATT_TEXT("/");
    }
    return batt_text_sub(p, INT64_C(0), true, idx);
}

batt_text batt_m_strbuf_path_base(batt_arena *arena, batt_text p) {
    (void)arena;
    int64_t idx = batt_m_strbuf_text_last_index_byte(arena, p, ((uint8_t)47));
    if (idx < INT64_C(0)) {
        return p;
    }
    return batt_text_sub(p, batt_add_i64(idx, INT64_C(1)), false, INT64_C(0));
}

batt_text batt_m_strbuf_path_trim_ext(batt_arena *arena, batt_text p) {
    (void)arena;
    int64_t slash = batt_m_strbuf_text_last_index_byte(arena, p, ((uint8_t)47));
    int64_t dot = batt_m_strbuf_text_last_index_byte(arena, p, ((uint8_t)46));
    if (dot <= batt_add_i64(slash, INT64_C(1))) {
        return p;
    }
    return batt_text_sub(p, INT64_C(0), true, dot);
}

static void batt_m_strbuf_fn_ensure_cap(batt_arena *arena, batt_m_strbuf_StrBuf *b, int64_t add) {
    (void)arena;
    int64_t need = batt_add_i64((b->used), add);
    if (need <= ((int64_t)((b->data)).len)) {
        return;
    }
    int64_t next_cap = ((int64_t)((b->data)).len);
    if (next_cap < INT64_C(16)) {
        next_cap = INT64_C(16);
    }
    while (next_cap < need) {
        next_cap = batt_mul_i64(next_cap, INT64_C(2));
    }
    batt_mut_slice_u8 next_data = _batt_new_slice_fill_u8(arena, ((uint8_t)0), next_cap, __FILE__, __LINE__);
    {
        int64_t _batt_e_3 = (b->used);
        for (int64_t i = INT64_C(0); i < _batt_e_3; i++) {
            _batt_mut_slice_set_u8(next_data, i, _batt_mut_slice_get_u8((b->data), i, __FILE__, __LINE__), __FILE__, __LINE__);
        }
    }
    b->data = next_data;
}

static bool batt_m_strbuf_fn_is_ws(batt_arena *arena, uint8_t b) {
    (void)arena;
    return ((((b == ((uint8_t)32)) || (b == ((uint8_t)9))) || (b == ((uint8_t)13))) || (b == ((uint8_t)10)));
}
