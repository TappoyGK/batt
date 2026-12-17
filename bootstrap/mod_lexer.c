#include "_batt_plat.h"
#include "mod_lexer.h"
#include "mod_diag.h"
#include "mod_token.h"
#include "mod_strbuf.h"

typedef struct batt_m_lexer_TokenList batt_m_lexer_TokenList;
typedef struct batt_m_lexer_StrScanRes batt_m_lexer_StrScanRes;
BATT_DECLARE_SLICE(m_lexer_TokenList, batt_m_lexer_TokenList)
BATT_DECLARE_SLICE(m_lexer_StrScanRes, batt_m_lexer_StrScanRes)
struct batt_m_lexer_TokenList {
    batt_mut_slice_m_token_Token data;
    int64_t used;
};
struct batt_m_lexer_StrScanRes {
    bool ok;
    bool hit_interp;
    batt_text lit;
    int64_t next_i;
    int64_t next_col;
    batt_m_diag_Diag err;
};

static batt_m_lexer_TokenList batt_m_lexer_fn_make_token_list(batt_arena *arena, int64_t cap);
static void batt_m_lexer_TokenList_push(batt_arena *arena, batt_m_lexer_TokenList *self, batt_m_token_Token t);
static bool batt_m_lexer_fn_is_letter(batt_arena *arena, uint8_t b);
static bool batt_m_lexer_fn_is_digit(batt_arena *arena, uint8_t b);
static int64_t batt_m_lexer_fn_utf8_seq_len(batt_arena *arena, batt_text s, int64_t i);
static bool batt_m_lexer_fn_is_valid_utf8(batt_arena *arena, batt_text s);
static batt_text batt_m_lexer_fn_single_byte_text(batt_arena *arena, uint8_t b);
static batt_m_lexer_StrScanRes batt_m_lexer_fn_scan_string_part(batt_arena *arena, batt_text filename, batt_text src, int64_t start_i, int64_t line, int64_t start_col, batt_m_diag_Pos tok_pos);

#ifndef _BATT_OP_mut_sub_m_token_Token
#define _BATT_OP_mut_sub_m_token_Token
BATT_DEFINE_MUT_SLICE_SUB(m_token_Token, batt_m_token_Token)
#endif
#ifndef _BATT_OP_as_ro_m_token_Token
#define _BATT_OP_as_ro_m_token_Token
BATT_DEFINE_SLICE_AS_RO(m_token_Token, batt_m_token_Token)
#endif
#ifndef _BATT_OP_new_fill_m_token_Token
#define _BATT_OP_new_fill_m_token_Token
BATT_DEFINE_NEW_SLICE_FILL(m_token_Token, batt_m_token_Token)
#endif
#ifndef _BATT_OP_mut_get_m_token_Token
#define _BATT_OP_mut_get_m_token_Token
BATT_DEFINE_MUT_SLICE_GET(m_token_Token, batt_m_token_Token)
#endif
#ifndef _BATT_OP_mut_set_m_token_Token
#define _BATT_OP_mut_set_m_token_Token
BATT_DEFINE_MUT_SLICE_SET(m_token_Token, batt_m_token_Token)
#endif

