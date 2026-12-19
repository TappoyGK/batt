#pragma once
#include "_batt_plat.h"
#include "mod_batt_lang__ast.h"
#include "mod_util__diag.h"

typedef struct batt_m_batt_lang__parser_ParseSourceResult batt_m_batt_lang__parser_ParseSourceResult;
typedef struct batt_m_batt_lang__parser_ParseHeaderResult batt_m_batt_lang__parser_ParseHeaderResult;
typedef struct batt_m_batt_lang__parser_ParsePlatformResult batt_m_batt_lang__parser_ParsePlatformResult;
typedef struct batt_m_batt_lang__parser_ParseEffectResult batt_m_batt_lang__parser_ParseEffectResult;
BATT_DECLARE_SLICE(m_batt_lang__parser_ParseSourceResult, batt_m_batt_lang__parser_ParseSourceResult)
BATT_DECLARE_SLICE(m_batt_lang__parser_ParseHeaderResult, batt_m_batt_lang__parser_ParseHeaderResult)
BATT_DECLARE_SLICE(m_batt_lang__parser_ParsePlatformResult, batt_m_batt_lang__parser_ParsePlatformResult)
BATT_DECLARE_SLICE(m_batt_lang__parser_ParseEffectResult, batt_m_batt_lang__parser_ParseEffectResult)
typedef enum batt_m_batt_lang__parser_ParseSourceResult_tag : int32_t {
    batt_m_batt_lang__parser_ParseSourceResult_tag_Ok = 0,
    batt_m_batt_lang__parser_ParseSourceResult_tag_Err = 1,
} batt_m_batt_lang__parser_ParseSourceResult_tag;
struct batt_m_batt_lang__parser_ParseSourceResult {
    batt_m_batt_lang__parser_ParseSourceResult_tag tag;
    union {
        batt_m_batt_lang__ast_SourceFile Ok;
        batt_m_util__diag_Diag Err;
    } data;
};
typedef enum batt_m_batt_lang__parser_ParseHeaderResult_tag : int32_t {
    batt_m_batt_lang__parser_ParseHeaderResult_tag_Ok = 0,
    batt_m_batt_lang__parser_ParseHeaderResult_tag_Err = 1,
} batt_m_batt_lang__parser_ParseHeaderResult_tag;
struct batt_m_batt_lang__parser_ParseHeaderResult {
    batt_m_batt_lang__parser_ParseHeaderResult_tag tag;
    union {
        batt_m_batt_lang__ast_HeaderFile Ok;
        batt_m_util__diag_Diag Err;
    } data;
};
typedef enum batt_m_batt_lang__parser_ParsePlatformResult_tag : int32_t {
    batt_m_batt_lang__parser_ParsePlatformResult_tag_Ok = 0,
    batt_m_batt_lang__parser_ParsePlatformResult_tag_Err = 1,
} batt_m_batt_lang__parser_ParsePlatformResult_tag;
struct batt_m_batt_lang__parser_ParsePlatformResult {
    batt_m_batt_lang__parser_ParsePlatformResult_tag tag;
    union {
        batt_m_batt_lang__ast_PlatformFile Ok;
        batt_m_util__diag_Diag Err;
    } data;
};
typedef enum batt_m_batt_lang__parser_ParseEffectResult_tag : int32_t {
    batt_m_batt_lang__parser_ParseEffectResult_tag_Ok = 0,
    batt_m_batt_lang__parser_ParseEffectResult_tag_Err = 1,
} batt_m_batt_lang__parser_ParseEffectResult_tag;
struct batt_m_batt_lang__parser_ParseEffectResult {
    batt_m_batt_lang__parser_ParseEffectResult_tag tag;
    union {
        batt_m_batt_lang__ast_EffectFile Ok;
        batt_m_util__diag_Diag Err;
    } data;
};
BATT_DEFINE_SLICE_OPS(m_batt_lang__parser_ParseSourceResult, batt_m_batt_lang__parser_ParseSourceResult)
BATT_DEFINE_SLICE_OPS(m_batt_lang__parser_ParseHeaderResult, batt_m_batt_lang__parser_ParseHeaderResult)
BATT_DEFINE_SLICE_OPS(m_batt_lang__parser_ParsePlatformResult, batt_m_batt_lang__parser_ParsePlatformResult)
BATT_DEFINE_SLICE_OPS(m_batt_lang__parser_ParseEffectResult, batt_m_batt_lang__parser_ParseEffectResult)

extern batt_m_batt_lang__parser_ParseSourceResult batt_m_batt_lang__parser_parse_source(batt_arena *arena, batt_text filename, batt_text src);
extern batt_m_batt_lang__parser_ParseHeaderResult batt_m_batt_lang__parser_parse_header(batt_arena *arena, batt_text filename, batt_text src);
extern batt_m_batt_lang__parser_ParsePlatformResult batt_m_batt_lang__parser_parse_platform(batt_arena *arena, batt_text filename, batt_text src);
extern batt_m_batt_lang__parser_ParseEffectResult batt_m_batt_lang__parser_parse_effect(batt_arena *arena, batt_text filename, batt_text src);

