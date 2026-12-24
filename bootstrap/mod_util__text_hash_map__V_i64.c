#include "_batt_plat.h"
#include "mod_util__text_hash_map__V_i64.h"

static int64_t batt_m_util__text_hash_map__V_i64_fn_hash_text(batt_arena *arena, batt_text s);
static int64_t batt_m_util__text_hash_map__V_i64_TextHashMap_find_bucket(batt_arena *arena, const batt_m_util__text_hash_map__V_i64_TextHashMap *self, int64_t hash, batt_text key);
static void batt_m_util__text_hash_map__V_i64_TextHashMap_grow(batt_arena *arena, batt_m_util__text_hash_map__V_i64_TextHashMap *self);

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_util__text_hash_map__V_i64_TextHashMap_find_bucket(batt_arena *arena, const batt_m_util__text_hash_map__V_i64_TextHashMap *self, int64_t hash, batt_text key, const char *, int) {
    return batt_m_util__text_hash_map__V_i64_TextHashMap_find_bucket(arena, self, hash, key);
}
#else
static inline int64_t _batt_call_fn_batt_m_util__text_hash_map__V_i64_TextHashMap_find_bucket(batt_arena *arena, const batt_m_util__text_hash_map__V_i64_TextHashMap *self, int64_t hash, batt_text key, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(!((*(&self->buckets))->len == 0), "requires failed: find_bucket", _batt_file, _batt_line);
    return batt_m_util__text_hash_map__V_i64_TextHashMap_find_bucket(arena, self, hash, key);
}
#endif

int64_t batt_m_util__text_hash_map__V_i64_TextHashMap_len(batt_arena *, const batt_m_util__text_hash_map__V_i64_TextHashMap *self) {
    {
        int64_t _batt_result = (int64_t)(*(&self->entries))->len;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((_batt_result >= INT64_C(0)), "ensures failed: len");
#endif
        return _batt_result;
    }
}

batt_m_util__text_hash_map__V_i64_TextHashMap batt_m_util__text_hash_map__V_i64_make(batt_arena *arena) {
    {
        batt_m_util__text_hash_map__V_i64_TextHashMap _batt_result = (batt_m_util__text_hash_map__V_i64_TextHashMap){
            .entries = _batt_new_slice_empty_m_util__text_hash_map__V_i64_Entry(arena),
            .buckets = _batt_new_slice_empty_i64(arena),
        };
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((batt_m_util__text_hash_map__V_i64_TextHashMap_len(arena, (const batt_m_util__text_hash_map__V_i64_TextHashMap[1]){ _batt_result }) == INT64_C(0)), "ensures failed: make");
#endif
        return _batt_result;
    }
}

batt_opt_i64 batt_m_util__text_hash_map__V_i64_TextHashMap_get(batt_arena *arena, const batt_m_util__text_hash_map__V_i64_TextHashMap *self, batt_text key) {
    if ((*(&self->entries))->len == 0) {
        return (batt_opt_i64){ .ok = false };
    }
    int64_t n = _batt_slice_get_i64(self->buckets, _batt_call_fn_batt_m_util__text_hash_map__V_i64_TextHashMap_find_bucket(arena, self, batt_m_util__text_hash_map__V_i64_fn_hash_text(arena, key), key, __FILE__, __LINE__), __FILE__, __LINE__);
    if (n == INT64_C(0)) {
        return (batt_opt_i64){ .ok = false };
    }
    return (batt_opt_i64){ .ok = true, .value = _batt_slice_ptr_m_util__text_hash_map__V_i64_Entry(self->entries, batt_sub_i64(n, INT64_C(1)), __FILE__, __LINE__)->value };
}