batt_m_lexer_LexResult batt_m_lexer_lex(batt_arena *arena, batt_text filename, batt_text src) {
    (void)arena;
    if (!(batt_m_lexer_fn_is_valid_utf8(arena, src))) {
        return ((batt_m_lexer_LexResult){ .tag = batt_m_lexer_LexResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0)), BATT_TEXT("source code must be valid UTF-8")) } });
    }
    int64_t n = batt_text_len(src);
    batt_m_lexer_TokenList tokens = batt_m_lexer_fn_make_token_list(arena, INT64_C(128));
    int64_t line = INT64_C(1);
    int64_t col = INT64_C(1);
    int64_t i = INT64_C(0);
    bool line_has_token = false;
    batt_mut_slice_i64 interp_braces = _batt_new_slice_fill_i64(arena, INT64_C(0), INT64_C(16), __FILE__, __LINE__);
    int64_t interp_depth = INT64_C(0);
    while (i < n) {
        uint8_t ch = batt_text_byte(src, i);
        if ((ch == ((uint8_t)32)) || (ch == ((uint8_t)9))) {
            i = batt_add_i64(i, INT64_C(1));
            col = batt_add_i64(col, INT64_C(1));
            continue;
        }
        if ((ch == ((uint8_t)10)) || ((((ch == ((uint8_t)13)) && (batt_add_i64(i, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == ((uint8_t)10))))) {
            if (line_has_token) {
                batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Newline, .lit = batt_m_lexer_fn_single_byte_text(arena, ((uint8_t)10)), .pos = batt_m_diag_make_pos(arena, filename, line, col) }));
                line_has_token = false;
            }
            if (ch == ((uint8_t)13)) {
                i = batt_add_i64(i, INT64_C(2));
            } else {
                i = batt_add_i64(i, INT64_C(1));
            }
            line = batt_add_i64(line, INT64_C(1));
            col = INT64_C(1);
            continue;
        }
        if (ch == ((uint8_t)13)) {
            return ((batt_m_lexer_LexResult){ .tag = batt_m_lexer_LexResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, line, col), BATT_TEXT("standalone CR is not allowed")) } });
        }
        if (((ch == ((uint8_t)47)) && (batt_add_i64(i, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == ((uint8_t)47))) {
            while (((i < n) && (batt_text_byte(src, i) != ((uint8_t)10))) && (batt_text_byte(src, i) != ((uint8_t)13))) {
                int64_t step = batt_m_lexer_fn_utf8_seq_len(arena, src, i);
                i = batt_add_i64(i, step);
                col = batt_add_i64(col, INT64_C(1));
            }
            continue;
        }
        batt_m_diag_Pos p = batt_m_diag_make_pos(arena, filename, line, col);
        if (batt_m_lexer_fn_is_letter(arena, ch)) {
            int64_t start = i;
            while ((i < n) && ((batt_m_lexer_fn_is_letter(arena, batt_text_byte(src, i)) || batt_m_lexer_fn_is_digit(arena, batt_text_byte(src, i))))) {
                i = batt_add_i64(i, INT64_C(1));
                col = batt_add_i64(col, INT64_C(1));
            }
            batt_text lit = batt_text_sub(src, start, true, i);
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_lookup_ident(arena, lit), .lit = lit, .pos = p }));
            line_has_token = true;
            continue;
        }
        if (batt_m_lexer_fn_is_digit(arena, ch)) {
            int64_t start = i;
            while ((i < n) && batt_m_lexer_fn_is_digit(arena, batt_text_byte(src, i))) {
                i = batt_add_i64(i, INT64_C(1));
                col = batt_add_i64(col, INT64_C(1));
            }
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Decimal, .lit = batt_text_sub(src, start, true, i), .pos = p }));
            line_has_token = true;
            continue;
        }
        if (ch == ((uint8_t)39)) {
            i = batt_add_i64(i, INT64_C(1));
            col = batt_add_i64(col, INT64_C(1));
            if (i >= n) {
                return ((batt_m_lexer_LexResult){ .tag = batt_m_lexer_LexResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, p, BATT_TEXT("unterminated byte literal")) } });
            }
            uint8_t val = ((uint8_t)0);
            if (batt_text_byte(src, i) == ((uint8_t)92)) {
                i = batt_add_i64(i, INT64_C(1));
                col = batt_add_i64(col, INT64_C(1));
                if (i >= n) {
                    return ((batt_m_lexer_LexResult){ .tag = batt_m_lexer_LexResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, p, BATT_TEXT("unterminated byte literal")) } });
                }
                uint8_t esc = batt_text_byte(src, i);
                if (esc == ((uint8_t)110)) {
                    val = ((uint8_t)10);
                } else if (esc == ((uint8_t)114)) {
                    val = ((uint8_t)13);
                } else if (esc == ((uint8_t)116)) {
                    val = ((uint8_t)9);
                } else if (esc == ((uint8_t)92)) {
                    val = ((uint8_t)92);
                } else if (esc == ((uint8_t)39)) {
                    val = ((uint8_t)39);
                } else if (esc == ((uint8_t)48)) {
                    val = ((uint8_t)0);
                } else {
                    return ((batt_m_lexer_LexResult){ .tag = batt_m_lexer_LexResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, line, col), BATT_TEXT("invalid byte escape")) } });
                }
                i = batt_add_i64(i, INT64_C(1));
                col = batt_add_i64(col, INT64_C(1));
            } else {
                uint8_t b = batt_text_byte(src, i);
                int64_t bv = batt_u8_to_i64(b);
                if (((bv < INT64_C(32)) || (bv > INT64_C(126))) || (b == ((uint8_t)39))) {
                    return ((batt_m_lexer_LexResult){ .tag = batt_m_lexer_LexResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, p, BATT_TEXT("invalid byte literal")) } });
                }
                val = b;
                i = batt_add_i64(i, INT64_C(1));
                col = batt_add_i64(col, INT64_C(1));
            }
            if ((i >= n) || (batt_text_byte(src, i) != ((uint8_t)39))) {
                return ((batt_m_lexer_LexResult){ .tag = batt_m_lexer_LexResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, p, BATT_TEXT("unterminated byte literal")) } });
            }
            i = batt_add_i64(i, INT64_C(1));
            col = batt_add_i64(col, INT64_C(1));
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Byte, .lit = batt_m_lexer_fn_single_byte_text(arena, val), .pos = p }));
            line_has_token = true;
            continue;
        }
        if (ch == ((uint8_t)34)) {
            batt_m_lexer_StrScanRes sr = batt_m_lexer_fn_scan_string_part(arena, filename, src, batt_add_i64(i, INT64_C(1)), line, batt_add_i64(col, INT64_C(1)), p);
            if (!((sr.ok))) {
                return ((batt_m_lexer_LexResult){ .tag = batt_m_lexer_LexResult_tag_Err, .data = { .Err = (sr.err) } });
            }
            i = (sr.next_i);
            col = (sr.next_col);
            if (sr.hit_interp) {
                if (interp_depth == ((int64_t)(interp_braces).len)) {
                    int64_t nc = batt_mul_i64(((int64_t)(interp_braces).len), INT64_C(2));
                    batt_mut_slice_i64 next_ib = _batt_new_slice_fill_i64(arena, INT64_C(0), nc, __FILE__, __LINE__);
                    int64_t k = INT64_C(0);
                    while (k < interp_depth) {
                        _batt_mut_slice_set_i64(next_ib, k, _batt_mut_slice_get_i64(interp_braces, k, __FILE__, __LINE__), __FILE__, __LINE__);
                        k = batt_add_i64(k, INT64_C(1));
                    }
                    interp_braces = next_ib;
                }
                _batt_mut_slice_set_i64(interp_braces, interp_depth, INT64_C(0), __FILE__, __LINE__);
                interp_depth = batt_add_i64(interp_depth, INT64_C(1));
                batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_InterpStart, .lit = (sr.lit), .pos = p }));
            } else {
                batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_String, .lit = (sr.lit), .pos = p }));
            }
            line_has_token = true;
            continue;
        }
        if (ch == ((uint8_t)43)) {
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Plus, .lit = BATT_TEXT("+"), .pos = p }));
        } else if (ch == ((uint8_t)45)) {
            if ((batt_add_i64(i, INT64_C(1)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == ((uint8_t)62))) {
                batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Arrow, .lit = BATT_TEXT("->"), .pos = p }));
                i = batt_add_i64(i, INT64_C(2));
                col = batt_add_i64(col, INT64_C(2));
                line_has_token = true;
                continue;
            }
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Minus, .lit = BATT_TEXT("-"), .pos = p }));
        } else if (ch == ((uint8_t)42)) {
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Star, .lit = BATT_TEXT("*"), .pos = p }));
        } else if (ch == ((uint8_t)47)) {
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Slash, .lit = BATT_TEXT("/"), .pos = p }));
        } else if (ch == ((uint8_t)37)) {
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Percent, .lit = BATT_TEXT("%"), .pos = p }));
        } else if (ch == ((uint8_t)33)) {
            if ((batt_add_i64(i, INT64_C(1)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == ((uint8_t)61))) {
                batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Neq, .lit = BATT_TEXT("!="), .pos = p }));
                i = batt_add_i64(i, INT64_C(2));
                col = batt_add_i64(col, INT64_C(2));
                line_has_token = true;
                continue;
            }
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Bang, .lit = BATT_TEXT("!"), .pos = p }));
        } else if (ch == ((uint8_t)61)) {
            if ((batt_add_i64(i, INT64_C(1)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == ((uint8_t)61))) {
                batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Eq, .lit = BATT_TEXT("=="), .pos = p }));
                i = batt_add_i64(i, INT64_C(2));
                col = batt_add_i64(col, INT64_C(2));
                line_has_token = true;
                continue;
            }
            if ((batt_add_i64(i, INT64_C(1)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == ((uint8_t)62))) {
                batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_FatArrow, .lit = BATT_TEXT("=>"), .pos = p }));
                i = batt_add_i64(i, INT64_C(2));
                col = batt_add_i64(col, INT64_C(2));
                line_has_token = true;
                continue;
            }
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Assign, .lit = BATT_TEXT("="), .pos = p }));
        } else if (ch == ((uint8_t)60)) {
            if ((batt_add_i64(i, INT64_C(1)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == ((uint8_t)61))) {
                batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Le, .lit = BATT_TEXT("<="), .pos = p }));
                i = batt_add_i64(i, INT64_C(2));
                col = batt_add_i64(col, INT64_C(2));
                line_has_token = true;
                continue;
            }
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Lt, .lit = BATT_TEXT("<"), .pos = p }));
        } else if (ch == ((uint8_t)62)) {
            if ((batt_add_i64(i, INT64_C(1)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == ((uint8_t)61))) {
                batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Ge, .lit = BATT_TEXT(">="), .pos = p }));
                i = batt_add_i64(i, INT64_C(2));
                col = batt_add_i64(col, INT64_C(2));
                line_has_token = true;
                continue;
            }
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Gt, .lit = BATT_TEXT(">"), .pos = p }));
        } else if (ch == ((uint8_t)38)) {
            if ((batt_add_i64(i, INT64_C(1)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == ((uint8_t)38))) {
                batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_And, .lit = BATT_TEXT("&&"), .pos = p }));
                i = batt_add_i64(i, INT64_C(2));
                col = batt_add_i64(col, INT64_C(2));
                line_has_token = true;
                continue;
            }
            return ((batt_m_lexer_LexResult){ .tag = batt_m_lexer_LexResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, p, BATT_TEXT("unexpected character '&'")) } });
        } else if (ch == ((uint8_t)124)) {
            if ((batt_add_i64(i, INT64_C(1)) < n) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == ((uint8_t)124))) {
                batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Or, .lit = BATT_TEXT("||"), .pos = p }));
                i = batt_add_i64(i, INT64_C(2));
                col = batt_add_i64(col, INT64_C(2));
                line_has_token = true;
                continue;
            }
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Pipe, .lit = BATT_TEXT("|"), .pos = p }));
        } else if (ch == ((uint8_t)46)) {
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Dot, .lit = BATT_TEXT("."), .pos = p }));
        } else if (ch == ((uint8_t)35)) {
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Hash, .lit = BATT_TEXT("#"), .pos = p }));
        } else if (ch == ((uint8_t)58)) {
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Colon, .lit = BATT_TEXT(":"), .pos = p }));
        } else if (ch == ((uint8_t)59)) {
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Semi, .lit = BATT_TEXT(";"), .pos = p }));
        } else if (ch == ((uint8_t)44)) {
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Comma, .lit = BATT_TEXT(","), .pos = p }));
        } else if (ch == ((uint8_t)40)) {
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_LParen, .lit = BATT_TEXT("("), .pos = p }));
        } else if (ch == ((uint8_t)41)) {
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_RParen, .lit = BATT_TEXT(")"), .pos = p }));
        } else if (ch == ((uint8_t)123)) {
            if (interp_depth > INT64_C(0)) {
                _batt_mut_slice_set_i64(interp_braces, batt_sub_i64(interp_depth, INT64_C(1)), batt_add_i64(_batt_mut_slice_get_i64(interp_braces, batt_sub_i64(interp_depth, INT64_C(1)), __FILE__, __LINE__), INT64_C(1)), __FILE__, __LINE__);
            }
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_LBrace, .lit = BATT_TEXT("{"), .pos = p }));
        } else if (ch == ((uint8_t)125)) {
            if (interp_depth > INT64_C(0)) {
                if (_batt_mut_slice_get_i64(interp_braces, batt_sub_i64(interp_depth, INT64_C(1)), __FILE__, __LINE__) > INT64_C(0)) {
                    _batt_mut_slice_set_i64(interp_braces, batt_sub_i64(interp_depth, INT64_C(1)), batt_sub_i64(_batt_mut_slice_get_i64(interp_braces, batt_sub_i64(interp_depth, INT64_C(1)), __FILE__, __LINE__), INT64_C(1)), __FILE__, __LINE__);
                    batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_RBrace, .lit = BATT_TEXT("}"), .pos = p }));
                } else {
                    interp_depth = batt_sub_i64(interp_depth, INT64_C(1));
                    batt_m_lexer_StrScanRes sr = batt_m_lexer_fn_scan_string_part(arena, filename, src, batt_add_i64(i, INT64_C(1)), line, batt_add_i64(col, INT64_C(1)), p);
                    if (!((sr.ok))) {
                        return ((batt_m_lexer_LexResult){ .tag = batt_m_lexer_LexResult_tag_Err, .data = { .Err = (sr.err) } });
                    }
                    i = (sr.next_i);
                    col = (sr.next_col);
                    if (sr.hit_interp) {
                        _batt_mut_slice_set_i64(interp_braces, interp_depth, INT64_C(0), __FILE__, __LINE__);
                        interp_depth = batt_add_i64(interp_depth, INT64_C(1));
                        batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_InterpMid, .lit = (sr.lit), .pos = p }));
                    } else {
                        batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_InterpEnd, .lit = (sr.lit), .pos = p }));
                    }
                    line_has_token = true;
                    continue;
                }
            } else {
                batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_RBrace, .lit = BATT_TEXT("}"), .pos = p }));
            }
        } else if (ch == ((uint8_t)91)) {
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_LBrack, .lit = BATT_TEXT("["), .pos = p }));
        } else if (ch == ((uint8_t)93)) {
            batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_RBrack, .lit = BATT_TEXT("]"), .pos = p }));
        } else {
            return ((batt_m_lexer_LexResult){ .tag = batt_m_lexer_LexResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, p, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unexpected character '"), batt_m_lexer_fn_single_byte_text(arena, ch), BATT_TEXT("'") }, 3)) } });
        }
        line_has_token = true;
        i = batt_add_i64(i, INT64_C(1));
        col = batt_add_i64(col, INT64_C(1));
    }
    if (line_has_token) {
        batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Newline, .lit = batt_m_lexer_fn_single_byte_text(arena, ((uint8_t)10)), .pos = batt_m_diag_make_pos(arena, filename, line, col) }));
    }
    batt_m_lexer_TokenList_push(arena, &(tokens), ((batt_m_token_Token){ .kind = batt_m_token_Kind_Eof, .lit = BATT_TEXT(""), .pos = batt_m_diag_make_pos(arena, filename, line, col) }));
    return ((batt_m_lexer_LexResult){ .tag = batt_m_lexer_LexResult_tag_Ok, .data = { .Ok = _batt_as_ro_slice_m_token_Token(_batt_mut_slice_sub_m_token_Token((tokens.data), INT64_C(0), true, (tokens.used), __FILE__, __LINE__)) } });
}

