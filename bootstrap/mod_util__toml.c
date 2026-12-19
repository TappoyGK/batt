#include "_batt_plat.h"
#include "mod_util__toml.h"
#include "mod_util__diag.h"
#include "mod_util__strbuf.h"
#include "mod_util__list__T_text.h"

typedef struct batt_m_util__toml_StrParsed batt_m_util__toml_StrParsed;
typedef struct batt_m_util__toml_StrParseResult batt_m_util__toml_StrParseResult;
typedef struct batt_m_util__toml_ListParseResult batt_m_util__toml_ListParseResult;
BATT_DECLARE_SLICE(m_util__toml_StrParsed, batt_m_util__toml_StrParsed)
BATT_DECLARE_SLICE(m_util__toml_StrParseResult, batt_m_util__toml_StrParseResult)
BATT_DECLARE_SLICE(m_util__toml_ListParseResult, batt_m_util__toml_ListParseResult)
struct batt_m_util__toml_StrParsed {
    batt_text value;
    int64_t next_pos;
};
typedef enum batt_m_util__toml_StrParseResult_tag : int32_t {
    batt_m_util__toml_StrParseResult_tag_Ok = 0,
    batt_m_util__toml_StrParseResult_tag_Err = 1,
} batt_m_util__toml_StrParseResult_tag;
struct batt_m_util__toml_StrParseResult {
    batt_m_util__toml_StrParseResult_tag tag;
    union {
        batt_m_util__toml_StrParsed Ok;
        batt_text Err;
    } data;
};
typedef enum batt_m_util__toml_ListParseResult_tag : int32_t {
    batt_m_util__toml_ListParseResult_tag_Ok = 0,
    batt_m_util__toml_ListParseResult_tag_Err = 1,
} batt_m_util__toml_ListParseResult_tag;
struct batt_m_util__toml_ListParseResult {
    batt_m_util__toml_ListParseResult_tag tag;
    union {
        batt_slice_text Ok;
        batt_text Err;
    } data;
};

#ifndef _BATT_OPT_i64
#define _BATT_OPT_i64
typedef struct batt_opt_i64 { bool ok; int64_t value; } batt_opt_i64;
#endif

#ifndef _BATT_OP_new_fill_m_util__toml_Entry
#define _BATT_OP_new_fill_m_util__toml_Entry
BATT_DEFINE_NEW_SLICE_FILL(m_util__toml_Entry, batt_m_util__toml_Entry)
#endif
#ifndef _BATT_OP_mut_get_m_util__toml_Entry
#define _BATT_OP_mut_get_m_util__toml_Entry
BATT_DEFINE_MUT_SLICE_GET(m_util__toml_Entry, batt_m_util__toml_Entry)
#endif
#ifndef _BATT_OP_mut_set_m_util__toml_Entry
#define _BATT_OP_mut_set_m_util__toml_Entry
BATT_DEFINE_MUT_SLICE_SET(m_util__toml_Entry, batt_m_util__toml_Entry)
#endif
#ifndef _BATT_OP_mut_sub_m_util__toml_Entry
#define _BATT_OP_mut_sub_m_util__toml_Entry
BATT_DEFINE_MUT_SLICE_SUB(m_util__toml_Entry, batt_m_util__toml_Entry)
#endif
#ifndef _BATT_OP_as_ro_m_util__toml_Entry
#define _BATT_OP_as_ro_m_util__toml_Entry
BATT_DEFINE_SLICE_AS_RO(m_util__toml_Entry, batt_m_util__toml_Entry)
#endif

static batt_text batt_m_util__toml_fn_strip_comment(batt_arena *arena, batt_text line);
static batt_m_util__toml_StrParseResult batt_m_util__toml_fn_parse_string_at(batt_arena *arena, batt_text s, int64_t start);
static batt_m_util__toml_StrParseResult batt_m_util__toml_fn_parse_string_exact(batt_arena *arena, batt_text val);
static bool batt_m_util__toml_fn_is_ws(batt_arena *arena, uint8_t b);
static batt_m_util__toml_ListParseResult batt_m_util__toml_fn_parse_string_list(batt_arena *arena, batt_text val);

