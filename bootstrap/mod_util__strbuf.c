#include "_batt_plat.h"
#include "mod_util__strbuf.h"

typedef struct batt_m_util__strbuf_StrBuf batt_m_util__strbuf_StrBuf;
BATT_DECLARE_SLICE(m_util__strbuf_StrBuf, batt_m_util__strbuf_StrBuf)
struct batt_m_util__strbuf_StrBuf {
    batt_mut_slice_u8 data;
    int64_t used;
};

static void batt_m_util__strbuf_fn_ensure_cap(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, int64_t add);
static bool batt_m_util__strbuf_fn_is_ws(batt_arena *arena, uint8_t b);

static inline batt_m_util__strbuf_StrBuf *_batt_new_m_util__strbuf_StrBuf(batt_arena *arena, batt_m_util__strbuf_StrBuf val) {
    batt_m_util__strbuf_StrBuf *p = BATT_ARENA_NEW(arena, batt_m_util__strbuf_StrBuf);
    *p = val;
    return p;
}

static batt_m_util__strbuf_StrBuf _batt_keep_m_util__strbuf_StrBuf(batt_arena *arena, batt_keep_map *map, batt_m_util__strbuf_StrBuf val);
static batt_mut_slice_u8 _batt_keep_mslice_u8(batt_arena *arena, batt_keep_map *map, batt_mut_slice_u8 val);
static uint8_t _batt_keep_u8(batt_arena *arena, batt_keep_map *map, uint8_t val);
static int64_t _batt_keep_i64(batt_arena *arena, batt_keep_map *map, int64_t val);

static batt_m_util__strbuf_StrBuf _batt_keep_m_util__strbuf_StrBuf(batt_arena *arena, batt_keep_map *map, batt_m_util__strbuf_StrBuf val) {
    return (batt_m_util__strbuf_StrBuf){
        .data = _batt_keep_mslice_u8(arena, map, val.data),
        .used = _batt_keep_i64(arena, map, val.used),
    };
}

static batt_mut_slice_u8 _batt_keep_mslice_u8(batt_arena *arena, batt_keep_map *map, batt_mut_slice_u8 val) {
    if (val.len == 0 || !batt_arena_in_active_lane(arena, val.ptr)) { return val; }
    const batt_slice_span *sp = batt_arena_find_slice_span(arena, val.ptr);
    const uint8_t *base = val.ptr;
    size_t full_len = val.len;
    size_t off = 0;
    if (sp != nullptr) {
        base = (const uint8_t *)sp->base;
        full_len = sp->size / sizeof(uint8_t);
        off = (size_t)(val.ptr - base);
    }
    void *existing = batt_keep_map_get(map, base, full_len);
    if (existing != nullptr) { return (batt_mut_slice_u8){ .ptr = (uint8_t *)existing + off, .len = val.len }; }
    uint8_t *p = (uint8_t *)batt_arena_keep_alloc(arena, full_len * sizeof(uint8_t), alignof(uint8_t));
    batt_arena_record_keep_slice_span(arena, p, full_len * sizeof(uint8_t));
    batt_keep_map_put(arena, map, base, full_len, p);
    for (size_t i = 0; i < full_len; i++) {
        p[i] = _batt_keep_u8(arena, map, base[i]);
    }
    return (batt_mut_slice_u8){ .ptr = p + off, .len = val.len };
}

static uint8_t _batt_keep_u8(batt_arena *, batt_keep_map *, uint8_t val) {
    return val;
}

static int64_t _batt_keep_i64(batt_arena *, batt_keep_map *, int64_t val) {
    return val;
}

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_util__strbuf_fn_ensure_cap(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, int64_t add, const char *, int) {
    batt_m_util__strbuf_fn_ensure_cap(arena, b, add);
}
#else
static inline void _batt_call_fn_batt_m_util__strbuf_fn_ensure_cap(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, int64_t add, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((add >= INT64_C(0)), "requires failed: ensure_cap", _batt_file, _batt_line);
    batt_m_util__strbuf_fn_ensure_cap(arena, b, add);
}
#endif

int64_t batt_m_util__strbuf_StrBuf_len(batt_arena *, const batt_m_util__strbuf_StrBuf *self) {
    {
        int64_t _batt_result = self->used;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((_batt_result >= INT64_C(0)), "ensures failed: len");
#endif
        return _batt_result;
    }
}

batt_m_util__strbuf_StrBuf * batt_m_util__strbuf_make(batt_arena *arena) {
    {
        batt_m_util__strbuf_StrBuf *_batt_result = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(64), __FILE__, __LINE__);
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((batt_m_util__strbuf_StrBuf_len(arena, _batt_result) == INT64_C(0)), "ensures failed: make");
#endif
        return _batt_result;
    }
}

