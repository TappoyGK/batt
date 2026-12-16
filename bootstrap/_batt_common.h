#pragma once
#include "sys.h"

typedef struct batt_m_strbuf_StrBuf batt_m_strbuf_StrBuf;
BATT_DECLARE_SLICE(m_strbuf_StrBuf, batt_m_strbuf_StrBuf)
struct batt_m_strbuf_StrBuf {
    batt_mut_slice_u8 data;
    int64_t used;
};
BATT_DEFINE_SLICE_OPS(m_strbuf_StrBuf, batt_m_strbuf_StrBuf)

typedef struct batt_m_diag_Pos batt_m_diag_Pos;
typedef struct batt_m_diag_Diag batt_m_diag_Diag;
BATT_DECLARE_SLICE(m_diag_Pos, batt_m_diag_Pos)
BATT_DECLARE_SLICE(m_diag_Diag, batt_m_diag_Diag)
struct batt_m_diag_Pos {
    batt_text file;
    int64_t line;
    int64_t col;
};
struct batt_m_diag_Diag {
    batt_m_diag_Pos pos;
    batt_text message;
};
BATT_DEFINE_SLICE_OPS(m_diag_Pos, batt_m_diag_Pos)
BATT_DEFINE_SLICE_OPS(m_diag_Diag, batt_m_diag_Diag)

typedef struct batt_m_toml_Entry batt_m_toml_Entry;
typedef struct batt_m_toml_Document batt_m_toml_Document;
typedef struct batt_m_toml_Value batt_m_toml_Value;
typedef struct batt_m_toml_ParseResult batt_m_toml_ParseResult;
typedef struct batt_m_toml_StrParsed batt_m_toml_StrParsed;
typedef struct batt_m_toml_StrParseResult batt_m_toml_StrParseResult;
typedef struct batt_m_toml_ListParseResult batt_m_toml_ListParseResult;
BATT_DECLARE_SLICE(m_toml_Entry, batt_m_toml_Entry)
BATT_DECLARE_SLICE(m_toml_Document, batt_m_toml_Document)
BATT_DECLARE_SLICE(m_toml_Value, batt_m_toml_Value)
BATT_DECLARE_SLICE(m_toml_ParseResult, batt_m_toml_ParseResult)
BATT_DECLARE_SLICE(m_toml_StrParsed, batt_m_toml_StrParsed)
BATT_DECLARE_SLICE(m_toml_StrParseResult, batt_m_toml_StrParseResult)
BATT_DECLARE_SLICE(m_toml_ListParseResult, batt_m_toml_ListParseResult)
struct batt_m_toml_Document {
    batt_slice_m_toml_Entry entries;
};
typedef enum batt_m_toml_Value_tag : int32_t {
    batt_m_toml_Value_tag_Str = 0,
    batt_m_toml_Value_tag_StrList = 1,
} batt_m_toml_Value_tag;
struct batt_m_toml_Value {
    batt_m_toml_Value_tag tag;
    union {
        batt_text Str;
        batt_slice_text StrList;
    } data;
};
typedef enum batt_m_toml_ParseResult_tag : int32_t {
    batt_m_toml_ParseResult_tag_Ok = 0,
    batt_m_toml_ParseResult_tag_Err = 1,
} batt_m_toml_ParseResult_tag;
struct batt_m_toml_ParseResult {
    batt_m_toml_ParseResult_tag tag;
    union {
        batt_m_toml_Document Ok;
        batt_m_diag_Diag Err;
    } data;
};
struct batt_m_toml_StrParsed {
    batt_text value;
    int64_t next_pos;
};
typedef enum batt_m_toml_StrParseResult_tag : int32_t {
    batt_m_toml_StrParseResult_tag_Ok = 0,
    batt_m_toml_StrParseResult_tag_Err = 1,
} batt_m_toml_StrParseResult_tag;
struct batt_m_toml_StrParseResult {
    batt_m_toml_StrParseResult_tag tag;
    union {
        batt_m_toml_StrParsed Ok;
        batt_text Err;
    } data;
};
typedef enum batt_m_toml_ListParseResult_tag : int32_t {
    batt_m_toml_ListParseResult_tag_Ok = 0,
    batt_m_toml_ListParseResult_tag_Err = 1,
} batt_m_toml_ListParseResult_tag;
struct batt_m_toml_ListParseResult {
    batt_m_toml_ListParseResult_tag tag;
    union {
        batt_slice_text Ok;
        batt_text Err;
    } data;
};
struct batt_m_toml_Entry {
    batt_text section;
    batt_text key;
    batt_m_toml_Value value;
    int64_t line;
};
BATT_DEFINE_SLICE_OPS(m_toml_Entry, batt_m_toml_Entry)
BATT_DEFINE_SLICE_OPS(m_toml_Document, batt_m_toml_Document)
BATT_DEFINE_SLICE_OPS(m_toml_Value, batt_m_toml_Value)
BATT_DEFINE_SLICE_OPS(m_toml_ParseResult, batt_m_toml_ParseResult)
BATT_DEFINE_SLICE_OPS(m_toml_StrParsed, batt_m_toml_StrParsed)
BATT_DEFINE_SLICE_OPS(m_toml_StrParseResult, batt_m_toml_StrParseResult)
BATT_DEFINE_SLICE_OPS(m_toml_ListParseResult, batt_m_toml_ListParseResult)

typedef struct batt_m_token_Token batt_m_token_Token;
typedef enum batt_m_token_Kind : int32_t {
    batt_m_token_Kind_Illegal = 0,
    batt_m_token_Kind_Eof = 1,
    batt_m_token_Kind_Newline = 2,
    batt_m_token_Kind_Ident = 3,
    batt_m_token_Kind_Decimal = 4,
    batt_m_token_Kind_Byte = 5,
    batt_m_token_Kind_String = 6,
    batt_m_token_Kind_InterpStart = 7,
    batt_m_token_Kind_InterpMid = 8,
    batt_m_token_Kind_InterpEnd = 9,
    batt_m_token_Kind_Arena = 10,
    batt_m_token_Kind_As = 11,
    batt_m_token_Kind_Break = 12,
    batt_m_token_Kind_Continue = 13,
    batt_m_token_Kind_Effect = 14,
    batt_m_token_Kind_Else = 15,
    batt_m_token_Kind_Ensures = 16,
    batt_m_token_Kind_Entry = 17,
    batt_m_token_Kind_Enum = 18,
    batt_m_token_Kind_False = 19,
    batt_m_token_Kind_Fn = 20,
    batt_m_token_Kind_If = 21,
    batt_m_token_Kind_Keep = 22,
    batt_m_token_Kind_Let = 23,
    batt_m_token_Kind_Match = 24,
    batt_m_token_Kind_Mut = 25,
    batt_m_token_Kind_New = 26,
    batt_m_token_Kind_Platform = 27,
    batt_m_token_Kind_Requires = 28,
    batt_m_token_Kind_Result = 29,
    batt_m_token_Kind_Return = 30,
    batt_m_token_Kind_Self = 31,
    batt_m_token_Kind_Struct = 32,
    batt_m_token_Kind_True = 33,
    batt_m_token_Kind_Type = 34,
    batt_m_token_Kind_Use = 35,
    batt_m_token_Kind_Where = 36,
    batt_m_token_Kind_While = 37,
    batt_m_token_Kind_Plus = 50,
    batt_m_token_Kind_Minus = 51,
    batt_m_token_Kind_Star = 52,
    batt_m_token_Kind_Slash = 53,
    batt_m_token_Kind_Percent = 54,
    batt_m_token_Kind_Bang = 55,
    batt_m_token_Kind_Eq = 56,
    batt_m_token_Kind_Neq = 57,
    batt_m_token_Kind_Lt = 58,
    batt_m_token_Kind_Le = 59,
    batt_m_token_Kind_Gt = 60,
    batt_m_token_Kind_Ge = 61,
    batt_m_token_Kind_And = 62,
    batt_m_token_Kind_Or = 63,
    batt_m_token_Kind_Dot = 64,
    batt_m_token_Kind_Arrow = 65,
    batt_m_token_Kind_FatArrow = 66,
    batt_m_token_Kind_Hash = 67,
    batt_m_token_Kind_Assign = 68,
    batt_m_token_Kind_Colon = 69,
    batt_m_token_Kind_Semi = 70,
    batt_m_token_Kind_Comma = 71,
    batt_m_token_Kind_LParen = 72,
    batt_m_token_Kind_RParen = 73,
    batt_m_token_Kind_LBrace = 74,
    batt_m_token_Kind_RBrace = 75,
    batt_m_token_Kind_LBrack = 76,
    batt_m_token_Kind_RBrack = 77,
    batt_m_token_Kind_Pipe = 78,
} batt_m_token_Kind;
BATT_DECLARE_SLICE(m_token_Token, batt_m_token_Token)
BATT_DECLARE_SLICE(m_token_Kind, batt_m_token_Kind)
struct batt_m_token_Token {
    batt_m_token_Kind kind;
    batt_text lit;
    batt_m_diag_Pos pos;
};
BATT_DEFINE_SLICE_OPS(m_token_Token, batt_m_token_Token)
BATT_DEFINE_SLICE_OPS(m_token_Kind, batt_m_token_Kind)

