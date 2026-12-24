#include "_batt_plat.h"
#include "mod_batt_lang__lexer.h"
#include "mod_util__diag.h"
#include "mod_batt_lang__token.h"
#include "mod_util__paged_array__T_batt_lang__token_Token.h"
#include "mod_util__strbuf.h"

typedef struct batt_m_batt_lang__lexer_StrScanRes batt_m_batt_lang__lexer_StrScanRes;
typedef struct batt_m_batt_lang__lexer_InterpFrame batt_m_batt_lang__lexer_InterpFrame;
typedef struct batt_m_batt_lang__lexer_IndentScanRes batt_m_batt_lang__lexer_IndentScanRes;
BATT_DECLARE_SLICE(m_batt_lang__lexer_StrScanRes, batt_m_batt_lang__lexer_StrScanRes)
BATT_DECLARE_SLICE(m_batt_lang__lexer_InterpFrame, batt_m_batt_lang__lexer_InterpFrame)
BATT_DECLARE_SLICE(m_batt_lang__lexer_IndentScanRes, batt_m_batt_lang__lexer_IndentScanRes)
struct batt_m_batt_lang__lexer_StrScanRes {
    bool ok;
    bool hit_interp;
    batt_text lit;
    int64_t next_i;
    int64_t next_line;
    int64_t next_col;
    batt_m_util__diag_Diag err;
};
struct batt_m_batt_lang__lexer_InterpFrame {
    int64_t braces;
    bool is_multiline;
    batt_text indent_prefix;
};
struct batt_m_batt_lang__lexer_IndentScanRes {
    bool ok;
    batt_text indent;
    batt_m_util__diag_Diag err;
};
BATT_DEFINE_OPT(m_batt_lang__lexer_StrScanRes, batt_m_batt_lang__lexer_StrScanRes)
BATT_DEFINE_OPT(m_batt_lang__lexer_InterpFrame, batt_m_batt_lang__lexer_InterpFrame)
BATT_DEFINE_OPT(m_batt_lang__lexer_IndentScanRes, batt_m_batt_lang__lexer_IndentScanRes)

BATT_DEFINE_NEW_SLICE_FILL(m_batt_lang__lexer_InterpFrame, batt_m_batt_lang__lexer_InterpFrame)
BATT_DEFINE_MUT_SLICE_GET(m_batt_lang__lexer_InterpFrame, batt_m_batt_lang__lexer_InterpFrame)
BATT_DEFINE_MUT_SLICE_SET(m_batt_lang__lexer_InterpFrame, batt_m_batt_lang__lexer_InterpFrame)

static bool batt_m_batt_lang__lexer_fn_is_letter(batt_arena *arena, uint8_t b);
static bool batt_m_batt_lang__lexer_fn_is_digit(batt_arena *arena, uint8_t b);
static int64_t batt_m_batt_lang__lexer_fn_utf8_seq_len(batt_arena *arena, batt_text s, int64_t i);
static batt_text batt_m_batt_lang__lexer_fn_single_byte_text(batt_arena *arena, uint8_t b);
static bool batt_m_batt_lang__lexer_fn_has_prefix_at(batt_arena *arena, batt_text src, int64_t pos, batt_text prefix);
static int64_t batt_m_batt_lang__lexer_fn_skip_ws_inline(batt_arena *arena, batt_text src, int64_t start_i);
static bool batt_m_batt_lang__lexer_fn_is_triple_at(batt_arena *arena, batt_text src, int64_t pos, uint8_t q);
static int64_t batt_m_batt_lang__lexer_fn_skip_raw_multiline_end(batt_arena *arena, batt_text src, int64_t start_i);
static int64_t batt_m_batt_lang__lexer_fn_skip_interp_expr(batt_arena *arena, batt_text src, int64_t start_i);
static int64_t batt_m_batt_lang__lexer_fn_skip_multiline_tpl_end(batt_arena *arena, batt_text src, int64_t start_i);
static batt_m_batt_lang__lexer_IndentScanRes batt_m_batt_lang__lexer_fn_find_multiline_close_indent(batt_arena *arena, batt_text src, int64_t start_i, batt_m_util__diag_Pos tok_pos);
static batt_m_batt_lang__lexer_StrScanRes batt_m_batt_lang__lexer_fn_scan_raw_multiline(batt_arena *arena, batt_text filename, batt_text src, int64_t start_i, int64_t start_line, batt_m_util__diag_Pos tok_pos);
static batt_m_batt_lang__lexer_StrScanRes batt_m_batt_lang__lexer_fn_scan_multiline_part(batt_arena *arena, batt_text filename, batt_text src, int64_t start_i, int64_t start_line, int64_t start_col, batt_m_util__diag_Pos tok_pos, batt_text indent_prefix, bool init_at_line_start, bool init_has_prev_line);
static batt_m_batt_lang__lexer_StrScanRes batt_m_batt_lang__lexer_fn_scan_string_part(batt_arena *arena, batt_text filename, batt_text src, int64_t start_i, int64_t line, int64_t start_col, batt_m_util__diag_Pos tok_pos);
static bool batt_m_batt_lang__lexer_fn_starts_c_number(batt_arena *arena, batt_text src, int64_t i);
static int64_t batt_m_batt_lang__lexer_fn_c_word_end(batt_arena *arena, batt_text src, int64_t i);