batt_m_util__strbuf_StrBuf * batt_m_util__strbuf_with_cap(batt_arena *arena, int64_t cap) {
    int64_t init_cap = cap;
    if (init_cap < INT64_C(16)) {
        init_cap = INT64_C(16);
    }
    {
        batt_m_util__strbuf_StrBuf *_batt_result = _batt_new_m_util__strbuf_StrBuf(arena, (batt_m_util__strbuf_StrBuf){ .data = _batt_new_slice_fill_u8(arena, (uint8_t)0, init_cap, __FILE__, __LINE__), .used = INT64_C(0) });
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((batt_m_util__strbuf_StrBuf_len(arena, _batt_result) == INT64_C(0)), "ensures failed: with_cap");
#endif
        return _batt_result;
    }
}

void batt_m_util__strbuf_StrBuf_push_byte(batt_arena *arena, batt_m_util__strbuf_StrBuf *self, uint8_t b) {
    _batt_call_fn_batt_m_util__strbuf_fn_ensure_cap(arena, self, INT64_C(1), __FILE__, __LINE__);
    _batt_mut_slice_set_u8(self->data, self->used, b, __FILE__, __LINE__);
    self->used = batt_add_i64(self->used, INT64_C(1));
}

void batt_m_util__strbuf_StrBuf_push_text(batt_arena *arena, batt_m_util__strbuf_StrBuf *self, batt_text s) {
    int64_t n = batt_text_len(s);
    if (n == INT64_C(0)) {
        return;
    }
    _batt_call_fn_batt_m_util__strbuf_fn_ensure_cap(arena, self, n, __FILE__, __LINE__);
    {
        batt_text _batt_it_0 = s;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0.len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            uint8_t ch = _batt_it_0.ptr[_batt_i_0];
            _batt_mut_slice_set_u8(self->data, batt_add_i64(self->used, i), ch, __FILE__, __LINE__);
        }
    }
    self->used = batt_add_i64(self->used, n);
}

void batt_m_util__strbuf_StrBuf_push_line(batt_arena *arena, batt_m_util__strbuf_StrBuf *self, batt_text s) {
    batt_m_util__strbuf_StrBuf_push_text(arena, self, s);
    batt_m_util__strbuf_StrBuf_push_byte(arena, self, (uint8_t)10);
}

void batt_m_util__strbuf_StrBuf_push_i64(batt_arena *arena, batt_m_util__strbuf_StrBuf *self, int64_t n) {
    if (n == INT64_C(0)) {
        batt_m_util__strbuf_StrBuf_push_byte(arena, self, (uint8_t)48);
        return;
    }
    if (n == batt_sub_i64(batt_neg_i64(INT64_C(9223372036854775807)), INT64_C(1))) {
        batt_m_util__strbuf_StrBuf_push_text(arena, self, BATT_TEXT("-9223372036854775808"));
        return;
    }
    int64_t v = n;
    if (v < INT64_C(0)) {
        batt_m_util__strbuf_StrBuf_push_byte(arena, self, (uint8_t)45);
        v = batt_neg_i64(v);
    }
    batt_mut_slice_u8 digits = _batt_new_slice_fill_u8(arena, (uint8_t)0, INT64_C(24), __FILE__, __LINE__);
    int64_t count = INT64_C(0);
    while (v > INT64_C(0)) {
        int64_t d = batt_mod_i64(v, INT64_C(10));
        _batt_mut_slice_set_u8(digits, count, batt_i64_to_u8((batt_add_i64(INT64_C(48), d))), __FILE__, __LINE__);
        count = batt_add_i64(count, INT64_C(1));
        v = batt_div_i64(v, INT64_C(10));
    }
    _batt_call_fn_batt_m_util__strbuf_fn_ensure_cap(arena, self, count, __FILE__, __LINE__);
    int64_t i = batt_sub_i64(count, INT64_C(1));
    while (i >= INT64_C(0)) {
        _batt_mut_slice_set_u8(self->data, self->used, _batt_mut_slice_get_u8(digits, i, __FILE__, __LINE__), __FILE__, __LINE__);
        self->used = batt_add_i64(self->used, INT64_C(1));
        i = batt_sub_i64(i, INT64_C(1));
    }
}