typedef struct batt_m_ast_TypeExpr batt_m_ast_TypeExpr;
typedef struct batt_m_ast_Param batt_m_ast_Param;
typedef struct batt_m_ast_Signature batt_m_ast_Signature;
typedef struct batt_m_ast_ContractClause batt_m_ast_ContractClause;
typedef struct batt_m_ast_UseDecl batt_m_ast_UseDecl;
typedef struct batt_m_ast_FieldDecl batt_m_ast_FieldDecl;
typedef struct batt_m_ast_StructDecl batt_m_ast_StructDecl;
typedef struct batt_m_ast_Enumerator batt_m_ast_Enumerator;
typedef struct batt_m_ast_EnumDecl batt_m_ast_EnumDecl;
typedef struct batt_m_ast_RefinedTypeDecl batt_m_ast_RefinedTypeDecl;
typedef struct batt_m_ast_FuncSigDecl batt_m_ast_FuncSigDecl;
typedef struct batt_m_ast_FuncDecl batt_m_ast_FuncDecl;
typedef struct batt_m_ast_HeaderFile batt_m_ast_HeaderFile;
typedef struct batt_m_ast_SourceFile batt_m_ast_SourceFile;
typedef struct batt_m_ast_OpaqueTypeDecl batt_m_ast_OpaqueTypeDecl;
typedef struct batt_m_ast_EffectDecl batt_m_ast_EffectDecl;
typedef struct batt_m_ast_EntryDecl batt_m_ast_EntryDecl;
typedef struct batt_m_ast_OperationDecl batt_m_ast_OperationDecl;
typedef struct batt_m_ast_PlatformFile batt_m_ast_PlatformFile;
typedef struct batt_m_ast_Block batt_m_ast_Block;
typedef struct batt_m_ast_LetStmt batt_m_ast_LetStmt;
typedef struct batt_m_ast_PtrFieldTarget batt_m_ast_PtrFieldTarget;
typedef struct batt_m_ast_IndexTarget batt_m_ast_IndexTarget;
typedef struct batt_m_ast_AssignStmt batt_m_ast_AssignStmt;
typedef struct batt_m_ast_IfStmt batt_m_ast_IfStmt;
typedef struct batt_m_ast_IfLetStmt batt_m_ast_IfLetStmt;
typedef struct batt_m_ast_LetElseStmt batt_m_ast_LetElseStmt;
typedef struct batt_m_ast_WhileStmt batt_m_ast_WhileStmt;
typedef struct batt_m_ast_MatchPattern batt_m_ast_MatchPattern;
typedef struct batt_m_ast_MatchArm batt_m_ast_MatchArm;
typedef struct batt_m_ast_MatchStmt batt_m_ast_MatchStmt;
typedef struct batt_m_ast_ArenaStmt batt_m_ast_ArenaStmt;
typedef struct batt_m_ast_CallStmt batt_m_ast_CallStmt;
typedef struct batt_m_ast_ReturnStmt batt_m_ast_ReturnStmt;
typedef struct batt_m_ast_IdentExpr batt_m_ast_IdentExpr;
typedef struct batt_m_ast_IntLit batt_m_ast_IntLit;
typedef struct batt_m_ast_ByteLit batt_m_ast_ByteLit;
typedef struct batt_m_ast_BoolLit batt_m_ast_BoolLit;
typedef struct batt_m_ast_StringLit batt_m_ast_StringLit;
typedef struct batt_m_ast_InterpExpr batt_m_ast_InterpExpr;
typedef struct batt_m_ast_FieldInit batt_m_ast_FieldInit;
typedef struct batt_m_ast_StructLit batt_m_ast_StructLit;
typedef struct batt_m_ast_ParenExpr batt_m_ast_ParenExpr;
typedef struct batt_m_ast_DerefExpr batt_m_ast_DerefExpr;
typedef struct batt_m_ast_UnaryExpr batt_m_ast_UnaryExpr;
typedef struct batt_m_ast_NewExpr batt_m_ast_NewExpr;
typedef struct batt_m_ast_NewSliceExpr batt_m_ast_NewSliceExpr;
typedef struct batt_m_ast_IndexExpr batt_m_ast_IndexExpr;
typedef struct batt_m_ast_SliceExpr batt_m_ast_SliceExpr;
typedef struct batt_m_ast_KeepExpr batt_m_ast_KeepExpr;
typedef struct batt_m_ast_BinaryExpr batt_m_ast_BinaryExpr;
typedef struct batt_m_ast_SelectorExpr batt_m_ast_SelectorExpr;
typedef struct batt_m_ast_CallArg batt_m_ast_CallArg;
typedef struct batt_m_ast_CallExpr batt_m_ast_CallExpr;
typedef struct batt_m_ast_OptTypeExpr batt_m_ast_OptTypeExpr;
typedef struct batt_m_ast_PlatformDecl batt_m_ast_PlatformDecl;
typedef struct batt_m_ast_AssignTarget batt_m_ast_AssignTarget;
typedef struct batt_m_ast_ElseBranch batt_m_ast_ElseBranch;
typedef struct batt_m_ast_Stmt batt_m_ast_Stmt;
typedef struct batt_m_ast_OptExpr batt_m_ast_OptExpr;
typedef struct batt_m_ast_Expr batt_m_ast_Expr;
BATT_DECLARE_SLICE(m_ast_TypeExpr, batt_m_ast_TypeExpr)
BATT_DECLARE_SLICE(m_ast_Param, batt_m_ast_Param)
BATT_DECLARE_SLICE(m_ast_Signature, batt_m_ast_Signature)
BATT_DECLARE_SLICE(m_ast_ContractClause, batt_m_ast_ContractClause)
BATT_DECLARE_SLICE(m_ast_UseDecl, batt_m_ast_UseDecl)
BATT_DECLARE_SLICE(m_ast_FieldDecl, batt_m_ast_FieldDecl)
BATT_DECLARE_SLICE(m_ast_StructDecl, batt_m_ast_StructDecl)
BATT_DECLARE_SLICE(m_ast_Enumerator, batt_m_ast_Enumerator)
BATT_DECLARE_SLICE(m_ast_EnumDecl, batt_m_ast_EnumDecl)
BATT_DECLARE_SLICE(m_ast_RefinedTypeDecl, batt_m_ast_RefinedTypeDecl)
BATT_DECLARE_SLICE(m_ast_FuncSigDecl, batt_m_ast_FuncSigDecl)
BATT_DECLARE_SLICE(m_ast_FuncDecl, batt_m_ast_FuncDecl)
BATT_DECLARE_SLICE(m_ast_HeaderFile, batt_m_ast_HeaderFile)
BATT_DECLARE_SLICE(m_ast_SourceFile, batt_m_ast_SourceFile)
BATT_DECLARE_SLICE(m_ast_OpaqueTypeDecl, batt_m_ast_OpaqueTypeDecl)
BATT_DECLARE_SLICE(m_ast_EffectDecl, batt_m_ast_EffectDecl)
BATT_DECLARE_SLICE(m_ast_EntryDecl, batt_m_ast_EntryDecl)
BATT_DECLARE_SLICE(m_ast_OperationDecl, batt_m_ast_OperationDecl)
BATT_DECLARE_SLICE(m_ast_PlatformFile, batt_m_ast_PlatformFile)
BATT_DECLARE_SLICE(m_ast_Block, batt_m_ast_Block)
BATT_DECLARE_SLICE(m_ast_LetStmt, batt_m_ast_LetStmt)
BATT_DECLARE_SLICE(m_ast_PtrFieldTarget, batt_m_ast_PtrFieldTarget)
BATT_DECLARE_SLICE(m_ast_IndexTarget, batt_m_ast_IndexTarget)
BATT_DECLARE_SLICE(m_ast_AssignStmt, batt_m_ast_AssignStmt)
BATT_DECLARE_SLICE(m_ast_IfStmt, batt_m_ast_IfStmt)
BATT_DECLARE_SLICE(m_ast_IfLetStmt, batt_m_ast_IfLetStmt)
BATT_DECLARE_SLICE(m_ast_LetElseStmt, batt_m_ast_LetElseStmt)
BATT_DECLARE_SLICE(m_ast_WhileStmt, batt_m_ast_WhileStmt)
BATT_DECLARE_SLICE(m_ast_MatchPattern, batt_m_ast_MatchPattern)
BATT_DECLARE_SLICE(m_ast_MatchArm, batt_m_ast_MatchArm)
BATT_DECLARE_SLICE(m_ast_MatchStmt, batt_m_ast_MatchStmt)
BATT_DECLARE_SLICE(m_ast_ArenaStmt, batt_m_ast_ArenaStmt)
BATT_DECLARE_SLICE(m_ast_CallStmt, batt_m_ast_CallStmt)
BATT_DECLARE_SLICE(m_ast_ReturnStmt, batt_m_ast_ReturnStmt)
BATT_DECLARE_SLICE(m_ast_IdentExpr, batt_m_ast_IdentExpr)
BATT_DECLARE_SLICE(m_ast_IntLit, batt_m_ast_IntLit)
BATT_DECLARE_SLICE(m_ast_ByteLit, batt_m_ast_ByteLit)
BATT_DECLARE_SLICE(m_ast_BoolLit, batt_m_ast_BoolLit)
BATT_DECLARE_SLICE(m_ast_StringLit, batt_m_ast_StringLit)
BATT_DECLARE_SLICE(m_ast_InterpExpr, batt_m_ast_InterpExpr)
BATT_DECLARE_SLICE(m_ast_FieldInit, batt_m_ast_FieldInit)
BATT_DECLARE_SLICE(m_ast_StructLit, batt_m_ast_StructLit)
BATT_DECLARE_SLICE(m_ast_ParenExpr, batt_m_ast_ParenExpr)
BATT_DECLARE_SLICE(m_ast_DerefExpr, batt_m_ast_DerefExpr)
BATT_DECLARE_SLICE(m_ast_UnaryExpr, batt_m_ast_UnaryExpr)
BATT_DECLARE_SLICE(m_ast_NewExpr, batt_m_ast_NewExpr)
BATT_DECLARE_SLICE(m_ast_NewSliceExpr, batt_m_ast_NewSliceExpr)
BATT_DECLARE_SLICE(m_ast_IndexExpr, batt_m_ast_IndexExpr)
BATT_DECLARE_SLICE(m_ast_SliceExpr, batt_m_ast_SliceExpr)
BATT_DECLARE_SLICE(m_ast_KeepExpr, batt_m_ast_KeepExpr)
BATT_DECLARE_SLICE(m_ast_BinaryExpr, batt_m_ast_BinaryExpr)
BATT_DECLARE_SLICE(m_ast_SelectorExpr, batt_m_ast_SelectorExpr)
BATT_DECLARE_SLICE(m_ast_CallArg, batt_m_ast_CallArg)
BATT_DECLARE_SLICE(m_ast_CallExpr, batt_m_ast_CallExpr)
BATT_DECLARE_SLICE(m_ast_OptTypeExpr, batt_m_ast_OptTypeExpr)
BATT_DECLARE_SLICE(m_ast_PlatformDecl, batt_m_ast_PlatformDecl)
BATT_DECLARE_SLICE(m_ast_AssignTarget, batt_m_ast_AssignTarget)
BATT_DECLARE_SLICE(m_ast_ElseBranch, batt_m_ast_ElseBranch)
BATT_DECLARE_SLICE(m_ast_Stmt, batt_m_ast_Stmt)
BATT_DECLARE_SLICE(m_ast_OptExpr, batt_m_ast_OptExpr)
BATT_DECLARE_SLICE(m_ast_Expr, batt_m_ast_Expr)
struct batt_m_ast_TypeExpr {
    batt_m_diag_Pos pos;
    bool is_mut;
    bool is_ptr;
    bool is_slice;
    batt_text module_name;
    batt_text name;
};
struct batt_m_ast_Param {
    batt_m_diag_Pos pos;
    batt_text name;
    batt_m_ast_TypeExpr typ;
};
struct batt_m_ast_ContractClause {
    batt_m_diag_Pos pos;
    bool is_ensures;
    const batt_m_ast_Expr *cond;
};
struct batt_m_ast_UseDecl {
    batt_m_diag_Pos pos;
    batt_text name;
    batt_text alias;
};
struct batt_m_ast_FieldDecl {
    batt_m_diag_Pos pos;
    batt_text name;
    batt_m_ast_TypeExpr typ;
};
struct batt_m_ast_StructDecl {
    batt_m_diag_Pos pos;
    batt_text name;
    batt_slice_m_ast_FieldDecl fields;
};
struct batt_m_ast_EnumDecl {
    batt_m_diag_Pos pos;
    batt_text name;
    batt_slice_m_ast_Enumerator items;
};
struct batt_m_ast_RefinedTypeDecl {
    batt_m_diag_Pos pos;
    batt_text name;
    batt_text base_module;
    batt_text base_name;
    const batt_m_ast_Expr *cond;
};
struct batt_m_ast_HeaderFile {
    batt_text filename;
    batt_m_diag_Pos platform_pos;
    batt_text platform_name;
    batt_slice_m_ast_UseDecl uses;
    batt_slice_m_ast_RefinedTypeDecl types;
    batt_slice_m_ast_StructDecl structs;
    batt_slice_m_ast_EnumDecl enums;
    batt_slice_m_ast_FuncSigDecl func_sigs;
};
struct batt_m_ast_SourceFile {
    batt_text filename;
    batt_m_diag_Pos platform_pos;
    batt_text platform_name;
    batt_slice_m_ast_UseDecl uses;
    batt_slice_m_ast_RefinedTypeDecl types;
    batt_slice_m_ast_StructDecl structs;
    batt_slice_m_ast_EnumDecl enums;
    batt_slice_m_ast_FuncDecl funcs;
};
struct batt_m_ast_OpaqueTypeDecl {
    batt_m_diag_Pos pos;
    batt_text name;
};
struct batt_m_ast_EffectDecl {
    batt_m_diag_Pos pos;
    batt_text name;
};
struct batt_m_ast_PlatformFile {
    batt_text filename;
    batt_slice_m_ast_PlatformDecl decls;
};
struct batt_m_ast_Block {
    batt_m_diag_Pos pos;
    batt_slice_m_ast_Stmt stmts;
};
struct batt_m_ast_IndexTarget {
    batt_text name;
    const batt_m_ast_Expr *index;
};
struct batt_m_ast_WhileStmt {
    batt_m_diag_Pos pos;
    const batt_m_ast_Expr *cond;
    const batt_m_ast_Block *body;
};
struct batt_m_ast_MatchPattern {
    batt_m_diag_Pos pos;
    batt_text module_name;
    batt_text type_name;
    batt_text item_name;
    batt_text bind_name;
};
struct batt_m_ast_MatchArm {
    batt_m_diag_Pos pos;
    bool is_wildcard;
    batt_slice_m_ast_MatchPattern patterns;
    const batt_m_ast_Block *body;
};
struct batt_m_ast_MatchStmt {
    batt_m_diag_Pos pos;
    const batt_m_ast_Expr *target;
    batt_slice_m_ast_MatchArm arms;
};
struct batt_m_ast_ArenaStmt {
    batt_m_diag_Pos pos;
    const batt_m_ast_Block *body;
};
struct batt_m_ast_CallStmt {
    batt_m_diag_Pos pos;
    const batt_m_ast_Expr *expr;
};
struct batt_m_ast_IdentExpr {
    batt_m_diag_Pos pos;
    batt_text name;
};
struct batt_m_ast_IntLit {
    batt_m_diag_Pos pos;
    batt_text value;
};
struct batt_m_ast_ByteLit {
    batt_m_diag_Pos pos;
    uint8_t value;
};
struct batt_m_ast_BoolLit {
    batt_m_diag_Pos pos;
    bool value;
};
struct batt_m_ast_StringLit {
    batt_m_diag_Pos pos;
    batt_text value;
};
struct batt_m_ast_InterpExpr {
    batt_m_diag_Pos pos;
    batt_slice_text parts;
    batt_slice_m_ast_Expr exprs;
};
struct batt_m_ast_FieldInit {
    batt_m_diag_Pos pos;
    batt_text name;
    const batt_m_ast_Expr *value;
};
struct batt_m_ast_StructLit {
    batt_m_diag_Pos pos;
    batt_text module_name;
    batt_text type_name;
    batt_slice_m_ast_FieldInit fields;
};
struct batt_m_ast_ParenExpr {
    batt_m_diag_Pos pos;
    const batt_m_ast_Expr *expr;
};
struct batt_m_ast_DerefExpr {
    batt_m_diag_Pos pos;
    const batt_m_ast_Expr *expr;
};
struct batt_m_ast_UnaryExpr {
    batt_m_diag_Pos pos;
    batt_m_token_Kind op;
    const batt_m_ast_Expr *expr;
};
struct batt_m_ast_NewExpr {
    batt_m_diag_Pos pos;
    const batt_m_ast_Expr *expr;
};
struct batt_m_ast_IndexExpr {
    batt_m_diag_Pos pos;
    const batt_m_ast_Expr *x;
    const batt_m_ast_Expr *index;
};
struct batt_m_ast_KeepExpr {
    batt_m_diag_Pos pos;
    const batt_m_ast_Expr *expr;
};
struct batt_m_ast_BinaryExpr {
    batt_m_diag_Pos pos;
    batt_m_token_Kind op;
    const batt_m_ast_Expr *left;
    const batt_m_ast_Expr *right;
};
struct batt_m_ast_SelectorExpr {
    batt_m_diag_Pos pos;
    const batt_m_ast_Expr *x;
    bool arrow;
    bool mutate;
    batt_text name;
};
struct batt_m_ast_CallArg {
    batt_m_diag_Pos pos;
    bool mutate;
    const batt_m_ast_Expr *expr;
};
struct batt_m_ast_CallExpr {
    batt_m_diag_Pos pos;
    const batt_m_ast_Expr *callee;
    bool has_semi;
    batt_slice_m_ast_CallArg effect_args;
    batt_slice_m_ast_CallArg pure_args;
};
typedef enum batt_m_ast_OptTypeExpr_tag : int32_t {
    batt_m_ast_OptTypeExpr_tag_None = 0,
    batt_m_ast_OptTypeExpr_tag_Some = 1,
} batt_m_ast_OptTypeExpr_tag;
struct batt_m_ast_OptTypeExpr {
    batt_m_ast_OptTypeExpr_tag tag;
    union {
        batt_m_ast_TypeExpr Some;
    } data;
};
typedef enum batt_m_ast_ElseBranch_tag : int32_t {
    batt_m_ast_ElseBranch_tag_None = 0,
    batt_m_ast_ElseBranch_tag_ElseIf = 1,
    batt_m_ast_ElseBranch_tag_ElseIfLet = 2,
    batt_m_ast_ElseBranch_tag_ElseBlock = 3,
} batt_m_ast_ElseBranch_tag;
struct batt_m_ast_ElseBranch {
    batt_m_ast_ElseBranch_tag tag;
    union {
        const batt_m_ast_IfStmt *ElseIf;
        const batt_m_ast_IfLetStmt *ElseIfLet;
        const batt_m_ast_Block *ElseBlock;
    } data;
};
typedef enum batt_m_ast_OptExpr_tag : int32_t {
    batt_m_ast_OptExpr_tag_None = 0,
    batt_m_ast_OptExpr_tag_Some = 1,
} batt_m_ast_OptExpr_tag;
struct batt_m_ast_OptExpr {
    batt_m_ast_OptExpr_tag tag;
    union {
        const batt_m_ast_Expr *Some;
    } data;
};
struct batt_m_ast_Signature {
    batt_m_diag_Pos pos;
    bool has_semi;
    batt_slice_m_ast_Param effect_params;
    batt_slice_m_ast_Param pure_params;
    batt_m_ast_OptTypeExpr return_type;
};
struct batt_m_ast_Enumerator {
    batt_m_diag_Pos pos;
    batt_text name;
    batt_text value;
    batt_m_ast_OptTypeExpr payload;
};
struct batt_m_ast_FuncSigDecl {
    batt_m_diag_Pos pos;
    batt_text recv_type;
    bool recv_mutate;
    batt_text name;
    batt_m_ast_Signature sig;
    batt_slice_m_ast_ContractClause contracts;
};
struct batt_m_ast_FuncDecl {
    batt_m_diag_Pos pos;
    batt_text recv_type;
    bool recv_mutate;
    batt_text name;
    batt_m_ast_Signature sig;
    batt_slice_m_ast_ContractClause contracts;
    const batt_m_ast_Block *body;
};
struct batt_m_ast_EntryDecl {
    batt_m_diag_Pos pos;
    batt_text name;
    batt_m_ast_Signature sig;
    batt_slice_m_ast_ContractClause contracts;
};
struct batt_m_ast_OperationDecl {
    batt_m_diag_Pos pos;
    batt_text type_name;
    bool mutate;
    batt_text name;
    batt_m_ast_Signature sig;
    batt_slice_m_ast_ContractClause contracts;
};
struct batt_m_ast_LetStmt {
    batt_m_diag_Pos pos;
    bool is_mut;
    batt_text name;
    batt_m_ast_OptTypeExpr typ;
    const batt_m_ast_Expr *value;
};
struct batt_m_ast_PtrFieldTarget {
    batt_text ptr_name;
    batt_text field_name;
    batt_m_ast_OptExpr index;
};
struct batt_m_ast_IfStmt {
    batt_m_diag_Pos pos;
    const batt_m_ast_Expr *cond;
    const batt_m_ast_Block *then_block;
    batt_m_ast_ElseBranch else_branch;
};
struct batt_m_ast_IfLetStmt {
    batt_m_diag_Pos pos;
    batt_m_ast_MatchPattern pattern;
    const batt_m_ast_Expr *value;
    const batt_m_ast_Block *then_block;
    batt_m_ast_ElseBranch else_branch;
};
struct batt_m_ast_LetElseStmt {
    batt_m_diag_Pos pos;
    batt_m_ast_MatchPattern pattern;
    const batt_m_ast_Expr *value;
    bool has_arms;
    const batt_m_ast_Block *else_block;
    batt_slice_m_ast_MatchArm else_arms;
};
struct batt_m_ast_ReturnStmt {
    batt_m_diag_Pos pos;
    batt_m_ast_OptExpr value;
};
struct batt_m_ast_NewSliceExpr {
    batt_m_diag_Pos pos;
    batt_slice_m_ast_Expr elems;
    batt_m_ast_OptExpr init;
    batt_m_ast_OptExpr len_expr;
};
struct batt_m_ast_SliceExpr {
    batt_m_diag_Pos pos;
    const batt_m_ast_Expr *x;
    batt_m_ast_OptExpr low;
    batt_m_ast_OptExpr high;
};
typedef enum batt_m_ast_PlatformDecl_tag : int32_t {
    batt_m_ast_PlatformDecl_tag_OpaqueType = 0,
    batt_m_ast_PlatformDecl_tag_Effect = 1,
    batt_m_ast_PlatformDecl_tag_RefinedType = 2,
    batt_m_ast_PlatformDecl_tag_Struct = 3,
    batt_m_ast_PlatformDecl_tag_Enum = 4,
    batt_m_ast_PlatformDecl_tag_Entry = 5,
    batt_m_ast_PlatformDecl_tag_Operation = 6,
} batt_m_ast_PlatformDecl_tag;
struct batt_m_ast_PlatformDecl {
    batt_m_ast_PlatformDecl_tag tag;
    union {
        batt_m_ast_OpaqueTypeDecl OpaqueType;
        batt_m_ast_EffectDecl Effect;
        batt_m_ast_RefinedTypeDecl RefinedType;
        batt_m_ast_StructDecl Struct;
        batt_m_ast_EnumDecl Enum;
        batt_m_ast_EntryDecl Entry;
        batt_m_ast_OperationDecl Operation;
    } data;
};
typedef enum batt_m_ast_AssignTarget_tag : int32_t {
    batt_m_ast_AssignTarget_tag_Var = 0,
    batt_m_ast_AssignTarget_tag_Deref = 1,
    batt_m_ast_AssignTarget_tag_Index = 2,
    batt_m_ast_AssignTarget_tag_PtrField = 3,
} batt_m_ast_AssignTarget_tag;
struct batt_m_ast_AssignTarget {
    batt_m_ast_AssignTarget_tag tag;
    union {
        batt_slice_text Var;
        const batt_m_ast_Expr *Deref;
        batt_m_ast_IndexTarget Index;
        batt_m_ast_PtrFieldTarget PtrField;
    } data;
};
typedef enum batt_m_ast_Expr_tag : int32_t {
    batt_m_ast_Expr_tag_Ident = 0,
    batt_m_ast_Expr_tag_Result = 1,
    batt_m_ast_Expr_tag_SelfExpr = 2,
    batt_m_ast_Expr_tag_Int = 3,
    batt_m_ast_Expr_tag_Byte = 4,
    batt_m_ast_Expr_tag_Bool = 5,
    batt_m_ast_Expr_tag_String = 6,
    batt_m_ast_Expr_tag_Interp = 7,
    batt_m_ast_Expr_tag_StructLit = 8,
    batt_m_ast_Expr_tag_Paren = 9,
    batt_m_ast_Expr_tag_Deref = 10,
    batt_m_ast_Expr_tag_Unary = 11,
    batt_m_ast_Expr_tag_New = 12,
    batt_m_ast_Expr_tag_NewSlice = 13,
    batt_m_ast_Expr_tag_Index = 14,
    batt_m_ast_Expr_tag_Slice = 15,
    batt_m_ast_Expr_tag_Keep = 16,
    batt_m_ast_Expr_tag_Binary = 17,
    batt_m_ast_Expr_tag_Selector = 18,
    batt_m_ast_Expr_tag_Call = 19,
} batt_m_ast_Expr_tag;
struct batt_m_ast_Expr {
    batt_m_ast_Expr_tag tag;
    union {
        batt_m_ast_IdentExpr Ident;
        batt_m_diag_Pos Result;
        batt_m_diag_Pos SelfExpr;
        batt_m_ast_IntLit Int;
        batt_m_ast_ByteLit Byte;
        batt_m_ast_BoolLit Bool;
        batt_m_ast_StringLit String;
        batt_m_ast_InterpExpr Interp;
        batt_m_ast_StructLit StructLit;
        batt_m_ast_ParenExpr Paren;
        batt_m_ast_DerefExpr Deref;
        batt_m_ast_UnaryExpr Unary;
        batt_m_ast_NewExpr New;
        batt_m_ast_NewSliceExpr NewSlice;
        batt_m_ast_IndexExpr Index;
        batt_m_ast_SliceExpr Slice;
        batt_m_ast_KeepExpr Keep;
        batt_m_ast_BinaryExpr Binary;
        batt_m_ast_SelectorExpr Selector;
        batt_m_ast_CallExpr Call;
    } data;
};
struct batt_m_ast_AssignStmt {
    batt_m_diag_Pos pos;
    batt_m_ast_AssignTarget target;
    const batt_m_ast_Expr *value;
};
typedef enum batt_m_ast_Stmt_tag : int32_t {
    batt_m_ast_Stmt_tag_Let = 0,
    batt_m_ast_Stmt_tag_LetElse = 1,
    batt_m_ast_Stmt_tag_Assign = 2,
    batt_m_ast_Stmt_tag_If = 3,
    batt_m_ast_Stmt_tag_IfLet = 4,
    batt_m_ast_Stmt_tag_While = 5,
    batt_m_ast_Stmt_tag_Match = 6,
    batt_m_ast_Stmt_tag_Arena = 7,
    batt_m_ast_Stmt_tag_Break = 8,
    batt_m_ast_Stmt_tag_Continue = 9,
    batt_m_ast_Stmt_tag_Call = 10,
    batt_m_ast_Stmt_tag_Return = 11,
} batt_m_ast_Stmt_tag;
struct batt_m_ast_Stmt {
    batt_m_ast_Stmt_tag tag;
    union {
        batt_m_ast_LetStmt Let;
        batt_m_ast_LetElseStmt LetElse;
        batt_m_ast_AssignStmt Assign;
        batt_m_ast_IfStmt If;
        batt_m_ast_IfLetStmt IfLet;
        batt_m_ast_WhileStmt While;
        batt_m_ast_MatchStmt Match;
        batt_m_ast_ArenaStmt Arena;
        batt_m_diag_Pos Break;
        batt_m_diag_Pos Continue;
        batt_m_ast_CallStmt Call;
        batt_m_ast_ReturnStmt Return;
    } data;
};
BATT_DEFINE_SLICE_OPS(m_ast_TypeExpr, batt_m_ast_TypeExpr)
BATT_DEFINE_SLICE_OPS(m_ast_Param, batt_m_ast_Param)
BATT_DEFINE_SLICE_OPS(m_ast_Signature, batt_m_ast_Signature)
BATT_DEFINE_SLICE_OPS(m_ast_ContractClause, batt_m_ast_ContractClause)
BATT_DEFINE_SLICE_OPS(m_ast_UseDecl, batt_m_ast_UseDecl)
BATT_DEFINE_SLICE_OPS(m_ast_FieldDecl, batt_m_ast_FieldDecl)
BATT_DEFINE_SLICE_OPS(m_ast_StructDecl, batt_m_ast_StructDecl)
BATT_DEFINE_SLICE_OPS(m_ast_Enumerator, batt_m_ast_Enumerator)
BATT_DEFINE_SLICE_OPS(m_ast_EnumDecl, batt_m_ast_EnumDecl)
BATT_DEFINE_SLICE_OPS(m_ast_RefinedTypeDecl, batt_m_ast_RefinedTypeDecl)
BATT_DEFINE_SLICE_OPS(m_ast_FuncSigDecl, batt_m_ast_FuncSigDecl)
BATT_DEFINE_SLICE_OPS(m_ast_FuncDecl, batt_m_ast_FuncDecl)
BATT_DEFINE_SLICE_OPS(m_ast_HeaderFile, batt_m_ast_HeaderFile)
BATT_DEFINE_SLICE_OPS(m_ast_SourceFile, batt_m_ast_SourceFile)
BATT_DEFINE_SLICE_OPS(m_ast_OpaqueTypeDecl, batt_m_ast_OpaqueTypeDecl)
BATT_DEFINE_SLICE_OPS(m_ast_EffectDecl, batt_m_ast_EffectDecl)
BATT_DEFINE_SLICE_OPS(m_ast_EntryDecl, batt_m_ast_EntryDecl)
BATT_DEFINE_SLICE_OPS(m_ast_OperationDecl, batt_m_ast_OperationDecl)
BATT_DEFINE_SLICE_OPS(m_ast_PlatformFile, batt_m_ast_PlatformFile)
BATT_DEFINE_SLICE_OPS(m_ast_Block, batt_m_ast_Block)
BATT_DEFINE_SLICE_OPS(m_ast_LetStmt, batt_m_ast_LetStmt)
BATT_DEFINE_SLICE_OPS(m_ast_PtrFieldTarget, batt_m_ast_PtrFieldTarget)
BATT_DEFINE_SLICE_OPS(m_ast_IndexTarget, batt_m_ast_IndexTarget)
BATT_DEFINE_SLICE_OPS(m_ast_AssignStmt, batt_m_ast_AssignStmt)
BATT_DEFINE_SLICE_OPS(m_ast_IfStmt, batt_m_ast_IfStmt)
BATT_DEFINE_SLICE_OPS(m_ast_IfLetStmt, batt_m_ast_IfLetStmt)
BATT_DEFINE_SLICE_OPS(m_ast_LetElseStmt, batt_m_ast_LetElseStmt)
BATT_DEFINE_SLICE_OPS(m_ast_WhileStmt, batt_m_ast_WhileStmt)
BATT_DEFINE_SLICE_OPS(m_ast_MatchPattern, batt_m_ast_MatchPattern)
BATT_DEFINE_SLICE_OPS(m_ast_MatchArm, batt_m_ast_MatchArm)
BATT_DEFINE_SLICE_OPS(m_ast_MatchStmt, batt_m_ast_MatchStmt)
BATT_DEFINE_SLICE_OPS(m_ast_ArenaStmt, batt_m_ast_ArenaStmt)
BATT_DEFINE_SLICE_OPS(m_ast_CallStmt, batt_m_ast_CallStmt)
BATT_DEFINE_SLICE_OPS(m_ast_ReturnStmt, batt_m_ast_ReturnStmt)
BATT_DEFINE_SLICE_OPS(m_ast_IdentExpr, batt_m_ast_IdentExpr)
BATT_DEFINE_SLICE_OPS(m_ast_IntLit, batt_m_ast_IntLit)
BATT_DEFINE_SLICE_OPS(m_ast_ByteLit, batt_m_ast_ByteLit)
BATT_DEFINE_SLICE_OPS(m_ast_BoolLit, batt_m_ast_BoolLit)
BATT_DEFINE_SLICE_OPS(m_ast_StringLit, batt_m_ast_StringLit)
BATT_DEFINE_SLICE_OPS(m_ast_InterpExpr, batt_m_ast_InterpExpr)
BATT_DEFINE_SLICE_OPS(m_ast_FieldInit, batt_m_ast_FieldInit)
BATT_DEFINE_SLICE_OPS(m_ast_StructLit, batt_m_ast_StructLit)
BATT_DEFINE_SLICE_OPS(m_ast_ParenExpr, batt_m_ast_ParenExpr)
BATT_DEFINE_SLICE_OPS(m_ast_DerefExpr, batt_m_ast_DerefExpr)
BATT_DEFINE_SLICE_OPS(m_ast_UnaryExpr, batt_m_ast_UnaryExpr)
BATT_DEFINE_SLICE_OPS(m_ast_NewExpr, batt_m_ast_NewExpr)
BATT_DEFINE_SLICE_OPS(m_ast_NewSliceExpr, batt_m_ast_NewSliceExpr)
BATT_DEFINE_SLICE_OPS(m_ast_IndexExpr, batt_m_ast_IndexExpr)
BATT_DEFINE_SLICE_OPS(m_ast_SliceExpr, batt_m_ast_SliceExpr)
BATT_DEFINE_SLICE_OPS(m_ast_KeepExpr, batt_m_ast_KeepExpr)
BATT_DEFINE_SLICE_OPS(m_ast_BinaryExpr, batt_m_ast_BinaryExpr)
BATT_DEFINE_SLICE_OPS(m_ast_SelectorExpr, batt_m_ast_SelectorExpr)
BATT_DEFINE_SLICE_OPS(m_ast_CallArg, batt_m_ast_CallArg)
BATT_DEFINE_SLICE_OPS(m_ast_CallExpr, batt_m_ast_CallExpr)
BATT_DEFINE_SLICE_OPS(m_ast_OptTypeExpr, batt_m_ast_OptTypeExpr)
BATT_DEFINE_SLICE_OPS(m_ast_PlatformDecl, batt_m_ast_PlatformDecl)
BATT_DEFINE_SLICE_OPS(m_ast_AssignTarget, batt_m_ast_AssignTarget)
BATT_DEFINE_SLICE_OPS(m_ast_ElseBranch, batt_m_ast_ElseBranch)
BATT_DEFINE_SLICE_OPS(m_ast_Stmt, batt_m_ast_Stmt)
BATT_DEFINE_SLICE_OPS(m_ast_OptExpr, batt_m_ast_OptExpr)
BATT_DEFINE_SLICE_OPS(m_ast_Expr, batt_m_ast_Expr)