static inline batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray *_batt_new_m_util__paged_array__T_batt_lang__token_Token_PagedArray(batt_arena *arena, batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray val) {
    batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray *p = BATT_ARENA_NEW(arena, batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray);
    *p = val;
    return p;
}

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_batt_lang__lexer_fn_utf8_seq_len(batt_arena *arena, batt_text s, int64_t i, const char *, int) {
    return batt_m_batt_lang__lexer_fn_utf8_seq_len(arena, s, i);
}
#else
static inline int64_t _batt_call_fn_batt_m_batt_lang__lexer_fn_utf8_seq_len(batt_arena *arena, batt_text s, int64_t i, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((i >= INT64_C(0)), "requires failed: utf8_seq_len", _batt_file, _batt_line);
    return batt_m_batt_lang__lexer_fn_utf8_seq_len(arena, s, i);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline bool _batt_call_fn_batt_m_batt_lang__lexer_fn_has_prefix_at(batt_arena *arena, batt_text src, int64_t pos, batt_text prefix, const char *, int) {
    return batt_m_batt_lang__lexer_fn_has_prefix_at(arena, src, pos, prefix);
}
#else
static inline bool _batt_call_fn_batt_m_batt_lang__lexer_fn_has_prefix_at(batt_arena *arena, batt_text src, int64_t pos, batt_text prefix, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((pos >= INT64_C(0)), "requires failed: has_prefix_at", _batt_file, _batt_line);
    return batt_m_batt_lang__lexer_fn_has_prefix_at(arena, src, pos, prefix);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_batt_lang__lexer_fn_skip_ws_inline(batt_arena *arena, batt_text src, int64_t start_i, const char *, int) {
    return batt_m_batt_lang__lexer_fn_skip_ws_inline(arena, src, start_i);
}
#else
static inline int64_t _batt_call_fn_batt_m_batt_lang__lexer_fn_skip_ws_inline(batt_arena *arena, batt_text src, int64_t start_i, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((start_i >= INT64_C(0)) && (start_i <= batt_text_len(src))), "requires failed: skip_ws_inline", _batt_file, _batt_line);
    return batt_m_batt_lang__lexer_fn_skip_ws_inline(arena, src, start_i);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline bool _batt_call_fn_batt_m_batt_lang__lexer_fn_is_triple_at(batt_arena *arena, batt_text src, int64_t pos, uint8_t q, const char *, int) {
    return batt_m_batt_lang__lexer_fn_is_triple_at(arena, src, pos, q);
}
#else
static inline bool _batt_call_fn_batt_m_batt_lang__lexer_fn_is_triple_at(batt_arena *arena, batt_text src, int64_t pos, uint8_t q, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((pos >= INT64_C(0)), "requires failed: is_triple_at", _batt_file, _batt_line);
    return batt_m_batt_lang__lexer_fn_is_triple_at(arena, src, pos, q);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_batt_lang__lexer_fn_skip_raw_multiline_end(batt_arena *arena, batt_text src, int64_t start_i, const char *, int) {
    return batt_m_batt_lang__lexer_fn_skip_raw_multiline_end(arena, src, start_i);
}
#else
static inline int64_t _batt_call_fn_batt_m_batt_lang__lexer_fn_skip_raw_multiline_end(batt_arena *arena, batt_text src, int64_t start_i, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((start_i >= INT64_C(0)) && (start_i <= batt_text_len(src))), "requires failed: skip_raw_multiline_end", _batt_file, _batt_line);
    return batt_m_batt_lang__lexer_fn_skip_raw_multiline_end(arena, src, start_i);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_batt_lang__lexer_fn_skip_interp_expr(batt_arena *arena, batt_text src, int64_t start_i, const char *, int) {
    return batt_m_batt_lang__lexer_fn_skip_interp_expr(arena, src, start_i);
}
#else
static inline int64_t _batt_call_fn_batt_m_batt_lang__lexer_fn_skip_interp_expr(batt_arena *arena, batt_text src, int64_t start_i, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((start_i >= INT64_C(0)) && (start_i <= batt_text_len(src))), "requires failed: skip_interp_expr", _batt_file, _batt_line);
    return batt_m_batt_lang__lexer_fn_skip_interp_expr(arena, src, start_i);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_batt_lang__lexer_fn_skip_multiline_tpl_end(batt_arena *arena, batt_text src, int64_t start_i, const char *, int) {
    return batt_m_batt_lang__lexer_fn_skip_multiline_tpl_end(arena, src, start_i);
}
#else
static inline int64_t _batt_call_fn_batt_m_batt_lang__lexer_fn_skip_multiline_tpl_end(batt_arena *arena, batt_text src, int64_t start_i, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((start_i >= INT64_C(0)) && (start_i <= batt_text_len(src))), "requires failed: skip_multiline_tpl_end", _batt_file, _batt_line);
    return batt_m_batt_lang__lexer_fn_skip_multiline_tpl_end(arena, src, start_i);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__lexer_IndentScanRes _batt_call_fn_batt_m_batt_lang__lexer_fn_find_multiline_close_indent(batt_arena *arena, batt_text src, int64_t start_i, batt_m_util__diag_Pos tok_pos, const char *, int) {
    return batt_m_batt_lang__lexer_fn_find_multiline_close_indent(arena, src, start_i, tok_pos);
}
#else
static inline batt_m_batt_lang__lexer_IndentScanRes _batt_call_fn_batt_m_batt_lang__lexer_fn_find_multiline_close_indent(batt_arena *arena, batt_text src, int64_t start_i, batt_m_util__diag_Pos tok_pos, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((start_i >= INT64_C(0)) && (start_i <= batt_text_len(src))), "requires failed: find_multiline_close_indent", _batt_file, _batt_line);
    return batt_m_batt_lang__lexer_fn_find_multiline_close_indent(arena, src, start_i, tok_pos);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__lexer_StrScanRes _batt_call_fn_batt_m_batt_lang__lexer_fn_scan_raw_multiline(batt_arena *arena, batt_text filename, batt_text src, int64_t start_i, int64_t start_line, batt_m_util__diag_Pos tok_pos, const char *, int) {
    return batt_m_batt_lang__lexer_fn_scan_raw_multiline(arena, filename, src, start_i, start_line, tok_pos);
}
#else
static inline batt_m_batt_lang__lexer_StrScanRes _batt_call_fn_batt_m_batt_lang__lexer_fn_scan_raw_multiline(batt_arena *arena, batt_text filename, batt_text src, int64_t start_i, int64_t start_line, batt_m_util__diag_Pos tok_pos, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((start_i >= INT64_C(0)) && (start_i <= batt_text_len(src))), "requires failed: scan_raw_multiline", _batt_file, _batt_line);
    _BATT_CONTRACT_AT((start_line >= INT64_C(1)), "requires failed: scan_raw_multiline", _batt_file, _batt_line);
    return batt_m_batt_lang__lexer_fn_scan_raw_multiline(arena, filename, src, start_i, start_line, tok_pos);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__lexer_StrScanRes _batt_call_fn_batt_m_batt_lang__lexer_fn_scan_multiline_part(batt_arena *arena, batt_text filename, batt_text src, int64_t start_i, int64_t start_line, int64_t start_col, batt_m_util__diag_Pos tok_pos, batt_text indent_prefix, bool init_at_line_start, bool init_has_prev_line, const char *, int) {
    return batt_m_batt_lang__lexer_fn_scan_multiline_part(arena, filename, src, start_i, start_line, start_col, tok_pos, indent_prefix, init_at_line_start, init_has_prev_line);
}
#else
static inline batt_m_batt_lang__lexer_StrScanRes _batt_call_fn_batt_m_batt_lang__lexer_fn_scan_multiline_part(batt_arena *arena, batt_text filename, batt_text src, int64_t start_i, int64_t start_line, int64_t start_col, batt_m_util__diag_Pos tok_pos, batt_text indent_prefix, bool init_at_line_start, bool init_has_prev_line, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((start_i >= INT64_C(0)) && (start_i <= batt_text_len(src))), "requires failed: scan_multiline_part", _batt_file, _batt_line);
    _BATT_CONTRACT_AT((start_line >= INT64_C(1)), "requires failed: scan_multiline_part", _batt_file, _batt_line);
    _BATT_CONTRACT_AT((start_col >= INT64_C(1)), "requires failed: scan_multiline_part", _batt_file, _batt_line);
    return batt_m_batt_lang__lexer_fn_scan_multiline_part(arena, filename, src, start_i, start_line, start_col, tok_pos, indent_prefix, init_at_line_start, init_has_prev_line);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__lexer_StrScanRes _batt_call_fn_batt_m_batt_lang__lexer_fn_scan_string_part(batt_arena *arena, batt_text filename, batt_text src, int64_t start_i, int64_t line, int64_t start_col, batt_m_util__diag_Pos tok_pos, const char *, int) {
    return batt_m_batt_lang__lexer_fn_scan_string_part(arena, filename, src, start_i, line, start_col, tok_pos);
}
#else
static inline batt_m_batt_lang__lexer_StrScanRes _batt_call_fn_batt_m_batt_lang__lexer_fn_scan_string_part(batt_arena *arena, batt_text filename, batt_text src, int64_t start_i, int64_t line, int64_t start_col, batt_m_util__diag_Pos tok_pos, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((start_i >= INT64_C(0)) && (start_i <= batt_text_len(src))), "requires failed: scan_string_part", _batt_file, _batt_line);
    _BATT_CONTRACT_AT((line >= INT64_C(1)), "requires failed: scan_string_part", _batt_file, _batt_line);
    _BATT_CONTRACT_AT((start_col >= INT64_C(1)), "requires failed: scan_string_part", _batt_file, _batt_line);
    return batt_m_batt_lang__lexer_fn_scan_string_part(arena, filename, src, start_i, line, start_col, tok_pos);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline bool _batt_call_fn_batt_m_batt_lang__lexer_fn_starts_c_number(batt_arena *arena, batt_text src, int64_t i, const char *, int) {
    return batt_m_batt_lang__lexer_fn_starts_c_number(arena, src, i);
}
#else
static inline bool _batt_call_fn_batt_m_batt_lang__lexer_fn_starts_c_number(batt_arena *arena, batt_text src, int64_t i, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((i >= INT64_C(0)) && (i < batt_text_len(src))), "requires failed: starts_c_number", _batt_file, _batt_line);
    return batt_m_batt_lang__lexer_fn_starts_c_number(arena, src, i);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_batt_lang__lexer_fn_c_word_end(batt_arena *arena, batt_text src, int64_t i, const char *, int) {
    return batt_m_batt_lang__lexer_fn_c_word_end(arena, src, i);
}
#else
static inline int64_t _batt_call_fn_batt_m_batt_lang__lexer_fn_c_word_end(batt_arena *arena, batt_text src, int64_t i, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((i >= INT64_C(0)) && (i < batt_text_len(src))), "requires failed: c_word_end", _batt_file, _batt_line);
    return batt_m_batt_lang__lexer_fn_c_word_end(arena, src, i);
}
#endif

batt_m_batt_lang__lexer_LexResult batt_m_batt_lang__lexer_lex(batt_arena *arena, batt_text filename, batt_text src) {
    if (!batt_m_batt_lang__lexer_is_valid_utf8(arena, src)) {
        return (batt_m_batt_lang__lexer_LexResult){ .tag = batt_m_batt_lang__lexer_LexResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("source code must be valid UTF-8")) } };
    }
    int64_t n = batt_text_len(src);
    batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray *tokens = _batt_new_m_util__paged_array__T_batt_lang__token_Token_PagedArray(arena, batt_m_util__paged_array__T_batt_lang__token_Token_make(arena));
    int64_t line = INT64_C(1);
    int64_t col = INT64_C(1);
    int64_t i = INT64_C(0);
    bool line_has_token = false;
    batt_m_batt_lang__lexer_InterpFrame empty_frame = (batt_m_batt_lang__lexer_InterpFrame){ .braces = INT64_C(0), .is_multiline = false, .indent_prefix = BATT_TEXT("") };
    batt_mut_slice_m_batt_lang__lexer_InterpFrame interp_stack = _batt_new_slice_fill_m_batt_lang__lexer_InterpFrame(arena, empty_frame, INT64_C(16), __FILE__, __LINE__);
    int64_t interp_depth = INT64_C(0);
    while (i < n) {
        uint8_t ch = batt_text_byte(src, i);
        if ((ch == (uint8_t)32) || (ch == (uint8_t)9)) {
            i = batt_add_i64(i, INT64_C(1));
            col = batt_add_i64(col, INT64_C(1));
            continue;
        }
        if ((ch == (uint8_t)10) || (((ch == (uint8_t)13) && (batt_add_i64(i, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)10))) {
            if (line_has_token) {
                batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){
                    .kind = batt_m_batt_lang__token_Kind_Newline,
                    .lit = batt_m_batt_lang__lexer_fn_single_byte_text(arena, (uint8_t)10),
                    .pos = _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line, col, __FILE__, __LINE__),
                });
                line_has_token = false;
            }
            if (ch == (uint8_t)13) {
                i = batt_add_i64(i, INT64_C(2));
            } else {
                i = batt_add_i64(i, INT64_C(1));
            }
            line = batt_add_i64(line, INT64_C(1));
            col = INT64_C(1);
            continue;
        }
        if (ch == (uint8_t)13) {
            return (batt_m_batt_lang__lexer_LexResult){ .tag = batt_m_batt_lang__lexer_LexResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line, col, __FILE__, __LINE__), BATT_TEXT("standalone CR is not allowed")) } };
        }
        if (((ch == (uint8_t)47) && (batt_add_i64(i, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)47)) {
            while (((i < n) && (batt_text_byte(src, i) != (uint8_t)10)) && (batt_text_byte(src, i) != (uint8_t)13)) {
                int64_t step = _batt_call_fn_batt_m_batt_lang__lexer_fn_utf8_seq_len(arena, src, i, __FILE__, __LINE__);
                i = batt_add_i64(i, step);
                col = batt_add_i64(col, INT64_C(1));
            }
            continue;
        }
        batt_m_util__diag_Pos p = _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line, col, __FILE__, __LINE__);
        if (batt_m_batt_lang__lexer_fn_is_letter(arena, ch)) {
            int64_t start = i;
            while ((i < n) && (batt_m_batt_lang__lexer_fn_is_letter(arena, batt_text_byte(src, i)) || batt_m_batt_lang__lexer_fn_is_digit(arena, batt_text_byte(src, i)))) {
                i = batt_add_i64(i, INT64_C(1));
                col = batt_add_i64(col, INT64_C(1));
            }
            batt_text lit = batt_text_sub(src, start, true, i);
            if (batt_text_eq(lit, BATT_TEXT("extern"))) {
                int64_t j = i;
                int64_t jcol = col;
                while ((j < n) && ((batt_text_byte(src, j) == (uint8_t)32) || (batt_text_byte(src, j) == (uint8_t)9))) {
                    j = batt_add_i64(j, INT64_C(1));
                    jcol = batt_add_i64(jcol, INT64_C(1));
                }
                if (((j < n) && (batt_text_byte(src, j) == (uint8_t)67)) && ((batt_add_i64(j, INT64_C(1)) >= n) || (!batt_m_batt_lang__lexer_fn_is_letter(arena, batt_text_byte(src, batt_add_i64(j, INT64_C(1)))) && !batt_m_batt_lang__lexer_fn_is_digit(arena, batt_text_byte(src, batt_add_i64(j, INT64_C(1))))))) {
                    j = batt_add_i64(j, INT64_C(1));
                    jcol = batt_add_i64(jcol, INT64_C(1));
                    while ((j < n) && ((batt_text_byte(src, j) == (uint8_t)32) || (batt_text_byte(src, j) == (uint8_t)9))) {
                        j = batt_add_i64(j, INT64_C(1));
                        jcol = batt_add_i64(jcol, INT64_C(1));
                    }
                    if ((j < n) && (batt_text_byte(src, j) == (uint8_t)123)) {
                        j = batt_add_i64(j, INT64_C(1));
                        jcol = batt_add_i64(jcol, INT64_C(1));
                        int64_t body_start = j;
                        int64_t depth = INT64_C(1);
                        int64_t jline = line;
                        while ((j < n) && (depth > INT64_C(0))) {
                            uint8_t c = batt_text_byte(src, j);
                            if (c == (uint8_t)13) {
                                if ((batt_add_i64(j, INT64_C(1)) < n) && (batt_text_byte(src, batt_add_i64(j, INT64_C(1))) == (uint8_t)10)) {
                                    j = batt_add_i64(j, INT64_C(2));
                                    jline = batt_add_i64(jline, INT64_C(1));
                                    jcol = INT64_C(1);
                                } else {
                                    return (batt_m_batt_lang__lexer_LexResult){ .tag = batt_m_batt_lang__lexer_LexResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, jline, jcol, __FILE__, __LINE__), BATT_TEXT("standalone CR is not allowed")) } };
                                }
                            } else if (c == (uint8_t)10) {
                                j = batt_add_i64(j, INT64_C(1));
                                jline = batt_add_i64(jline, INT64_C(1));
                                jcol = INT64_C(1);
                            } else if (((c == (uint8_t)47) && (batt_add_i64(j, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(j, INT64_C(1))) == (uint8_t)47)) {
                                j = batt_add_i64(j, INT64_C(2));
                                jcol = batt_add_i64(jcol, INT64_C(2));
                                while (((j < n) && (batt_text_byte(src, j) != (uint8_t)10)) && (batt_text_byte(src, j) != (uint8_t)13)) {
                                    j = batt_add_i64(j, INT64_C(1));
                                    jcol = batt_add_i64(jcol, INT64_C(1));
                                }
                            } else if (((c == (uint8_t)47) && (batt_add_i64(j, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(j, INT64_C(1))) == (uint8_t)42)) {
                                j = batt_add_i64(j, INT64_C(2));
                                jcol = batt_add_i64(jcol, INT64_C(2));
                                while ((batt_add_i64(j, INT64_C(1)) < n) && !((batt_text_byte(src, j) == (uint8_t)42) && (batt_text_byte(src, batt_add_i64(j, INT64_C(1))) == (uint8_t)47))) {
                                    if (batt_text_byte(src, j) == (uint8_t)10) {
                                        j = batt_add_i64(j, INT64_C(1));
                                        jline = batt_add_i64(jline, INT64_C(1));
                                        jcol = INT64_C(1);
                                    } else {
                                        j = batt_add_i64(j, INT64_C(1));
                                        jcol = batt_add_i64(jcol, INT64_C(1));
                                    }
                                }
                                if (batt_add_i64(j, INT64_C(1)) < n) {
                                    j = batt_add_i64(j, INT64_C(2));
                                    jcol = batt_add_i64(jcol, INT64_C(2));
                                }
                            } else if ((c == (uint8_t)34) || (c == (uint8_t)39)) {
                                uint8_t q = c;
                                j = batt_add_i64(j, INT64_C(1));
                                jcol = batt_add_i64(jcol, INT64_C(1));
                                while ((j < n) && (batt_text_byte(src, j) != q)) {
                                    if ((batt_text_byte(src, j) == (uint8_t)92) && (batt_add_i64(j, INT64_C(1)) < n)) {
                                        j = batt_add_i64(j, INT64_C(2));
                                        jcol = batt_add_i64(jcol, INT64_C(2));
                                    } else if (batt_text_byte(src, j) == (uint8_t)10) {
                                        j = batt_add_i64(j, INT64_C(1));
                                        jline = batt_add_i64(jline, INT64_C(1));
                                        jcol = INT64_C(1);
                                    } else {
                                        j = batt_add_i64(j, INT64_C(1));
                                        jcol = batt_add_i64(jcol, INT64_C(1));
                                    }
                                }
                                if (j < n) {
                                    j = batt_add_i64(j, INT64_C(1));
                                    jcol = batt_add_i64(jcol, INT64_C(1));
                                }
                            } else if (batt_m_batt_lang__lexer_fn_is_letter(arena, c) || _batt_call_fn_batt_m_batt_lang__lexer_fn_starts_c_number(arena, src, j, __FILE__, __LINE__)) {
                                int64_t end = _batt_call_fn_batt_m_batt_lang__lexer_fn_c_word_end(arena, src, j, __FILE__, __LINE__);
                                jcol = batt_add_i64(jcol, (batt_sub_i64(end, j)));
                                j = end;
                            } else if (c == (uint8_t)123) {
                                depth = batt_add_i64(depth, INT64_C(1));
                                j = batt_add_i64(j, INT64_C(1));
                                jcol = batt_add_i64(jcol, INT64_C(1));
                            } else if (c == (uint8_t)125) {
                                depth = batt_sub_i64(depth, INT64_C(1));
                                j = batt_add_i64(j, INT64_C(1));
                                jcol = batt_add_i64(jcol, INT64_C(1));
                            } else {
                                j = batt_add_i64(j, INT64_C(1));
                                jcol = batt_add_i64(jcol, INT64_C(1));
                            }
                        }
                        if (depth != INT64_C(0)) {
                            return (batt_m_batt_lang__lexer_LexResult){ .tag = batt_m_batt_lang__lexer_LexResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, p, BATT_TEXT("unterminated extern C block")) } };
                        }
                        batt_text raw_c = batt_text_sub(src, body_start, true, batt_sub_i64(j, INT64_C(1)));
                        i = j;
                        line = jline;
                        col = jcol;
                        batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_ExternC, .lit = raw_c, .pos = p });
                        line_has_token = true;
                        continue;
                    }
                }
            }
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_lookup_ident(arena, lit), .lit = lit, .pos = p });
            line_has_token = true;
            continue;
        }
        if (batt_m_batt_lang__lexer_fn_is_digit(arena, ch)) {
            int64_t start = i;
            while ((i < n) && batt_m_batt_lang__lexer_fn_is_digit(arena, batt_text_byte(src, i))) {
                i = batt_add_i64(i, INT64_C(1));
                col = batt_add_i64(col, INT64_C(1));
            }
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){
                .kind = batt_m_batt_lang__token_Kind_Decimal,
                .lit = batt_text_sub(src, start, true, i),
                .pos = p,
            });
            line_has_token = true;
            continue;
        }
        if (ch == (uint8_t)39) {
            if (_batt_call_fn_batt_m_batt_lang__lexer_fn_is_triple_at(arena, src, i, (uint8_t)39, __FILE__, __LINE__)) {
                batt_m_batt_lang__lexer_StrScanRes sr = _batt_call_fn_batt_m_batt_lang__lexer_fn_scan_raw_multiline(arena, filename, src, batt_add_i64(i, INT64_C(3)), line, p, __FILE__, __LINE__);
                if (!sr.ok) {
                    return (batt_m_batt_lang__lexer_LexResult){ .tag = batt_m_batt_lang__lexer_LexResult_tag_Err, .data = { .Err = sr.err } };
                }
                i = sr.next_i;
                line = sr.next_line;
                col = sr.next_col;
                batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_String, .lit = sr.lit, .pos = p });
                line_has_token = true;
                continue;
            }
            i = batt_add_i64(i, INT64_C(1));
            col = batt_add_i64(col, INT64_C(1));
            if (i >= n) {
                return (batt_m_batt_lang__lexer_LexResult){ .tag = batt_m_batt_lang__lexer_LexResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, p, BATT_TEXT("unterminated byte literal")) } };
            }
            uint8_t val = (uint8_t)0;
            if (batt_text_byte(src, i) == (uint8_t)92) {
                i = batt_add_i64(i, INT64_C(1));
                col = batt_add_i64(col, INT64_C(1));
                if (i >= n) {
                    return (batt_m_batt_lang__lexer_LexResult){ .tag = batt_m_batt_lang__lexer_LexResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, p, BATT_TEXT("unterminated byte literal")) } };
                }
                uint8_t esc = batt_text_byte(src, i);
                if (esc == (uint8_t)110) {
                    val = (uint8_t)10;
                } else if (esc == (uint8_t)114) {
                    val = (uint8_t)13;
                } else if (esc == (uint8_t)116) {
                    val = (uint8_t)9;
                } else if (esc == (uint8_t)92) {
                    val = (uint8_t)92;
                } else if (esc == (uint8_t)39) {
                    val = (uint8_t)39;
                } else if (esc == (uint8_t)48) {
                    val = (uint8_t)0;
                } else {
                    return (batt_m_batt_lang__lexer_LexResult){ .tag = batt_m_batt_lang__lexer_LexResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line, col, __FILE__, __LINE__), BATT_TEXT("invalid byte escape")) } };
                }
                i = batt_add_i64(i, INT64_C(1));
                col = batt_add_i64(col, INT64_C(1));
            } else {
                uint8_t b = batt_text_byte(src, i);
                int64_t bv = batt_u8_to_i64(b);
                if (((bv < INT64_C(32)) || (bv > INT64_C(126))) || (b == (uint8_t)39)) {
                    return (batt_m_batt_lang__lexer_LexResult){ .tag = batt_m_batt_lang__lexer_LexResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, p, BATT_TEXT("invalid byte literal")) } };
                }
                val = b;
                i = batt_add_i64(i, INT64_C(1));
                col = batt_add_i64(col, INT64_C(1));
            }
            if ((i >= n) || (batt_text_byte(src, i) != (uint8_t)39)) {
                return (batt_m_batt_lang__lexer_LexResult){ .tag = batt_m_batt_lang__lexer_LexResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, p, BATT_TEXT("unterminated byte literal")) } };
            }
            i = batt_add_i64(i, INT64_C(1));
            col = batt_add_i64(col, INT64_C(1));
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){
                .kind = batt_m_batt_lang__token_Kind_Byte,
                .lit = batt_m_batt_lang__lexer_fn_single_byte_text(arena, val),
                .pos = p,
            });
            line_has_token = true;
            continue;
        }
        if (ch == (uint8_t)34) {
            bool is_ml = false;
            batt_text ml_indent = BATT_TEXT("");
            batt_m_batt_lang__lexer_StrScanRes sr = _batt_call_fn_batt_m_batt_lang__lexer_fn_scan_string_part(arena, filename, src, batt_add_i64(i, INT64_C(1)), line, batt_add_i64(col, INT64_C(1)), p, __FILE__, __LINE__);
            if (_batt_call_fn_batt_m_batt_lang__lexer_fn_is_triple_at(arena, src, i, (uint8_t)34, __FILE__, __LINE__)) {
                is_ml = true;
                int64_t body_i = batt_add_i64(i, INT64_C(3));
                int64_t body_line = line;
                if ((((body_i < n) && (batt_text_byte(src, body_i) == (uint8_t)13)) && (batt_add_i64(body_i, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(body_i, INT64_C(1))) == (uint8_t)10)) {
                    body_i = batt_add_i64(body_i, INT64_C(2));
                    body_line = batt_add_i64(body_line, INT64_C(1));
                } else if ((body_i < n) && (batt_text_byte(src, body_i) == (uint8_t)10)) {
                    body_i = batt_add_i64(body_i, INT64_C(1));
                    body_line = batt_add_i64(body_line, INT64_C(1));
                } else {
                    return (batt_m_batt_lang__lexer_LexResult){ .tag = batt_m_batt_lang__lexer_LexResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, p, BATT_TEXT("multiline string must start with a newline")) } };
                }
                batt_m_batt_lang__lexer_IndentScanRes ind_res = _batt_call_fn_batt_m_batt_lang__lexer_fn_find_multiline_close_indent(arena, src, body_i, p, __FILE__, __LINE__);
                if (!ind_res.ok) {
                    return (batt_m_batt_lang__lexer_LexResult){ .tag = batt_m_batt_lang__lexer_LexResult_tag_Err, .data = { .Err = ind_res.err } };
                }
                ml_indent = ind_res.indent;
                sr = _batt_call_fn_batt_m_batt_lang__lexer_fn_scan_multiline_part(arena, filename, src, body_i, body_line, INT64_C(1), p, ml_indent, true, false, __FILE__, __LINE__);
            }
            if (!sr.ok) {
                return (batt_m_batt_lang__lexer_LexResult){ .tag = batt_m_batt_lang__lexer_LexResult_tag_Err, .data = { .Err = sr.err } };
            }
            i = sr.next_i;
            line = sr.next_line;
            col = sr.next_col;
            if (sr.hit_interp) {
                if (interp_depth == (int64_t)interp_stack->len) {
                    int64_t nc = batt_mul_i64((int64_t)interp_stack->len, INT64_C(2));
                    batt_mut_slice_m_batt_lang__lexer_InterpFrame next_is = _batt_new_slice_fill_m_batt_lang__lexer_InterpFrame(arena, empty_frame, nc, __FILE__, __LINE__);
                    {
                        int64_t _batt_e_0 = interp_depth;
                        for (int64_t k = INT64_C(0); k < _batt_e_0; k++) {
                            _batt_mut_slice_set_m_batt_lang__lexer_InterpFrame(next_is, k, _batt_mut_slice_get_m_batt_lang__lexer_InterpFrame(interp_stack, k, __FILE__, __LINE__), __FILE__, __LINE__);
                        }
                    }
                    interp_stack = next_is;
                }
                _batt_mut_slice_set_m_batt_lang__lexer_InterpFrame(interp_stack, interp_depth, (batt_m_batt_lang__lexer_InterpFrame){ .braces = INT64_C(0), .is_multiline = is_ml, .indent_prefix = ml_indent }, __FILE__, __LINE__);
                interp_depth = batt_add_i64(interp_depth, INT64_C(1));
                batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_InterpStart, .lit = sr.lit, .pos = p });
            } else {
                batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_String, .lit = sr.lit, .pos = p });
            }
            line_has_token = true;
            continue;
        }
        if (ch == (uint8_t)43) {
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Plus, .lit = BATT_TEXT("+"), .pos = p });
        } else if (ch == (uint8_t)45) {
            if ((batt_add_i64(i, INT64_C(1)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)62)) {
                batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Arrow, .lit = BATT_TEXT("->"), .pos = p });
                i = batt_add_i64(i, INT64_C(2));
                col = batt_add_i64(col, INT64_C(2));
                line_has_token = true;
                continue;
            }
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Minus, .lit = BATT_TEXT("-"), .pos = p });
        } else if (ch == (uint8_t)42) {
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Star, .lit = BATT_TEXT("*"), .pos = p });
        } else if (ch == (uint8_t)47) {
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Slash, .lit = BATT_TEXT("/"), .pos = p });
        } else if (ch == (uint8_t)37) {
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Percent, .lit = BATT_TEXT("%"), .pos = p });
        } else if (ch == (uint8_t)33) {
            if ((batt_add_i64(i, INT64_C(1)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)61)) {
                batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Neq, .lit = BATT_TEXT("!="), .pos = p });
                i = batt_add_i64(i, INT64_C(2));
                col = batt_add_i64(col, INT64_C(2));
                line_has_token = true;
                continue;
            }
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Bang, .lit = BATT_TEXT("!"), .pos = p });
        } else if (ch == (uint8_t)61) {
            if ((batt_add_i64(i, INT64_C(1)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)61)) {
                batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Eq, .lit = BATT_TEXT("=="), .pos = p });
                i = batt_add_i64(i, INT64_C(2));
                col = batt_add_i64(col, INT64_C(2));
                line_has_token = true;
                continue;
            }
            if ((batt_add_i64(i, INT64_C(1)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)62)) {
                batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){
                    .kind = batt_m_batt_lang__token_Kind_FatArrow,
                    .lit = BATT_TEXT("=>"),
                    .pos = p,
                });
                i = batt_add_i64(i, INT64_C(2));
                col = batt_add_i64(col, INT64_C(2));
                line_has_token = true;
                continue;
            }
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Assign, .lit = BATT_TEXT("="), .pos = p });
        } else if (ch == (uint8_t)60) {
            if ((batt_add_i64(i, INT64_C(1)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)61)) {
                batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Le, .lit = BATT_TEXT("<="), .pos = p });
                i = batt_add_i64(i, INT64_C(2));
                col = batt_add_i64(col, INT64_C(2));
                line_has_token = true;
                continue;
            }
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Lt, .lit = BATT_TEXT("<"), .pos = p });
        } else if (ch == (uint8_t)62) {
            if ((batt_add_i64(i, INT64_C(1)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)61)) {
                batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Ge, .lit = BATT_TEXT(">="), .pos = p });
                i = batt_add_i64(i, INT64_C(2));
                col = batt_add_i64(col, INT64_C(2));
                line_has_token = true;
                continue;
            }
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Gt, .lit = BATT_TEXT(">"), .pos = p });
        } else if (((ch == (uint8_t)126) && (batt_add_i64(i, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)62)) {
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){
                .kind = batt_m_batt_lang__token_Kind_TildeArrow,
                .lit = BATT_TEXT("~>"),
                .pos = p,
            });
            i = batt_add_i64(i, INT64_C(2));
            col = batt_add_i64(col, INT64_C(2));
            line_has_token = true;
            continue;
        } else if (ch == (uint8_t)38) {
            if ((batt_add_i64(i, INT64_C(1)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)38)) {
                batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_And, .lit = BATT_TEXT("&&"), .pos = p });
                i = batt_add_i64(i, INT64_C(2));
                col = batt_add_i64(col, INT64_C(2));
                line_has_token = true;
                continue;
            }
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Amp, .lit = BATT_TEXT("&"), .pos = p });
        } else if (ch == (uint8_t)124) {
            if ((batt_add_i64(i, INT64_C(1)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)124)) {
                batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Or, .lit = BATT_TEXT("||"), .pos = p });
                i = batt_add_i64(i, INT64_C(2));
                col = batt_add_i64(col, INT64_C(2));
                line_has_token = true;
                continue;
            }
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Pipe, .lit = BATT_TEXT("|"), .pos = p });
        } else if (ch == (uint8_t)46) {
            if (((batt_add_i64(i, INT64_C(2)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)46)) && (batt_text_byte(src, batt_add_i64(i, INT64_C(2))) == (uint8_t)60)) {
                batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){
                    .kind = batt_m_batt_lang__token_Kind_DotDotLt,
                    .lit = BATT_TEXT("..<"),
                    .pos = p,
                });
                i = batt_add_i64(i, INT64_C(3));
                col = batt_add_i64(col, INT64_C(3));
                line_has_token = true;
                continue;
            }
            if (((batt_add_i64(i, INT64_C(2)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)46)) && (batt_text_byte(src, batt_add_i64(i, INT64_C(2))) == (uint8_t)61)) {
                batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){
                    .kind = batt_m_batt_lang__token_Kind_DotDotEq,
                    .lit = BATT_TEXT("..="),
                    .pos = p,
                });
                i = batt_add_i64(i, INT64_C(3));
                col = batt_add_i64(col, INT64_C(3));
                line_has_token = true;
                continue;
            }
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Dot, .lit = BATT_TEXT("."), .pos = p });
        } else if (ch == (uint8_t)35) {
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Hash, .lit = BATT_TEXT("#"), .pos = p });
        } else if (ch == (uint8_t)58) {
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Colon, .lit = BATT_TEXT(":"), .pos = p });
        } else if (ch == (uint8_t)59) {
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Semi, .lit = BATT_TEXT(";"), .pos = p });
        } else if (ch == (uint8_t)44) {
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Comma, .lit = BATT_TEXT(","), .pos = p });
        } else if (ch == (uint8_t)40) {
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_LParen, .lit = BATT_TEXT("("), .pos = p });
        } else if (ch == (uint8_t)41) {
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_RParen, .lit = BATT_TEXT(")"), .pos = p });
        } else if (ch == (uint8_t)123) {
            if (interp_depth > INT64_C(0)) {
                batt_m_batt_lang__lexer_InterpFrame top = _batt_mut_slice_get_m_batt_lang__lexer_InterpFrame(interp_stack, batt_sub_i64(interp_depth, INT64_C(1)), __FILE__, __LINE__);
                _batt_mut_slice_set_m_batt_lang__lexer_InterpFrame(interp_stack, batt_sub_i64(interp_depth, INT64_C(1)), (batt_m_batt_lang__lexer_InterpFrame){
                    .braces = batt_add_i64(top.braces, INT64_C(1)),
                    .is_multiline = top.is_multiline,
                    .indent_prefix = top.indent_prefix,
                }, __FILE__, __LINE__);
            }
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_LBrace, .lit = BATT_TEXT("{"), .pos = p });
        } else if (ch == (uint8_t)125) {
            if (interp_depth > INT64_C(0)) {
                batt_m_batt_lang__lexer_InterpFrame top = _batt_mut_slice_get_m_batt_lang__lexer_InterpFrame(interp_stack, batt_sub_i64(interp_depth, INT64_C(1)), __FILE__, __LINE__);
                if (top.braces > INT64_C(0)) {
                    _batt_mut_slice_set_m_batt_lang__lexer_InterpFrame(interp_stack, batt_sub_i64(interp_depth, INT64_C(1)), (batt_m_batt_lang__lexer_InterpFrame){
                        .braces = batt_sub_i64(top.braces, INT64_C(1)),
                        .is_multiline = top.is_multiline,
                        .indent_prefix = top.indent_prefix,
                    }, __FILE__, __LINE__);
                    batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_RBrace, .lit = BATT_TEXT("}"), .pos = p });
                } else {
                    interp_depth = batt_sub_i64(interp_depth, INT64_C(1));
                    batt_m_batt_lang__lexer_StrScanRes sr = _batt_call_fn_batt_m_batt_lang__lexer_fn_scan_string_part(arena, filename, src, batt_add_i64(i, INT64_C(1)), line, batt_add_i64(col, INT64_C(1)), p, __FILE__, __LINE__);
                    if (top.is_multiline) {
                        sr = _batt_call_fn_batt_m_batt_lang__lexer_fn_scan_multiline_part(arena, filename, src, batt_add_i64(i, INT64_C(1)), line, batt_add_i64(col, INT64_C(1)), p, top.indent_prefix, false, true, __FILE__, __LINE__);
                    }
                    if (!sr.ok) {
                        return (batt_m_batt_lang__lexer_LexResult){ .tag = batt_m_batt_lang__lexer_LexResult_tag_Err, .data = { .Err = sr.err } };
                    }
                    i = sr.next_i;
                    line = sr.next_line;
                    col = sr.next_col;
                    if (sr.hit_interp) {
                        _batt_mut_slice_set_m_batt_lang__lexer_InterpFrame(interp_stack, interp_depth, (batt_m_batt_lang__lexer_InterpFrame){
                            .braces = INT64_C(0),
                            .is_multiline = top.is_multiline,
                            .indent_prefix = top.indent_prefix,
                        }, __FILE__, __LINE__);
                        interp_depth = batt_add_i64(interp_depth, INT64_C(1));
                        batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_InterpMid, .lit = sr.lit, .pos = p });
                    } else {
                        batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_InterpEnd, .lit = sr.lit, .pos = p });
                    }
                    line_has_token = true;
                    continue;
                }
            } else {
                batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_RBrace, .lit = BATT_TEXT("}"), .pos = p });
            }
        } else if (ch == (uint8_t)91) {
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_LBrack, .lit = BATT_TEXT("["), .pos = p });
        } else if (ch == (uint8_t)93) {
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_RBrack, .lit = BATT_TEXT("]"), .pos = p });
        } else if (ch == (uint8_t)63) {
            batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){ .kind = batt_m_batt_lang__token_Kind_Question, .lit = BATT_TEXT("?"), .pos = p });
        } else {
            return (batt_m_batt_lang__lexer_LexResult){ .tag = batt_m_batt_lang__lexer_LexResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, p, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unexpected character '"), batt_m_batt_lang__lexer_fn_single_byte_text(arena, ch), BATT_TEXT("'") }, 3)) } };
        }
        line_has_token = true;
        i = batt_add_i64(i, INT64_C(1));
        col = batt_add_i64(col, INT64_C(1));
    }
    if (line_has_token) {
        batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){
            .kind = batt_m_batt_lang__token_Kind_Newline,
            .lit = batt_m_batt_lang__lexer_fn_single_byte_text(arena, (uint8_t)10),
            .pos = _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line, col, __FILE__, __LINE__),
        });
    }
    batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray_push(arena, tokens, (batt_m_batt_lang__token_Token){
        .kind = batt_m_batt_lang__token_Kind_Eof,
        .lit = BATT_TEXT(""),
        .pos = _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line, col, __FILE__, __LINE__),
    });
    return (batt_m_batt_lang__lexer_LexResult){ .tag = batt_m_batt_lang__lexer_LexResult_tag_Ok, .data = { .Ok = tokens } };
}