void batt_m_util__strbuf_StrBuf_push_c_escaped(batt_arena *arena, batt_m_util__strbuf_StrBuf *self, batt_text s) {
    {
        batt_text _batt_it_1 = s;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1.len; _batt_i_1++) {
            uint8_t ch = _batt_it_1.ptr[_batt_i_1];
            if (ch == (uint8_t)92) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, self, (uint8_t)92);
                batt_m_util__strbuf_StrBuf_push_byte(arena, self, (uint8_t)92);
            } else if (ch == (uint8_t)34) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, self, (uint8_t)92);
                batt_m_util__strbuf_StrBuf_push_byte(arena, self, (uint8_t)34);
            } else if (ch == (uint8_t)10) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, self, (uint8_t)92);
                batt_m_util__strbuf_StrBuf_push_byte(arena, self, (uint8_t)110);
            } else if (ch == (uint8_t)13) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, self, (uint8_t)92);
                batt_m_util__strbuf_StrBuf_push_byte(arena, self, (uint8_t)114);
            } else if (ch == (uint8_t)9) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, self, (uint8_t)92);
                batt_m_util__strbuf_StrBuf_push_byte(arena, self, (uint8_t)116);
            } else if (ch == (uint8_t)0) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, self, (uint8_t)92);
                batt_m_util__strbuf_StrBuf_push_byte(arena, self, (uint8_t)48);
            } else {
                batt_m_util__strbuf_StrBuf_push_byte(arena, self, ch);
            }
        }
    }
}

batt_text batt_m_util__strbuf_StrBuf_to_text(batt_arena *arena, const batt_m_util__strbuf_StrBuf *self) {
    if (self->used == INT64_C(0)) {
        {
            batt_text _batt_result = BATT_TEXT("");
#ifndef BATT_NO_CONTRACTS
            _BATT_CONTRACT((batt_text_len(_batt_result) == batt_m_util__strbuf_StrBuf_len(arena, self)), "ensures failed: to_text");
#endif
            return _batt_result;
        }
    }
    {
        batt_text _batt_result = batt_mut_u8_slice_to_text(arena, _batt_mut_slice_sub_u8(self->data, INT64_C(0), true, self->used, __FILE__, __LINE__));
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((batt_text_len(_batt_result) == batt_m_util__strbuf_StrBuf_len(arena, self)), "ensures failed: to_text");
#endif
        return _batt_result;
    }
}

batt_text batt_m_util__strbuf_i64_to_text(batt_arena *arena, int64_t n) {
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(24), __FILE__, __LINE__);
    batt_m_util__strbuf_StrBuf_push_i64(arena, b, n);
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

batt_text batt_m_util__strbuf_text_trim(batt_arena *arena, batt_text s) {
    int64_t n = batt_text_len(s);
    int64_t start = INT64_C(0);
    while ((start < n) && batt_m_util__strbuf_fn_is_ws(arena, batt_text_byte(s, start))) {
        start = batt_add_i64(start, INT64_C(1));
    }
    int64_t end = n;
    while ((end > start) && batt_m_util__strbuf_fn_is_ws(arena, batt_text_byte(s, batt_sub_i64(end, INT64_C(1))))) {
        end = batt_sub_i64(end, INT64_C(1));
    }
    return batt_text_sub(s, start, true, end);
}

int64_t batt_m_util__strbuf_text_index_byte(batt_arena *, batt_text s, uint8_t b) {
    {
        batt_text _batt_it_2 = s;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2.len; _batt_i_2++) {
            int64_t i = (int64_t)_batt_i_2;
            uint8_t ch = _batt_it_2.ptr[_batt_i_2];
            if (ch == b) {
                {
                    int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
                    _BATT_CONTRACT(((_batt_result >= batt_neg_i64(INT64_C(1))) && (_batt_result < batt_text_len(s))), "ensures failed: text_index_byte");
#endif
                    return _batt_result;
                }
            }
        }
    }
    {
        int64_t _batt_result = batt_neg_i64(INT64_C(1));
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((_batt_result >= batt_neg_i64(INT64_C(1))) && (_batt_result < batt_text_len(s))), "ensures failed: text_index_byte");
#endif
        return _batt_result;
    }
}

int64_t batt_m_util__strbuf_text_last_index_byte(batt_arena *, batt_text s, uint8_t b) {
    int64_t i = batt_sub_i64(batt_text_len(s), INT64_C(1));
    while (i >= INT64_C(0)) {
        if (batt_text_byte(s, i) == b) {
            {
                int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
                _BATT_CONTRACT(((_batt_result >= batt_neg_i64(INT64_C(1))) && (_batt_result < batt_text_len(s))), "ensures failed: text_last_index_byte");
#endif
                return _batt_result;
            }
        }
        i = batt_sub_i64(i, INT64_C(1));
    }
    {
        int64_t _batt_result = batt_neg_i64(INT64_C(1));
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((_batt_result >= batt_neg_i64(INT64_C(1))) && (_batt_result < batt_text_len(s))), "ensures failed: text_last_index_byte");
#endif
        return _batt_result;
    }
}