typedef struct batt_m_lexer_LexResult batt_m_lexer_LexResult;
typedef struct batt_m_lexer_TokenList batt_m_lexer_TokenList;
typedef struct batt_m_lexer_StrScanRes batt_m_lexer_StrScanRes;
BATT_DECLARE_SLICE(m_lexer_LexResult, batt_m_lexer_LexResult)
BATT_DECLARE_SLICE(m_lexer_TokenList, batt_m_lexer_TokenList)
BATT_DECLARE_SLICE(m_lexer_StrScanRes, batt_m_lexer_StrScanRes)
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
BATT_DEFINE_SLICE_OPS(m_lexer_LexResult, batt_m_lexer_LexResult)
BATT_DEFINE_SLICE_OPS(m_lexer_TokenList, batt_m_lexer_TokenList)
BATT_DEFINE_SLICE_OPS(m_lexer_StrScanRes, batt_m_lexer_StrScanRes)

typedef struct batt_m_parser_ParseSourceResult batt_m_parser_ParseSourceResult;
typedef struct batt_m_parser_ParseHeaderResult batt_m_parser_ParseHeaderResult;
typedef struct batt_m_parser_ParsePlatformResult batt_m_parser_ParsePlatformResult;
typedef struct batt_m_parser_Parser batt_m_parser_Parser;
typedef struct batt_m_parser_TypeRef batt_m_parser_TypeRef;
BATT_DECLARE_SLICE(m_parser_ParseSourceResult, batt_m_parser_ParseSourceResult)
BATT_DECLARE_SLICE(m_parser_ParseHeaderResult, batt_m_parser_ParseHeaderResult)
BATT_DECLARE_SLICE(m_parser_ParsePlatformResult, batt_m_parser_ParsePlatformResult)
BATT_DECLARE_SLICE(m_parser_Parser, batt_m_parser_Parser)
BATT_DECLARE_SLICE(m_parser_TypeRef, batt_m_parser_TypeRef)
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
struct batt_m_parser_Parser {
    batt_slice_m_token_Token tokens;
    int64_t pos;
    bool no_struct_lit;
    bool has_err;
    batt_m_diag_Diag err;
};
struct batt_m_parser_TypeRef {
    batt_m_diag_Pos pos;
    batt_text module_name;
    batt_text name;
};
BATT_DEFINE_SLICE_OPS(m_parser_ParseSourceResult, batt_m_parser_ParseSourceResult)
BATT_DEFINE_SLICE_OPS(m_parser_ParseHeaderResult, batt_m_parser_ParseHeaderResult)
BATT_DEFINE_SLICE_OPS(m_parser_ParsePlatformResult, batt_m_parser_ParsePlatformResult)
BATT_DEFINE_SLICE_OPS(m_parser_Parser, batt_m_parser_Parser)
BATT_DEFINE_SLICE_OPS(m_parser_TypeRef, batt_m_parser_TypeRef)

