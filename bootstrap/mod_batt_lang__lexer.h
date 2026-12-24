#pragma once
#include "_batt_plat.h"
#include "mod_util__diag.h"
#include "mod_batt_lang__token.h"
#include "mod_util__paged_array__T_batt_lang__token_Token.h"

typedef struct batt_m_batt_lang__lexer_LexResult batt_m_batt_lang__lexer_LexResult;
BATT_DECLARE_SLICE(m_batt_lang__lexer_LexResult, batt_m_batt_lang__lexer_LexResult)
typedef enum batt_m_batt_lang__lexer_LexResult_tag : int32_t {
    batt_m_batt_lang__lexer_LexResult_tag_Ok = 0,
    batt_m_batt_lang__lexer_LexResult_tag_Err = 1,
} batt_m_batt_lang__lexer_LexResult_tag;
struct batt_m_batt_lang__lexer_LexResult {
    batt_m_batt_lang__lexer_LexResult_tag tag;
    union {
        const batt_m_util__paged_array__T_batt_lang__token_Token_PagedArray *Ok;
        batt_m_util__diag_Diag Err;
    } data;
};
BATT_DEFINE_SLICE_OPS(m_batt_lang__lexer_LexResult, batt_m_batt_lang__lexer_LexResult)

extern batt_m_batt_lang__lexer_LexResult batt_m_batt_lang__lexer_lex(batt_arena *arena, batt_text filename, batt_text src);
extern bool batt_m_batt_lang__lexer_is_valid_utf8(batt_arena *arena, batt_text s);

