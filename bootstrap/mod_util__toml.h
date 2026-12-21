#pragma once
#include "_batt_plat.h"
#include "mod_util__diag.h"

typedef struct batt_m_util__toml_Entry batt_m_util__toml_Entry;
typedef struct batt_m_util__toml_Document batt_m_util__toml_Document;
typedef struct batt_m_util__toml_Value batt_m_util__toml_Value;
typedef struct batt_m_util__toml_ParseResult batt_m_util__toml_ParseResult;
BATT_DECLARE_SLICE(m_util__toml_Entry, batt_m_util__toml_Entry)
BATT_DECLARE_SLICE(m_util__toml_Document, batt_m_util__toml_Document)
BATT_DECLARE_SLICE(m_util__toml_Value, batt_m_util__toml_Value)
BATT_DECLARE_SLICE(m_util__toml_ParseResult, batt_m_util__toml_ParseResult)
struct batt_m_util__toml_Document {
    batt_slice_m_util__toml_Entry entries;
};
typedef enum batt_m_util__toml_Value_tag : int32_t {
    batt_m_util__toml_Value_tag_Str = 0,
    batt_m_util__toml_Value_tag_StrList = 1,
} batt_m_util__toml_Value_tag;
struct batt_m_util__toml_Value {
    batt_m_util__toml_Value_tag tag;
    union {
        batt_text Str;
        batt_slice_text StrList;
    } data;
};
typedef enum batt_m_util__toml_ParseResult_tag : int32_t {
    batt_m_util__toml_ParseResult_tag_Ok = 0,
    batt_m_util__toml_ParseResult_tag_Err = 1,
} batt_m_util__toml_ParseResult_tag;
struct batt_m_util__toml_ParseResult {
    batt_m_util__toml_ParseResult_tag tag;
    union {
        batt_m_util__toml_Document Ok;
        batt_m_util__diag_Diag Err;
    } data;
};
struct batt_m_util__toml_Entry {
    batt_text section;
    batt_text key;
    batt_m_util__toml_Value value;
    int64_t line;
};
BATT_DEFINE_SLICE_OPS(m_util__toml_Entry, batt_m_util__toml_Entry)
BATT_DEFINE_SLICE_OPS(m_util__toml_Document, batt_m_util__toml_Document)
BATT_DEFINE_SLICE_OPS(m_util__toml_Value, batt_m_util__toml_Value)
BATT_DEFINE_SLICE_OPS(m_util__toml_ParseResult, batt_m_util__toml_ParseResult)

extern batt_m_util__toml_ParseResult batt_m_util__toml_parse(batt_arena *arena, batt_text filename, batt_text content);