typedef struct batt_m_manifest_BuildConfig batt_m_manifest_BuildConfig;
typedef struct batt_m_manifest_OsBuildEntry batt_m_manifest_OsBuildEntry;
typedef struct batt_m_manifest_Manifest batt_m_manifest_Manifest;
typedef struct batt_m_manifest_ResolvedFlags batt_m_manifest_ResolvedFlags;
typedef struct batt_m_manifest_ResolveResult batt_m_manifest_ResolveResult;
typedef struct batt_m_manifest_FlagsResult batt_m_manifest_FlagsResult;
BATT_DECLARE_SLICE(m_manifest_BuildConfig, batt_m_manifest_BuildConfig)
BATT_DECLARE_SLICE(m_manifest_OsBuildEntry, batt_m_manifest_OsBuildEntry)
BATT_DECLARE_SLICE(m_manifest_Manifest, batt_m_manifest_Manifest)
BATT_DECLARE_SLICE(m_manifest_ResolvedFlags, batt_m_manifest_ResolvedFlags)
BATT_DECLARE_SLICE(m_manifest_ResolveResult, batt_m_manifest_ResolveResult)
BATT_DECLARE_SLICE(m_manifest_FlagsResult, batt_m_manifest_FlagsResult)
struct batt_m_manifest_BuildConfig {
    batt_slice_text pkg_config;
    batt_slice_text cflags;
    batt_slice_text ldflags;
};
struct batt_m_manifest_OsBuildEntry {
    batt_text os_name;
    batt_m_manifest_BuildConfig config;
};
struct batt_m_manifest_Manifest {
    batt_text dir;
    batt_text name;
    batt_text version;
    batt_text bp;
    batt_slice_text impl_files;
    batt_slice_text mock_files;
    batt_m_manifest_BuildConfig build;
    batt_slice_m_manifest_OsBuildEntry build_os;
};
struct batt_m_manifest_ResolvedFlags {
    batt_slice_text cflags;
    batt_slice_text ldflags;
};
typedef enum batt_m_manifest_ResolveResult_tag : int32_t {
    batt_m_manifest_ResolveResult_tag_Ok = 0,
    batt_m_manifest_ResolveResult_tag_Err = 1,
} batt_m_manifest_ResolveResult_tag;
struct batt_m_manifest_ResolveResult {
    batt_m_manifest_ResolveResult_tag tag;
    union {
        batt_m_manifest_Manifest Ok;
        batt_m_diag_Diag Err;
    } data;
};
typedef enum batt_m_manifest_FlagsResult_tag : int32_t {
    batt_m_manifest_FlagsResult_tag_Ok = 0,
    batt_m_manifest_FlagsResult_tag_Err = 1,
} batt_m_manifest_FlagsResult_tag;
struct batt_m_manifest_FlagsResult {
    batt_m_manifest_FlagsResult_tag tag;
    union {
        batt_m_manifest_ResolvedFlags Ok;
        batt_m_diag_Diag Err;
    } data;
};
BATT_DEFINE_SLICE_OPS(m_manifest_BuildConfig, batt_m_manifest_BuildConfig)
BATT_DEFINE_SLICE_OPS(m_manifest_OsBuildEntry, batt_m_manifest_OsBuildEntry)
BATT_DEFINE_SLICE_OPS(m_manifest_Manifest, batt_m_manifest_Manifest)
BATT_DEFINE_SLICE_OPS(m_manifest_ResolvedFlags, batt_m_manifest_ResolvedFlags)
BATT_DEFINE_SLICE_OPS(m_manifest_ResolveResult, batt_m_manifest_ResolveResult)
BATT_DEFINE_SLICE_OPS(m_manifest_FlagsResult, batt_m_manifest_FlagsResult)