batt_m_util__toml_ParseResult batt_m_util__toml_parse(batt_arena *arena, batt_text filename, batt_text content) {
    int64_t n = batt_text_len(content);
    batt_text section = BATT_TEXT("");
    int64_t line_num = INT64_C(1);
    int64_t i = INT64_C(0);
    batt_m_util__toml_Entry dummy_entry = (batt_m_util__toml_Entry){ .section = BATT_TEXT(""), .key = BATT_TEXT(""), .value = (batt_m_util__toml_Value){ .tag = batt_m_util__toml_Value_tag_Str, .data = { .Str = BATT_TEXT("") } }, .line = INT64_C(0) };
    int64_t cap = INT64_C(16);
    batt_mut_slice_m_util__toml_Entry entries = _batt_new_slice_fill_m_util__toml_Entry(arena, dummy_entry, cap, __FILE__, __LINE__);
    int64_t count = INT64_C(0);
    while (i <= n) {
        int64_t line_start = i;
        {
            batt_opt_i64 _batt_m_0 = batt_text_index_byte(batt_text_sub(content, line_start, false, INT64_C(0)), (uint8_t)10);
            if (_batt_m_0.ok) {
                int64_t off = _batt_m_0.value;
                i = batt_add_i64(line_start, off);
            } else {
                i = n;
            }
        }
        batt_text raw_line = batt_text_sub(content, line_start, true, i);
        batt_text trimmed = batt_m_util__strbuf_text_trim(arena, batt_m_util__toml_fn_strip_comment(arena, raw_line));
        if (!batt_text_is_empty(trimmed)) {
            int64_t tn = batt_text_len(trimmed);
            if (batt_text_byte(trimmed, INT64_C(0)) == (uint8_t)91) {
                if ((tn < INT64_C(2)) || (batt_text_byte(trimmed, batt_sub_i64(tn, INT64_C(1))) != (uint8_t)93)) {
                    return (batt_m_util__toml_ParseResult){ .tag = batt_m_util__toml_ParseResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line_num, INT64_C(0), __FILE__, __LINE__), BATT_TEXT("invalid section header")) } };
                }
                section = batt_m_util__strbuf_text_trim(arena, batt_text_sub(trimmed, INT64_C(1), true, batt_sub_i64(tn, INT64_C(1))));
            } else {
                batt_opt_i64 _batt_m_1 = batt_text_index_byte(trimmed, (uint8_t)61);
                if (!_batt_m_1.ok) {
                    return (batt_m_util__toml_ParseResult){ .tag = batt_m_util__toml_ParseResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line_num, INT64_C(0), __FILE__, __LINE__), BATT_TEXT("expected '='")) } };
                }
                int64_t eq = _batt_m_1.value;
                batt_text key = batt_m_util__strbuf_text_trim(arena, batt_text_sub(trimmed, INT64_C(0), true, eq));
                batt_text val_str = batt_m_util__strbuf_text_trim(arena, batt_text_sub(trimmed, batt_add_i64(eq, INT64_C(1)), false, INT64_C(0)));
                if (batt_text_is_empty(key)) {
                    return (batt_m_util__toml_ParseResult){ .tag = batt_m_util__toml_ParseResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line_num, INT64_C(0), __FILE__, __LINE__), BATT_TEXT("empty key")) } };
                }
                if (batt_text_is_empty(val_str)) {
                    return (batt_m_util__toml_ParseResult){ .tag = batt_m_util__toml_ParseResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line_num, INT64_C(0), __FILE__, __LINE__), BATT_TEXT("empty value")) } };
                }
                batt_m_util__toml_Value parsed_val = (batt_m_util__toml_Value){ .tag = batt_m_util__toml_Value_tag_Str, .data = { .Str = BATT_TEXT("") } };
                if (batt_text_byte(val_str, INT64_C(0)) == (uint8_t)34) {
                    batt_m_util__toml_StrParseResult _batt_m_2 = batt_m_util__toml_fn_parse_string_exact(arena, val_str);
                    if (_batt_m_2.tag != batt_m_util__toml_StrParseResult_tag_Ok) {
                        batt_text msg = _batt_m_2.data.Err;
                        return (batt_m_util__toml_ParseResult){ .tag = batt_m_util__toml_ParseResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line_num, INT64_C(0), __FILE__, __LINE__), msg) } };
                    }
                    batt_m_util__toml_StrParsed parsed = _batt_m_2.data.Ok;
                    parsed_val = (batt_m_util__toml_Value){ .tag = batt_m_util__toml_Value_tag_Str, .data = { .Str = parsed.value } };
                } else if (batt_text_byte(val_str, INT64_C(0)) == (uint8_t)91) {
                    batt_m_util__toml_ListParseResult _batt_m_3 = batt_m_util__toml_fn_parse_string_list(arena, val_str);
                    if (_batt_m_3.tag != batt_m_util__toml_ListParseResult_tag_Ok) {
                        batt_text msg = _batt_m_3.data.Err;
                        return (batt_m_util__toml_ParseResult){ .tag = batt_m_util__toml_ParseResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line_num, INT64_C(0), __FILE__, __LINE__), msg) } };
                    }
                    batt_slice_text arr = _batt_m_3.data.Ok;
                    parsed_val = (batt_m_util__toml_Value){ .tag = batt_m_util__toml_Value_tag_StrList, .data = { .StrList = arr } };
                } else {
                    return (batt_m_util__toml_ParseResult){ .tag = batt_m_util__toml_ParseResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line_num, INT64_C(0), __FILE__, __LINE__), BATT_TEXT("unsupported value (expected string or string array)")) } };
                }
                if (count == cap) {
                    int64_t next_cap = batt_mul_i64(cap, INT64_C(2));
                    batt_mut_slice_m_util__toml_Entry next_entries = _batt_new_slice_fill_m_util__toml_Entry(arena, dummy_entry, next_cap, __FILE__, __LINE__);
                    {
                        int64_t _batt_e_4 = count;
                        for (int64_t j = INT64_C(0); j < _batt_e_4; j++) {
                            _batt_mut_slice_set_m_util__toml_Entry(next_entries, j, _batt_mut_slice_get_m_util__toml_Entry(entries, j, __FILE__, __LINE__), __FILE__, __LINE__);
                        }
                    }
                    entries = next_entries;
                    cap = next_cap;
                }
                _batt_mut_slice_set_m_util__toml_Entry(entries, count, (batt_m_util__toml_Entry){ .section = section, .key = key, .value = parsed_val, .line = line_num }, __FILE__, __LINE__);
                count = batt_add_i64(count, INT64_C(1));
            }
        }
        if (i == n) {
            break;
        }
        i = batt_add_i64(i, INT64_C(1));
        line_num = batt_add_i64(line_num, INT64_C(1));
    }
    return (batt_m_util__toml_ParseResult){ .tag = batt_m_util__toml_ParseResult_tag_Ok, .data = { .Ok = (batt_m_util__toml_Document){ .entries = _batt_as_ro_slice_m_util__toml_Entry(_batt_mut_slice_sub_m_util__toml_Entry(entries, INT64_C(0), true, count, __FILE__, __LINE__)) } } };
}

