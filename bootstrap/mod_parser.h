#pragma once
#include "_batt_plat.h"
#include "mod_ast.h"
#include "mod_diag.h"

typedef struct batt_m_parser_ParseSourceResult batt_m_parser_ParseSourceResult;
typedef struct batt_m_parser_ParseHeaderResult batt_m_parser_ParseHeaderResult;
typedef struct batt_m_parser_ParsePlatformResult batt_m_parser_ParsePlatformResult;
typedef struct batt_m_parser_ParseEffectResult batt_m_parser_ParseEffectResult;
BATT_DECLARE_SLICE(m_parser_ParseSourceResult, batt_m_parser_ParseSourceResult)
BATT_DECLARE_SLICE(m_parser_ParseHeaderResult, batt_m_parser_ParseHeaderResult)
BATT_DECLARE_SLICE(m_parser_ParsePlatformResult, batt_m_parser_ParsePlatformResult)
BATT_DECLARE_SLICE(m_parser_ParseEffectResult, batt_m_parser_ParseEffectResult)
typedef enum batt_m_parser_ParseSourceResult_tag : int32_t {
    batt_m_parser_ParseSourceResult_tag_Ok = 0,
    batt_m_parser_ParseSourceResult_tag_Err = 1,
} batt_m_parser_ParseSourceResult_tag;
struct batt_m_parser_ParseSourceResult {
    batt_m_parser_ParseSourceResult_tag tag;
    union {
        batt_m_ast_SourceFile Ok;
        batt_m_diag_Diag Err;
    } data;
};
typedef enum batt_m_parser_ParseHeaderResult_tag : int32_t {
    batt_m_parser_ParseHeaderResult_tag_Ok = 0,
    batt_m_parser_ParseHeaderResult_tag_Err = 1,
} batt_m_parser_ParseHeaderResult_tag;
struct batt_m_parser_ParseHeaderResult {
    batt_m_parser_ParseHeaderResult_tag tag;
    union {
        batt_m_ast_HeaderFile Ok;
        batt_m_diag_Diag Err;
    } data;
};
typedef enum batt_m_parser_ParsePlatformResult_tag : int32_t {
    batt_m_parser_ParsePlatformResult_tag_Ok = 0,
    batt_m_parser_ParsePlatformResult_tag_Err = 1,
} batt_m_parser_ParsePlatformResult_tag;
struct batt_m_parser_ParsePlatformResult {
    batt_m_parser_ParsePlatformResult_tag tag;
    union {
        batt_m_ast_PlatformFile Ok;
        batt_m_diag_Diag Err;
    } data;
};
typedef enum batt_m_parser_ParseEffectResult_tag : int32_t {
    batt_m_parser_ParseEffectResult_tag_Ok = 0,
    batt_m_parser_ParseEffectResult_tag_Err = 1,
} batt_m_parser_ParseEffectResult_tag;
struct batt_m_parser_ParseEffectResult {
    batt_m_parser_ParseEffectResult_tag tag;
    union {
        batt_m_ast_EffectFile Ok;
        batt_m_diag_Diag Err;
    } data;
};

extern batt_m_parser_ParseSourceResult batt_m_parser_parse_source(batt_arena *arena, batt_text filename, batt_text src);
extern batt_m_parser_ParseHeaderResult batt_m_parser_parse_header(batt_arena *arena, batt_text filename, batt_text src);
extern batt_m_parser_ParsePlatformResult batt_m_parser_parse_platform(batt_arena *arena, batt_text filename, batt_text src);
extern batt_m_parser_ParseEffectResult batt_m_parser_parse_effect(batt_arena *arena, batt_text filename, batt_text src);