typedef struct batt_m_loader_Module batt_m_loader_Module;
typedef struct batt_m_loader_LoadResult batt_m_loader_LoadResult;
typedef struct batt_m_loader_LoaderState batt_m_loader_LoaderState;
BATT_DECLARE_SLICE(m_loader_Module, batt_m_loader_Module)
BATT_DECLARE_SLICE(m_loader_LoadResult, batt_m_loader_LoadResult)
BATT_DECLARE_SLICE(m_loader_LoaderState, batt_m_loader_LoaderState)
struct batt_m_loader_Module {
    batt_text name;
    batt_m_ast_HeaderFile header;
    batt_slice_m_ast_SourceFile files;
};
typedef enum batt_m_loader_LoadResult_tag : int32_t {
    batt_m_loader_LoadResult_tag_Ok = 0,
    batt_m_loader_LoadResult_tag_Err = 1,
} batt_m_loader_LoadResult_tag;
struct batt_m_loader_LoadResult {
    batt_m_loader_LoadResult_tag tag;
    union {
        batt_slice_m_loader_Module Ok;
        batt_m_diag_Diag Err;
    } data;
};
struct batt_m_loader_LoaderState {
    batt_text platform_name;
    batt_text platform_modules_dir;
    batt_mut_slice_text visiting;
    int64_t visiting_cnt;
    batt_mut_slice_text visited;
    int64_t visited_cnt;
    batt_mut_slice_m_loader_Module order;
    int64_t order_cnt;
    bool has_err;
    batt_m_diag_Diag err;
};
BATT_DEFINE_SLICE_OPS(m_loader_Module, batt_m_loader_Module)
BATT_DEFINE_SLICE_OPS(m_loader_LoadResult, batt_m_loader_LoadResult)
BATT_DEFINE_SLICE_OPS(m_loader_LoaderState, batt_m_loader_LoaderState)