static batt_text batt_m_util__toml_fn_strip_comment(batt_arena *, batt_text line) {
    bool in_str = false;
    bool escaped = false;
    {
        batt_text _batt_it_0 = line;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0.len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            uint8_t ch = _batt_it_0.ptr[_batt_i_0];
            if (in_str) {
                if (escaped) {
                    escaped = false;
                } else if (ch == (uint8_t)92) {
                    escaped = true;
                } else if (ch == (uint8_t)34) {
                    in_str = false;
                }
            } else {
                if (ch == (uint8_t)34) {
                    in_str = true;
                } else if (ch == (uint8_t)35) {
                    return batt_text_sub(line, INT64_C(0), true, i);
                }
            }
        }
    }
    return line;
}

static batt_m_util__toml_StrParseResult batt_m_util__toml_fn_parse_string_at(batt_arena *arena, batt_text s, int64_t start) {
    int64_t n = batt_text_len(s);
    if ((start >= n) || (batt_text_byte(s, start) != (uint8_t)34)) {
        return (batt_m_util__toml_StrParseResult){ .tag = batt_m_util__toml_StrParseResult_tag_Err, .data = { .Err = BATT_TEXT("expected quoted string") } };
    }
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(32), __FILE__, __LINE__);
    int64_t i = batt_add_i64(start, INT64_C(1));
    while (i < n) {
        uint8_t ch = batt_text_byte(s, i);
        if (ch == (uint8_t)34) {
            return (batt_m_util__toml_StrParseResult){ .tag = batt_m_util__toml_StrParseResult_tag_Ok, .data = { .Ok = (batt_m_util__toml_StrParsed){ .value = batt_m_util__strbuf_StrBuf_to_text(arena, b), .next_pos = batt_add_i64(i, INT64_C(1)) } } };
        }
        if (ch == (uint8_t)92) {
            i = batt_add_i64(i, INT64_C(1));
            if (i >= n) {
                return (batt_m_util__toml_StrParseResult){ .tag = batt_m_util__toml_StrParseResult_tag_Err, .data = { .Err = BATT_TEXT("unterminated escape sequence") } };
            }
            uint8_t esc = batt_text_byte(s, i);
            if (esc == (uint8_t)34) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)34);
            } else if (esc == (uint8_t)92) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)92);
            } else if (esc == (uint8_t)110) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
            } else if (esc == (uint8_t)114) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)13);
            } else if (esc == (uint8_t)116) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)9);
            } else {
                return (batt_m_util__toml_StrParseResult){ .tag = batt_m_util__toml_StrParseResult_tag_Err, .data = { .Err = BATT_TEXT("unknown escape sequence") } };
            }
            i = batt_add_i64(i, INT64_C(1));
        } else {
            batt_m_util__strbuf_StrBuf_push_byte(arena, b, ch);
            i = batt_add_i64(i, INT64_C(1));
        }
    }
    return (batt_m_util__toml_StrParseResult){ .tag = batt_m_util__toml_StrParseResult_tag_Err, .data = { .Err = BATT_TEXT("unterminated string") } };
}

