#pragma once
#include "_batt_plat.h"

typedef struct batt_m_util__strbuf_StrBuf batt_m_util__strbuf_StrBuf;
extern void batt_keep_scan_ro_batt_m_util__strbuf_StrBuf(batt_arena *arena, batt_keep_plan *plan, batt_keep_map *map, const batt_m_util__strbuf_StrBuf *val);
extern void batt_keep_scan_mut_batt_m_util__strbuf_StrBuf(batt_arena *arena, batt_keep_plan *plan, batt_keep_map *map, batt_m_util__strbuf_StrBuf *val);
extern const batt_m_util__strbuf_StrBuf *batt_keep_ro_batt_m_util__strbuf_StrBuf(const batt_keep_plan *plan, batt_keep_map *map, const batt_m_util__strbuf_StrBuf *val);
extern batt_m_util__strbuf_StrBuf *batt_keep_mut_batt_m_util__strbuf_StrBuf(const batt_keep_plan *plan, batt_keep_map *map, batt_m_util__strbuf_StrBuf *val);
extern int64_t batt_m_util__strbuf_StrBuf_len(batt_arena *arena, const batt_m_util__strbuf_StrBuf *self);
extern batt_m_util__strbuf_StrBuf * batt_m_util__strbuf_make(batt_arena *arena);
extern batt_m_util__strbuf_StrBuf * batt_m_util__strbuf_with_cap(batt_arena *arena, int64_t cap);
extern void batt_m_util__strbuf_StrBuf_push_byte(batt_arena *arena, batt_m_util__strbuf_StrBuf *self, uint8_t b);
extern void batt_m_util__strbuf_StrBuf_push_text(batt_arena *arena, batt_m_util__strbuf_StrBuf *self, batt_text s);
extern void batt_m_util__strbuf_StrBuf_push_line(batt_arena *arena, batt_m_util__strbuf_StrBuf *self, batt_text s);
extern void batt_m_util__strbuf_StrBuf_push_i64(batt_arena *arena, batt_m_util__strbuf_StrBuf *self, int64_t n);
extern void batt_m_util__strbuf_StrBuf_push_c_escaped(batt_arena *arena, batt_m_util__strbuf_StrBuf *self, batt_text s);
extern batt_text batt_m_util__strbuf_StrBuf_to_text(batt_arena *arena, const batt_m_util__strbuf_StrBuf *self);
extern batt_text batt_m_util__strbuf_i64_to_text(batt_arena *arena, int64_t n);
extern batt_text batt_m_util__strbuf_text_trim(batt_arena *arena, batt_text s);
extern batt_text batt_m_util__strbuf_path_join(batt_arena *arena, batt_text a, batt_text b);
extern batt_text batt_m_util__strbuf_path_dir(batt_arena *arena, batt_text p);
extern batt_text batt_m_util__strbuf_path_base(batt_arena *arena, batt_text p);
extern batt_text batt_m_util__strbuf_path_trim_ext(batt_arena *arena, batt_text p);

#ifdef BATT_NO_CONTRACTS
static inline batt_m_util__strbuf_StrBuf * _batt_call_fn_batt_m_util__strbuf_with_cap(batt_arena *arena, int64_t cap, const char *, int) {
    return batt_m_util__strbuf_with_cap(arena, cap);
}
#else
static inline batt_m_util__strbuf_StrBuf * _batt_call_fn_batt_m_util__strbuf_with_cap(batt_arena *arena, int64_t cap, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((cap >= INT64_C(0)), "requires failed: with_cap", _batt_file, _batt_line);
    return batt_m_util__strbuf_with_cap(arena, cap);
}
#endif

