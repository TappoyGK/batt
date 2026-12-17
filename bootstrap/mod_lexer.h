#pragma once
#include "_batt_plat.h"
#include "mod_diag.h"
#include "mod_token.h"

typedef struct batt_m_lexer_LexResult batt_m_lexer_LexResult;
BATT_DECLARE_SLICE(m_lexer_LexResult, batt_m_lexer_LexResult)
typedef enum batt_m_lexer_LexResult_tag : int32_t {
    batt_m_lexer_LexResult_tag_Ok = 0,
    batt_m_lexer_LexResult_tag_Err = 1,
} batt_m_lexer_LexResult_tag;
struct batt_m_lexer_LexResult {
    batt_m_lexer_LexResult_tag tag;
    union {
        batt_slice_m_token_Token Ok;
        batt_m_diag_Diag Err;
    } data;
};

extern batt_m_lexer_LexResult batt_m_lexer_lex(batt_arena *arena, batt_text filename, batt_text src);
extern bool batt_m_lexer_is_valid_utf8(batt_arena *arena, batt_text s);