bool batt_m_batt_lang__lexer_is_valid_utf8(batt_arena *arena, batt_text s) {
    int64_t n = batt_text_len(s);
    int64_t i = INT64_C(0);
    while (i < n) {
        int64_t step = _batt_call_fn_batt_m_batt_lang__lexer_fn_utf8_seq_len(arena, s, i, __FILE__, __LINE__);
        if (step == INT64_C(0)) {
            return false;
        }
        i = batt_add_i64(i, step);
    }
    return true;
}

static bool batt_m_batt_lang__lexer_fn_is_letter(batt_arena *, uint8_t b) {
    int64_t v = batt_u8_to_i64(b);
    return ((((v >= INT64_C(65)) && (v <= INT64_C(90))) || ((v >= INT64_C(97)) && (v <= INT64_C(122)))) || (b == (uint8_t)95));
}

static bool batt_m_batt_lang__lexer_fn_is_digit(batt_arena *, uint8_t b) {
    int64_t v = batt_u8_to_i64(b);
    return ((v >= INT64_C(48)) && (v <= INT64_C(57)));
}

static int64_t batt_m_batt_lang__lexer_fn_utf8_seq_len(batt_arena *, batt_text s, int64_t i) {
    int64_t n = batt_text_len(s);
    if (i >= n) {
        {
            int64_t _batt_result = INT64_C(0);
#ifndef BATT_NO_CONTRACTS
            _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result <= INT64_C(4))), "ensures failed: utf8_seq_len");