static batt_m_lexer_TokenList batt_m_lexer_fn_make_token_list(batt_arena *arena, int64_t cap) {
    (void)arena;
    batt_m_token_Token dummy = ((batt_m_token_Token){ .kind = batt_m_token_Kind_Eof, .lit = BATT_TEXT(""), .pos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)) });
    return ((batt_m_lexer_TokenList){ .data = _batt_new_slice_fill_m_token_Token(arena, dummy, cap, __FILE__, __LINE__), .used = INT64_C(0) });
}

static void batt_m_lexer_TokenList_push(batt_arena *arena, batt_m_lexer_TokenList *self, batt_m_token_Token t) {
    (void)arena;
    (void)self;
    if ((self->used) == ((int64_t)((self->data)).len)) {
        int64_t next_cap = batt_mul_i64(((int64_t)((self->data)).len), INT64_C(2));
        batt_m_token_Token dummy = ((batt_m_token_Token){ .kind = batt_m_token_Kind_Eof, .lit = BATT_TEXT(""), .pos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)) });
        batt_mut_slice_m_token_Token next_data = _batt_new_slice_fill_m_token_Token(arena, dummy, next_cap, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < (self->used)) {
            _batt_mut_slice_set_m_token_Token(next_data, i, _batt_mut_slice_get_m_token_Token((self->data), i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        self->data = next_data;
    }
    _batt_mut_slice_set_m_token_Token(self->data, (self->used), t, __FILE__, __LINE__);
    self->used = batt_add_i64((self->used), INT64_C(1));
}

static bool batt_m_lexer_fn_is_letter(batt_arena *arena, uint8_t b) {
    (void)arena;
    int64_t v = batt_u8_to_i64(b);
    return (((((v >= INT64_C(65)) && (v <= INT64_C(90)))) || (((v >= INT64_C(97)) && (v <= INT64_C(122))))) || (b == ((uint8_t)95)));
}

static bool batt_m_lexer_fn_is_digit(batt_arena *arena, uint8_t b) {
    (void)arena;
    int64_t v = batt_u8_to_i64(b);
    return ((v >= INT64_C(48)) && (v <= INT64_C(57)));
}

static int64_t batt_m_lexer_fn_utf8_seq_len(batt_arena *arena, batt_text s, int64_t i) {
    (void)arena;
    int64_t n = batt_text_len(s);
    if (i >= n) {
        return INT64_C(0);
    }
    int64_t b0 = batt_u8_to_i64(batt_text_byte(s, i));
    if (b0 < INT64_C(128)) {
        return INT64_C(1);
    }
    if ((b0 >= INT64_C(194)) && (b0 <= INT64_C(223))) {
        if (batt_add_i64(i, INT64_C(1)) >= n) {
            return INT64_C(0);
        }
        int64_t b1 = batt_u8_to_i64(batt_text_byte(s, batt_add_i64(i, INT64_C(1))));
        if ((b1 < INT64_C(128)) || (b1 > INT64_C(191))) {
            return INT64_C(0);
        }
        return INT64_C(2);
    }
    if ((b0 >= INT64_C(224)) && (b0 <= INT64_C(239))) {
        if (batt_add_i64(i, INT64_C(2)) >= n) {
            return INT64_C(0);
        }
        int64_t b1 = batt_u8_to_i64(batt_text_byte(s, batt_add_i64(i, INT64_C(1))));
        int64_t b2 = batt_u8_to_i64(batt_text_byte(s, batt_add_i64(i, INT64_C(2))));
        if ((b2 < INT64_C(128)) || (b2 > INT64_C(191))) {
            return INT64_C(0);
        }
        if ((b0 == INT64_C(224)) && (((b1 < INT64_C(160)) || (b1 > INT64_C(191))))) {
            return INT64_C(0);
        }
        if ((b0 == INT64_C(237)) && (((b1 < INT64_C(128)) || (b1 > INT64_C(159))))) {
            return INT64_C(0);
        }
        if (((b0 != INT64_C(224)) && (b0 != INT64_C(237))) && (((b1 < INT64_C(128)) || (b1 > INT64_C(191))))) {
            return INT64_C(0);
        }
        return INT64_C(3);
    }
    if ((b0 >= INT64_C(240)) && (b0 <= INT64_C(244))) {
        if (batt_add_i64(i, INT64_C(3)) >= n) {
            return INT64_C(0);
        }
        int64_t b1 = batt_u8_to_i64(batt_text_byte(s, batt_add_i64(i, INT64_C(1))));
        int64_t b2 = batt_u8_to_i64(batt_text_byte(s, batt_add_i64(i, INT64_C(2))));
        int64_t b3 = batt_u8_to_i64(batt_text_byte(s, batt_add_i64(i, INT64_C(3))));
        if ((((b2 < INT64_C(128)) || (b2 > INT64_C(191))) || (b3 < INT64_C(128))) || (b3 > INT64_C(191))) {
            return INT64_C(0);
        }
        if ((b0 == INT64_C(240)) && (((b1 < INT64_C(144)) || (b1 > INT64_C(191))))) {
            return INT64_C(0);
        }
        if ((b0 == INT64_C(244)) && (((b1 < INT64_C(128)) || (b1 > INT64_C(143))))) {
            return INT64_C(0);
        }
        if (((b0 != INT64_C(240)) && (b0 != INT64_C(244))) && (((b1 < INT64_C(128)) || (b1 > INT64_C(191))))) {
            return INT64_C(0);
        }
        return INT64_C(4);
    }
    return INT64_C(0);
}

static bool batt_m_lexer_fn_is_valid_utf8(batt_arena *arena, batt_text s) {
    (void)arena;
    int64_t n = batt_text_len(s);
    int64_t i = INT64_C(0);
    while (i < n) {
        int64_t step = batt_m_lexer_fn_utf8_seq_len(arena, s, i);
        if (step == INT64_C(0)) {
            return false;
        }
        i = batt_add_i64(i, step);
    }
    return true;
}

static batt_text batt_m_lexer_fn_single_byte_text(batt_arena *arena, uint8_t b) {
    (void)arena;
    batt_slice_u8 arr = _batt_as_ro_slice_u8(_batt_new_slice_copy_u8(arena, (const uint8_t[]){ b }, 1));
    return batt_u8_slice_to_text(arena, arr);
}

static batt_m_lexer_StrScanRes batt_m_lexer_fn_scan_string_part(batt_arena *arena, batt_text filename, batt_text src, int64_t start_i, int64_t line, int64_t start_col, batt_m_diag_Pos tok_pos) {
    (void)arena;
    int64_t n = batt_text_len(src);
    batt_m_strbuf_StrBuf b = _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(32), __FILE__, __LINE__);
    int64_t i = start_i;
    int64_t col = start_col;
    while (i < n) {
        uint8_t sc = batt_text_byte(src, i);
        if (sc == ((uint8_t)34)) {
            return ((batt_m_lexer_StrScanRes){ .ok = true, .hit_interp = false, .lit = batt_m_strbuf_StrBuf_to_text(arena, &(b)), .next_i = batt_add_i64(i, INT64_C(1)), .next_col = batt_add_i64(col, INT64_C(1)), .err = batt_m_diag_make(arena, tok_pos, BATT_TEXT("")) });
        }
        if (((sc == ((uint8_t)35)) && (batt_add_i64(i, INT64_C(1)) < n)) && (batt_text_byte(src, batt_add_i64(i, INT64_C(1))) == ((uint8_t)123))) {
            return ((batt_m_lexer_StrScanRes){ .ok = true, .hit_interp = true, .lit = batt_m_strbuf_StrBuf_to_text(arena, &(b)), .next_i = batt_add_i64(i, INT64_C(2)), .next_col = batt_add_i64(col, INT64_C(2)), .err = batt_m_diag_make(arena, tok_pos, BATT_TEXT("")) });
        }
        if (sc == ((uint8_t)92)) {
            i = batt_add_i64(i, INT64_C(1));
            col = batt_add_i64(col, INT64_C(1));
            if (i >= n) {
                return ((batt_m_lexer_StrScanRes){ .ok = false, .hit_interp = false, .lit = BATT_TEXT(""), .next_i = i, .next_col = col, .err = batt_m_diag_make(arena, tok_pos, BATT_TEXT("unterminated string literal")) });
            }
            uint8_t esc = batt_text_byte(src, i);
            if (esc == ((uint8_t)110)) {
                batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)10));
            } else if (esc == ((uint8_t)114)) {
                batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)13));
            } else if (esc == ((uint8_t)116)) {
                batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)9));
            } else if (esc == ((uint8_t)92)) {
                batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)92));
            } else if (esc == ((uint8_t)34)) {
                batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)34));
            } else if (esc == ((uint8_t)35)) {
                batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)35));
            } else if (esc == ((uint8_t)48)) {
                batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)0));
            } else {
                return ((batt_m_lexer_StrScanRes){ .ok = false, .hit_interp = false, .lit = BATT_TEXT(""), .next_i = i, .next_col = col, .err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, line, col), BATT_TEXT("invalid string escape")) });
            }
            i = batt_add_i64(i, INT64_C(1));
            col = batt_add_i64(col, INT64_C(1));
            continue;
        }
        if ((sc == ((uint8_t)10)) || (sc == ((uint8_t)13))) {
            return ((batt_m_lexer_StrScanRes){ .ok = false, .hit_interp = false, .lit = BATT_TEXT(""), .next_i = i, .next_col = col, .err = batt_m_diag_make(arena, tok_pos, BATT_TEXT("unterminated string literal")) });
        }
        int64_t step = batt_m_lexer_fn_utf8_seq_len(arena, src, i);
        int64_t k = INT64_C(0);
        while (k < step) {
            batt_m_strbuf_StrBuf_push_byte(arena, &(b), batt_text_byte(src, batt_add_i64(i, k)));
            k = batt_add_i64(k, INT64_C(1));
        }
        i = batt_add_i64(i, step);
        col = batt_add_i64(col, INT64_C(1));
    }
    return ((batt_m_lexer_StrScanRes){ .ok = false, .hit_interp = false, .lit = BATT_TEXT(""), .next_i = i, .next_col = col, .err = batt_m_diag_make(arena, tok_pos, BATT_TEXT("unterminated string literal")) });
}