typedef struct batt_m_checker_Type batt_m_checker_Type;
typedef struct batt_m_checker_FieldInfo batt_m_checker_FieldInfo;
typedef struct batt_m_checker_EnumValueInfo batt_m_checker_EnumValueInfo;
typedef struct batt_m_checker_VariantInfo batt_m_checker_VariantInfo;
typedef struct batt_m_checker_ResolvedSig batt_m_checker_ResolvedSig;
typedef struct batt_m_checker_OpInfo batt_m_checker_OpInfo;
typedef struct batt_m_checker_NamedType batt_m_checker_NamedType;
typedef struct batt_m_checker_EntryInfo batt_m_checker_EntryInfo;
typedef struct batt_m_checker_FuncInfo batt_m_checker_FuncInfo;
typedef struct batt_m_checker_ModuleInfo batt_m_checker_ModuleInfo;
typedef struct batt_m_checker_CheckedProgram batt_m_checker_CheckedProgram;
typedef enum batt_m_checker_TypeKind : int32_t {
    batt_m_checker_TypeKind_Bool = 0,
    batt_m_checker_TypeKind_U8 = 1,
    batt_m_checker_TypeKind_I64 = 2,
    batt_m_checker_TypeKind_Text = 3,
    batt_m_checker_TypeKind_Opaque = 4,
    batt_m_checker_TypeKind_Effect = 5,
    batt_m_checker_TypeKind_Struct = 6,
    batt_m_checker_TypeKind_IntEnum = 7,
    batt_m_checker_TypeKind_TaggedEnum = 8,
    batt_m_checker_TypeKind_Refined = 9,
} batt_m_checker_TypeKind;
typedef struct batt_m_checker_CheckResult batt_m_checker_CheckResult;
typedef struct batt_m_checker_UseBinding batt_m_checker_UseBinding;
typedef struct batt_m_checker_VarInfo batt_m_checker_VarInfo;
typedef struct batt_m_checker_EffParamInfo batt_m_checker_EffParamInfo;
typedef struct batt_m_checker_Checker batt_m_checker_Checker;
typedef struct batt_m_checker_ExprRes batt_m_checker_ExprRes;
BATT_DECLARE_SLICE(m_checker_Type, batt_m_checker_Type)
BATT_DECLARE_SLICE(m_checker_FieldInfo, batt_m_checker_FieldInfo)
BATT_DECLARE_SLICE(m_checker_EnumValueInfo, batt_m_checker_EnumValueInfo)
BATT_DECLARE_SLICE(m_checker_VariantInfo, batt_m_checker_VariantInfo)
BATT_DECLARE_SLICE(m_checker_ResolvedSig, batt_m_checker_ResolvedSig)
BATT_DECLARE_SLICE(m_checker_OpInfo, batt_m_checker_OpInfo)
BATT_DECLARE_SLICE(m_checker_NamedType, batt_m_checker_NamedType)
BATT_DECLARE_SLICE(m_checker_EntryInfo, batt_m_checker_EntryInfo)
BATT_DECLARE_SLICE(m_checker_FuncInfo, batt_m_checker_FuncInfo)
BATT_DECLARE_SLICE(m_checker_ModuleInfo, batt_m_checker_ModuleInfo)
BATT_DECLARE_SLICE(m_checker_CheckedProgram, batt_m_checker_CheckedProgram)
BATT_DECLARE_SLICE(m_checker_TypeKind, batt_m_checker_TypeKind)
BATT_DECLARE_SLICE(m_checker_CheckResult, batt_m_checker_CheckResult)
BATT_DECLARE_SLICE(m_checker_UseBinding, batt_m_checker_UseBinding)
BATT_DECLARE_SLICE(m_checker_VarInfo, batt_m_checker_VarInfo)
BATT_DECLARE_SLICE(m_checker_EffParamInfo, batt_m_checker_EffParamInfo)
BATT_DECLARE_SLICE(m_checker_Checker, batt_m_checker_Checker)
BATT_DECLARE_SLICE(m_checker_ExprRes, batt_m_checker_ExprRes)
struct batt_m_checker_Type {
    bool is_ptr;
    bool is_slice;
    bool is_mut;
    int64_t type_id;
};
struct batt_m_checker_FieldInfo {
    batt_text name;
    batt_m_checker_Type typ;
};
struct batt_m_checker_EnumValueInfo {
    batt_text name;
    int64_t value;
};
struct batt_m_checker_VariantInfo {
    batt_text name;
    int64_t tag;
    bool has_payload;
    batt_m_checker_Type payload;
};
struct batt_m_checker_ResolvedSig {
    bool has_semi;
    batt_slice_m_checker_Type effect_params;
    batt_slice_m_checker_Type pure_params;
    bool has_return;
    batt_m_checker_Type return_type;
};
struct batt_m_checker_OpInfo {
    bool is_builtin;
    bool needs_arena;
    bool has_decl;
    batt_m_ast_OperationDecl decl;
    int64_t func_id;
    int64_t owner_id;
    bool mutate;
    batt_text name;
    batt_m_checker_ResolvedSig sig;
};
struct batt_m_checker_NamedType {
    int64_t id;
    batt_text name;
    batt_text module_name;
    batt_text cname;
    batt_text slice_key;
    batt_m_checker_TypeKind kind;
    int64_t base_id;
    bool has_refined_decl;
    batt_m_ast_RefinedTypeDecl refined_decl;
    batt_slice_m_checker_FieldInfo fields;
    batt_slice_m_checker_EnumValueInfo enum_values;
    batt_slice_m_checker_VariantInfo variants;
    batt_slice_m_checker_OpInfo ops;
};
struct batt_m_checker_EntryInfo {
    batt_m_ast_EntryDecl decl;
    batt_m_checker_ResolvedSig sig;
};
struct batt_m_checker_FuncInfo {
    int64_t id;
    batt_text module_name;
    int64_t recv_type_id;
    bool recv_mutate;
    batt_text name;
    batt_text cname;
    batt_m_ast_FuncDecl decl;
    bool has_header_decl;
    batt_m_ast_FuncSigDecl header_decl;
    batt_m_checker_ResolvedSig sig;
    bool is_entry;
    bool is_public;
    int64_t entry_idx;
};
struct batt_m_checker_ModuleInfo {
    batt_text name;
    batt_m_loader_Module mod_ast;
    batt_slice_i64 pub_type_ids;
    batt_slice_i64 all_type_ids;
    batt_slice_i64 pub_func_ids;
    batt_slice_i64 all_func_ids;
};
struct batt_m_checker_CheckedProgram {
    batt_m_ast_PlatformFile platform_file;
    batt_m_ast_SourceFile source_file;
    batt_slice_m_checker_NamedType types;
    batt_slice_i64 platform_type_ids;
    batt_slice_i64 main_type_ids;
    batt_slice_m_checker_ModuleInfo modules;
    batt_slice_m_checker_EntryInfo entries;
    batt_slice_m_checker_FuncInfo funcs;
    batt_slice_i64 main_func_ids;
};
typedef enum batt_m_checker_CheckResult_tag : int32_t {
    batt_m_checker_CheckResult_tag_Ok = 0,
    batt_m_checker_CheckResult_tag_Err = 1,
} batt_m_checker_CheckResult_tag;
struct batt_m_checker_CheckResult {
    batt_m_checker_CheckResult_tag tag;
    union {
        batt_m_checker_CheckedProgram Ok;
        batt_m_diag_Diag Err;
    } data;
};
struct batt_m_checker_UseBinding {
    batt_text alias;
    int64_t mod_idx;
};
struct batt_m_checker_VarInfo {
    batt_text name;
    batt_m_checker_Type typ;
    bool is_mut;
    bool is_param;
    int64_t decl_depth;
    int64_t val_depth;
    int64_t scope_level;
};
struct batt_m_checker_EffParamInfo {
    batt_text name;
    batt_m_diag_Pos pos;
    bool used;
};
struct batt_m_checker_Checker {
    batt_mut_slice_m_checker_NamedType types;
    int64_t type_cnt;
    batt_mut_slice_i64 platform_type_ids;
    int64_t platform_type_cnt;
    batt_mut_slice_i64 main_type_ids;
    int64_t main_type_cnt;
    batt_mut_slice_m_checker_ModuleInfo modules;
    int64_t mod_cnt;
    batt_mut_slice_m_checker_EntryInfo entries;
    int64_t entry_cnt;
    batt_mut_slice_m_checker_FuncInfo funcs;
    int64_t func_cnt;
    batt_mut_slice_i64 main_func_ids;
    int64_t main_func_cnt;
    int64_t bool_id;
    int64_t u8_id;
    int64_t i64_id;
    int64_t text_id;
    int64_t cur_mod_idx;
    batt_slice_m_checker_UseBinding cur_uses;
    bool cur_allow_platform;
    int64_t cur_func_id;
    bool has_method_self;
    batt_m_checker_Type cur_method_self;
    batt_mut_slice_m_checker_VarInfo vars;
    int64_t var_cnt;
    int64_t scope_level;
    batt_mut_slice_m_checker_EffParamInfo eff_params;
    int64_t eff_cnt;
    int64_t loop_depth;
    int64_t arena_depth;
    bool in_contract;
    bool allow_result;
    bool allow_self;
    bool has_contract_ret;
    batt_m_checker_Type contract_ret;
    batt_m_checker_Type self_type;
    bool has_err;
    batt_m_diag_Diag err;
};
struct batt_m_checker_ExprRes {
    batt_m_checker_Type typ;
    bool is_mut;
    int64_t depth;
};
BATT_DEFINE_SLICE_OPS(m_checker_Type, batt_m_checker_Type)
BATT_DEFINE_SLICE_OPS(m_checker_FieldInfo, batt_m_checker_FieldInfo)
BATT_DEFINE_SLICE_OPS(m_checker_EnumValueInfo, batt_m_checker_EnumValueInfo)
BATT_DEFINE_SLICE_OPS(m_checker_VariantInfo, batt_m_checker_VariantInfo)
BATT_DEFINE_SLICE_OPS(m_checker_ResolvedSig, batt_m_checker_ResolvedSig)
BATT_DEFINE_SLICE_OPS(m_checker_OpInfo, batt_m_checker_OpInfo)
BATT_DEFINE_SLICE_OPS(m_checker_NamedType, batt_m_checker_NamedType)
BATT_DEFINE_SLICE_OPS(m_checker_EntryInfo, batt_m_checker_EntryInfo)
BATT_DEFINE_SLICE_OPS(m_checker_FuncInfo, batt_m_checker_FuncInfo)
BATT_DEFINE_SLICE_OPS(m_checker_ModuleInfo, batt_m_checker_ModuleInfo)
BATT_DEFINE_SLICE_OPS(m_checker_CheckedProgram, batt_m_checker_CheckedProgram)
BATT_DEFINE_SLICE_OPS(m_checker_TypeKind, batt_m_checker_TypeKind)
BATT_DEFINE_SLICE_OPS(m_checker_CheckResult, batt_m_checker_CheckResult)
BATT_DEFINE_SLICE_OPS(m_checker_UseBinding, batt_m_checker_UseBinding)
BATT_DEFINE_SLICE_OPS(m_checker_VarInfo, batt_m_checker_VarInfo)
BATT_DEFINE_SLICE_OPS(m_checker_EffParamInfo, batt_m_checker_EffParamInfo)
BATT_DEFINE_SLICE_OPS(m_checker_Checker, batt_m_checker_Checker)
BATT_DEFINE_SLICE_OPS(m_checker_ExprRes, batt_m_checker_ExprRes)