#endif
            return _batt_result;
        }
    }
    int64_t b0 = batt_u8_to_i64(batt_text_byte(s, i));
    if (b0 < INT64_C(128)) {
        {
            int64_t _batt_result = INT64_C(1);
#ifndef BATT_NO_CONTRACTS
            _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result <= INT64_C(4))), "ensures failed: utf8_seq_len");
#endif
            return _batt_result;
        }
    }
    if ((b0 >= INT64_C(194)) && (b0 <= INT64_C(223))) {
        if (batt_add_i64(i, INT64_C(1)) >= n) {
            {
                int64_t _batt_result = INT64_C(0);
#ifndef BATT_NO_CONTRACTS
                _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result <= INT64_C(4))), "ensures failed: utf8_seq_len");
#endif
                return _batt_result;
            }
        }
        int64_t b1 = batt_u8_to_i64(batt_text_byte(s, batt_add_i64(i, INT64_C(1))));
        if ((b1 < INT64_C(128)) || (b1 > INT64_C(191))) {
            {
                int64_t _batt_result = INT64_C(0);
#ifndef BATT_NO_CONTRACTS
                _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result <= INT64_C(4))), "ensures failed: utf8_seq_len");
#endif
                return _batt_result;
            }
        }
        {
            int64_t _batt_result = INT64_C(2);
#ifndef BATT_NO_CONTRACTS
            _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result <= INT64_C(4))), "ensures failed: utf8_seq_len");