batt_text batt_m_util__strbuf_path_join(batt_arena *arena, batt_text a, batt_text b) {
    if ((batt_text_len(a) == INT64_C(0)) || batt_text_eq(a, BATT_TEXT("."))) {
        return b;
    }
    if (batt_text_len(b) == INT64_C(0)) {
        return a;
    }
    if (batt_text_byte(b, INT64_C(0)) == (uint8_t)47) {
        return b;
    }
    if (batt_text_byte(a, batt_sub_i64(batt_text_len(a), INT64_C(1))) == (uint8_t)47) {
        return batt_text_join(arena, (const batt_text[]){ a, b }, 2);
    }
    return batt_text_join(arena, (const batt_text[]){ a, BATT_TEXT("/"), b }, 3);
}

batt_text batt_m_util__strbuf_path_dir(batt_arena *arena, batt_text p) {
    int64_t idx = batt_m_util__strbuf_text_last_index_byte(arena, p, (uint8_t)47);
    if (idx < INT64_C(0)) {
        return BATT_TEXT(".");
    }
    if (idx == INT64_C(0)) {
        return BATT_TEXT("/");
    }
    return batt_text_sub(p, INT64_C(0), true, idx);
}

batt_text batt_m_util__strbuf_path_base(batt_arena *arena, batt_text p) {
    int64_t idx = batt_m_util__strbuf_text_last_index_byte(arena, p, (uint8_t)47);
    if (idx < INT64_C(0)) {
        return p;
    }
    return batt_text_sub(p, batt_add_i64(idx, INT64_C(1)), false, INT64_C(0));
}

batt_text batt_m_util__strbuf_path_trim_ext(batt_arena *arena, batt_text p) {
    int64_t slash = batt_m_util__strbuf_text_last_index_byte(arena, p, (uint8_t)47);
    int64_t dot = batt_m_util__strbuf_text_last_index_byte(arena, p, (uint8_t)46);
    if (dot <= batt_add_i64(slash, INT64_C(1))) {
        return p;
    }
    return batt_text_sub(p, INT64_C(0), true, dot);
}

static void batt_m_util__strbuf_fn_ensure_cap(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, int64_t add) {
    int64_t need = batt_add_i64(b->used, add);
    if (need <= (int64_t)b->data.len) {
        return;
    }
    int64_t next_cap = (int64_t)b->data.len;
    if (next_cap < INT64_C(16)) {
        next_cap = INT64_C(16);
    }
    while (next_cap < need) {
        next_cap = batt_mul_i64(next_cap, INT64_C(2));
    }
    batt_mut_slice_u8 next_data = _batt_new_slice_fill_u8(arena, (uint8_t)0, next_cap, __FILE__, __LINE__);
    {
        int64_t _batt_e_3 = b->used;
        for (int64_t i = INT64_C(0); i < _batt_e_3; i++) {
            _batt_mut_slice_set_u8(next_data, i, _batt_mut_slice_get_u8(b->data, i, __FILE__, __LINE__), __FILE__, __LINE__);
        }
    }
    b->data = next_data;
}

static bool batt_m_util__strbuf_fn_is_ws(batt_arena *, uint8_t b) {
    return ((((b == (uint8_t)32) || (b == (uint8_t)9)) || (b == (uint8_t)13)) || (b == (uint8_t)10));
}

const batt_m_util__strbuf_StrBuf *batt_keep_ro_batt_m_util__strbuf_StrBuf(batt_arena *arena, batt_keep_map *map, const batt_m_util__strbuf_StrBuf *val) {
    if (!batt_arena_in_active_lane(arena, val)) { return val; }
    const void *existing = batt_keep_map_get(map, val, 0);
    if (existing != nullptr) { return (const batt_m_util__strbuf_StrBuf *)existing; }
    batt_m_util__strbuf_StrBuf *p = BATT_ARENA_KEEP_NEW(arena, batt_m_util__strbuf_StrBuf);
    batt_keep_map_put(arena, map, val, 0, p);
    *p = _batt_keep_m_util__strbuf_StrBuf(arena, map, *val);
    return p;
}

batt_m_util__strbuf_StrBuf *batt_keep_mut_batt_m_util__strbuf_StrBuf(batt_arena *arena, batt_keep_map *map, batt_m_util__strbuf_StrBuf *val) {
    if (!batt_arena_in_active_lane(arena, val)) { return val; }
    void *existing = batt_keep_map_get(map, val, 0);
    if (existing != nullptr) { return (batt_m_util__strbuf_StrBuf *)existing; }
    batt_m_util__strbuf_StrBuf *p = BATT_ARENA_KEEP_NEW(arena, batt_m_util__strbuf_StrBuf);
    batt_keep_map_put(arena, map, val, 0, p);
    *p = _batt_keep_m_util__strbuf_StrBuf(arena, map, *val);
    return p;
}