typedef struct batt_m_codegen_UseMapEntry batt_m_codegen_UseMapEntry;
typedef struct batt_m_codegen_RenameEntry batt_m_codegen_RenameEntry;
typedef struct batt_m_codegen_ScopeVar batt_m_codegen_ScopeVar;
typedef struct batt_m_codegen_HelperEntry batt_m_codegen_HelperEntry;
typedef struct batt_m_codegen_Emitter batt_m_codegen_Emitter;
typedef struct batt_m_codegen_FormattedParams batt_m_codegen_FormattedParams;
typedef struct batt_m_codegen_EmittedExpr batt_m_codegen_EmittedExpr;
BATT_DECLARE_SLICE(m_codegen_UseMapEntry, batt_m_codegen_UseMapEntry)
BATT_DECLARE_SLICE(m_codegen_RenameEntry, batt_m_codegen_RenameEntry)
BATT_DECLARE_SLICE(m_codegen_ScopeVar, batt_m_codegen_ScopeVar)
BATT_DECLARE_SLICE(m_codegen_HelperEntry, batt_m_codegen_HelperEntry)
BATT_DECLARE_SLICE(m_codegen_Emitter, batt_m_codegen_Emitter)
BATT_DECLARE_SLICE(m_codegen_FormattedParams, batt_m_codegen_FormattedParams)
BATT_DECLARE_SLICE(m_codegen_EmittedExpr, batt_m_codegen_EmittedExpr)
struct batt_m_codegen_UseMapEntry {
    batt_text alias;
    int64_t mod_idx;
};
struct batt_m_codegen_RenameEntry {
    batt_text from_name;
    batt_text to_name;
};
struct batt_m_codegen_ScopeVar {
    batt_text name;
    batt_m_checker_Type typ;
    int64_t scope_level;
};
struct batt_m_codegen_HelperEntry {
    batt_text key;
    batt_m_checker_Type typ;
};
struct batt_m_codegen_Emitter {
    batt_m_checker_CheckedProgram prog;
    bool emit_lines;
    int64_t cur_mod_idx;
    batt_slice_m_codegen_UseMapEntry cur_uses;
    int64_t cur_func_id;
    batt_m_checker_Type cur_ret_type;
    bool in_refined_pred;
    batt_m_checker_Type refined_self_type;
    batt_mut_slice_m_codegen_ScopeVar vars;
    int64_t var_cnt;
    int64_t scope_level;
    batt_slice_m_codegen_RenameEntry renames;
    int64_t match_seq;
    int64_t arena_seq;
    batt_mut_slice_text arena_marks;
    int64_t arena_mark_cnt;
    batt_mut_slice_i64 loop_arena_depths;
    int64_t loop_depth;
    batt_mut_slice_m_codegen_HelperEntry new_helpers;
    int64_t new_helper_cnt;
    batt_mut_slice_m_codegen_HelperEntry keep_helpers;
    int64_t keep_helper_cnt;
    batt_mut_slice_m_codegen_HelperEntry inspect_helpers;
    int64_t inspect_helper_cnt;
};
struct batt_m_codegen_FormattedParams {
    batt_text params_str;
    batt_slice_text unused_names;
};
struct batt_m_codegen_EmittedExpr {
    batt_text code;
    batt_m_checker_Type typ;
};
BATT_DEFINE_SLICE_OPS(m_codegen_UseMapEntry, batt_m_codegen_UseMapEntry)
BATT_DEFINE_SLICE_OPS(m_codegen_RenameEntry, batt_m_codegen_RenameEntry)
BATT_DEFINE_SLICE_OPS(m_codegen_ScopeVar, batt_m_codegen_ScopeVar)
BATT_DEFINE_SLICE_OPS(m_codegen_HelperEntry, batt_m_codegen_HelperEntry)
BATT_DEFINE_SLICE_OPS(m_codegen_Emitter, batt_m_codegen_Emitter)
BATT_DEFINE_SLICE_OPS(m_codegen_FormattedParams, batt_m_codegen_FormattedParams)
BATT_DEFINE_SLICE_OPS(m_codegen_EmittedExpr, batt_m_codegen_EmittedExpr)