#endif
            return _batt_result;
        }
    }
    if ((b0 >= INT64_C(224)) && (b0 <= INT64_C(239))) {
        if (batt_add_i64(i, INT64_C(2)) >= n) {
            {
                int64_t _batt_result = INT64_C(0);
#ifndef BATT_NO_CONTRACTS
                _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result <= INT64_C(4))), "ensures failed: utf8_seq_len");
#endif
                return _batt_result;
            }
        }
        int64_t b1 = batt_u8_to_i64(batt_text_byte(s, batt_add_i64(i, INT64_C(1))));
        int64_t b2 = batt_u8_to_i64(batt_text_byte(s, batt_add_i64(i, INT64_C(2))));
        if ((b2 < INT64_C(128)) || (b2 > INT64_C(191))) {
            {
                int64_t _batt_result = INT64_C(0);
#ifndef BATT_NO_CONTRACTS
                _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result <= INT64_C(4))), "ensures failed: utf8_seq_len");
#endif
                return _batt_result;
            }
        }
        if ((b0 == INT64_C(224)) && ((b1 < INT64_C(160)) || (b1 > INT64_C(191)))) {
            {
                int64_t _batt_result = INT64_C(0);
#ifndef BATT_NO_CONTRACTS
                _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result <= INT64_C(4))), "ensures failed: utf8_seq_len");
#endif
                return _batt_result;
            }
        }
        if ((b0 == INT64_C(237)) && ((b1 < INT64_C(128)) || (b1 > INT64_C(159)))) {
            {
                int64_t _batt_result = INT64_C(0);
#ifndef BATT_NO_CONTRACTS
                _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result <= INT64_C(4))), "ensures failed: utf8_seq_len");
#endif
                return _batt_result;
            }
        }
        if (((b0 != INT64_C(224)) && (b0 != INT64_C(237))) && ((b1 < INT64_C(128)) || (b1 > INT64_C(191)))) {
            {
                int64_t _batt_result = INT64_C(0);
#ifndef BATT_NO_CONTRACTS
                _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result <= INT64_C(4))), "ensures failed: utf8_seq_len");
#endif
                return _batt_result;
            }
        }
        {
            int64_t _batt_result = INT64_C(3);
#ifndef BATT_NO_CONTRACTS
            _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result <= INT64_C(4))), "ensures failed: utf8_seq_len");
#endif
            return _batt_result;
        }
    }
    if ((b0 >= INT64_C(240)) && (b0 <= INT64_C(244))) {
        if (batt_add_i64(i, INT64_C(3)) >= n) {
            {
                int64_t _batt_result = INT64_C(0);
#ifndef BATT_NO_CONTRACTS
                _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result <= INT64_C(4))), "ensures failed: utf8_seq_len");
#endif
                return _batt_result;
            }
        }
        int64_t b1 = batt_u8_to_i64(batt_text_byte(s, batt_add_i64(i, INT64_C(1))));
        int64_t b2 = batt_u8_to_i64(batt_text_byte(s, batt_add_i64(i, INT64_C(2))));
        int64_t b3 = batt_u8_to_i64(batt_text_byte(s, batt_add_i64(i, INT64_C(3))));
        if ((((b2 < INT64_C(128)) || (b2 > INT64_C(191))) || (b3 < INT64_C(128))) || (b3 > INT64_C(191))) {
            {
                int64_t _batt_result = INT64_C(0);
#ifndef BATT_NO_CONTRACTS
                _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result <= INT64_C(4))), "ensures failed: utf8_seq_len");
#endif
                return _batt_result;
            }
        }
        if ((b0 == INT64_C(240)) && ((b1 < INT64_C(144)) || (b1 > INT64_C(191)))) {
            {
                int64_t _batt_result = INT64_C(0);
#ifndef BATT_NO_CONTRACTS
                _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result <= INT64_C(4))), "ensures failed: utf8_seq_len");
#endif
                return _batt_result;
            }
        }
        if ((b0 == INT64_C(244)) && ((b1 < INT64_C(128)) || (b1 > INT64_C(143)))) {
            {
                int64_t _batt_result = INT64_C(0);
#ifndef BATT_NO_CONTRACTS
                _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result <= INT64_C(4))), "ensures failed: utf8_seq_len");
#endif
                return _batt_result;
            }
        }
        if (((b0 != INT64_C(240)) && (b0 != INT64_C(244))) && ((b1 < INT64_C(128)) || (b1 > INT64_C(191)))) {
            {
                int64_t _batt_result = INT64_C(0);
#ifndef BATT_NO_CONTRACTS
                _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result <= INT64_C(4))), "ensures failed: utf8_seq_len");
#endif
                return _batt_result;
            }
        }
        {
            int64_t _batt_result = INT64_C(4);
#ifndef BATT_NO_CONTRACTS
            _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result <= INT64_C(4))), "ensures failed: utf8_seq_len");
#endif
            return _batt_result;
        }
    }
    {
        int64_t _batt_result = INT64_C(0);
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result <= INT64_C(4))), "ensures failed: utf8_seq_len");
#endif
        return _batt_result;
    }
}