bool batt_m_util__text_hash_map__V_i64_TextHashMap_insert(batt_arena *arena, batt_m_util__text_hash_map__V_i64_TextHashMap *self, batt_text key, int64_t v) {
    int64_t hash = batt_m_util__text_hash_map__V_i64_fn_hash_text(arena, key);
    int64_t b = INT64_C(0);
    if (!((*(&self->buckets))->len == 0)) {
        b = _batt_call_fn_batt_m_util__text_hash_map__V_i64_TextHashMap_find_bucket(arena, self, hash, key, __FILE__, __LINE__);
        if (_batt_mut_slice_get_i64(self->buckets, b, __FILE__, __LINE__) != INT64_C(0)) {
            return false;
        }
    }
    if ((int64_t)(*(&self->entries))->len == (int64_t)(*(&self->entries))->cap) {
        batt_m_util__text_hash_map__V_i64_TextHashMap_grow(arena, self);
        b = _batt_call_fn_batt_m_util__text_hash_map__V_i64_TextHashMap_find_bucket(arena, self, hash, key, __FILE__, __LINE__);
    }
    _batt_mut_slice_push_m_util__text_hash_map__V_i64_Entry(*(&self->entries), (batt_m_util__text_hash_map__V_i64_Entry){ .hash = hash, .key = key, .value = v }, __FILE__, __LINE__);
    _batt_mut_slice_set_i64(self->buckets, b, (int64_t)(*(&self->entries))->len, __FILE__, __LINE__);
    return true;
}

static int64_t batt_m_util__text_hash_map__V_i64_fn_hash_text(batt_arena *, batt_text s) {
    int64_t h = INT64_C(0);
    {
        batt_text _batt_it_0 = s;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0.len; _batt_i_0++) {
            uint8_t b = _batt_it_0.ptr[_batt_i_0];
            h = batt_mod_i64((batt_add_i64(batt_add_i64(batt_mul_i64(h, INT64_C(16777619)), batt_u8_to_i64(b)), INT64_C(1))), INT64_C(1000000007));
        }
    }
    return h;
}

static int64_t batt_m_util__text_hash_map__V_i64_TextHashMap_find_bucket(batt_arena *, const batt_m_util__text_hash_map__V_i64_TextHashMap *self, int64_t hash, batt_text key) {
    int64_t b = batt_mod_i64(hash, (int64_t)(*(&self->buckets))->len);
    while (_batt_slice_get_i64(self->buckets, b, __FILE__, __LINE__) != INT64_C(0)) {
        const batt_m_util__text_hash_map__V_i64_Entry *e = _batt_slice_ptr_m_util__text_hash_map__V_i64_Entry(self->entries, batt_sub_i64(_batt_slice_get_i64(self->buckets, b, __FILE__, __LINE__), INT64_C(1)), __FILE__, __LINE__);
        if ((e->hash == hash) && batt_text_eq(*(&e->key), key)) {
            return b;
        }
        b = batt_add_i64(b, INT64_C(1));
        if (b == (int64_t)(*(&self->buckets))->len) {
            b = INT64_C(0);
        }
    }
    return b;
}

static void batt_m_util__text_hash_map__V_i64_TextHashMap_grow(batt_arena *arena, batt_m_util__text_hash_map__V_i64_TextHashMap *self) {
    int64_t cap = INT64_C(8);
    if (!((*(&self->entries))->len == 0)) {
        cap = batt_mul_i64((int64_t)(*(&self->entries))->cap, INT64_C(2));
    }
    batt_mut_slice_m_util__text_hash_map__V_i64_Entry next = _batt_new_slice_cap_m_util__text_hash_map__V_i64_Entry(arena, cap, __FILE__, __LINE__);
    {
        batt_mut_slice_m_util__text_hash_map__V_i64_Entry _batt_it_0 = self->entries;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_util__text_hash_map__V_i64_Entry e = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_m_util__text_hash_map__V_i64_Entry(next, e, __FILE__, __LINE__);
        }
    }
    self->entries = next;
    self->buckets = _batt_new_slice_fill_i64(arena, INT64_C(0), batt_mul_i64(cap, INT64_C(2)), __FILE__, __LINE__);
    {
        batt_mut_slice_m_util__text_hash_map__V_i64_Entry _batt_it_1 = next;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t i = (int64_t)_batt_i_1;
            batt_m_util__text_hash_map__V_i64_Entry e = _batt_it_1->ptr[_batt_i_1];
            _batt_mut_slice_set_i64(self->buckets, _batt_call_fn_batt_m_util__text_hash_map__V_i64_TextHashMap_find_bucket(arena, self, e.hash, e.key, __FILE__, __LINE__), batt_add_i64(i, INT64_C(1)), __FILE__, __LINE__);
        }
    }
}