static inline int64_t _batt_call_Cli_arg_count(batt_arena *arena, const batt_Cli *self, const char *_batt_file, int _batt_line) {
    (void)_batt_file;
    (void)_batt_line;
    int64_t _batt_result = batt_Cli_arg_count(arena, self);
#ifndef BATT_NO_CONTRACTS
    _BATT_CONTRACT_AT((_batt_result >= INT64_C(0)), "ensures failed: Cli.arg_count", _batt_file, _batt_line);
#endif
    return _batt_result;
}

static inline batt_text _batt_call_Cli_arg(batt_arena *arena, const batt_Cli *self, int64_t index, const char *_batt_file, int _batt_line) {
    (void)_batt_file;
    (void)_batt_line;
#ifndef BATT_NO_CONTRACTS
    _BATT_CONTRACT_AT((index >= INT64_C(0)), "requires failed: Cli.arg", _batt_file, _batt_line);
#endif
    batt_text _batt_result = batt_Cli_arg(arena, self, index);
    return _batt_result;
}

static inline batt_ProcOutput _batt_call_Proc_exec(batt_arena *arena, batt_Proc *self, batt_slice_text argv, const char *_batt_file, int _batt_line) {
    (void)_batt_file;
    (void)_batt_line;
#ifndef BATT_NO_CONTRACTS
    _BATT_CONTRACT_AT((((int64_t)(argv).len) > INT64_C(0)), "requires failed: Proc.exec", _batt_file, _batt_line);
#endif
    batt_ProcOutput _batt_result = batt_Proc_exec(arena, self, argv);
    return _batt_result;
}

static inline int64_t _batt_call_Proc_run_passthrough(batt_arena *arena, batt_Proc *self, batt_slice_text argv, const char *_batt_file, int _batt_line) {
    (void)_batt_file;
    (void)_batt_line;
#ifndef BATT_NO_CONTRACTS
    _BATT_CONTRACT_AT((((int64_t)(argv).len) > INT64_C(0)), "requires failed: Proc.run_passthrough", _batt_file, _batt_line);
#endif
    int64_t _batt_result = batt_Proc_run_passthrough(arena, self, argv);
    return _batt_result;
}

extern batt_m_strbuf_StrBuf batt_m_strbuf_make(batt_arena *arena);
extern batt_m_strbuf_StrBuf batt_m_strbuf_with_cap(batt_arena *arena, int64_t cap);
extern void batt_m_strbuf_StrBuf_push_byte(batt_arena *arena, batt_m_strbuf_StrBuf *self, uint8_t b);
extern void batt_m_strbuf_StrBuf_push_text(batt_arena *arena, batt_m_strbuf_StrBuf *self, batt_text s);
extern void batt_m_strbuf_StrBuf_push_line(batt_arena *arena, batt_m_strbuf_StrBuf *self, batt_text s);
extern void batt_m_strbuf_StrBuf_push_i64(batt_arena *arena, batt_m_strbuf_StrBuf *self, int64_t n);
extern void batt_m_strbuf_StrBuf_push_c_escaped(batt_arena *arena, batt_m_strbuf_StrBuf *self, batt_text s);
extern batt_text batt_m_strbuf_StrBuf_to_text(batt_arena *arena, const batt_m_strbuf_StrBuf *self);
extern int64_t batt_m_strbuf_StrBuf_len(batt_arena *arena, const batt_m_strbuf_StrBuf *self);
extern batt_text batt_m_strbuf_i64_to_text(batt_arena *arena, int64_t n);
extern batt_text batt_m_strbuf_text_trim(batt_arena *arena, batt_text s);
extern int64_t batt_m_strbuf_text_index_byte(batt_arena *arena, batt_text s, uint8_t b);
extern int64_t batt_m_strbuf_text_last_index_byte(batt_arena *arena, batt_text s, uint8_t b);
extern batt_text batt_m_strbuf_path_join(batt_arena *arena, batt_text a, batt_text b);
extern batt_text batt_m_strbuf_path_dir(batt_arena *arena, batt_text p);
extern batt_text batt_m_strbuf_path_base(batt_arena *arena, batt_text p);
extern batt_text batt_m_strbuf_path_trim_ext(batt_arena *arena, batt_text p);
extern batt_m_diag_Pos batt_m_diag_make_pos(batt_arena *arena, batt_text file, int64_t line, int64_t col);
extern batt_m_diag_Diag batt_m_diag_make(batt_arena *arena, batt_m_diag_Pos pos, batt_text message);
extern batt_text batt_m_diag_format(batt_arena *arena, batt_m_diag_Diag d);
extern batt_m_toml_ParseResult batt_m_toml_parse(batt_arena *arena, batt_text filename, batt_text content);
extern batt_text batt_m_token_kind_name(batt_arena *arena, batt_m_token_Kind k);
extern batt_m_token_Kind batt_m_token_lookup_ident(batt_arena *arena, batt_text s);
extern batt_m_diag_Pos batt_m_ast_expr_pos(batt_arena *arena, batt_m_ast_Expr e);
extern batt_m_diag_Pos batt_m_ast_stmt_pos(batt_arena *arena, batt_m_ast_Stmt s);
extern batt_m_lexer_LexResult batt_m_lexer_lex(batt_arena *arena, batt_text filename, batt_text src);
extern batt_m_parser_ParseSourceResult batt_m_parser_parse_source(batt_arena *arena, batt_text filename, batt_text src);
extern batt_m_parser_ParseHeaderResult batt_m_parser_parse_header(batt_arena *arena, batt_text filename, batt_text src);
extern batt_m_parser_ParsePlatformResult batt_m_parser_parse_platform(batt_arena *arena, batt_text filename, batt_text src);
extern batt_m_manifest_ResolveResult batt_m_manifest_parse_manifest(batt_arena *arena, batt_text filename, batt_text content);
extern batt_m_manifest_ResolveResult batt_m_manifest_resolve(batt_arena *arena, batt_Fs *fs, batt_Env *env, batt_text platform_name, batt_slice_text cli_paths);
extern batt_m_manifest_BuildConfig batt_m_manifest_effective_build(batt_arena *arena, batt_m_manifest_Manifest m, batt_text os_name);
extern batt_m_manifest_FlagsResult batt_m_manifest_resolve_build_flags(batt_arena *arena, batt_Proc *proc, batt_m_manifest_Manifest m, batt_text os_name);
extern batt_text batt_m_manifest_bp_path(batt_arena *arena, batt_m_manifest_Manifest m);
extern batt_slice_text batt_m_manifest_impl_paths(batt_arena *arena, batt_m_manifest_Manifest m);
extern batt_text batt_m_manifest_modules_dir(batt_arena *arena, batt_m_manifest_Manifest m);
extern batt_m_loader_LoadResult batt_m_loader_load(batt_arena *arena, batt_Fs *fs, batt_m_ast_SourceFile main_sf, batt_text main_dir, batt_text platform_modules_dir);
extern batt_m_checker_CheckResult batt_m_checker_check_program(batt_arena *arena, batt_m_ast_PlatformFile pf, batt_slice_m_loader_Module mods, batt_m_ast_SourceFile sf);
extern batt_text batt_m_codegen_emit_header(batt_arena *arena, batt_m_ast_PlatformFile pf, bool emit_lines);
extern batt_text batt_m_codegen_emit_common_header(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_text header_name, bool emit_lines);
extern batt_text batt_m_codegen_emit_module_source(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_text common_header, int64_t mod_idx, bool emit_lines);
extern batt_text batt_m_codegen_emit_main_source(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_text common_header, bool emit_lines);

static inline batt_m_strbuf_StrBuf _batt_call_fn_batt_m_strbuf_with_cap(batt_arena *arena, int64_t cap, const char *_batt_file, int _batt_line) {
    (void)_batt_file;
    (void)_batt_line;
#ifndef BATT_NO_CONTRACTS
    _BATT_CONTRACT_AT((cap >= INT64_C(0)), "requires failed: with_cap", _batt_file, _batt_line);
#endif
    return batt_m_strbuf_with_cap(arena, cap);
}