static batt_text batt_m_batt_lang__lexer_fn_single_byte_text(batt_arena *arena, uint8_t b) {
    batt_slice_u8 arr = _batt_as_ro_slice_u8(_batt_new_slice_copy_u8(arena, (const uint8_t[]){ b }, 1));
    {
        batt_text _batt_result = batt_u8_slice_to_text(arena, arr);
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((batt_text_len(_batt_result) == INT64_C(1)), "ensures failed: single_byte_text");
#endif
        return _batt_result;
    }
}

static bool batt_m_batt_lang__lexer_fn_has_prefix_at(batt_arena *, batt_text src, int64_t pos, batt_text prefix) {
    int64_t plen = batt_text_len(prefix);
    if (batt_add_i64(pos, plen) > batt_text_len(src)) {
        return false;
    }
    {
        batt_text _batt_it_0 = prefix;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0.len; _batt_i_0++) {
            int64_t k = (int64_t)_batt_i_0;
            uint8_t ch = _batt_it_0.ptr[_batt_i_0];
            if (batt_text_byte(src, batt_add_i64(pos, k)) != ch) {
                return false;
            }
        }
    }
    return true;
}

static int64_t batt_m_batt_lang__lexer_fn_skip_ws_inline(batt_arena *, batt_text src, int64_t start_i) {
    int64_t n = batt_text_len(src);
    int64_t i = start_i;
    while ((i < n) && ((batt_text_byte(src, i) == (uint8_t)32) || (batt_text_byte(src, i) == (uint8_t)9))) {
        i = batt_add_i64(i, INT64_C(1));
    }
    {
        int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((_batt_result >= start_i) && (_batt_result <= batt_text_len(src))), "ensures failed: skip_ws_inline");
#endif
        return _batt_result;
    }
}

static bool batt_m_batt_lang__lexer_fn_is_triple_at(batt_arena *, batt_text src, int64_t pos, uint8_t q) {
    return ((((batt_add_i64(pos, INT64_C(2)) < batt_text_len(src)) && (batt_text_byte(src, pos) == q)) && (batt_text_byte(src, batt_add_i64(pos, INT64_C(1))) == q)) && (batt_text_byte(src, batt_add_i64(pos, INT64_C(2))) == q));
}

static int64_t batt_m_batt_lang__lexer_fn_skip_raw_multiline_end(batt_arena *arena, batt_text src, int64_t start_i) {
    int64_t n = batt_text_len(src);
    int64_t i = start_i;
    if ((((i < n) && (batt_text_byte(src, i) == (uint8_t)13)) && (batt_add_i64(i, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)10)) {
        i = batt_add_i64(i, INT64_C(2));
    } else if ((i < n) && (batt_text_byte(src, i) == (uint8_t)10)) {
        i = batt_add_i64(i, INT64_C(1));
    } else {
        {
            int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
            _BATT_CONTRACT(((_batt_result >= start_i) && (_batt_result <= batt_text_len(src))), "ensures failed: skip_raw_multiline_end");
#endif
            return _batt_result;
        }
    }
    while (i < n) {
        int64_t ws_end = _batt_call_fn_batt_m_batt_lang__lexer_fn_skip_ws_inline(arena, src, i, __FILE__, __LINE__);
        if (_batt_call_fn_batt_m_batt_lang__lexer_fn_is_triple_at(arena, src, ws_end, (uint8_t)39, __FILE__, __LINE__)) {
            {
                int64_t _batt_result = batt_add_i64(ws_end, INT64_C(3));
#ifndef BATT_NO_CONTRACTS
                _BATT_CONTRACT(((_batt_result >= start_i) && (_batt_result <= batt_text_len(src))), "ensures failed: skip_raw_multiline_end");
#endif
                return _batt_result;
            }
        }
        {
            batt_opt_i64 _batt_m_0 = batt_text_index_byte(batt_text_sub(src, ws_end, false, INT64_C(0)), (uint8_t)10);
            if (_batt_m_0.ok) {
                int64_t off = _batt_m_0.value;
                i = batt_add_i64(batt_add_i64(ws_end, off), INT64_C(1));
            } else {
                {
                    int64_t _batt_result = n;
#ifndef BATT_NO_CONTRACTS
                    _BATT_CONTRACT(((_batt_result >= start_i) && (_batt_result <= batt_text_len(src))), "ensures failed: skip_raw_multiline_end");
#endif
                    return _batt_result;
                }
            }
        }
    }
    {
        int64_t _batt_result = n;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((_batt_result >= start_i) && (_batt_result <= batt_text_len(src))), "ensures failed: skip_raw_multiline_end");
#endif
        return _batt_result;
    }
}

