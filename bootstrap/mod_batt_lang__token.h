#pragma once
#include "_batt_plat.h"
#include "mod_util__diag.h"

typedef struct batt_m_batt_lang__token_Token batt_m_batt_lang__token_Token;
typedef enum batt_m_batt_lang__token_Kind : int32_t {
    batt_m_batt_lang__token_Kind_Illegal = 0,
    batt_m_batt_lang__token_Kind_Eof = 1,
    batt_m_batt_lang__token_Kind_Newline = 2,
    batt_m_batt_lang__token_Kind_Ident = 3,
    batt_m_batt_lang__token_Kind_Decimal = 4,
    batt_m_batt_lang__token_Kind_Byte = 5,
    batt_m_batt_lang__token_Kind_String = 6,
    batt_m_batt_lang__token_Kind_InterpStart = 7,
    batt_m_batt_lang__token_Kind_InterpMid = 8,
    batt_m_batt_lang__token_Kind_InterpEnd = 9,
    batt_m_batt_lang__token_Kind_Arena = 10,
    batt_m_batt_lang__token_Kind_As = 11,
    batt_m_batt_lang__token_Kind_Break = 12,
    batt_m_batt_lang__token_Kind_Continue = 13,
    batt_m_batt_lang__token_Kind_Effect = 14,
    batt_m_batt_lang__token_Kind_Else = 15,
    batt_m_batt_lang__token_Kind_Ensures = 16,
    batt_m_batt_lang__token_Kind_Entry = 17,
    batt_m_batt_lang__token_Kind_Enum = 18,
    batt_m_batt_lang__token_Kind_False = 19,
    batt_m_batt_lang__token_Kind_Fn = 20,
    batt_m_batt_lang__token_Kind_If = 21,
    batt_m_batt_lang__token_Kind_Keep = 22,
    batt_m_batt_lang__token_Kind_Let = 23,
    batt_m_batt_lang__token_Kind_Match = 24,
    batt_m_batt_lang__token_Kind_Mut = 25,
    batt_m_batt_lang__token_Kind_New = 26,
    batt_m_batt_lang__token_Kind_Platform = 27,
    batt_m_batt_lang__token_Kind_Requires = 28,
    batt_m_batt_lang__token_Kind_Result = 29,
    batt_m_batt_lang__token_Kind_Return = 30,
    batt_m_batt_lang__token_Kind_Self = 31,
    batt_m_batt_lang__token_Kind_Struct = 32,
    batt_m_batt_lang__token_Kind_True = 33,
    batt_m_batt_lang__token_Kind_Type = 34,
    batt_m_batt_lang__token_Kind_Use = 35,
    batt_m_batt_lang__token_Kind_Where = 36,
    batt_m_batt_lang__token_Kind_While = 37,
    batt_m_batt_lang__token_Kind_Embed = 38,
    batt_m_batt_lang__token_Kind_For = 39,
    batt_m_batt_lang__token_Kind_In = 40,
    batt_m_batt_lang__token_Kind_Param = 41,
    batt_m_batt_lang__token_Kind_ExternC = 42,
    batt_m_batt_lang__token_Kind_Impl = 43,
    batt_m_batt_lang__token_Kind_Plus = 50,
    batt_m_batt_lang__token_Kind_Minus = 51,
    batt_m_batt_lang__token_Kind_Star = 52,
    batt_m_batt_lang__token_Kind_Slash = 53,
    batt_m_batt_lang__token_Kind_Percent = 54,
    batt_m_batt_lang__token_Kind_Bang = 55,
    batt_m_batt_lang__token_Kind_Eq = 56,
    batt_m_batt_lang__token_Kind_Neq = 57,
    batt_m_batt_lang__token_Kind_Lt = 58,
    batt_m_batt_lang__token_Kind_Le = 59,
    batt_m_batt_lang__token_Kind_Gt = 60,
    batt_m_batt_lang__token_Kind_Ge = 61,
    batt_m_batt_lang__token_Kind_And = 62,
    batt_m_batt_lang__token_Kind_Or = 63,
    batt_m_batt_lang__token_Kind_Dot = 64,
    batt_m_batt_lang__token_Kind_Arrow = 65,
    batt_m_batt_lang__token_Kind_FatArrow = 66,
    batt_m_batt_lang__token_Kind_Hash = 67,
    batt_m_batt_lang__token_Kind_Assign = 68,
    batt_m_batt_lang__token_Kind_Colon = 69,
    batt_m_batt_lang__token_Kind_Semi = 70,
    batt_m_batt_lang__token_Kind_Comma = 71,
    batt_m_batt_lang__token_Kind_LParen = 72,
    batt_m_batt_lang__token_Kind_RParen = 73,
    batt_m_batt_lang__token_Kind_LBrace = 74,
    batt_m_batt_lang__token_Kind_RBrace = 75,
    batt_m_batt_lang__token_Kind_LBrack = 76,
    batt_m_batt_lang__token_Kind_RBrack = 77,
    batt_m_batt_lang__token_Kind_Pipe = 78,
    batt_m_batt_lang__token_Kind_DotDotLt = 79,
    batt_m_batt_lang__token_Kind_DotDotEq = 80,
} batt_m_batt_lang__token_Kind;
BATT_DECLARE_SLICE(m_batt_lang__token_Token, batt_m_batt_lang__token_Token)
BATT_DECLARE_SLICE(m_batt_lang__token_Kind, batt_m_batt_lang__token_Kind)
struct batt_m_batt_lang__token_Token {
    batt_m_batt_lang__token_Kind kind;
    batt_text lit;
    batt_m_util__diag_Pos pos;
};

extern batt_text batt_m_batt_lang__token_kind_name(batt_arena *arena, batt_m_batt_lang__token_Kind k);
extern batt_m_batt_lang__token_Kind batt_m_batt_lang__token_lookup_ident(batt_arena *arena, batt_text s);