static batt_m_util__toml_StrParseResult batt_m_util__toml_fn_parse_string_exact(batt_arena *arena, batt_text val) {
    batt_m_util__toml_StrParseResult _batt_m_0 = batt_m_util__toml_fn_parse_string_at(arena, val, INT64_C(0));
    if (_batt_m_0.tag != batt_m_util__toml_StrParseResult_tag_Ok) {
        return _batt_m_0;
    }
    batt_m_util__toml_StrParsed parsed = _batt_m_0.data.Ok;
    batt_text rest = batt_m_util__strbuf_text_trim(arena, batt_text_sub(val, parsed.next_pos, false, INT64_C(0)));
    if (!batt_text_is_empty(rest)) {
        return (batt_m_util__toml_StrParseResult){ .tag = batt_m_util__toml_StrParseResult_tag_Err, .data = { .Err = BATT_TEXT("unexpected trailing characters after string") } };
    }
    return (batt_m_util__toml_StrParseResult){ .tag = batt_m_util__toml_StrParseResult_tag_Ok, .data = { .Ok = parsed } };
}

static bool batt_m_util__toml_fn_is_ws(batt_arena *, uint8_t b) {
    return ((((b == (uint8_t)32) || (b == (uint8_t)9)) || (b == (uint8_t)13)) || (b == (uint8_t)10));
}

static batt_m_util__toml_ListParseResult batt_m_util__toml_fn_parse_string_list(batt_arena *arena, batt_text val) {
    int64_t n = batt_text_len(val);
    if (((n < INT64_C(2)) || (batt_text_byte(val, INT64_C(0)) != (uint8_t)91)) || (batt_text_byte(val, batt_sub_i64(n, INT64_C(1))) != (uint8_t)93)) {
        return (batt_m_util__toml_ListParseResult){ .tag = batt_m_util__toml_ListParseResult_tag_Err, .data = { .Err = BATT_TEXT("expected string array [...]") } };
    }
    batt_text inner = batt_text_sub(val, INT64_C(1), true, batt_sub_i64(n, INT64_C(1)));
    int64_t m = batt_text_len(inner);
    batt_m_util__list__T_text_List items = _batt_call_fn_batt_m_util__list__T_text_make(arena, INT64_C(8), BATT_TEXT(""), __FILE__, __LINE__);
    int64_t i = INT64_C(0);
    while (i < m) {
        while ((i < m) && batt_m_util__toml_fn_is_ws(arena, batt_text_byte(inner, i))) {
            i = batt_add_i64(i, INT64_C(1));
        }
        if (i >= m) {
            break;
        }
        batt_m_util__toml_StrParseResult _batt_m_0 = batt_m_util__toml_fn_parse_string_at(arena, inner, i);
        if (_batt_m_0.tag != batt_m_util__toml_StrParseResult_tag_Ok) {
            return (batt_m_util__toml_ListParseResult){ .tag = batt_m_util__toml_ListParseResult_tag_Err, .data = { .Err = _batt_m_0.data.Err } };
        }
        batt_m_util__toml_StrParsed parsed = _batt_m_0.data.Ok;
        batt_m_util__list__T_text_List_push(arena, &items, parsed.value);
        i = parsed.next_pos;
        while ((i < m) && batt_m_util__toml_fn_is_ws(arena, batt_text_byte(inner, i))) {
            i = batt_add_i64(i, INT64_C(1));
        }
        if (i < m) {
            if (batt_text_byte(inner, i) == (uint8_t)44) {
                i = batt_add_i64(i, INT64_C(1));
            } else {
                return (batt_m_util__toml_ListParseResult){ .tag = batt_m_util__toml_ListParseResult_tag_Err, .data = { .Err = BATT_TEXT("expected ',' in string array") } };
            }
        }
    }
    return (batt_m_util__toml_ListParseResult){ .tag = batt_m_util__toml_ListParseResult_tag_Ok, .data = { .Ok = batt_m_util__list__T_text_List_slice(arena, &items) } };
}