static int64_t batt_m_batt_lang__lexer_fn_skip_interp_expr(batt_arena *arena, batt_text src, int64_t start_i) {
    int64_t n = batt_text_len(src);
    int64_t i = start_i;
    int64_t depth = INT64_C(1);
    while ((i < n) && (depth > INT64_C(0))) {
        uint8_t c = batt_text_byte(src, i);
        if (c == (uint8_t)123) {
            depth = batt_add_i64(depth, INT64_C(1));
            i = batt_add_i64(i, INT64_C(1));
        } else if (c == (uint8_t)125) {
            depth = batt_sub_i64(depth, INT64_C(1));
            i = batt_add_i64(i, INT64_C(1));
        } else if (((c == (uint8_t)47) && (batt_add_i64(i, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)47)) {
            {
                batt_opt_i64 _batt_m_0 = batt_text_index_byte(batt_text_sub(src, i, false, INT64_C(0)), (uint8_t)10);
                if (_batt_m_0.ok) {
                    int64_t off = _batt_m_0.value;
                    i = batt_add_i64(i, off);
                } else {
                    i = n;
                }
            }
        } else if (c == (uint8_t)39) {
            if (_batt_call_fn_batt_m_batt_lang__lexer_fn_is_triple_at(arena, src, i, (uint8_t)39, __FILE__, __LINE__)) {
                i = _batt_call_fn_batt_m_batt_lang__lexer_fn_skip_raw_multiline_end(arena, src, batt_add_i64(i, INT64_C(3)), __FILE__, __LINE__);
            } else {
                i = batt_add_i64(i, INT64_C(1));
                if ((i < n) && (batt_text_byte(src, i) == (uint8_t)92)) {
                    i = batt_add_i64(i, INT64_C(2));
                } else if (i < n) {
                    i = batt_add_i64(i, INT64_C(1));
                }
                if ((i < n) && (batt_text_byte(src, i) == (uint8_t)39)) {
                    i = batt_add_i64(i, INT64_C(1));
                }
            }
        } else if (c == (uint8_t)34) {
            if (_batt_call_fn_batt_m_batt_lang__lexer_fn_is_triple_at(arena, src, i, (uint8_t)34, __FILE__, __LINE__)) {
                i = _batt_call_fn_batt_m_batt_lang__lexer_fn_skip_multiline_tpl_end(arena, src, batt_add_i64(i, INT64_C(3)), __FILE__, __LINE__);
            } else {
                i = batt_add_i64(i, INT64_C(1));
                while (i < n) {
                    uint8_t sc = batt_text_byte(src, i);
                    if (sc == (uint8_t)34) {
                        i = batt_add_i64(i, INT64_C(1));
                        break;
                    }
                    if (sc == (uint8_t)92) {
                        i = batt_add_i64(i, INT64_C(2));
                        continue;
                    }
                    if (((sc == (uint8_t)35) && (batt_add_i64(i, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)123)) {
                        i = _batt_call_fn_batt_m_batt_lang__lexer_fn_skip_interp_expr(arena, src, batt_add_i64(i, INT64_C(2)), __FILE__, __LINE__);
                        continue;
                    }
                    if (sc == (uint8_t)10) {
                        break;
                    }
                    i = batt_add_i64(i, INT64_C(1));
                }
            }
        } else {
            i = batt_add_i64(i, INT64_C(1));
        }
    }
    {
        int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((_batt_result >= start_i) && (_batt_result <= batt_text_len(src))), "ensures failed: skip_interp_expr");
#endif
        return _batt_result;
    }
}

static int64_t batt_m_batt_lang__lexer_fn_skip_multiline_tpl_end(batt_arena *arena, batt_text src, int64_t start_i) {
    int64_t n = batt_text_len(src);
    int64_t i = start_i;
    if ((((i < n) && (batt_text_byte(src, i) == (uint8_t)13)) && (batt_add_i64(i, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)10)) {
        i = batt_add_i64(i, INT64_C(2));
    } else if ((i < n) && (batt_text_byte(src, i) == (uint8_t)10)) {
        i = batt_add_i64(i, INT64_C(1));
    } else {
        {
            int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
            _BATT_CONTRACT(((_batt_result >= start_i) && (_batt_result <= batt_text_len(src))), "ensures failed: skip_multiline_tpl_end");
#endif
            return _batt_result;
        }
    }
    bool at_line_start = true;
    while (i < n) {
        if (at_line_start) {
            int64_t ws_end = _batt_call_fn_batt_m_batt_lang__lexer_fn_skip_ws_inline(arena, src, i, __FILE__, __LINE__);
            if (_batt_call_fn_batt_m_batt_lang__lexer_fn_is_triple_at(arena, src, ws_end, (uint8_t)34, __FILE__, __LINE__)) {
                {
                    int64_t _batt_result = batt_add_i64(ws_end, INT64_C(3));
#ifndef BATT_NO_CONTRACTS
                    _BATT_CONTRACT(((_batt_result >= start_i) && (_batt_result <= batt_text_len(src))), "ensures failed: skip_multiline_tpl_end");
#endif
                    return _batt_result;
                }
            }
            i = ws_end;
            at_line_start = false;
            continue;
        }
        uint8_t c = batt_text_byte(src, i);
        if (c == (uint8_t)10) {
            i = batt_add_i64(i, INT64_C(1));
            at_line_start = true;
        } else if (((c == (uint8_t)13) && (batt_add_i64(i, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)10)) {
            i = batt_add_i64(i, INT64_C(2));
            at_line_start = true;
        } else if (c == (uint8_t)92) {
            if (batt_add_i64(i, INT64_C(1)) < n) {
                i = batt_add_i64(i, INT64_C(2));
            } else {
                i = batt_add_i64(i, INT64_C(1));
            }
        } else if (((c == (uint8_t)35) && (batt_add_i64(i, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)123)) {
            i = _batt_call_fn_batt_m_batt_lang__lexer_fn_skip_interp_expr(arena, src, batt_add_i64(i, INT64_C(2)), __FILE__, __LINE__);
        } else {
            i = batt_add_i64(i, INT64_C(1));
        }
    }
    {
        int64_t _batt_result = n;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((_batt_result >= start_i) && (_batt_result <= batt_text_len(src))), "ensures failed: skip_multiline_tpl_end");
#endif
        return _batt_result;
    }
}

static batt_m_batt_lang__lexer_IndentScanRes batt_m_batt_lang__lexer_fn_find_multiline_close_indent(batt_arena *arena, batt_text src, int64_t start_i, batt_m_util__diag_Pos tok_pos) {
    int64_t n = batt_text_len(src);
    int64_t i = start_i;
    bool at_line_start = true;
    while (i < n) {
        if (at_line_start) {
            int64_t ws_end = _batt_call_fn_batt_m_batt_lang__lexer_fn_skip_ws_inline(arena, src, i, __FILE__, __LINE__);
            if (_batt_call_fn_batt_m_batt_lang__lexer_fn_is_triple_at(arena, src, ws_end, (uint8_t)34, __FILE__, __LINE__)) {
                return (batt_m_batt_lang__lexer_IndentScanRes){
                    .ok = true,
                    .indent = batt_text_sub(src, i, true, ws_end),
                    .err = batt_m_util__diag_make(arena, tok_pos, BATT_TEXT("")),
                };
            }
            i = ws_end;
            at_line_start = false;
            continue;
        }
        uint8_t c = batt_text_byte(src, i);
        if (c == (uint8_t)10) {
            i = batt_add_i64(i, INT64_C(1));
            at_line_start = true;
        } else if (((c == (uint8_t)13) && (batt_add_i64(i, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)10)) {
            i = batt_add_i64(i, INT64_C(2));
            at_line_start = true;
        } else if (c == (uint8_t)92) {
            if (batt_add_i64(i, INT64_C(1)) < n) {
                i = batt_add_i64(i, INT64_C(2));
            } else {
                i = batt_add_i64(i, INT64_C(1));
            }
        } else if (((c == (uint8_t)35) && (batt_add_i64(i, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)123)) {
            i = _batt_call_fn_batt_m_batt_lang__lexer_fn_skip_interp_expr(arena, src, batt_add_i64(i, INT64_C(2)), __FILE__, __LINE__);
        } else {
            i = batt_add_i64(i, INT64_C(1));
        }
    }
    return (batt_m_batt_lang__lexer_IndentScanRes){
        .ok = false,
        .indent = BATT_TEXT(""),
        .err = batt_m_util__diag_make(arena, tok_pos, BATT_TEXT("unterminated multiline string literal")),
    };
}

static batt_m_batt_lang__lexer_StrScanRes batt_m_batt_lang__lexer_fn_scan_raw_multiline(batt_arena *arena, batt_text filename, batt_text src, int64_t start_i, int64_t start_line, batt_m_util__diag_Pos tok_pos) {
    int64_t n = batt_text_len(src);
    int64_t i = start_i;
    int64_t line = start_line;
    if ((((i < n) && (batt_text_byte(src, i) == (uint8_t)13)) && (batt_add_i64(i, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)10)) {
        i = batt_add_i64(i, INT64_C(2));
        line = batt_add_i64(line, INT64_C(1));
    } else if ((i < n) && (batt_text_byte(src, i) == (uint8_t)10)) {
        i = batt_add_i64(i, INT64_C(1));
        line = batt_add_i64(line, INT64_C(1));
    } else {
        return (batt_m_batt_lang__lexer_StrScanRes){
            .ok = false,
            .hit_interp = false,
            .lit = BATT_TEXT(""),
            .next_i = i,
            .next_line = line,
            .next_col = INT64_C(1),
            .err = batt_m_util__diag_make(arena, tok_pos, BATT_TEXT("multiline string must start with a newline")),
        };
    }
    int64_t body_start_i = i;
    int64_t body_start_line = line;
    int64_t close_line_start = batt_neg_i64(INT64_C(1));
    batt_text indent_prefix = BATT_TEXT("");
    int64_t end_i = i;
    int64_t end_line = line;
    int64_t end_col = INT64_C(1);
    while (i < n) {
        int64_t line_start = i;
        int64_t ws_end = _batt_call_fn_batt_m_batt_lang__lexer_fn_skip_ws_inline(arena, src, i, __FILE__, __LINE__);
        if (_batt_call_fn_batt_m_batt_lang__lexer_fn_is_triple_at(arena, src, ws_end, (uint8_t)39, __FILE__, __LINE__)) {
            close_line_start = line_start;
            indent_prefix = batt_text_sub(src, line_start, true, ws_end);
            end_i = batt_add_i64(ws_end, INT64_C(3));
            end_line = line;
            end_col = batt_add_i64((batt_sub_i64(ws_end, line_start)), INT64_C(4));
            break;
        }
        i = ws_end;
        while (((i < n) && (batt_text_byte(src, i) != (uint8_t)10)) && (batt_text_byte(src, i) != (uint8_t)13)) {
            i = batt_add_i64(i, INT64_C(1));
        }
        if ((i < n) && (batt_text_byte(src, i) == (uint8_t)13)) {
            if ((batt_add_i64(i, INT64_C(1)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)10)) {
                i = batt_add_i64(i, INT64_C(2));
                line = batt_add_i64(line, INT64_C(1));
            } else {
                return (batt_m_batt_lang__lexer_StrScanRes){
                    .ok = false,
                    .hit_interp = false,
                    .lit = BATT_TEXT(""),
                    .next_i = i,
                    .next_line = line,
                    .next_col = INT64_C(1),
                    .err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line, INT64_C(1), __FILE__, __LINE__), BATT_TEXT("standalone CR is not allowed")),
                };
            }
        } else if ((i < n) && (batt_text_byte(src, i) == (uint8_t)10)) {
            i = batt_add_i64(i, INT64_C(1));
            line = batt_add_i64(line, INT64_C(1));
        }
    }
    if (close_line_start < INT64_C(0)) {
        return (batt_m_batt_lang__lexer_StrScanRes){
            .ok = false,
            .hit_interp = false,
            .lit = BATT_TEXT(""),
            .next_i = n,
            .next_line = line,
            .next_col = INT64_C(1),
            .err = batt_m_util__diag_make(arena, tok_pos, BATT_TEXT("unterminated multiline string literal")),
        };
    }
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(64), __FILE__, __LINE__);
    int64_t indent_len = batt_text_len(indent_prefix);
    int64_t cur_i = body_start_i;
    int64_t cur_line = body_start_line;
    bool has_prev_line = false;
    while (cur_i < close_line_start) {
        if (has_prev_line) {
            batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
        }
        int64_t line_start = cur_i;
        while (((cur_i < close_line_start) && (batt_text_byte(src, cur_i) != (uint8_t)10)) && (batt_text_byte(src, cur_i) != (uint8_t)13)) {
            cur_i = batt_add_i64(cur_i, INT64_C(1));
        }
        int64_t line_end = cur_i;
        if ((cur_i < close_line_start) && (batt_text_byte(src, cur_i) == (uint8_t)13)) {
            cur_i = batt_add_i64(cur_i, INT64_C(2));
        } else if ((cur_i < close_line_start) && (batt_text_byte(src, cur_i) == (uint8_t)10)) {
            cur_i = batt_add_i64(cur_i, INT64_C(1));
        }
        int64_t ws_end = _batt_call_fn_batt_m_batt_lang__lexer_fn_skip_ws_inline(arena, src, line_start, __FILE__, __LINE__);
        if (ws_end < line_end) {
            if (!_batt_call_fn_batt_m_batt_lang__lexer_fn_has_prefix_at(arena, src, line_start, indent_prefix, __FILE__, __LINE__)) {
                return (batt_m_batt_lang__lexer_StrScanRes){
                    .ok = false,
                    .hit_interp = false,
                    .lit = BATT_TEXT(""),
                    .next_i = cur_i,
                    .next_line = cur_line,
                    .next_col = INT64_C(1),
                    .err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, cur_line, INT64_C(1), __FILE__, __LINE__), BATT_TEXT("multiline string line has insufficient indentation")),
                };
            }
            batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_sub(src, batt_add_i64(line_start, indent_len), true, line_end));
        }
        has_prev_line = true;
        cur_line = batt_add_i64(cur_line, INT64_C(1));
    }
    return (batt_m_batt_lang__lexer_StrScanRes){
        .ok = true,
        .hit_interp = false,
        .lit = batt_m_util__strbuf_StrBuf_to_text(arena, b),
        .next_i = end_i,
        .next_line = end_line,
        .next_col = end_col,
        .err = batt_m_util__diag_make(arena, tok_pos, BATT_TEXT("")),
    };
}

static batt_m_batt_lang__lexer_StrScanRes batt_m_batt_lang__lexer_fn_scan_multiline_part(batt_arena *arena, batt_text filename, batt_text src, int64_t start_i, int64_t start_line, int64_t start_col, batt_m_util__diag_Pos tok_pos, batt_text indent_prefix, bool init_at_line_start, bool init_has_prev_line) {
    int64_t n = batt_text_len(src);
    int64_t indent_len = batt_text_len(indent_prefix);
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(64), __FILE__, __LINE__);
    int64_t i = start_i;
    int64_t line = start_line;
    int64_t col = start_col;
    bool at_line_start = init_at_line_start;
    bool has_prev_line = init_has_prev_line;
    while (i < n) {
        if (at_line_start) {
            int64_t ws_end = _batt_call_fn_batt_m_batt_lang__lexer_fn_skip_ws_inline(arena, src, i, __FILE__, __LINE__);
            if (_batt_call_fn_batt_m_batt_lang__lexer_fn_is_triple_at(arena, src, ws_end, (uint8_t)34, __FILE__, __LINE__)) {
                return (batt_m_batt_lang__lexer_StrScanRes){
                    .ok = true,
                    .hit_interp = false,
                    .lit = batt_m_util__strbuf_StrBuf_to_text(arena, b),
                    .next_i = batt_add_i64(ws_end, INT64_C(3)),
                    .next_line = line,
                    .next_col = batt_add_i64((batt_sub_i64(ws_end, i)), INT64_C(4)),
                    .err = batt_m_util__diag_make(arena, tok_pos, BATT_TEXT("")),
                };
            }
            if (has_prev_line) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
            }
            if ((ws_end < n) && (batt_text_byte(src, ws_end) == (uint8_t)10)) {
                i = batt_add_i64(ws_end, INT64_C(1));
                line = batt_add_i64(line, INT64_C(1));
                col = INT64_C(1);
                has_prev_line = true;
                continue;
            }
            if ((((ws_end < n) && (batt_text_byte(src, ws_end) == (uint8_t)13)) && (batt_add_i64(ws_end, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(ws_end, INT64_C(1))) == (uint8_t)10)) {
                i = batt_add_i64(ws_end, INT64_C(2));
                line = batt_add_i64(line, INT64_C(1));
                col = INT64_C(1);
                has_prev_line = true;
                continue;
            }
            if (ws_end >= n) {
                return (batt_m_batt_lang__lexer_StrScanRes){
                    .ok = false,
                    .hit_interp = false,
                    .lit = BATT_TEXT(""),
                    .next_i = n,
                    .next_line = line,
                    .next_col = col,
                    .err = batt_m_util__diag_make(arena, tok_pos, BATT_TEXT("unterminated multiline string literal")),
                };
            }
            if (!_batt_call_fn_batt_m_batt_lang__lexer_fn_has_prefix_at(arena, src, i, indent_prefix, __FILE__, __LINE__)) {
                return (batt_m_batt_lang__lexer_StrScanRes){
                    .ok = false,
                    .hit_interp = false,
                    .lit = BATT_TEXT(""),
                    .next_i = i,
                    .next_line = line,
                    .next_col = INT64_C(1),
                    .err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line, INT64_C(1), __FILE__, __LINE__), BATT_TEXT("multiline string line has insufficient indentation")),
                };
            }
            i = batt_add_i64(i, indent_len);
            col = batt_add_i64(INT64_C(1), indent_len);
            at_line_start = false;
            continue;
        }
        uint8_t sc = batt_text_byte(src, i);
        if (sc == (uint8_t)10) {
            i = batt_add_i64(i, INT64_C(1));
            line = batt_add_i64(line, INT64_C(1));
            col = INT64_C(1);
            at_line_start = true;
            has_prev_line = true;
            continue;
        }
        if (sc == (uint8_t)13) {
            if ((batt_add_i64(i, INT64_C(1)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)10)) {
                i = batt_add_i64(i, INT64_C(2));
                line = batt_add_i64(line, INT64_C(1));
                col = INT64_C(1);
                at_line_start = true;
                has_prev_line = true;
                continue;
            }
            return (batt_m_batt_lang__lexer_StrScanRes){
                .ok = false,
                .hit_interp = false,
                .lit = BATT_TEXT(""),
                .next_i = i,
                .next_line = line,
                .next_col = col,
                .err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line, col, __FILE__, __LINE__), BATT_TEXT("standalone CR is not allowed")),
            };
        }
        if (((sc == (uint8_t)35) && (batt_add_i64(i, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)123)) {
            return (batt_m_batt_lang__lexer_StrScanRes){
                .ok = true,
                .hit_interp = true,
                .lit = batt_m_util__strbuf_StrBuf_to_text(arena, b),
                .next_i = batt_add_i64(i, INT64_C(2)),
                .next_line = line,
                .next_col = batt_add_i64(col, INT64_C(2)),
                .err = batt_m_util__diag_make(arena, tok_pos, BATT_TEXT("")),
            };
        }
        if (sc == (uint8_t)92) {
            i = batt_add_i64(i, INT64_C(1));
            col = batt_add_i64(col, INT64_C(1));
            if (i >= n) {
                return (batt_m_batt_lang__lexer_StrScanRes){
                    .ok = false,
                    .hit_interp = false,
                    .lit = BATT_TEXT(""),
                    .next_i = i,
                    .next_line = line,
                    .next_col = col,
                    .err = batt_m_util__diag_make(arena, tok_pos, BATT_TEXT("unterminated multiline string literal")),
                };
            }
            uint8_t esc = batt_text_byte(src, i);
            if (esc == (uint8_t)110) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
            } else if (esc == (uint8_t)114) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)13);
            } else if (esc == (uint8_t)116) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)9);
            } else if (esc == (uint8_t)92) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)92);
            } else if (esc == (uint8_t)34) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)34);
            } else if (esc == (uint8_t)35) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)35);
            } else if (esc == (uint8_t)48) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)0);
            } else {
                return (batt_m_batt_lang__lexer_StrScanRes){
                    .ok = false,
                    .hit_interp = false,
                    .lit = BATT_TEXT(""),
                    .next_i = i,
                    .next_line = line,
                    .next_col = col,
                    .err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line, col, __FILE__, __LINE__), BATT_TEXT("invalid string escape")),
                };
            }
            i = batt_add_i64(i, INT64_C(1));
            col = batt_add_i64(col, INT64_C(1));
            continue;
        }
        int64_t step = _batt_call_fn_batt_m_batt_lang__lexer_fn_utf8_seq_len(arena, src, i, __FILE__, __LINE__);
        {
            int64_t _batt_e_0 = step;
            for (int64_t k = INT64_C(0); k < _batt_e_0; k++) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, batt_text_byte(src, batt_add_i64(i, k)));
            }
        }
        i = batt_add_i64(i, step);
        col = batt_add_i64(col, INT64_C(1));
    }
    return (batt_m_batt_lang__lexer_StrScanRes){
        .ok = false,
        .hit_interp = false,
        .lit = BATT_TEXT(""),
        .next_i = i,
        .next_line = line,
        .next_col = col,
        .err = batt_m_util__diag_make(arena, tok_pos, BATT_TEXT("unterminated multiline string literal")),
    };
}

static batt_m_batt_lang__lexer_StrScanRes batt_m_batt_lang__lexer_fn_scan_string_part(batt_arena *arena, batt_text filename, batt_text src, int64_t start_i, int64_t line, int64_t start_col, batt_m_util__diag_Pos tok_pos) {
    int64_t n = batt_text_len(src);
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(32), __FILE__, __LINE__);
    int64_t i = start_i;
    int64_t col = start_col;
    while (i < n) {
        uint8_t sc = batt_text_byte(src, i);
        if (sc == (uint8_t)34) {
            return (batt_m_batt_lang__lexer_StrScanRes){
                .ok = true,
                .hit_interp = false,
                .lit = batt_m_util__strbuf_StrBuf_to_text(arena, b),
                .next_i = batt_add_i64(i, INT64_C(1)),
                .next_line = line,
                .next_col = batt_add_i64(col, INT64_C(1)),
                .err = batt_m_util__diag_make(arena, tok_pos, BATT_TEXT("")),
            };
        }
        if (((sc == (uint8_t)35) && (batt_add_i64(i, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == (uint8_t)123)) {
            return (batt_m_batt_lang__lexer_StrScanRes){
                .ok = true,
                .hit_interp = true,
                .lit = batt_m_util__strbuf_StrBuf_to_text(arena, b),
                .next_i = batt_add_i64(i, INT64_C(2)),
                .next_line = line,
                .next_col = batt_add_i64(col, INT64_C(2)),
                .err = batt_m_util__diag_make(arena, tok_pos, BATT_TEXT("")),
            };
        }
        if (sc == (uint8_t)92) {
            i = batt_add_i64(i, INT64_C(1));
            col = batt_add_i64(col, INT64_C(1));
            if (i >= n) {
                return (batt_m_batt_lang__lexer_StrScanRes){
                    .ok = false,
                    .hit_interp = false,
                    .lit = BATT_TEXT(""),
                    .next_i = i,
                    .next_line = line,
                    .next_col = col,
                    .err = batt_m_util__diag_make(arena, tok_pos, BATT_TEXT("unterminated string literal")),
                };
            }
            uint8_t esc = batt_text_byte(src, i);
            if (esc == (uint8_t)110) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
            } else if (esc == (uint8_t)114) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)13);
            } else if (esc == (uint8_t)116) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)9);
            } else if (esc == (uint8_t)92) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)92);
            } else if (esc == (uint8_t)34) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)34);
            } else if (esc == (uint8_t)35) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)35);
            } else if (esc == (uint8_t)48) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)0);
            } else {
                return (batt_m_batt_lang__lexer_StrScanRes){
                    .ok = false,
                    .hit_interp = false,
                    .lit = BATT_TEXT(""),
                    .next_i = i,
                    .next_line = line,
                    .next_col = col,
                    .err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line, col, __FILE__, __LINE__), BATT_TEXT("invalid string escape")),
                };
            }
            i = batt_add_i64(i, INT64_C(1));
            col = batt_add_i64(col, INT64_C(1));
            continue;
        }
        if ((sc == (uint8_t)10) || (sc == (uint8_t)13)) {
            return (batt_m_batt_lang__lexer_StrScanRes){
                .ok = false,
                .hit_interp = false,
                .lit = BATT_TEXT(""),
                .next_i = i,
                .next_line = line,
                .next_col = col,
                .err = batt_m_util__diag_make(arena, tok_pos, BATT_TEXT("unterminated string literal")),
            };
        }
        int64_t step = _batt_call_fn_batt_m_batt_lang__lexer_fn_utf8_seq_len(arena, src, i, __FILE__, __LINE__);
        {
            int64_t _batt_e_0 = step;
            for (int64_t k = INT64_C(0); k < _batt_e_0; k++) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, batt_text_byte(src, batt_add_i64(i, k)));
            }
        }
        i = batt_add_i64(i, step);
        col = batt_add_i64(col, INT64_C(1));
    }
    return (batt_m_batt_lang__lexer_StrScanRes){
        .ok = false,
        .hit_interp = false,
        .lit = BATT_TEXT(""),
        .next_i = i,
        .next_line = line,
        .next_col = col,
        .err = batt_m_util__diag_make(arena, tok_pos, BATT_TEXT("unterminated string literal")),
    };
}

static bool batt_m_batt_lang__lexer_fn_starts_c_number(batt_arena *arena, batt_text src, int64_t i) {
    if (batt_text_byte(src, i) == (uint8_t)46) {
        return ((batt_add_i64(i, INT64_C(1)) < batt_text_len(src)) && batt_m_batt_lang__lexer_fn_is_digit(arena, batt_text_byte(src, batt_add_i64(i, INT64_C(1)))));
    }
    return batt_m_batt_lang__lexer_fn_is_digit(arena, batt_text_byte(src, i));
}

static int64_t batt_m_batt_lang__lexer_fn_c_word_end(batt_arena *arena, batt_text src, int64_t i) {
    int64_t n = batt_text_len(src);
    bool is_number = !batt_m_batt_lang__lexer_fn_is_letter(arena, batt_text_byte(src, i));
    int64_t j = batt_add_i64(i, INT64_C(1));
    while (j < n) {
        uint8_t c = batt_text_byte(src, j);
        uint8_t prev = batt_text_byte(src, batt_sub_i64(j, INT64_C(1)));
        bool more = ((batt_add_i64(j, INT64_C(1)) < n) && (batt_m_batt_lang__lexer_fn_is_letter(arena, batt_text_byte(src, batt_add_i64(j, INT64_C(1)))) || batt_m_batt_lang__lexer_fn_is_digit(arena, batt_text_byte(src, batt_add_i64(j, INT64_C(1))))));
        bool signed_ = (((c == (uint8_t)43) || (c == (uint8_t)45)) && ((((prev == (uint8_t)101) || (prev == (uint8_t)69)) || (prev == (uint8_t)112)) || (prev == (uint8_t)80)));
        if ((!batt_m_batt_lang__lexer_fn_is_letter(arena, c) && !batt_m_batt_lang__lexer_fn_is_digit(arena, c)) && !(is_number && (((c == (uint8_t)46) || signed_) || ((c == (uint8_t)39) && more)))) {
            break;
        }
        j = batt_add_i64(j, INT64_C(1));
    }
    {
        int64_t _batt_result = j;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((_batt_result > i), "ensures failed: c_word_end");
#endif
        return _batt_result;
    }
}
