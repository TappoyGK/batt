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

typedef struct batt_BuildOpts batt_BuildOpts;
typedef struct batt_HashState batt_HashState;
BATT_DECLARE_SLICE(BuildOpts, batt_BuildOpts)
BATT_DECLARE_SLICE(HashState, batt_HashState)
struct batt_BuildOpts {
    batt_text target;
    batt_text output;
    batt_slice_text plat_paths;
    bool no_contracts;
    bool unchecked;
    batt_slice_text run_args;
};
struct batt_HashState {
    int64_t h1;
    int64_t h2;
    int64_t total_len;
};
BATT_DEFINE_SLICE_OPS(BuildOpts, batt_BuildOpts)
BATT_DEFINE_SLICE_OPS(HashState, batt_HashState)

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

static batt_m_strbuf_StrBuf batt_m_strbuf_make(batt_arena *arena);
static batt_m_strbuf_StrBuf batt_m_strbuf_with_cap(batt_arena *arena, int64_t cap);
static void batt_m_strbuf_StrBuf_push_byte(batt_arena *arena, batt_m_strbuf_StrBuf *self, uint8_t b);
static void batt_m_strbuf_StrBuf_push_text(batt_arena *arena, batt_m_strbuf_StrBuf *self, batt_text s);
static void batt_m_strbuf_StrBuf_push_line(batt_arena *arena, batt_m_strbuf_StrBuf *self, batt_text s);
static void batt_m_strbuf_StrBuf_push_i64(batt_arena *arena, batt_m_strbuf_StrBuf *self, int64_t n);
static void batt_m_strbuf_StrBuf_push_c_escaped(batt_arena *arena, batt_m_strbuf_StrBuf *self, batt_text s);
static batt_text batt_m_strbuf_StrBuf_to_text(batt_arena *arena, const batt_m_strbuf_StrBuf *self);
static int64_t batt_m_strbuf_StrBuf_len(batt_arena *arena, const batt_m_strbuf_StrBuf *self);
static batt_text batt_m_strbuf_i64_to_text(batt_arena *arena, int64_t n);
static batt_text batt_m_strbuf_text_trim(batt_arena *arena, batt_text s);
static int64_t batt_m_strbuf_text_index_byte(batt_arena *arena, batt_text s, uint8_t b);
static int64_t batt_m_strbuf_text_last_index_byte(batt_arena *arena, batt_text s, uint8_t b);
static batt_text batt_m_strbuf_path_join(batt_arena *arena, batt_text a, batt_text b);
static batt_text batt_m_strbuf_path_dir(batt_arena *arena, batt_text p);
static batt_text batt_m_strbuf_path_base(batt_arena *arena, batt_text p);
static batt_text batt_m_strbuf_path_trim_ext(batt_arena *arena, batt_text p);
static void batt_m_strbuf_fn_ensure_cap(batt_arena *arena, batt_m_strbuf_StrBuf *b, int64_t add);
static bool batt_m_strbuf_fn_is_ws(batt_arena *arena, uint8_t b);
static batt_m_diag_Pos batt_m_diag_make_pos(batt_arena *arena, batt_text file, int64_t line, int64_t col);
static batt_m_diag_Diag batt_m_diag_make(batt_arena *arena, batt_m_diag_Pos pos, batt_text message);
static batt_text batt_m_diag_format(batt_arena *arena, batt_m_diag_Diag d);
static batt_m_toml_ParseResult batt_m_toml_parse(batt_arena *arena, batt_text filename, batt_text content);
static batt_text batt_m_toml_fn_strip_comment(batt_arena *arena, batt_text line);
static batt_m_toml_StrParseResult batt_m_toml_fn_parse_string_at(batt_arena *arena, batt_text s, int64_t start);
static batt_m_toml_StrParseResult batt_m_toml_fn_parse_string_exact(batt_arena *arena, batt_text val);
static bool batt_m_toml_fn_is_ws(batt_arena *arena, uint8_t b);
static batt_m_toml_ListParseResult batt_m_toml_fn_parse_string_list(batt_arena *arena, batt_text val);
static batt_text batt_m_token_kind_name(batt_arena *arena, batt_m_token_Kind k);
static batt_m_token_Kind batt_m_token_lookup_ident(batt_arena *arena, batt_text s);
static batt_m_diag_Pos batt_m_ast_expr_pos(batt_arena *arena, batt_m_ast_Expr e);
static batt_m_diag_Pos batt_m_ast_stmt_pos(batt_arena *arena, batt_m_ast_Stmt s);
static batt_m_lexer_LexResult batt_m_lexer_lex(batt_arena *arena, batt_text filename, batt_text src);
static batt_m_lexer_TokenList batt_m_lexer_fn_make_token_list(batt_arena *arena, int64_t cap);
static void batt_m_lexer_TokenList_push(batt_arena *arena, batt_m_lexer_TokenList *self, batt_m_token_Token t);
static bool batt_m_lexer_fn_is_letter(batt_arena *arena, uint8_t b);
static bool batt_m_lexer_fn_is_digit(batt_arena *arena, uint8_t b);
static int64_t batt_m_lexer_fn_utf8_seq_len(batt_arena *arena, batt_text s, int64_t i);
static bool batt_m_lexer_fn_is_valid_utf8(batt_arena *arena, batt_text s);
static batt_text batt_m_lexer_fn_single_byte_text(batt_arena *arena, uint8_t b);
static batt_m_lexer_StrScanRes batt_m_lexer_fn_scan_string_part(batt_arena *arena, batt_text filename, batt_text src, int64_t start_i, int64_t line, int64_t start_col, batt_m_diag_Pos tok_pos);
static batt_m_parser_ParseSourceResult batt_m_parser_parse_source(batt_arena *arena, batt_text filename, batt_text src);
static batt_m_parser_ParseHeaderResult batt_m_parser_parse_header(batt_arena *arena, batt_text filename, batt_text src);
static batt_m_parser_ParsePlatformResult batt_m_parser_parse_platform(batt_arena *arena, batt_text filename, batt_text src);
static batt_m_parser_Parser batt_m_parser_fn_make_parser(batt_arena *arena, batt_slice_m_token_Token tokens);
static batt_m_token_Token batt_m_parser_Parser_cur(batt_arena *arena, const batt_m_parser_Parser *self);
static batt_m_token_Token batt_m_parser_Parser_peek(batt_arena *arena, const batt_m_parser_Parser *self);
static batt_m_token_Token batt_m_parser_Parser_peek_at(batt_arena *arena, const batt_m_parser_Parser *self, int64_t offset);
static batt_m_token_Token batt_m_parser_Parser_next(batt_arena *arena, batt_m_parser_Parser *self);
static void batt_m_parser_Parser_fail(batt_arena *arena, batt_m_parser_Parser *self, batt_m_diag_Pos pos, batt_text msg);
static void batt_m_parser_Parser_fail_expected(batt_arena *arena, batt_m_parser_Parser *self, batt_m_diag_Pos pos, batt_text expected, batt_m_token_Kind got);
static batt_m_token_Token batt_m_parser_Parser_expect(batt_arena *arena, batt_m_parser_Parser *self, batt_m_token_Kind kind);
static void batt_m_parser_Parser_skip_optional_newline(batt_arena *arena, batt_m_parser_Parser *self);
static const batt_m_ast_Expr * batt_m_parser_fn_dummy_expr(batt_arena *arena, batt_m_diag_Pos pos);
static const batt_m_ast_Block * batt_m_parser_fn_dummy_block(batt_arena *arena, batt_m_diag_Pos pos);
static batt_m_ast_TypeExpr batt_m_parser_fn_dummy_type(batt_arena *arena, batt_m_diag_Pos pos);
static batt_m_ast_Signature batt_m_parser_fn_dummy_sig(batt_arena *arena, batt_m_diag_Pos pos);
static batt_m_parser_TypeRef batt_m_parser_Parser_parse_type_ref(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_TypeExpr batt_m_parser_Parser_parse_type(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_Param batt_m_parser_Parser_parse_param(batt_arena *arena, batt_m_parser_Parser *self);
static batt_slice_m_ast_Param batt_m_parser_Parser_parse_param_list(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_Signature batt_m_parser_Parser_parse_signature(batt_arena *arena, batt_m_parser_Parser *self);
static batt_slice_m_ast_ContractClause batt_m_parser_Parser_parse_contracts(batt_arena *arena, batt_m_parser_Parser *self);
static batt_slice_m_ast_UseDecl batt_m_parser_Parser_parse_use_decls(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_RefinedTypeDecl batt_m_parser_Parser_parse_refined_type_rest(batt_arena *arena, batt_m_parser_Parser *self, batt_m_diag_Pos pos, batt_text name);
static batt_m_ast_RefinedTypeDecl batt_m_parser_Parser_parse_refined_type_decl(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_FieldDecl batt_m_parser_Parser_parse_field_decl(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_StructDecl batt_m_parser_Parser_parse_struct_decl(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_Enumerator batt_m_parser_Parser_parse_enumerator(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_EnumDecl batt_m_parser_Parser_parse_enum_decl(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_FuncDecl batt_m_parser_Parser_parse_func_decl(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_HeaderFile batt_m_parser_Parser_parse_header_file(batt_arena *arena, batt_m_parser_Parser *self, batt_text filename);
static batt_m_ast_SourceFile batt_m_parser_Parser_parse_source_file(batt_arena *arena, batt_m_parser_Parser *self, batt_text filename);
static batt_m_ast_PlatformDecl batt_m_parser_Parser_parse_platform_decl(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_PlatformFile batt_m_parser_Parser_parse_platform_file(batt_arena *arena, batt_m_parser_Parser *self, batt_text filename);
static const batt_m_ast_Expr * batt_m_parser_Parser_parse_expr(batt_arena *arena, batt_m_parser_Parser *self);
static const batt_m_ast_Expr * batt_m_parser_Parser_parse_expr_no_struct_lit(batt_arena *arena, batt_m_parser_Parser *self);
static const batt_m_ast_Expr * batt_m_parser_Parser_parse_or(batt_arena *arena, batt_m_parser_Parser *self);
static const batt_m_ast_Expr * batt_m_parser_Parser_parse_and(batt_arena *arena, batt_m_parser_Parser *self);
static bool batt_m_parser_fn_is_rel_op(batt_arena *arena, batt_m_token_Kind k);
static const batt_m_ast_Expr * batt_m_parser_Parser_parse_rel(batt_arena *arena, batt_m_parser_Parser *self);
static const batt_m_ast_Expr * batt_m_parser_Parser_parse_add(batt_arena *arena, batt_m_parser_Parser *self);
static const batt_m_ast_Expr * batt_m_parser_Parser_parse_mul(batt_arena *arena, batt_m_parser_Parser *self);
static const batt_m_ast_Expr * batt_m_parser_Parser_parse_unary(batt_arena *arena, batt_m_parser_Parser *self);
static const batt_m_ast_Expr * batt_m_parser_Parser_parse_primary_expr(batt_arena *arena, batt_m_parser_Parser *self);
static const batt_m_ast_Expr * batt_m_parser_Parser_parse_operand(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_FieldInit batt_m_parser_Parser_parse_field_init(batt_arena *arena, batt_m_parser_Parser *self);
static const batt_m_ast_Expr * batt_m_parser_Parser_parse_struct_lit(batt_arena *arena, batt_m_parser_Parser *self, batt_m_diag_Pos pos, batt_text mod_name, batt_text type_name);
static batt_m_ast_CallArg batt_m_parser_Parser_parse_call_arg(batt_arena *arena, batt_m_parser_Parser *self);
static batt_slice_m_ast_CallArg batt_m_parser_Parser_parse_call_arg_list(batt_arena *arena, batt_m_parser_Parser *self);
static const batt_m_ast_Expr * batt_m_parser_Parser_parse_arguments(batt_arena *arena, batt_m_parser_Parser *self, const batt_m_ast_Expr *callee);
static const batt_m_ast_Block * batt_m_parser_Parser_parse_block(batt_arena *arena, batt_m_parser_Parser *self);
static bool batt_m_parser_Parser_is_ptr_field_assign_target(batt_arena *arena, const batt_m_parser_Parser *self);
static bool batt_m_parser_Parser_is_index_assign_target(batt_arena *arena, const batt_m_parser_Parser *self);
static bool batt_m_parser_Parser_is_assign_target(batt_arena *arena, const batt_m_parser_Parser *self);
static bool batt_m_parser_Parser_is_match_arm_start(batt_arena *arena, const batt_m_parser_Parser *self);
static batt_m_ast_Stmt batt_m_parser_Parser_parse_let_else_stmt(batt_arena *arena, batt_m_parser_Parser *self, batt_m_token_Token let_tok);
static batt_m_ast_Stmt batt_m_parser_Parser_parse_let_stmt(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_ElseBranch batt_m_parser_Parser_parse_else_branch(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_IfLetStmt batt_m_parser_Parser_parse_if_let_stmt_node(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_IfStmt batt_m_parser_Parser_parse_if_stmt_node(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_Stmt batt_m_parser_Parser_parse_while_stmt(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_MatchPattern batt_m_parser_Parser_parse_match_pattern(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_MatchArm batt_m_parser_Parser_parse_match_arm(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_Stmt batt_m_parser_Parser_parse_match_stmt(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_Stmt batt_m_parser_Parser_parse_stmt(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_manifest_ResolveResult batt_m_manifest_parse_manifest(batt_arena *arena, batt_text filename, batt_text content);
static batt_m_manifest_ResolveResult batt_m_manifest_resolve(batt_arena *arena, batt_Fs *fs, batt_Env *env, batt_text platform_name, batt_slice_text cli_paths);
static batt_m_manifest_BuildConfig batt_m_manifest_effective_build(batt_arena *arena, batt_m_manifest_Manifest m, batt_text os_name);
static batt_m_manifest_FlagsResult batt_m_manifest_resolve_build_flags(batt_arena *arena, batt_Proc *proc, batt_m_manifest_Manifest m, batt_text os_name);
static batt_text batt_m_manifest_bp_path(batt_arena *arena, batt_m_manifest_Manifest m);
static batt_slice_text batt_m_manifest_impl_paths(batt_arena *arena, batt_m_manifest_Manifest m);
static batt_text batt_m_manifest_modules_dir(batt_arena *arena, batt_m_manifest_Manifest m);
static batt_m_manifest_BuildConfig batt_m_manifest_fn_empty_build_config(batt_arena *arena);
static batt_slice_text batt_m_manifest_fn_concat_text_slices(batt_arena *arena, batt_slice_text a, batt_slice_text b);
static batt_slice_text batt_m_manifest_fn_split_byte(batt_arena *arena, batt_text s, uint8_t sep);
static batt_slice_text batt_m_manifest_fn_split_fields(batt_arena *arena, batt_text s);
static batt_m_diag_Diag batt_m_manifest_BuildConfig_apply_key(batt_arena *arena, batt_m_manifest_BuildConfig *self, batt_text filename, int64_t line, batt_text key, batt_m_toml_Value val);
static batt_m_loader_LoadResult batt_m_loader_load(batt_arena *arena, batt_Fs *fs, batt_m_ast_SourceFile main_sf, batt_text main_dir, batt_text platform_modules_dir);
static batt_m_loader_Module batt_m_loader_fn_dummy_module(batt_arena *arena);
static batt_m_loader_LoaderState batt_m_loader_fn_make_loader(batt_arena *arena, batt_text platform_name, batt_text platform_modules_dir);
static bool batt_m_loader_fn_contains_name(batt_arena *arena, batt_slice_text arr, int64_t cnt, batt_text name);
static void batt_m_loader_LoaderState_push_visiting(batt_arena *arena, batt_m_loader_LoaderState *self, batt_text name);
static void batt_m_loader_LoaderState_pop_visiting(batt_arena *arena, batt_m_loader_LoaderState *self);
static void batt_m_loader_LoaderState_push_visited(batt_arena *arena, batt_m_loader_LoaderState *self, batt_text name);
static void batt_m_loader_LoaderState_push_order(batt_arena *arena, batt_m_loader_LoaderState *self, batt_m_loader_Module m);
static void batt_m_loader_LoaderState_fail(batt_arena *arena, batt_m_loader_LoaderState *self, batt_m_diag_Pos pos, batt_text msg);
static batt_text batt_m_loader_fn_find_header(batt_arena *arena, batt_Fs *fs, batt_text name, batt_text from_dir, batt_text platform_modules_dir);
static void batt_m_loader_fn_load_one(batt_arena *arena, batt_Fs *fs, batt_m_loader_LoaderState *st, batt_text name, batt_text from_dir, batt_m_diag_Pos ref_pos);
static batt_m_checker_CheckResult batt_m_checker_check_program(batt_arena *arena, batt_m_ast_PlatformFile pf, batt_slice_m_loader_Module mods, batt_m_ast_SourceFile sf);
static int64_t batt_m_checker_fn_parse_i64_lit(batt_arena *arena, batt_text s);
static bool batt_m_checker_fn_is_valid_i64_decimal(batt_arena *arena, batt_text s);
static bool batt_m_checker_fn_is_valid_i32_decimal(batt_arena *arena, batt_text s);
static int64_t batt_m_checker_Checker_declare_type(batt_arena *arena, batt_m_checker_Checker *self, batt_m_diag_Pos pos, batt_text name, batt_m_checker_TypeKind kind, bool is_platform, bool is_mod_pub);
static int64_t batt_m_checker_Checker_register_enum_header(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_EnumDecl d, bool is_platform, bool is_mod_pub);
static batt_m_checker_Type batt_m_checker_Checker_resolve_type(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_TypeExpr te);
static batt_m_checker_ResolvedSig batt_m_checker_Checker_resolve_signature(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_Signature sig);
static void batt_m_checker_Checker_resolve_refined_bases(batt_arena *arena, batt_m_checker_Checker *self, batt_slice_m_ast_RefinedTypeDecl decls);
static void batt_m_checker_Checker_resolve_struct_fields(batt_arena *arena, batt_m_checker_Checker *self, batt_slice_m_ast_StructDecl decls);
static void batt_m_checker_Checker_resolve_enum_bodies(batt_arena *arena, batt_m_checker_Checker *self, batt_slice_m_ast_EnumDecl decls);
static void batt_m_checker_Checker_check_value_cycles_dfs(batt_arena *arena, batt_m_checker_Checker *self, int64_t tid, batt_mut_slice_i64 state);
static void batt_m_checker_Checker_check_value_cycles(batt_arena *arena, batt_m_checker_Checker *self, batt_slice_i64 type_ids);
static void batt_m_checker_Checker_check_refined_predicates(batt_arena *arena, batt_m_checker_Checker *self, batt_slice_m_ast_RefinedTypeDecl decls);
static void batt_m_checker_Checker_check_contracts_with_self(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_Signature ast_sig, batt_m_checker_ResolvedSig sig, batt_slice_m_ast_ContractClause contracts, bool has_mself, batt_m_checker_Type mself);
static void batt_m_checker_Checker_declare_operation(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_OperationDecl d);
static void batt_m_checker_Checker_check_platform(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_PlatformFile pf);
static void batt_m_checker_Checker_register_method_op(batt_arena *arena, batt_m_checker_Checker *self, batt_m_diag_Pos pos, int64_t recv_tid, bool recv_mutate, batt_text name, batt_m_checker_ResolvedSig sig, int64_t fid);
static void batt_m_checker_Checker_check_module(batt_arena *arena, batt_m_checker_Checker *self, batt_m_loader_Module mod_ast);
static void batt_m_checker_Checker_check_source(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_SourceFile sf);
static batt_m_checker_ResolvedSig batt_m_checker_fn_dummy_sig(batt_arena *arena);
static batt_m_ast_Signature batt_m_checker_fn_dummy_ast_sig(batt_arena *arena);
static batt_m_ast_OperationDecl batt_m_checker_fn_dummy_op_decl(batt_arena *arena);
static batt_m_ast_RefinedTypeDecl batt_m_checker_fn_dummy_refined_decl(batt_arena *arena);
static batt_m_checker_NamedType batt_m_checker_fn_dummy_named_type(batt_arena *arena);
static batt_m_checker_EntryInfo batt_m_checker_fn_dummy_entry_info(batt_arena *arena);
static batt_m_checker_FuncInfo batt_m_checker_fn_dummy_func_info(batt_arena *arena);
static batt_m_checker_ModuleInfo batt_m_checker_fn_dummy_module_info(batt_arena *arena);
static batt_m_checker_VarInfo batt_m_checker_fn_dummy_var(batt_arena *arena);
static batt_m_checker_EffParamInfo batt_m_checker_fn_dummy_eff(batt_arena *arena);
static batt_slice_i64 batt_m_checker_fn_append_i64(batt_arena *arena, batt_slice_i64 arr, int64_t v);
static batt_slice_m_checker_OpInfo batt_m_checker_fn_append_op(batt_arena *arena, batt_slice_m_checker_OpInfo arr, batt_m_checker_OpInfo op);
static void batt_m_checker_Checker_fail(batt_arena *arena, batt_m_checker_Checker *self, batt_m_diag_Pos pos, batt_text msg);
static int64_t batt_m_checker_Checker_add_type(batt_arena *arena, batt_m_checker_Checker *self, batt_m_checker_NamedType nt);
static void batt_m_checker_Checker_add_platform_type_id(batt_arena *arena, batt_m_checker_Checker *self, int64_t tid);
static void batt_m_checker_Checker_add_main_type_id(batt_arena *arena, batt_m_checker_Checker *self, int64_t tid);
static int64_t batt_m_checker_Checker_add_entry(batt_arena *arena, batt_m_checker_Checker *self, batt_m_checker_EntryInfo ei);
static int64_t batt_m_checker_Checker_add_func(batt_arena *arena, batt_m_checker_Checker *self, batt_m_checker_FuncInfo fi);
static void batt_m_checker_Checker_add_main_func_id(batt_arena *arena, batt_m_checker_Checker *self, int64_t fid);
static int64_t batt_m_checker_Checker_add_module(batt_arena *arena, batt_m_checker_Checker *self, batt_m_checker_ModuleInfo mi);
static void batt_m_checker_Checker_add_op(batt_arena *arena, batt_m_checker_Checker *self, int64_t owner_id, batt_m_checker_OpInfo op);
static int64_t batt_m_checker_Checker_find_module_by_name(batt_arena *arena, const batt_m_checker_Checker *self, batt_text name);
static int64_t batt_m_checker_Checker_find_use_alias(batt_arena *arena, const batt_m_checker_Checker *self, batt_text alias);
static void batt_m_checker_Checker_set_uses(batt_arena *arena, batt_m_checker_Checker *self, batt_slice_m_ast_UseDecl uses);
static int64_t batt_m_checker_Checker_find_type_in_list(batt_arena *arena, const batt_m_checker_Checker *self, batt_slice_i64 ids, batt_text name);
static int64_t batt_m_checker_Checker_find_builtin_type(batt_arena *arena, const batt_m_checker_Checker *self, batt_text name);
static int64_t batt_m_checker_Checker_find_platform_type(batt_arena *arena, const batt_m_checker_Checker *self, batt_text name);
static int64_t batt_m_checker_Checker_find_main_type(batt_arena *arena, const batt_m_checker_Checker *self, batt_text name);
static int64_t batt_m_checker_Checker_find_local_declared_type(batt_arena *arena, const batt_m_checker_Checker *self, batt_text name);
static int64_t batt_m_checker_Checker_lookup_type(batt_arena *arena, batt_m_checker_Checker *self, batt_m_diag_Pos pos, batt_text mod_alias, batt_text name);
static int64_t batt_m_checker_Checker_find_func_in_list(batt_arena *arena, const batt_m_checker_Checker *self, batt_slice_i64 ids, batt_text name);
static int64_t batt_m_checker_Checker_find_entry(batt_arena *arena, const batt_m_checker_Checker *self, batt_text name);
static void batt_m_checker_Checker_push_scope(batt_arena *arena, batt_m_checker_Checker *self);
static void batt_m_checker_Checker_pop_scope(batt_arena *arena, batt_m_checker_Checker *self);
static int64_t batt_m_checker_Checker_lookup_var(batt_arena *arena, const batt_m_checker_Checker *self, batt_text name);
static void batt_m_checker_Checker_declare_var(batt_arena *arena, batt_m_checker_Checker *self, batt_m_diag_Pos pos, batt_m_checker_VarInfo info);
static void batt_m_checker_Checker_add_eff_param(batt_arena *arena, batt_m_checker_Checker *self, batt_text name, batt_m_diag_Pos pos);
static void batt_m_checker_Checker_mark_eff_used(batt_arena *arena, batt_m_checker_Checker *self, const batt_m_ast_Expr *expr);
static batt_m_checker_Checker * batt_m_checker_fn_make_checker(batt_arena *arena);
static batt_m_checker_ExprRes batt_m_checker_fn_empty_expr_res(batt_arena *arena);
static batt_m_checker_Type batt_m_checker_Checker_read_only_view(batt_arena *arena, batt_m_checker_Checker *self, batt_m_diag_Pos pos, batt_m_checker_Type t);
static batt_m_checker_ExprRes batt_m_checker_Checker_check_expr(batt_arena *arena, batt_m_checker_Checker *self, const batt_m_ast_Expr *expr);
static batt_m_checker_ExprRes batt_m_checker_Checker_check_expr_expected(batt_arena *arena, batt_m_checker_Checker *self, const batt_m_ast_Expr *expr, bool has_exp, batt_m_checker_Type exp_t);
static batt_m_checker_ExprRes batt_m_checker_Checker_check_selector_expr(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_SelectorExpr e);
static batt_m_checker_ExprRes batt_m_checker_Checker_check_binary_expr(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_BinaryExpr e);
static void batt_m_checker_Checker_check_call_args(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_CallExpr call, batt_m_checker_ResolvedSig sig);
static batt_m_checker_ExprRes batt_m_checker_Checker_check_variant_call(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_CallExpr call, int64_t tid, batt_text vname);
static batt_m_checker_ExprRes batt_m_checker_Checker_check_call(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_CallExpr call);
static bool batt_m_checker_fn_ends_with_terminating(batt_arena *arena, batt_slice_m_ast_Stmt stmts);
static bool batt_m_checker_fn_ends_with_diverging(batt_arena *arena, batt_slice_m_ast_Stmt stmts);
static void batt_m_checker_Checker_check_func_body(batt_arena *arena, batt_m_checker_Checker *self, int64_t fid);
static void batt_m_checker_Checker_check_block(batt_arena *arena, batt_m_checker_Checker *self, const batt_m_ast_Block *b);
static void batt_m_checker_Checker_check_if_stmt(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_IfStmt s);
static void batt_m_checker_Checker_check_if_let_stmt(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_IfLetStmt s);
static void batt_m_checker_Checker_check_stmt(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_Stmt stmt);
static batt_m_checker_Type batt_m_checker_fn_void_type(batt_arena *arena);
static batt_m_checker_Type batt_m_checker_fn_value_type(batt_arena *arena, int64_t tid);
static int64_t batt_m_checker_fn_underlying_id(batt_arena *arena, batt_slice_m_checker_NamedType types, int64_t tid);
static batt_m_checker_Type batt_m_checker_fn_type_underlying(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t);
static bool batt_m_checker_fn_type_equal(batt_arena *arena, batt_m_checker_Type a, batt_m_checker_Type b);
static bool batt_m_checker_fn_type_compatible(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type actual, batt_m_checker_Type target);
static bool batt_m_checker_fn_type_is_effect(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t);
static bool batt_m_checker_fn_type_is_int(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t);
static batt_text batt_m_checker_fn_type_str(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t);
static bool batt_m_checker_fn_contains_mut_ref_dfs(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t, batt_mut_slice_bool seen);
static bool batt_m_checker_fn_type_contains_mut_ref(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t);
static bool batt_m_checker_fn_contains_arena_ref_dfs(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t, batt_mut_slice_bool seen);
static bool batt_m_checker_fn_type_contains_arena_ref(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t);
static bool batt_m_checker_fn_sig_equal(batt_arena *arena, batt_m_checker_ResolvedSig a, batt_m_checker_ResolvedSig b);
static int64_t batt_m_checker_fn_find_field(batt_arena *arena, batt_m_checker_NamedType nt, batt_text name);
static int64_t batt_m_checker_fn_find_enum_value(batt_arena *arena, batt_m_checker_NamedType nt, batt_text name);
static int64_t batt_m_checker_fn_find_variant(batt_arena *arena, batt_m_checker_NamedType nt, batt_text name);
static int64_t batt_m_checker_fn_find_op(batt_arena *arena, batt_m_checker_NamedType nt, batt_text name);
static batt_text batt_m_codegen_emit_header(batt_arena *arena, batt_m_ast_PlatformFile pf, bool emit_lines);
static batt_text batt_m_codegen_emit_source(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_text header_name, bool emit_lines);
static batt_text batt_m_codegen_emit_common_header(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_text header_name, bool emit_lines);
static batt_text batt_m_codegen_emit_module_source(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_text common_header, int64_t mod_idx, bool emit_lines);
static batt_text batt_m_codegen_emit_main_source(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_text common_header, bool emit_lines);
static batt_m_checker_Type batt_m_codegen_fn_void_t(batt_arena *arena);
static batt_m_checker_Type batt_m_codegen_fn_val_t(batt_arena *arena, int64_t tid);
static int64_t batt_m_codegen_fn_underlying_tid(batt_arena *arena, batt_slice_m_checker_NamedType types, int64_t tid);
static bool batt_m_codegen_fn_is_refined_type(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t);
static bool batt_m_codegen_fn_has_any_payload(batt_arena *arena, batt_m_checker_NamedType nt);
static int64_t batt_m_codegen_fn_find_field_idx(batt_arena *arena, batt_m_checker_NamedType nt, batt_text name);
static int64_t batt_m_codegen_fn_find_enum_val_idx(batt_arena *arena, batt_m_checker_NamedType nt, batt_text name);
static int64_t batt_m_codegen_fn_find_variant_idx(batt_arena *arena, batt_m_checker_NamedType nt, batt_text name);
static int64_t batt_m_codegen_fn_find_op_idx(batt_arena *arena, batt_m_checker_NamedType nt, batt_text name);
static void batt_m_codegen_Emitter_push_scope(batt_arena *arena, batt_m_codegen_Emitter *self);
static void batt_m_codegen_Emitter_pop_scope(batt_arena *arena, batt_m_codegen_Emitter *self);
static void batt_m_codegen_Emitter_add_var(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text name, batt_m_checker_Type typ);
static int64_t batt_m_codegen_Emitter_lookup_var(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text name);
static batt_text batt_m_codegen_Emitter_lookup_rename(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text name);
static void batt_m_codegen_Emitter_set_uses(batt_arena *arena, batt_m_codegen_Emitter *self, batt_slice_m_ast_UseDecl uses);
static int64_t batt_m_codegen_Emitter_find_use_mod(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text alias);
static int64_t batt_m_codegen_Emitter_find_type_in_ids(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_slice_i64 ids, batt_text name);
static int64_t batt_m_codegen_Emitter_lookup_type_id(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text mod_alias, batt_text name);
static int64_t batt_m_codegen_Emitter_find_func_in_ids(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_slice_i64 ids, batt_text name);
static batt_m_checker_Type batt_m_codegen_Emitter_resolve_type_expr(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_ast_TypeExpr te);
static batt_text batt_m_codegen_fn_type_helper_key(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t);
static batt_text batt_m_codegen_Emitter_register_new_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_checker_Type t);
static batt_text batt_m_codegen_Emitter_register_keep_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_checker_Type t);
static void batt_m_codegen_Emitter_emit_new_keep_helpers(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b);
static batt_text batt_m_codegen_Emitter_register_inspect_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_checker_Type t);
static void batt_m_codegen_Emitter_emit_inspect_helpers(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b);
static void batt_m_codegen_fn_emit_named_type_group(batt_arena *arena, batt_m_strbuf_StrBuf *b, batt_slice_m_checker_NamedType types, batt_slice_i64 ids);
static batt_m_codegen_FormattedParams batt_m_codegen_fn_format_resolved_params(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_ast_Signature ast_sig, batt_m_checker_ResolvedSig sig, batt_text leading);
static batt_text batt_m_codegen_fn_format_arg_names(batt_arena *arena, batt_m_ast_Signature ast_sig, batt_text leading);
static batt_text batt_m_codegen_fn_func_leading_param(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_FuncInfo fi);
static batt_text batt_m_codegen_fn_func_leading_args(batt_arena *arena, batt_m_checker_FuncInfo fi);
static bool batt_m_codegen_fn_has_contract_kind(batt_arena *arena, batt_slice_m_ast_ContractClause contracts, bool want_ensures);
static bool batt_m_codegen_fn_has_refined_param(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_ResolvedSig sig);
static bool batt_m_codegen_fn_func_has_requires(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_m_checker_FuncInfo fi);
static bool batt_m_codegen_fn_func_has_ensures(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_m_checker_FuncInfo fi);
static bool batt_m_codegen_fn_func_needs_wrapper(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_m_checker_FuncInfo fi);
static bool batt_m_codegen_fn_op_needs_wrapper(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_OpInfo op);
static bool batt_m_codegen_fn_struct_has_refined_field(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_NamedType nt);
static void batt_m_codegen_Emitter_emit_refined_pred(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_checker_NamedType nt);
static void batt_m_codegen_Emitter_emit_struct_ctor(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_checker_NamedType nt);
static void batt_m_codegen_Emitter_emit_param_refinements(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_ast_Signature ast_sig, batt_m_checker_ResolvedSig sig, bool at_call_site, batt_text indent);
static batt_slice_m_codegen_RenameEntry batt_m_codegen_fn_build_renames(batt_arena *arena, batt_m_ast_Signature from_sig, batt_m_ast_Signature to_sig);
static void batt_m_codegen_Emitter_emit_contract_list(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_slice_m_ast_ContractClause contracts, bool want_ensures, bool at_call_site, batt_text label, batt_text indent);
static void batt_m_codegen_Emitter_emit_func_contracts(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_checker_FuncInfo fi, bool want_ensures, bool at_call_site, batt_text indent);
static void batt_m_codegen_Emitter_setup_param_scope(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_ast_Signature ast_sig, batt_m_checker_ResolvedSig sig);
static void batt_m_codegen_Emitter_set_func_context(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_checker_FuncInfo fi);
static batt_text batt_m_codegen_Emitter_adapt_slice_ro(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text code, batt_m_checker_Type actual, batt_m_checker_Type target);
static batt_text batt_m_codegen_Emitter_emit_expr_as(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_ast_Expr *expr, batt_m_checker_Type target);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_expr(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_ast_Expr *expr);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_expr_expected(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_ast_Expr *expr, bool has_exp, batt_m_checker_Type exp_t);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_binary_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_ast_BinaryExpr e);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_enum_sel(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t tid, batt_text item_name);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_selector_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_ast_SelectorExpr e);
static void batt_m_codegen_Emitter_emit_call_args_list(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_ast_CallExpr call, batt_m_checker_ResolvedSig sig, bool has_leading);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_func_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_ast_CallExpr call, int64_t fid);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_variant_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_ast_CallExpr call, int64_t tid, batt_text vname);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_call_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_ast_CallExpr call);
static batt_text batt_m_codegen_fn_c_type_name(batt_arena *arena, batt_text name);
static batt_text batt_m_codegen_fn_c_ast_type(batt_arena *arena, batt_m_ast_TypeExpr te);
static batt_text batt_m_codegen_fn_c_ast_return_type(batt_arena *arena, batt_m_ast_OptTypeExpr rt);
static batt_text batt_m_codegen_fn_c_resolved_type(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t);
static batt_text batt_m_codegen_fn_c_resolved_return_type(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_ResolvedSig sig);
static void batt_m_codegen_fn_push_param_decl(batt_arena *arena, batt_m_strbuf_StrBuf *b, batt_text ctype, batt_text name);
static batt_text batt_m_codegen_fn_format_ast_params(batt_arena *arena, batt_m_ast_Signature sig, batt_text leading);
static void batt_m_codegen_fn_emit_bp_struct(batt_arena *arena, batt_m_strbuf_StrBuf *b, batt_m_ast_StructDecl d);
static void batt_m_codegen_fn_emit_bp_enum(batt_arena *arena, batt_m_strbuf_StrBuf *b, batt_m_ast_EnumDecl d);
static void batt_m_codegen_fn_push_line_directive(batt_arena *arena, batt_m_strbuf_StrBuf *b, bool emit_lines, batt_text file, int64_t line);
static void batt_m_codegen_fn_push_synthetic_line(batt_arena *arena, batt_m_strbuf_StrBuf *b, bool emit_lines, batt_text tag);
static void batt_m_codegen_fn_emit_runtime_header(batt_arena *arena, batt_m_strbuf_StrBuf *b);
static batt_m_codegen_Emitter * batt_m_codegen_fn_new_emitter(batt_arena *arena, batt_m_checker_CheckedProgram prog, bool emit_lines);
static void batt_m_codegen_Emitter_emit_func_wrapper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, int64_t fi_idx);
static void batt_m_codegen_Emitter_emit_func_def(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, int64_t fi_idx, bool is_extern);
static void batt_m_codegen_Emitter_emit_refinement_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_diag_Pos pos, batt_m_checker_Type t, batt_text expr_code, batt_text indent);
static void batt_m_codegen_Emitter_emit_unwind_arenas(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, int64_t down_to, batt_text indent);
static void batt_m_codegen_Emitter_emit_block_stmts(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_slice_m_ast_Stmt stmts, batt_text indent);
static batt_text batt_m_codegen_fn_strip_outer_parens(batt_arena *arena, batt_text s);
static void batt_m_codegen_Emitter_emit_if_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_ast_IfStmt s, batt_text indent, bool is_else_if);
static void batt_m_codegen_Emitter_emit_if_let_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_ast_IfLetStmt s, batt_text indent);
static void batt_m_codegen_Emitter_emit_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_ast_Stmt stmt, batt_text indent);
static void batt_fn_print_usage(batt_arena *arena, batt_Cli *cli);
static int64_t batt_fn_inspect_toml(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text path);
static int64_t batt_fn_inspect_parse(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text path);
static int64_t batt_fn_inspect_load(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Env *env, batt_text main_path, batt_slice_text plat_paths);
static int64_t batt_fn_run_check(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Env *env, batt_text main_path, batt_slice_text plat_paths);
static int64_t batt_fn_run_emit_bp(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text bp_path);
static int64_t batt_fn_emit_loaded_source(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_m_ast_SourceFile sf, batt_text main_path, batt_m_manifest_Manifest m);
static int64_t batt_fn_run_emit(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Env *env, batt_text target, batt_slice_text plat_paths);
static batt_mut_slice_text batt_fn_append_text_item(batt_arena *arena, batt_mut_slice_text arr, int64_t cnt, batt_text val);
static batt_BuildOpts batt_fn_parse_build_opts(batt_arena *arena, batt_Cli *cli, int64_t start_idx, int64_t argc, bool allow_output);
static batt_HashState batt_fn_make_hash(batt_arena *arena);
static void batt_HashState_update_text(batt_arena *arena, batt_HashState *self, batt_text s);
static batt_text batt_HashState_to_key(batt_arena *arena, const batt_HashState *self);
static batt_text batt_fn_resolve_cache_dir(batt_arena *arena, batt_Fs *fs, batt_Env *env);
static batt_text batt_fn_compile_unit_cached(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_text cache_dir, batt_text tmp_dir, batt_text unit_name, batt_text c_code, batt_text existing_c_path, batt_HashState base_hash, batt_BuildOpts opts, batt_slice_text cflags);
static int64_t batt_fn_compile_to_binary(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_Env *env, batt_BuildOpts opts, batt_text out_path, batt_text tmp_dir);
static int64_t batt_fn_run_build(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_Env *env, batt_BuildOpts opts);
static int64_t batt_fn_run_exec(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_Env *env, batt_BuildOpts opts);

static inline batt_m_strbuf_StrBuf _batt_call_fn_batt_m_strbuf_with_cap(batt_arena *arena, int64_t cap, const char *_batt_file, int _batt_line) {
    (void)_batt_file;
    (void)_batt_line;
#ifndef BATT_NO_CONTRACTS
    _BATT_CONTRACT_AT((cap >= INT64_C(0)), "requires failed: with_cap", _batt_file, _batt_line);
#endif
    return batt_m_strbuf_with_cap(arena, cap);
}

static inline void _batt_call_fn_batt_m_strbuf_fn_ensure_cap(batt_arena *arena, batt_m_strbuf_StrBuf *b, int64_t add, const char *_batt_file, int _batt_line) {
    (void)_batt_file;
    (void)_batt_line;
#ifndef BATT_NO_CONTRACTS
    _BATT_CONTRACT_AT((add >= INT64_C(0)), "requires failed: ensure_cap", _batt_file, _batt_line);
#endif
    batt_m_strbuf_fn_ensure_cap(arena, b, add);
}

static inline batt_m_ast_Expr *_batt_new_m_ast_Expr(batt_arena *arena, batt_m_ast_Expr val) {
    batt_m_ast_Expr *p = BATT_ARENA_NEW(arena, batt_m_ast_Expr);
    *p = val;
    return p;
}

static inline batt_m_ast_Block *_batt_new_m_ast_Block(batt_arena *arena, batt_m_ast_Block val) {
    batt_m_ast_Block *p = BATT_ARENA_NEW(arena, batt_m_ast_Block);
    *p = val;
    return p;
}

static inline batt_m_ast_IfLetStmt *_batt_new_m_ast_IfLetStmt(batt_arena *arena, batt_m_ast_IfLetStmt val) {
    batt_m_ast_IfLetStmt *p = BATT_ARENA_NEW(arena, batt_m_ast_IfLetStmt);
    *p = val;
    return p;
}

static inline batt_m_ast_IfStmt *_batt_new_m_ast_IfStmt(batt_arena *arena, batt_m_ast_IfStmt val) {
    batt_m_ast_IfStmt *p = BATT_ARENA_NEW(arena, batt_m_ast_IfStmt);
    *p = val;
    return p;
}

static inline batt_m_loader_LoaderState *_batt_new_m_loader_LoaderState(batt_arena *arena, batt_m_loader_LoaderState val) {
    batt_m_loader_LoaderState *p = BATT_ARENA_NEW(arena, batt_m_loader_LoaderState);
    *p = val;
    return p;
}

static inline batt_m_checker_Checker *_batt_new_m_checker_Checker(batt_arena *arena, batt_m_checker_Checker val) {
    batt_m_checker_Checker *p = BATT_ARENA_NEW(arena, batt_m_checker_Checker);
    *p = val;
    return p;
}

static inline batt_m_strbuf_StrBuf *_batt_new_m_strbuf_StrBuf(batt_arena *arena, batt_m_strbuf_StrBuf val) {
    batt_m_strbuf_StrBuf *p = BATT_ARENA_NEW(arena, batt_m_strbuf_StrBuf);
    *p = val;
    return p;
}

static inline batt_m_codegen_Emitter *_batt_new_m_codegen_Emitter(batt_arena *arena, batt_m_codegen_Emitter val) {
    batt_m_codegen_Emitter *p = BATT_ARENA_NEW(arena, batt_m_codegen_Emitter);
    *p = val;
    return p;
}

static batt_m_strbuf_StrBuf batt_m_strbuf_make(batt_arena *arena) {
    (void)arena;
    return _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(64), __FILE__, __LINE__);
}

static batt_m_strbuf_StrBuf batt_m_strbuf_with_cap(batt_arena *arena, int64_t cap) {
    (void)arena;
    int64_t init_cap = cap;
    if (init_cap < INT64_C(16)) {
        init_cap = INT64_C(16);
    }
    return ((batt_m_strbuf_StrBuf){ .data = _batt_new_slice_fill_u8(arena, ((uint8_t)0), init_cap, __FILE__, __LINE__), .used = INT64_C(0) });
}

static void batt_m_strbuf_StrBuf_push_byte(batt_arena *arena, batt_m_strbuf_StrBuf *self, uint8_t b) {
    (void)arena;
    (void)self;
    _batt_call_fn_batt_m_strbuf_fn_ensure_cap(arena, self, INT64_C(1), __FILE__, __LINE__);
    _batt_mut_slice_set_u8(self->data, (self->used), b, __FILE__, __LINE__);
    self->used = batt_add_i64((self->used), INT64_C(1));
}

static void batt_m_strbuf_StrBuf_push_text(batt_arena *arena, batt_m_strbuf_StrBuf *self, batt_text s) {
    (void)arena;
    (void)self;
    int64_t n = batt_text_len(s);
    if (n == INT64_C(0)) {
        return;
    }
    _batt_call_fn_batt_m_strbuf_fn_ensure_cap(arena, self, n, __FILE__, __LINE__);
    int64_t i = INT64_C(0);
    while (i < n) {
        _batt_mut_slice_set_u8(self->data, batt_add_i64((self->used), i), batt_text_byte(s, i), __FILE__, __LINE__);
        i = batt_add_i64(i, INT64_C(1));
    }
    self->used = batt_add_i64((self->used), n);
}

static void batt_m_strbuf_StrBuf_push_line(batt_arena *arena, batt_m_strbuf_StrBuf *self, batt_text s) {
    (void)arena;
    (void)self;
    batt_m_strbuf_StrBuf_push_text(arena, self, s);
    batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)10));
}

static void batt_m_strbuf_StrBuf_push_i64(batt_arena *arena, batt_m_strbuf_StrBuf *self, int64_t n) {
    (void)arena;
    (void)self;
    if (n == INT64_C(0)) {
        batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)48));
        return;
    }
    if (n == batt_sub_i64(batt_neg_i64(INT64_C(9223372036854775807)), INT64_C(1))) {
        batt_m_strbuf_StrBuf_push_text(arena, self, BATT_TEXT("-9223372036854775808"));
        return;
    }
    int64_t v = n;
    if (v < INT64_C(0)) {
        batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)45));
        v = batt_neg_i64(v);
    }
    batt_mut_slice_u8 digits = _batt_new_slice_fill_u8(arena, ((uint8_t)0), INT64_C(24), __FILE__, __LINE__);
    int64_t count = INT64_C(0);
    while (v > INT64_C(0)) {
        int64_t d = batt_mod_i64(v, INT64_C(10));
        _batt_mut_slice_set_u8(digits, count, batt_i64_to_u8((batt_add_i64(INT64_C(48), d))), __FILE__, __LINE__);
        count = batt_add_i64(count, INT64_C(1));
        v = batt_div_i64(v, INT64_C(10));
    }
    _batt_call_fn_batt_m_strbuf_fn_ensure_cap(arena, self, count, __FILE__, __LINE__);
    int64_t i = batt_sub_i64(count, INT64_C(1));
    while (i >= INT64_C(0)) {
        _batt_mut_slice_set_u8(self->data, (self->used), _batt_mut_slice_get_u8(digits, i, __FILE__, __LINE__), __FILE__, __LINE__);
        self->used = batt_add_i64((self->used), INT64_C(1));
        i = batt_sub_i64(i, INT64_C(1));
    }
}

static void batt_m_strbuf_StrBuf_push_c_escaped(batt_arena *arena, batt_m_strbuf_StrBuf *self, batt_text s) {
    (void)arena;
    (void)self;
    int64_t n = batt_text_len(s);
    int64_t i = INT64_C(0);
    while (i < n) {
        uint8_t ch = batt_text_byte(s, i);
        if (ch == ((uint8_t)92)) {
            batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)92));
            batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)92));
        } else if (ch == ((uint8_t)34)) {
            batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)92));
            batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)34));
        } else if (ch == ((uint8_t)10)) {
            batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)92));
            batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)110));
        } else if (ch == ((uint8_t)13)) {
            batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)92));
            batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)114));
        } else if (ch == ((uint8_t)9)) {
            batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)92));
            batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)116));
        } else if (ch == ((uint8_t)0)) {
            batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)92));
            batt_m_strbuf_StrBuf_push_byte(arena, self, ((uint8_t)48));
        } else {
            batt_m_strbuf_StrBuf_push_byte(arena, self, ch);
        }
        i = batt_add_i64(i, INT64_C(1));
    }
}

static batt_text batt_m_strbuf_StrBuf_to_text(batt_arena *arena, const batt_m_strbuf_StrBuf *self) {
    (void)arena;
    (void)self;
    if ((self->used) == INT64_C(0)) {
        return BATT_TEXT("");
    }
    return batt_mut_u8_slice_to_text(arena, _batt_mut_slice_sub_u8((self->data), INT64_C(0), true, (self->used), __FILE__, __LINE__));
}

static int64_t batt_m_strbuf_StrBuf_len(batt_arena *arena, const batt_m_strbuf_StrBuf *self) {
    (void)arena;
    (void)self;
    {
        int64_t _batt_result = (self->used);
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((_batt_result >= INT64_C(0)), "ensures failed: len");
#endif
        return _batt_result;
    }
}

static batt_text batt_m_strbuf_i64_to_text(batt_arena *arena, int64_t n) {
    (void)arena;
    batt_m_strbuf_StrBuf b = _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(24), __FILE__, __LINE__);
    batt_m_strbuf_StrBuf_push_i64(arena, &(b), n);
    return batt_m_strbuf_StrBuf_to_text(arena, &(b));
}

static batt_text batt_m_strbuf_text_trim(batt_arena *arena, batt_text s) {
    (void)arena;
    int64_t n = batt_text_len(s);
    int64_t start = INT64_C(0);
    while ((start < n) && batt_m_strbuf_fn_is_ws(arena, batt_text_byte(s, start))) {
        start = batt_add_i64(start, INT64_C(1));
    }
    int64_t end = n;
    while ((end > start) && batt_m_strbuf_fn_is_ws(arena, batt_text_byte(s, batt_sub_i64(end, INT64_C(1))))) {
        end = batt_sub_i64(end, INT64_C(1));
    }
    return batt_text_sub(s, start, true, end);
}

static int64_t batt_m_strbuf_text_index_byte(batt_arena *arena, batt_text s, uint8_t b) {
    (void)arena;
    int64_t n = batt_text_len(s);
    int64_t i = INT64_C(0);
    while (i < n) {
        if (batt_text_byte(s, i) == b) {
            return i;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static int64_t batt_m_strbuf_text_last_index_byte(batt_arena *arena, batt_text s, uint8_t b) {
    (void)arena;
    int64_t i = batt_sub_i64(batt_text_len(s), INT64_C(1));
    while (i >= INT64_C(0)) {
        if (batt_text_byte(s, i) == b) {
            return i;
        }
        i = batt_sub_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static batt_text batt_m_strbuf_path_join(batt_arena *arena, batt_text a, batt_text b) {
    (void)arena;
    if ((batt_text_len(a) == INT64_C(0)) || batt_text_eq(a, BATT_TEXT("."))) {
        return b;
    }
    if (batt_text_len(b) == INT64_C(0)) {
        return a;
    }
    if (batt_text_byte(b, INT64_C(0)) == ((uint8_t)47)) {
        return b;
    }
    if (batt_text_byte(a, batt_sub_i64(batt_text_len(a), INT64_C(1))) == ((uint8_t)47)) {
        return batt_text_concat(arena, a, b);
    }
    batt_m_strbuf_StrBuf buf = _batt_call_fn_batt_m_strbuf_with_cap(arena, batt_add_i64(batt_add_i64(batt_text_len(a), INT64_C(1)), batt_text_len(b)), __FILE__, __LINE__);
    batt_m_strbuf_StrBuf_push_text(arena, &(buf), a);
    batt_m_strbuf_StrBuf_push_byte(arena, &(buf), ((uint8_t)47));
    batt_m_strbuf_StrBuf_push_text(arena, &(buf), b);
    return batt_m_strbuf_StrBuf_to_text(arena, &(buf));
}

static batt_text batt_m_strbuf_path_dir(batt_arena *arena, batt_text p) {
    (void)arena;
    int64_t idx = batt_m_strbuf_text_last_index_byte(arena, p, ((uint8_t)47));
    if (idx < INT64_C(0)) {
        return BATT_TEXT(".");
    }
    if (idx == INT64_C(0)) {
        return BATT_TEXT("/");
    }
    return batt_text_sub(p, INT64_C(0), true, idx);
}

static batt_text batt_m_strbuf_path_base(batt_arena *arena, batt_text p) {
    (void)arena;
    int64_t idx = batt_m_strbuf_text_last_index_byte(arena, p, ((uint8_t)47));
    if (idx < INT64_C(0)) {
        return p;
    }
    return batt_text_sub(p, batt_add_i64(idx, INT64_C(1)), false, INT64_C(0));
}

static batt_text batt_m_strbuf_path_trim_ext(batt_arena *arena, batt_text p) {
    (void)arena;
    int64_t slash = batt_m_strbuf_text_last_index_byte(arena, p, ((uint8_t)47));
    int64_t dot = batt_m_strbuf_text_last_index_byte(arena, p, ((uint8_t)46));
    if (dot <= batt_add_i64(slash, INT64_C(1))) {
        return p;
    }
    return batt_text_sub(p, INT64_C(0), true, dot);
}

static void batt_m_strbuf_fn_ensure_cap(batt_arena *arena, batt_m_strbuf_StrBuf *b, int64_t add) {
    (void)arena;
    int64_t need = batt_add_i64((b->used), add);
    if (need <= ((int64_t)((b->data)).len)) {
        return;
    }
    int64_t next_cap = ((int64_t)((b->data)).len);
    if (next_cap < INT64_C(16)) {
        next_cap = INT64_C(16);
    }
    while (next_cap < need) {
        next_cap = batt_mul_i64(next_cap, INT64_C(2));
    }
    batt_mut_slice_u8 next_data = _batt_new_slice_fill_u8(arena, ((uint8_t)0), next_cap, __FILE__, __LINE__);
    int64_t i = INT64_C(0);
    while (i < (b->used)) {
        _batt_mut_slice_set_u8(next_data, i, _batt_mut_slice_get_u8((b->data), i, __FILE__, __LINE__), __FILE__, __LINE__);
        i = batt_add_i64(i, INT64_C(1));
    }
    b->data = next_data;
}

static bool batt_m_strbuf_fn_is_ws(batt_arena *arena, uint8_t b) {
    (void)arena;
    return ((((b == ((uint8_t)32)) || (b == ((uint8_t)9))) || (b == ((uint8_t)13))) || (b == ((uint8_t)10)));
}

static batt_m_diag_Pos batt_m_diag_make_pos(batt_arena *arena, batt_text file, int64_t line, int64_t col) {
    (void)arena;
    return ((batt_m_diag_Pos){ .file = file, .line = line, .col = col });
}

static batt_m_diag_Diag batt_m_diag_make(batt_arena *arena, batt_m_diag_Pos pos, batt_text message) {
    (void)arena;
    return ((batt_m_diag_Diag){ .pos = pos, .message = message });
}

static batt_text batt_m_diag_format(batt_arena *arena, batt_m_diag_Diag d) {
    (void)arena;
    if (batt_text_len(((d.pos).file)) == INT64_C(0)) {
        return (d.message);
    }
    if ((((d.pos).line) > INT64_C(0)) && (((d.pos).col) > INT64_C(0))) {
        return batt_text_join(arena, (const batt_text[]){ ((d.pos).file), BATT_TEXT(":"), batt_i64_to_text(arena, ((d.pos).line)), BATT_TEXT(":"), batt_i64_to_text(arena, ((d.pos).col)), BATT_TEXT(": "), (d.message) }, 7);
    }
    if (((d.pos).line) > INT64_C(0)) {
        return batt_text_join(arena, (const batt_text[]){ ((d.pos).file), BATT_TEXT(":"), batt_i64_to_text(arena, ((d.pos).line)), BATT_TEXT(": "), (d.message) }, 5);
    }
    return batt_text_join(arena, (const batt_text[]){ ((d.pos).file), BATT_TEXT(": "), (d.message) }, 3);
}

static batt_m_toml_ParseResult batt_m_toml_parse(batt_arena *arena, batt_text filename, batt_text content) {
    (void)arena;
    int64_t n = batt_text_len(content);
    batt_text section = BATT_TEXT("");
    int64_t line_num = INT64_C(1);
    int64_t i = INT64_C(0);
    batt_m_toml_Entry dummy_entry = ((batt_m_toml_Entry){ .section = BATT_TEXT(""), .key = BATT_TEXT(""), .value = ((batt_m_toml_Value){ .tag = batt_m_toml_Value_tag_Str, .data = { .Str = BATT_TEXT("") } }), .line = INT64_C(0) });
    int64_t cap = INT64_C(16);
    batt_mut_slice_m_toml_Entry entries = _batt_new_slice_fill_m_toml_Entry(arena, dummy_entry, cap, __FILE__, __LINE__);
    int64_t count = INT64_C(0);
    while (i <= n) {
        int64_t line_start = i;
        while ((i < n) && (batt_text_byte(content, i) != ((uint8_t)10))) {
            i = batt_add_i64(i, INT64_C(1));
        }
        batt_text raw_line = batt_text_sub(content, line_start, true, i);
        batt_text trimmed = batt_m_strbuf_text_trim(arena, batt_m_toml_fn_strip_comment(arena, raw_line));
        if (batt_text_len(trimmed) > INT64_C(0)) {
            int64_t tn = batt_text_len(trimmed);
            if (batt_text_byte(trimmed, INT64_C(0)) == ((uint8_t)91)) {
                if ((tn < INT64_C(2)) || (batt_text_byte(trimmed, batt_sub_i64(tn, INT64_C(1))) != ((uint8_t)93))) {
                    return ((batt_m_toml_ParseResult){ .tag = batt_m_toml_ParseResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, line_num, INT64_C(0)), BATT_TEXT("invalid section header")) } });
                }
                section = batt_m_strbuf_text_trim(arena, batt_text_sub(trimmed, INT64_C(1), true, batt_sub_i64(tn, INT64_C(1))));
            } else {
                int64_t eq = batt_m_strbuf_text_index_byte(arena, trimmed, ((uint8_t)61));
                if (eq < INT64_C(0)) {
                    return ((batt_m_toml_ParseResult){ .tag = batt_m_toml_ParseResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, line_num, INT64_C(0)), BATT_TEXT("expected '='")) } });
                }
                batt_text key = batt_m_strbuf_text_trim(arena, batt_text_sub(trimmed, INT64_C(0), true, eq));
                batt_text val_str = batt_m_strbuf_text_trim(arena, batt_text_sub(trimmed, batt_add_i64(eq, INT64_C(1)), false, INT64_C(0)));
                if (batt_text_len(key) == INT64_C(0)) {
                    return ((batt_m_toml_ParseResult){ .tag = batt_m_toml_ParseResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, line_num, INT64_C(0)), BATT_TEXT("empty key")) } });
                }
                if (batt_text_len(val_str) == INT64_C(0)) {
                    return ((batt_m_toml_ParseResult){ .tag = batt_m_toml_ParseResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, line_num, INT64_C(0)), BATT_TEXT("empty value")) } });
                }
                batt_m_toml_Value parsed_val = ((batt_m_toml_Value){ .tag = batt_m_toml_Value_tag_Str, .data = { .Str = BATT_TEXT("") } });
                if (batt_text_byte(val_str, INT64_C(0)) == ((uint8_t)34)) {
                    {
                        batt_m_toml_StrParseResult _batt_m_0 = batt_m_toml_fn_parse_string_exact(arena, val_str);
                        switch (_batt_m_0.tag) {
                        case batt_m_toml_StrParseResult_tag_Ok: {
                            batt_m_toml_StrParsed parsed = _batt_m_0.data.Ok;
                            parsed_val = ((batt_m_toml_Value){ .tag = batt_m_toml_Value_tag_Str, .data = { .Str = (parsed.value) } });
                            break;
                        }
                        case batt_m_toml_StrParseResult_tag_Err: {
                            batt_text msg = _batt_m_0.data.Err;
                            return ((batt_m_toml_ParseResult){ .tag = batt_m_toml_ParseResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, line_num, INT64_C(0)), msg) } });
                            break;
                        }
                        }
                    }
                } else if (batt_text_byte(val_str, INT64_C(0)) == ((uint8_t)91)) {
                    {
                        batt_m_toml_ListParseResult _batt_m_1 = batt_m_toml_fn_parse_string_list(arena, val_str);
                        switch (_batt_m_1.tag) {
                        case batt_m_toml_ListParseResult_tag_Ok: {
                            batt_slice_text arr = _batt_m_1.data.Ok;
                            parsed_val = ((batt_m_toml_Value){ .tag = batt_m_toml_Value_tag_StrList, .data = { .StrList = arr } });
                            break;
                        }
                        case batt_m_toml_ListParseResult_tag_Err: {
                            batt_text msg = _batt_m_1.data.Err;
                            return ((batt_m_toml_ParseResult){ .tag = batt_m_toml_ParseResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, line_num, INT64_C(0)), msg) } });
                            break;
                        }
                        }
                    }
                } else {
                    return ((batt_m_toml_ParseResult){ .tag = batt_m_toml_ParseResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, line_num, INT64_C(0)), BATT_TEXT("unsupported value (expected string or string array)")) } });
                }
                if (count == cap) {
                    int64_t next_cap = batt_mul_i64(cap, INT64_C(2));
                    batt_mut_slice_m_toml_Entry next_entries = _batt_new_slice_fill_m_toml_Entry(arena, dummy_entry, next_cap, __FILE__, __LINE__);
                    int64_t j = INT64_C(0);
                    while (j < count) {
                        _batt_mut_slice_set_m_toml_Entry(next_entries, j, _batt_mut_slice_get_m_toml_Entry(entries, j, __FILE__, __LINE__), __FILE__, __LINE__);
                        j = batt_add_i64(j, INT64_C(1));
                    }
                    entries = next_entries;
                    cap = next_cap;
                }
                _batt_mut_slice_set_m_toml_Entry(entries, count, ((batt_m_toml_Entry){ .section = section, .key = key, .value = parsed_val, .line = line_num }), __FILE__, __LINE__);
                count = batt_add_i64(count, INT64_C(1));
            }
        }
        if (i == n) {
            break;
        }
        i = batt_add_i64(i, INT64_C(1));
        line_num = batt_add_i64(line_num, INT64_C(1));
    }
    return ((batt_m_toml_ParseResult){ .tag = batt_m_toml_ParseResult_tag_Ok, .data = { .Ok = ((batt_m_toml_Document){ .entries = _batt_as_ro_slice_m_toml_Entry(_batt_mut_slice_sub_m_toml_Entry(entries, INT64_C(0), true, count, __FILE__, __LINE__)) }) } });
}

static batt_text batt_m_toml_fn_strip_comment(batt_arena *arena, batt_text line) {
    (void)arena;
    int64_t n = batt_text_len(line);
    bool in_str = false;
    bool escaped = false;
    int64_t i = INT64_C(0);
    while (i < n) {
        uint8_t ch = batt_text_byte(line, i);
        if (in_str) {
            if (escaped) {
                escaped = false;
            } else if (ch == ((uint8_t)92)) {
                escaped = true;
            } else if (ch == ((uint8_t)34)) {
                in_str = false;
            }
        } else {
            if (ch == ((uint8_t)34)) {
                in_str = true;
            } else if (ch == ((uint8_t)35)) {
                return batt_text_sub(line, INT64_C(0), true, i);
            }
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return line;
}

static batt_m_toml_StrParseResult batt_m_toml_fn_parse_string_at(batt_arena *arena, batt_text s, int64_t start) {
    (void)arena;
    int64_t n = batt_text_len(s);
    if ((start >= n) || (batt_text_byte(s, start) != ((uint8_t)34))) {
        return ((batt_m_toml_StrParseResult){ .tag = batt_m_toml_StrParseResult_tag_Err, .data = { .Err = BATT_TEXT("expected quoted string") } });
    }
    batt_m_strbuf_StrBuf b = _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(32), __FILE__, __LINE__);
    int64_t i = batt_add_i64(start, INT64_C(1));
    while (i < n) {
        uint8_t ch = batt_text_byte(s, i);
        if (ch == ((uint8_t)34)) {
            return ((batt_m_toml_StrParseResult){ .tag = batt_m_toml_StrParseResult_tag_Ok, .data = { .Ok = ((batt_m_toml_StrParsed){ .value = batt_m_strbuf_StrBuf_to_text(arena, &(b)), .next_pos = batt_add_i64(i, INT64_C(1)) }) } });
        }
        if (ch == ((uint8_t)92)) {
            i = batt_add_i64(i, INT64_C(1));
            if (i >= n) {
                return ((batt_m_toml_StrParseResult){ .tag = batt_m_toml_StrParseResult_tag_Err, .data = { .Err = BATT_TEXT("unterminated escape sequence") } });
            }
            uint8_t esc = batt_text_byte(s, i);
            if (esc == ((uint8_t)34)) {
                batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)34));
            } else if (esc == ((uint8_t)92)) {
                batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)92));
            } else if (esc == ((uint8_t)110)) {
                batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)10));
            } else if (esc == ((uint8_t)114)) {
                batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)13));
            } else if (esc == ((uint8_t)116)) {
                batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)9));
            } else {
                return ((batt_m_toml_StrParseResult){ .tag = batt_m_toml_StrParseResult_tag_Err, .data = { .Err = BATT_TEXT("unknown escape sequence") } });
            }
            i = batt_add_i64(i, INT64_C(1));
        } else {
            batt_m_strbuf_StrBuf_push_byte(arena, &(b), ch);
            i = batt_add_i64(i, INT64_C(1));
        }
    }
    return ((batt_m_toml_StrParseResult){ .tag = batt_m_toml_StrParseResult_tag_Err, .data = { .Err = BATT_TEXT("unterminated string") } });
}

static batt_m_toml_StrParseResult batt_m_toml_fn_parse_string_exact(batt_arena *arena, batt_text val) {
    (void)arena;
    {
        batt_m_toml_StrParseResult _batt_m_2 = batt_m_toml_fn_parse_string_at(arena, val, INT64_C(0));
        switch (_batt_m_2.tag) {
        case batt_m_toml_StrParseResult_tag_Ok: {
            batt_m_toml_StrParsed parsed = _batt_m_2.data.Ok;
            batt_text rest = batt_m_strbuf_text_trim(arena, batt_text_sub(val, (parsed.next_pos), false, INT64_C(0)));
            if (batt_text_len(rest) > INT64_C(0)) {
                return ((batt_m_toml_StrParseResult){ .tag = batt_m_toml_StrParseResult_tag_Err, .data = { .Err = BATT_TEXT("unexpected trailing characters after string") } });
            }
            return ((batt_m_toml_StrParseResult){ .tag = batt_m_toml_StrParseResult_tag_Ok, .data = { .Ok = parsed } });
            break;
        }
        case batt_m_toml_StrParseResult_tag_Err: {
            batt_text msg = _batt_m_2.data.Err;
            return ((batt_m_toml_StrParseResult){ .tag = batt_m_toml_StrParseResult_tag_Err, .data = { .Err = msg } });
            break;
        }
        }
    }
}

static bool batt_m_toml_fn_is_ws(batt_arena *arena, uint8_t b) {
    (void)arena;
    return ((((b == ((uint8_t)32)) || (b == ((uint8_t)9))) || (b == ((uint8_t)13))) || (b == ((uint8_t)10)));
}

static batt_m_toml_ListParseResult batt_m_toml_fn_parse_string_list(batt_arena *arena, batt_text val) {
    (void)arena;
    int64_t n = batt_text_len(val);
    if (((n < INT64_C(2)) || (batt_text_byte(val, INT64_C(0)) != ((uint8_t)91))) || (batt_text_byte(val, batt_sub_i64(n, INT64_C(1))) != ((uint8_t)93))) {
        return ((batt_m_toml_ListParseResult){ .tag = batt_m_toml_ListParseResult_tag_Err, .data = { .Err = BATT_TEXT("expected string array [...]") } });
    }
    batt_text inner = batt_text_sub(val, INT64_C(1), true, batt_sub_i64(n, INT64_C(1)));
    int64_t m = batt_text_len(inner);
    int64_t cap = INT64_C(8);
    batt_mut_slice_text items = _batt_new_slice_fill_text(arena, BATT_TEXT(""), cap, __FILE__, __LINE__);
    int64_t count = INT64_C(0);
    int64_t i = INT64_C(0);
    while (i < m) {
        while ((i < m) && batt_m_toml_fn_is_ws(arena, batt_text_byte(inner, i))) {
            i = batt_add_i64(i, INT64_C(1));
        }
        if (i >= m) {
            break;
        }
        {
            batt_m_toml_StrParseResult _batt_m_3 = batt_m_toml_fn_parse_string_at(arena, inner, i);
            switch (_batt_m_3.tag) {
            case batt_m_toml_StrParseResult_tag_Ok: {
                batt_m_toml_StrParsed parsed = _batt_m_3.data.Ok;
                if (count == cap) {
                    int64_t next_cap = batt_mul_i64(cap, INT64_C(2));
                    batt_mut_slice_text next_items = _batt_new_slice_fill_text(arena, BATT_TEXT(""), next_cap, __FILE__, __LINE__);
                    int64_t j = INT64_C(0);
                    while (j < count) {
                        _batt_mut_slice_set_text(next_items, j, _batt_mut_slice_get_text(items, j, __FILE__, __LINE__), __FILE__, __LINE__);
                        j = batt_add_i64(j, INT64_C(1));
                    }
                    items = next_items;
                    cap = next_cap;
                }
                _batt_mut_slice_set_text(items, count, (parsed.value), __FILE__, __LINE__);
                count = batt_add_i64(count, INT64_C(1));
                i = (parsed.next_pos);
                break;
            }
            case batt_m_toml_StrParseResult_tag_Err: {
                batt_text msg = _batt_m_3.data.Err;
                return ((batt_m_toml_ListParseResult){ .tag = batt_m_toml_ListParseResult_tag_Err, .data = { .Err = msg } });
                break;
            }
            }
        }
        while ((i < m) && batt_m_toml_fn_is_ws(arena, batt_text_byte(inner, i))) {
            i = batt_add_i64(i, INT64_C(1));
        }
        if (i < m) {
            if (batt_text_byte(inner, i) == ((uint8_t)44)) {
                i = batt_add_i64(i, INT64_C(1));
            } else {
                return ((batt_m_toml_ListParseResult){ .tag = batt_m_toml_ListParseResult_tag_Err, .data = { .Err = BATT_TEXT("expected ',' in string array") } });
            }
        }
    }
    batt_slice_text out = _batt_as_ro_slice_text(_batt_mut_slice_sub_text(items, INT64_C(0), true, count, __FILE__, __LINE__));
    return ((batt_m_toml_ListParseResult){ .tag = batt_m_toml_ListParseResult_tag_Ok, .data = { .Ok = out } });
}

static batt_text batt_m_token_kind_name(batt_arena *arena, batt_m_token_Kind k) {
    (void)arena;
    {
        batt_m_token_Kind _batt_m_4 = k;
        switch (_batt_m_4) {
        case batt_m_token_Kind_Illegal: {
            return BATT_TEXT("ILLEGAL");
            break;
        }
        case batt_m_token_Kind_Eof: {
            return BATT_TEXT("EOF");
            break;
        }
        case batt_m_token_Kind_Newline: {
            return BATT_TEXT("newline");
            break;
        }
        case batt_m_token_Kind_Ident: {
            return BATT_TEXT("identifier");
            break;
        }
        case batt_m_token_Kind_Decimal: {
            return BATT_TEXT("decimal_lit");
            break;
        }
        case batt_m_token_Kind_Byte: {
            return BATT_TEXT("byte_lit");
            break;
        }
        case batt_m_token_Kind_String: {
            return BATT_TEXT("string_lit");
            break;
        }
        case batt_m_token_Kind_InterpStart: {
            return BATT_TEXT("interp_start");
            break;
        }
        case batt_m_token_Kind_InterpMid: {
            return BATT_TEXT("interp_mid");
            break;
        }
        case batt_m_token_Kind_InterpEnd: {
            return BATT_TEXT("interp_end");
            break;
        }
        case batt_m_token_Kind_Arena: {
            return BATT_TEXT("arena");
            break;
        }
        case batt_m_token_Kind_As: {
            return BATT_TEXT("as");
            break;
        }
        case batt_m_token_Kind_Break: {
            return BATT_TEXT("break");
            break;
        }
        case batt_m_token_Kind_Continue: {
            return BATT_TEXT("continue");
            break;
        }
        case batt_m_token_Kind_Effect: {
            return BATT_TEXT("effect");
            break;
        }
        case batt_m_token_Kind_Else: {
            return BATT_TEXT("else");
            break;
        }
        case batt_m_token_Kind_Ensures: {
            return BATT_TEXT("ensures");
            break;
        }
        case batt_m_token_Kind_Entry: {
            return BATT_TEXT("entry");
            break;
        }
        case batt_m_token_Kind_Enum: {
            return BATT_TEXT("enum");
            break;
        }
        case batt_m_token_Kind_False: {
            return BATT_TEXT("false");
            break;
        }
        case batt_m_token_Kind_Fn: {
            return BATT_TEXT("fn");
            break;
        }
        case batt_m_token_Kind_If: {
            return BATT_TEXT("if");
            break;
        }
        case batt_m_token_Kind_Keep: {
            return BATT_TEXT("keep");
            break;
        }
        case batt_m_token_Kind_Let: {
            return BATT_TEXT("let");
            break;
        }
        case batt_m_token_Kind_Match: {
            return BATT_TEXT("match");
            break;
        }
        case batt_m_token_Kind_Mut: {
            return BATT_TEXT("mut");
            break;
        }
        case batt_m_token_Kind_New: {
            return BATT_TEXT("new");
            break;
        }
        case batt_m_token_Kind_Platform: {
            return BATT_TEXT("platform");
            break;
        }
        case batt_m_token_Kind_Requires: {
            return BATT_TEXT("requires");
            break;
        }
        case batt_m_token_Kind_Result: {
            return BATT_TEXT("result");
            break;
        }
        case batt_m_token_Kind_Return: {
            return BATT_TEXT("return");
            break;
        }
        case batt_m_token_Kind_Self: {
            return BATT_TEXT("self");
            break;
        }
        case batt_m_token_Kind_Struct: {
            return BATT_TEXT("struct");
            break;
        }
        case batt_m_token_Kind_True: {
            return BATT_TEXT("true");
            break;
        }
        case batt_m_token_Kind_Type: {
            return BATT_TEXT("type");
            break;
        }
        case batt_m_token_Kind_Use: {
            return BATT_TEXT("use");
            break;
        }
        case batt_m_token_Kind_Where: {
            return BATT_TEXT("where");
            break;
        }
        case batt_m_token_Kind_While: {
            return BATT_TEXT("while");
            break;
        }
        case batt_m_token_Kind_Plus: {
            return BATT_TEXT("+");
            break;
        }
        case batt_m_token_Kind_Minus: {
            return BATT_TEXT("-");
            break;
        }
        case batt_m_token_Kind_Star: {
            return BATT_TEXT("*");
            break;
        }
        case batt_m_token_Kind_Slash: {
            return BATT_TEXT("/");
            break;
        }
        case batt_m_token_Kind_Percent: {
            return BATT_TEXT("%");
            break;
        }
        case batt_m_token_Kind_Bang: {
            return BATT_TEXT("!");
            break;
        }
        case batt_m_token_Kind_Eq: {
            return BATT_TEXT("==");
            break;
        }
        case batt_m_token_Kind_Neq: {
            return BATT_TEXT("!=");
            break;
        }
        case batt_m_token_Kind_Lt: {
            return BATT_TEXT("<");
            break;
        }
        case batt_m_token_Kind_Le: {
            return BATT_TEXT("<=");
            break;
        }
        case batt_m_token_Kind_Gt: {
            return BATT_TEXT(">");
            break;
        }
        case batt_m_token_Kind_Ge: {
            return BATT_TEXT(">=");
            break;
        }
        case batt_m_token_Kind_And: {
            return BATT_TEXT("&&");
            break;
        }
        case batt_m_token_Kind_Or: {
            return BATT_TEXT("||");
            break;
        }
        case batt_m_token_Kind_Dot: {
            return BATT_TEXT(".");
            break;
        }
        case batt_m_token_Kind_Arrow: {
            return BATT_TEXT("->");
            break;
        }
        case batt_m_token_Kind_FatArrow: {
            return BATT_TEXT("=>");
            break;
        }
        case batt_m_token_Kind_Hash: {
            return BATT_TEXT("#");
            break;
        }
        case batt_m_token_Kind_Assign: {
            return BATT_TEXT("=");
            break;
        }
        case batt_m_token_Kind_Colon: {
            return BATT_TEXT(":");
            break;
        }
        case batt_m_token_Kind_Semi: {
            return BATT_TEXT(";");
            break;
        }
        case batt_m_token_Kind_Comma: {
            return BATT_TEXT(",");
            break;
        }
        case batt_m_token_Kind_LParen: {
            return BATT_TEXT("(");
            break;
        }
        case batt_m_token_Kind_RParen: {
            return BATT_TEXT(")");
            break;
        }
        case batt_m_token_Kind_LBrace: {
            return BATT_TEXT("{");
            break;
        }
        case batt_m_token_Kind_RBrace: {
            return BATT_TEXT("}");
            break;
        }
        case batt_m_token_Kind_LBrack: {
            return BATT_TEXT("[");
            break;
        }
        case batt_m_token_Kind_RBrack: {
            return BATT_TEXT("]");
            break;
        }
        case batt_m_token_Kind_Pipe: {
            return BATT_TEXT("|");
            break;
        }
        }
    }
}

static batt_m_token_Kind batt_m_token_lookup_ident(batt_arena *arena, batt_text s) {
    (void)arena;
    if (batt_text_eq(s, BATT_TEXT("arena"))) {
        return batt_m_token_Kind_Arena;
    }
    if (batt_text_eq(s, BATT_TEXT("as"))) {
        return batt_m_token_Kind_As;
    }
    if (batt_text_eq(s, BATT_TEXT("break"))) {
        return batt_m_token_Kind_Break;
    }
    if (batt_text_eq(s, BATT_TEXT("continue"))) {
        return batt_m_token_Kind_Continue;
    }
    if (batt_text_eq(s, BATT_TEXT("effect"))) {
        return batt_m_token_Kind_Effect;
    }
    if (batt_text_eq(s, BATT_TEXT("else"))) {
        return batt_m_token_Kind_Else;
    }
    if (batt_text_eq(s, BATT_TEXT("ensures"))) {
        return batt_m_token_Kind_Ensures;
    }
    if (batt_text_eq(s, BATT_TEXT("entry"))) {
        return batt_m_token_Kind_Entry;
    }
    if (batt_text_eq(s, BATT_TEXT("enum"))) {
        return batt_m_token_Kind_Enum;
    }
    if (batt_text_eq(s, BATT_TEXT("false"))) {
        return batt_m_token_Kind_False;
    }
    if (batt_text_eq(s, BATT_TEXT("fn"))) {
        return batt_m_token_Kind_Fn;
    }
    if (batt_text_eq(s, BATT_TEXT("if"))) {
        return batt_m_token_Kind_If;
    }
    if (batt_text_eq(s, BATT_TEXT("keep"))) {
        return batt_m_token_Kind_Keep;
    }
    if (batt_text_eq(s, BATT_TEXT("let"))) {
        return batt_m_token_Kind_Let;
    }
    if (batt_text_eq(s, BATT_TEXT("match"))) {
        return batt_m_token_Kind_Match;
    }
    if (batt_text_eq(s, BATT_TEXT("mut"))) {
        return batt_m_token_Kind_Mut;
    }
    if (batt_text_eq(s, BATT_TEXT("new"))) {
        return batt_m_token_Kind_New;
    }
    if (batt_text_eq(s, BATT_TEXT("platform"))) {
        return batt_m_token_Kind_Platform;
    }
    if (batt_text_eq(s, BATT_TEXT("requires"))) {
        return batt_m_token_Kind_Requires;
    }
    if (batt_text_eq(s, BATT_TEXT("result"))) {
        return batt_m_token_Kind_Result;
    }
    if (batt_text_eq(s, BATT_TEXT("return"))) {
        return batt_m_token_Kind_Return;
    }
    if (batt_text_eq(s, BATT_TEXT("self"))) {
        return batt_m_token_Kind_Self;
    }
    if (batt_text_eq(s, BATT_TEXT("struct"))) {
        return batt_m_token_Kind_Struct;
    }
    if (batt_text_eq(s, BATT_TEXT("true"))) {
        return batt_m_token_Kind_True;
    }
    if (batt_text_eq(s, BATT_TEXT("type"))) {
        return batt_m_token_Kind_Type;
    }
    if (batt_text_eq(s, BATT_TEXT("use"))) {
        return batt_m_token_Kind_Use;
    }
    if (batt_text_eq(s, BATT_TEXT("where"))) {
        return batt_m_token_Kind_Where;
    }
    if (batt_text_eq(s, BATT_TEXT("while"))) {
        return batt_m_token_Kind_While;
    }
    return batt_m_token_Kind_Ident;
}

static batt_m_diag_Pos batt_m_ast_expr_pos(batt_arena *arena, batt_m_ast_Expr e) {
    (void)arena;
    {
        batt_m_ast_Expr _batt_m_5 = e;
        switch (_batt_m_5.tag) {
        case batt_m_ast_Expr_tag_Ident: {
            batt_m_ast_IdentExpr x = _batt_m_5.data.Ident;
            return (x.pos);
            break;
        }
        case batt_m_ast_Expr_tag_Result: {
            batt_m_diag_Pos p = _batt_m_5.data.Result;
            return p;
            break;
        }
        case batt_m_ast_Expr_tag_SelfExpr: {
            batt_m_diag_Pos p = _batt_m_5.data.SelfExpr;
            return p;
            break;
        }
        case batt_m_ast_Expr_tag_Int: {
            batt_m_ast_IntLit x = _batt_m_5.data.Int;
            return (x.pos);
            break;
        }
        case batt_m_ast_Expr_tag_Byte: {
            batt_m_ast_ByteLit x = _batt_m_5.data.Byte;
            return (x.pos);
            break;
        }
        case batt_m_ast_Expr_tag_Bool: {
            batt_m_ast_BoolLit x = _batt_m_5.data.Bool;
            return (x.pos);
            break;
        }
        case batt_m_ast_Expr_tag_String: {
            batt_m_ast_StringLit x = _batt_m_5.data.String;
            return (x.pos);
            break;
        }
        case batt_m_ast_Expr_tag_Interp: {
            batt_m_ast_InterpExpr x = _batt_m_5.data.Interp;
            return (x.pos);
            break;
        }
        case batt_m_ast_Expr_tag_StructLit: {
            batt_m_ast_StructLit x = _batt_m_5.data.StructLit;
            return (x.pos);
            break;
        }
        case batt_m_ast_Expr_tag_Paren: {
            batt_m_ast_ParenExpr x = _batt_m_5.data.Paren;
            return (x.pos);
            break;
        }
        case batt_m_ast_Expr_tag_Deref: {
            batt_m_ast_DerefExpr x = _batt_m_5.data.Deref;
            return (x.pos);
            break;
        }
        case batt_m_ast_Expr_tag_Unary: {
            batt_m_ast_UnaryExpr x = _batt_m_5.data.Unary;
            return (x.pos);
            break;
        }
        case batt_m_ast_Expr_tag_New: {
            batt_m_ast_NewExpr x = _batt_m_5.data.New;
            return (x.pos);
            break;
        }
        case batt_m_ast_Expr_tag_NewSlice: {
            batt_m_ast_NewSliceExpr x = _batt_m_5.data.NewSlice;
            return (x.pos);
            break;
        }
        case batt_m_ast_Expr_tag_Index: {
            batt_m_ast_IndexExpr x = _batt_m_5.data.Index;
            return (x.pos);
            break;
        }
        case batt_m_ast_Expr_tag_Slice: {
            batt_m_ast_SliceExpr x = _batt_m_5.data.Slice;
            return (x.pos);
            break;
        }
        case batt_m_ast_Expr_tag_Keep: {
            batt_m_ast_KeepExpr x = _batt_m_5.data.Keep;
            return (x.pos);
            break;
        }
        case batt_m_ast_Expr_tag_Binary: {
            batt_m_ast_BinaryExpr x = _batt_m_5.data.Binary;
            return (x.pos);
            break;
        }
        case batt_m_ast_Expr_tag_Selector: {
            batt_m_ast_SelectorExpr x = _batt_m_5.data.Selector;
            return (x.pos);
            break;
        }
        case batt_m_ast_Expr_tag_Call: {
            batt_m_ast_CallExpr x = _batt_m_5.data.Call;
            return (x.pos);
            break;
        }
        }
    }
}

static batt_m_diag_Pos batt_m_ast_stmt_pos(batt_arena *arena, batt_m_ast_Stmt s) {
    (void)arena;
    {
        batt_m_ast_Stmt _batt_m_6 = s;
        switch (_batt_m_6.tag) {
        case batt_m_ast_Stmt_tag_Let: {
            batt_m_ast_LetStmt x = _batt_m_6.data.Let;
            return (x.pos);
            break;
        }
        case batt_m_ast_Stmt_tag_LetElse: {
            batt_m_ast_LetElseStmt x = _batt_m_6.data.LetElse;
            return (x.pos);
            break;
        }
        case batt_m_ast_Stmt_tag_Assign: {
            batt_m_ast_AssignStmt x = _batt_m_6.data.Assign;
            return (x.pos);
            break;
        }
        case batt_m_ast_Stmt_tag_If: {
            batt_m_ast_IfStmt x = _batt_m_6.data.If;
            return (x.pos);
            break;
        }
        case batt_m_ast_Stmt_tag_IfLet: {
            batt_m_ast_IfLetStmt x = _batt_m_6.data.IfLet;
            return (x.pos);
            break;
        }
        case batt_m_ast_Stmt_tag_While: {
            batt_m_ast_WhileStmt x = _batt_m_6.data.While;
            return (x.pos);
            break;
        }
        case batt_m_ast_Stmt_tag_Match: {
            batt_m_ast_MatchStmt x = _batt_m_6.data.Match;
            return (x.pos);
            break;
        }
        case batt_m_ast_Stmt_tag_Arena: {
            batt_m_ast_ArenaStmt x = _batt_m_6.data.Arena;
            return (x.pos);
            break;
        }
        case batt_m_ast_Stmt_tag_Break: {
            batt_m_diag_Pos p = _batt_m_6.data.Break;
            return p;
            break;
        }
        case batt_m_ast_Stmt_tag_Continue: {
            batt_m_diag_Pos p = _batt_m_6.data.Continue;
            return p;
            break;
        }
        case batt_m_ast_Stmt_tag_Call: {
            batt_m_ast_CallStmt x = _batt_m_6.data.Call;
            return (x.pos);
            break;
        }
        case batt_m_ast_Stmt_tag_Return: {
            batt_m_ast_ReturnStmt x = _batt_m_6.data.Return;
            return (x.pos);
            break;
        }
        }
    }
}

static batt_m_lexer_LexResult batt_m_lexer_lex(batt_arena *arena, batt_text filename, batt_text src) {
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

static batt_m_parser_ParseSourceResult batt_m_parser_parse_source(batt_arena *arena, batt_text filename, batt_text src) {
    (void)arena;
    {
        batt_m_lexer_LexResult _batt_m_7 = batt_m_lexer_lex(arena, filename, src);
        switch (_batt_m_7.tag) {
        case batt_m_lexer_LexResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_7.data.Err;
            return ((batt_m_parser_ParseSourceResult){ .tag = batt_m_parser_ParseSourceResult_tag_Err, .data = { .Err = d } });
            break;
        }
        case batt_m_lexer_LexResult_tag_Ok: {
            batt_slice_m_token_Token toks = _batt_m_7.data.Ok;
            batt_m_parser_Parser p = batt_m_parser_fn_make_parser(arena, toks);
            batt_m_ast_SourceFile sf = batt_m_parser_Parser_parse_source_file(arena, &(p), filename);
            if (p.has_err) {
                return ((batt_m_parser_ParseSourceResult){ .tag = batt_m_parser_ParseSourceResult_tag_Err, .data = { .Err = (p.err) } });
            }
            return ((batt_m_parser_ParseSourceResult){ .tag = batt_m_parser_ParseSourceResult_tag_Ok, .data = { .Ok = sf } });
            break;
        }
        }
    }
}

static batt_m_parser_ParseHeaderResult batt_m_parser_parse_header(batt_arena *arena, batt_text filename, batt_text src) {
    (void)arena;
    {
        batt_m_lexer_LexResult _batt_m_8 = batt_m_lexer_lex(arena, filename, src);
        switch (_batt_m_8.tag) {
        case batt_m_lexer_LexResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_8.data.Err;
            return ((batt_m_parser_ParseHeaderResult){ .tag = batt_m_parser_ParseHeaderResult_tag_Err, .data = { .Err = d } });
            break;
        }
        case batt_m_lexer_LexResult_tag_Ok: {
            batt_slice_m_token_Token toks = _batt_m_8.data.Ok;
            batt_m_parser_Parser p = batt_m_parser_fn_make_parser(arena, toks);
            batt_m_ast_HeaderFile hf = batt_m_parser_Parser_parse_header_file(arena, &(p), filename);
            if (p.has_err) {
                return ((batt_m_parser_ParseHeaderResult){ .tag = batt_m_parser_ParseHeaderResult_tag_Err, .data = { .Err = (p.err) } });
            }
            return ((batt_m_parser_ParseHeaderResult){ .tag = batt_m_parser_ParseHeaderResult_tag_Ok, .data = { .Ok = hf } });
            break;
        }
        }
    }
}

static batt_m_parser_ParsePlatformResult batt_m_parser_parse_platform(batt_arena *arena, batt_text filename, batt_text src) {
    (void)arena;
    {
        batt_m_lexer_LexResult _batt_m_9 = batt_m_lexer_lex(arena, filename, src);
        switch (_batt_m_9.tag) {
        case batt_m_lexer_LexResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_9.data.Err;
            return ((batt_m_parser_ParsePlatformResult){ .tag = batt_m_parser_ParsePlatformResult_tag_Err, .data = { .Err = d } });
            break;
        }
        case batt_m_lexer_LexResult_tag_Ok: {
            batt_slice_m_token_Token toks = _batt_m_9.data.Ok;
            batt_m_parser_Parser p = batt_m_parser_fn_make_parser(arena, toks);
            batt_m_ast_PlatformFile pf = batt_m_parser_Parser_parse_platform_file(arena, &(p), filename);
            if (p.has_err) {
                return ((batt_m_parser_ParsePlatformResult){ .tag = batt_m_parser_ParsePlatformResult_tag_Err, .data = { .Err = (p.err) } });
            }
            return ((batt_m_parser_ParsePlatformResult){ .tag = batt_m_parser_ParsePlatformResult_tag_Ok, .data = { .Ok = pf } });
            break;
        }
        }
    }
}

static batt_m_parser_Parser batt_m_parser_fn_make_parser(batt_arena *arena, batt_slice_m_token_Token tokens) {
    (void)arena;
    return ((batt_m_parser_Parser){ .tokens = tokens, .pos = INT64_C(0), .no_struct_lit = false, .has_err = false, .err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), BATT_TEXT("")) });
}

static batt_m_token_Token batt_m_parser_Parser_cur(batt_arena *arena, const batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    int64_t n = ((int64_t)((self->tokens)).len);
    if ((self->pos) >= n) {
        return _batt_slice_get_m_token_Token((self->tokens), batt_sub_i64(n, INT64_C(1)), __FILE__, __LINE__);
    }
    return _batt_slice_get_m_token_Token((self->tokens), (self->pos), __FILE__, __LINE__);
}

static batt_m_token_Token batt_m_parser_Parser_peek(batt_arena *arena, const batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    int64_t n = ((int64_t)((self->tokens)).len);
    if (batt_add_i64((self->pos), INT64_C(1)) >= n) {
        return _batt_slice_get_m_token_Token((self->tokens), batt_sub_i64(n, INT64_C(1)), __FILE__, __LINE__);
    }
    return _batt_slice_get_m_token_Token((self->tokens), batt_add_i64((self->pos), INT64_C(1)), __FILE__, __LINE__);
}

static batt_m_token_Token batt_m_parser_Parser_peek_at(batt_arena *arena, const batt_m_parser_Parser *self, int64_t offset) {
    (void)arena;
    (void)self;
    int64_t n = ((int64_t)((self->tokens)).len);
    int64_t idx = batt_add_i64((self->pos), offset);
    if (idx >= n) {
        return _batt_slice_get_m_token_Token((self->tokens), batt_sub_i64(n, INT64_C(1)), __FILE__, __LINE__);
    }
    return _batt_slice_get_m_token_Token((self->tokens), idx, __FILE__, __LINE__);
}

static batt_m_token_Token batt_m_parser_Parser_next(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token tok = batt_m_parser_Parser_cur(arena, self);
    if ((self->pos) < batt_sub_i64(((int64_t)((self->tokens)).len), INT64_C(1))) {
        self->pos = batt_add_i64((self->pos), INT64_C(1));
    }
    return tok;
}

static void batt_m_parser_Parser_fail(batt_arena *arena, batt_m_parser_Parser *self, batt_m_diag_Pos pos, batt_text msg) {
    (void)arena;
    (void)self;
    if (!((self->has_err))) {
        self->has_err = true;
        self->err = batt_m_diag_make(arena, pos, msg);
    }
}

static void batt_m_parser_Parser_fail_expected(batt_arena *arena, batt_m_parser_Parser *self, batt_m_diag_Pos pos, batt_text expected, batt_m_token_Kind got) {
    (void)arena;
    (void)self;
    batt_m_parser_Parser_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("expected "), expected, BATT_TEXT(", got "), batt_m_token_kind_name(arena, got) }, 4));
}

static batt_m_token_Token batt_m_parser_Parser_expect(batt_arena *arena, batt_m_parser_Parser *self, batt_m_token_Kind kind) {
    (void)arena;
    (void)self;
    batt_m_token_Token tok = batt_m_parser_Parser_cur(arena, self);
    if ((tok.kind) != kind) {
        batt_m_parser_Parser_fail_expected(arena, self, (tok.pos), batt_m_token_kind_name(arena, kind), (tok.kind));
        return tok;
    }
    return batt_m_parser_Parser_next(arena, self);
}

static void batt_m_parser_Parser_skip_optional_newline(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Newline) {
        batt_m_parser_Parser_next(arena, self);
    }
}

static const batt_m_ast_Expr * batt_m_parser_fn_dummy_expr(batt_arena *arena, batt_m_diag_Pos pos) {
    (void)arena;
    return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Bool, .data = { .Bool = ((batt_m_ast_BoolLit){ .pos = pos, .value = false }) } }));
}

static const batt_m_ast_Block * batt_m_parser_fn_dummy_block(batt_arena *arena, batt_m_diag_Pos pos) {
    (void)arena;
    batt_slice_m_ast_Stmt empty = ((batt_slice_m_ast_Stmt){ .ptr = NULL, .len = 0 });
    return _batt_new_m_ast_Block(arena, ((batt_m_ast_Block){ .pos = pos, .stmts = empty }));
}

static batt_m_ast_TypeExpr batt_m_parser_fn_dummy_type(batt_arena *arena, batt_m_diag_Pos pos) {
    (void)arena;
    return ((batt_m_ast_TypeExpr){ .pos = pos, .is_mut = false, .is_ptr = false, .is_slice = false, .module_name = BATT_TEXT(""), .name = BATT_TEXT("") });
}

static batt_m_ast_Signature batt_m_parser_fn_dummy_sig(batt_arena *arena, batt_m_diag_Pos pos) {
    (void)arena;
    batt_slice_m_ast_Param ep = ((batt_slice_m_ast_Param){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_Param pp = ((batt_slice_m_ast_Param){ .ptr = NULL, .len = 0 });
    return ((batt_m_ast_Signature){ .pos = pos, .has_semi = false, .effect_params = ep, .pure_params = pp, .return_type = ((batt_m_ast_OptTypeExpr){ .tag = batt_m_ast_OptTypeExpr_tag_None }) });
}

static batt_m_parser_TypeRef batt_m_parser_Parser_parse_type_ref(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token first = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
    if (self->has_err) {
        return ((batt_m_parser_TypeRef){ .pos = (first.pos), .module_name = BATT_TEXT(""), .name = BATT_TEXT("") });
    }
    if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Dot) {
        batt_m_parser_Parser_next(arena, self);
        batt_m_token_Token second = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
        return ((batt_m_parser_TypeRef){ .pos = (first.pos), .module_name = (first.lit), .name = (second.lit) });
    }
    return ((batt_m_parser_TypeRef){ .pos = (first.pos), .module_name = BATT_TEXT(""), .name = (first.lit) });
}

static batt_m_ast_TypeExpr batt_m_parser_Parser_parse_type(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token tok = batt_m_parser_Parser_cur(arena, self);
    bool is_mut = false;
    if ((tok.kind) == batt_m_token_Kind_Mut) {
        is_mut = true;
        batt_m_parser_Parser_next(arena, self);
    }
    batt_m_parser_TypeRef tr = batt_m_parser_Parser_parse_type_ref(arena, self);
    if (self->has_err) {
        return batt_m_parser_fn_dummy_type(arena, (tok.pos));
    }
    bool is_ptr = false;
    bool is_slice = false;
    if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Star) {
        is_ptr = true;
        batt_m_parser_Parser_next(arena, self);
    } else if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_LBrack) {
        batt_m_parser_Parser_next(arena, self);
        batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RBrack);
        if (self->has_err) {
            return batt_m_parser_fn_dummy_type(arena, (tok.pos));
        }
        is_slice = true;
    }
    if ((is_mut && (!(is_ptr))) && (!(is_slice))) {
        batt_m_parser_Parser_fail(arena, self, (tok.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'mut' type requires pointer '*' or slice '[]' (did you mean 'mut "), (tr.name), BATT_TEXT("*' or 'mut "), (tr.name), BATT_TEXT("[]'?)") }, 5));
        return batt_m_parser_fn_dummy_type(arena, (tok.pos));
    }
    return ((batt_m_ast_TypeExpr){ .pos = (tok.pos), .is_mut = is_mut, .is_ptr = is_ptr, .is_slice = is_slice, .module_name = (tr.module_name), .name = (tr.name) });
}

static batt_m_ast_Param batt_m_parser_Parser_parse_param(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token name_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
    if (self->has_err) {
        return ((batt_m_ast_Param){ .pos = (name_tok.pos), .name = BATT_TEXT(""), .typ = batt_m_parser_fn_dummy_type(arena, (name_tok.pos)) });
    }
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Colon);
    if (self->has_err) {
        return ((batt_m_ast_Param){ .pos = (name_tok.pos), .name = BATT_TEXT(""), .typ = batt_m_parser_fn_dummy_type(arena, (name_tok.pos)) });
    }
    batt_m_ast_TypeExpr typ = batt_m_parser_Parser_parse_type(arena, self);
    return ((batt_m_ast_Param){ .pos = (name_tok.pos), .name = (name_tok.lit), .typ = typ });
}

static batt_slice_m_ast_Param batt_m_parser_Parser_parse_param_list(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_ast_Param first = batt_m_parser_Parser_parse_param(arena, self);
    if (self->has_err) {
        batt_slice_m_ast_Param empty = ((batt_slice_m_ast_Param){ .ptr = NULL, .len = 0 });
        return empty;
    }
    int64_t cap = INT64_C(8);
    batt_mut_slice_m_ast_Param items = _batt_new_slice_fill_m_ast_Param(arena, first, cap, __FILE__, __LINE__);
    int64_t count = INT64_C(1);
    while ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Comma) {
        batt_m_parser_Parser_next(arena, self);
        batt_m_ast_Param param = batt_m_parser_Parser_parse_param(arena, self);
        if (self->has_err) {
            batt_slice_m_ast_Param empty = ((batt_slice_m_ast_Param){ .ptr = NULL, .len = 0 });
            return empty;
        }
        if (count == cap) {
            int64_t next_cap = batt_mul_i64(cap, INT64_C(2));
            batt_mut_slice_m_ast_Param next_items = _batt_new_slice_fill_m_ast_Param(arena, first, next_cap, __FILE__, __LINE__);
            int64_t i = INT64_C(0);
            while (i < count) {
                _batt_mut_slice_set_m_ast_Param(next_items, i, _batt_mut_slice_get_m_ast_Param(items, i, __FILE__, __LINE__), __FILE__, __LINE__);
                i = batt_add_i64(i, INT64_C(1));
            }
            items = next_items;
            cap = next_cap;
        }
        _batt_mut_slice_set_m_ast_Param(items, count, param, __FILE__, __LINE__);
        count = batt_add_i64(count, INT64_C(1));
    }
    return _batt_as_ro_slice_m_ast_Param(_batt_mut_slice_sub_m_ast_Param(items, INT64_C(0), true, count, __FILE__, __LINE__));
}

static batt_m_ast_Signature batt_m_parser_Parser_parse_signature(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token lp = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_LParen);
    if (self->has_err) {
        return batt_m_parser_fn_dummy_sig(arena, (lp.pos));
    }
    bool has_semi = false;
    batt_slice_m_ast_Param effect_params = ((batt_slice_m_ast_Param){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_Param pure_params = ((batt_slice_m_ast_Param){ .ptr = NULL, .len = 0 });
    if ((batt_m_parser_Parser_cur(arena, self).kind) != batt_m_token_Kind_RParen) {
        batt_slice_m_ast_Param first_list = batt_m_parser_Parser_parse_param_list(arena, self);
        if (self->has_err) {
            return batt_m_parser_fn_dummy_sig(arena, (lp.pos));
        }
        if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Semi) {
            batt_m_parser_Parser_next(arena, self);
            has_semi = true;
            effect_params = first_list;
            if ((batt_m_parser_Parser_cur(arena, self).kind) != batt_m_token_Kind_RParen) {
                pure_params = batt_m_parser_Parser_parse_param_list(arena, self);
                if (self->has_err) {
                    return batt_m_parser_fn_dummy_sig(arena, (lp.pos));
                }
            }
        } else {
            pure_params = first_list;
        }
    }
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RParen);
    if (self->has_err) {
        return batt_m_parser_fn_dummy_sig(arena, (lp.pos));
    }
    batt_m_ast_OptTypeExpr ret_type = ((batt_m_ast_OptTypeExpr){ .tag = batt_m_ast_OptTypeExpr_tag_None });
    if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Arrow) {
        batt_m_parser_Parser_next(arena, self);
        batt_m_ast_TypeExpr rt = batt_m_parser_Parser_parse_type(arena, self);
        if (self->has_err) {
            return batt_m_parser_fn_dummy_sig(arena, (lp.pos));
        }
        ret_type = ((batt_m_ast_OptTypeExpr){ .tag = batt_m_ast_OptTypeExpr_tag_Some, .data = { .Some = rt } });
    }
    return ((batt_m_ast_Signature){ .pos = (lp.pos), .has_semi = has_semi, .effect_params = effect_params, .pure_params = pure_params, .return_type = ret_type });
}

static batt_slice_m_ast_ContractClause batt_m_parser_Parser_parse_contracts(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_ast_ContractClause dummy = ((batt_m_ast_ContractClause){ .pos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), .is_ensures = false, .cond = batt_m_parser_fn_dummy_expr(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0))) });
    int64_t cap = INT64_C(4);
    batt_mut_slice_m_ast_ContractClause items = _batt_new_slice_fill_m_ast_ContractClause(arena, dummy, cap, __FILE__, __LINE__);
    int64_t count = INT64_C(0);
    while (((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Newline) && ((((batt_m_parser_Parser_peek(arena, self).kind) == batt_m_token_Kind_Requires) || ((batt_m_parser_Parser_peek(arena, self).kind) == batt_m_token_Kind_Ensures)))) {
        batt_m_parser_Parser_next(arena, self);
        batt_m_token_Token kw = batt_m_parser_Parser_next(arena, self);
        const batt_m_ast_Expr *cond = batt_m_parser_Parser_parse_expr(arena, self);
        if (self->has_err) {
            batt_slice_m_ast_ContractClause empty = ((batt_slice_m_ast_ContractClause){ .ptr = NULL, .len = 0 });
            return empty;
        }
        if (count == cap) {
            int64_t next_cap = batt_mul_i64(cap, INT64_C(2));
            batt_mut_slice_m_ast_ContractClause next_items = _batt_new_slice_fill_m_ast_ContractClause(arena, dummy, next_cap, __FILE__, __LINE__);
            int64_t i = INT64_C(0);
            while (i < count) {
                _batt_mut_slice_set_m_ast_ContractClause(next_items, i, _batt_mut_slice_get_m_ast_ContractClause(items, i, __FILE__, __LINE__), __FILE__, __LINE__);
                i = batt_add_i64(i, INT64_C(1));
            }
            items = next_items;
            cap = next_cap;
        }
        _batt_mut_slice_set_m_ast_ContractClause(items, count, ((batt_m_ast_ContractClause){ .pos = (kw.pos), .is_ensures = ((kw.kind) == batt_m_token_Kind_Ensures), .cond = cond }), __FILE__, __LINE__);
        count = batt_add_i64(count, INT64_C(1));
    }
    return _batt_as_ro_slice_m_ast_ContractClause(_batt_mut_slice_sub_m_ast_ContractClause(items, INT64_C(0), true, count, __FILE__, __LINE__));
}

static batt_slice_m_ast_UseDecl batt_m_parser_Parser_parse_use_decls(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_ast_UseDecl dummy = ((batt_m_ast_UseDecl){ .pos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), .name = BATT_TEXT(""), .alias = BATT_TEXT("") });
    int64_t cap = INT64_C(8);
    batt_mut_slice_m_ast_UseDecl items = _batt_new_slice_fill_m_ast_UseDecl(arena, dummy, cap, __FILE__, __LINE__);
    int64_t count = INT64_C(0);
    while ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Use) {
        batt_m_token_Token use_tok = batt_m_parser_Parser_next(arena, self);
        batt_m_token_Token name_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
        if (self->has_err) {
            batt_slice_m_ast_UseDecl empty = ((batt_slice_m_ast_UseDecl){ .ptr = NULL, .len = 0 });
            return empty;
        }
        batt_text alias = (name_tok.lit);
        if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_As) {
            batt_m_parser_Parser_next(arena, self);
            batt_m_token_Token alias_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
            if (self->has_err) {
                batt_slice_m_ast_UseDecl empty = ((batt_slice_m_ast_UseDecl){ .ptr = NULL, .len = 0 });
                return empty;
            }
            alias = (alias_tok.lit);
        }
        batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Newline);
        if (self->has_err) {
            batt_slice_m_ast_UseDecl empty = ((batt_slice_m_ast_UseDecl){ .ptr = NULL, .len = 0 });
            return empty;
        }
        if (count == cap) {
            int64_t next_cap = batt_mul_i64(cap, INT64_C(2));
            batt_mut_slice_m_ast_UseDecl next_items = _batt_new_slice_fill_m_ast_UseDecl(arena, dummy, next_cap, __FILE__, __LINE__);
            int64_t i = INT64_C(0);
            while (i < count) {
                _batt_mut_slice_set_m_ast_UseDecl(next_items, i, _batt_mut_slice_get_m_ast_UseDecl(items, i, __FILE__, __LINE__), __FILE__, __LINE__);
                i = batt_add_i64(i, INT64_C(1));
            }
            items = next_items;
            cap = next_cap;
        }
        _batt_mut_slice_set_m_ast_UseDecl(items, count, ((batt_m_ast_UseDecl){ .pos = (use_tok.pos), .name = (name_tok.lit), .alias = alias }), __FILE__, __LINE__);
        count = batt_add_i64(count, INT64_C(1));
    }
    return _batt_as_ro_slice_m_ast_UseDecl(_batt_mut_slice_sub_m_ast_UseDecl(items, INT64_C(0), true, count, __FILE__, __LINE__));
}

static batt_m_ast_RefinedTypeDecl batt_m_parser_Parser_parse_refined_type_rest(batt_arena *arena, batt_m_parser_Parser *self, batt_m_diag_Pos pos, batt_text name) {
    (void)arena;
    (void)self;
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Assign);
    if (self->has_err) {
        return ((batt_m_ast_RefinedTypeDecl){ .pos = pos, .name = name, .base_module = BATT_TEXT(""), .base_name = BATT_TEXT(""), .cond = batt_m_parser_fn_dummy_expr(arena, pos) });
    }
    batt_m_parser_TypeRef tr = batt_m_parser_Parser_parse_type_ref(arena, self);
    if (self->has_err) {
        return ((batt_m_ast_RefinedTypeDecl){ .pos = pos, .name = name, .base_module = BATT_TEXT(""), .base_name = BATT_TEXT(""), .cond = batt_m_parser_fn_dummy_expr(arena, pos) });
    }
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Where);
    if (self->has_err) {
        return ((batt_m_ast_RefinedTypeDecl){ .pos = pos, .name = name, .base_module = BATT_TEXT(""), .base_name = BATT_TEXT(""), .cond = batt_m_parser_fn_dummy_expr(arena, pos) });
    }
    const batt_m_ast_Expr *cond = batt_m_parser_Parser_parse_expr(arena, self);
    return ((batt_m_ast_RefinedTypeDecl){ .pos = pos, .name = name, .base_module = (tr.module_name), .base_name = (tr.name), .cond = cond });
}

static batt_m_ast_RefinedTypeDecl batt_m_parser_Parser_parse_refined_type_decl(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token type_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Type);
    if (self->has_err) {
        return ((batt_m_ast_RefinedTypeDecl){ .pos = (type_tok.pos), .name = BATT_TEXT(""), .base_module = BATT_TEXT(""), .base_name = BATT_TEXT(""), .cond = batt_m_parser_fn_dummy_expr(arena, (type_tok.pos)) });
    }
    batt_m_token_Token name_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
    if (self->has_err) {
        return ((batt_m_ast_RefinedTypeDecl){ .pos = (type_tok.pos), .name = BATT_TEXT(""), .base_module = BATT_TEXT(""), .base_name = BATT_TEXT(""), .cond = batt_m_parser_fn_dummy_expr(arena, (type_tok.pos)) });
    }
    return batt_m_parser_Parser_parse_refined_type_rest(arena, self, (type_tok.pos), (name_tok.lit));
}

static batt_m_ast_FieldDecl batt_m_parser_Parser_parse_field_decl(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token name_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
    if (self->has_err) {
        return ((batt_m_ast_FieldDecl){ .pos = (name_tok.pos), .name = BATT_TEXT(""), .typ = batt_m_parser_fn_dummy_type(arena, (name_tok.pos)) });
    }
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Colon);
    if (self->has_err) {
        return ((batt_m_ast_FieldDecl){ .pos = (name_tok.pos), .name = BATT_TEXT(""), .typ = batt_m_parser_fn_dummy_type(arena, (name_tok.pos)) });
    }
    batt_m_ast_TypeExpr typ = batt_m_parser_Parser_parse_type(arena, self);
    return ((batt_m_ast_FieldDecl){ .pos = (name_tok.pos), .name = (name_tok.lit), .typ = typ });
}

static batt_m_ast_StructDecl batt_m_parser_Parser_parse_struct_decl(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token st_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Struct);
    batt_slice_m_ast_FieldDecl empty_fields = ((batt_slice_m_ast_FieldDecl){ .ptr = NULL, .len = 0 });
    if (self->has_err) {
        return ((batt_m_ast_StructDecl){ .pos = (st_tok.pos), .name = BATT_TEXT(""), .fields = empty_fields });
    }
    batt_m_token_Token name_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
    if (self->has_err) {
        return ((batt_m_ast_StructDecl){ .pos = (st_tok.pos), .name = BATT_TEXT(""), .fields = empty_fields });
    }
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_LBrace);
    if (self->has_err) {
        return ((batt_m_ast_StructDecl){ .pos = (st_tok.pos), .name = BATT_TEXT(""), .fields = empty_fields });
    }
    batt_m_parser_Parser_skip_optional_newline(arena, self);
    batt_m_ast_FieldDecl first = batt_m_parser_Parser_parse_field_decl(arena, self);
    if (self->has_err) {
        return ((batt_m_ast_StructDecl){ .pos = (st_tok.pos), .name = BATT_TEXT(""), .fields = empty_fields });
    }
    int64_t cap = INT64_C(8);
    batt_mut_slice_m_ast_FieldDecl fields = _batt_new_slice_fill_m_ast_FieldDecl(arena, first, cap, __FILE__, __LINE__);
    int64_t count = INT64_C(1);
    while ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Comma) {
        batt_m_parser_Parser_next(arena, self);
        batt_m_parser_Parser_skip_optional_newline(arena, self);
        if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_RBrace) {
            break;
        }
        batt_m_ast_FieldDecl field = batt_m_parser_Parser_parse_field_decl(arena, self);
        if (self->has_err) {
            return ((batt_m_ast_StructDecl){ .pos = (st_tok.pos), .name = BATT_TEXT(""), .fields = empty_fields });
        }
        if (count == cap) {
            int64_t next_cap = batt_mul_i64(cap, INT64_C(2));
            batt_mut_slice_m_ast_FieldDecl next_fields = _batt_new_slice_fill_m_ast_FieldDecl(arena, first, next_cap, __FILE__, __LINE__);
            int64_t i = INT64_C(0);
            while (i < count) {
                _batt_mut_slice_set_m_ast_FieldDecl(next_fields, i, _batt_mut_slice_get_m_ast_FieldDecl(fields, i, __FILE__, __LINE__), __FILE__, __LINE__);
                i = batt_add_i64(i, INT64_C(1));
            }
            fields = next_fields;
            cap = next_cap;
        }
        _batt_mut_slice_set_m_ast_FieldDecl(fields, count, field, __FILE__, __LINE__);
        count = batt_add_i64(count, INT64_C(1));
    }
    batt_m_parser_Parser_skip_optional_newline(arena, self);
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RBrace);
    return ((batt_m_ast_StructDecl){ .pos = (st_tok.pos), .name = (name_tok.lit), .fields = _batt_as_ro_slice_m_ast_FieldDecl(_batt_mut_slice_sub_m_ast_FieldDecl(fields, INT64_C(0), true, count, __FILE__, __LINE__)) });
}

static batt_m_ast_Enumerator batt_m_parser_Parser_parse_enumerator(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token name_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
    if (self->has_err) {
        return ((batt_m_ast_Enumerator){ .pos = (name_tok.pos), .name = BATT_TEXT(""), .value = BATT_TEXT(""), .payload = ((batt_m_ast_OptTypeExpr){ .tag = batt_m_ast_OptTypeExpr_tag_None }) });
    }
    if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Assign) {
        batt_m_parser_Parser_next(arena, self);
        batt_m_token_Token val_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Decimal);
        return ((batt_m_ast_Enumerator){ .pos = (name_tok.pos), .name = (name_tok.lit), .value = (val_tok.lit), .payload = ((batt_m_ast_OptTypeExpr){ .tag = batt_m_ast_OptTypeExpr_tag_None }) });
    }
    if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_LParen) {
        batt_m_parser_Parser_next(arena, self);
        batt_m_ast_TypeExpr typ = batt_m_parser_Parser_parse_type(arena, self);
        if (self->has_err) {
            return ((batt_m_ast_Enumerator){ .pos = (name_tok.pos), .name = (name_tok.lit), .value = BATT_TEXT(""), .payload = ((batt_m_ast_OptTypeExpr){ .tag = batt_m_ast_OptTypeExpr_tag_None }) });
        }
        batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RParen);
        return ((batt_m_ast_Enumerator){ .pos = (name_tok.pos), .name = (name_tok.lit), .value = BATT_TEXT(""), .payload = ((batt_m_ast_OptTypeExpr){ .tag = batt_m_ast_OptTypeExpr_tag_Some, .data = { .Some = typ } }) });
    }
    return ((batt_m_ast_Enumerator){ .pos = (name_tok.pos), .name = (name_tok.lit), .value = BATT_TEXT(""), .payload = ((batt_m_ast_OptTypeExpr){ .tag = batt_m_ast_OptTypeExpr_tag_None }) });
}

static batt_m_ast_EnumDecl batt_m_parser_Parser_parse_enum_decl(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token enum_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Enum);
    batt_slice_m_ast_Enumerator empty_items = ((batt_slice_m_ast_Enumerator){ .ptr = NULL, .len = 0 });
    if (self->has_err) {
        return ((batt_m_ast_EnumDecl){ .pos = (enum_tok.pos), .name = BATT_TEXT(""), .items = empty_items });
    }
    batt_m_token_Token name_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
    if (self->has_err) {
        return ((batt_m_ast_EnumDecl){ .pos = (enum_tok.pos), .name = BATT_TEXT(""), .items = empty_items });
    }
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_LBrace);
    if (self->has_err) {
        return ((batt_m_ast_EnumDecl){ .pos = (enum_tok.pos), .name = BATT_TEXT(""), .items = empty_items });
    }
    batt_m_parser_Parser_skip_optional_newline(arena, self);
    batt_m_ast_Enumerator first = batt_m_parser_Parser_parse_enumerator(arena, self);
    if (self->has_err) {
        return ((batt_m_ast_EnumDecl){ .pos = (enum_tok.pos), .name = BATT_TEXT(""), .items = empty_items });
    }
    int64_t cap = INT64_C(8);
    batt_mut_slice_m_ast_Enumerator items = _batt_new_slice_fill_m_ast_Enumerator(arena, first, cap, __FILE__, __LINE__);
    int64_t count = INT64_C(1);
    while ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Comma) {
        batt_m_parser_Parser_next(arena, self);
        batt_m_parser_Parser_skip_optional_newline(arena, self);
        if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_RBrace) {
            break;
        }
        batt_m_ast_Enumerator item = batt_m_parser_Parser_parse_enumerator(arena, self);
        if (self->has_err) {
            return ((batt_m_ast_EnumDecl){ .pos = (enum_tok.pos), .name = BATT_TEXT(""), .items = empty_items });
        }
        if (count == cap) {
            int64_t next_cap = batt_mul_i64(cap, INT64_C(2));
            batt_mut_slice_m_ast_Enumerator next_items = _batt_new_slice_fill_m_ast_Enumerator(arena, first, next_cap, __FILE__, __LINE__);
            int64_t i = INT64_C(0);
            while (i < count) {
                _batt_mut_slice_set_m_ast_Enumerator(next_items, i, _batt_mut_slice_get_m_ast_Enumerator(items, i, __FILE__, __LINE__), __FILE__, __LINE__);
                i = batt_add_i64(i, INT64_C(1));
            }
            items = next_items;
            cap = next_cap;
        }
        _batt_mut_slice_set_m_ast_Enumerator(items, count, item, __FILE__, __LINE__);
        count = batt_add_i64(count, INT64_C(1));
    }
    batt_m_parser_Parser_skip_optional_newline(arena, self);
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RBrace);
    return ((batt_m_ast_EnumDecl){ .pos = (enum_tok.pos), .name = (name_tok.lit), .items = _batt_as_ro_slice_m_ast_Enumerator(_batt_mut_slice_sub_m_ast_Enumerator(items, INT64_C(0), true, count, __FILE__, __LINE__)) });
}

static batt_m_ast_FuncDecl batt_m_parser_Parser_parse_func_decl(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token fn_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Fn);
    batt_slice_m_ast_ContractClause empty_contracts = ((batt_slice_m_ast_ContractClause){ .ptr = NULL, .len = 0 });
    if (self->has_err) {
        return ((batt_m_ast_FuncDecl){ .pos = (fn_tok.pos), .recv_type = BATT_TEXT(""), .recv_mutate = false, .name = BATT_TEXT(""), .sig = batt_m_parser_fn_dummy_sig(arena, (fn_tok.pos)), .contracts = empty_contracts, .body = batt_m_parser_fn_dummy_block(arena, (fn_tok.pos)) });
    }
    batt_m_token_Token name_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
    if (self->has_err) {
        return ((batt_m_ast_FuncDecl){ .pos = (fn_tok.pos), .recv_type = BATT_TEXT(""), .recv_mutate = false, .name = BATT_TEXT(""), .sig = batt_m_parser_fn_dummy_sig(arena, (fn_tok.pos)), .contracts = empty_contracts, .body = batt_m_parser_fn_dummy_block(arena, (fn_tok.pos)) });
    }
    batt_text recv_type = BATT_TEXT("");
    bool recv_mutate = false;
    batt_text fn_name = (name_tok.lit);
    if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Dot) {
        batt_m_parser_Parser_next(arena, self);
        recv_type = (name_tok.lit);
        if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Hash) {
            recv_mutate = true;
            batt_m_parser_Parser_next(arena, self);
        }
        batt_m_token_Token m_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
        if (self->has_err) {
            return ((batt_m_ast_FuncDecl){ .pos = (fn_tok.pos), .recv_type = BATT_TEXT(""), .recv_mutate = false, .name = BATT_TEXT(""), .sig = batt_m_parser_fn_dummy_sig(arena, (fn_tok.pos)), .contracts = empty_contracts, .body = batt_m_parser_fn_dummy_block(arena, (fn_tok.pos)) });
        }
        fn_name = (m_tok.lit);
    }
    batt_m_ast_Signature sig = batt_m_parser_Parser_parse_signature(arena, self);
    if (self->has_err) {
        return ((batt_m_ast_FuncDecl){ .pos = (fn_tok.pos), .recv_type = recv_type, .recv_mutate = recv_mutate, .name = fn_name, .sig = sig, .contracts = empty_contracts, .body = batt_m_parser_fn_dummy_block(arena, (fn_tok.pos)) });
    }
    batt_slice_m_ast_ContractClause contracts = batt_m_parser_Parser_parse_contracts(arena, self);
    if (self->has_err) {
        return ((batt_m_ast_FuncDecl){ .pos = (fn_tok.pos), .recv_type = recv_type, .recv_mutate = recv_mutate, .name = fn_name, .sig = sig, .contracts = contracts, .body = batt_m_parser_fn_dummy_block(arena, (fn_tok.pos)) });
    }
    batt_m_parser_Parser_skip_optional_newline(arena, self);
    const batt_m_ast_Block *body = batt_m_parser_Parser_parse_block(arena, self);
    return ((batt_m_ast_FuncDecl){ .pos = (fn_tok.pos), .recv_type = recv_type, .recv_mutate = recv_mutate, .name = fn_name, .sig = sig, .contracts = contracts, .body = body });
}

static batt_m_ast_HeaderFile batt_m_parser_Parser_parse_header_file(batt_arena *arena, batt_m_parser_Parser *self, batt_text filename) {
    (void)arena;
    (void)self;
    batt_m_diag_Pos plat_pos = batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0));
    batt_text plat_name = BATT_TEXT("");
    if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Platform) {
        batt_m_token_Token pt = batt_m_parser_Parser_next(arena, self);
        batt_m_token_Token nt = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
        batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Newline);
        plat_pos = (pt.pos);
        plat_name = (nt.lit);
    }
    batt_slice_m_ast_UseDecl uses = batt_m_parser_Parser_parse_use_decls(arena, self);
    batt_m_diag_Pos zpos = batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0));
    batt_m_ast_RefinedTypeDecl dummy_rt = ((batt_m_ast_RefinedTypeDecl){ .pos = zpos, .name = BATT_TEXT(""), .base_module = BATT_TEXT(""), .base_name = BATT_TEXT(""), .cond = batt_m_parser_fn_dummy_expr(arena, zpos) });
    batt_slice_m_ast_FieldDecl empty_f = ((batt_slice_m_ast_FieldDecl){ .ptr = NULL, .len = 0 });
    batt_m_ast_StructDecl dummy_st = ((batt_m_ast_StructDecl){ .pos = zpos, .name = BATT_TEXT(""), .fields = empty_f });
    batt_slice_m_ast_Enumerator empty_e = ((batt_slice_m_ast_Enumerator){ .ptr = NULL, .len = 0 });
    batt_m_ast_EnumDecl dummy_en = ((batt_m_ast_EnumDecl){ .pos = zpos, .name = BATT_TEXT(""), .items = empty_e });
    batt_slice_m_ast_ContractClause empty_c = ((batt_slice_m_ast_ContractClause){ .ptr = NULL, .len = 0 });
    batt_m_ast_FuncSigDecl dummy_fs = ((batt_m_ast_FuncSigDecl){ .pos = zpos, .recv_type = BATT_TEXT(""), .recv_mutate = false, .name = BATT_TEXT(""), .sig = batt_m_parser_fn_dummy_sig(arena, zpos), .contracts = empty_c });
    int64_t t_cap = INT64_C(8);
    batt_mut_slice_m_ast_RefinedTypeDecl types = _batt_new_slice_fill_m_ast_RefinedTypeDecl(arena, dummy_rt, t_cap, __FILE__, __LINE__);
    int64_t t_cnt = INT64_C(0);
    int64_t s_cap = INT64_C(8);
    batt_mut_slice_m_ast_StructDecl structs = _batt_new_slice_fill_m_ast_StructDecl(arena, dummy_st, s_cap, __FILE__, __LINE__);
    int64_t s_cnt = INT64_C(0);
    int64_t e_cap = INT64_C(8);
    batt_mut_slice_m_ast_EnumDecl enums = _batt_new_slice_fill_m_ast_EnumDecl(arena, dummy_en, e_cap, __FILE__, __LINE__);
    int64_t e_cnt = INT64_C(0);
    int64_t f_cap = INT64_C(16);
    batt_mut_slice_m_ast_FuncSigDecl funcs = _batt_new_slice_fill_m_ast_FuncSigDecl(arena, dummy_fs, f_cap, __FILE__, __LINE__);
    int64_t f_cnt = INT64_C(0);
    while ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) != batt_m_token_Kind_Eof)) {
        batt_m_token_Kind k = (batt_m_parser_Parser_cur(arena, self).kind);
        if (k == batt_m_token_Kind_Type) {
            batt_m_ast_RefinedTypeDecl rt = batt_m_parser_Parser_parse_refined_type_decl(arena, self);
            batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Newline);
            if (t_cnt == t_cap) {
                int64_t nc = batt_mul_i64(t_cap, INT64_C(2));
                batt_mut_slice_m_ast_RefinedTypeDecl nd = _batt_new_slice_fill_m_ast_RefinedTypeDecl(arena, dummy_rt, nc, __FILE__, __LINE__);
                int64_t i = INT64_C(0);
                while (i < t_cnt) {
                    _batt_mut_slice_set_m_ast_RefinedTypeDecl(nd, i, _batt_mut_slice_get_m_ast_RefinedTypeDecl(types, i, __FILE__, __LINE__), __FILE__, __LINE__);
                    i = batt_add_i64(i, INT64_C(1));
                }
                types = nd;
                t_cap = nc;
            }
            _batt_mut_slice_set_m_ast_RefinedTypeDecl(types, t_cnt, rt, __FILE__, __LINE__);
            t_cnt = batt_add_i64(t_cnt, INT64_C(1));
        } else if (k == batt_m_token_Kind_Struct) {
            batt_m_ast_StructDecl st = batt_m_parser_Parser_parse_struct_decl(arena, self);
            batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Newline);
            if (s_cnt == s_cap) {
                int64_t nc = batt_mul_i64(s_cap, INT64_C(2));
                batt_mut_slice_m_ast_StructDecl nd = _batt_new_slice_fill_m_ast_StructDecl(arena, dummy_st, nc, __FILE__, __LINE__);
                int64_t i = INT64_C(0);
                while (i < s_cnt) {
                    _batt_mut_slice_set_m_ast_StructDecl(nd, i, _batt_mut_slice_get_m_ast_StructDecl(structs, i, __FILE__, __LINE__), __FILE__, __LINE__);
                    i = batt_add_i64(i, INT64_C(1));
                }
                structs = nd;
                s_cap = nc;
            }
            _batt_mut_slice_set_m_ast_StructDecl(structs, s_cnt, st, __FILE__, __LINE__);
            s_cnt = batt_add_i64(s_cnt, INT64_C(1));
        } else if (k == batt_m_token_Kind_Enum) {
            batt_m_ast_EnumDecl en = batt_m_parser_Parser_parse_enum_decl(arena, self);
            batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Newline);
            if (e_cnt == e_cap) {
                int64_t nc = batt_mul_i64(e_cap, INT64_C(2));
                batt_mut_slice_m_ast_EnumDecl nd = _batt_new_slice_fill_m_ast_EnumDecl(arena, dummy_en, nc, __FILE__, __LINE__);
                int64_t i = INT64_C(0);
                while (i < e_cnt) {
                    _batt_mut_slice_set_m_ast_EnumDecl(nd, i, _batt_mut_slice_get_m_ast_EnumDecl(enums, i, __FILE__, __LINE__), __FILE__, __LINE__);
                    i = batt_add_i64(i, INT64_C(1));
                }
                enums = nd;
                e_cap = nc;
            }
            _batt_mut_slice_set_m_ast_EnumDecl(enums, e_cnt, en, __FILE__, __LINE__);
            e_cnt = batt_add_i64(e_cnt, INT64_C(1));
        } else if (k == batt_m_token_Kind_Fn) {
            batt_m_token_Token fn_tok = batt_m_parser_Parser_next(arena, self);
            batt_m_token_Token name_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
            batt_text recv_type = BATT_TEXT("");
            bool recv_mutate = false;
            batt_text fn_name = (name_tok.lit);
            if ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Dot)) {
                batt_m_parser_Parser_next(arena, self);
                recv_type = (name_tok.lit);
                if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Hash) {
                    recv_mutate = true;
                    batt_m_parser_Parser_next(arena, self);
                }
                batt_m_token_Token m_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
                fn_name = (m_tok.lit);
            }
            batt_m_ast_Signature sig = batt_m_parser_Parser_parse_signature(arena, self);
            batt_slice_m_ast_ContractClause contracts = batt_m_parser_Parser_parse_contracts(arena, self);
            batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Newline);
            if (f_cnt == f_cap) {
                int64_t nc = batt_mul_i64(f_cap, INT64_C(2));
                batt_mut_slice_m_ast_FuncSigDecl nd = _batt_new_slice_fill_m_ast_FuncSigDecl(arena, dummy_fs, nc, __FILE__, __LINE__);
                int64_t i = INT64_C(0);
                while (i < f_cnt) {
                    _batt_mut_slice_set_m_ast_FuncSigDecl(nd, i, _batt_mut_slice_get_m_ast_FuncSigDecl(funcs, i, __FILE__, __LINE__), __FILE__, __LINE__);
                    i = batt_add_i64(i, INT64_C(1));
                }
                funcs = nd;
                f_cap = nc;
            }
            _batt_mut_slice_set_m_ast_FuncSigDecl(funcs, f_cnt, ((batt_m_ast_FuncSigDecl){ .pos = (fn_tok.pos), .recv_type = recv_type, .recv_mutate = recv_mutate, .name = fn_name, .sig = sig, .contracts = contracts }), __FILE__, __LINE__);
            f_cnt = batt_add_i64(f_cnt, INT64_C(1));
        } else {
            batt_m_token_Token tok = batt_m_parser_Parser_cur(arena, self);
            batt_m_parser_Parser_fail_expected(arena, self, (tok.pos), BATT_TEXT("header declaration"), (tok.kind));
        }
    }
    return ((batt_m_ast_HeaderFile){ .filename = filename, .platform_pos = plat_pos, .platform_name = plat_name, .uses = uses, .types = _batt_as_ro_slice_m_ast_RefinedTypeDecl(_batt_mut_slice_sub_m_ast_RefinedTypeDecl(types, INT64_C(0), true, t_cnt, __FILE__, __LINE__)), .structs = _batt_as_ro_slice_m_ast_StructDecl(_batt_mut_slice_sub_m_ast_StructDecl(structs, INT64_C(0), true, s_cnt, __FILE__, __LINE__)), .enums = _batt_as_ro_slice_m_ast_EnumDecl(_batt_mut_slice_sub_m_ast_EnumDecl(enums, INT64_C(0), true, e_cnt, __FILE__, __LINE__)), .func_sigs = _batt_as_ro_slice_m_ast_FuncSigDecl(_batt_mut_slice_sub_m_ast_FuncSigDecl(funcs, INT64_C(0), true, f_cnt, __FILE__, __LINE__)) });
}

static batt_m_ast_SourceFile batt_m_parser_Parser_parse_source_file(batt_arena *arena, batt_m_parser_Parser *self, batt_text filename) {
    (void)arena;
    (void)self;
    batt_m_diag_Pos plat_pos = batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0));
    batt_text plat_name = BATT_TEXT("");
    if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Platform) {
        batt_m_token_Token pt = batt_m_parser_Parser_next(arena, self);
        batt_m_token_Token nt = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
        batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Newline);
        plat_pos = (pt.pos);
        plat_name = (nt.lit);
    }
    batt_slice_m_ast_UseDecl uses = batt_m_parser_Parser_parse_use_decls(arena, self);
    batt_m_diag_Pos zpos = batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0));
    batt_m_ast_RefinedTypeDecl dummy_rt = ((batt_m_ast_RefinedTypeDecl){ .pos = zpos, .name = BATT_TEXT(""), .base_module = BATT_TEXT(""), .base_name = BATT_TEXT(""), .cond = batt_m_parser_fn_dummy_expr(arena, zpos) });
    batt_slice_m_ast_FieldDecl empty_f = ((batt_slice_m_ast_FieldDecl){ .ptr = NULL, .len = 0 });
    batt_m_ast_StructDecl dummy_st = ((batt_m_ast_StructDecl){ .pos = zpos, .name = BATT_TEXT(""), .fields = empty_f });
    batt_slice_m_ast_Enumerator empty_e = ((batt_slice_m_ast_Enumerator){ .ptr = NULL, .len = 0 });
    batt_m_ast_EnumDecl dummy_en = ((batt_m_ast_EnumDecl){ .pos = zpos, .name = BATT_TEXT(""), .items = empty_e });
    batt_slice_m_ast_ContractClause empty_c = ((batt_slice_m_ast_ContractClause){ .ptr = NULL, .len = 0 });
    batt_m_ast_FuncDecl dummy_fn = ((batt_m_ast_FuncDecl){ .pos = zpos, .recv_type = BATT_TEXT(""), .recv_mutate = false, .name = BATT_TEXT(""), .sig = batt_m_parser_fn_dummy_sig(arena, zpos), .contracts = empty_c, .body = batt_m_parser_fn_dummy_block(arena, zpos) });
    int64_t t_cap = INT64_C(8);
    batt_mut_slice_m_ast_RefinedTypeDecl types = _batt_new_slice_fill_m_ast_RefinedTypeDecl(arena, dummy_rt, t_cap, __FILE__, __LINE__);
    int64_t t_cnt = INT64_C(0);
    int64_t s_cap = INT64_C(8);
    batt_mut_slice_m_ast_StructDecl structs = _batt_new_slice_fill_m_ast_StructDecl(arena, dummy_st, s_cap, __FILE__, __LINE__);
    int64_t s_cnt = INT64_C(0);
    int64_t e_cap = INT64_C(8);
    batt_mut_slice_m_ast_EnumDecl enums = _batt_new_slice_fill_m_ast_EnumDecl(arena, dummy_en, e_cap, __FILE__, __LINE__);
    int64_t e_cnt = INT64_C(0);
    int64_t f_cap = INT64_C(16);
    batt_mut_slice_m_ast_FuncDecl funcs = _batt_new_slice_fill_m_ast_FuncDecl(arena, dummy_fn, f_cap, __FILE__, __LINE__);
    int64_t f_cnt = INT64_C(0);
    while ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) != batt_m_token_Kind_Eof)) {
        batt_m_token_Kind k = (batt_m_parser_Parser_cur(arena, self).kind);
        if (k == batt_m_token_Kind_Type) {
            batt_m_ast_RefinedTypeDecl rt = batt_m_parser_Parser_parse_refined_type_decl(arena, self);
            batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Newline);
            if (t_cnt == t_cap) {
                int64_t nc = batt_mul_i64(t_cap, INT64_C(2));
                batt_mut_slice_m_ast_RefinedTypeDecl nd = _batt_new_slice_fill_m_ast_RefinedTypeDecl(arena, dummy_rt, nc, __FILE__, __LINE__);
                int64_t i = INT64_C(0);
                while (i < t_cnt) {
                    _batt_mut_slice_set_m_ast_RefinedTypeDecl(nd, i, _batt_mut_slice_get_m_ast_RefinedTypeDecl(types, i, __FILE__, __LINE__), __FILE__, __LINE__);
                    i = batt_add_i64(i, INT64_C(1));
                }
                types = nd;
                t_cap = nc;
            }
            _batt_mut_slice_set_m_ast_RefinedTypeDecl(types, t_cnt, rt, __FILE__, __LINE__);
            t_cnt = batt_add_i64(t_cnt, INT64_C(1));
        } else if (k == batt_m_token_Kind_Struct) {
            batt_m_ast_StructDecl st = batt_m_parser_Parser_parse_struct_decl(arena, self);
            batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Newline);
            if (s_cnt == s_cap) {
                int64_t nc = batt_mul_i64(s_cap, INT64_C(2));
                batt_mut_slice_m_ast_StructDecl nd = _batt_new_slice_fill_m_ast_StructDecl(arena, dummy_st, nc, __FILE__, __LINE__);
                int64_t i = INT64_C(0);
                while (i < s_cnt) {
                    _batt_mut_slice_set_m_ast_StructDecl(nd, i, _batt_mut_slice_get_m_ast_StructDecl(structs, i, __FILE__, __LINE__), __FILE__, __LINE__);
                    i = batt_add_i64(i, INT64_C(1));
                }
                structs = nd;
                s_cap = nc;
            }
            _batt_mut_slice_set_m_ast_StructDecl(structs, s_cnt, st, __FILE__, __LINE__);
            s_cnt = batt_add_i64(s_cnt, INT64_C(1));
        } else if (k == batt_m_token_Kind_Enum) {
            batt_m_ast_EnumDecl en = batt_m_parser_Parser_parse_enum_decl(arena, self);
            batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Newline);
            if (e_cnt == e_cap) {
                int64_t nc = batt_mul_i64(e_cap, INT64_C(2));
                batt_mut_slice_m_ast_EnumDecl nd = _batt_new_slice_fill_m_ast_EnumDecl(arena, dummy_en, nc, __FILE__, __LINE__);
                int64_t i = INT64_C(0);
                while (i < e_cnt) {
                    _batt_mut_slice_set_m_ast_EnumDecl(nd, i, _batt_mut_slice_get_m_ast_EnumDecl(enums, i, __FILE__, __LINE__), __FILE__, __LINE__);
                    i = batt_add_i64(i, INT64_C(1));
                }
                enums = nd;
                e_cap = nc;
            }
            _batt_mut_slice_set_m_ast_EnumDecl(enums, e_cnt, en, __FILE__, __LINE__);
            e_cnt = batt_add_i64(e_cnt, INT64_C(1));
        } else {
            batt_m_ast_FuncDecl f = batt_m_parser_Parser_parse_func_decl(arena, self);
            batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Newline);
            if (f_cnt == f_cap) {
                int64_t nc = batt_mul_i64(f_cap, INT64_C(2));
                batt_mut_slice_m_ast_FuncDecl nd = _batt_new_slice_fill_m_ast_FuncDecl(arena, dummy_fn, nc, __FILE__, __LINE__);
                int64_t i = INT64_C(0);
                while (i < f_cnt) {
                    _batt_mut_slice_set_m_ast_FuncDecl(nd, i, _batt_mut_slice_get_m_ast_FuncDecl(funcs, i, __FILE__, __LINE__), __FILE__, __LINE__);
                    i = batt_add_i64(i, INT64_C(1));
                }
                funcs = nd;
                f_cap = nc;
            }
            _batt_mut_slice_set_m_ast_FuncDecl(funcs, f_cnt, f, __FILE__, __LINE__);
            f_cnt = batt_add_i64(f_cnt, INT64_C(1));
        }
    }
    return ((batt_m_ast_SourceFile){ .filename = filename, .platform_pos = plat_pos, .platform_name = plat_name, .uses = uses, .types = _batt_as_ro_slice_m_ast_RefinedTypeDecl(_batt_mut_slice_sub_m_ast_RefinedTypeDecl(types, INT64_C(0), true, t_cnt, __FILE__, __LINE__)), .structs = _batt_as_ro_slice_m_ast_StructDecl(_batt_mut_slice_sub_m_ast_StructDecl(structs, INT64_C(0), true, s_cnt, __FILE__, __LINE__)), .enums = _batt_as_ro_slice_m_ast_EnumDecl(_batt_mut_slice_sub_m_ast_EnumDecl(enums, INT64_C(0), true, e_cnt, __FILE__, __LINE__)), .funcs = _batt_as_ro_slice_m_ast_FuncDecl(_batt_mut_slice_sub_m_ast_FuncDecl(funcs, INT64_C(0), true, f_cnt, __FILE__, __LINE__)) });
}

static batt_m_ast_PlatformDecl batt_m_parser_Parser_parse_platform_decl(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token tok = batt_m_parser_Parser_cur(arena, self);
    if ((tok.kind) == batt_m_token_Kind_Type) {
        batt_m_parser_Parser_next(arena, self);
        batt_m_token_Token name = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
        if ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Assign)) {
            return ((batt_m_ast_PlatformDecl){ .tag = batt_m_ast_PlatformDecl_tag_RefinedType, .data = { .RefinedType = batt_m_parser_Parser_parse_refined_type_rest(arena, self, (tok.pos), (name.lit)) } });
        }
        return ((batt_m_ast_PlatformDecl){ .tag = batt_m_ast_PlatformDecl_tag_OpaqueType, .data = { .OpaqueType = ((batt_m_ast_OpaqueTypeDecl){ .pos = (tok.pos), .name = (name.lit) }) } });
    }
    if ((tok.kind) == batt_m_token_Kind_Effect) {
        batt_m_parser_Parser_next(arena, self);
        batt_m_token_Token name = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
        return ((batt_m_ast_PlatformDecl){ .tag = batt_m_ast_PlatformDecl_tag_Effect, .data = { .Effect = ((batt_m_ast_EffectDecl){ .pos = (tok.pos), .name = (name.lit) }) } });
    }
    if ((tok.kind) == batt_m_token_Kind_Struct) {
        return ((batt_m_ast_PlatformDecl){ .tag = batt_m_ast_PlatformDecl_tag_Struct, .data = { .Struct = batt_m_parser_Parser_parse_struct_decl(arena, self) } });
    }
    if ((tok.kind) == batt_m_token_Kind_Enum) {
        return ((batt_m_ast_PlatformDecl){ .tag = batt_m_ast_PlatformDecl_tag_Enum, .data = { .Enum = batt_m_parser_Parser_parse_enum_decl(arena, self) } });
    }
    if ((tok.kind) == batt_m_token_Kind_Entry) {
        batt_m_parser_Parser_next(arena, self);
        batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Fn);
        batt_m_token_Token name = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
        batt_m_ast_Signature sig = batt_m_parser_Parser_parse_signature(arena, self);
        batt_slice_m_ast_ContractClause contracts = batt_m_parser_Parser_parse_contracts(arena, self);
        return ((batt_m_ast_PlatformDecl){ .tag = batt_m_ast_PlatformDecl_tag_Entry, .data = { .Entry = ((batt_m_ast_EntryDecl){ .pos = (tok.pos), .name = (name.lit), .sig = sig, .contracts = contracts }) } });
    }
    if ((tok.kind) == batt_m_token_Kind_Fn) {
        batt_m_token_Token fn_tok = batt_m_parser_Parser_next(arena, self);
        batt_m_token_Token type_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
        batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Dot);
        bool mutate = false;
        if ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Hash)) {
            mutate = true;
            batt_m_parser_Parser_next(arena, self);
        }
        batt_m_token_Token name_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
        batt_m_ast_Signature sig = batt_m_parser_Parser_parse_signature(arena, self);
        batt_slice_m_ast_ContractClause contracts = batt_m_parser_Parser_parse_contracts(arena, self);
        return ((batt_m_ast_PlatformDecl){ .tag = batt_m_ast_PlatformDecl_tag_Operation, .data = { .Operation = ((batt_m_ast_OperationDecl){ .pos = (fn_tok.pos), .type_name = (type_tok.lit), .mutate = mutate, .name = (name_tok.lit), .sig = sig, .contracts = contracts }) } });
    }
    batt_m_parser_Parser_fail_expected(arena, self, (tok.pos), BATT_TEXT("platform declaration"), (tok.kind));
    return ((batt_m_ast_PlatformDecl){ .tag = batt_m_ast_PlatformDecl_tag_OpaqueType, .data = { .OpaqueType = ((batt_m_ast_OpaqueTypeDecl){ .pos = (tok.pos), .name = BATT_TEXT("") }) } });
}

static batt_m_ast_PlatformFile batt_m_parser_Parser_parse_platform_file(batt_arena *arena, batt_m_parser_Parser *self, batt_text filename) {
    (void)arena;
    (void)self;
    batt_m_ast_PlatformDecl dummy = ((batt_m_ast_PlatformDecl){ .tag = batt_m_ast_PlatformDecl_tag_OpaqueType, .data = { .OpaqueType = ((batt_m_ast_OpaqueTypeDecl){ .pos = batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0)), .name = BATT_TEXT("") }) } });
    int64_t cap = INT64_C(16);
    batt_mut_slice_m_ast_PlatformDecl decls = _batt_new_slice_fill_m_ast_PlatformDecl(arena, dummy, cap, __FILE__, __LINE__);
    int64_t count = INT64_C(0);
    while ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) != batt_m_token_Kind_Eof)) {
        batt_m_ast_PlatformDecl d = batt_m_parser_Parser_parse_platform_decl(arena, self);
        batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Newline);
        if (count == cap) {
            int64_t nc = batt_mul_i64(cap, INT64_C(2));
            batt_mut_slice_m_ast_PlatformDecl nd = _batt_new_slice_fill_m_ast_PlatformDecl(arena, dummy, nc, __FILE__, __LINE__);
            int64_t i = INT64_C(0);
            while (i < count) {
                _batt_mut_slice_set_m_ast_PlatformDecl(nd, i, _batt_mut_slice_get_m_ast_PlatformDecl(decls, i, __FILE__, __LINE__), __FILE__, __LINE__);
                i = batt_add_i64(i, INT64_C(1));
            }
            decls = nd;
            cap = nc;
        }
        _batt_mut_slice_set_m_ast_PlatformDecl(decls, count, d, __FILE__, __LINE__);
        count = batt_add_i64(count, INT64_C(1));
    }
    return ((batt_m_ast_PlatformFile){ .filename = filename, .decls = _batt_as_ro_slice_m_ast_PlatformDecl(_batt_mut_slice_sub_m_ast_PlatformDecl(decls, INT64_C(0), true, count, __FILE__, __LINE__)) });
}

static const batt_m_ast_Expr * batt_m_parser_Parser_parse_expr(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    return batt_m_parser_Parser_parse_or(arena, self);
}

static const batt_m_ast_Expr * batt_m_parser_Parser_parse_expr_no_struct_lit(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    bool prev = (self->no_struct_lit);
    self->no_struct_lit = true;
    const batt_m_ast_Expr *expr = batt_m_parser_Parser_parse_expr(arena, self);
    self->no_struct_lit = prev;
    return expr;
}

static const batt_m_ast_Expr * batt_m_parser_Parser_parse_or(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    const batt_m_ast_Expr *left = batt_m_parser_Parser_parse_and(arena, self);
    while ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Or)) {
        batt_m_token_Token op = batt_m_parser_Parser_next(arena, self);
        const batt_m_ast_Expr *right = batt_m_parser_Parser_parse_and(arena, self);
        left = _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Binary, .data = { .Binary = ((batt_m_ast_BinaryExpr){ .pos = (op.pos), .op = (op.kind), .left = left, .right = right }) } }));
    }
    return left;
}

static const batt_m_ast_Expr * batt_m_parser_Parser_parse_and(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    const batt_m_ast_Expr *left = batt_m_parser_Parser_parse_rel(arena, self);
    while ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_And)) {
        batt_m_token_Token op = batt_m_parser_Parser_next(arena, self);
        const batt_m_ast_Expr *right = batt_m_parser_Parser_parse_rel(arena, self);
        left = _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Binary, .data = { .Binary = ((batt_m_ast_BinaryExpr){ .pos = (op.pos), .op = (op.kind), .left = left, .right = right }) } }));
    }
    return left;
}

static bool batt_m_parser_fn_is_rel_op(batt_arena *arena, batt_m_token_Kind k) {
    (void)arena;
    return ((((((k == batt_m_token_Kind_Eq) || (k == batt_m_token_Kind_Neq)) || (k == batt_m_token_Kind_Lt)) || (k == batt_m_token_Kind_Le)) || (k == batt_m_token_Kind_Gt)) || (k == batt_m_token_Kind_Ge));
}

static const batt_m_ast_Expr * batt_m_parser_Parser_parse_rel(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    const batt_m_ast_Expr *left = batt_m_parser_Parser_parse_add(arena, self);
    while ((!((self->has_err))) && batt_m_parser_fn_is_rel_op(arena, (batt_m_parser_Parser_cur(arena, self).kind))) {
        batt_m_token_Token op = batt_m_parser_Parser_next(arena, self);
        const batt_m_ast_Expr *right = batt_m_parser_Parser_parse_add(arena, self);
        left = _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Binary, .data = { .Binary = ((batt_m_ast_BinaryExpr){ .pos = (op.pos), .op = (op.kind), .left = left, .right = right }) } }));
    }
    return left;
}

static const batt_m_ast_Expr * batt_m_parser_Parser_parse_add(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    const batt_m_ast_Expr *left = batt_m_parser_Parser_parse_mul(arena, self);
    while ((!((self->has_err))) && ((((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Plus) || ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Minus)))) {
        batt_m_token_Token op = batt_m_parser_Parser_next(arena, self);
        const batt_m_ast_Expr *right = batt_m_parser_Parser_parse_mul(arena, self);
        left = _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Binary, .data = { .Binary = ((batt_m_ast_BinaryExpr){ .pos = (op.pos), .op = (op.kind), .left = left, .right = right }) } }));
    }
    return left;
}

static const batt_m_ast_Expr * batt_m_parser_Parser_parse_mul(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    const batt_m_ast_Expr *left = batt_m_parser_Parser_parse_unary(arena, self);
    while ((!((self->has_err))) && (((((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Star) || ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Slash)) || ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Percent)))) {
        batt_m_token_Token op = batt_m_parser_Parser_next(arena, self);
        const batt_m_ast_Expr *right = batt_m_parser_Parser_parse_unary(arena, self);
        left = _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Binary, .data = { .Binary = ((batt_m_ast_BinaryExpr){ .pos = (op.pos), .op = (op.kind), .left = left, .right = right }) } }));
    }
    return left;
}

static const batt_m_ast_Expr * batt_m_parser_Parser_parse_unary(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Kind k = (batt_m_parser_Parser_cur(arena, self).kind);
    if (k == batt_m_token_Kind_New) {
        batt_m_token_Token tok = batt_m_parser_Parser_next(arena, self);
        if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_LBrack) {
            batt_m_parser_Parser_next(arena, self);
            batt_slice_m_ast_Expr empty_elems = ((batt_slice_m_ast_Expr){ .ptr = NULL, .len = 0 });
            if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_RBrack) {
                batt_m_parser_Parser_next(arena, self);
                return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_NewSlice, .data = { .NewSlice = ((batt_m_ast_NewSliceExpr){ .pos = (tok.pos), .elems = empty_elems, .init = ((batt_m_ast_OptExpr){ .tag = batt_m_ast_OptExpr_tag_None }), .len_expr = ((batt_m_ast_OptExpr){ .tag = batt_m_ast_OptExpr_tag_None }) }) } }));
            }
            const batt_m_ast_Expr *first = batt_m_parser_Parser_parse_expr(arena, self);
            if ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Semi)) {
                batt_m_parser_Parser_next(arena, self);
                const batt_m_ast_Expr *len_expr = batt_m_parser_Parser_parse_expr(arena, self);
                batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RBrack);
                return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_NewSlice, .data = { .NewSlice = ((batt_m_ast_NewSliceExpr){ .pos = (tok.pos), .elems = empty_elems, .init = ((batt_m_ast_OptExpr){ .tag = batt_m_ast_OptExpr_tag_Some, .data = { .Some = first } }), .len_expr = ((batt_m_ast_OptExpr){ .tag = batt_m_ast_OptExpr_tag_Some, .data = { .Some = len_expr } }) }) } }));
            }
            int64_t cap = INT64_C(8);
            batt_mut_slice_m_ast_Expr elems = _batt_new_slice_fill_m_ast_Expr(arena, (*(first)), cap, __FILE__, __LINE__);
            int64_t count = INT64_C(1);
            while ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Comma)) {
                batt_m_parser_Parser_next(arena, self);
                if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_RBrack) {
                    break;
                }
                const batt_m_ast_Expr *el = batt_m_parser_Parser_parse_expr(arena, self);
                if (count == cap) {
                    int64_t nc = batt_mul_i64(cap, INT64_C(2));
                    batt_mut_slice_m_ast_Expr ne = _batt_new_slice_fill_m_ast_Expr(arena, (*(first)), nc, __FILE__, __LINE__);
                    int64_t i = INT64_C(0);
                    while (i < count) {
                        _batt_mut_slice_set_m_ast_Expr(ne, i, _batt_mut_slice_get_m_ast_Expr(elems, i, __FILE__, __LINE__), __FILE__, __LINE__);
                        i = batt_add_i64(i, INT64_C(1));
                    }
                    elems = ne;
                    cap = nc;
                }
                _batt_mut_slice_set_m_ast_Expr(elems, count, (*(el)), __FILE__, __LINE__);
                count = batt_add_i64(count, INT64_C(1));
            }
            batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RBrack);
            return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_NewSlice, .data = { .NewSlice = ((batt_m_ast_NewSliceExpr){ .pos = (tok.pos), .elems = _batt_as_ro_slice_m_ast_Expr(_batt_mut_slice_sub_m_ast_Expr(elems, INT64_C(0), true, count, __FILE__, __LINE__)), .init = ((batt_m_ast_OptExpr){ .tag = batt_m_ast_OptExpr_tag_None }), .len_expr = ((batt_m_ast_OptExpr){ .tag = batt_m_ast_OptExpr_tag_None }) }) } }));
        }
        const batt_m_ast_Expr *inner = batt_m_parser_Parser_parse_expr(arena, self);
        return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_New, .data = { .New = ((batt_m_ast_NewExpr){ .pos = (tok.pos), .expr = inner }) } }));
    }
    if (k == batt_m_token_Kind_Keep) {
        batt_m_token_Token tok = batt_m_parser_Parser_next(arena, self);
        const batt_m_ast_Expr *inner = batt_m_parser_Parser_parse_expr(arena, self);
        return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Keep, .data = { .Keep = ((batt_m_ast_KeepExpr){ .pos = (tok.pos), .expr = inner }) } }));
    }
    if (k == batt_m_token_Kind_Star) {
        batt_m_token_Token tok = batt_m_parser_Parser_next(arena, self);
        const batt_m_ast_Expr *inner = batt_m_parser_Parser_parse_unary(arena, self);
        return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Deref, .data = { .Deref = ((batt_m_ast_DerefExpr){ .pos = (tok.pos), .expr = inner }) } }));
    }
    if ((k == batt_m_token_Kind_Minus) || (k == batt_m_token_Kind_Bang)) {
        batt_m_token_Token tok = batt_m_parser_Parser_next(arena, self);
        const batt_m_ast_Expr *inner = batt_m_parser_Parser_parse_unary(arena, self);
        return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Unary, .data = { .Unary = ((batt_m_ast_UnaryExpr){ .pos = (tok.pos), .op = (tok.kind), .expr = inner }) } }));
    }
    return batt_m_parser_Parser_parse_primary_expr(arena, self);
}

static const batt_m_ast_Expr * batt_m_parser_Parser_parse_primary_expr(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    const batt_m_ast_Expr *expr = batt_m_parser_Parser_parse_operand(arena, self);
    while (!((self->has_err))) {
        batt_m_token_Token tok = batt_m_parser_Parser_cur(arena, self);
        if (((tok.kind) == batt_m_token_Kind_Dot) || ((tok.kind) == batt_m_token_Kind_Arrow)) {
            batt_m_parser_Parser_next(arena, self);
            bool is_arrow = ((tok.kind) == batt_m_token_Kind_Arrow);
            bool mutate = false;
            if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Hash) {
                mutate = true;
                batt_m_parser_Parser_next(arena, self);
            }
            batt_m_token_Token name_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
            expr = _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Selector, .data = { .Selector = ((batt_m_ast_SelectorExpr){ .pos = (tok.pos), .x = expr, .arrow = is_arrow, .mutate = mutate, .name = (name_tok.lit) }) } }));
        } else if ((tok.kind) == batt_m_token_Kind_LParen) {
            expr = batt_m_parser_Parser_parse_arguments(arena, self, expr);
        } else if ((tok.kind) == batt_m_token_Kind_LBrack) {
            batt_m_parser_Parser_next(arena, self);
            if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Colon) {
                batt_m_parser_Parser_next(arena, self);
                batt_m_ast_OptExpr high = ((batt_m_ast_OptExpr){ .tag = batt_m_ast_OptExpr_tag_None });
                if ((batt_m_parser_Parser_cur(arena, self).kind) != batt_m_token_Kind_RBrack) {
                    high = ((batt_m_ast_OptExpr){ .tag = batt_m_ast_OptExpr_tag_Some, .data = { .Some = batt_m_parser_Parser_parse_expr(arena, self) } });
                }
                batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RBrack);
                expr = _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Slice, .data = { .Slice = ((batt_m_ast_SliceExpr){ .pos = (tok.pos), .x = expr, .low = ((batt_m_ast_OptExpr){ .tag = batt_m_ast_OptExpr_tag_None }), .high = high }) } }));
            } else {
                const batt_m_ast_Expr *first = batt_m_parser_Parser_parse_expr(arena, self);
                if ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Colon)) {
                    batt_m_parser_Parser_next(arena, self);
                    batt_m_ast_OptExpr high = ((batt_m_ast_OptExpr){ .tag = batt_m_ast_OptExpr_tag_None });
                    if ((batt_m_parser_Parser_cur(arena, self).kind) != batt_m_token_Kind_RBrack) {
                        high = ((batt_m_ast_OptExpr){ .tag = batt_m_ast_OptExpr_tag_Some, .data = { .Some = batt_m_parser_Parser_parse_expr(arena, self) } });
                    }
                    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RBrack);
                    expr = _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Slice, .data = { .Slice = ((batt_m_ast_SliceExpr){ .pos = (tok.pos), .x = expr, .low = ((batt_m_ast_OptExpr){ .tag = batt_m_ast_OptExpr_tag_Some, .data = { .Some = first } }), .high = high }) } }));
                } else {
                    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RBrack);
                    expr = _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Index, .data = { .Index = ((batt_m_ast_IndexExpr){ .pos = (tok.pos), .x = expr, .index = first }) } }));
                }
            }
        } else {
            break;
        }
    }
    return expr;
}

static const batt_m_ast_Expr * batt_m_parser_Parser_parse_operand(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token tok = batt_m_parser_Parser_cur(arena, self);
    if ((tok.kind) == batt_m_token_Kind_Ident) {
        batt_m_parser_Parser_next(arena, self);
        if ((!((self->no_struct_lit))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_LBrace)) {
            return batt_m_parser_Parser_parse_struct_lit(arena, self, (tok.pos), BATT_TEXT(""), (tok.lit));
        }
        if ((((!((self->no_struct_lit))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Dot)) && ((batt_m_parser_Parser_peek(arena, self).kind) == batt_m_token_Kind_Ident)) && ((batt_m_parser_Parser_peek_at(arena, self, INT64_C(2)).kind) == batt_m_token_Kind_LBrace)) {
            batt_m_parser_Parser_next(arena, self);
            batt_m_token_Token type_tok = batt_m_parser_Parser_next(arena, self);
            return batt_m_parser_Parser_parse_struct_lit(arena, self, (tok.pos), (tok.lit), (type_tok.lit));
        }
        return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Ident, .data = { .Ident = ((batt_m_ast_IdentExpr){ .pos = (tok.pos), .name = (tok.lit) }) } }));
    }
    if ((tok.kind) == batt_m_token_Kind_Result) {
        batt_m_parser_Parser_next(arena, self);
        return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Result, .data = { .Result = (tok.pos) } }));
    }
    if ((tok.kind) == batt_m_token_Kind_Self) {
        batt_m_parser_Parser_next(arena, self);
        return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_SelfExpr, .data = { .SelfExpr = (tok.pos) } }));
    }
    if ((tok.kind) == batt_m_token_Kind_Decimal) {
        batt_m_parser_Parser_next(arena, self);
        return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Int, .data = { .Int = ((batt_m_ast_IntLit){ .pos = (tok.pos), .value = (tok.lit) }) } }));
    }
    if ((tok.kind) == batt_m_token_Kind_Byte) {
        batt_m_parser_Parser_next(arena, self);
        return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Byte, .data = { .Byte = ((batt_m_ast_ByteLit){ .pos = (tok.pos), .value = batt_text_byte((tok.lit), INT64_C(0)) }) } }));
    }
    if ((tok.kind) == batt_m_token_Kind_True) {
        batt_m_parser_Parser_next(arena, self);
        return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Bool, .data = { .Bool = ((batt_m_ast_BoolLit){ .pos = (tok.pos), .value = true }) } }));
    }
    if ((tok.kind) == batt_m_token_Kind_False) {
        batt_m_parser_Parser_next(arena, self);
        return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Bool, .data = { .Bool = ((batt_m_ast_BoolLit){ .pos = (tok.pos), .value = false }) } }));
    }
    if ((tok.kind) == batt_m_token_Kind_String) {
        batt_m_parser_Parser_next(arena, self);
        return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_String, .data = { .String = ((batt_m_ast_StringLit){ .pos = (tok.pos), .value = (tok.lit) }) } }));
    }
    if ((tok.kind) == batt_m_token_Kind_InterpStart) {
        batt_m_parser_Parser_next(arena, self);
        int64_t p_cap = INT64_C(8);
        batt_mut_slice_text parts = _batt_new_slice_fill_text(arena, BATT_TEXT(""), p_cap, __FILE__, __LINE__);
        _batt_mut_slice_set_text(parts, INT64_C(0), (tok.lit), __FILE__, __LINE__);
        int64_t p_cnt = INT64_C(1);
        batt_m_ast_Expr dummy_e = ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Bool, .data = { .Bool = ((batt_m_ast_BoolLit){ .pos = (tok.pos), .value = false }) } });
        int64_t e_cap = INT64_C(8);
        batt_mut_slice_m_ast_Expr exprs = _batt_new_slice_fill_m_ast_Expr(arena, dummy_e, e_cap, __FILE__, __LINE__);
        int64_t e_cnt = INT64_C(0);
        bool prev_nsl = (self->no_struct_lit);
        self->no_struct_lit = false;
        while (!((self->has_err))) {
            const batt_m_ast_Expr *ex = batt_m_parser_Parser_parse_expr(arena, self);
            if (self->has_err) {
                break;
            }
            if (e_cnt == e_cap) {
                int64_t nc = batt_mul_i64(e_cap, INT64_C(2));
                batt_mut_slice_m_ast_Expr ne = _batt_new_slice_fill_m_ast_Expr(arena, dummy_e, nc, __FILE__, __LINE__);
                int64_t k = INT64_C(0);
                while (k < e_cnt) {
                    _batt_mut_slice_set_m_ast_Expr(ne, k, _batt_mut_slice_get_m_ast_Expr(exprs, k, __FILE__, __LINE__), __FILE__, __LINE__);
                    k = batt_add_i64(k, INT64_C(1));
                }
                exprs = ne;
                e_cap = nc;
            }
            _batt_mut_slice_set_m_ast_Expr(exprs, e_cnt, (*(ex)), __FILE__, __LINE__);
            e_cnt = batt_add_i64(e_cnt, INT64_C(1));
            batt_m_token_Token cur = batt_m_parser_Parser_cur(arena, self);
            if ((cur.kind) == batt_m_token_Kind_InterpMid) {
                batt_m_parser_Parser_next(arena, self);
                if (p_cnt == p_cap) {
                    int64_t nc = batt_mul_i64(p_cap, INT64_C(2));
                    batt_mut_slice_text np = _batt_new_slice_fill_text(arena, BATT_TEXT(""), nc, __FILE__, __LINE__);
                    int64_t k = INT64_C(0);
                    while (k < p_cnt) {
                        _batt_mut_slice_set_text(np, k, _batt_mut_slice_get_text(parts, k, __FILE__, __LINE__), __FILE__, __LINE__);
                        k = batt_add_i64(k, INT64_C(1));
                    }
                    parts = np;
                    p_cap = nc;
                }
                _batt_mut_slice_set_text(parts, p_cnt, (cur.lit), __FILE__, __LINE__);
                p_cnt = batt_add_i64(p_cnt, INT64_C(1));
            } else if ((cur.kind) == batt_m_token_Kind_InterpEnd) {
                batt_m_parser_Parser_next(arena, self);
                if (p_cnt == p_cap) {
                    int64_t nc = batt_mul_i64(p_cap, INT64_C(2));
                    batt_mut_slice_text np = _batt_new_slice_fill_text(arena, BATT_TEXT(""), nc, __FILE__, __LINE__);
                    int64_t k = INT64_C(0);
                    while (k < p_cnt) {
                        _batt_mut_slice_set_text(np, k, _batt_mut_slice_get_text(parts, k, __FILE__, __LINE__), __FILE__, __LINE__);
                        k = batt_add_i64(k, INT64_C(1));
                    }
                    parts = np;
                    p_cap = nc;
                }
                _batt_mut_slice_set_text(parts, p_cnt, (cur.lit), __FILE__, __LINE__);
                p_cnt = batt_add_i64(p_cnt, INT64_C(1));
                break;
            } else {
                batt_m_parser_Parser_fail_expected(arena, self, (cur.pos), BATT_TEXT("'}'"), (cur.kind));
                break;
            }
        }
        self->no_struct_lit = prev_nsl;
        return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Interp, .data = { .Interp = ((batt_m_ast_InterpExpr){ .pos = (tok.pos), .parts = _batt_as_ro_slice_text(_batt_mut_slice_sub_text(parts, INT64_C(0), true, p_cnt, __FILE__, __LINE__)), .exprs = _batt_as_ro_slice_m_ast_Expr(_batt_mut_slice_sub_m_ast_Expr(exprs, INT64_C(0), true, e_cnt, __FILE__, __LINE__)) }) } }));
    }
    if ((tok.kind) == batt_m_token_Kind_LParen) {
        batt_m_parser_Parser_next(arena, self);
        bool prev = (self->no_struct_lit);
        self->no_struct_lit = false;
        const batt_m_ast_Expr *inner = batt_m_parser_Parser_parse_expr(arena, self);
        self->no_struct_lit = prev;
        batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RParen);
        return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Paren, .data = { .Paren = ((batt_m_ast_ParenExpr){ .pos = (tok.pos), .expr = inner }) } }));
    }
    batt_m_parser_Parser_fail_expected(arena, self, (tok.pos), BATT_TEXT("expression"), (tok.kind));
    return batt_m_parser_fn_dummy_expr(arena, (tok.pos));
}

static batt_m_ast_FieldInit batt_m_parser_Parser_parse_field_init(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token name_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Colon);
    const batt_m_ast_Expr *val = batt_m_parser_Parser_parse_expr(arena, self);
    return ((batt_m_ast_FieldInit){ .pos = (name_tok.pos), .name = (name_tok.lit), .value = val });
}

static const batt_m_ast_Expr * batt_m_parser_Parser_parse_struct_lit(batt_arena *arena, batt_m_parser_Parser *self, batt_m_diag_Pos pos, batt_text mod_name, batt_text type_name) {
    (void)arena;
    (void)self;
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_LBrace);
    batt_m_parser_Parser_skip_optional_newline(arena, self);
    batt_m_ast_FieldInit first = batt_m_parser_Parser_parse_field_init(arena, self);
    int64_t cap = INT64_C(8);
    batt_mut_slice_m_ast_FieldInit fields = _batt_new_slice_fill_m_ast_FieldInit(arena, first, cap, __FILE__, __LINE__);
    int64_t count = INT64_C(1);
    while ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Comma)) {
        batt_m_parser_Parser_next(arena, self);
        batt_m_parser_Parser_skip_optional_newline(arena, self);
        if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_RBrace) {
            break;
        }
        batt_m_ast_FieldInit fi = batt_m_parser_Parser_parse_field_init(arena, self);
        if (count == cap) {
            int64_t nc = batt_mul_i64(cap, INT64_C(2));
            batt_mut_slice_m_ast_FieldInit nf = _batt_new_slice_fill_m_ast_FieldInit(arena, first, nc, __FILE__, __LINE__);
            int64_t i = INT64_C(0);
            while (i < count) {
                _batt_mut_slice_set_m_ast_FieldInit(nf, i, _batt_mut_slice_get_m_ast_FieldInit(fields, i, __FILE__, __LINE__), __FILE__, __LINE__);
                i = batt_add_i64(i, INT64_C(1));
            }
            fields = nf;
            cap = nc;
        }
        _batt_mut_slice_set_m_ast_FieldInit(fields, count, fi, __FILE__, __LINE__);
        count = batt_add_i64(count, INT64_C(1));
    }
    batt_m_parser_Parser_skip_optional_newline(arena, self);
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RBrace);
    return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_StructLit, .data = { .StructLit = ((batt_m_ast_StructLit){ .pos = pos, .module_name = mod_name, .type_name = type_name, .fields = _batt_as_ro_slice_m_ast_FieldInit(_batt_mut_slice_sub_m_ast_FieldInit(fields, INT64_C(0), true, count, __FILE__, __LINE__)) }) } }));
}

static batt_m_ast_CallArg batt_m_parser_Parser_parse_call_arg(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_diag_Pos pos = (batt_m_parser_Parser_cur(arena, self).pos);
    bool mutate = false;
    if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Hash) {
        mutate = true;
        batt_m_parser_Parser_next(arena, self);
    }
    const batt_m_ast_Expr *expr = batt_m_parser_Parser_parse_expr(arena, self);
    return ((batt_m_ast_CallArg){ .pos = pos, .mutate = mutate, .expr = expr });
}

static batt_slice_m_ast_CallArg batt_m_parser_Parser_parse_call_arg_list(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_ast_CallArg first = batt_m_parser_Parser_parse_call_arg(arena, self);
    int64_t cap = INT64_C(8);
    batt_mut_slice_m_ast_CallArg items = _batt_new_slice_fill_m_ast_CallArg(arena, first, cap, __FILE__, __LINE__);
    int64_t count = INT64_C(1);
    while ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Comma)) {
        batt_m_parser_Parser_next(arena, self);
        batt_m_ast_CallArg arg = batt_m_parser_Parser_parse_call_arg(arena, self);
        if (count == cap) {
            int64_t nc = batt_mul_i64(cap, INT64_C(2));
            batt_mut_slice_m_ast_CallArg ni = _batt_new_slice_fill_m_ast_CallArg(arena, first, nc, __FILE__, __LINE__);
            int64_t i = INT64_C(0);
            while (i < count) {
                _batt_mut_slice_set_m_ast_CallArg(ni, i, _batt_mut_slice_get_m_ast_CallArg(items, i, __FILE__, __LINE__), __FILE__, __LINE__);
                i = batt_add_i64(i, INT64_C(1));
            }
            items = ni;
            cap = nc;
        }
        _batt_mut_slice_set_m_ast_CallArg(items, count, arg, __FILE__, __LINE__);
        count = batt_add_i64(count, INT64_C(1));
    }
    return _batt_as_ro_slice_m_ast_CallArg(_batt_mut_slice_sub_m_ast_CallArg(items, INT64_C(0), true, count, __FILE__, __LINE__));
}

static const batt_m_ast_Expr * batt_m_parser_Parser_parse_arguments(batt_arena *arena, batt_m_parser_Parser *self, const batt_m_ast_Expr *callee) {
    (void)arena;
    (void)self;
    batt_m_token_Token lp = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_LParen);
    bool has_semi = false;
    batt_slice_m_ast_CallArg effect_args = ((batt_slice_m_ast_CallArg){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_CallArg pure_args = ((batt_slice_m_ast_CallArg){ .ptr = NULL, .len = 0 });
    if ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) != batt_m_token_Kind_RParen)) {
        batt_slice_m_ast_CallArg first_list = batt_m_parser_Parser_parse_call_arg_list(arena, self);
        if ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Semi)) {
            batt_m_parser_Parser_next(arena, self);
            has_semi = true;
            effect_args = first_list;
            if ((batt_m_parser_Parser_cur(arena, self).kind) != batt_m_token_Kind_RParen) {
                pure_args = batt_m_parser_Parser_parse_call_arg_list(arena, self);
            }
        } else {
            pure_args = first_list;
        }
    }
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RParen);
    return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Call, .data = { .Call = ((batt_m_ast_CallExpr){ .pos = (lp.pos), .callee = callee, .has_semi = has_semi, .effect_args = effect_args, .pure_args = pure_args }) } }));
}

static const batt_m_ast_Block * batt_m_parser_Parser_parse_block(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token lb = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_LBrace);
    if (self->has_err) {
        return batt_m_parser_fn_dummy_block(arena, (lb.pos));
    }
    batt_m_parser_Parser_skip_optional_newline(arena, self);
    batt_m_ast_Stmt dummy_s = ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_Break, .data = { .Break = (lb.pos) } });
    int64_t cap = INT64_C(16);
    batt_mut_slice_m_ast_Stmt stmts = _batt_new_slice_fill_m_ast_Stmt(arena, dummy_s, cap, __FILE__, __LINE__);
    int64_t count = INT64_C(0);
    if ((batt_m_parser_Parser_cur(arena, self).kind) != batt_m_token_Kind_RBrace) {
        batt_m_ast_Stmt first = batt_m_parser_Parser_parse_stmt(arena, self);
        if (self->has_err) {
            return batt_m_parser_fn_dummy_block(arena, (lb.pos));
        }
        _batt_mut_slice_set_m_ast_Stmt(stmts, INT64_C(0), first, __FILE__, __LINE__);
        count = INT64_C(1);
        while ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Newline) {
            batt_m_parser_Parser_next(arena, self);
            if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_RBrace) {
                break;
            }
            batt_m_ast_Stmt s = batt_m_parser_Parser_parse_stmt(arena, self);
            if (self->has_err) {
                return batt_m_parser_fn_dummy_block(arena, (lb.pos));
            }
            if (count == cap) {
                int64_t nc = batt_mul_i64(cap, INT64_C(2));
                batt_mut_slice_m_ast_Stmt ns = _batt_new_slice_fill_m_ast_Stmt(arena, dummy_s, nc, __FILE__, __LINE__);
                int64_t i = INT64_C(0);
                while (i < count) {
                    _batt_mut_slice_set_m_ast_Stmt(ns, i, _batt_mut_slice_get_m_ast_Stmt(stmts, i, __FILE__, __LINE__), __FILE__, __LINE__);
                    i = batt_add_i64(i, INT64_C(1));
                }
                stmts = ns;
                cap = nc;
            }
            _batt_mut_slice_set_m_ast_Stmt(stmts, count, s, __FILE__, __LINE__);
            count = batt_add_i64(count, INT64_C(1));
        }
    }
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RBrace);
    return _batt_new_m_ast_Block(arena, ((batt_m_ast_Block){ .pos = (lb.pos), .stmts = _batt_as_ro_slice_m_ast_Stmt(_batt_mut_slice_sub_m_ast_Stmt(stmts, INT64_C(0), true, count, __FILE__, __LINE__)) }));
}

static bool batt_m_parser_Parser_is_ptr_field_assign_target(batt_arena *arena, const batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    if (((batt_m_parser_Parser_peek_at(arena, self, INT64_C(1)).kind) != batt_m_token_Kind_Arrow) || ((batt_m_parser_Parser_peek_at(arena, self, INT64_C(2)).kind) != batt_m_token_Kind_Ident)) {
        return false;
    }
    if ((batt_m_parser_Parser_peek_at(arena, self, INT64_C(3)).kind) == batt_m_token_Kind_Assign) {
        return true;
    }
    if ((batt_m_parser_Parser_peek_at(arena, self, INT64_C(3)).kind) != batt_m_token_Kind_LBrack) {
        return false;
    }
    int64_t depth = INT64_C(0);
    int64_t off = INT64_C(3);
    while (true) {
        batt_m_token_Kind k = (batt_m_parser_Parser_peek_at(arena, self, off).kind);
        if ((k == batt_m_token_Kind_Eof) || (k == batt_m_token_Kind_Newline)) {
            return false;
        }
        if (k == batt_m_token_Kind_LBrack) {
            depth = batt_add_i64(depth, INT64_C(1));
        } else if (k == batt_m_token_Kind_RBrack) {
            depth = batt_sub_i64(depth, INT64_C(1));
            if (depth == INT64_C(0)) {
                return ((batt_m_parser_Parser_peek_at(arena, self, batt_add_i64(off, INT64_C(1))).kind) == batt_m_token_Kind_Assign);
            }
        }
        off = batt_add_i64(off, INT64_C(1));
    }
    return false;
}

static bool batt_m_parser_Parser_is_index_assign_target(batt_arena *arena, const batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    if ((batt_m_parser_Parser_peek_at(arena, self, INT64_C(1)).kind) != batt_m_token_Kind_LBrack) {
        return false;
    }
    int64_t depth = INT64_C(0);
    int64_t off = INT64_C(1);
    while (true) {
        batt_m_token_Kind k = (batt_m_parser_Parser_peek_at(arena, self, off).kind);
        if ((k == batt_m_token_Kind_Eof) || (k == batt_m_token_Kind_Newline)) {
            return false;
        }
        if (k == batt_m_token_Kind_LBrack) {
            depth = batt_add_i64(depth, INT64_C(1));
        } else if (k == batt_m_token_Kind_RBrack) {
            depth = batt_sub_i64(depth, INT64_C(1));
            if (depth == INT64_C(0)) {
                return ((batt_m_parser_Parser_peek_at(arena, self, batt_add_i64(off, INT64_C(1))).kind) == batt_m_token_Kind_Assign);
            }
        }
        off = batt_add_i64(off, INT64_C(1));
    }
    return false;
}

static bool batt_m_parser_Parser_is_assign_target(batt_arena *arena, const batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    int64_t off = INT64_C(1);
    while ((batt_m_parser_Parser_peek_at(arena, self, off).kind) == batt_m_token_Kind_Dot) {
        if ((batt_m_parser_Parser_peek_at(arena, self, batt_add_i64(off, INT64_C(1))).kind) != batt_m_token_Kind_Ident) {
            return false;
        }
        off = batt_add_i64(off, INT64_C(2));
    }
    return ((batt_m_parser_Parser_peek_at(arena, self, off).kind) == batt_m_token_Kind_Assign);
}

static bool batt_m_parser_Parser_is_match_arm_start(batt_arena *arena, const batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token t0 = batt_m_parser_Parser_cur(arena, self);
    if ((((t0.kind) == batt_m_token_Kind_Ident) && batt_text_eq((t0.lit), BATT_TEXT("_"))) && ((batt_m_parser_Parser_peek_at(arena, self, INT64_C(1)).kind) == batt_m_token_Kind_FatArrow)) {
        return true;
    }
    if ((((t0.kind) == batt_m_token_Kind_Ident) && ((batt_m_parser_Parser_peek_at(arena, self, INT64_C(1)).kind) == batt_m_token_Kind_Dot)) && ((batt_m_parser_Parser_peek_at(arena, self, INT64_C(2)).kind) == batt_m_token_Kind_Ident)) {
        int64_t off = INT64_C(3);
        if (((batt_m_parser_Parser_peek_at(arena, self, off).kind) == batt_m_token_Kind_Dot) && ((batt_m_parser_Parser_peek_at(arena, self, batt_add_i64(off, INT64_C(1))).kind) == batt_m_token_Kind_Ident)) {
            off = batt_add_i64(off, INT64_C(2));
        }
        if ((batt_m_parser_Parser_peek_at(arena, self, off).kind) == batt_m_token_Kind_LParen) {
            if (((batt_m_parser_Parser_peek_at(arena, self, batt_add_i64(off, INT64_C(1))).kind) == batt_m_token_Kind_Ident) && ((batt_m_parser_Parser_peek_at(arena, self, batt_add_i64(off, INT64_C(2))).kind) == batt_m_token_Kind_RParen)) {
                off = batt_add_i64(off, INT64_C(3));
            } else {
                return false;
            }
        }
        batt_m_token_Kind nk = (batt_m_parser_Parser_peek_at(arena, self, off).kind);
        return ((nk == batt_m_token_Kind_FatArrow) || (nk == batt_m_token_Kind_Pipe));
    }
    return false;
}

static batt_m_ast_Stmt batt_m_parser_Parser_parse_let_else_stmt(batt_arena *arena, batt_m_parser_Parser *self, batt_m_token_Token let_tok) {
    (void)arena;
    (void)self;
    batt_m_ast_MatchPattern pat = batt_m_parser_Parser_parse_match_pattern(arena, self);
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Assign);
    const batt_m_ast_Expr *val = batt_m_parser_Parser_parse_expr(arena, self);
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Else);
    batt_m_token_Token lb = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_LBrace);
    if (self->has_err) {
        batt_slice_m_ast_MatchArm empty_a = ((batt_slice_m_ast_MatchArm){ .ptr = NULL, .len = 0 });
        return ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_LetElse, .data = { .LetElse = ((batt_m_ast_LetElseStmt){ .pos = (let_tok.pos), .pattern = pat, .value = val, .has_arms = false, .else_block = batt_m_parser_fn_dummy_block(arena, (lb.pos)), .else_arms = empty_a }) } });
    }
    batt_m_parser_Parser_skip_optional_newline(arena, self);
    if (batt_m_parser_Parser_is_match_arm_start(arena, self)) {
        batt_m_ast_MatchArm first = batt_m_parser_Parser_parse_match_arm(arena, self);
        int64_t cap = INT64_C(8);
        batt_mut_slice_m_ast_MatchArm arms = _batt_new_slice_fill_m_ast_MatchArm(arena, first, cap, __FILE__, __LINE__);
        int64_t count = INT64_C(1);
        while ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Newline)) {
            batt_m_parser_Parser_next(arena, self);
            if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_RBrace) {
                break;
            }
            batt_m_ast_MatchArm arm = batt_m_parser_Parser_parse_match_arm(arena, self);
            if (count == cap) {
                int64_t nc = batt_mul_i64(cap, INT64_C(2));
                batt_mut_slice_m_ast_MatchArm na = _batt_new_slice_fill_m_ast_MatchArm(arena, first, nc, __FILE__, __LINE__);
                int64_t i = INT64_C(0);
                while (i < count) {
                    _batt_mut_slice_set_m_ast_MatchArm(na, i, _batt_mut_slice_get_m_ast_MatchArm(arms, i, __FILE__, __LINE__), __FILE__, __LINE__);
                    i = batt_add_i64(i, INT64_C(1));
                }
                arms = na;
                cap = nc;
            }
            _batt_mut_slice_set_m_ast_MatchArm(arms, count, arm, __FILE__, __LINE__);
            count = batt_add_i64(count, INT64_C(1));
        }
        batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RBrace);
        return ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_LetElse, .data = { .LetElse = ((batt_m_ast_LetElseStmt){ .pos = (let_tok.pos), .pattern = pat, .value = val, .has_arms = true, .else_block = batt_m_parser_fn_dummy_block(arena, (lb.pos)), .else_arms = _batt_as_ro_slice_m_ast_MatchArm(_batt_mut_slice_sub_m_ast_MatchArm(arms, INT64_C(0), true, count, __FILE__, __LINE__)) }) } });
    }
    batt_m_ast_Stmt dummy_s = ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_Break, .data = { .Break = (lb.pos) } });
    int64_t cap = INT64_C(16);
    batt_mut_slice_m_ast_Stmt stmts = _batt_new_slice_fill_m_ast_Stmt(arena, dummy_s, cap, __FILE__, __LINE__);
    int64_t count = INT64_C(0);
    if ((batt_m_parser_Parser_cur(arena, self).kind) != batt_m_token_Kind_RBrace) {
        batt_m_ast_Stmt first = batt_m_parser_Parser_parse_stmt(arena, self);
        if (!((self->has_err))) {
            _batt_mut_slice_set_m_ast_Stmt(stmts, INT64_C(0), first, __FILE__, __LINE__);
            count = INT64_C(1);
            while ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Newline) {
                batt_m_parser_Parser_next(arena, self);
                if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_RBrace) {
                    break;
                }
                batt_m_ast_Stmt s = batt_m_parser_Parser_parse_stmt(arena, self);
                if (self->has_err) {
                    break;
                }
                if (count == cap) {
                    int64_t nc = batt_mul_i64(cap, INT64_C(2));
                    batt_mut_slice_m_ast_Stmt ns = _batt_new_slice_fill_m_ast_Stmt(arena, dummy_s, nc, __FILE__, __LINE__);
                    int64_t i = INT64_C(0);
                    while (i < count) {
                        _batt_mut_slice_set_m_ast_Stmt(ns, i, _batt_mut_slice_get_m_ast_Stmt(stmts, i, __FILE__, __LINE__), __FILE__, __LINE__);
                        i = batt_add_i64(i, INT64_C(1));
                    }
                    stmts = ns;
                    cap = nc;
                }
                _batt_mut_slice_set_m_ast_Stmt(stmts, count, s, __FILE__, __LINE__);
                count = batt_add_i64(count, INT64_C(1));
            }
        }
    }
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RBrace);
    batt_slice_m_ast_MatchArm empty_a = ((batt_slice_m_ast_MatchArm){ .ptr = NULL, .len = 0 });
    return ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_LetElse, .data = { .LetElse = ((batt_m_ast_LetElseStmt){ .pos = (let_tok.pos), .pattern = pat, .value = val, .has_arms = false, .else_block = _batt_new_m_ast_Block(arena, ((batt_m_ast_Block){ .pos = (lb.pos), .stmts = _batt_as_ro_slice_m_ast_Stmt(_batt_mut_slice_sub_m_ast_Stmt(stmts, INT64_C(0), true, count, __FILE__, __LINE__)) })), .else_arms = empty_a }) } });
}

static batt_m_ast_Stmt batt_m_parser_Parser_parse_let_stmt(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token let_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Let);
    if (((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Ident)) && ((batt_m_parser_Parser_peek_at(arena, self, INT64_C(1)).kind) == batt_m_token_Kind_Dot)) {
        return batt_m_parser_Parser_parse_let_else_stmt(arena, self, let_tok);
    }
    bool is_mut = false;
    if ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Mut)) {
        is_mut = true;
        batt_m_parser_Parser_next(arena, self);
    }
    batt_m_token_Token name_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
    batt_m_ast_OptTypeExpr typ = ((batt_m_ast_OptTypeExpr){ .tag = batt_m_ast_OptTypeExpr_tag_None });
    if ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Colon)) {
        batt_m_parser_Parser_next(arena, self);
        typ = ((batt_m_ast_OptTypeExpr){ .tag = batt_m_ast_OptTypeExpr_tag_Some, .data = { .Some = batt_m_parser_Parser_parse_type(arena, self) } });
    }
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Assign);
    const batt_m_ast_Expr *val = batt_m_parser_Parser_parse_expr(arena, self);
    return ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_Let, .data = { .Let = ((batt_m_ast_LetStmt){ .pos = (let_tok.pos), .is_mut = is_mut, .name = (name_tok.lit), .typ = typ, .value = val }) } });
}

static batt_m_ast_ElseBranch batt_m_parser_Parser_parse_else_branch(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_ast_ElseBranch eb = ((batt_m_ast_ElseBranch){ .tag = batt_m_ast_ElseBranch_tag_None });
    if ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Else)) {
        batt_m_parser_Parser_next(arena, self);
        if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_If) {
            if ((batt_m_parser_Parser_peek_at(arena, self, INT64_C(1)).kind) == batt_m_token_Kind_Let) {
                batt_m_ast_IfLetStmt nested_let = batt_m_parser_Parser_parse_if_let_stmt_node(arena, self);
                eb = ((batt_m_ast_ElseBranch){ .tag = batt_m_ast_ElseBranch_tag_ElseIfLet, .data = { .ElseIfLet = _batt_new_m_ast_IfLetStmt(arena, nested_let) } });
            } else {
                batt_m_ast_IfStmt nested = batt_m_parser_Parser_parse_if_stmt_node(arena, self);
                eb = ((batt_m_ast_ElseBranch){ .tag = batt_m_ast_ElseBranch_tag_ElseIf, .data = { .ElseIf = _batt_new_m_ast_IfStmt(arena, nested) } });
            }
        } else {
            const batt_m_ast_Block *else_blk = batt_m_parser_Parser_parse_block(arena, self);
            eb = ((batt_m_ast_ElseBranch){ .tag = batt_m_ast_ElseBranch_tag_ElseBlock, .data = { .ElseBlock = else_blk } });
        }
    }
    return eb;
}

static batt_m_ast_IfLetStmt batt_m_parser_Parser_parse_if_let_stmt_node(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token if_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_If);
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Let);
    batt_m_ast_MatchPattern pat = batt_m_parser_Parser_parse_match_pattern(arena, self);
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Assign);
    const batt_m_ast_Expr *val = batt_m_parser_Parser_parse_expr_no_struct_lit(arena, self);
    const batt_m_ast_Block *then_blk = batt_m_parser_Parser_parse_block(arena, self);
    batt_m_ast_ElseBranch eb = batt_m_parser_Parser_parse_else_branch(arena, self);
    return ((batt_m_ast_IfLetStmt){ .pos = (if_tok.pos), .pattern = pat, .value = val, .then_block = then_blk, .else_branch = eb });
}

static batt_m_ast_IfStmt batt_m_parser_Parser_parse_if_stmt_node(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token if_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_If);
    const batt_m_ast_Expr *cond = batt_m_parser_Parser_parse_expr_no_struct_lit(arena, self);
    const batt_m_ast_Block *then_blk = batt_m_parser_Parser_parse_block(arena, self);
    batt_m_ast_ElseBranch eb = batt_m_parser_Parser_parse_else_branch(arena, self);
    return ((batt_m_ast_IfStmt){ .pos = (if_tok.pos), .cond = cond, .then_block = then_blk, .else_branch = eb });
}

static batt_m_ast_Stmt batt_m_parser_Parser_parse_while_stmt(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token while_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_While);
    const batt_m_ast_Expr *cond = batt_m_parser_Parser_parse_expr_no_struct_lit(arena, self);
    batt_m_parser_Parser_skip_optional_newline(arena, self);
    const batt_m_ast_Block *body = batt_m_parser_Parser_parse_block(arena, self);
    return ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_While, .data = { .While = ((batt_m_ast_WhileStmt){ .pos = (while_tok.pos), .cond = cond, .body = body }) } });
}

static batt_m_ast_MatchPattern batt_m_parser_Parser_parse_match_pattern(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token first = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Dot);
    batt_m_token_Token second = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
    batt_text mod_name = BATT_TEXT("");
    batt_text type_name = (first.lit);
    batt_text item_name = (second.lit);
    if ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Dot)) {
        batt_m_parser_Parser_next(arena, self);
        batt_m_token_Token third = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
        mod_name = (first.lit);
        type_name = (second.lit);
        item_name = (third.lit);
    }
    batt_text bind_name = BATT_TEXT("");
    if ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_LParen)) {
        batt_m_parser_Parser_next(arena, self);
        batt_m_token_Token bind_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
        bind_name = (bind_tok.lit);
        batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RParen);
    }
    return ((batt_m_ast_MatchPattern){ .pos = (first.pos), .module_name = mod_name, .type_name = type_name, .item_name = item_name, .bind_name = bind_name });
}

static batt_m_ast_MatchArm batt_m_parser_Parser_parse_match_arm(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    if (((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Ident) && batt_text_eq((batt_m_parser_Parser_cur(arena, self).lit), BATT_TEXT("_"))) {
        batt_m_token_Token wt = batt_m_parser_Parser_next(arena, self);
        batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_FatArrow);
        const batt_m_ast_Block *body = batt_m_parser_Parser_parse_block(arena, self);
        batt_slice_m_ast_MatchPattern empty = ((batt_slice_m_ast_MatchPattern){ .ptr = NULL, .len = 0 });
        return ((batt_m_ast_MatchArm){ .pos = (wt.pos), .is_wildcard = true, .patterns = empty, .body = body });
    }
    batt_m_ast_MatchPattern first = batt_m_parser_Parser_parse_match_pattern(arena, self);
    int64_t cap = INT64_C(4);
    batt_mut_slice_m_ast_MatchPattern pats = _batt_new_slice_fill_m_ast_MatchPattern(arena, first, cap, __FILE__, __LINE__);
    int64_t count = INT64_C(1);
    while ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Pipe)) {
        batt_m_parser_Parser_next(arena, self);
        batt_m_parser_Parser_skip_optional_newline(arena, self);
        batt_m_ast_MatchPattern p = batt_m_parser_Parser_parse_match_pattern(arena, self);
        if (count == cap) {
            int64_t nc = batt_mul_i64(cap, INT64_C(2));
            batt_mut_slice_m_ast_MatchPattern np = _batt_new_slice_fill_m_ast_MatchPattern(arena, first, nc, __FILE__, __LINE__);
            int64_t i = INT64_C(0);
            while (i < count) {
                _batt_mut_slice_set_m_ast_MatchPattern(np, i, _batt_mut_slice_get_m_ast_MatchPattern(pats, i, __FILE__, __LINE__), __FILE__, __LINE__);
                i = batt_add_i64(i, INT64_C(1));
            }
            pats = np;
            cap = nc;
        }
        _batt_mut_slice_set_m_ast_MatchPattern(pats, count, p, __FILE__, __LINE__);
        count = batt_add_i64(count, INT64_C(1));
    }
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_FatArrow);
    const batt_m_ast_Block *body = batt_m_parser_Parser_parse_block(arena, self);
    return ((batt_m_ast_MatchArm){ .pos = (first.pos), .is_wildcard = false, .patterns = _batt_as_ro_slice_m_ast_MatchPattern(_batt_mut_slice_sub_m_ast_MatchPattern(pats, INT64_C(0), true, count, __FILE__, __LINE__)), .body = body });
}

static batt_m_ast_Stmt batt_m_parser_Parser_parse_match_stmt(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token match_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Match);
    const batt_m_ast_Expr *target = batt_m_parser_Parser_parse_expr_no_struct_lit(arena, self);
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_LBrace);
    batt_m_parser_Parser_skip_optional_newline(arena, self);
    batt_m_ast_MatchArm first = batt_m_parser_Parser_parse_match_arm(arena, self);
    int64_t cap = INT64_C(8);
    batt_mut_slice_m_ast_MatchArm arms = _batt_new_slice_fill_m_ast_MatchArm(arena, first, cap, __FILE__, __LINE__);
    int64_t count = INT64_C(1);
    while ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Newline)) {
        batt_m_parser_Parser_next(arena, self);
        if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_RBrace) {
            break;
        }
        batt_m_ast_MatchArm arm = batt_m_parser_Parser_parse_match_arm(arena, self);
        if (count == cap) {
            int64_t nc = batt_mul_i64(cap, INT64_C(2));
            batt_mut_slice_m_ast_MatchArm na = _batt_new_slice_fill_m_ast_MatchArm(arena, first, nc, __FILE__, __LINE__);
            int64_t i = INT64_C(0);
            while (i < count) {
                _batt_mut_slice_set_m_ast_MatchArm(na, i, _batt_mut_slice_get_m_ast_MatchArm(arms, i, __FILE__, __LINE__), __FILE__, __LINE__);
                i = batt_add_i64(i, INT64_C(1));
            }
            arms = na;
            cap = nc;
        }
        _batt_mut_slice_set_m_ast_MatchArm(arms, count, arm, __FILE__, __LINE__);
        count = batt_add_i64(count, INT64_C(1));
    }
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RBrace);
    return ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_Match, .data = { .Match = ((batt_m_ast_MatchStmt){ .pos = (match_tok.pos), .target = target, .arms = _batt_as_ro_slice_m_ast_MatchArm(_batt_mut_slice_sub_m_ast_MatchArm(arms, INT64_C(0), true, count, __FILE__, __LINE__)) }) } });
}

static batt_m_ast_Stmt batt_m_parser_Parser_parse_stmt(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token tok = batt_m_parser_Parser_cur(arena, self);
    if ((tok.kind) == batt_m_token_Kind_Let) {
        return batt_m_parser_Parser_parse_let_stmt(arena, self);
    }
    if ((tok.kind) == batt_m_token_Kind_If) {
        if ((batt_m_parser_Parser_peek_at(arena, self, INT64_C(1)).kind) == batt_m_token_Kind_Let) {
            return ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_IfLet, .data = { .IfLet = batt_m_parser_Parser_parse_if_let_stmt_node(arena, self) } });
        }
        return ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_If, .data = { .If = batt_m_parser_Parser_parse_if_stmt_node(arena, self) } });
    }
    if ((tok.kind) == batt_m_token_Kind_While) {
        return batt_m_parser_Parser_parse_while_stmt(arena, self);
    }
    if ((tok.kind) == batt_m_token_Kind_Match) {
        return batt_m_parser_Parser_parse_match_stmt(arena, self);
    }
    if ((tok.kind) == batt_m_token_Kind_Arena) {
        batt_m_parser_Parser_next(arena, self);
        const batt_m_ast_Block *body = batt_m_parser_Parser_parse_block(arena, self);
        return ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_Arena, .data = { .Arena = ((batt_m_ast_ArenaStmt){ .pos = (tok.pos), .body = body }) } });
    }
    if ((tok.kind) == batt_m_token_Kind_Star) {
        batt_m_parser_Parser_next(arena, self);
        const batt_m_ast_Expr *target = batt_m_parser_Parser_parse_unary(arena, self);
        batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Assign);
        const batt_m_ast_Expr *val = batt_m_parser_Parser_parse_expr(arena, self);
        return ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_Assign, .data = { .Assign = ((batt_m_ast_AssignStmt){ .pos = (tok.pos), .target = ((batt_m_ast_AssignTarget){ .tag = batt_m_ast_AssignTarget_tag_Deref, .data = { .Deref = target } }), .value = val }) } });
    }
    if ((tok.kind) == batt_m_token_Kind_Break) {
        batt_m_parser_Parser_next(arena, self);
        return ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_Break, .data = { .Break = (tok.pos) } });
    }
    if ((tok.kind) == batt_m_token_Kind_Continue) {
        batt_m_parser_Parser_next(arena, self);
        return ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_Continue, .data = { .Continue = (tok.pos) } });
    }
    if ((tok.kind) == batt_m_token_Kind_Return) {
        batt_m_parser_Parser_next(arena, self);
        if (((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Newline) || ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_RBrace)) {
            return ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_Return, .data = { .Return = ((batt_m_ast_ReturnStmt){ .pos = (tok.pos), .value = ((batt_m_ast_OptExpr){ .tag = batt_m_ast_OptExpr_tag_None }) }) } });
        }
        const batt_m_ast_Expr *val = batt_m_parser_Parser_parse_expr(arena, self);
        return ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_Return, .data = { .Return = ((batt_m_ast_ReturnStmt){ .pos = (tok.pos), .value = ((batt_m_ast_OptExpr){ .tag = batt_m_ast_OptExpr_tag_Some, .data = { .Some = val } }) }) } });
    }
    if (((tok.kind) == batt_m_token_Kind_Ident) || ((tok.kind) == batt_m_token_Kind_Self)) {
        if (batt_m_parser_Parser_is_ptr_field_assign_target(arena, self)) {
            batt_m_token_Token ptr_tok = batt_m_parser_Parser_next(arena, self);
            batt_m_parser_Parser_next(arena, self);
            batt_m_token_Token field_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
            batt_m_ast_OptExpr idx_opt = ((batt_m_ast_OptExpr){ .tag = batt_m_ast_OptExpr_tag_None });
            if ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_LBrack)) {
                batt_m_parser_Parser_next(arena, self);
                const batt_m_ast_Expr *idx_expr = batt_m_parser_Parser_parse_expr(arena, self);
                batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RBrack);
                idx_opt = ((batt_m_ast_OptExpr){ .tag = batt_m_ast_OptExpr_tag_Some, .data = { .Some = idx_expr } });
            }
            batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Assign);
            const batt_m_ast_Expr *val = batt_m_parser_Parser_parse_expr(arena, self);
            return ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_Assign, .data = { .Assign = ((batt_m_ast_AssignStmt){ .pos = (tok.pos), .target = ((batt_m_ast_AssignTarget){ .tag = batt_m_ast_AssignTarget_tag_PtrField, .data = { .PtrField = ((batt_m_ast_PtrFieldTarget){ .ptr_name = (ptr_tok.lit), .field_name = (field_tok.lit), .index = idx_opt }) } }), .value = val }) } });
        }
        if (((tok.kind) == batt_m_token_Kind_Ident) && batt_m_parser_Parser_is_index_assign_target(arena, self)) {
            batt_m_token_Token id_tok = batt_m_parser_Parser_next(arena, self);
            batt_m_parser_Parser_next(arena, self);
            const batt_m_ast_Expr *idx_expr = batt_m_parser_Parser_parse_expr(arena, self);
            batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RBrack);
            batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Assign);
            const batt_m_ast_Expr *val = batt_m_parser_Parser_parse_expr(arena, self);
            return ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_Assign, .data = { .Assign = ((batt_m_ast_AssignStmt){ .pos = (tok.pos), .target = ((batt_m_ast_AssignTarget){ .tag = batt_m_ast_AssignTarget_tag_Index, .data = { .Index = ((batt_m_ast_IndexTarget){ .name = (id_tok.lit), .index = idx_expr }) } }), .value = val }) } });
        }
        if (((tok.kind) == batt_m_token_Kind_Ident) && batt_m_parser_Parser_is_assign_target(arena, self)) {
            batt_m_token_Token id_tok = batt_m_parser_Parser_next(arena, self);
            int64_t cap = INT64_C(4);
            batt_mut_slice_text parts = _batt_new_slice_fill_text(arena, BATT_TEXT(""), cap, __FILE__, __LINE__);
            _batt_mut_slice_set_text(parts, INT64_C(0), (id_tok.lit), __FILE__, __LINE__);
            int64_t count = INT64_C(1);
            while ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Dot) {
                batt_m_parser_Parser_next(arena, self);
                batt_m_token_Token field_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
                if (count == cap) {
                    int64_t nc = batt_mul_i64(cap, INT64_C(2));
                    batt_mut_slice_text np = _batt_new_slice_fill_text(arena, BATT_TEXT(""), nc, __FILE__, __LINE__);
                    int64_t i = INT64_C(0);
                    while (i < count) {
                        _batt_mut_slice_set_text(np, i, _batt_mut_slice_get_text(parts, i, __FILE__, __LINE__), __FILE__, __LINE__);
                        i = batt_add_i64(i, INT64_C(1));
                    }
                    parts = np;
                    cap = nc;
                }
                _batt_mut_slice_set_text(parts, count, (field_tok.lit), __FILE__, __LINE__);
                count = batt_add_i64(count, INT64_C(1));
            }
            batt_m_parser_Parser_next(arena, self);
            const batt_m_ast_Expr *val = batt_m_parser_Parser_parse_expr(arena, self);
            return ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_Assign, .data = { .Assign = ((batt_m_ast_AssignStmt){ .pos = (tok.pos), .target = ((batt_m_ast_AssignTarget){ .tag = batt_m_ast_AssignTarget_tag_Var, .data = { .Var = _batt_as_ro_slice_text(_batt_mut_slice_sub_text(parts, INT64_C(0), true, count, __FILE__, __LINE__)) } }), .value = val }) } });
        }
    }
    const batt_m_ast_Expr *expr = batt_m_parser_Parser_parse_primary_expr(arena, self);
    return ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_Call, .data = { .Call = ((batt_m_ast_CallStmt){ .pos = (tok.pos), .expr = expr }) } });
}

static batt_m_manifest_ResolveResult batt_m_manifest_parse_manifest(batt_arena *arena, batt_text filename, batt_text content) {
    (void)arena;
    batt_m_toml_ParseResult _batt_m_10 = batt_m_toml_parse(arena, filename, content);
    switch (_batt_m_10.tag) {
    case batt_m_toml_ParseResult_tag_Ok: break;
    case batt_m_toml_ParseResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_10.data.Err;
        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = d } });
        break;
    }
    }
    batt_m_toml_Document doc = _batt_m_10.data.Ok;
    batt_text name = BATT_TEXT("");
    batt_text version = BATT_TEXT("");
    batt_text bp = BATT_TEXT("");
    batt_slice_text impl_files = ((batt_slice_text){ .ptr = NULL, .len = 0 });
    batt_slice_text mock_files = ((batt_slice_text){ .ptr = NULL, .len = 0 });
    batt_m_manifest_BuildConfig build = batt_m_manifest_fn_empty_build_config(arena);
    batt_m_manifest_OsBuildEntry dummy_os = ((batt_m_manifest_OsBuildEntry){ .os_name = BATT_TEXT(""), .config = batt_m_manifest_fn_empty_build_config(arena) });
    int64_t os_cap = INT64_C(4);
    batt_mut_slice_m_manifest_OsBuildEntry os_entries = _batt_new_slice_fill_m_manifest_OsBuildEntry(arena, dummy_os, os_cap, __FILE__, __LINE__);
    int64_t os_cnt = INT64_C(0);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((doc.entries)).len)) {
        batt_m_toml_Entry e = _batt_slice_get_m_toml_Entry((doc.entries), i, __FILE__, __LINE__);
        if (batt_text_len((e.section)) == INT64_C(0)) {
            if (batt_text_eq((e.key), BATT_TEXT("name"))) {
                {
                    batt_m_toml_Value _batt_m_11 = (e.value);
                    switch (_batt_m_11.tag) {
                    case batt_m_toml_Value_tag_Str: {
                        batt_text s = _batt_m_11.data.Str;
                        name = s;
                        break;
                    }
                    case batt_m_toml_Value_tag_StrList: {
                        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), BATT_TEXT("name: expected string")) } });
                        break;
                    }
                    }
                }
            } else if (batt_text_eq((e.key), BATT_TEXT("version"))) {
                {
                    batt_m_toml_Value _batt_m_12 = (e.value);
                    switch (_batt_m_12.tag) {
                    case batt_m_toml_Value_tag_Str: {
                        batt_text s = _batt_m_12.data.Str;
                        version = s;
                        break;
                    }
                    case batt_m_toml_Value_tag_StrList: {
                        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), BATT_TEXT("version: expected string")) } });
                        break;
                    }
                    }
                }
            } else if (batt_text_eq((e.key), BATT_TEXT("bp"))) {
                {
                    batt_m_toml_Value _batt_m_13 = (e.value);
                    switch (_batt_m_13.tag) {
                    case batt_m_toml_Value_tag_Str: {
                        batt_text s = _batt_m_13.data.Str;
                        bp = s;
                        break;
                    }
                    case batt_m_toml_Value_tag_StrList: {
                        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), BATT_TEXT("bp: expected string")) } });
                        break;
                    }
                    }
                }
            } else if (batt_text_eq((e.key), BATT_TEXT("impl"))) {
                {
                    batt_m_toml_Value _batt_m_14 = (e.value);
                    switch (_batt_m_14.tag) {
                    case batt_m_toml_Value_tag_StrList: {
                        batt_slice_text arr = _batt_m_14.data.StrList;
                        impl_files = arr;
                        break;
                    }
                    case batt_m_toml_Value_tag_Str: {
                        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), BATT_TEXT("impl: expected string array")) } });
                        break;
                    }
                    }
                }
            } else if (batt_text_eq((e.key), BATT_TEXT("mock"))) {
                {
                    batt_m_toml_Value _batt_m_15 = (e.value);
                    switch (_batt_m_15.tag) {
                    case batt_m_toml_Value_tag_StrList: {
                        batt_slice_text arr = _batt_m_15.data.StrList;
                        mock_files = arr;
                        break;
                    }
                    case batt_m_toml_Value_tag_Str: {
                        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), BATT_TEXT("mock: expected string array")) } });
                        break;
                    }
                    }
                }
            } else {
                return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unknown key '"), (e.key), BATT_TEXT("'") }, 3)) } });
            }
        } else if (batt_text_eq((e.section), BATT_TEXT("build"))) {
            batt_m_diag_Diag err = batt_m_manifest_BuildConfig_apply_key(arena, &(build), filename, (e.line), (e.key), (e.value));
            if (batt_text_len((err.message)) > INT64_C(0)) {
                return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = err } });
            }
        } else if (batt_text_starts_with((e.section), BATT_TEXT("build."))) {
            batt_text os_key = batt_text_sub((e.section), INT64_C(6), false, INT64_C(0));
            int64_t found = batt_neg_i64(INT64_C(1));
            int64_t j = INT64_C(0);
            while (j < os_cnt) {
                if (batt_text_eq((_batt_mut_slice_get_m_manifest_OsBuildEntry(os_entries, j, __FILE__, __LINE__).os_name), os_key)) {
                    found = j;
                    break;
                }
                j = batt_add_i64(j, INT64_C(1));
            }
            if (found < INT64_C(0)) {
                if (os_cnt == os_cap) {
                    int64_t nc = batt_mul_i64(os_cap, INT64_C(2));
                    batt_mut_slice_m_manifest_OsBuildEntry ne = _batt_new_slice_fill_m_manifest_OsBuildEntry(arena, dummy_os, nc, __FILE__, __LINE__);
                    int64_t k = INT64_C(0);
                    while (k < os_cnt) {
                        _batt_mut_slice_set_m_manifest_OsBuildEntry(ne, k, _batt_mut_slice_get_m_manifest_OsBuildEntry(os_entries, k, __FILE__, __LINE__), __FILE__, __LINE__);
                        k = batt_add_i64(k, INT64_C(1));
                    }
                    os_entries = ne;
                    os_cap = nc;
                }
                _batt_mut_slice_set_m_manifest_OsBuildEntry(os_entries, os_cnt, ((batt_m_manifest_OsBuildEntry){ .os_name = os_key, .config = batt_m_manifest_fn_empty_build_config(arena) }), __FILE__, __LINE__);
                found = os_cnt;
                os_cnt = batt_add_i64(os_cnt, INT64_C(1));
            }
            batt_m_manifest_BuildConfig cfg = (_batt_mut_slice_get_m_manifest_OsBuildEntry(os_entries, found, __FILE__, __LINE__).config);
            batt_m_diag_Diag err = batt_m_manifest_BuildConfig_apply_key(arena, &(cfg), filename, (e.line), (e.key), (e.value));
            if (batt_text_len((err.message)) > INT64_C(0)) {
                return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = err } });
            }
            _batt_mut_slice_set_m_manifest_OsBuildEntry(os_entries, found, ((batt_m_manifest_OsBuildEntry){ .os_name = os_key, .config = cfg }), __FILE__, __LINE__);
        } else {
            return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unknown section ["), (e.section), BATT_TEXT("]") }, 3)) } });
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    if (batt_text_len(name) == INT64_C(0)) {
        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0)), BATT_TEXT("missing required field 'name'")) } });
    }
    if (batt_text_len(version) == INT64_C(0)) {
        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0)), BATT_TEXT("missing required field 'version'")) } });
    }
    if (batt_text_len(bp) == INT64_C(0)) {
        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0)), BATT_TEXT("missing required field 'bp'")) } });
    }
    if (((int64_t)(impl_files).len) == INT64_C(0)) {
        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0)), BATT_TEXT("'impl' must contain at least one file")) } });
    }
    return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Ok, .data = { .Ok = ((batt_m_manifest_Manifest){ .dir = BATT_TEXT(""), .name = name, .version = version, .bp = bp, .impl_files = impl_files, .mock_files = mock_files, .build = build, .build_os = _batt_as_ro_slice_m_manifest_OsBuildEntry(_batt_mut_slice_sub_m_manifest_OsBuildEntry(os_entries, INT64_C(0), true, os_cnt, __FILE__, __LINE__)) }) } });
}

static batt_m_manifest_ResolveResult batt_m_manifest_resolve(batt_arena *arena, batt_Fs *fs, batt_Env *env, batt_text platform_name, batt_slice_text cli_paths) {
    (void)arena;
    batt_slice_text env_paths = ((batt_slice_text){ .ptr = NULL, .len = 0 });
    {
        batt_EnvResult _batt_m_16 = batt_Env_get(arena, env, BATT_TEXT("BATT_PLATFORM_PATH"));
        if (_batt_m_16.tag == batt_EnvResult_tag_Found) {
            batt_text v = _batt_m_16.data.Found;
            env_paths = batt_m_manifest_fn_split_byte(arena, v, ((uint8_t)58));
        }
    }
    batt_slice_text search = batt_m_manifest_fn_concat_text_slices(arena, cli_paths, env_paths);
    if (((int64_t)(search).len) == INT64_C(0)) {
        search = _batt_as_ro_slice_text(_batt_new_slice_copy_text(arena, (const batt_text[]){ BATT_TEXT(".") }, 1));
    }
    batt_m_strbuf_StrBuf tried = batt_m_strbuf_make(arena);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(search).len)) {
        batt_text dir = batt_m_strbuf_path_join(arena, _batt_slice_get_text(search, i, __FILE__, __LINE__), platform_name);
        batt_text manifest_path = batt_m_strbuf_path_join(arena, dir, BATT_TEXT("platform.toml"));
        if (i > INT64_C(0)) {
            batt_m_strbuf_StrBuf_push_text(arena, &(tried), BATT_TEXT(", "));
        }
        batt_m_strbuf_StrBuf_push_text(arena, &(tried), manifest_path);
        {
            batt_ReadResult _batt_m_17 = batt_Fs_read_file(arena, fs, manifest_path);
            switch (_batt_m_17.tag) {
            case batt_ReadResult_tag_Ok: {
                batt_text content = _batt_m_17.data.Ok;
                {
                    batt_m_manifest_ResolveResult _batt_m_18 = batt_m_manifest_parse_manifest(arena, manifest_path, content);
                    switch (_batt_m_18.tag) {
                    case batt_m_manifest_ResolveResult_tag_Err: {
                        batt_m_diag_Diag d = _batt_m_18.data.Err;
                        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = d } });
                        break;
                    }
                    case batt_m_manifest_ResolveResult_tag_Ok: {
                        batt_m_manifest_Manifest m = _batt_m_18.data.Ok;
                        if (!(batt_text_eq((m.name), platform_name))) {
                            return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, manifest_path, INT64_C(0), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("manifest name '"), (m.name), BATT_TEXT("' does not match platform '"), platform_name, BATT_TEXT("'") }, 5)) } });
                        }
                        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Ok, .data = { .Ok = ((batt_m_manifest_Manifest){ .dir = dir, .name = (m.name), .version = (m.version), .bp = (m.bp), .impl_files = (m.impl_files), .mock_files = (m.mock_files), .build = (m.build), .build_os = (m.build_os) }) } });
                        break;
                    }
                    }
                }
                break;
            }
            case batt_ReadResult_tag_NotFound: {
                break;
            }
            case batt_ReadResult_tag_IoError: {
                return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, manifest_path, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read platform.toml")) } });
                break;
            }
            }
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("platform '"), platform_name, BATT_TEXT("' not found (searched: "), batt_m_strbuf_StrBuf_to_text(arena, &(tried)), BATT_TEXT(")") }, 5)) } });
}

static batt_m_manifest_BuildConfig batt_m_manifest_effective_build(batt_arena *arena, batt_m_manifest_Manifest m, batt_text os_name) {
    (void)arena;
    batt_text os_key = os_name;
    if (batt_text_eq(os_name, BATT_TEXT("darwin"))) {
        os_key = BATT_TEXT("macos");
    }
    batt_slice_text pkg = ((m.build).pkg_config);
    batt_slice_text cflags = ((m.build).cflags);
    batt_slice_text ldflags = ((m.build).ldflags);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((m.build_os)).len)) {
        batt_m_manifest_OsBuildEntry os_entry = _batt_slice_get_m_manifest_OsBuildEntry((m.build_os), i, __FILE__, __LINE__);
        if (batt_text_eq((os_entry.os_name), os_key)) {
            pkg = batt_m_manifest_fn_concat_text_slices(arena, pkg, ((os_entry.config).pkg_config));
            cflags = batt_m_manifest_fn_concat_text_slices(arena, cflags, ((os_entry.config).cflags));
            ldflags = batt_m_manifest_fn_concat_text_slices(arena, ldflags, ((os_entry.config).ldflags));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return ((batt_m_manifest_BuildConfig){ .pkg_config = pkg, .cflags = cflags, .ldflags = ldflags });
}

static batt_m_manifest_FlagsResult batt_m_manifest_resolve_build_flags(batt_arena *arena, batt_Proc *proc, batt_m_manifest_Manifest m, batt_text os_name) {
    (void)arena;
    batt_m_manifest_BuildConfig cfg = batt_m_manifest_effective_build(arena, m, os_name);
    batt_slice_text cflags = ((batt_slice_text){ .ptr = NULL, .len = 0 });
    batt_slice_text ldflags = ((batt_slice_text){ .ptr = NULL, .len = 0 });
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((cfg.pkg_config)).len)) {
        batt_text pkg = _batt_slice_get_text((cfg.pkg_config), i, __FILE__, __LINE__);
        batt_slice_text c_argv = _batt_as_ro_slice_text(_batt_new_slice_copy_text(arena, (const batt_text[]){ BATT_TEXT("pkg-config"), BATT_TEXT("--cflags"), pkg }, 3));
        batt_ProcOutput c_out = _batt_call_Proc_exec(arena, proc, c_argv, __FILE__, __LINE__);
        if ((c_out.exit_code) != INT64_C(0)) {
            return ((batt_m_manifest_FlagsResult){ .tag = batt_m_manifest_FlagsResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("pkg-config --cflags "), pkg, BATT_TEXT(" failed: "), batt_m_strbuf_text_trim(arena, (c_out.err)) }, 4)) } });
        }
        cflags = batt_m_manifest_fn_concat_text_slices(arena, cflags, batt_m_manifest_fn_split_fields(arena, (c_out.out)));
        batt_slice_text l_argv = _batt_as_ro_slice_text(_batt_new_slice_copy_text(arena, (const batt_text[]){ BATT_TEXT("pkg-config"), BATT_TEXT("--libs"), pkg }, 3));
        batt_ProcOutput l_out = _batt_call_Proc_exec(arena, proc, l_argv, __FILE__, __LINE__);
        if ((l_out.exit_code) != INT64_C(0)) {
            return ((batt_m_manifest_FlagsResult){ .tag = batt_m_manifest_FlagsResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("pkg-config --libs "), pkg, BATT_TEXT(" failed: "), batt_m_strbuf_text_trim(arena, (l_out.err)) }, 4)) } });
        }
        ldflags = batt_m_manifest_fn_concat_text_slices(arena, ldflags, batt_m_manifest_fn_split_fields(arena, (l_out.out)));
        i = batt_add_i64(i, INT64_C(1));
    }
    cflags = batt_m_manifest_fn_concat_text_slices(arena, cflags, (cfg.cflags));
    ldflags = batt_m_manifest_fn_concat_text_slices(arena, ldflags, (cfg.ldflags));
    return ((batt_m_manifest_FlagsResult){ .tag = batt_m_manifest_FlagsResult_tag_Ok, .data = { .Ok = ((batt_m_manifest_ResolvedFlags){ .cflags = cflags, .ldflags = ldflags }) } });
}

static batt_text batt_m_manifest_bp_path(batt_arena *arena, batt_m_manifest_Manifest m) {
    (void)arena;
    return batt_m_strbuf_path_join(arena, (m.dir), (m.bp));
}

static batt_slice_text batt_m_manifest_impl_paths(batt_arena *arena, batt_m_manifest_Manifest m) {
    (void)arena;
    int64_t n = ((int64_t)((m.impl_files)).len);
    if (n == INT64_C(0)) {
        batt_slice_text empty = ((batt_slice_text){ .ptr = NULL, .len = 0 });
        return empty;
    }
    batt_mut_slice_text out = _batt_new_slice_fill_text(arena, BATT_TEXT(""), n, __FILE__, __LINE__);
    int64_t i = INT64_C(0);
    while (i < n) {
        _batt_mut_slice_set_text(out, i, batt_m_strbuf_path_join(arena, (m.dir), _batt_slice_get_text((m.impl_files), i, __FILE__, __LINE__)), __FILE__, __LINE__);
        i = batt_add_i64(i, INT64_C(1));
    }
    return _batt_as_ro_slice_text(_batt_mut_slice_sub_text(out, INT64_C(0), true, n, __FILE__, __LINE__));
}

static batt_text batt_m_manifest_modules_dir(batt_arena *arena, batt_m_manifest_Manifest m) {
    (void)arena;
    return batt_m_strbuf_path_join(arena, (m.dir), BATT_TEXT("modules"));
}

static batt_m_manifest_BuildConfig batt_m_manifest_fn_empty_build_config(batt_arena *arena) {
    (void)arena;
    batt_slice_text empty = ((batt_slice_text){ .ptr = NULL, .len = 0 });
    return ((batt_m_manifest_BuildConfig){ .pkg_config = empty, .cflags = empty, .ldflags = empty });
}

static batt_slice_text batt_m_manifest_fn_concat_text_slices(batt_arena *arena, batt_slice_text a, batt_slice_text b) {
    (void)arena;
    int64_t total = batt_add_i64(((int64_t)(a).len), ((int64_t)(b).len));
    if (total == INT64_C(0)) {
        batt_slice_text empty = ((batt_slice_text){ .ptr = NULL, .len = 0 });
        return empty;
    }
    batt_mut_slice_text out = _batt_new_slice_fill_text(arena, BATT_TEXT(""), total, __FILE__, __LINE__);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(a).len)) {
        _batt_mut_slice_set_text(out, i, _batt_slice_get_text(a, i, __FILE__, __LINE__), __FILE__, __LINE__);
        i = batt_add_i64(i, INT64_C(1));
    }
    int64_t j = INT64_C(0);
    while (j < ((int64_t)(b).len)) {
        _batt_mut_slice_set_text(out, batt_add_i64(((int64_t)(a).len), j), _batt_slice_get_text(b, j, __FILE__, __LINE__), __FILE__, __LINE__);
        j = batt_add_i64(j, INT64_C(1));
    }
    return _batt_as_ro_slice_text(_batt_mut_slice_sub_text(out, INT64_C(0), true, total, __FILE__, __LINE__));
}

static batt_slice_text batt_m_manifest_fn_split_byte(batt_arena *arena, batt_text s, uint8_t sep) {
    (void)arena;
    int64_t n = batt_text_len(s);
    if (n == INT64_C(0)) {
        batt_slice_text empty = ((batt_slice_text){ .ptr = NULL, .len = 0 });
        return empty;
    }
    int64_t cap = INT64_C(8);
    batt_mut_slice_text items = _batt_new_slice_fill_text(arena, BATT_TEXT(""), cap, __FILE__, __LINE__);
    int64_t count = INT64_C(0);
    int64_t start = INT64_C(0);
    int64_t i = INT64_C(0);
    while (i <= n) {
        if ((i == n) || (batt_text_byte(s, i) == sep)) {
            batt_text part = batt_text_sub(s, start, true, i);
            if (batt_text_len(part) > INT64_C(0)) {
                if (count == cap) {
                    int64_t nc = batt_mul_i64(cap, INT64_C(2));
                    batt_mut_slice_text ni = _batt_new_slice_fill_text(arena, BATT_TEXT(""), nc, __FILE__, __LINE__);
                    int64_t k = INT64_C(0);
                    while (k < count) {
                        _batt_mut_slice_set_text(ni, k, _batt_mut_slice_get_text(items, k, __FILE__, __LINE__), __FILE__, __LINE__);
                        k = batt_add_i64(k, INT64_C(1));
                    }
                    items = ni;
                    cap = nc;
                }
                _batt_mut_slice_set_text(items, count, part, __FILE__, __LINE__);
                count = batt_add_i64(count, INT64_C(1));
            }
            start = batt_add_i64(i, INT64_C(1));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return _batt_as_ro_slice_text(_batt_mut_slice_sub_text(items, INT64_C(0), true, count, __FILE__, __LINE__));
}

static batt_slice_text batt_m_manifest_fn_split_fields(batt_arena *arena, batt_text s) {
    (void)arena;
    int64_t n = batt_text_len(s);
    int64_t cap = INT64_C(8);
    batt_mut_slice_text items = _batt_new_slice_fill_text(arena, BATT_TEXT(""), cap, __FILE__, __LINE__);
    int64_t count = INT64_C(0);
    int64_t i = INT64_C(0);
    while (i < n) {
        while ((i < n) && (((((batt_text_byte(s, i) == ((uint8_t)32)) || (batt_text_byte(s, i) == ((uint8_t)9))) || (batt_text_byte(s, i) == ((uint8_t)13))) || (batt_text_byte(s, i) == ((uint8_t)10))))) {
            i = batt_add_i64(i, INT64_C(1));
        }
        if (i >= n) {
            break;
        }
        int64_t start = i;
        while (((((i < n) && (batt_text_byte(s, i) != ((uint8_t)32))) && (batt_text_byte(s, i) != ((uint8_t)9))) && (batt_text_byte(s, i) != ((uint8_t)13))) && (batt_text_byte(s, i) != ((uint8_t)10))) {
            i = batt_add_i64(i, INT64_C(1));
        }
        if (count == cap) {
            int64_t nc = batt_mul_i64(cap, INT64_C(2));
            batt_mut_slice_text ni = _batt_new_slice_fill_text(arena, BATT_TEXT(""), nc, __FILE__, __LINE__);
            int64_t k = INT64_C(0);
            while (k < count) {
                _batt_mut_slice_set_text(ni, k, _batt_mut_slice_get_text(items, k, __FILE__, __LINE__), __FILE__, __LINE__);
                k = batt_add_i64(k, INT64_C(1));
            }
            items = ni;
            cap = nc;
        }
        _batt_mut_slice_set_text(items, count, batt_text_sub(s, start, true, i), __FILE__, __LINE__);
        count = batt_add_i64(count, INT64_C(1));
    }
    return _batt_as_ro_slice_text(_batt_mut_slice_sub_text(items, INT64_C(0), true, count, __FILE__, __LINE__));
}

static batt_m_diag_Diag batt_m_manifest_BuildConfig_apply_key(batt_arena *arena, batt_m_manifest_BuildConfig *self, batt_text filename, int64_t line, batt_text key, batt_m_toml_Value val) {
    (void)arena;
    (void)self;
    {
        batt_m_toml_Value _batt_m_19 = val;
        switch (_batt_m_19.tag) {
        case batt_m_toml_Value_tag_Str: {
            return batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, line, INT64_C(0)), batt_text_join(arena, (const batt_text[]){ key, BATT_TEXT(": expected string array") }, 2));
            break;
        }
        case batt_m_toml_Value_tag_StrList: {
            batt_slice_text arr = _batt_m_19.data.StrList;
            if (batt_text_eq(key, BATT_TEXT("pkg_config"))) {
                self->pkg_config = arr;
                return batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), BATT_TEXT(""));
            }
            if (batt_text_eq(key, BATT_TEXT("cflags"))) {
                self->cflags = arr;
                return batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), BATT_TEXT(""));
            }
            if (batt_text_eq(key, BATT_TEXT("ldflags"))) {
                self->ldflags = arr;
                return batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), BATT_TEXT(""));
            }
            return batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, line, INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unknown key '"), key, BATT_TEXT("'") }, 3));
            break;
        }
        }
    }
}

static batt_m_loader_LoadResult batt_m_loader_load(batt_arena *arena, batt_Fs *fs, batt_m_ast_SourceFile main_sf, batt_text main_dir, batt_text platform_modules_dir) {
    (void)arena;
    batt_m_loader_LoaderState *st = _batt_new_m_loader_LoaderState(arena, batt_m_loader_fn_make_loader(arena, (main_sf.platform_name), platform_modules_dir));
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((main_sf.uses)).len)) {
        batt_m_ast_UseDecl u = _batt_slice_get_m_ast_UseDecl((main_sf.uses), i, __FILE__, __LINE__);
        batt_m_loader_fn_load_one(arena, fs, st, (u.name), main_dir, (u.pos));
        if (st->has_err) {
            return ((batt_m_loader_LoadResult){ .tag = batt_m_loader_LoadResult_tag_Err, .data = { .Err = (st->err) } });
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return ((batt_m_loader_LoadResult){ .tag = batt_m_loader_LoadResult_tag_Ok, .data = { .Ok = _batt_as_ro_slice_m_loader_Module(_batt_mut_slice_sub_m_loader_Module((st->order), INT64_C(0), true, (st->order_cnt), __FILE__, __LINE__)) } });
}

static batt_m_loader_Module batt_m_loader_fn_dummy_module(batt_arena *arena) {
    (void)arena;
    batt_m_diag_Pos zpos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0));
    batt_slice_m_ast_UseDecl empty_u = ((batt_slice_m_ast_UseDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_RefinedTypeDecl empty_t = ((batt_slice_m_ast_RefinedTypeDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_StructDecl empty_s = ((batt_slice_m_ast_StructDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_EnumDecl empty_e = ((batt_slice_m_ast_EnumDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_FuncSigDecl empty_f = ((batt_slice_m_ast_FuncSigDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_SourceFile empty_sf = ((batt_slice_m_ast_SourceFile){ .ptr = NULL, .len = 0 });
    return ((batt_m_loader_Module){ .name = BATT_TEXT(""), .header = ((batt_m_ast_HeaderFile){ .filename = BATT_TEXT(""), .platform_pos = zpos, .platform_name = BATT_TEXT(""), .uses = empty_u, .types = empty_t, .structs = empty_s, .enums = empty_e, .func_sigs = empty_f }), .files = empty_sf });
}

static batt_m_loader_LoaderState batt_m_loader_fn_make_loader(batt_arena *arena, batt_text platform_name, batt_text platform_modules_dir) {
    (void)arena;
    return ((batt_m_loader_LoaderState){ .platform_name = platform_name, .platform_modules_dir = platform_modules_dir, .visiting = _batt_new_slice_fill_text(arena, BATT_TEXT(""), INT64_C(16), __FILE__, __LINE__), .visiting_cnt = INT64_C(0), .visited = _batt_new_slice_fill_text(arena, BATT_TEXT(""), INT64_C(32), __FILE__, __LINE__), .visited_cnt = INT64_C(0), .order = _batt_new_slice_fill_m_loader_Module(arena, batt_m_loader_fn_dummy_module(arena), INT64_C(32), __FILE__, __LINE__), .order_cnt = INT64_C(0), .has_err = false, .err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), BATT_TEXT("")) });
}

static bool batt_m_loader_fn_contains_name(batt_arena *arena, batt_slice_text arr, int64_t cnt, batt_text name) {
    (void)arena;
    int64_t i = INT64_C(0);
    while (i < cnt) {
        if (batt_text_eq(_batt_slice_get_text(arr, i, __FILE__, __LINE__), name)) {
            return true;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return false;
}

static void batt_m_loader_LoaderState_push_visiting(batt_arena *arena, batt_m_loader_LoaderState *self, batt_text name) {
    (void)arena;
    (void)self;
    if ((self->visiting_cnt) == ((int64_t)((self->visiting)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->visiting)).len), INT64_C(2));
        batt_mut_slice_text next = _batt_new_slice_fill_text(arena, BATT_TEXT(""), nc, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < (self->visiting_cnt)) {
            _batt_mut_slice_set_text(next, i, _batt_mut_slice_get_text((self->visiting), i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        self->visiting = next;
    }
    _batt_mut_slice_set_text(self->visiting, (self->visiting_cnt), name, __FILE__, __LINE__);
    self->visiting_cnt = batt_add_i64((self->visiting_cnt), INT64_C(1));
}

static void batt_m_loader_LoaderState_pop_visiting(batt_arena *arena, batt_m_loader_LoaderState *self) {
    (void)arena;
    (void)self;
    if ((self->visiting_cnt) > INT64_C(0)) {
        self->visiting_cnt = batt_sub_i64((self->visiting_cnt), INT64_C(1));
    }
}

static void batt_m_loader_LoaderState_push_visited(batt_arena *arena, batt_m_loader_LoaderState *self, batt_text name) {
    (void)arena;
    (void)self;
    if ((self->visited_cnt) == ((int64_t)((self->visited)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->visited)).len), INT64_C(2));
        batt_mut_slice_text next = _batt_new_slice_fill_text(arena, BATT_TEXT(""), nc, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < (self->visited_cnt)) {
            _batt_mut_slice_set_text(next, i, _batt_mut_slice_get_text((self->visited), i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        self->visited = next;
    }
    _batt_mut_slice_set_text(self->visited, (self->visited_cnt), name, __FILE__, __LINE__);
    self->visited_cnt = batt_add_i64((self->visited_cnt), INT64_C(1));
}

static void batt_m_loader_LoaderState_push_order(batt_arena *arena, batt_m_loader_LoaderState *self, batt_m_loader_Module m) {
    (void)arena;
    (void)self;
    if ((self->order_cnt) == ((int64_t)((self->order)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->order)).len), INT64_C(2));
        batt_mut_slice_m_loader_Module next = _batt_new_slice_fill_m_loader_Module(arena, batt_m_loader_fn_dummy_module(arena), nc, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < (self->order_cnt)) {
            _batt_mut_slice_set_m_loader_Module(next, i, _batt_mut_slice_get_m_loader_Module((self->order), i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        self->order = next;
    }
    _batt_mut_slice_set_m_loader_Module(self->order, (self->order_cnt), m, __FILE__, __LINE__);
    self->order_cnt = batt_add_i64((self->order_cnt), INT64_C(1));
}

static void batt_m_loader_LoaderState_fail(batt_arena *arena, batt_m_loader_LoaderState *self, batt_m_diag_Pos pos, batt_text msg) {
    (void)arena;
    (void)self;
    if (!((self->has_err))) {
        self->has_err = true;
        self->err = batt_m_diag_make(arena, pos, msg);
    }
}

static batt_text batt_m_loader_fn_find_header(batt_arena *arena, batt_Fs *fs, batt_text name, batt_text from_dir, batt_text platform_modules_dir) {
    (void)arena;
    batt_text bh_name = batt_text_join(arena, (const batt_text[]){ name, BATT_TEXT(".bh") }, 2);
    batt_text local_path = batt_m_strbuf_path_join(arena, from_dir, bh_name);
    {
        batt_PathKind _batt_m_20 = batt_Fs_stat(arena, fs, local_path);
        if (_batt_m_20 == batt_PathKind_File) {
            return local_path;
        }
    }
    if (batt_text_len(platform_modules_dir) > INT64_C(0)) {
        batt_text plat_path = batt_m_strbuf_path_join(arena, platform_modules_dir, bh_name);
        {
            batt_PathKind _batt_m_21 = batt_Fs_stat(arena, fs, plat_path);
            if (_batt_m_21 == batt_PathKind_File) {
                return plat_path;
            }
        }
    }
    return BATT_TEXT("");
}

static void batt_m_loader_fn_load_one(batt_arena *arena, batt_Fs *fs, batt_m_loader_LoaderState *st, batt_text name, batt_text from_dir, batt_m_diag_Pos ref_pos) {
    (void)arena;
    if (st->has_err) {
        return;
    }
    if (batt_m_loader_fn_contains_name(arena, _batt_as_ro_slice_text(_batt_mut_slice_sub_text((st->visiting), INT64_C(0), true, (st->visiting_cnt), __FILE__, __LINE__)), (st->visiting_cnt), name)) {
        batt_m_loader_LoaderState_fail(arena, st, ref_pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cyclic module dependency involving '"), name, BATT_TEXT("'") }, 3));
        return;
    }
    if (batt_m_loader_fn_contains_name(arena, _batt_as_ro_slice_text(_batt_mut_slice_sub_text((st->visited), INT64_C(0), true, (st->visited_cnt), __FILE__, __LINE__)), (st->visited_cnt), name)) {
        return;
    }
    batt_text bh_path = batt_m_loader_fn_find_header(arena, fs, name, from_dir, (st->platform_modules_dir));
    if (batt_text_len(bh_path) == INT64_C(0)) {
        batt_m_loader_LoaderState_fail(arena, st, ref_pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), name, BATT_TEXT("' not found (expected "), name, BATT_TEXT(".bh)") }, 5));
        return;
    }
    batt_ReadResult _batt_m_22 = batt_Fs_read_file(arena, fs, bh_path);
    switch (_batt_m_22.tag) {
    case batt_ReadResult_tag_Ok: break;
    default: {
        batt_m_loader_LoaderState_fail(arena, st, ref_pos, BATT_TEXT("failed to read module header"));
        return;
        break;
    }
    }
    batt_text bh_src = _batt_m_22.data.Ok;
    batt_m_parser_ParseHeaderResult _batt_m_23 = batt_m_parser_parse_header(arena, bh_path, bh_src);
    switch (_batt_m_23.tag) {
    case batt_m_parser_ParseHeaderResult_tag_Ok: break;
    case batt_m_parser_ParseHeaderResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_23.data.Err;
        batt_m_loader_LoaderState_fail(arena, st, (d.pos), (d.message));
        return;
        break;
    }
    }
    batt_m_ast_HeaderFile hf = _batt_m_23.data.Ok;
    if ((batt_text_len((hf.platform_name)) > INT64_C(0)) && (!(batt_text_eq((hf.platform_name), (st->platform_name))))) {
        batt_m_loader_LoaderState_fail(arena, st, (hf.platform_pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), name, BATT_TEXT("' declares platform '"), (hf.platform_name), BATT_TEXT("', expected '"), (st->platform_name), BATT_TEXT("'") }, 7));
        return;
    }
    batt_text bh_dir = batt_m_strbuf_path_dir(arena, bh_path);
    batt_text impl_path = batt_m_strbuf_path_join(arena, bh_dir, batt_text_join(arena, (const batt_text[]){ name, BATT_TEXT(".bt") }, 2));
    batt_m_diag_Pos zpos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0));
    batt_slice_m_ast_UseDecl empty_u = ((batt_slice_m_ast_UseDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_RefinedTypeDecl empty_t = ((batt_slice_m_ast_RefinedTypeDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_StructDecl empty_s = ((batt_slice_m_ast_StructDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_EnumDecl empty_e = ((batt_slice_m_ast_EnumDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_FuncDecl empty_fn = ((batt_slice_m_ast_FuncDecl){ .ptr = NULL, .len = 0 });
    batt_m_ast_SourceFile dummy_sf = ((batt_m_ast_SourceFile){ .filename = BATT_TEXT(""), .platform_pos = zpos, .platform_name = BATT_TEXT(""), .uses = empty_u, .types = empty_t, .structs = empty_s, .enums = empty_e, .funcs = empty_fn });
    int64_t f_cap = INT64_C(8);
    batt_mut_slice_m_ast_SourceFile files = _batt_new_slice_fill_m_ast_SourceFile(arena, dummy_sf, f_cap, __FILE__, __LINE__);
    int64_t f_cnt = INT64_C(0);
    {
        batt_PathKind _batt_m_24 = batt_Fs_stat(arena, fs, impl_path);
        switch (_batt_m_24) {
        case batt_PathKind_Dir: {
            {
                batt_DirListResult _batt_m_25 = batt_Fs_list_dir(arena, fs, impl_path);
                switch (_batt_m_25.tag) {
                case batt_DirListResult_tag_Ok: {
                    batt_slice_text entries = _batt_m_25.data.Ok;
                    int64_t i = INT64_C(0);
                    while (i < ((int64_t)(entries).len)) {
                        batt_text ent_name = _batt_slice_get_text(entries, i, __FILE__, __LINE__);
                        if (batt_text_ends_with(ent_name, BATT_TEXT(".bt"))) {
                            batt_text fp = batt_m_strbuf_path_join(arena, impl_path, ent_name);
                            {
                                batt_PathKind _batt_m_26 = batt_Fs_stat(arena, fs, fp);
                                switch (_batt_m_26) {
                                case batt_PathKind_File: {
                                    batt_text src = BATT_TEXT("");
                                    {
                                        batt_ReadResult _batt_m_27 = batt_Fs_read_file(arena, fs, fp);
                                        switch (_batt_m_27.tag) {
                                        case batt_ReadResult_tag_Ok: {
                                            batt_text s = _batt_m_27.data.Ok;
                                            src = s;
                                            break;
                                        }
                                        case batt_ReadResult_tag_NotFound:
                                        case batt_ReadResult_tag_IoError: {
                                            batt_m_loader_LoaderState_fail(arena, st, batt_m_diag_make_pos(arena, fp, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read module file"));
                                            return;
                                            break;
                                        }
                                        }
                                    }
                                    {
                                        batt_m_parser_ParseSourceResult _batt_m_28 = batt_m_parser_parse_source(arena, fp, src);
                                        switch (_batt_m_28.tag) {
                                        case batt_m_parser_ParseSourceResult_tag_Err: {
                                            batt_m_diag_Diag d = _batt_m_28.data.Err;
                                            batt_m_loader_LoaderState_fail(arena, st, (d.pos), (d.message));
                                            return;
                                            break;
                                        }
                                        case batt_m_parser_ParseSourceResult_tag_Ok: {
                                            batt_m_ast_SourceFile sf = _batt_m_28.data.Ok;
                                            if ((batt_text_len((sf.platform_name)) > INT64_C(0)) && (!(batt_text_eq((sf.platform_name), (st->platform_name))))) {
                                                batt_m_loader_LoaderState_fail(arena, st, (sf.platform_pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), name, BATT_TEXT("' file declares platform '"), (sf.platform_name), BATT_TEXT("', expected '"), (st->platform_name), BATT_TEXT("'") }, 7));
                                                return;
                                            }
                                            if (f_cnt == f_cap) {
                                                int64_t nc = batt_mul_i64(f_cap, INT64_C(2));
                                                batt_mut_slice_m_ast_SourceFile nf = _batt_new_slice_fill_m_ast_SourceFile(arena, dummy_sf, nc, __FILE__, __LINE__);
                                                int64_t k = INT64_C(0);
                                                while (k < f_cnt) {
                                                    _batt_mut_slice_set_m_ast_SourceFile(nf, k, _batt_mut_slice_get_m_ast_SourceFile(files, k, __FILE__, __LINE__), __FILE__, __LINE__);
                                                    k = batt_add_i64(k, INT64_C(1));
                                                }
                                                files = nf;
                                                f_cap = nc;
                                            }
                                            _batt_mut_slice_set_m_ast_SourceFile(files, f_cnt, sf, __FILE__, __LINE__);
                                            f_cnt = batt_add_i64(f_cnt, INT64_C(1));
                                            break;
                                        }
                                        }
                                    }
                                    break;
                                }
                                case batt_PathKind_Missing:
                                case batt_PathKind_Dir:
                                case batt_PathKind_Other: {
                                    break;
                                }
                                }
                            }
                        }
                        i = batt_add_i64(i, INT64_C(1));
                    }
                    if ((f_cnt == INT64_C(0)) && (((int64_t)((hf.func_sigs)).len) > INT64_C(0))) {
                        batt_m_loader_LoaderState_fail(arena, st, ref_pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module directory "), impl_path, BATT_TEXT(" contains no .bt files") }, 3));
                        return;
                    }
                    break;
                }
                case batt_DirListResult_tag_NotFound:
                case batt_DirListResult_tag_IoError: {
                    batt_m_loader_LoaderState_fail(arena, st, ref_pos, BATT_TEXT("failed to list module directory"));
                    return;
                    break;
                }
                }
            }
            break;
        }
        case batt_PathKind_File: {
            batt_text src = BATT_TEXT("");
            {
                batt_ReadResult _batt_m_29 = batt_Fs_read_file(arena, fs, impl_path);
                switch (_batt_m_29.tag) {
                case batt_ReadResult_tag_Ok: {
                    batt_text s = _batt_m_29.data.Ok;
                    src = s;
                    break;
                }
                case batt_ReadResult_tag_NotFound:
                case batt_ReadResult_tag_IoError: {
                    batt_m_loader_LoaderState_fail(arena, st, batt_m_diag_make_pos(arena, impl_path, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read module file"));
                    return;
                    break;
                }
                }
            }
            {
                batt_m_parser_ParseSourceResult _batt_m_30 = batt_m_parser_parse_source(arena, impl_path, src);
                switch (_batt_m_30.tag) {
                case batt_m_parser_ParseSourceResult_tag_Err: {
                    batt_m_diag_Diag d = _batt_m_30.data.Err;
                    batt_m_loader_LoaderState_fail(arena, st, (d.pos), (d.message));
                    return;
                    break;
                }
                case batt_m_parser_ParseSourceResult_tag_Ok: {
                    batt_m_ast_SourceFile sf = _batt_m_30.data.Ok;
                    if ((batt_text_len((sf.platform_name)) > INT64_C(0)) && (!(batt_text_eq((sf.platform_name), (st->platform_name))))) {
                        batt_m_loader_LoaderState_fail(arena, st, (sf.platform_pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), name, BATT_TEXT("' file declares platform '"), (sf.platform_name), BATT_TEXT("', expected '"), (st->platform_name), BATT_TEXT("'") }, 7));
                        return;
                    }
                    _batt_mut_slice_set_m_ast_SourceFile(files, INT64_C(0), sf, __FILE__, __LINE__);
                    f_cnt = INT64_C(1);
                    break;
                }
                }
            }
            break;
        }
        case batt_PathKind_Missing: {
            if (((int64_t)((hf.func_sigs)).len) > INT64_C(0)) {
                batt_m_loader_LoaderState_fail(arena, st, ref_pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("missing implementation for module '"), name, BATT_TEXT("' (expected "), impl_path, BATT_TEXT(")") }, 5));
                return;
            }
            break;
        }
        case batt_PathKind_Other: {
            if (((int64_t)((hf.func_sigs)).len) > INT64_C(0)) {
                batt_m_loader_LoaderState_fail(arena, st, ref_pos, BATT_TEXT("invalid module implementation path"));
                return;
            }
            break;
        }
        }
    }
    batt_m_loader_LoaderState_push_visiting(arena, st, name);
    int64_t ui = INT64_C(0);
    while (ui < ((int64_t)((hf.uses)).len)) {
        batt_m_ast_UseDecl u = _batt_slice_get_m_ast_UseDecl((hf.uses), ui, __FILE__, __LINE__);
        batt_m_loader_fn_load_one(arena, fs, st, (u.name), bh_dir, (u.pos));
        if (st->has_err) {
            return;
        }
        ui = batt_add_i64(ui, INT64_C(1));
    }
    int64_t fi = INT64_C(0);
    while (fi < f_cnt) {
        batt_m_ast_SourceFile sf = _batt_mut_slice_get_m_ast_SourceFile(files, fi, __FILE__, __LINE__);
        int64_t su = INT64_C(0);
        while (su < ((int64_t)((sf.uses)).len)) {
            batt_m_ast_UseDecl u = _batt_slice_get_m_ast_UseDecl((sf.uses), su, __FILE__, __LINE__);
            batt_m_loader_fn_load_one(arena, fs, st, (u.name), bh_dir, (u.pos));
            if (st->has_err) {
                return;
            }
            su = batt_add_i64(su, INT64_C(1));
        }
        fi = batt_add_i64(fi, INT64_C(1));
    }
    batt_m_loader_LoaderState_pop_visiting(arena, st);
    batt_m_loader_LoaderState_push_visited(arena, st, name);
    batt_m_loader_LoaderState_push_order(arena, st, ((batt_m_loader_Module){ .name = name, .header = hf, .files = _batt_as_ro_slice_m_ast_SourceFile(_batt_mut_slice_sub_m_ast_SourceFile(files, INT64_C(0), true, f_cnt, __FILE__, __LINE__)) }));
}

static batt_m_checker_CheckResult batt_m_checker_check_program(batt_arena *arena, batt_m_ast_PlatformFile pf, batt_slice_m_loader_Module mods, batt_m_ast_SourceFile sf) {
    (void)arena;
    batt_m_checker_Checker *c = batt_m_checker_fn_make_checker(arena);
    batt_m_checker_Checker_check_platform(arena, c, pf);
    if (c->has_err) {
        return ((batt_m_checker_CheckResult){ .tag = batt_m_checker_CheckResult_tag_Err, .data = { .Err = (c->err) } });
    }
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(mods).len)) {
        batt_m_checker_Checker_check_module(arena, c, _batt_slice_get_m_loader_Module(mods, i, __FILE__, __LINE__));
        if (c->has_err) {
            return ((batt_m_checker_CheckResult){ .tag = batt_m_checker_CheckResult_tag_Err, .data = { .Err = (c->err) } });
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    batt_m_checker_Checker_check_source(arena, c, sf);
    if (c->has_err) {
        return ((batt_m_checker_CheckResult){ .tag = batt_m_checker_CheckResult_tag_Err, .data = { .Err = (c->err) } });
    }
    return ((batt_m_checker_CheckResult){ .tag = batt_m_checker_CheckResult_tag_Ok, .data = { .Ok = ((batt_m_checker_CheckedProgram){ .platform_file = pf, .source_file = sf, .types = _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((c->types), INT64_C(0), true, (c->type_cnt), __FILE__, __LINE__)), .platform_type_ids = _batt_as_ro_slice_i64(_batt_mut_slice_sub_i64((c->platform_type_ids), INT64_C(0), true, (c->platform_type_cnt), __FILE__, __LINE__)), .main_type_ids = _batt_as_ro_slice_i64(_batt_mut_slice_sub_i64((c->main_type_ids), INT64_C(0), true, (c->main_type_cnt), __FILE__, __LINE__)), .modules = _batt_as_ro_slice_m_checker_ModuleInfo(_batt_mut_slice_sub_m_checker_ModuleInfo((c->modules), INT64_C(0), true, (c->mod_cnt), __FILE__, __LINE__)), .entries = _batt_as_ro_slice_m_checker_EntryInfo(_batt_mut_slice_sub_m_checker_EntryInfo((c->entries), INT64_C(0), true, (c->entry_cnt), __FILE__, __LINE__)), .funcs = _batt_as_ro_slice_m_checker_FuncInfo(_batt_mut_slice_sub_m_checker_FuncInfo((c->funcs), INT64_C(0), true, (c->func_cnt), __FILE__, __LINE__)), .main_func_ids = _batt_as_ro_slice_i64(_batt_mut_slice_sub_i64((c->main_func_ids), INT64_C(0), true, (c->main_func_cnt), __FILE__, __LINE__)) }) } });
}

static int64_t batt_m_checker_fn_parse_i64_lit(batt_arena *arena, batt_text s) {
    (void)arena;
    int64_t acc = INT64_C(0);
    int64_t i = INT64_C(0);
    while (i < batt_text_len(s)) {
        int64_t d = batt_sub_i64(batt_u8_to_i64(batt_text_byte(s, i)), INT64_C(48));
        acc = batt_add_i64(batt_mul_i64(acc, INT64_C(10)), d);
        i = batt_add_i64(i, INT64_C(1));
    }
    return acc;
}

static bool batt_m_checker_fn_is_valid_i64_decimal(batt_arena *arena, batt_text s) {
    (void)arena;
    if ((batt_text_len(s) == INT64_C(0)) || (batt_text_len(s) > INT64_C(19))) {
        return false;
    }
    if (batt_text_len(s) == INT64_C(19)) {
        batt_text max_s = BATT_TEXT("9223372036854775807");
        int64_t i = INT64_C(0);
        while (i < INT64_C(19)) {
            int64_t a = batt_u8_to_i64(batt_text_byte(s, i));
            int64_t b = batt_u8_to_i64(batt_text_byte(max_s, i));
            if (a < b) {
                return true;
            }
            if (a > b) {
                return false;
            }
            i = batt_add_i64(i, INT64_C(1));
        }
    }
    return true;
}

static bool batt_m_checker_fn_is_valid_i32_decimal(batt_arena *arena, batt_text s) {
    (void)arena;
    if ((batt_text_len(s) == INT64_C(0)) || (batt_text_len(s) > INT64_C(10))) {
        return false;
    }
    if (batt_text_len(s) == INT64_C(10)) {
        batt_text max_s = BATT_TEXT("2147483647");
        int64_t i = INT64_C(0);
        while (i < INT64_C(10)) {
            int64_t a = batt_u8_to_i64(batt_text_byte(s, i));
            int64_t b = batt_u8_to_i64(batt_text_byte(max_s, i));
            if (a < b) {
                return true;
            }
            if (a > b) {
                return false;
            }
            i = batt_add_i64(i, INT64_C(1));
        }
    }
    return true;
}

static int64_t batt_m_checker_Checker_declare_type(batt_arena *arena, batt_m_checker_Checker *self, batt_m_diag_Pos pos, batt_text name, batt_m_checker_TypeKind kind, bool is_platform, bool is_mod_pub) {
    (void)arena;
    (void)self;
    if (batt_text_eq(name, BATT_TEXT("_"))) {
        batt_m_checker_Checker_fail(arena, self, pos, BATT_TEXT("type name cannot be '_'"));
        return batt_neg_i64(INT64_C(1));
    }
    if (batt_m_checker_Checker_find_builtin_type(arena, self, name) >= INT64_C(0)) {
        batt_m_checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot redeclare built-in type '"), name, BATT_TEXT("'") }, 3));
        return batt_neg_i64(INT64_C(1));
    }
    batt_m_checker_NamedType nt_empty = batt_m_checker_fn_dummy_named_type(arena);
    if ((self->cur_mod_idx) >= INT64_C(0)) {
        batt_m_checker_ModuleInfo mi = _batt_mut_slice_get_m_checker_ModuleInfo((self->modules), (self->cur_mod_idx), __FILE__, __LINE__);
        if (batt_m_checker_Checker_find_type_in_list(arena, self, (mi.all_type_ids), name) >= INT64_C(0)) {
            batt_m_checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate type declaration '"), name, BATT_TEXT("' in module '"), (mi.name), BATT_TEXT("'") }, 5));
            return batt_neg_i64(INT64_C(1));
        }
        int64_t tid = batt_m_checker_Checker_add_type(arena, self, ((batt_m_checker_NamedType){ .id = batt_neg_i64(INT64_C(1)), .name = name, .module_name = (mi.name), .cname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_m_"), (mi.name), BATT_TEXT("_"), name }, 4), .slice_key = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("m_"), (mi.name), BATT_TEXT("_"), name }, 4), .kind = kind, .base_id = batt_neg_i64(INT64_C(1)), .has_refined_decl = false, .refined_decl = (nt_empty.refined_decl), .fields = (nt_empty.fields), .enum_values = (nt_empty.enum_values), .variants = (nt_empty.variants), .ops = (nt_empty.ops) }));
        batt_slice_i64 next_all = batt_m_checker_fn_append_i64(arena, (mi.all_type_ids), tid);
        batt_slice_i64 next_pub = (mi.pub_type_ids);
        if (is_mod_pub) {
            next_pub = batt_m_checker_fn_append_i64(arena, (mi.pub_type_ids), tid);
        }
        _batt_mut_slice_set_m_checker_ModuleInfo(self->modules, (self->cur_mod_idx), ((batt_m_checker_ModuleInfo){ .name = (mi.name), .mod_ast = (mi.mod_ast), .pub_type_ids = next_pub, .all_type_ids = next_all, .pub_func_ids = (mi.pub_func_ids), .all_func_ids = (mi.all_func_ids) }), __FILE__, __LINE__);
        return tid;
    }
    if ((batt_m_checker_Checker_find_platform_type(arena, self, name) >= INT64_C(0)) || (batt_m_checker_Checker_find_main_type(arena, self, name) >= INT64_C(0))) {
        batt_m_checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate type declaration '"), name, BATT_TEXT("'") }, 3));
        return batt_neg_i64(INT64_C(1));
    }
    int64_t tid = batt_m_checker_Checker_add_type(arena, self, ((batt_m_checker_NamedType){ .id = batt_neg_i64(INT64_C(1)), .name = name, .module_name = BATT_TEXT(""), .cname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), name }, 2), .slice_key = name, .kind = kind, .base_id = batt_neg_i64(INT64_C(1)), .has_refined_decl = false, .refined_decl = (nt_empty.refined_decl), .fields = (nt_empty.fields), .enum_values = (nt_empty.enum_values), .variants = (nt_empty.variants), .ops = (nt_empty.ops) }));
    if (is_platform) {
        batt_m_checker_Checker_add_platform_type_id(arena, self, tid);
    } else {
        batt_m_checker_Checker_add_main_type_id(arena, self, tid);
    }
    return tid;
}

static int64_t batt_m_checker_Checker_register_enum_header(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_EnumDecl d, bool is_platform, bool is_mod_pub) {
    (void)arena;
    (void)self;
    bool has_int_val = false;
    bool has_payload = false;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((d.items)).len)) {
        batt_m_ast_Enumerator it = _batt_slice_get_m_ast_Enumerator((d.items), i, __FILE__, __LINE__);
        if (batt_text_len((it.value)) > INT64_C(0)) {
            has_int_val = true;
        }
        {
            batt_m_ast_OptTypeExpr _batt_m_31 = (it.payload);
            switch (_batt_m_31.tag) {
            case batt_m_ast_OptTypeExpr_tag_Some: {
                has_payload = true;
                break;
            }
            case batt_m_ast_OptTypeExpr_tag_None: {
                break;
            }
            }
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    if (has_int_val && has_payload) {
        batt_m_checker_Checker_fail(arena, self, (d.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("enum '"), (d.name), BATT_TEXT("' cannot mix integer values and tagged payloads") }, 3));
        return batt_neg_i64(INT64_C(1));
    }
    batt_m_checker_TypeKind kind = batt_m_checker_TypeKind_TaggedEnum;
    if (has_int_val) {
        kind = batt_m_checker_TypeKind_IntEnum;
    }
    return batt_m_checker_Checker_declare_type(arena, self, (d.pos), (d.name), kind, is_platform, is_mod_pub);
}

static batt_m_checker_Type batt_m_checker_Checker_resolve_type(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_TypeExpr te) {
    (void)arena;
    (void)self;
    int64_t tid = batt_m_checker_Checker_lookup_type(arena, self, (te.pos), (te.module_name), (te.name));
    if ((self->has_err) || (tid < INT64_C(0))) {
        return batt_m_checker_fn_void_type(arena);
    }
    int64_t u = batt_m_checker_fn_underlying_id(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), tid);
    if ((te.is_slice) && ((_batt_mut_slice_get_m_checker_NamedType((self->types), u, __FILE__, __LINE__).kind) == batt_m_checker_TypeKind_Effect)) {
        batt_m_checker_Checker_fail(arena, self, (te.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot create slice of effect type '"), (te.name), BATT_TEXT("'") }, 3));
        return batt_m_checker_fn_void_type(arena);
    }
    return ((batt_m_checker_Type){ .is_ptr = (te.is_ptr), .is_slice = (te.is_slice), .is_mut = (te.is_mut), .type_id = tid });
}

static batt_m_checker_ResolvedSig batt_m_checker_Checker_resolve_signature(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_Signature sig) {
    (void)arena;
    (void)self;
    batt_mut_slice_m_checker_Type ep = _batt_new_slice_fill_m_checker_Type(arena, batt_m_checker_fn_void_type(arena), ((int64_t)((sig.effect_params)).len), __FILE__, __LINE__);
    batt_mut_slice_m_checker_Type pp = _batt_new_slice_fill_m_checker_Type(arena, batt_m_checker_fn_void_type(arena), ((int64_t)((sig.pure_params)).len), __FILE__, __LINE__);
    int64_t total_p = batt_add_i64(((int64_t)((sig.effect_params)).len), ((int64_t)((sig.pure_params)).len));
    batt_mut_slice_text seen = _batt_new_slice_fill_text(arena, BATT_TEXT(""), total_p, __FILE__, __LINE__);
    int64_t seen_cnt = INT64_C(0);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((sig.effect_params)).len)) {
        batt_m_ast_Param p = _batt_slice_get_m_ast_Param((sig.effect_params), i, __FILE__, __LINE__);
        if (!(batt_text_eq((p.name), BATT_TEXT("_")))) {
            int64_t k = INT64_C(0);
            while (k < seen_cnt) {
                if (batt_text_eq(_batt_mut_slice_get_text(seen, k, __FILE__, __LINE__), (p.name))) {
                    batt_m_checker_Checker_fail(arena, self, (p.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate parameter '"), (p.name), BATT_TEXT("'") }, 3));
                    return batt_m_checker_fn_dummy_sig(arena);
                }
                k = batt_add_i64(k, INT64_C(1));
            }
            _batt_mut_slice_set_text(seen, seen_cnt, (p.name), __FILE__, __LINE__);
            seen_cnt = batt_add_i64(seen_cnt, INT64_C(1));
        }
        batt_m_checker_Type t = batt_m_checker_Checker_resolve_type(arena, self, (p.typ));
        if (self->has_err) {
            return batt_m_checker_fn_dummy_sig(arena);
        }
        if (!(batt_m_checker_fn_type_is_effect(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), t))) {
            batt_m_checker_Checker_fail(arena, self, (p.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("only effect types are allowed before ';' ("), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), t), BATT_TEXT(" is not an effect type)") }, 3));
            return batt_m_checker_fn_dummy_sig(arena);
        }
        _batt_mut_slice_set_m_checker_Type(ep, i, t, __FILE__, __LINE__);
        i = batt_add_i64(i, INT64_C(1));
    }
    int64_t j = INT64_C(0);
    while (j < ((int64_t)((sig.pure_params)).len)) {
        batt_m_ast_Param p = _batt_slice_get_m_ast_Param((sig.pure_params), j, __FILE__, __LINE__);
        if (!(batt_text_eq((p.name), BATT_TEXT("_")))) {
            int64_t k = INT64_C(0);
            while (k < seen_cnt) {
                if (batt_text_eq(_batt_mut_slice_get_text(seen, k, __FILE__, __LINE__), (p.name))) {
                    batt_m_checker_Checker_fail(arena, self, (p.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate parameter '"), (p.name), BATT_TEXT("'") }, 3));
                    return batt_m_checker_fn_dummy_sig(arena);
                }
                k = batt_add_i64(k, INT64_C(1));
            }
            _batt_mut_slice_set_text(seen, seen_cnt, (p.name), __FILE__, __LINE__);
            seen_cnt = batt_add_i64(seen_cnt, INT64_C(1));
        }
        batt_m_checker_Type t = batt_m_checker_Checker_resolve_type(arena, self, (p.typ));
        if (self->has_err) {
            return batt_m_checker_fn_dummy_sig(arena);
        }
        if (batt_m_checker_fn_type_is_effect(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), t)) {
            batt_m_checker_Checker_fail(arena, self, (p.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("effect type "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), t), BATT_TEXT(" must be declared before ';'") }, 3));
            return batt_m_checker_fn_dummy_sig(arena);
        }
        _batt_mut_slice_set_m_checker_Type(pp, j, t, __FILE__, __LINE__);
        j = batt_add_i64(j, INT64_C(1));
    }
    bool has_ret = false;
    batt_m_checker_Type ret_t = batt_m_checker_fn_void_type(arena);
    {
        batt_m_ast_OptTypeExpr _batt_m_32 = (sig.return_type);
        switch (_batt_m_32.tag) {
        case batt_m_ast_OptTypeExpr_tag_Some: {
            batt_m_ast_TypeExpr rt_ast = _batt_m_32.data.Some;
            ret_t = batt_m_checker_Checker_resolve_type(arena, self, rt_ast);
            if (self->has_err) {
                return batt_m_checker_fn_dummy_sig(arena);
            }
            has_ret = true;
            break;
        }
        case batt_m_ast_OptTypeExpr_tag_None: {
            break;
        }
        }
    }
    return ((batt_m_checker_ResolvedSig){ .has_semi = (sig.has_semi), .effect_params = _batt_as_ro_slice_m_checker_Type(_batt_mut_slice_sub_m_checker_Type(ep, INT64_C(0), true, ((int64_t)((sig.effect_params)).len), __FILE__, __LINE__)), .pure_params = _batt_as_ro_slice_m_checker_Type(_batt_mut_slice_sub_m_checker_Type(pp, INT64_C(0), true, ((int64_t)((sig.pure_params)).len), __FILE__, __LINE__)), .has_return = has_ret, .return_type = ret_t });
}

static void batt_m_checker_Checker_resolve_refined_bases(batt_arena *arena, batt_m_checker_Checker *self, batt_slice_m_ast_RefinedTypeDecl decls) {
    (void)arena;
    (void)self;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(decls).len)) {
        batt_m_ast_RefinedTypeDecl d = _batt_slice_get_m_ast_RefinedTypeDecl(decls, i, __FILE__, __LINE__);
        int64_t tid = batt_m_checker_Checker_find_local_declared_type(arena, self, (d.name));
        int64_t base_id = batt_m_checker_Checker_lookup_type(arena, self, (d.pos), (d.base_module), (d.base_name));
        if (self->has_err) {
            return;
        }
        int64_t u = batt_m_checker_fn_underlying_id(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), base_id);
        batt_m_checker_TypeKind uk = (_batt_mut_slice_get_m_checker_NamedType((self->types), u, __FILE__, __LINE__).kind);
        if ((uk == batt_m_checker_TypeKind_Effect) || (uk == batt_m_checker_TypeKind_Opaque)) {
            batt_m_checker_Checker_fail(arena, self, (d.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot refine opaque or effect type '"), (d.base_name), BATT_TEXT("'") }, 3));
            return;
        }
        batt_m_checker_NamedType nt = _batt_mut_slice_get_m_checker_NamedType((self->types), tid, __FILE__, __LINE__);
        _batt_mut_slice_set_m_checker_NamedType(self->types, tid, ((batt_m_checker_NamedType){ .id = (nt.id), .name = (nt.name), .module_name = (nt.module_name), .cname = (nt.cname), .slice_key = (nt.slice_key), .kind = (nt.kind), .base_id = base_id, .has_refined_decl = true, .refined_decl = d, .fields = (nt.fields), .enum_values = (nt.enum_values), .variants = (nt.variants), .ops = (nt.ops) }), __FILE__, __LINE__);
        i = batt_add_i64(i, INT64_C(1));
    }
}

static void batt_m_checker_Checker_resolve_struct_fields(batt_arena *arena, batt_m_checker_Checker *self, batt_slice_m_ast_StructDecl decls) {
    (void)arena;
    (void)self;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(decls).len)) {
        batt_m_ast_StructDecl d = _batt_slice_get_m_ast_StructDecl(decls, i, __FILE__, __LINE__);
        int64_t tid = batt_m_checker_Checker_find_local_declared_type(arena, self, (d.name));
        batt_m_checker_FieldInfo dummy_f = ((batt_m_checker_FieldInfo){ .name = BATT_TEXT(""), .typ = batt_m_checker_fn_void_type(arena) });
        batt_mut_slice_m_checker_FieldInfo flist = _batt_new_slice_fill_m_checker_FieldInfo(arena, dummy_f, ((int64_t)((d.fields)).len), __FILE__, __LINE__);
        int64_t j = INT64_C(0);
        while (j < ((int64_t)((d.fields)).len)) {
            batt_m_ast_FieldDecl f = _batt_slice_get_m_ast_FieldDecl((d.fields), j, __FILE__, __LINE__);
            if (batt_text_eq((f.name), BATT_TEXT("_"))) {
                batt_m_checker_Checker_fail(arena, self, (f.pos), BATT_TEXT("field name cannot be '_'"));
                return;
            }
            int64_t k = INT64_C(0);
            while (k < j) {
                if (batt_text_eq((_batt_mut_slice_get_m_checker_FieldInfo(flist, k, __FILE__, __LINE__).name), (f.name))) {
                    batt_m_checker_Checker_fail(arena, self, (f.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate field '"), (f.name), BATT_TEXT("' in struct '"), (d.name), BATT_TEXT("'") }, 5));
                    return;
                }
                k = batt_add_i64(k, INT64_C(1));
            }
            batt_m_checker_Type ft = batt_m_checker_Checker_resolve_type(arena, self, (f.typ));
            if (self->has_err) {
                return;
            }
            if (batt_m_checker_fn_type_is_effect(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ft)) {
                batt_m_checker_Checker_fail(arena, self, (f.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("struct field '"), (f.name), BATT_TEXT("' cannot have effect type") }, 3));
                return;
            }
            _batt_mut_slice_set_m_checker_FieldInfo(flist, j, ((batt_m_checker_FieldInfo){ .name = (f.name), .typ = ft }), __FILE__, __LINE__);
            j = batt_add_i64(j, INT64_C(1));
        }
        batt_m_checker_NamedType nt = _batt_mut_slice_get_m_checker_NamedType((self->types), tid, __FILE__, __LINE__);
        _batt_mut_slice_set_m_checker_NamedType(self->types, tid, ((batt_m_checker_NamedType){ .id = (nt.id), .name = (nt.name), .module_name = (nt.module_name), .cname = (nt.cname), .slice_key = (nt.slice_key), .kind = (nt.kind), .base_id = (nt.base_id), .has_refined_decl = (nt.has_refined_decl), .refined_decl = (nt.refined_decl), .fields = _batt_as_ro_slice_m_checker_FieldInfo(_batt_mut_slice_sub_m_checker_FieldInfo(flist, INT64_C(0), true, ((int64_t)((d.fields)).len), __FILE__, __LINE__)), .enum_values = (nt.enum_values), .variants = (nt.variants), .ops = (nt.ops) }), __FILE__, __LINE__);
        i = batt_add_i64(i, INT64_C(1));
    }
}

static void batt_m_checker_Checker_resolve_enum_bodies(batt_arena *arena, batt_m_checker_Checker *self, batt_slice_m_ast_EnumDecl decls) {
    (void)arena;
    (void)self;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(decls).len)) {
        batt_m_ast_EnumDecl d = _batt_slice_get_m_ast_EnumDecl(decls, i, __FILE__, __LINE__);
        int64_t tid = batt_m_checker_Checker_find_local_declared_type(arena, self, (d.name));
        batt_m_checker_NamedType nt = _batt_mut_slice_get_m_checker_NamedType((self->types), tid, __FILE__, __LINE__);
        if ((nt.kind) == batt_m_checker_TypeKind_IntEnum) {
            batt_m_checker_EnumValueInfo dummy_ev = ((batt_m_checker_EnumValueInfo){ .name = BATT_TEXT(""), .value = INT64_C(0) });
            batt_mut_slice_m_checker_EnumValueInfo evs = _batt_new_slice_fill_m_checker_EnumValueInfo(arena, dummy_ev, ((int64_t)((d.items)).len), __FILE__, __LINE__);
            int64_t j = INT64_C(0);
            while (j < ((int64_t)((d.items)).len)) {
                batt_m_ast_Enumerator it = _batt_slice_get_m_ast_Enumerator((d.items), j, __FILE__, __LINE__);
                if (batt_text_len((it.value)) == INT64_C(0)) {
                    batt_m_checker_Checker_fail(arena, self, (it.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("enumerator '"), (it.name), BATT_TEXT("' in integer enum '"), (d.name), BATT_TEXT("' requires an explicit integer value") }, 5));
                    return;
                }
                if (!(batt_m_checker_fn_is_valid_i32_decimal(arena, (it.value)))) {
                    batt_m_checker_Checker_fail(arena, self, (it.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("enum value out of int32 range: "), (it.value) }, 2));
                    return;
                }
                int64_t val = batt_m_checker_fn_parse_i64_lit(arena, (it.value));
                int64_t k = INT64_C(0);
                while (k < j) {
                    if (batt_text_eq((_batt_mut_slice_get_m_checker_EnumValueInfo(evs, k, __FILE__, __LINE__).name), (it.name))) {
                        batt_m_checker_Checker_fail(arena, self, (it.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate enumerator '"), (it.name), BATT_TEXT("' in enum '"), (d.name), BATT_TEXT("'") }, 5));
                        return;
                    }
                    if ((_batt_mut_slice_get_m_checker_EnumValueInfo(evs, k, __FILE__, __LINE__).value) == val) {
                        batt_m_checker_Checker_fail(arena, self, (it.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate enum value "), batt_i64_to_text(arena, val), BATT_TEXT(" in enum '"), (d.name), BATT_TEXT("'") }, 5));
                        return;
                    }
                    k = batt_add_i64(k, INT64_C(1));
                }
                _batt_mut_slice_set_m_checker_EnumValueInfo(evs, j, ((batt_m_checker_EnumValueInfo){ .name = (it.name), .value = val }), __FILE__, __LINE__);
                j = batt_add_i64(j, INT64_C(1));
            }
            _batt_mut_slice_set_m_checker_NamedType(self->types, tid, ((batt_m_checker_NamedType){ .id = (nt.id), .name = (nt.name), .module_name = (nt.module_name), .cname = (nt.cname), .slice_key = (nt.slice_key), .kind = (nt.kind), .base_id = (nt.base_id), .has_refined_decl = (nt.has_refined_decl), .refined_decl = (nt.refined_decl), .fields = (nt.fields), .enum_values = _batt_as_ro_slice_m_checker_EnumValueInfo(_batt_mut_slice_sub_m_checker_EnumValueInfo(evs, INT64_C(0), true, ((int64_t)((d.items)).len), __FILE__, __LINE__)), .variants = (nt.variants), .ops = (nt.ops) }), __FILE__, __LINE__);
        } else {
            batt_m_checker_VariantInfo dummy_v = ((batt_m_checker_VariantInfo){ .name = BATT_TEXT(""), .tag = INT64_C(0), .has_payload = false, .payload = batt_m_checker_fn_void_type(arena) });
            batt_mut_slice_m_checker_VariantInfo vs = _batt_new_slice_fill_m_checker_VariantInfo(arena, dummy_v, ((int64_t)((d.items)).len), __FILE__, __LINE__);
            int64_t j = INT64_C(0);
            while (j < ((int64_t)((d.items)).len)) {
                batt_m_ast_Enumerator it = _batt_slice_get_m_ast_Enumerator((d.items), j, __FILE__, __LINE__);
                int64_t k = INT64_C(0);
                while (k < j) {
                    if (batt_text_eq((_batt_mut_slice_get_m_checker_VariantInfo(vs, k, __FILE__, __LINE__).name), (it.name))) {
                        batt_m_checker_Checker_fail(arena, self, (it.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate variant '"), (it.name), BATT_TEXT("' in enum '"), (d.name), BATT_TEXT("'") }, 5));
                        return;
                    }
                    k = batt_add_i64(k, INT64_C(1));
                }
                bool has_p = false;
                batt_m_checker_Type pt = batt_m_checker_fn_void_type(arena);
                {
                    batt_m_ast_OptTypeExpr _batt_m_33 = (it.payload);
                    switch (_batt_m_33.tag) {
                    case batt_m_ast_OptTypeExpr_tag_Some: {
                        batt_m_ast_TypeExpr te = _batt_m_33.data.Some;
                        pt = batt_m_checker_Checker_resolve_type(arena, self, te);
                        if (self->has_err) {
                            return;
                        }
                        if (batt_m_checker_fn_type_is_effect(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), pt)) {
                            batt_m_checker_Checker_fail(arena, self, (it.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("enum variant '"), (it.name), BATT_TEXT("' cannot have effect payload") }, 3));
                            return;
                        }
                        has_p = true;
                        break;
                    }
                    case batt_m_ast_OptTypeExpr_tag_None: {
                        break;
                    }
                    }
                }
                _batt_mut_slice_set_m_checker_VariantInfo(vs, j, ((batt_m_checker_VariantInfo){ .name = (it.name), .tag = j, .has_payload = has_p, .payload = pt }), __FILE__, __LINE__);
                j = batt_add_i64(j, INT64_C(1));
            }
            _batt_mut_slice_set_m_checker_NamedType(self->types, tid, ((batt_m_checker_NamedType){ .id = (nt.id), .name = (nt.name), .module_name = (nt.module_name), .cname = (nt.cname), .slice_key = (nt.slice_key), .kind = (nt.kind), .base_id = (nt.base_id), .has_refined_decl = (nt.has_refined_decl), .refined_decl = (nt.refined_decl), .fields = (nt.fields), .enum_values = (nt.enum_values), .variants = _batt_as_ro_slice_m_checker_VariantInfo(_batt_mut_slice_sub_m_checker_VariantInfo(vs, INT64_C(0), true, ((int64_t)((d.items)).len), __FILE__, __LINE__)), .ops = (nt.ops) }), __FILE__, __LINE__);
        }
        i = batt_add_i64(i, INT64_C(1));
    }
}

static void batt_m_checker_Checker_check_value_cycles_dfs(batt_arena *arena, batt_m_checker_Checker *self, int64_t tid, batt_mut_slice_i64 state) {
    (void)arena;
    (void)self;
    if (self->has_err) {
        return;
    }
    int64_t u = batt_m_checker_fn_underlying_id(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), tid);
    if (_batt_mut_slice_get_i64(state, u, __FILE__, __LINE__) == INT64_C(2)) {
        return;
    }
    if (_batt_mut_slice_get_i64(state, u, __FILE__, __LINE__) == INT64_C(1)) {
        batt_m_checker_Checker_fail(arena, self, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cyclic value type definition involving '"), (_batt_mut_slice_get_m_checker_NamedType((self->types), u, __FILE__, __LINE__).name), BATT_TEXT("' (use a pointer or slice to break the cycle)") }, 3));
        return;
    }
    _batt_mut_slice_set_i64(state, u, INT64_C(1), __FILE__, __LINE__);
    batt_m_checker_NamedType nt = _batt_mut_slice_get_m_checker_NamedType((self->types), u, __FILE__, __LINE__);
    if ((nt.kind) == batt_m_checker_TypeKind_Struct) {
        int64_t i = INT64_C(0);
        while (i < ((int64_t)((nt.fields)).len)) {
            batt_m_checker_Type ft = (_batt_slice_get_m_checker_FieldInfo((nt.fields), i, __FILE__, __LINE__).typ);
            if (((!((ft.is_ptr))) && (!((ft.is_slice)))) && ((ft.type_id) >= INT64_C(0))) {
                batt_m_checker_Checker_check_value_cycles_dfs(arena, self, (ft.type_id), state);
                if (self->has_err) {
                    return;
                }
            }
            i = batt_add_i64(i, INT64_C(1));
        }
    } else if ((nt.kind) == batt_m_checker_TypeKind_TaggedEnum) {
        int64_t i = INT64_C(0);
        while (i < ((int64_t)((nt.variants)).len)) {
            batt_m_checker_VariantInfo v = _batt_slice_get_m_checker_VariantInfo((nt.variants), i, __FILE__, __LINE__);
            if ((((v.has_payload) && (!(((v.payload).is_ptr)))) && (!(((v.payload).is_slice)))) && (((v.payload).type_id) >= INT64_C(0))) {
                batt_m_checker_Checker_check_value_cycles_dfs(arena, self, ((v.payload).type_id), state);
                if (self->has_err) {
                    return;
                }
            }
            i = batt_add_i64(i, INT64_C(1));
        }
    }
    _batt_mut_slice_set_i64(state, u, INT64_C(2), __FILE__, __LINE__);
}

static void batt_m_checker_Checker_check_value_cycles(batt_arena *arena, batt_m_checker_Checker *self, batt_slice_i64 type_ids) {
    (void)arena;
    (void)self;
    batt_mut_slice_i64 state = _batt_new_slice_fill_i64(arena, INT64_C(0), (self->type_cnt), __FILE__, __LINE__);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(type_ids).len)) {
        batt_m_checker_Checker_check_value_cycles_dfs(arena, self, _batt_slice_get_i64(type_ids, i, __FILE__, __LINE__), state);
        if (self->has_err) {
            return;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
}

static void batt_m_checker_Checker_check_refined_predicates(batt_arena *arena, batt_m_checker_Checker *self, batt_slice_m_ast_RefinedTypeDecl decls) {
    (void)arena;
    (void)self;
    batt_m_checker_Type bool_t = batt_m_checker_fn_value_type(arena, (self->bool_id));
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(decls).len)) {
        batt_m_ast_RefinedTypeDecl d = _batt_slice_get_m_ast_RefinedTypeDecl(decls, i, __FILE__, __LINE__);
        int64_t tid = batt_m_checker_Checker_find_local_declared_type(arena, self, (d.name));
        int64_t prev_vc = (self->var_cnt);
        int64_t prev_sl = (self->scope_level);
        self->var_cnt = INT64_C(0);
        self->scope_level = INT64_C(0);
        self->in_contract = true;
        self->allow_self = true;
        self->allow_result = false;
        self->self_type = batt_m_checker_fn_value_type(arena, (_batt_mut_slice_get_m_checker_NamedType((self->types), tid, __FILE__, __LINE__).base_id));
        batt_m_checker_ExprRes er = batt_m_checker_Checker_check_expr_expected(arena, self, (d.cond), true, bool_t);
        self->in_contract = false;
        self->allow_self = false;
        self->var_cnt = prev_vc;
        self->scope_level = prev_sl;
        if (self->has_err) {
            return;
        }
        if (!(batt_m_checker_fn_type_equal(arena, batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (er.typ)), bool_t))) {
            batt_m_checker_Checker_fail(arena, self, (d.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("where predicate for '"), (d.name), BATT_TEXT("' must be bool, got "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (er.typ)) }, 4));
            return;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
}

static void batt_m_checker_Checker_check_contracts_with_self(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_Signature ast_sig, batt_m_checker_ResolvedSig sig, batt_slice_m_ast_ContractClause contracts, bool has_mself, batt_m_checker_Type mself) {
    (void)arena;
    (void)self;
    if (((int64_t)(contracts).len) == INT64_C(0)) {
        return;
    }
    int64_t prev_vc = (self->var_cnt);
    int64_t prev_sl = (self->scope_level);
    bool prev_hms = (self->has_method_self);
    batt_m_checker_Type prev_ms = (self->cur_method_self);
    self->var_cnt = INT64_C(0);
    self->scope_level = INT64_C(0);
    self->has_method_self = has_mself;
    self->cur_method_self = mself;
    batt_m_checker_Checker_push_scope(arena, self);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((ast_sig.effect_params)).len)) {
        batt_m_ast_Param p = _batt_slice_get_m_ast_Param((ast_sig.effect_params), i, __FILE__, __LINE__);
        if (!(batt_text_eq((p.name), BATT_TEXT("_")))) {
            batt_m_checker_Checker_declare_var(arena, self, (p.pos), ((batt_m_checker_VarInfo){ .name = (p.name), .typ = _batt_slice_get_m_checker_Type((sig.effect_params), i, __FILE__, __LINE__), .is_mut = false, .is_param = true, .decl_depth = INT64_C(0), .val_depth = INT64_C(0), .scope_level = INT64_C(1) }));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    int64_t j = INT64_C(0);
    while (j < ((int64_t)((ast_sig.pure_params)).len)) {
        batt_m_ast_Param p = _batt_slice_get_m_ast_Param((ast_sig.pure_params), j, __FILE__, __LINE__);
        if (!(batt_text_eq((p.name), BATT_TEXT("_")))) {
            batt_m_checker_Checker_declare_var(arena, self, (p.pos), ((batt_m_checker_VarInfo){ .name = (p.name), .typ = _batt_slice_get_m_checker_Type((sig.pure_params), j, __FILE__, __LINE__), .is_mut = false, .is_param = true, .decl_depth = INT64_C(0), .val_depth = INT64_C(0), .scope_level = INT64_C(1) }));
        }
        j = batt_add_i64(j, INT64_C(1));
    }
    self->in_contract = true;
    self->allow_self = false;
    self->has_contract_ret = (sig.has_return);
    self->contract_ret = (sig.return_type);
    batt_m_checker_Type bool_t = batt_m_checker_fn_value_type(arena, (self->bool_id));
    int64_t k = INT64_C(0);
    while (k < ((int64_t)(contracts).len)) {
        batt_m_ast_ContractClause cl = _batt_slice_get_m_ast_ContractClause(contracts, k, __FILE__, __LINE__);
        self->allow_result = (cl.is_ensures);
        batt_m_checker_ExprRes er = batt_m_checker_Checker_check_expr_expected(arena, self, (cl.cond), true, bool_t);
        if (self->has_err) {
            break;
        }
        if (!(batt_m_checker_fn_type_equal(arena, batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (er.typ)), bool_t))) {
            batt_m_checker_Checker_fail(arena, self, (cl.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("contract condition must be bool, got "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (er.typ)) }, 2));
            break;
        }
        k = batt_add_i64(k, INT64_C(1));
    }
    self->in_contract = false;
    self->allow_result = false;
    self->has_contract_ret = false;
    self->has_method_self = prev_hms;
    self->cur_method_self = prev_ms;
    self->var_cnt = prev_vc;
    self->scope_level = prev_sl;
}

static void batt_m_checker_Checker_declare_operation(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_OperationDecl d) {
    (void)arena;
    (void)self;
    if (batt_text_eq((d.name), BATT_TEXT("_"))) {
        batt_m_checker_Checker_fail(arena, self, (d.pos), BATT_TEXT("operation name cannot be '_'"));
        return;
    }
    int64_t tid = batt_m_checker_Checker_find_platform_type(arena, self, (d.type_name));
    if (tid < INT64_C(0)) {
        batt_m_checker_Checker_fail(arena, self, (d.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("operation declared on undefined type '"), (d.type_name), BATT_TEXT("'") }, 3));
        return;
    }
    batt_m_checker_NamedType nt = _batt_mut_slice_get_m_checker_NamedType((self->types), tid, __FILE__, __LINE__);
    if (((nt.kind) != batt_m_checker_TypeKind_Opaque) && ((nt.kind) != batt_m_checker_TypeKind_Effect)) {
        batt_m_checker_Checker_fail(arena, self, (d.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot declare operations on type '"), (d.type_name), BATT_TEXT("'") }, 3));
        return;
    }
    if (batt_m_checker_fn_find_op(arena, nt, (d.name)) >= INT64_C(0)) {
        batt_m_checker_Checker_fail(arena, self, (d.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate operation '"), (d.name), BATT_TEXT("' on type '"), (d.type_name), BATT_TEXT("'") }, 5));
        return;
    }
    batt_m_checker_ResolvedSig sig = batt_m_checker_Checker_resolve_signature(arena, self, (d.sig));
    if (self->has_err) {
        return;
    }
    batt_m_checker_Checker_add_op(arena, self, tid, ((batt_m_checker_OpInfo){ .is_builtin = false, .needs_arena = true, .has_decl = true, .decl = d, .func_id = batt_neg_i64(INT64_C(1)), .owner_id = tid, .mutate = (d.mutate), .name = (d.name), .sig = sig }));
}

static void batt_m_checker_Checker_check_platform(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_PlatformFile pf) {
    (void)arena;
    (void)self;
    self->cur_mod_idx = batt_neg_i64(INT64_C(1));
    self->cur_allow_platform = true;
    int64_t rt_cap = INT64_C(8);
    batt_mut_slice_m_ast_RefinedTypeDecl rts = _batt_new_slice_fill_m_ast_RefinedTypeDecl(arena, batt_m_checker_fn_dummy_refined_decl(arena), rt_cap, __FILE__, __LINE__);
    int64_t rt_cnt = INT64_C(0);
    batt_m_diag_Pos zpos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0));
    batt_slice_m_ast_FieldDecl ef = ((batt_slice_m_ast_FieldDecl){ .ptr = NULL, .len = 0 });
    batt_m_ast_StructDecl dummy_st = ((batt_m_ast_StructDecl){ .pos = zpos, .name = BATT_TEXT(""), .fields = ef });
    int64_t st_cap = INT64_C(8);
    batt_mut_slice_m_ast_StructDecl sts = _batt_new_slice_fill_m_ast_StructDecl(arena, dummy_st, st_cap, __FILE__, __LINE__);
    int64_t st_cnt = INT64_C(0);
    batt_slice_m_ast_Enumerator ee = ((batt_slice_m_ast_Enumerator){ .ptr = NULL, .len = 0 });
    batt_m_ast_EnumDecl dummy_en = ((batt_m_ast_EnumDecl){ .pos = zpos, .name = BATT_TEXT(""), .items = ee });
    int64_t en_cap = INT64_C(8);
    batt_mut_slice_m_ast_EnumDecl ens = _batt_new_slice_fill_m_ast_EnumDecl(arena, dummy_en, en_cap, __FILE__, __LINE__);
    int64_t en_cnt = INT64_C(0);
    batt_slice_i64 cyc_ids = ((batt_slice_i64){ .ptr = NULL, .len = 0 });
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((pf.decls)).len)) {
        {
            batt_m_ast_PlatformDecl _batt_m_34 = _batt_slice_get_m_ast_PlatformDecl((pf.decls), i, __FILE__, __LINE__);
            switch (_batt_m_34.tag) {
            case batt_m_ast_PlatformDecl_tag_OpaqueType: {
                batt_m_ast_OpaqueTypeDecl d = _batt_m_34.data.OpaqueType;
                batt_m_checker_Checker_declare_type(arena, self, (d.pos), (d.name), batt_m_checker_TypeKind_Opaque, true, false);
                break;
            }
            case batt_m_ast_PlatformDecl_tag_Effect: {
                batt_m_ast_EffectDecl d = _batt_m_34.data.Effect;
                batt_m_checker_Checker_declare_type(arena, self, (d.pos), (d.name), batt_m_checker_TypeKind_Effect, true, false);
                break;
            }
            case batt_m_ast_PlatformDecl_tag_RefinedType: {
                batt_m_ast_RefinedTypeDecl d = _batt_m_34.data.RefinedType;
                batt_m_checker_Checker_declare_type(arena, self, (d.pos), (d.name), batt_m_checker_TypeKind_Refined, true, false);
                if (rt_cnt == rt_cap) {
                    int64_t nc = batt_mul_i64(rt_cap, INT64_C(2));
                    batt_mut_slice_m_ast_RefinedTypeDecl next = _batt_new_slice_fill_m_ast_RefinedTypeDecl(arena, batt_m_checker_fn_dummy_refined_decl(arena), nc, __FILE__, __LINE__);
                    int64_t k = INT64_C(0);
                    while (k < rt_cnt) {
                        _batt_mut_slice_set_m_ast_RefinedTypeDecl(next, k, _batt_mut_slice_get_m_ast_RefinedTypeDecl(rts, k, __FILE__, __LINE__), __FILE__, __LINE__);
                        k = batt_add_i64(k, INT64_C(1));
                    }
                    rts = next;
                    rt_cap = nc;
                }
                _batt_mut_slice_set_m_ast_RefinedTypeDecl(rts, rt_cnt, d, __FILE__, __LINE__);
                rt_cnt = batt_add_i64(rt_cnt, INT64_C(1));
                break;
            }
            case batt_m_ast_PlatformDecl_tag_Struct: {
                batt_m_ast_StructDecl d = _batt_m_34.data.Struct;
                int64_t tid = batt_m_checker_Checker_declare_type(arena, self, (d.pos), (d.name), batt_m_checker_TypeKind_Struct, true, false);
                if (tid >= INT64_C(0)) {
                    cyc_ids = batt_m_checker_fn_append_i64(arena, cyc_ids, tid);
                }
                if (st_cnt == st_cap) {
                    int64_t nc = batt_mul_i64(st_cap, INT64_C(2));
                    batt_mut_slice_m_ast_StructDecl next = _batt_new_slice_fill_m_ast_StructDecl(arena, dummy_st, nc, __FILE__, __LINE__);
                    int64_t k = INT64_C(0);
                    while (k < st_cnt) {
                        _batt_mut_slice_set_m_ast_StructDecl(next, k, _batt_mut_slice_get_m_ast_StructDecl(sts, k, __FILE__, __LINE__), __FILE__, __LINE__);
                        k = batt_add_i64(k, INT64_C(1));
                    }
                    sts = next;
                    st_cap = nc;
                }
                _batt_mut_slice_set_m_ast_StructDecl(sts, st_cnt, d, __FILE__, __LINE__);
                st_cnt = batt_add_i64(st_cnt, INT64_C(1));
                break;
            }
            case batt_m_ast_PlatformDecl_tag_Enum: {
                batt_m_ast_EnumDecl d = _batt_m_34.data.Enum;
                int64_t tid = batt_m_checker_Checker_register_enum_header(arena, self, d, true, false);
                if (tid >= INT64_C(0)) {
                    cyc_ids = batt_m_checker_fn_append_i64(arena, cyc_ids, tid);
                }
                if (en_cnt == en_cap) {
                    int64_t nc = batt_mul_i64(en_cap, INT64_C(2));
                    batt_mut_slice_m_ast_EnumDecl next = _batt_new_slice_fill_m_ast_EnumDecl(arena, dummy_en, nc, __FILE__, __LINE__);
                    int64_t k = INT64_C(0);
                    while (k < en_cnt) {
                        _batt_mut_slice_set_m_ast_EnumDecl(next, k, _batt_mut_slice_get_m_ast_EnumDecl(ens, k, __FILE__, __LINE__), __FILE__, __LINE__);
                        k = batt_add_i64(k, INT64_C(1));
                    }
                    ens = next;
                    en_cap = nc;
                }
                _batt_mut_slice_set_m_ast_EnumDecl(ens, en_cnt, d, __FILE__, __LINE__);
                en_cnt = batt_add_i64(en_cnt, INT64_C(1));
                break;
            }
            case batt_m_ast_PlatformDecl_tag_Entry:
            case batt_m_ast_PlatformDecl_tag_Operation: {
                break;
            }
            }
        }
        if (self->has_err) {
            return;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    batt_m_checker_Checker_resolve_refined_bases(arena, self, _batt_as_ro_slice_m_ast_RefinedTypeDecl(_batt_mut_slice_sub_m_ast_RefinedTypeDecl(rts, INT64_C(0), true, rt_cnt, __FILE__, __LINE__)));
    if (self->has_err) {
        return;
    }
    batt_m_checker_Checker_resolve_struct_fields(arena, self, _batt_as_ro_slice_m_ast_StructDecl(_batt_mut_slice_sub_m_ast_StructDecl(sts, INT64_C(0), true, st_cnt, __FILE__, __LINE__)));
    if (self->has_err) {
        return;
    }
    batt_m_checker_Checker_resolve_enum_bodies(arena, self, _batt_as_ro_slice_m_ast_EnumDecl(_batt_mut_slice_sub_m_ast_EnumDecl(ens, INT64_C(0), true, en_cnt, __FILE__, __LINE__)));
    if (self->has_err) {
        return;
    }
    batt_m_checker_Checker_check_value_cycles(arena, self, cyc_ids);
    if (self->has_err) {
        return;
    }
    batt_m_checker_Checker_check_refined_predicates(arena, self, _batt_as_ro_slice_m_ast_RefinedTypeDecl(_batt_mut_slice_sub_m_ast_RefinedTypeDecl(rts, INT64_C(0), true, rt_cnt, __FILE__, __LINE__)));
    if (self->has_err) {
        return;
    }
    int64_t j = INT64_C(0);
    while (j < ((int64_t)((pf.decls)).len)) {
        {
            batt_m_ast_PlatformDecl _batt_m_35 = _batt_slice_get_m_ast_PlatformDecl((pf.decls), j, __FILE__, __LINE__);
            switch (_batt_m_35.tag) {
            case batt_m_ast_PlatformDecl_tag_Entry: {
                batt_m_ast_EntryDecl d = _batt_m_35.data.Entry;
                if (batt_m_checker_Checker_find_entry(arena, self, (d.name)) >= INT64_C(0)) {
                    batt_m_checker_Checker_fail(arena, self, (d.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate entry '"), (d.name), BATT_TEXT("'") }, 3));
                    return;
                }
                batt_m_checker_ResolvedSig sig = batt_m_checker_Checker_resolve_signature(arena, self, (d.sig));
                if (self->has_err) {
                    return;
                }
                batt_m_checker_Checker_add_entry(arena, self, ((batt_m_checker_EntryInfo){ .decl = d, .sig = sig }));
                break;
            }
            case batt_m_ast_PlatformDecl_tag_Operation: {
                batt_m_ast_OperationDecl d = _batt_m_35.data.Operation;
                batt_m_checker_Checker_declare_operation(arena, self, d);
                if (self->has_err) {
                    return;
                }
                break;
            }
            case batt_m_ast_PlatformDecl_tag_OpaqueType:
            case batt_m_ast_PlatformDecl_tag_Effect:
            case batt_m_ast_PlatformDecl_tag_RefinedType:
            case batt_m_ast_PlatformDecl_tag_Struct:
            case batt_m_ast_PlatformDecl_tag_Enum: {
                break;
            }
            }
        }
        j = batt_add_i64(j, INT64_C(1));
    }
    int64_t e_i = INT64_C(0);
    while (e_i < (self->entry_cnt)) {
        batt_m_checker_EntryInfo ei = _batt_mut_slice_get_m_checker_EntryInfo((self->entries), e_i, __FILE__, __LINE__);
        batt_m_checker_Checker_check_contracts_with_self(arena, self, ((ei.decl).sig), (ei.sig), ((ei.decl).contracts), false, batt_m_checker_fn_void_type(arena));
        if (self->has_err) {
            return;
        }
        e_i = batt_add_i64(e_i, INT64_C(1));
    }
    int64_t t_i = INT64_C(0);
    while (t_i < (self->platform_type_cnt)) {
        int64_t tid = _batt_mut_slice_get_i64((self->platform_type_ids), t_i, __FILE__, __LINE__);
        batt_m_checker_NamedType nt = _batt_mut_slice_get_m_checker_NamedType((self->types), tid, __FILE__, __LINE__);
        int64_t o_i = INT64_C(0);
        while (o_i < ((int64_t)((nt.ops)).len)) {
            batt_m_checker_OpInfo op = _batt_slice_get_m_checker_OpInfo((nt.ops), o_i, __FILE__, __LINE__);
            if (op.has_decl) {
                batt_m_checker_Checker_check_contracts_with_self(arena, self, ((op.decl).sig), (op.sig), ((op.decl).contracts), false, batt_m_checker_fn_void_type(arena));
                if (self->has_err) {
                    return;
                }
            }
            o_i = batt_add_i64(o_i, INT64_C(1));
        }
        t_i = batt_add_i64(t_i, INT64_C(1));
    }
}

static void batt_m_checker_Checker_register_method_op(batt_arena *arena, batt_m_checker_Checker *self, batt_m_diag_Pos pos, int64_t recv_tid, bool recv_mutate, batt_text name, batt_m_checker_ResolvedSig sig, int64_t fid) {
    (void)arena;
    (void)self;
    if (batt_text_eq(name, BATT_TEXT("inspect"))) {
        batt_m_checker_Checker_fail(arena, self, pos, BATT_TEXT("'inspect' is a reserved built-in method and cannot be overridden"));
        return;
    }
    batt_m_checker_NamedType nt = _batt_mut_slice_get_m_checker_NamedType((self->types), recv_tid, __FILE__, __LINE__);
    if ((((nt.kind) != batt_m_checker_TypeKind_Struct) && ((nt.kind) != batt_m_checker_TypeKind_IntEnum)) && ((nt.kind) != batt_m_checker_TypeKind_TaggedEnum)) {
        batt_m_checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot define method on type '"), (nt.name), BATT_TEXT("'") }, 3));
        return;
    }
    if (((nt.kind) == batt_m_checker_TypeKind_Struct) && (batt_m_checker_fn_find_field(arena, nt, name) >= INT64_C(0))) {
        batt_m_checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("method '"), name, BATT_TEXT("' conflicts with field of struct '"), (nt.name), BATT_TEXT("'") }, 5));
        return;
    }
    if (batt_m_checker_fn_find_op(arena, nt, name) >= INT64_C(0)) {
        batt_m_checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate method '"), name, BATT_TEXT("' on type '"), (nt.name), BATT_TEXT("'") }, 5));
        return;
    }
    batt_m_checker_Checker_add_op(arena, self, recv_tid, ((batt_m_checker_OpInfo){ .is_builtin = false, .needs_arena = true, .has_decl = false, .decl = batt_m_checker_fn_dummy_op_decl(arena), .func_id = fid, .owner_id = recv_tid, .mutate = recv_mutate, .name = name, .sig = sig }));
}

static void batt_m_checker_Checker_check_module(batt_arena *arena, batt_m_checker_Checker *self, batt_m_loader_Module mod_ast) {
    (void)arena;
    (void)self;
    batt_slice_i64 ei = ((batt_slice_i64){ .ptr = NULL, .len = 0 });
    int64_t mi_idx = batt_m_checker_Checker_add_module(arena, self, ((batt_m_checker_ModuleInfo){ .name = (mod_ast.name), .mod_ast = mod_ast, .pub_type_ids = ei, .all_type_ids = ei, .pub_func_ids = ei, .all_func_ids = ei }));
    self->cur_mod_idx = mi_idx;
    self->cur_allow_platform = (batt_text_len(((mod_ast.header).platform_name)) > INT64_C(0));
    batt_m_ast_HeaderFile hf = (mod_ast.header);
    batt_m_checker_Checker_set_uses(arena, self, (hf.uses));
    if (self->has_err) {
        return;
    }
    batt_slice_i64 cyc_ids = ((batt_slice_i64){ .ptr = NULL, .len = 0 });
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((hf.types)).len)) {
        batt_m_checker_Checker_declare_type(arena, self, (_batt_slice_get_m_ast_RefinedTypeDecl((hf.types), i, __FILE__, __LINE__).pos), (_batt_slice_get_m_ast_RefinedTypeDecl((hf.types), i, __FILE__, __LINE__).name), batt_m_checker_TypeKind_Refined, false, true);
        if (self->has_err) {
            return;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    int64_t si = INT64_C(0);
    while (si < ((int64_t)((hf.structs)).len)) {
        int64_t tid = batt_m_checker_Checker_declare_type(arena, self, (_batt_slice_get_m_ast_StructDecl((hf.structs), si, __FILE__, __LINE__).pos), (_batt_slice_get_m_ast_StructDecl((hf.structs), si, __FILE__, __LINE__).name), batt_m_checker_TypeKind_Struct, false, true);
        if (self->has_err) {
            return;
        }
        cyc_ids = batt_m_checker_fn_append_i64(arena, cyc_ids, tid);
        si = batt_add_i64(si, INT64_C(1));
    }
    int64_t eni = INT64_C(0);
    while (eni < ((int64_t)((hf.enums)).len)) {
        int64_t tid = batt_m_checker_Checker_register_enum_header(arena, self, _batt_slice_get_m_ast_EnumDecl((hf.enums), eni, __FILE__, __LINE__), false, true);
        if (self->has_err) {
            return;
        }
        cyc_ids = batt_m_checker_fn_append_i64(arena, cyc_ids, tid);
        eni = batt_add_i64(eni, INT64_C(1));
    }
    int64_t fi = INT64_C(0);
    while (fi < ((int64_t)((mod_ast.files)).len)) {
        batt_m_ast_SourceFile sf = _batt_slice_get_m_ast_SourceFile((mod_ast.files), fi, __FILE__, __LINE__);
        int64_t ti = INT64_C(0);
        while (ti < ((int64_t)((sf.types)).len)) {
            batt_m_checker_Checker_declare_type(arena, self, (_batt_slice_get_m_ast_RefinedTypeDecl((sf.types), ti, __FILE__, __LINE__).pos), (_batt_slice_get_m_ast_RefinedTypeDecl((sf.types), ti, __FILE__, __LINE__).name), batt_m_checker_TypeKind_Refined, false, false);
            if (self->has_err) {
                return;
            }
            ti = batt_add_i64(ti, INT64_C(1));
        }
        int64_t s2 = INT64_C(0);
        while (s2 < ((int64_t)((sf.structs)).len)) {
            int64_t tid = batt_m_checker_Checker_declare_type(arena, self, (_batt_slice_get_m_ast_StructDecl((sf.structs), s2, __FILE__, __LINE__).pos), (_batt_slice_get_m_ast_StructDecl((sf.structs), s2, __FILE__, __LINE__).name), batt_m_checker_TypeKind_Struct, false, false);
            if (self->has_err) {
                return;
            }
            cyc_ids = batt_m_checker_fn_append_i64(arena, cyc_ids, tid);
            s2 = batt_add_i64(s2, INT64_C(1));
        }
        int64_t e2 = INT64_C(0);
        while (e2 < ((int64_t)((sf.enums)).len)) {
            int64_t tid = batt_m_checker_Checker_register_enum_header(arena, self, _batt_slice_get_m_ast_EnumDecl((sf.enums), e2, __FILE__, __LINE__), false, false);
            if (self->has_err) {
                return;
            }
            cyc_ids = batt_m_checker_fn_append_i64(arena, cyc_ids, tid);
            e2 = batt_add_i64(e2, INT64_C(1));
        }
        fi = batt_add_i64(fi, INT64_C(1));
    }
    batt_m_checker_Checker_set_uses(arena, self, (hf.uses));
    self->cur_allow_platform = (batt_text_len((hf.platform_name)) > INT64_C(0));
    batt_m_checker_Checker_resolve_refined_bases(arena, self, (hf.types));
    if (self->has_err) {
        return;
    }
    batt_m_checker_Checker_resolve_struct_fields(arena, self, (hf.structs));
    if (self->has_err) {
        return;
    }
    batt_m_checker_Checker_resolve_enum_bodies(arena, self, (hf.enums));
    if (self->has_err) {
        return;
    }
    int64_t fi2 = INT64_C(0);
    while (fi2 < ((int64_t)((mod_ast.files)).len)) {
        batt_m_ast_SourceFile sf = _batt_slice_get_m_ast_SourceFile((mod_ast.files), fi2, __FILE__, __LINE__);
        batt_m_checker_Checker_set_uses(arena, self, (sf.uses));
        if (self->has_err) {
            return;
        }
        self->cur_allow_platform = ((batt_text_len((sf.platform_name)) > INT64_C(0)) || (batt_text_len((hf.platform_name)) > INT64_C(0)));
        batt_m_checker_Checker_resolve_refined_bases(arena, self, (sf.types));
        if (self->has_err) {
            return;
        }
        batt_m_checker_Checker_resolve_struct_fields(arena, self, (sf.structs));
        if (self->has_err) {
            return;
        }
        batt_m_checker_Checker_resolve_enum_bodies(arena, self, (sf.enums));
        if (self->has_err) {
            return;
        }
        fi2 = batt_add_i64(fi2, INT64_C(1));
    }
    batt_m_checker_Checker_check_value_cycles(arena, self, cyc_ids);
    if (self->has_err) {
        return;
    }
    batt_m_checker_Checker_set_uses(arena, self, (hf.uses));
    self->cur_allow_platform = (batt_text_len((hf.platform_name)) > INT64_C(0));
    batt_m_checker_Checker_check_refined_predicates(arena, self, (hf.types));
    if (self->has_err) {
        return;
    }
    int64_t fi3 = INT64_C(0);
    while (fi3 < ((int64_t)((mod_ast.files)).len)) {
        batt_m_ast_SourceFile sf = _batt_slice_get_m_ast_SourceFile((mod_ast.files), fi3, __FILE__, __LINE__);
        batt_m_checker_Checker_set_uses(arena, self, (sf.uses));
        self->cur_allow_platform = ((batt_text_len((sf.platform_name)) > INT64_C(0)) || (batt_text_len((hf.platform_name)) > INT64_C(0)));
        batt_m_checker_Checker_check_refined_predicates(arena, self, (sf.types));
        if (self->has_err) {
            return;
        }
        fi3 = batt_add_i64(fi3, INT64_C(1));
    }
    batt_m_checker_Checker_set_uses(arena, self, (hf.uses));
    self->cur_allow_platform = (batt_text_len((hf.platform_name)) > INT64_C(0));
    int64_t hs_i = INT64_C(0);
    while (hs_i < ((int64_t)((hf.func_sigs)).len)) {
        batt_m_ast_FuncSigDecl fsd = _batt_slice_get_m_ast_FuncSigDecl((hf.func_sigs), hs_i, __FILE__, __LINE__);
        batt_m_checker_ResolvedSig sig = batt_m_checker_Checker_resolve_signature(arena, self, (fsd.sig));
        if (self->has_err) {
            return;
        }
        int64_t recv_tid = batt_neg_i64(INT64_C(1));
        batt_text cname = BATT_TEXT("");
        if (batt_text_len((fsd.recv_type)) > INT64_C(0)) {
            recv_tid = batt_m_checker_Checker_find_type_in_list(arena, self, (_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), mi_idx, __FILE__, __LINE__).pub_type_ids), (fsd.recv_type));
            if (recv_tid < INT64_C(0)) {
                batt_m_checker_Checker_fail(arena, self, (fsd.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("method receiver type '"), (fsd.recv_type), BATT_TEXT("' must be a public type of module '"), (mod_ast.name), BATT_TEXT("'") }, 5));
                return;
            }
            cname = batt_text_join(arena, (const batt_text[]){ (_batt_mut_slice_get_m_checker_NamedType((self->types), recv_tid, __FILE__, __LINE__).cname), BATT_TEXT("_"), (fsd.name) }, 3);
        } else {
            if (batt_m_checker_Checker_find_func_in_list(arena, self, (_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), mi_idx, __FILE__, __LINE__).pub_func_ids), (fsd.name)) >= INT64_C(0)) {
                batt_m_checker_Checker_fail(arena, self, (fsd.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate function '"), (fsd.name), BATT_TEXT("' in header of module '"), (mod_ast.name), BATT_TEXT("'") }, 5));
                return;
            }
            cname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_m_"), (mod_ast.name), BATT_TEXT("_"), (fsd.name) }, 4);
        }
        batt_m_checker_FuncInfo dummy_f = batt_m_checker_fn_dummy_func_info(arena);
        int64_t fid = batt_m_checker_Checker_add_func(arena, self, ((batt_m_checker_FuncInfo){ .id = batt_neg_i64(INT64_C(1)), .module_name = (mod_ast.name), .recv_type_id = recv_tid, .recv_mutate = (fsd.recv_mutate), .name = (fsd.name), .cname = cname, .decl = (dummy_f.decl), .has_header_decl = true, .header_decl = fsd, .sig = sig, .is_entry = false, .is_public = true, .entry_idx = batt_neg_i64(INT64_C(1)) }));
        if (recv_tid >= INT64_C(0)) {
            batt_m_checker_Checker_register_method_op(arena, self, (fsd.pos), recv_tid, (fsd.recv_mutate), (fsd.name), sig, fid);
            if (self->has_err) {
                return;
            }
            batt_m_checker_Type mself = ((batt_m_checker_Type){ .is_ptr = true, .is_slice = false, .is_mut = (fsd.recv_mutate), .type_id = recv_tid });
            batt_m_checker_Checker_check_contracts_with_self(arena, self, (fsd.sig), sig, (fsd.contracts), true, mself);
        } else {
            batt_m_checker_Checker_check_contracts_with_self(arena, self, (fsd.sig), sig, (fsd.contracts), false, batt_m_checker_fn_void_type(arena));
        }
        if (self->has_err) {
            return;
        }
        batt_m_checker_ModuleInfo cur_m = _batt_mut_slice_get_m_checker_ModuleInfo((self->modules), mi_idx, __FILE__, __LINE__);
        _batt_mut_slice_set_m_checker_ModuleInfo(self->modules, mi_idx, ((batt_m_checker_ModuleInfo){ .name = (cur_m.name), .mod_ast = (cur_m.mod_ast), .pub_type_ids = (cur_m.pub_type_ids), .all_type_ids = (cur_m.all_type_ids), .pub_func_ids = batt_m_checker_fn_append_i64(arena, (cur_m.pub_func_ids), fid), .all_func_ids = batt_m_checker_fn_append_i64(arena, (cur_m.all_func_ids), fid) }), __FILE__, __LINE__);
        hs_i = batt_add_i64(hs_i, INT64_C(1));
    }
    batt_mut_slice_bool pub_implemented = _batt_new_slice_fill_bool(arena, false, ((int64_t)((hf.func_sigs)).len), __FILE__, __LINE__);
    int64_t fi4 = INT64_C(0);
    while (fi4 < ((int64_t)((mod_ast.files)).len)) {
        batt_m_ast_SourceFile sf = _batt_slice_get_m_ast_SourceFile((mod_ast.files), fi4, __FILE__, __LINE__);
        batt_m_checker_Checker_set_uses(arena, self, (sf.uses));
        self->cur_allow_platform = ((batt_text_len((sf.platform_name)) > INT64_C(0)) || (batt_text_len((hf.platform_name)) > INT64_C(0)));
        int64_t fn_i = INT64_C(0);
        while (fn_i < ((int64_t)((sf.funcs)).len)) {
            batt_m_ast_FuncDecl fd = _batt_slice_get_m_ast_FuncDecl((sf.funcs), fn_i, __FILE__, __LINE__);
            batt_m_checker_ResolvedSig sig = batt_m_checker_Checker_resolve_signature(arena, self, (fd.sig));
            if (self->has_err) {
                return;
            }
            int64_t matched_pub = batt_neg_i64(INT64_C(1));
            int64_t pub_idx = INT64_C(0);
            batt_slice_i64 cur_pub_ids = (_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), mi_idx, __FILE__, __LINE__).pub_func_ids);
            while (pub_idx < ((int64_t)(cur_pub_ids).len)) {
                int64_t pfid = _batt_slice_get_i64(cur_pub_ids, pub_idx, __FILE__, __LINE__);
                batt_m_checker_FuncInfo pfi = _batt_mut_slice_get_m_checker_FuncInfo((self->funcs), pfid, __FILE__, __LINE__);
                if (batt_text_len((fd.recv_type)) > INT64_C(0)) {
                    if ((((pfi.recv_type_id) >= INT64_C(0)) && batt_text_eq((_batt_mut_slice_get_m_checker_NamedType((self->types), (pfi.recv_type_id), __FILE__, __LINE__).name), (fd.recv_type))) && batt_text_eq((pfi.name), (fd.name))) {
                        matched_pub = pub_idx;
                        break;
                    }
                } else {
                    if (((pfi.recv_type_id) < INT64_C(0)) && batt_text_eq((pfi.name), (fd.name))) {
                        matched_pub = pub_idx;
                        break;
                    }
                }
                pub_idx = batt_add_i64(pub_idx, INT64_C(1));
            }
            if (matched_pub >= INT64_C(0)) {
                int64_t pfid = _batt_slice_get_i64(cur_pub_ids, matched_pub, __FILE__, __LINE__);
                batt_m_checker_FuncInfo pfi = _batt_mut_slice_get_m_checker_FuncInfo((self->funcs), pfid, __FILE__, __LINE__);
                if (_batt_mut_slice_get_bool(pub_implemented, matched_pub, __FILE__, __LINE__)) {
                    batt_m_checker_Checker_fail(arena, self, (fd.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate implementation of '"), (fd.name), BATT_TEXT("'") }, 3));
                    return;
                }
                if (((fd.recv_mutate) != (pfi.recv_mutate)) || (!(batt_m_checker_fn_sig_equal(arena, sig, (pfi.sig))))) {
                    batt_m_checker_Checker_fail(arena, self, (fd.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("implementation of '"), (fd.name), BATT_TEXT("' does not match header signature") }, 3));
                    return;
                }
                _batt_mut_slice_set_bool(pub_implemented, matched_pub, true, __FILE__, __LINE__);
                _batt_mut_slice_set_m_checker_FuncInfo(self->funcs, pfid, ((batt_m_checker_FuncInfo){ .id = (pfi.id), .module_name = (pfi.module_name), .recv_type_id = (pfi.recv_type_id), .recv_mutate = (pfi.recv_mutate), .name = (pfi.name), .cname = (pfi.cname), .decl = fd, .has_header_decl = (pfi.has_header_decl), .header_decl = (pfi.header_decl), .sig = sig, .is_entry = false, .is_public = true, .entry_idx = batt_neg_i64(INT64_C(1)) }), __FILE__, __LINE__);
                if ((pfi.recv_type_id) >= INT64_C(0)) {
                    batt_m_checker_Type mself = ((batt_m_checker_Type){ .is_ptr = true, .is_slice = false, .is_mut = (fd.recv_mutate), .type_id = (pfi.recv_type_id) });
                    batt_m_checker_Checker_check_contracts_with_self(arena, self, (fd.sig), sig, (fd.contracts), true, mself);
                } else {
                    batt_m_checker_Checker_check_contracts_with_self(arena, self, (fd.sig), sig, (fd.contracts), false, batt_m_checker_fn_void_type(arena));
                }
                if (self->has_err) {
                    return;
                }
            } else {
                int64_t recv_tid = batt_neg_i64(INT64_C(1));
                batt_text cname = BATT_TEXT("");
                if (batt_text_len((fd.recv_type)) > INT64_C(0)) {
                    recv_tid = batt_m_checker_Checker_find_type_in_list(arena, self, (_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), mi_idx, __FILE__, __LINE__).all_type_ids), (fd.recv_type));
                    if (recv_tid < INT64_C(0)) {
                        batt_m_checker_Checker_fail(arena, self, (fd.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("method receiver type '"), (fd.recv_type), BATT_TEXT("' not defined in module '"), (mod_ast.name), BATT_TEXT("'") }, 5));
                        return;
                    }
                    cname = batt_text_join(arena, (const batt_text[]){ (_batt_mut_slice_get_m_checker_NamedType((self->types), recv_tid, __FILE__, __LINE__).cname), BATT_TEXT("_"), (fd.name) }, 3);
                } else {
                    if (batt_m_checker_Checker_find_func_in_list(arena, self, (_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), mi_idx, __FILE__, __LINE__).all_func_ids), (fd.name)) >= INT64_C(0)) {
                        batt_m_checker_Checker_fail(arena, self, (fd.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate function '"), (fd.name), BATT_TEXT("' in module '"), (mod_ast.name), BATT_TEXT("'") }, 5));
                        return;
                    }
                    cname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_m_"), (mod_ast.name), BATT_TEXT("_fn_"), (fd.name) }, 4);
                }
                batt_m_checker_FuncInfo dummy_f = batt_m_checker_fn_dummy_func_info(arena);
                int64_t fid = batt_m_checker_Checker_add_func(arena, self, ((batt_m_checker_FuncInfo){ .id = batt_neg_i64(INT64_C(1)), .module_name = (mod_ast.name), .recv_type_id = recv_tid, .recv_mutate = (fd.recv_mutate), .name = (fd.name), .cname = cname, .decl = fd, .has_header_decl = false, .header_decl = (dummy_f.header_decl), .sig = sig, .is_entry = false, .is_public = false, .entry_idx = batt_neg_i64(INT64_C(1)) }));
                if (recv_tid >= INT64_C(0)) {
                    batt_m_checker_Checker_register_method_op(arena, self, (fd.pos), recv_tid, (fd.recv_mutate), (fd.name), sig, fid);
                    if (self->has_err) {
                        return;
                    }
                    batt_m_checker_Type mself = ((batt_m_checker_Type){ .is_ptr = true, .is_slice = false, .is_mut = (fd.recv_mutate), .type_id = recv_tid });
                    batt_m_checker_Checker_check_contracts_with_self(arena, self, (fd.sig), sig, (fd.contracts), true, mself);
                } else {
                    batt_m_checker_Checker_check_contracts_with_self(arena, self, (fd.sig), sig, (fd.contracts), false, batt_m_checker_fn_void_type(arena));
                }
                if (self->has_err) {
                    return;
                }
                batt_m_checker_ModuleInfo cur_m = _batt_mut_slice_get_m_checker_ModuleInfo((self->modules), mi_idx, __FILE__, __LINE__);
                _batt_mut_slice_set_m_checker_ModuleInfo(self->modules, mi_idx, ((batt_m_checker_ModuleInfo){ .name = (cur_m.name), .mod_ast = (cur_m.mod_ast), .pub_type_ids = (cur_m.pub_type_ids), .all_type_ids = (cur_m.all_type_ids), .pub_func_ids = (cur_m.pub_func_ids), .all_func_ids = batt_m_checker_fn_append_i64(arena, (cur_m.all_func_ids), fid) }), __FILE__, __LINE__);
            }
            fn_i = batt_add_i64(fn_i, INT64_C(1));
        }
        fi4 = batt_add_i64(fi4, INT64_C(1));
    }
    int64_t pi = INT64_C(0);
    while (pi < ((int64_t)((hf.func_sigs)).len)) {
        if (!(_batt_mut_slice_get_bool(pub_implemented, pi, __FILE__, __LINE__))) {
            batt_m_ast_FuncSigDecl fsd = _batt_slice_get_m_ast_FuncSigDecl((hf.func_sigs), pi, __FILE__, __LINE__);
            batt_m_checker_Checker_fail(arena, self, (fsd.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("missing implementation for public function '"), (fsd.name), BATT_TEXT("' in module '"), (mod_ast.name), BATT_TEXT("'") }, 5));
            return;
        }
        pi = batt_add_i64(pi, INT64_C(1));
    }
    int64_t fi5 = INT64_C(0);
    while (fi5 < ((int64_t)((mod_ast.files)).len)) {
        batt_m_ast_SourceFile sf = _batt_slice_get_m_ast_SourceFile((mod_ast.files), fi5, __FILE__, __LINE__);
        batt_m_checker_Checker_set_uses(arena, self, (sf.uses));
        self->cur_allow_platform = ((batt_text_len((sf.platform_name)) > INT64_C(0)) || (batt_text_len((hf.platform_name)) > INT64_C(0)));
        batt_slice_i64 all_ids = (_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), mi_idx, __FILE__, __LINE__).all_func_ids);
        int64_t fn_i = INT64_C(0);
        while (fn_i < ((int64_t)((sf.funcs)).len)) {
            batt_m_ast_FuncDecl fd = _batt_slice_get_m_ast_FuncDecl((sf.funcs), fn_i, __FILE__, __LINE__);
            int64_t k = INT64_C(0);
            while (k < ((int64_t)(all_ids).len)) {
                int64_t fid = _batt_slice_get_i64(all_ids, k, __FILE__, __LINE__);
                batt_m_checker_FuncInfo f = _batt_mut_slice_get_m_checker_FuncInfo((self->funcs), fid, __FILE__, __LINE__);
                bool pos_match = ((((((f.decl).pos).line) == ((fd.pos).line)) && ((((f.decl).pos).col) == ((fd.pos).col))) && batt_text_eq((((f.decl).pos).file), ((fd.pos).file)));
                if (pos_match && batt_text_eq((f.name), (fd.name))) {
                    batt_m_checker_Checker_check_func_body(arena, self, fid);
                    if (self->has_err) {
                        return;
                    }
                    break;
                }
                k = batt_add_i64(k, INT64_C(1));
            }
            fn_i = batt_add_i64(fn_i, INT64_C(1));
        }
        fi5 = batt_add_i64(fi5, INT64_C(1));
    }
}

static void batt_m_checker_Checker_check_source(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_SourceFile sf) {
    (void)arena;
    (void)self;
    self->cur_mod_idx = batt_neg_i64(INT64_C(1));
    self->cur_allow_platform = true;
    batt_m_checker_Checker_set_uses(arena, self, (sf.uses));
    if (self->has_err) {
        return;
    }
    batt_slice_i64 cyc_ids = ((batt_slice_i64){ .ptr = NULL, .len = 0 });
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((sf.types)).len)) {
        batt_m_checker_Checker_declare_type(arena, self, (_batt_slice_get_m_ast_RefinedTypeDecl((sf.types), i, __FILE__, __LINE__).pos), (_batt_slice_get_m_ast_RefinedTypeDecl((sf.types), i, __FILE__, __LINE__).name), batt_m_checker_TypeKind_Refined, false, false);
        if (self->has_err) {
            return;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    int64_t si = INT64_C(0);
    while (si < ((int64_t)((sf.structs)).len)) {
        int64_t tid = batt_m_checker_Checker_declare_type(arena, self, (_batt_slice_get_m_ast_StructDecl((sf.structs), si, __FILE__, __LINE__).pos), (_batt_slice_get_m_ast_StructDecl((sf.structs), si, __FILE__, __LINE__).name), batt_m_checker_TypeKind_Struct, false, false);
        if (self->has_err) {
            return;
        }
        cyc_ids = batt_m_checker_fn_append_i64(arena, cyc_ids, tid);
        si = batt_add_i64(si, INT64_C(1));
    }
    int64_t eni = INT64_C(0);
    while (eni < ((int64_t)((sf.enums)).len)) {
        int64_t tid = batt_m_checker_Checker_register_enum_header(arena, self, _batt_slice_get_m_ast_EnumDecl((sf.enums), eni, __FILE__, __LINE__), false, false);
        if (self->has_err) {
            return;
        }
        cyc_ids = batt_m_checker_fn_append_i64(arena, cyc_ids, tid);
        eni = batt_add_i64(eni, INT64_C(1));
    }
    batt_m_checker_Checker_resolve_refined_bases(arena, self, (sf.types));
    if (self->has_err) {
        return;
    }
    batt_m_checker_Checker_resolve_struct_fields(arena, self, (sf.structs));
    if (self->has_err) {
        return;
    }
    batt_m_checker_Checker_resolve_enum_bodies(arena, self, (sf.enums));
    if (self->has_err) {
        return;
    }
    batt_m_checker_Checker_check_value_cycles(arena, self, cyc_ids);
    if (self->has_err) {
        return;
    }
    batt_m_checker_Checker_check_refined_predicates(arena, self, (sf.types));
    if (self->has_err) {
        return;
    }
    int64_t fi = INT64_C(0);
    while (fi < ((int64_t)((sf.funcs)).len)) {
        batt_m_ast_FuncDecl fd = _batt_slice_get_m_ast_FuncDecl((sf.funcs), fi, __FILE__, __LINE__);
        batt_m_checker_ResolvedSig sig = batt_m_checker_Checker_resolve_signature(arena, self, (fd.sig));
        if (self->has_err) {
            return;
        }
        int64_t recv_tid = batt_neg_i64(INT64_C(1));
        bool is_entry = false;
        int64_t entry_idx = batt_neg_i64(INT64_C(1));
        batt_text cname = BATT_TEXT("");
        if (batt_text_len((fd.recv_type)) > INT64_C(0)) {
            recv_tid = batt_m_checker_Checker_find_main_type(arena, self, (fd.recv_type));
            if (recv_tid < INT64_C(0)) {
                batt_m_checker_Checker_fail(arena, self, (fd.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("method receiver type '"), (fd.recv_type), BATT_TEXT("' must be defined in the current file") }, 3));
                return;
            }
            cname = batt_text_join(arena, (const batt_text[]){ (_batt_mut_slice_get_m_checker_NamedType((self->types), recv_tid, __FILE__, __LINE__).cname), BATT_TEXT("_"), (fd.name) }, 3);
        } else {
            if (batt_m_checker_Checker_find_func_in_list(arena, self, _batt_as_ro_slice_i64(_batt_mut_slice_sub_i64((self->main_func_ids), INT64_C(0), true, (self->main_func_cnt), __FILE__, __LINE__)), (fd.name)) >= INT64_C(0)) {
                batt_m_checker_Checker_fail(arena, self, (fd.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate function '"), (fd.name), BATT_TEXT("'") }, 3));
                return;
            }
            entry_idx = batt_m_checker_Checker_find_entry(arena, self, (fd.name));
            if (entry_idx >= INT64_C(0)) {
                is_entry = true;
                if (!(batt_m_checker_fn_sig_equal(arena, sig, (_batt_mut_slice_get_m_checker_EntryInfo((self->entries), entry_idx, __FILE__, __LINE__).sig)))) {
                    batt_m_checker_Checker_fail(arena, self, (fd.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("entry function '"), (fd.name), BATT_TEXT("' signature does not match platform declaration") }, 3));
                    return;
                }
                cname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), (fd.name) }, 2);
            } else {
                cname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_fn_"), (fd.name) }, 2);
            }
        }
        batt_m_checker_FuncInfo dummy_f = batt_m_checker_fn_dummy_func_info(arena);
        int64_t fid = batt_m_checker_Checker_add_func(arena, self, ((batt_m_checker_FuncInfo){ .id = batt_neg_i64(INT64_C(1)), .module_name = BATT_TEXT(""), .recv_type_id = recv_tid, .recv_mutate = (fd.recv_mutate), .name = (fd.name), .cname = cname, .decl = fd, .has_header_decl = false, .header_decl = (dummy_f.header_decl), .sig = sig, .is_entry = is_entry, .is_public = is_entry, .entry_idx = entry_idx }));
        batt_m_checker_Checker_add_main_func_id(arena, self, fid);
        if (recv_tid >= INT64_C(0)) {
            batt_m_checker_Checker_register_method_op(arena, self, (fd.pos), recv_tid, (fd.recv_mutate), (fd.name), sig, fid);
            if (self->has_err) {
                return;
            }
            batt_m_checker_Type mself = ((batt_m_checker_Type){ .is_ptr = true, .is_slice = false, .is_mut = (fd.recv_mutate), .type_id = recv_tid });
            batt_m_checker_Checker_check_contracts_with_self(arena, self, (fd.sig), sig, (fd.contracts), true, mself);
        } else {
            batt_m_checker_Checker_check_contracts_with_self(arena, self, (fd.sig), sig, (fd.contracts), false, batt_m_checker_fn_void_type(arena));
        }
        if (self->has_err) {
            return;
        }
        fi = batt_add_i64(fi, INT64_C(1));
    }
    int64_t ei = INT64_C(0);
    while (ei < (self->entry_cnt)) {
        batt_text ename = ((_batt_mut_slice_get_m_checker_EntryInfo((self->entries), ei, __FILE__, __LINE__).decl).name);
        if (batt_m_checker_Checker_find_func_in_list(arena, self, _batt_as_ro_slice_i64(_batt_mut_slice_sub_i64((self->main_func_ids), INT64_C(0), true, (self->main_func_cnt), __FILE__, __LINE__)), ename) < INT64_C(0)) {
            batt_m_checker_Checker_fail(arena, self, batt_m_diag_make_pos(arena, (sf.filename), INT64_C(1), INT64_C(1)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("missing implementation for platform entry '"), ename, BATT_TEXT("'") }, 3));
            return;
        }
        ei = batt_add_i64(ei, INT64_C(1));
    }
    int64_t mi = INT64_C(0);
    while (mi < (self->main_func_cnt)) {
        batt_m_checker_Checker_check_func_body(arena, self, _batt_mut_slice_get_i64((self->main_func_ids), mi, __FILE__, __LINE__));
        if (self->has_err) {
            return;
        }
        mi = batt_add_i64(mi, INT64_C(1));
    }
}

static batt_m_checker_ResolvedSig batt_m_checker_fn_dummy_sig(batt_arena *arena) {
    (void)arena;
    batt_slice_m_checker_Type empty = ((batt_slice_m_checker_Type){ .ptr = NULL, .len = 0 });
    return ((batt_m_checker_ResolvedSig){ .has_semi = false, .effect_params = empty, .pure_params = empty, .has_return = false, .return_type = batt_m_checker_fn_void_type(arena) });
}

static batt_m_ast_Signature batt_m_checker_fn_dummy_ast_sig(batt_arena *arena) {
    (void)arena;
    batt_m_diag_Pos zpos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0));
    batt_slice_m_ast_Param ep = ((batt_slice_m_ast_Param){ .ptr = NULL, .len = 0 });
    return ((batt_m_ast_Signature){ .pos = zpos, .has_semi = false, .effect_params = ep, .pure_params = ep, .return_type = ((batt_m_ast_OptTypeExpr){ .tag = batt_m_ast_OptTypeExpr_tag_None }) });
}

static batt_m_ast_OperationDecl batt_m_checker_fn_dummy_op_decl(batt_arena *arena) {
    (void)arena;
    batt_m_diag_Pos zpos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0));
    batt_slice_m_ast_ContractClause ec = ((batt_slice_m_ast_ContractClause){ .ptr = NULL, .len = 0 });
    return ((batt_m_ast_OperationDecl){ .pos = zpos, .type_name = BATT_TEXT(""), .mutate = false, .name = BATT_TEXT(""), .sig = batt_m_checker_fn_dummy_ast_sig(arena), .contracts = ec });
}

static batt_m_ast_RefinedTypeDecl batt_m_checker_fn_dummy_refined_decl(batt_arena *arena) {
    (void)arena;
    batt_m_diag_Pos zpos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0));
    return ((batt_m_ast_RefinedTypeDecl){ .pos = zpos, .name = BATT_TEXT(""), .base_module = BATT_TEXT(""), .base_name = BATT_TEXT(""), .cond = _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Bool, .data = { .Bool = ((batt_m_ast_BoolLit){ .pos = zpos, .value = false }) } })) });
}

static batt_m_checker_NamedType batt_m_checker_fn_dummy_named_type(batt_arena *arena) {
    (void)arena;
    batt_slice_m_checker_FieldInfo ef = ((batt_slice_m_checker_FieldInfo){ .ptr = NULL, .len = 0 });
    batt_slice_m_checker_EnumValueInfo ee = ((batt_slice_m_checker_EnumValueInfo){ .ptr = NULL, .len = 0 });
    batt_slice_m_checker_VariantInfo ev = ((batt_slice_m_checker_VariantInfo){ .ptr = NULL, .len = 0 });
    batt_slice_m_checker_OpInfo eo = ((batt_slice_m_checker_OpInfo){ .ptr = NULL, .len = 0 });
    return ((batt_m_checker_NamedType){ .id = batt_neg_i64(INT64_C(1)), .name = BATT_TEXT(""), .module_name = BATT_TEXT(""), .cname = BATT_TEXT(""), .slice_key = BATT_TEXT(""), .kind = batt_m_checker_TypeKind_Bool, .base_id = batt_neg_i64(INT64_C(1)), .has_refined_decl = false, .refined_decl = batt_m_checker_fn_dummy_refined_decl(arena), .fields = ef, .enum_values = ee, .variants = ev, .ops = eo });
}

static batt_m_checker_EntryInfo batt_m_checker_fn_dummy_entry_info(batt_arena *arena) {
    (void)arena;
    batt_m_diag_Pos zpos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0));
    batt_slice_m_ast_ContractClause ec = ((batt_slice_m_ast_ContractClause){ .ptr = NULL, .len = 0 });
    return ((batt_m_checker_EntryInfo){ .decl = ((batt_m_ast_EntryDecl){ .pos = zpos, .name = BATT_TEXT(""), .sig = batt_m_checker_fn_dummy_ast_sig(arena), .contracts = ec }), .sig = batt_m_checker_fn_dummy_sig(arena) });
}

static batt_m_checker_FuncInfo batt_m_checker_fn_dummy_func_info(batt_arena *arena) {
    (void)arena;
    batt_m_diag_Pos zpos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0));
    batt_slice_m_ast_ContractClause ec = ((batt_slice_m_ast_ContractClause){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_Stmt es = ((batt_slice_m_ast_Stmt){ .ptr = NULL, .len = 0 });
    batt_m_ast_FuncDecl fd = ((batt_m_ast_FuncDecl){ .pos = zpos, .recv_type = BATT_TEXT(""), .recv_mutate = false, .name = BATT_TEXT(""), .sig = batt_m_checker_fn_dummy_ast_sig(arena), .contracts = ec, .body = _batt_new_m_ast_Block(arena, ((batt_m_ast_Block){ .pos = zpos, .stmts = es })) });
    batt_m_ast_FuncSigDecl fsd = ((batt_m_ast_FuncSigDecl){ .pos = zpos, .recv_type = BATT_TEXT(""), .recv_mutate = false, .name = BATT_TEXT(""), .sig = batt_m_checker_fn_dummy_ast_sig(arena), .contracts = ec });
    return ((batt_m_checker_FuncInfo){ .id = batt_neg_i64(INT64_C(1)), .module_name = BATT_TEXT(""), .recv_type_id = batt_neg_i64(INT64_C(1)), .recv_mutate = false, .name = BATT_TEXT(""), .cname = BATT_TEXT(""), .decl = fd, .has_header_decl = false, .header_decl = fsd, .sig = batt_m_checker_fn_dummy_sig(arena), .is_entry = false, .is_public = false, .entry_idx = batt_neg_i64(INT64_C(1)) });
}

static batt_m_checker_ModuleInfo batt_m_checker_fn_dummy_module_info(batt_arena *arena) {
    (void)arena;
    batt_m_diag_Pos zpos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0));
    batt_slice_m_ast_UseDecl eu = ((batt_slice_m_ast_UseDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_RefinedTypeDecl et = ((batt_slice_m_ast_RefinedTypeDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_StructDecl es = ((batt_slice_m_ast_StructDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_EnumDecl ee = ((batt_slice_m_ast_EnumDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_FuncSigDecl ef = ((batt_slice_m_ast_FuncSigDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_SourceFile esf = ((batt_slice_m_ast_SourceFile){ .ptr = NULL, .len = 0 });
    batt_slice_i64 ei = ((batt_slice_i64){ .ptr = NULL, .len = 0 });
    return ((batt_m_checker_ModuleInfo){ .name = BATT_TEXT(""), .mod_ast = ((batt_m_loader_Module){ .name = BATT_TEXT(""), .header = ((batt_m_ast_HeaderFile){ .filename = BATT_TEXT(""), .platform_pos = zpos, .platform_name = BATT_TEXT(""), .uses = eu, .types = et, .structs = es, .enums = ee, .func_sigs = ef }), .files = esf }), .pub_type_ids = ei, .all_type_ids = ei, .pub_func_ids = ei, .all_func_ids = ei });
}

static batt_m_checker_VarInfo batt_m_checker_fn_dummy_var(batt_arena *arena) {
    (void)arena;
    return ((batt_m_checker_VarInfo){ .name = BATT_TEXT(""), .typ = batt_m_checker_fn_void_type(arena), .is_mut = false, .is_param = false, .decl_depth = INT64_C(0), .val_depth = INT64_C(0), .scope_level = INT64_C(0) });
}

static batt_m_checker_EffParamInfo batt_m_checker_fn_dummy_eff(batt_arena *arena) {
    (void)arena;
    return ((batt_m_checker_EffParamInfo){ .name = BATT_TEXT(""), .pos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), .used = false });
}

static batt_slice_i64 batt_m_checker_fn_append_i64(batt_arena *arena, batt_slice_i64 arr, int64_t v) {
    (void)arena;
    int64_t n = ((int64_t)(arr).len);
    batt_mut_slice_i64 out = _batt_new_slice_fill_i64(arena, INT64_C(0), batt_add_i64(n, INT64_C(1)), __FILE__, __LINE__);
    int64_t i = INT64_C(0);
    while (i < n) {
        _batt_mut_slice_set_i64(out, i, _batt_slice_get_i64(arr, i, __FILE__, __LINE__), __FILE__, __LINE__);
        i = batt_add_i64(i, INT64_C(1));
    }
    _batt_mut_slice_set_i64(out, n, v, __FILE__, __LINE__);
    return _batt_as_ro_slice_i64(_batt_mut_slice_sub_i64(out, INT64_C(0), true, batt_add_i64(n, INT64_C(1)), __FILE__, __LINE__));
}

static batt_slice_m_checker_OpInfo batt_m_checker_fn_append_op(batt_arena *arena, batt_slice_m_checker_OpInfo arr, batt_m_checker_OpInfo op) {
    (void)arena;
    int64_t n = ((int64_t)(arr).len);
    batt_mut_slice_m_checker_OpInfo out = _batt_new_slice_fill_m_checker_OpInfo(arena, op, batt_add_i64(n, INT64_C(1)), __FILE__, __LINE__);
    int64_t i = INT64_C(0);
    while (i < n) {
        _batt_mut_slice_set_m_checker_OpInfo(out, i, _batt_slice_get_m_checker_OpInfo(arr, i, __FILE__, __LINE__), __FILE__, __LINE__);
        i = batt_add_i64(i, INT64_C(1));
    }
    _batt_mut_slice_set_m_checker_OpInfo(out, n, op, __FILE__, __LINE__);
    return _batt_as_ro_slice_m_checker_OpInfo(_batt_mut_slice_sub_m_checker_OpInfo(out, INT64_C(0), true, batt_add_i64(n, INT64_C(1)), __FILE__, __LINE__));
}

static void batt_m_checker_Checker_fail(batt_arena *arena, batt_m_checker_Checker *self, batt_m_diag_Pos pos, batt_text msg) {
    (void)arena;
    (void)self;
    if (!((self->has_err))) {
        self->has_err = true;
        self->err = batt_m_diag_make(arena, pos, msg);
    }
}

static int64_t batt_m_checker_Checker_add_type(batt_arena *arena, batt_m_checker_Checker *self, batt_m_checker_NamedType nt) {
    (void)arena;
    (void)self;
    int64_t id = (self->type_cnt);
    if (id == ((int64_t)((self->types)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->types)).len), INT64_C(2));
        batt_mut_slice_m_checker_NamedType next = _batt_new_slice_fill_m_checker_NamedType(arena, batt_m_checker_fn_dummy_named_type(arena), nc, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < id) {
            _batt_mut_slice_set_m_checker_NamedType(next, i, _batt_mut_slice_get_m_checker_NamedType((self->types), i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        self->types = next;
    }
    _batt_mut_slice_set_m_checker_NamedType(self->types, id, ((batt_m_checker_NamedType){ .id = id, .name = (nt.name), .module_name = (nt.module_name), .cname = (nt.cname), .slice_key = (nt.slice_key), .kind = (nt.kind), .base_id = (nt.base_id), .has_refined_decl = (nt.has_refined_decl), .refined_decl = (nt.refined_decl), .fields = (nt.fields), .enum_values = (nt.enum_values), .variants = (nt.variants), .ops = (nt.ops) }), __FILE__, __LINE__);
    self->type_cnt = batt_add_i64(id, INT64_C(1));
    return id;
}

static void batt_m_checker_Checker_add_platform_type_id(batt_arena *arena, batt_m_checker_Checker *self, int64_t tid) {
    (void)arena;
    (void)self;
    if ((self->platform_type_cnt) == ((int64_t)((self->platform_type_ids)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->platform_type_ids)).len), INT64_C(2));
        batt_mut_slice_i64 next = _batt_new_slice_fill_i64(arena, INT64_C(0), nc, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < (self->platform_type_cnt)) {
            _batt_mut_slice_set_i64(next, i, _batt_mut_slice_get_i64((self->platform_type_ids), i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        self->platform_type_ids = next;
    }
    _batt_mut_slice_set_i64(self->platform_type_ids, (self->platform_type_cnt), tid, __FILE__, __LINE__);
    self->platform_type_cnt = batt_add_i64((self->platform_type_cnt), INT64_C(1));
}

static void batt_m_checker_Checker_add_main_type_id(batt_arena *arena, batt_m_checker_Checker *self, int64_t tid) {
    (void)arena;
    (void)self;
    if ((self->main_type_cnt) == ((int64_t)((self->main_type_ids)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->main_type_ids)).len), INT64_C(2));
        batt_mut_slice_i64 next = _batt_new_slice_fill_i64(arena, INT64_C(0), nc, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < (self->main_type_cnt)) {
            _batt_mut_slice_set_i64(next, i, _batt_mut_slice_get_i64((self->main_type_ids), i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        self->main_type_ids = next;
    }
    _batt_mut_slice_set_i64(self->main_type_ids, (self->main_type_cnt), tid, __FILE__, __LINE__);
    self->main_type_cnt = batt_add_i64((self->main_type_cnt), INT64_C(1));
}

static int64_t batt_m_checker_Checker_add_entry(batt_arena *arena, batt_m_checker_Checker *self, batt_m_checker_EntryInfo ei) {
    (void)arena;
    (void)self;
    int64_t id = (self->entry_cnt);
    if (id == ((int64_t)((self->entries)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->entries)).len), INT64_C(2));
        batt_mut_slice_m_checker_EntryInfo next = _batt_new_slice_fill_m_checker_EntryInfo(arena, batt_m_checker_fn_dummy_entry_info(arena), nc, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < id) {
            _batt_mut_slice_set_m_checker_EntryInfo(next, i, _batt_mut_slice_get_m_checker_EntryInfo((self->entries), i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        self->entries = next;
    }
    _batt_mut_slice_set_m_checker_EntryInfo(self->entries, id, ei, __FILE__, __LINE__);
    self->entry_cnt = batt_add_i64(id, INT64_C(1));
    return id;
}

static int64_t batt_m_checker_Checker_add_func(batt_arena *arena, batt_m_checker_Checker *self, batt_m_checker_FuncInfo fi) {
    (void)arena;
    (void)self;
    int64_t id = (self->func_cnt);
    if (id == ((int64_t)((self->funcs)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->funcs)).len), INT64_C(2));
        batt_mut_slice_m_checker_FuncInfo next = _batt_new_slice_fill_m_checker_FuncInfo(arena, batt_m_checker_fn_dummy_func_info(arena), nc, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < id) {
            _batt_mut_slice_set_m_checker_FuncInfo(next, i, _batt_mut_slice_get_m_checker_FuncInfo((self->funcs), i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        self->funcs = next;
    }
    _batt_mut_slice_set_m_checker_FuncInfo(self->funcs, id, ((batt_m_checker_FuncInfo){ .id = id, .module_name = (fi.module_name), .recv_type_id = (fi.recv_type_id), .recv_mutate = (fi.recv_mutate), .name = (fi.name), .cname = (fi.cname), .decl = (fi.decl), .has_header_decl = (fi.has_header_decl), .header_decl = (fi.header_decl), .sig = (fi.sig), .is_entry = (fi.is_entry), .is_public = (fi.is_public), .entry_idx = (fi.entry_idx) }), __FILE__, __LINE__);
    self->func_cnt = batt_add_i64(id, INT64_C(1));
    return id;
}

static void batt_m_checker_Checker_add_main_func_id(batt_arena *arena, batt_m_checker_Checker *self, int64_t fid) {
    (void)arena;
    (void)self;
    if ((self->main_func_cnt) == ((int64_t)((self->main_func_ids)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->main_func_ids)).len), INT64_C(2));
        batt_mut_slice_i64 next = _batt_new_slice_fill_i64(arena, INT64_C(0), nc, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < (self->main_func_cnt)) {
            _batt_mut_slice_set_i64(next, i, _batt_mut_slice_get_i64((self->main_func_ids), i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        self->main_func_ids = next;
    }
    _batt_mut_slice_set_i64(self->main_func_ids, (self->main_func_cnt), fid, __FILE__, __LINE__);
    self->main_func_cnt = batt_add_i64((self->main_func_cnt), INT64_C(1));
}

static int64_t batt_m_checker_Checker_add_module(batt_arena *arena, batt_m_checker_Checker *self, batt_m_checker_ModuleInfo mi) {
    (void)arena;
    (void)self;
    int64_t id = (self->mod_cnt);
    if (id == ((int64_t)((self->modules)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->modules)).len), INT64_C(2));
        batt_mut_slice_m_checker_ModuleInfo next = _batt_new_slice_fill_m_checker_ModuleInfo(arena, batt_m_checker_fn_dummy_module_info(arena), nc, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < id) {
            _batt_mut_slice_set_m_checker_ModuleInfo(next, i, _batt_mut_slice_get_m_checker_ModuleInfo((self->modules), i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        self->modules = next;
    }
    _batt_mut_slice_set_m_checker_ModuleInfo(self->modules, id, mi, __FILE__, __LINE__);
    self->mod_cnt = batt_add_i64(id, INT64_C(1));
    return id;
}

static void batt_m_checker_Checker_add_op(batt_arena *arena, batt_m_checker_Checker *self, int64_t owner_id, batt_m_checker_OpInfo op) {
    (void)arena;
    (void)self;
    batt_m_checker_NamedType nt = _batt_mut_slice_get_m_checker_NamedType((self->types), owner_id, __FILE__, __LINE__);
    batt_slice_m_checker_OpInfo next_ops = batt_m_checker_fn_append_op(arena, (nt.ops), op);
    _batt_mut_slice_set_m_checker_NamedType(self->types, owner_id, ((batt_m_checker_NamedType){ .id = (nt.id), .name = (nt.name), .module_name = (nt.module_name), .cname = (nt.cname), .slice_key = (nt.slice_key), .kind = (nt.kind), .base_id = (nt.base_id), .has_refined_decl = (nt.has_refined_decl), .refined_decl = (nt.refined_decl), .fields = (nt.fields), .enum_values = (nt.enum_values), .variants = (nt.variants), .ops = next_ops }), __FILE__, __LINE__);
}

static int64_t batt_m_checker_Checker_find_module_by_name(batt_arena *arena, const batt_m_checker_Checker *self, batt_text name) {
    (void)arena;
    (void)self;
    int64_t i = INT64_C(0);
    while (i < (self->mod_cnt)) {
        if (batt_text_eq((_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), i, __FILE__, __LINE__).name), name)) {
            return i;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static int64_t batt_m_checker_Checker_find_use_alias(batt_arena *arena, const batt_m_checker_Checker *self, batt_text alias) {
    (void)arena;
    (void)self;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((self->cur_uses)).len)) {
        if (batt_text_eq((_batt_slice_get_m_checker_UseBinding((self->cur_uses), i, __FILE__, __LINE__).alias), alias)) {
            return (_batt_slice_get_m_checker_UseBinding((self->cur_uses), i, __FILE__, __LINE__).mod_idx);
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static void batt_m_checker_Checker_set_uses(batt_arena *arena, batt_m_checker_Checker *self, batt_slice_m_ast_UseDecl uses) {
    (void)arena;
    (void)self;
    batt_m_checker_UseBinding dummy = ((batt_m_checker_UseBinding){ .alias = BATT_TEXT(""), .mod_idx = batt_neg_i64(INT64_C(1)) });
    if (((int64_t)(uses).len) == INT64_C(0)) {
        batt_slice_m_checker_UseBinding empty = ((batt_slice_m_checker_UseBinding){ .ptr = NULL, .len = 0 });
        self->cur_uses = empty;
        return;
    }
    batt_mut_slice_m_checker_UseBinding out = _batt_new_slice_fill_m_checker_UseBinding(arena, dummy, ((int64_t)(uses).len), __FILE__, __LINE__);
    int64_t cnt = INT64_C(0);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(uses).len)) {
        batt_m_ast_UseDecl u = _batt_slice_get_m_ast_UseDecl(uses, i, __FILE__, __LINE__);
        int64_t mi = batt_m_checker_Checker_find_module_by_name(arena, self, (u.name));
        if (mi < INT64_C(0)) {
            batt_m_checker_Checker_fail(arena, self, (u.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined module '"), (u.name), BATT_TEXT("'") }, 3));
            return;
        }
        int64_t j = INT64_C(0);
        while (j < cnt) {
            if (batt_text_eq((_batt_mut_slice_get_m_checker_UseBinding(out, j, __FILE__, __LINE__).alias), (u.alias))) {
                batt_m_checker_Checker_fail(arena, self, (u.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate use alias '"), (u.alias), BATT_TEXT("'") }, 3));
                return;
            }
            j = batt_add_i64(j, INT64_C(1));
        }
        _batt_mut_slice_set_m_checker_UseBinding(out, cnt, ((batt_m_checker_UseBinding){ .alias = (u.alias), .mod_idx = mi }), __FILE__, __LINE__);
        cnt = batt_add_i64(cnt, INT64_C(1));
        i = batt_add_i64(i, INT64_C(1));
    }
    self->cur_uses = _batt_as_ro_slice_m_checker_UseBinding(_batt_mut_slice_sub_m_checker_UseBinding(out, INT64_C(0), true, cnt, __FILE__, __LINE__));
}

static int64_t batt_m_checker_Checker_find_type_in_list(batt_arena *arena, const batt_m_checker_Checker *self, batt_slice_i64 ids, batt_text name) {
    (void)arena;
    (void)self;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(ids).len)) {
        int64_t tid = _batt_slice_get_i64(ids, i, __FILE__, __LINE__);
        if (batt_text_eq((_batt_mut_slice_get_m_checker_NamedType((self->types), tid, __FILE__, __LINE__).name), name)) {
            return tid;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static int64_t batt_m_checker_Checker_find_builtin_type(batt_arena *arena, const batt_m_checker_Checker *self, batt_text name) {
    (void)arena;
    (void)self;
    if (batt_text_eq(name, BATT_TEXT("bool"))) {
        return (self->bool_id);
    }
    if (batt_text_eq(name, BATT_TEXT("u8"))) {
        return (self->u8_id);
    }
    if (batt_text_eq(name, BATT_TEXT("i64"))) {
        return (self->i64_id);
    }
    if (batt_text_eq(name, BATT_TEXT("text"))) {
        return (self->text_id);
    }
    return batt_neg_i64(INT64_C(1));
}

static int64_t batt_m_checker_Checker_find_platform_type(batt_arena *arena, const batt_m_checker_Checker *self, batt_text name) {
    (void)arena;
    (void)self;
    return batt_m_checker_Checker_find_type_in_list(arena, self, _batt_as_ro_slice_i64(_batt_mut_slice_sub_i64((self->platform_type_ids), INT64_C(0), true, (self->platform_type_cnt), __FILE__, __LINE__)), name);
}

static int64_t batt_m_checker_Checker_find_main_type(batt_arena *arena, const batt_m_checker_Checker *self, batt_text name) {
    (void)arena;
    (void)self;
    return batt_m_checker_Checker_find_type_in_list(arena, self, _batt_as_ro_slice_i64(_batt_mut_slice_sub_i64((self->main_type_ids), INT64_C(0), true, (self->main_type_cnt), __FILE__, __LINE__)), name);
}

static int64_t batt_m_checker_Checker_find_local_declared_type(batt_arena *arena, const batt_m_checker_Checker *self, batt_text name) {
    (void)arena;
    (void)self;
    if ((self->cur_mod_idx) >= INT64_C(0)) {
        return batt_m_checker_Checker_find_type_in_list(arena, self, (_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), (self->cur_mod_idx), __FILE__, __LINE__).all_type_ids), name);
    }
    int64_t mt = batt_m_checker_Checker_find_main_type(arena, self, name);
    if (mt >= INT64_C(0)) {
        return mt;
    }
    return batt_m_checker_Checker_find_platform_type(arena, self, name);
}

static int64_t batt_m_checker_Checker_lookup_type(batt_arena *arena, batt_m_checker_Checker *self, batt_m_diag_Pos pos, batt_text mod_alias, batt_text name) {
    (void)arena;
    (void)self;
    if (batt_text_len(mod_alias) > INT64_C(0)) {
        int64_t mi = batt_m_checker_Checker_find_use_alias(arena, self, mod_alias);
        if (mi < INT64_C(0)) {
            batt_m_checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined module alias '"), mod_alias, BATT_TEXT("'") }, 3));
            return batt_neg_i64(INT64_C(1));
        }
        int64_t tid = batt_m_checker_Checker_find_type_in_list(arena, self, (_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), mi, __FILE__, __LINE__).pub_type_ids), name);
        if (tid < INT64_C(0)) {
            batt_m_checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), (_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), mi, __FILE__, __LINE__).name), BATT_TEXT("' has no public type '"), name, BATT_TEXT("'") }, 5));
            return batt_neg_i64(INT64_C(1));
        }
        return tid;
    }
    int64_t bt = batt_m_checker_Checker_find_builtin_type(arena, self, name);
    if (bt >= INT64_C(0)) {
        return bt;
    }
    if ((self->cur_mod_idx) >= INT64_C(0)) {
        int64_t lt = batt_m_checker_Checker_find_type_in_list(arena, self, (_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), (self->cur_mod_idx), __FILE__, __LINE__).all_type_ids), name);
        if (lt >= INT64_C(0)) {
            return lt;
        }
        if (self->cur_allow_platform) {
            int64_t pt = batt_m_checker_Checker_find_platform_type(arena, self, name);
            if (pt >= INT64_C(0)) {
                return pt;
            }
        }
    } else {
        int64_t mt = batt_m_checker_Checker_find_main_type(arena, self, name);
        if (mt >= INT64_C(0)) {
            return mt;
        }
        int64_t pt = batt_m_checker_Checker_find_platform_type(arena, self, name);
        if (pt >= INT64_C(0)) {
            return pt;
        }
    }
    batt_m_checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined type '"), name, BATT_TEXT("'") }, 3));
    return batt_neg_i64(INT64_C(1));
}

static int64_t batt_m_checker_Checker_find_func_in_list(batt_arena *arena, const batt_m_checker_Checker *self, batt_slice_i64 ids, batt_text name) {
    (void)arena;
    (void)self;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(ids).len)) {
        int64_t fid = _batt_slice_get_i64(ids, i, __FILE__, __LINE__);
        batt_m_checker_FuncInfo fi = _batt_mut_slice_get_m_checker_FuncInfo((self->funcs), fid, __FILE__, __LINE__);
        if (((fi.recv_type_id) < INT64_C(0)) && batt_text_eq((fi.name), name)) {
            return fid;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static int64_t batt_m_checker_Checker_find_entry(batt_arena *arena, const batt_m_checker_Checker *self, batt_text name) {
    (void)arena;
    (void)self;
    int64_t i = INT64_C(0);
    while (i < (self->entry_cnt)) {
        if (batt_text_eq(((_batt_mut_slice_get_m_checker_EntryInfo((self->entries), i, __FILE__, __LINE__).decl).name), name)) {
            return i;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static void batt_m_checker_Checker_push_scope(batt_arena *arena, batt_m_checker_Checker *self) {
    (void)arena;
    (void)self;
    self->scope_level = batt_add_i64((self->scope_level), INT64_C(1));
}

static void batt_m_checker_Checker_pop_scope(batt_arena *arena, batt_m_checker_Checker *self) {
    (void)arena;
    (void)self;
    while (((self->var_cnt) > INT64_C(0)) && ((_batt_mut_slice_get_m_checker_VarInfo((self->vars), batt_sub_i64((self->var_cnt), INT64_C(1)), __FILE__, __LINE__).scope_level) == (self->scope_level))) {
        self->var_cnt = batt_sub_i64((self->var_cnt), INT64_C(1));
    }
    self->scope_level = batt_sub_i64((self->scope_level), INT64_C(1));
}

static int64_t batt_m_checker_Checker_lookup_var(batt_arena *arena, const batt_m_checker_Checker *self, batt_text name) {
    (void)arena;
    (void)self;
    int64_t i = batt_sub_i64((self->var_cnt), INT64_C(1));
    while (i >= INT64_C(0)) {
        if (batt_text_eq((_batt_mut_slice_get_m_checker_VarInfo((self->vars), i, __FILE__, __LINE__).name), name)) {
            return i;
        }
        i = batt_sub_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static void batt_m_checker_Checker_declare_var(batt_arena *arena, batt_m_checker_Checker *self, batt_m_diag_Pos pos, batt_m_checker_VarInfo info) {
    (void)arena;
    (void)self;
    int64_t i = batt_sub_i64((self->var_cnt), INT64_C(1));
    while ((i >= INT64_C(0)) && ((_batt_mut_slice_get_m_checker_VarInfo((self->vars), i, __FILE__, __LINE__).scope_level) == (self->scope_level))) {
        if (batt_text_eq((_batt_mut_slice_get_m_checker_VarInfo((self->vars), i, __FILE__, __LINE__).name), (info.name))) {
            batt_m_checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("redeclaration of variable '"), (info.name), BATT_TEXT("'") }, 3));
            return;
        }
        i = batt_sub_i64(i, INT64_C(1));
    }
    if ((self->var_cnt) == ((int64_t)((self->vars)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->vars)).len), INT64_C(2));
        batt_mut_slice_m_checker_VarInfo next = _batt_new_slice_fill_m_checker_VarInfo(arena, batt_m_checker_fn_dummy_var(arena), nc, __FILE__, __LINE__);
        int64_t k = INT64_C(0);
        while (k < (self->var_cnt)) {
            _batt_mut_slice_set_m_checker_VarInfo(next, k, _batt_mut_slice_get_m_checker_VarInfo((self->vars), k, __FILE__, __LINE__), __FILE__, __LINE__);
            k = batt_add_i64(k, INT64_C(1));
        }
        self->vars = next;
    }
    _batt_mut_slice_set_m_checker_VarInfo(self->vars, (self->var_cnt), ((batt_m_checker_VarInfo){ .name = (info.name), .typ = (info.typ), .is_mut = (info.is_mut), .is_param = (info.is_param), .decl_depth = (info.decl_depth), .val_depth = (info.val_depth), .scope_level = (self->scope_level) }), __FILE__, __LINE__);
    self->var_cnt = batt_add_i64((self->var_cnt), INT64_C(1));
}

static void batt_m_checker_Checker_add_eff_param(batt_arena *arena, batt_m_checker_Checker *self, batt_text name, batt_m_diag_Pos pos) {
    (void)arena;
    (void)self;
    if ((self->eff_cnt) == ((int64_t)((self->eff_params)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->eff_params)).len), INT64_C(2));
        batt_mut_slice_m_checker_EffParamInfo next = _batt_new_slice_fill_m_checker_EffParamInfo(arena, batt_m_checker_fn_dummy_eff(arena), nc, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < (self->eff_cnt)) {
            _batt_mut_slice_set_m_checker_EffParamInfo(next, i, _batt_mut_slice_get_m_checker_EffParamInfo((self->eff_params), i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        self->eff_params = next;
    }
    _batt_mut_slice_set_m_checker_EffParamInfo(self->eff_params, (self->eff_cnt), ((batt_m_checker_EffParamInfo){ .name = name, .pos = pos, .used = false }), __FILE__, __LINE__);
    self->eff_cnt = batt_add_i64((self->eff_cnt), INT64_C(1));
}

static void batt_m_checker_Checker_mark_eff_used(batt_arena *arena, batt_m_checker_Checker *self, const batt_m_ast_Expr *expr) {
    (void)arena;
    (void)self;
    {
        batt_m_ast_Expr _batt_m_36 = (*(expr));
        switch (_batt_m_36.tag) {
        case batt_m_ast_Expr_tag_Ident: {
            batt_m_ast_IdentExpr x = _batt_m_36.data.Ident;
            int64_t i = INT64_C(0);
            while (i < (self->eff_cnt)) {
                if (batt_text_eq((_batt_mut_slice_get_m_checker_EffParamInfo((self->eff_params), i, __FILE__, __LINE__).name), (x.name))) {
                    batt_m_checker_EffParamInfo e = _batt_mut_slice_get_m_checker_EffParamInfo((self->eff_params), i, __FILE__, __LINE__);
                    _batt_mut_slice_set_m_checker_EffParamInfo(self->eff_params, i, ((batt_m_checker_EffParamInfo){ .name = (e.name), .pos = (e.pos), .used = true }), __FILE__, __LINE__);
                    return;
                }
                i = batt_add_i64(i, INT64_C(1));
            }
            break;
        }
        case batt_m_ast_Expr_tag_Paren: {
            batt_m_ast_ParenExpr x = _batt_m_36.data.Paren;
            batt_m_checker_Checker_mark_eff_used(arena, self, (x.expr));
            break;
        }
        case batt_m_ast_Expr_tag_Deref: {
            batt_m_ast_DerefExpr x = _batt_m_36.data.Deref;
            batt_m_checker_Checker_mark_eff_used(arena, self, (x.expr));
            break;
        }
        default: {
            break;
        }
        }
    }
}

static batt_m_checker_Checker * batt_m_checker_fn_make_checker(batt_arena *arena) {
    (void)arena;
    batt_slice_m_checker_UseBinding empty_u = ((batt_slice_m_checker_UseBinding){ .ptr = NULL, .len = 0 });
    batt_m_checker_Checker *c = _batt_new_m_checker_Checker(arena, ((batt_m_checker_Checker){ .types = _batt_new_slice_fill_m_checker_NamedType(arena, batt_m_checker_fn_dummy_named_type(arena), INT64_C(64), __FILE__, __LINE__), .type_cnt = INT64_C(0), .platform_type_ids = _batt_new_slice_fill_i64(arena, INT64_C(0), INT64_C(32), __FILE__, __LINE__), .platform_type_cnt = INT64_C(0), .main_type_ids = _batt_new_slice_fill_i64(arena, INT64_C(0), INT64_C(32), __FILE__, __LINE__), .main_type_cnt = INT64_C(0), .modules = _batt_new_slice_fill_m_checker_ModuleInfo(arena, batt_m_checker_fn_dummy_module_info(arena), INT64_C(16), __FILE__, __LINE__), .mod_cnt = INT64_C(0), .entries = _batt_new_slice_fill_m_checker_EntryInfo(arena, batt_m_checker_fn_dummy_entry_info(arena), INT64_C(8), __FILE__, __LINE__), .entry_cnt = INT64_C(0), .funcs = _batt_new_slice_fill_m_checker_FuncInfo(arena, batt_m_checker_fn_dummy_func_info(arena), INT64_C(64), __FILE__, __LINE__), .func_cnt = INT64_C(0), .main_func_ids = _batt_new_slice_fill_i64(arena, INT64_C(0), INT64_C(32), __FILE__, __LINE__), .main_func_cnt = INT64_C(0), .bool_id = batt_neg_i64(INT64_C(1)), .u8_id = batt_neg_i64(INT64_C(1)), .i64_id = batt_neg_i64(INT64_C(1)), .text_id = batt_neg_i64(INT64_C(1)), .cur_mod_idx = batt_neg_i64(INT64_C(1)), .cur_uses = empty_u, .cur_allow_platform = true, .cur_func_id = batt_neg_i64(INT64_C(1)), .has_method_self = false, .cur_method_self = batt_m_checker_fn_void_type(arena), .vars = _batt_new_slice_fill_m_checker_VarInfo(arena, batt_m_checker_fn_dummy_var(arena), INT64_C(64), __FILE__, __LINE__), .var_cnt = INT64_C(0), .scope_level = INT64_C(0), .eff_params = _batt_new_slice_fill_m_checker_EffParamInfo(arena, batt_m_checker_fn_dummy_eff(arena), INT64_C(8), __FILE__, __LINE__), .eff_cnt = INT64_C(0), .loop_depth = INT64_C(0), .arena_depth = INT64_C(0), .in_contract = false, .allow_result = false, .allow_self = false, .has_contract_ret = false, .contract_ret = batt_m_checker_fn_void_type(arena), .self_type = batt_m_checker_fn_void_type(arena), .has_err = false, .err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), BATT_TEXT("")) }));
    batt_m_checker_NamedType nt_empty = batt_m_checker_fn_dummy_named_type(arena);
    int64_t bid = batt_m_checker_Checker_add_type(arena, c, ((batt_m_checker_NamedType){ .id = batt_neg_i64(INT64_C(1)), .name = BATT_TEXT("bool"), .module_name = BATT_TEXT(""), .cname = BATT_TEXT("bool"), .slice_key = BATT_TEXT("bool"), .kind = batt_m_checker_TypeKind_Bool, .base_id = batt_neg_i64(INT64_C(1)), .has_refined_decl = false, .refined_decl = (nt_empty.refined_decl), .fields = (nt_empty.fields), .enum_values = (nt_empty.enum_values), .variants = (nt_empty.variants), .ops = (nt_empty.ops) }));
    int64_t u8id = batt_m_checker_Checker_add_type(arena, c, ((batt_m_checker_NamedType){ .id = batt_neg_i64(INT64_C(1)), .name = BATT_TEXT("u8"), .module_name = BATT_TEXT(""), .cname = BATT_TEXT("uint8_t"), .slice_key = BATT_TEXT("u8"), .kind = batt_m_checker_TypeKind_U8, .base_id = batt_neg_i64(INT64_C(1)), .has_refined_decl = false, .refined_decl = (nt_empty.refined_decl), .fields = (nt_empty.fields), .enum_values = (nt_empty.enum_values), .variants = (nt_empty.variants), .ops = (nt_empty.ops) }));
    int64_t i64id = batt_m_checker_Checker_add_type(arena, c, ((batt_m_checker_NamedType){ .id = batt_neg_i64(INT64_C(1)), .name = BATT_TEXT("i64"), .module_name = BATT_TEXT(""), .cname = BATT_TEXT("int64_t"), .slice_key = BATT_TEXT("i64"), .kind = batt_m_checker_TypeKind_I64, .base_id = batt_neg_i64(INT64_C(1)), .has_refined_decl = false, .refined_decl = (nt_empty.refined_decl), .fields = (nt_empty.fields), .enum_values = (nt_empty.enum_values), .variants = (nt_empty.variants), .ops = (nt_empty.ops) }));
    int64_t tid = batt_m_checker_Checker_add_type(arena, c, ((batt_m_checker_NamedType){ .id = batt_neg_i64(INT64_C(1)), .name = BATT_TEXT("text"), .module_name = BATT_TEXT(""), .cname = BATT_TEXT("batt_text"), .slice_key = BATT_TEXT("text"), .kind = batt_m_checker_TypeKind_Text, .base_id = batt_neg_i64(INT64_C(1)), .has_refined_decl = false, .refined_decl = (nt_empty.refined_decl), .fields = (nt_empty.fields), .enum_values = (nt_empty.enum_values), .variants = (nt_empty.variants), .ops = (nt_empty.ops) }));
    c->bool_id = bid;
    c->u8_id = u8id;
    c->i64_id = i64id;
    c->text_id = tid;
    batt_slice_m_checker_Type empty_p = ((batt_slice_m_checker_Type){ .ptr = NULL, .len = 0 });
    batt_slice_m_checker_Type text_p = _batt_as_ro_slice_m_checker_Type(_batt_new_slice_copy_m_checker_Type(arena, (const batt_m_checker_Type[]){ batt_m_checker_fn_value_type(arena, tid) }, 1));
    batt_slice_m_checker_Type i64_p = _batt_as_ro_slice_m_checker_Type(_batt_new_slice_copy_m_checker_Type(arena, (const batt_m_checker_Type[]){ batt_m_checker_fn_value_type(arena, i64id) }, 1));
    batt_m_ast_OperationDecl dop = batt_m_checker_fn_dummy_op_decl(arena);
    batt_m_checker_Checker_add_op(arena, c, bid, ((batt_m_checker_OpInfo){ .is_builtin = true, .needs_arena = false, .has_decl = false, .decl = dop, .func_id = batt_neg_i64(INT64_C(1)), .owner_id = bid, .mutate = false, .name = BATT_TEXT("to_text"), .sig = ((batt_m_checker_ResolvedSig){ .has_semi = false, .effect_params = empty_p, .pure_params = empty_p, .has_return = true, .return_type = batt_m_checker_fn_value_type(arena, tid) }) }));
    batt_m_checker_Checker_add_op(arena, c, u8id, ((batt_m_checker_OpInfo){ .is_builtin = true, .needs_arena = false, .has_decl = false, .decl = dop, .func_id = batt_neg_i64(INT64_C(1)), .owner_id = u8id, .mutate = false, .name = BATT_TEXT("to_i64"), .sig = ((batt_m_checker_ResolvedSig){ .has_semi = false, .effect_params = empty_p, .pure_params = empty_p, .has_return = true, .return_type = batt_m_checker_fn_value_type(arena, i64id) }) }));
    batt_m_checker_Checker_add_op(arena, c, u8id, ((batt_m_checker_OpInfo){ .is_builtin = true, .needs_arena = true, .has_decl = false, .decl = dop, .func_id = batt_neg_i64(INT64_C(1)), .owner_id = u8id, .mutate = false, .name = BATT_TEXT("to_text"), .sig = ((batt_m_checker_ResolvedSig){ .has_semi = false, .effect_params = empty_p, .pure_params = empty_p, .has_return = true, .return_type = batt_m_checker_fn_value_type(arena, tid) }) }));
    batt_m_checker_Checker_add_op(arena, c, i64id, ((batt_m_checker_OpInfo){ .is_builtin = true, .needs_arena = false, .has_decl = false, .decl = dop, .func_id = batt_neg_i64(INT64_C(1)), .owner_id = i64id, .mutate = false, .name = BATT_TEXT("to_u8"), .sig = ((batt_m_checker_ResolvedSig){ .has_semi = false, .effect_params = empty_p, .pure_params = empty_p, .has_return = true, .return_type = batt_m_checker_fn_value_type(arena, u8id) }) }));
    batt_m_checker_Checker_add_op(arena, c, i64id, ((batt_m_checker_OpInfo){ .is_builtin = true, .needs_arena = true, .has_decl = false, .decl = dop, .func_id = batt_neg_i64(INT64_C(1)), .owner_id = i64id, .mutate = false, .name = BATT_TEXT("to_text"), .sig = ((batt_m_checker_ResolvedSig){ .has_semi = false, .effect_params = empty_p, .pure_params = empty_p, .has_return = true, .return_type = batt_m_checker_fn_value_type(arena, tid) }) }));
    batt_m_checker_Checker_add_op(arena, c, tid, ((batt_m_checker_OpInfo){ .is_builtin = true, .needs_arena = false, .has_decl = false, .decl = dop, .func_id = batt_neg_i64(INT64_C(1)), .owner_id = tid, .mutate = false, .name = BATT_TEXT("to_text"), .sig = ((batt_m_checker_ResolvedSig){ .has_semi = false, .effect_params = empty_p, .pure_params = empty_p, .has_return = true, .return_type = batt_m_checker_fn_value_type(arena, tid) }) }));
    batt_m_checker_Checker_add_op(arena, c, tid, ((batt_m_checker_OpInfo){ .is_builtin = true, .needs_arena = false, .has_decl = false, .decl = dop, .func_id = batt_neg_i64(INT64_C(1)), .owner_id = tid, .mutate = false, .name = BATT_TEXT("len"), .sig = ((batt_m_checker_ResolvedSig){ .has_semi = false, .effect_params = empty_p, .pure_params = empty_p, .has_return = true, .return_type = batt_m_checker_fn_value_type(arena, i64id) }) }));
    batt_m_checker_Checker_add_op(arena, c, tid, ((batt_m_checker_OpInfo){ .is_builtin = true, .needs_arena = false, .has_decl = false, .decl = dop, .func_id = batt_neg_i64(INT64_C(1)), .owner_id = tid, .mutate = false, .name = BATT_TEXT("byte"), .sig = ((batt_m_checker_ResolvedSig){ .has_semi = false, .effect_params = empty_p, .pure_params = i64_p, .has_return = true, .return_type = batt_m_checker_fn_value_type(arena, u8id) }) }));
    batt_m_checker_Checker_add_op(arena, c, tid, ((batt_m_checker_OpInfo){ .is_builtin = true, .needs_arena = false, .has_decl = false, .decl = dop, .func_id = batt_neg_i64(INT64_C(1)), .owner_id = tid, .mutate = false, .name = BATT_TEXT("eq"), .sig = ((batt_m_checker_ResolvedSig){ .has_semi = false, .effect_params = empty_p, .pure_params = text_p, .has_return = true, .return_type = batt_m_checker_fn_value_type(arena, bid) }) }));
    batt_m_checker_Checker_add_op(arena, c, tid, ((batt_m_checker_OpInfo){ .is_builtin = true, .needs_arena = false, .has_decl = false, .decl = dop, .func_id = batt_neg_i64(INT64_C(1)), .owner_id = tid, .mutate = false, .name = BATT_TEXT("starts_with"), .sig = ((batt_m_checker_ResolvedSig){ .has_semi = false, .effect_params = empty_p, .pure_params = text_p, .has_return = true, .return_type = batt_m_checker_fn_value_type(arena, bid) }) }));
    batt_m_checker_Checker_add_op(arena, c, tid, ((batt_m_checker_OpInfo){ .is_builtin = true, .needs_arena = false, .has_decl = false, .decl = dop, .func_id = batt_neg_i64(INT64_C(1)), .owner_id = tid, .mutate = false, .name = BATT_TEXT("ends_with"), .sig = ((batt_m_checker_ResolvedSig){ .has_semi = false, .effect_params = empty_p, .pure_params = text_p, .has_return = true, .return_type = batt_m_checker_fn_value_type(arena, bid) }) }));
    batt_m_checker_Checker_add_op(arena, c, tid, ((batt_m_checker_OpInfo){ .is_builtin = true, .needs_arena = true, .has_decl = false, .decl = dop, .func_id = batt_neg_i64(INT64_C(1)), .owner_id = tid, .mutate = false, .name = BATT_TEXT("concat"), .sig = ((batt_m_checker_ResolvedSig){ .has_semi = false, .effect_params = empty_p, .pure_params = text_p, .has_return = true, .return_type = batt_m_checker_fn_value_type(arena, tid) }) }));
    return c;
}

static batt_m_checker_ExprRes batt_m_checker_fn_empty_expr_res(batt_arena *arena) {
    (void)arena;
    return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_void_type(arena), .is_mut = false, .depth = INT64_C(0) });
}

static batt_m_checker_Type batt_m_checker_Checker_read_only_view(batt_arena *arena, batt_m_checker_Checker *self, batt_m_diag_Pos pos, batt_m_checker_Type t) {
    (void)arena;
    (void)self;
    if ((((t.is_ptr) || (t.is_slice))) && (t.is_mut)) {
        return ((batt_m_checker_Type){ .is_ptr = (t.is_ptr), .is_slice = (t.is_slice), .is_mut = false, .type_id = (t.type_id) });
    }
    if (batt_m_checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), t)) {
        batt_m_checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot read value of type "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), t), BATT_TEXT(" containing mutable references through read-only reference") }, 3));
        return batt_m_checker_fn_void_type(arena);
    }
    return t;
}

static batt_m_checker_ExprRes batt_m_checker_Checker_check_expr(batt_arena *arena, batt_m_checker_Checker *self, const batt_m_ast_Expr *expr) {
    (void)arena;
    (void)self;
    return batt_m_checker_Checker_check_expr_expected(arena, self, expr, false, batt_m_checker_fn_void_type(arena));
}

static batt_m_checker_ExprRes batt_m_checker_Checker_check_expr_expected(batt_arena *arena, batt_m_checker_Checker *self, const batt_m_ast_Expr *expr, bool has_exp, batt_m_checker_Type exp_t) {
    (void)arena;
    (void)self;
    {
        batt_m_ast_Expr _batt_m_37 = (*(expr));
        switch (_batt_m_37.tag) {
        case batt_m_ast_Expr_tag_Ident: {
            batt_m_ast_IdentExpr e = _batt_m_37.data.Ident;
            if (batt_text_eq((e.name), BATT_TEXT("_"))) {
                batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("'_' cannot be used as a value"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            int64_t vi = batt_m_checker_Checker_lookup_var(arena, self, (e.name));
            if (vi < INT64_C(0)) {
                batt_m_checker_Checker_fail(arena, self, (e.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined variable '"), (e.name), BATT_TEXT("'") }, 3));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            batt_m_checker_VarInfo v = _batt_mut_slice_get_m_checker_VarInfo((self->vars), vi, __FILE__, __LINE__);
            return ((batt_m_checker_ExprRes){ .typ = (v.typ), .is_mut = (v.is_mut), .depth = (v.val_depth) });
            break;
        }
        case batt_m_ast_Expr_tag_Result: {
            batt_m_diag_Pos pos = _batt_m_37.data.Result;
            if (!((self->allow_result))) {
                batt_m_checker_Checker_fail(arena, self, pos, BATT_TEXT("'result' is only allowed inside 'ensures'"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            if (!((self->has_contract_ret))) {
                batt_m_checker_Checker_fail(arena, self, pos, BATT_TEXT("'result' cannot be used in a void function"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            return ((batt_m_checker_ExprRes){ .typ = (self->contract_ret), .is_mut = false, .depth = INT64_C(0) });
            break;
        }
        case batt_m_ast_Expr_tag_SelfExpr: {
            batt_m_diag_Pos pos = _batt_m_37.data.SelfExpr;
            if (self->allow_self) {
                return ((batt_m_checker_ExprRes){ .typ = (self->self_type), .is_mut = false, .depth = INT64_C(0) });
            }
            if (self->has_method_self) {
                return ((batt_m_checker_ExprRes){ .typ = (self->cur_method_self), .is_mut = false, .depth = INT64_C(0) });
            }
            batt_m_checker_Checker_fail(arena, self, pos, BATT_TEXT("'self' is only allowed inside a 'where' predicate or method"));
            return batt_m_checker_fn_empty_expr_res(arena);
            break;
        }
        case batt_m_ast_Expr_tag_Int: {
            batt_m_ast_IntLit e = _batt_m_37.data.Int;
            if (!(batt_m_checker_fn_is_valid_i64_decimal(arena, (e.value)))) {
                batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("integer literal out of i64 range"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            if (((has_exp && (!((exp_t.is_ptr)))) && (!((exp_t.is_slice)))) && ((exp_t.type_id) >= INT64_C(0))) {
                int64_t u = batt_m_checker_fn_underlying_id(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (exp_t.type_id));
                if ((_batt_mut_slice_get_m_checker_NamedType((self->types), u, __FILE__, __LINE__).kind) == batt_m_checker_TypeKind_U8) {
                    int64_t v = batt_m_checker_fn_parse_i64_lit(arena, (e.value));
                    if (v > INT64_C(255)) {
                        batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("integer literal out of u8 range"));
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                    return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_value_type(arena, (self->u8_id)), .is_mut = false, .depth = INT64_C(0) });
                }
            }
            return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_value_type(arena, (self->i64_id)), .is_mut = false, .depth = INT64_C(0) });
            break;
        }
        case batt_m_ast_Expr_tag_Byte: {
            return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_value_type(arena, (self->u8_id)), .is_mut = false, .depth = INT64_C(0) });
            break;
        }
        case batt_m_ast_Expr_tag_Bool: {
            return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_value_type(arena, (self->bool_id)), .is_mut = false, .depth = INT64_C(0) });
            break;
        }
        case batt_m_ast_Expr_tag_String: {
            return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_value_type(arena, (self->text_id)), .is_mut = false, .depth = INT64_C(0) });
            break;
        }
        case batt_m_ast_Expr_tag_Interp: {
            batt_m_ast_InterpExpr e = _batt_m_37.data.Interp;
            if (self->in_contract) {
                batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("string interpolation is not allowed inside a contract"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            int64_t i = INT64_C(0);
            while (i < ((int64_t)((e.exprs)).len)) {
                batt_m_checker_ExprRes er = batt_m_checker_Checker_check_expr(arena, self, _batt_new_m_ast_Expr(arena, _batt_slice_get_m_ast_Expr((e.exprs), i, __FILE__, __LINE__)));
                if (self->has_err) {
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
                batt_m_diag_Pos ep = batt_m_ast_expr_pos(arena, _batt_slice_get_m_ast_Expr((e.exprs), i, __FILE__, __LINE__));
                if ((er.typ).is_ptr) {
                    batt_m_checker_Checker_fail(arena, self, ep, BATT_TEXT("cannot interpolate pointer type directly; dereference with '*p' or call 'p->to_text()'"));
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
                if ((er.typ).is_slice) {
                    if ((_batt_mut_slice_get_m_checker_NamedType((self->types), batt_m_checker_fn_underlying_id(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ((er.typ).type_id)), __FILE__, __LINE__).kind) != batt_m_checker_TypeKind_U8) {
                        batt_m_checker_Checker_fail(arena, self, ep, BATT_TEXT("slice type cannot be interpolated; call '.inspect()' or convert to text"));
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                } else {
                    if (((er.typ).type_id) < INT64_C(0)) {
                        batt_m_checker_Checker_fail(arena, self, ep, BATT_TEXT("void expression cannot be interpolated"));
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                    int64_t u = batt_m_checker_fn_underlying_id(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ((er.typ).type_id));
                    batt_m_checker_NamedType nt = _batt_mut_slice_get_m_checker_NamedType((self->types), u, __FILE__, __LINE__);
                    int64_t op_idx = batt_m_checker_fn_find_op(arena, nt, BATT_TEXT("to_text"));
                    if (op_idx < INT64_C(0)) {
                        batt_m_checker_Checker_fail(arena, self, ep, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("type '"), (nt.name), BATT_TEXT("' cannot be interpolated: define 'fn "), (nt.name), BATT_TEXT(".to_text() -> text'") }, 5));
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                    batt_m_checker_OpInfo op = _batt_slice_get_m_checker_OpInfo((nt.ops), op_idx, __FILE__, __LINE__);
                    if ((op.func_id) >= INT64_C(0)) {
                        batt_m_checker_FuncInfo mfi = _batt_mut_slice_get_m_checker_FuncInfo((self->funcs), (op.func_id), __FILE__, __LINE__);
                        bool same_mod = false;
                        if (((self->cur_mod_idx) >= INT64_C(0)) && batt_text_eq((_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), (self->cur_mod_idx), __FILE__, __LINE__).name), (mfi.module_name))) {
                            same_mod = true;
                        }
                        if (((batt_text_len((mfi.module_name)) > INT64_C(0)) && (!(same_mod))) && (!((mfi.is_public)))) {
                            batt_m_checker_Checker_fail(arena, self, ep, BATT_TEXT("method 'to_text' is not public"));
                            return batt_m_checker_fn_empty_expr_res(arena);
                        }
                    }
                    if (op.mutate) {
                        batt_m_checker_Checker_fail(arena, self, ep, BATT_TEXT("'to_text' used in string interpolation must not mutate receiver"));
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                    if ((((op.sig).has_semi) || (((int64_t)(((op.sig).effect_params)).len) != INT64_C(0))) || (((int64_t)(((op.sig).pure_params)).len) != INT64_C(0))) {
                        batt_m_checker_Checker_fail(arena, self, ep, BATT_TEXT("'to_text' used in string interpolation must be pure and take no arguments"));
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                    if ((!(((op.sig).has_return))) || (!(batt_m_checker_fn_type_equal(arena, batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ((op.sig).return_type)), batt_m_checker_fn_value_type(arena, (self->text_id)))))) {
                        batt_m_checker_Checker_fail(arena, self, ep, BATT_TEXT("'to_text' used in string interpolation must return 'text'"));
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                }
                i = batt_add_i64(i, INT64_C(1));
            }
            return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_value_type(arena, (self->text_id)), .is_mut = false, .depth = (self->arena_depth) });
            break;
        }
        case batt_m_ast_Expr_tag_Paren: {
            batt_m_ast_ParenExpr e = _batt_m_37.data.Paren;
            return batt_m_checker_Checker_check_expr_expected(arena, self, (e.expr), has_exp, exp_t);
            break;
        }
        case batt_m_ast_Expr_tag_Deref: {
            batt_m_ast_DerefExpr e = _batt_m_37.data.Deref;
            batt_m_checker_ExprRes r = batt_m_checker_Checker_check_expr(arena, self, (e.expr));
            if (self->has_err) {
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            if (!(((r.typ).is_ptr))) {
                batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("cannot dereference non-pointer type"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            batt_m_checker_Type inner = batt_m_checker_fn_value_type(arena, ((r.typ).type_id));
            if (!(((r.typ).is_mut))) {
                inner = batt_m_checker_Checker_read_only_view(arena, self, (e.pos), inner);
                if (self->has_err) {
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
            }
            int64_t d = INT64_C(0);
            if (batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), inner)) {
                d = (r.depth);
            }
            return ((batt_m_checker_ExprRes){ .typ = inner, .is_mut = ((r.typ).is_mut), .depth = d });
            break;
        }
        case batt_m_ast_Expr_tag_Unary: {
            batt_m_ast_UnaryExpr e = _batt_m_37.data.Unary;
            if ((e.op) == batt_m_token_Kind_Bang) {
                batt_m_checker_Type bool_t = batt_m_checker_fn_value_type(arena, (self->bool_id));
                batt_m_checker_ExprRes r = batt_m_checker_Checker_check_expr_expected(arena, self, (e.expr), true, bool_t);
                if (self->has_err) {
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
                if (!(batt_m_checker_fn_type_equal(arena, batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (r.typ)), bool_t))) {
                    batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("operator '!' requires bool operand"));
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
                return ((batt_m_checker_ExprRes){ .typ = bool_t, .is_mut = false, .depth = INT64_C(0) });
            }
            if ((e.op) == batt_m_token_Kind_Minus) {
                batt_m_checker_Type i64_t = batt_m_checker_fn_value_type(arena, (self->i64_id));
                batt_m_checker_ExprRes r = batt_m_checker_Checker_check_expr_expected(arena, self, (e.expr), true, i64_t);
                if (self->has_err) {
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
                if (!(batt_m_checker_fn_type_equal(arena, batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (r.typ)), i64_t))) {
                    batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("unary '-' requires i64 operand"));
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
                return ((batt_m_checker_ExprRes){ .typ = i64_t, .is_mut = false, .depth = INT64_C(0) });
            }
            batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("unsupported unary operator"));
            return batt_m_checker_fn_empty_expr_res(arena);
            break;
        }
        case batt_m_ast_Expr_tag_New: {
            batt_m_ast_NewExpr e = _batt_m_37.data.New;
            if (self->in_contract) {
                batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("'new' is not allowed inside a contract"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            bool inner_has_exp = false;
            batt_m_checker_Type inner_exp = batt_m_checker_fn_void_type(arena);
            if ((has_exp && (exp_t.is_ptr)) && ((exp_t.type_id) >= INT64_C(0))) {
                inner_has_exp = true;
                inner_exp = batt_m_checker_fn_value_type(arena, (exp_t.type_id));
            }
            batt_m_checker_ExprRes r = batt_m_checker_Checker_check_expr_expected(arena, self, (e.expr), inner_has_exp, inner_exp);
            if (self->has_err) {
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            if ((((r.typ).is_ptr) || ((r.typ).is_slice)) || (((r.typ).type_id) < INT64_C(0))) {
                batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("'new' requires a value expression"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            if (batt_m_checker_fn_type_is_effect(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (r.typ))) {
                batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("cannot allocate effect type with 'new'"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            int64_t res_tid = ((r.typ).type_id);
            if (inner_has_exp && batt_m_checker_fn_type_compatible(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (r.typ), inner_exp)) {
                res_tid = (inner_exp.type_id);
            }
            bool is_mut = true;
            if ((has_exp && (exp_t.is_ptr)) && (!((exp_t.is_mut)))) {
                is_mut = false;
            }
            return ((batt_m_checker_ExprRes){ .typ = ((batt_m_checker_Type){ .is_ptr = true, .is_slice = false, .is_mut = is_mut, .type_id = res_tid }), .is_mut = false, .depth = (self->arena_depth) });
            break;
        }
        case batt_m_ast_Expr_tag_NewSlice: {
            batt_m_ast_NewSliceExpr e = _batt_m_37.data.NewSlice;
            if (self->in_contract) {
                batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("'new' is not allowed inside a contract"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            bool has_elem_exp = false;
            batt_m_checker_Type elem_exp = batt_m_checker_fn_void_type(arena);
            bool is_mut = true;
            if ((has_exp && (exp_t.is_slice)) && ((exp_t.type_id) >= INT64_C(0))) {
                has_elem_exp = true;
                elem_exp = batt_m_checker_fn_value_type(arena, (exp_t.type_id));
                is_mut = (exp_t.is_mut);
            }
            {
                batt_m_ast_OptExpr _batt_m_38 = (e.init);
                switch (_batt_m_38.tag) {
                case batt_m_ast_OptExpr_tag_Some: {
                    const batt_m_ast_Expr *init_expr = _batt_m_38.data.Some;
                    batt_m_checker_ExprRes ir = batt_m_checker_Checker_check_expr_expected(arena, self, init_expr, has_elem_exp, elem_exp);
                    if (self->has_err) {
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                    if ((((ir.typ).is_ptr) || ((ir.typ).is_slice)) || (((ir.typ).type_id) < INT64_C(0))) {
                        batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("slice element must be a value type"));
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                    if (batt_m_checker_fn_type_is_effect(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (ir.typ))) {
                        batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("cannot create slice of effect type"));
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                    {
                        batt_m_ast_OptExpr _batt_m_39 = (e.len_expr);
                        switch (_batt_m_39.tag) {
                        case batt_m_ast_OptExpr_tag_Some: {
                            const batt_m_ast_Expr *le = _batt_m_39.data.Some;
                            batt_m_checker_Type i64_t = batt_m_checker_fn_value_type(arena, (self->i64_id));
                            batt_m_checker_ExprRes lr = batt_m_checker_Checker_check_expr_expected(arena, self, le, true, i64_t);
                            if (self->has_err) {
                                return batt_m_checker_fn_empty_expr_res(arena);
                            }
                            if (!(batt_m_checker_fn_type_equal(arena, batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (lr.typ)), i64_t))) {
                                batt_m_checker_Checker_fail(arena, self, batt_m_ast_expr_pos(arena, (*(le))), BATT_TEXT("slice length must be i64"));
                                return batt_m_checker_fn_empty_expr_res(arena);
                            }
                            break;
                        }
                        case batt_m_ast_OptExpr_tag_None: {
                            break;
                        }
                        }
                    }
                    int64_t elem_tid = ((ir.typ).type_id);
                    if (has_elem_exp && batt_m_checker_fn_type_compatible(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (ir.typ), elem_exp)) {
                        elem_tid = (elem_exp.type_id);
                    }
                    return ((batt_m_checker_ExprRes){ .typ = ((batt_m_checker_Type){ .is_ptr = false, .is_slice = true, .is_mut = is_mut, .type_id = elem_tid }), .is_mut = false, .depth = (self->arena_depth) });
                    break;
                }
                case batt_m_ast_OptExpr_tag_None: {
                    if (((int64_t)((e.elems)).len) == INT64_C(0)) {
                        if (!(has_elem_exp)) {
                            batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("empty 'new []' requires an explicit slice type"));
                            return batt_m_checker_fn_empty_expr_res(arena);
                        }
                        return ((batt_m_checker_ExprRes){ .typ = ((batt_m_checker_Type){ .is_ptr = false, .is_slice = true, .is_mut = is_mut, .type_id = (elem_exp.type_id) }), .is_mut = false, .depth = (self->arena_depth) });
                    }
                    batt_m_checker_ExprRes first_r = batt_m_checker_Checker_check_expr_expected(arena, self, _batt_new_m_ast_Expr(arena, _batt_slice_get_m_ast_Expr((e.elems), INT64_C(0), __FILE__, __LINE__)), has_elem_exp, elem_exp);
                    if (self->has_err) {
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                    if ((((first_r.typ).is_ptr) || ((first_r.typ).is_slice)) || (((first_r.typ).type_id) < INT64_C(0))) {
                        batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("slice element must be a value type"));
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                    batt_m_checker_Type elem_t = (first_r.typ);
                    if (has_elem_exp && batt_m_checker_fn_type_compatible(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (first_r.typ), elem_exp)) {
                        elem_t = elem_exp;
                    }
                    int64_t i = INT64_C(1);
                    while (i < ((int64_t)((e.elems)).len)) {
                        batt_m_checker_ExprRes er = batt_m_checker_Checker_check_expr_expected(arena, self, _batt_new_m_ast_Expr(arena, _batt_slice_get_m_ast_Expr((e.elems), i, __FILE__, __LINE__)), true, elem_t);
                        if (self->has_err) {
                            return batt_m_checker_fn_empty_expr_res(arena);
                        }
                        if (!(batt_m_checker_fn_type_compatible(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (er.typ), elem_t))) {
                            batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("slice literal element type mismatch"));
                            return batt_m_checker_fn_empty_expr_res(arena);
                        }
                        i = batt_add_i64(i, INT64_C(1));
                    }
                    return ((batt_m_checker_ExprRes){ .typ = ((batt_m_checker_Type){ .is_ptr = false, .is_slice = true, .is_mut = is_mut, .type_id = (elem_t.type_id) }), .is_mut = false, .depth = (self->arena_depth) });
                    break;
                }
                }
            }
            break;
        }
        case batt_m_ast_Expr_tag_Keep: {
            batt_m_ast_KeepExpr e = _batt_m_37.data.Keep;
            if (self->in_contract) {
                batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("'keep' is not allowed inside a contract"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            if ((self->arena_depth) == INT64_C(0)) {
                batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("'keep' is only allowed inside an 'arena' block"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            batt_m_checker_ExprRes r = batt_m_checker_Checker_check_expr_expected(arena, self, (e.expr), has_exp, exp_t);
            if (self->has_err) {
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            int64_t nd = (r.depth);
            if (nd > batt_sub_i64((self->arena_depth), INT64_C(1))) {
                nd = batt_sub_i64((self->arena_depth), INT64_C(1));
            }
            return ((batt_m_checker_ExprRes){ .typ = (r.typ), .is_mut = false, .depth = nd });
            break;
        }
        case batt_m_ast_Expr_tag_Index: {
            batt_m_ast_IndexExpr e = _batt_m_37.data.Index;
            batt_m_checker_ExprRes xr = batt_m_checker_Checker_check_expr(arena, self, (e.x));
            if (self->has_err) {
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            if (!(((xr.typ).is_slice))) {
                batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("indexing requires a slice type"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            batt_m_checker_Type i64_t = batt_m_checker_fn_value_type(arena, (self->i64_id));
            batt_m_checker_ExprRes ir = batt_m_checker_Checker_check_expr_expected(arena, self, (e.index), true, i64_t);
            if (self->has_err) {
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            if (!(batt_m_checker_fn_type_equal(arena, batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (ir.typ)), i64_t))) {
                batt_m_checker_Checker_fail(arena, self, batt_m_ast_expr_pos(arena, (*((e.index)))), BATT_TEXT("slice index must be i64"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            batt_m_checker_Type elem_t = batt_m_checker_fn_value_type(arena, ((xr.typ).type_id));
            if (!(((xr.typ).is_mut))) {
                elem_t = batt_m_checker_Checker_read_only_view(arena, self, (e.pos), elem_t);
                if (self->has_err) {
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
            }
            int64_t d = INT64_C(0);
            if (batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), elem_t)) {
                d = (xr.depth);
            }
            return ((batt_m_checker_ExprRes){ .typ = elem_t, .is_mut = ((xr.typ).is_mut), .depth = d });
            break;
        }
        case batt_m_ast_Expr_tag_Slice: {
            batt_m_ast_SliceExpr e = _batt_m_37.data.Slice;
            batt_m_checker_ExprRes xr = batt_m_checker_Checker_check_expr(arena, self, (e.x));
            if (self->has_err) {
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            bool is_text = ((((!(((xr.typ).is_ptr))) && (!(((xr.typ).is_slice)))) && (((xr.typ).type_id) >= INT64_C(0))) && ((_batt_mut_slice_get_m_checker_NamedType((self->types), batt_m_checker_fn_underlying_id(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ((xr.typ).type_id)), __FILE__, __LINE__).kind) == batt_m_checker_TypeKind_Text));
            if ((!(((xr.typ).is_slice))) && (!(is_text))) {
                batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("slicing requires a slice or text type"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            batt_m_checker_Type i64_t = batt_m_checker_fn_value_type(arena, (self->i64_id));
            {
                batt_m_ast_OptExpr _batt_m_40 = (e.low);
                switch (_batt_m_40.tag) {
                case batt_m_ast_OptExpr_tag_Some: {
                    const batt_m_ast_Expr *lo = _batt_m_40.data.Some;
                    batt_m_checker_ExprRes lr = batt_m_checker_Checker_check_expr_expected(arena, self, lo, true, i64_t);
                    if (self->has_err) {
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                    if (!(batt_m_checker_fn_type_equal(arena, batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (lr.typ)), i64_t))) {
                        batt_m_checker_Checker_fail(arena, self, batt_m_ast_expr_pos(arena, (*(lo))), BATT_TEXT("slice low bound must be i64"));
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                    break;
                }
                case batt_m_ast_OptExpr_tag_None: {
                    break;
                }
                }
            }
            {
                batt_m_ast_OptExpr _batt_m_41 = (e.high);
                switch (_batt_m_41.tag) {
                case batt_m_ast_OptExpr_tag_Some: {
                    const batt_m_ast_Expr *hi = _batt_m_41.data.Some;
                    batt_m_checker_ExprRes hr = batt_m_checker_Checker_check_expr_expected(arena, self, hi, true, i64_t);
                    if (self->has_err) {
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                    if (!(batt_m_checker_fn_type_equal(arena, batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (hr.typ)), i64_t))) {
                        batt_m_checker_Checker_fail(arena, self, batt_m_ast_expr_pos(arena, (*(hi))), BATT_TEXT("slice high bound must be i64"));
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                    break;
                }
                case batt_m_ast_OptExpr_tag_None: {
                    break;
                }
                }
            }
            return ((batt_m_checker_ExprRes){ .typ = (xr.typ), .is_mut = false, .depth = (xr.depth) });
            break;
        }
        case batt_m_ast_Expr_tag_StructLit: {
            batt_m_ast_StructLit e = _batt_m_37.data.StructLit;
            int64_t tid = batt_m_checker_Checker_lookup_type(arena, self, (e.pos), (e.module_name), (e.type_name));
            if (self->has_err) {
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            int64_t u = batt_m_checker_fn_underlying_id(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), tid);
            batt_m_checker_NamedType nt = _batt_mut_slice_get_m_checker_NamedType((self->types), u, __FILE__, __LINE__);
            if ((nt.kind) != batt_m_checker_TypeKind_Struct) {
                batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("type is not a struct"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            batt_mut_slice_bool seen = _batt_new_slice_fill_bool(arena, false, ((int64_t)((nt.fields)).len), __FILE__, __LINE__);
            int64_t max_d = INT64_C(0);
            int64_t i = INT64_C(0);
            while (i < ((int64_t)((e.fields)).len)) {
                batt_m_ast_FieldInit fi = _batt_slice_get_m_ast_FieldInit((e.fields), i, __FILE__, __LINE__);
                int64_t fidx = batt_m_checker_fn_find_field(arena, nt, (fi.name));
                if (fidx < INT64_C(0)) {
                    batt_m_checker_Checker_fail(arena, self, (fi.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("struct '"), (nt.name), BATT_TEXT("' has no field '"), (fi.name), BATT_TEXT("'") }, 5));
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
                if (_batt_mut_slice_get_bool(seen, fidx, __FILE__, __LINE__)) {
                    batt_m_checker_Checker_fail(arena, self, (fi.pos), BATT_TEXT("duplicate field initializer"));
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
                _batt_mut_slice_set_bool(seen, fidx, true, __FILE__, __LINE__);
                batt_m_checker_Type ft = (_batt_slice_get_m_checker_FieldInfo((nt.fields), fidx, __FILE__, __LINE__).typ);
                batt_m_checker_ExprRes vr = batt_m_checker_Checker_check_expr_expected(arena, self, (fi.value), true, ft);
                if (self->has_err) {
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
                if (!(batt_m_checker_fn_type_compatible(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (vr.typ), ft))) {
                    batt_m_checker_Checker_fail(arena, self, (fi.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("field '"), (fi.name), BATT_TEXT("' type mismatch: got "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (vr.typ)), BATT_TEXT(", want "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ft) }, 6));
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
                if (batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ft) && ((vr.depth) > max_d)) {
                    max_d = (vr.depth);
                }
                i = batt_add_i64(i, INT64_C(1));
            }
            int64_t k = INT64_C(0);
            while (k < ((int64_t)((nt.fields)).len)) {
                if (!(_batt_mut_slice_get_bool(seen, k, __FILE__, __LINE__))) {
                    batt_m_checker_Checker_fail(arena, self, (e.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("missing field '"), (_batt_slice_get_m_checker_FieldInfo((nt.fields), k, __FILE__, __LINE__).name), BATT_TEXT("' in struct literal '"), (nt.name), BATT_TEXT("'") }, 5));
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
                k = batt_add_i64(k, INT64_C(1));
            }
            return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_value_type(arena, tid), .is_mut = false, .depth = max_d });
            break;
        }
        case batt_m_ast_Expr_tag_Binary: {
            batt_m_ast_BinaryExpr e = _batt_m_37.data.Binary;
            return batt_m_checker_Checker_check_binary_expr(arena, self, e);
            break;
        }
        case batt_m_ast_Expr_tag_Selector: {
            batt_m_ast_SelectorExpr e = _batt_m_37.data.Selector;
            return batt_m_checker_Checker_check_selector_expr(arena, self, e);
            break;
        }
        case batt_m_ast_Expr_tag_Call: {
            batt_m_ast_CallExpr e = _batt_m_37.data.Call;
            return batt_m_checker_Checker_check_call(arena, self, e);
            break;
        }
        }
    }
}

static batt_m_checker_ExprRes batt_m_checker_Checker_check_selector_expr(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_SelectorExpr e) {
    (void)arena;
    (void)self;
    if (e.mutate) {
        batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("'#' can only be used in an operation or method call"));
        return batt_m_checker_fn_empty_expr_res(arena);
    }
    if (!((e.arrow))) {
        {
            batt_m_ast_Expr _batt_m_42 = (*((e.x)));
            switch (_batt_m_42.tag) {
            case batt_m_ast_Expr_tag_Ident: {
                batt_m_ast_IdentExpr id = _batt_m_42.data.Ident;
                if (batt_m_checker_Checker_lookup_var(arena, self, (id.name)) < INT64_C(0)) {
                    int64_t tid = batt_m_checker_Checker_find_local_declared_type(arena, self, (id.name));
                    int64_t resolved_tid = tid;
                    if ((resolved_tid < INT64_C(0)) && (self->cur_allow_platform)) {
                        resolved_tid = batt_m_checker_Checker_find_platform_type(arena, self, (id.name));
                    }
                    if (resolved_tid >= INT64_C(0)) {
                        batt_m_checker_NamedType nt = _batt_mut_slice_get_m_checker_NamedType((self->types), resolved_tid, __FILE__, __LINE__);
                        if ((nt.kind) == batt_m_checker_TypeKind_IntEnum) {
                            if (batt_m_checker_fn_find_enum_value(arena, nt, (e.name)) < INT64_C(0)) {
                                batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("unknown enum value"));
                                return batt_m_checker_fn_empty_expr_res(arena);
                            }
                            return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_value_type(arena, resolved_tid), .is_mut = false, .depth = INT64_C(0) });
                        }
                        if ((nt.kind) == batt_m_checker_TypeKind_TaggedEnum) {
                            int64_t vidx = batt_m_checker_fn_find_variant(arena, nt, (e.name));
                            if (vidx < INT64_C(0)) {
                                batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("unknown enum variant"));
                                return batt_m_checker_fn_empty_expr_res(arena);
                            }
                            if (_batt_slice_get_m_checker_VariantInfo((nt.variants), vidx, __FILE__, __LINE__).has_payload) {
                                batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("variant requires payload argument"));
                                return batt_m_checker_fn_empty_expr_res(arena);
                            }
                            return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_value_type(arena, resolved_tid), .is_mut = false, .depth = INT64_C(0) });
                        }
                    }
                }
                break;
            }
            case batt_m_ast_Expr_tag_Selector: {
                batt_m_ast_SelectorExpr inner = _batt_m_42.data.Selector;
                if ((!((inner.arrow))) && (!((inner.mutate)))) {
                    {
                        batt_m_ast_Expr _batt_m_43 = (*((inner.x)));
                        switch (_batt_m_43.tag) {
                        case batt_m_ast_Expr_tag_Ident: {
                            batt_m_ast_IdentExpr mod_id = _batt_m_43.data.Ident;
                            int64_t mi = batt_m_checker_Checker_find_use_alias(arena, self, (mod_id.name));
                            if (mi >= INT64_C(0)) {
                                int64_t tid = batt_m_checker_Checker_find_type_in_list(arena, self, (_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), mi, __FILE__, __LINE__).pub_type_ids), (inner.name));
                                if (tid >= INT64_C(0)) {
                                    batt_m_checker_NamedType nt = _batt_mut_slice_get_m_checker_NamedType((self->types), tid, __FILE__, __LINE__);
                                    if ((nt.kind) == batt_m_checker_TypeKind_IntEnum) {
                                        if (batt_m_checker_fn_find_enum_value(arena, nt, (e.name)) < INT64_C(0)) {
                                            batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("unknown enum value"));
                                            return batt_m_checker_fn_empty_expr_res(arena);
                                        }
                                        return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_value_type(arena, tid), .is_mut = false, .depth = INT64_C(0) });
                                    }
                                    if ((nt.kind) == batt_m_checker_TypeKind_TaggedEnum) {
                                        int64_t vidx = batt_m_checker_fn_find_variant(arena, nt, (e.name));
                                        if (vidx < INT64_C(0)) {
                                            batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("unknown enum variant"));
                                            return batt_m_checker_fn_empty_expr_res(arena);
                                        }
                                        if (_batt_slice_get_m_checker_VariantInfo((nt.variants), vidx, __FILE__, __LINE__).has_payload) {
                                            batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("variant requires payload argument"));
                                            return batt_m_checker_fn_empty_expr_res(arena);
                                        }
                                        return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_value_type(arena, tid), .is_mut = false, .depth = INT64_C(0) });
                                    }
                                }
                            }
                            break;
                        }
                        default: {
                            break;
                        }
                        }
                    }
                }
                break;
            }
            default: {
                break;
            }
            }
        }
    }
    batt_m_checker_ExprRes xr = batt_m_checker_Checker_check_expr(arena, self, (e.x));
    if (self->has_err) {
        return batt_m_checker_fn_empty_expr_res(arena);
    }
    if (e.arrow) {
        if (!(((xr.typ).is_ptr))) {
            batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("cannot use '->' on non-pointer type"));
            return batt_m_checker_fn_empty_expr_res(arena);
        }
        int64_t u = batt_m_checker_fn_underlying_id(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ((xr.typ).type_id));
        batt_m_checker_NamedType nt = _batt_mut_slice_get_m_checker_NamedType((self->types), u, __FILE__, __LINE__);
        if ((nt.kind) != batt_m_checker_TypeKind_Struct) {
            batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("pointer target is not a struct"));
            return batt_m_checker_fn_empty_expr_res(arena);
        }
        int64_t fidx = batt_m_checker_fn_find_field(arena, nt, (e.name));
        if (fidx < INT64_C(0)) {
            batt_m_checker_Checker_fail(arena, self, (e.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("struct '"), (nt.name), BATT_TEXT("' has no field '"), (e.name), BATT_TEXT("'") }, 5));
            return batt_m_checker_fn_empty_expr_res(arena);
        }
        batt_m_checker_Type ft = (_batt_slice_get_m_checker_FieldInfo((nt.fields), fidx, __FILE__, __LINE__).typ);
        if (!(((xr.typ).is_mut))) {
            ft = batt_m_checker_Checker_read_only_view(arena, self, (e.pos), ft);
            if (self->has_err) {
                return batt_m_checker_fn_empty_expr_res(arena);
            }
        }
        int64_t d = INT64_C(0);
        if (batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ft)) {
            d = (xr.depth);
        }
        return ((batt_m_checker_ExprRes){ .typ = ft, .is_mut = ((xr.typ).is_mut), .depth = d });
    }
    if ((((xr.typ).is_ptr) || ((xr.typ).is_slice)) || (((xr.typ).type_id) < INT64_C(0))) {
        batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("field access requires struct value or '->'"));
        return batt_m_checker_fn_empty_expr_res(arena);
    }
    int64_t u = batt_m_checker_fn_underlying_id(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ((xr.typ).type_id));
    batt_m_checker_NamedType nt = _batt_mut_slice_get_m_checker_NamedType((self->types), u, __FILE__, __LINE__);
    if ((nt.kind) != batt_m_checker_TypeKind_Struct) {
        batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("type has no fields"));
        return batt_m_checker_fn_empty_expr_res(arena);
    }
    int64_t fidx = batt_m_checker_fn_find_field(arena, nt, (e.name));
    if (fidx < INT64_C(0)) {
        batt_m_checker_Checker_fail(arena, self, (e.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("struct '"), (nt.name), BATT_TEXT("' has no field '"), (e.name), BATT_TEXT("'") }, 5));
        return batt_m_checker_fn_empty_expr_res(arena);
    }
    batt_m_checker_Type ft = (_batt_slice_get_m_checker_FieldInfo((nt.fields), fidx, __FILE__, __LINE__).typ);
    int64_t d = INT64_C(0);
    if (batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ft)) {
        d = (xr.depth);
    }
    return ((batt_m_checker_ExprRes){ .typ = ft, .is_mut = (xr.is_mut), .depth = d });
}

static batt_m_checker_ExprRes batt_m_checker_Checker_check_binary_expr(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_BinaryExpr e) {
    (void)arena;
    (void)self;
    batt_m_checker_Type bool_t = batt_m_checker_fn_value_type(arena, (self->bool_id));
    if (((e.op) == batt_m_token_Kind_And) || ((e.op) == batt_m_token_Kind_Or)) {
        batt_m_checker_ExprRes lr = batt_m_checker_Checker_check_expr_expected(arena, self, (e.left), true, bool_t);
        if (self->has_err) {
            return batt_m_checker_fn_empty_expr_res(arena);
        }
        batt_m_checker_ExprRes rr = batt_m_checker_Checker_check_expr_expected(arena, self, (e.right), true, bool_t);
        if (self->has_err) {
            return batt_m_checker_fn_empty_expr_res(arena);
        }
        if ((!(batt_m_checker_fn_type_equal(arena, batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (lr.typ)), bool_t))) || (!(batt_m_checker_fn_type_equal(arena, batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (rr.typ)), bool_t)))) {
            batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("logical operator requires bool operands"));
            return batt_m_checker_fn_empty_expr_res(arena);
        }
        return ((batt_m_checker_ExprRes){ .typ = bool_t, .is_mut = false, .depth = INT64_C(0) });
    }
    batt_m_checker_ExprRes lr = batt_m_checker_Checker_check_expr(arena, self, (e.left));
    if (self->has_err) {
        return batt_m_checker_fn_empty_expr_res(arena);
    }
    batt_m_checker_ExprRes rr = batt_m_checker_Checker_check_expr_expected(arena, self, (e.right), true, (lr.typ));
    if (self->has_err) {
        return batt_m_checker_fn_empty_expr_res(arena);
    }
    batt_m_checker_Type lu = batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (lr.typ));
    batt_m_checker_Type ru = batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (rr.typ));
    if (!(batt_m_checker_fn_type_equal(arena, lu, ru))) {
        batt_m_checker_Checker_fail(arena, self, (e.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("binary operator operand type mismatch: "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (lr.typ)), BATT_TEXT(" vs "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (rr.typ)) }, 4));
        return batt_m_checker_fn_empty_expr_res(arena);
    }
    if ((((((e.op) == batt_m_token_Kind_Plus) || ((e.op) == batt_m_token_Kind_Minus)) || ((e.op) == batt_m_token_Kind_Star)) || ((e.op) == batt_m_token_Kind_Slash)) || ((e.op) == batt_m_token_Kind_Percent)) {
        if (!(batt_m_checker_fn_type_is_int(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), lu))) {
            batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("arithmetic operator requires integer operands"));
            return batt_m_checker_fn_empty_expr_res(arena);
        }
        return ((batt_m_checker_ExprRes){ .typ = lu, .is_mut = false, .depth = INT64_C(0) });
    }
    if (((((e.op) == batt_m_token_Kind_Lt) || ((e.op) == batt_m_token_Kind_Le)) || ((e.op) == batt_m_token_Kind_Gt)) || ((e.op) == batt_m_token_Kind_Ge)) {
        if (!(batt_m_checker_fn_type_is_int(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), lu))) {
            batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("ordering operator requires integer operands"));
            return batt_m_checker_fn_empty_expr_res(arena);
        }
        return ((batt_m_checker_ExprRes){ .typ = bool_t, .is_mut = false, .depth = INT64_C(0) });
    }
    if (((e.op) == batt_m_token_Kind_Eq) || ((e.op) == batt_m_token_Kind_Neq)) {
        if (((lu.is_ptr) || (lu.is_slice)) || ((lu.type_id) < INT64_C(0))) {
            batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("operator == / != not supported for this type"));
            return batt_m_checker_fn_empty_expr_res(arena);
        }
        batt_m_checker_TypeKind k = (_batt_mut_slice_get_m_checker_NamedType((self->types), (lu.type_id), __FILE__, __LINE__).kind);
        if ((((k != batt_m_checker_TypeKind_Bool) && (k != batt_m_checker_TypeKind_U8)) && (k != batt_m_checker_TypeKind_I64)) && (k != batt_m_checker_TypeKind_IntEnum)) {
            batt_m_checker_Checker_fail(arena, self, (e.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("operator == is not supported for type "), (_batt_mut_slice_get_m_checker_NamedType((self->types), (lu.type_id), __FILE__, __LINE__).name) }, 2));
            return batt_m_checker_fn_empty_expr_res(arena);
        }
        return ((batt_m_checker_ExprRes){ .typ = bool_t, .is_mut = false, .depth = INT64_C(0) });
    }
    batt_m_checker_Checker_fail(arena, self, (e.pos), BATT_TEXT("unsupported binary operator"));
    return batt_m_checker_fn_empty_expr_res(arena);
}

static void batt_m_checker_Checker_check_call_args(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_CallExpr call, batt_m_checker_ResolvedSig sig) {
    (void)arena;
    (void)self;
    if ((call.has_semi) != (sig.has_semi)) {
        if (sig.has_semi) {
            batt_m_checker_Checker_fail(arena, self, (call.pos), BATT_TEXT("call requires ';' to separate effect arguments"));
        } else {
            batt_m_checker_Checker_fail(arena, self, (call.pos), BATT_TEXT("unexpected ';' in pure call"));
        }
        return;
    }
    if (((int64_t)((call.effect_args)).len) != ((int64_t)((sig.effect_params)).len)) {
        batt_m_checker_Checker_fail(arena, self, (call.pos), BATT_TEXT("wrong number of effect arguments"));
        return;
    }
    if (((int64_t)((call.pure_args)).len) != ((int64_t)((sig.pure_params)).len)) {
        batt_m_checker_Checker_fail(arena, self, (call.pos), BATT_TEXT("wrong number of arguments"));
        return;
    }
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((call.effect_args)).len)) {
        batt_m_ast_CallArg arg = _batt_slice_get_m_ast_CallArg((call.effect_args), i, __FILE__, __LINE__);
        batt_m_checker_Type pt = _batt_slice_get_m_checker_Type((sig.effect_params), i, __FILE__, __LINE__);
        bool needs_hash = batt_m_checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), pt);
        if (needs_hash && (!((arg.mutate)))) {
            batt_m_checker_Checker_fail(arena, self, (arg.pos), BATT_TEXT("mutable effect argument requires '#' at call site"));
            return;
        }
        if ((!(needs_hash)) && (arg.mutate)) {
            batt_m_checker_Checker_fail(arena, self, (arg.pos), BATT_TEXT("effect argument cannot use '#' for non-mutable parameter"));
            return;
        }
        batt_m_checker_ExprRes r = batt_m_checker_Checker_check_expr_expected(arena, self, (arg.expr), true, pt);
        if (self->has_err) {
            return;
        }
        if (!(batt_m_checker_fn_type_compatible(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (r.typ), pt))) {
            batt_m_checker_Checker_fail(arena, self, (arg.pos), BATT_TEXT("effect argument type mismatch"));
            return;
        }
        batt_m_checker_Checker_mark_eff_used(arena, self, (arg.expr));
        i = batt_add_i64(i, INT64_C(1));
    }
    int64_t j = INT64_C(0);
    while (j < ((int64_t)((call.pure_args)).len)) {
        batt_m_ast_CallArg arg = _batt_slice_get_m_ast_CallArg((call.pure_args), j, __FILE__, __LINE__);
        batt_m_checker_Type pt = _batt_slice_get_m_checker_Type((sig.pure_params), j, __FILE__, __LINE__);
        bool needs_hash = batt_m_checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), pt);
        if (needs_hash && (!((arg.mutate)))) {
            batt_m_checker_Checker_fail(arena, self, (arg.pos), BATT_TEXT("mutable argument requires '#' at call site"));
            return;
        }
        if ((!(needs_hash)) && (arg.mutate)) {
            batt_m_checker_Checker_fail(arena, self, (arg.pos), BATT_TEXT("argument cannot use '#' for non-mutable parameter"));
            return;
        }
        batt_m_checker_ExprRes r = batt_m_checker_Checker_check_expr_expected(arena, self, (arg.expr), true, pt);
        if (self->has_err) {
            return;
        }
        if (!(batt_m_checker_fn_type_compatible(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (r.typ), pt))) {
            batt_m_checker_Checker_fail(arena, self, (arg.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("argument type mismatch: got "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (r.typ)), BATT_TEXT(", want "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), pt) }, 4));
            return;
        }
        if (((((self->arena_depth) > INT64_C(0)) && needs_hash) && ((r.depth) < (self->arena_depth))) && batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), batt_m_checker_fn_value_type(arena, (pt.type_id)))) {
            batt_m_checker_Checker_fail(arena, self, (arg.pos), BATT_TEXT("cannot pass outer mutable argument containing references into a call inside an 'arena' block"));
            return;
        }
        j = batt_add_i64(j, INT64_C(1));
    }
}

static batt_m_checker_ExprRes batt_m_checker_Checker_check_variant_call(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_CallExpr call, int64_t tid, batt_text vname) {
    (void)arena;
    (void)self;
    batt_m_checker_NamedType nt = _batt_mut_slice_get_m_checker_NamedType((self->types), tid, __FILE__, __LINE__);
    int64_t vidx = batt_m_checker_fn_find_variant(arena, nt, vname);
    if (vidx < INT64_C(0)) {
        batt_m_checker_Checker_fail(arena, self, (call.pos), BATT_TEXT("unknown enum variant"));
        return batt_m_checker_fn_empty_expr_res(arena);
    }
    batt_m_checker_VariantInfo vi = _batt_slice_get_m_checker_VariantInfo((nt.variants), vidx, __FILE__, __LINE__);
    if (!((vi.has_payload))) {
        batt_m_checker_Checker_fail(arena, self, (call.pos), BATT_TEXT("variant takes no payload"));
        return batt_m_checker_fn_empty_expr_res(arena);
    }
    if (((call.has_semi) || (((int64_t)((call.effect_args)).len) != INT64_C(0))) || (((int64_t)((call.pure_args)).len) != INT64_C(1))) {
        batt_m_checker_Checker_fail(arena, self, (call.pos), BATT_TEXT("variant constructor requires exactly 1 argument"));
        return batt_m_checker_fn_empty_expr_res(arena);
    }
    batt_m_ast_CallArg arg = _batt_slice_get_m_ast_CallArg((call.pure_args), INT64_C(0), __FILE__, __LINE__);
    bool needs_hash = batt_m_checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (vi.payload));
    if (needs_hash && (!((arg.mutate)))) {
        batt_m_checker_Checker_fail(arena, self, (arg.pos), BATT_TEXT("mutable payload requires '#'"));
        return batt_m_checker_fn_empty_expr_res(arena);
    }
    if ((!(needs_hash)) && (arg.mutate)) {
        batt_m_checker_Checker_fail(arena, self, (arg.pos), BATT_TEXT("unexpected '#' on non-mutable payload"));
        return batt_m_checker_fn_empty_expr_res(arena);
    }
    batt_m_checker_ExprRes r = batt_m_checker_Checker_check_expr_expected(arena, self, (arg.expr), true, (vi.payload));
    if (self->has_err) {
        return batt_m_checker_fn_empty_expr_res(arena);
    }
    if (!(batt_m_checker_fn_type_compatible(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (r.typ), (vi.payload)))) {
        batt_m_checker_Checker_fail(arena, self, (arg.pos), BATT_TEXT("variant payload type mismatch"));
        return batt_m_checker_fn_empty_expr_res(arena);
    }
    batt_m_checker_Type res_t = batt_m_checker_fn_value_type(arena, tid);
    int64_t d = (r.depth);
    if (!(batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), res_t))) {
        d = INT64_C(0);
    }
    return ((batt_m_checker_ExprRes){ .typ = res_t, .is_mut = false, .depth = d });
}

static batt_m_checker_ExprRes batt_m_checker_Checker_check_call(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_CallExpr call) {
    (void)arena;
    (void)self;
    {
        batt_m_ast_Expr _batt_m_44 = (*((call.callee)));
        switch (_batt_m_44.tag) {
        case batt_m_ast_Expr_tag_Ident: {
            batt_m_ast_IdentExpr id = _batt_m_44.data.Ident;
            int64_t fid = batt_neg_i64(INT64_C(1));
            if ((self->cur_mod_idx) >= INT64_C(0)) {
                fid = batt_m_checker_Checker_find_func_in_list(arena, self, (_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), (self->cur_mod_idx), __FILE__, __LINE__).all_func_ids), (id.name));
            } else {
                fid = batt_m_checker_Checker_find_func_in_list(arena, self, _batt_as_ro_slice_i64(_batt_mut_slice_sub_i64((self->main_func_ids), INT64_C(0), true, (self->main_func_cnt), __FILE__, __LINE__)), (id.name));
            }
            if (fid < INT64_C(0)) {
                batt_m_checker_Checker_fail(arena, self, (id.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined function '"), (id.name), BATT_TEXT("'") }, 3));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            batt_m_checker_FuncInfo fi = _batt_mut_slice_get_m_checker_FuncInfo((self->funcs), fid, __FILE__, __LINE__);
            if ((self->in_contract) && ((fi.sig).has_semi)) {
                batt_m_checker_Checker_fail(arena, self, (id.pos), BATT_TEXT("effectful function cannot be called inside a contract"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            batt_m_checker_Checker_check_call_args(arena, self, call, (fi.sig));
            if (self->has_err) {
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            if (!(((fi.sig).has_return))) {
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            int64_t d = INT64_C(0);
            if (batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ((fi.sig).return_type))) {
                d = (self->arena_depth);
            }
            return ((batt_m_checker_ExprRes){ .typ = ((fi.sig).return_type), .is_mut = false, .depth = d });
            break;
        }
        case batt_m_ast_Expr_tag_Selector: {
            batt_m_ast_SelectorExpr sel = _batt_m_44.data.Selector;
            if ((!((sel.arrow))) && (!((sel.mutate)))) {
                {
                    batt_m_ast_Expr _batt_m_45 = (*((sel.x)));
                    switch (_batt_m_45.tag) {
                    case batt_m_ast_Expr_tag_Ident: {
                        batt_m_ast_IdentExpr id = _batt_m_45.data.Ident;
                        if (batt_m_checker_Checker_lookup_var(arena, self, (id.name)) < INT64_C(0)) {
                            int64_t mi = batt_m_checker_Checker_find_use_alias(arena, self, (id.name));
                            if (mi >= INT64_C(0)) {
                                int64_t fid = batt_m_checker_Checker_find_func_in_list(arena, self, (_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), mi, __FILE__, __LINE__).pub_func_ids), (sel.name));
                                if (fid < INT64_C(0)) {
                                    batt_m_checker_Checker_fail(arena, self, (sel.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), (_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), mi, __FILE__, __LINE__).name), BATT_TEXT("' has no public function '"), (sel.name), BATT_TEXT("'") }, 5));
                                    return batt_m_checker_fn_empty_expr_res(arena);
                                }
                                batt_m_checker_FuncInfo fi = _batt_mut_slice_get_m_checker_FuncInfo((self->funcs), fid, __FILE__, __LINE__);
                                if ((self->in_contract) && ((fi.sig).has_semi)) {
                                    batt_m_checker_Checker_fail(arena, self, (sel.pos), BATT_TEXT("effectful function cannot be called inside a contract"));
                                    return batt_m_checker_fn_empty_expr_res(arena);
                                }
                                batt_m_checker_Checker_check_call_args(arena, self, call, (fi.sig));
                                if (self->has_err) {
                                    return batt_m_checker_fn_empty_expr_res(arena);
                                }
                                if (!(((fi.sig).has_return))) {
                                    return batt_m_checker_fn_empty_expr_res(arena);
                                }
                                int64_t d = INT64_C(0);
                                if (batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ((fi.sig).return_type))) {
                                    d = (self->arena_depth);
                                }
                                return ((batt_m_checker_ExprRes){ .typ = ((fi.sig).return_type), .is_mut = false, .depth = d });
                            }
                            int64_t tid = batt_m_checker_Checker_find_local_declared_type(arena, self, (id.name));
                            if ((tid < INT64_C(0)) && (self->cur_allow_platform)) {
                                tid = batt_m_checker_Checker_find_platform_type(arena, self, (id.name));
                            }
                            if ((tid >= INT64_C(0)) && ((_batt_mut_slice_get_m_checker_NamedType((self->types), tid, __FILE__, __LINE__).kind) == batt_m_checker_TypeKind_TaggedEnum)) {
                                return batt_m_checker_Checker_check_variant_call(arena, self, call, tid, (sel.name));
                            }
                        }
                        break;
                    }
                    case batt_m_ast_Expr_tag_Selector: {
                        batt_m_ast_SelectorExpr inner = _batt_m_45.data.Selector;
                        if ((!((inner.arrow))) && (!((inner.mutate)))) {
                            {
                                batt_m_ast_Expr _batt_m_46 = (*((inner.x)));
                                switch (_batt_m_46.tag) {
                                case batt_m_ast_Expr_tag_Ident: {
                                    batt_m_ast_IdentExpr mod_id = _batt_m_46.data.Ident;
                                    int64_t mi = batt_m_checker_Checker_find_use_alias(arena, self, (mod_id.name));
                                    if (mi >= INT64_C(0)) {
                                        int64_t tid = batt_m_checker_Checker_find_type_in_list(arena, self, (_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), mi, __FILE__, __LINE__).pub_type_ids), (inner.name));
                                        if ((tid >= INT64_C(0)) && ((_batt_mut_slice_get_m_checker_NamedType((self->types), tid, __FILE__, __LINE__).kind) == batt_m_checker_TypeKind_TaggedEnum)) {
                                            return batt_m_checker_Checker_check_variant_call(arena, self, call, tid, (sel.name));
                                        }
                                    }
                                    break;
                                }
                                default: {
                                    break;
                                }
                                }
                            }
                        }
                        break;
                    }
                    default: {
                        break;
                    }
                    }
                }
            }
            batt_m_checker_ExprRes recv = batt_m_checker_Checker_check_expr(arena, self, (sel.x));
            if (self->has_err) {
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            if ((recv.typ).is_slice) {
                if (sel.arrow) {
                    batt_m_checker_Checker_fail(arena, self, (sel.pos), BATT_TEXT("cannot use '->' on slice type"));
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
                if (batt_text_eq((sel.name), BATT_TEXT("len")) && (!((sel.mutate)))) {
                    if (((call.has_semi) || (((int64_t)((call.effect_args)).len) != INT64_C(0))) || (((int64_t)((call.pure_args)).len) != INT64_C(0))) {
                        batt_m_checker_Checker_fail(arena, self, (call.pos), BATT_TEXT("slice .len() takes no arguments"));
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                    return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_value_type(arena, (self->i64_id)), .is_mut = false, .depth = INT64_C(0) });
                }
                if ((batt_text_eq((sel.name), BATT_TEXT("to_text")) && (!((sel.mutate)))) && ((_batt_mut_slice_get_m_checker_NamedType((self->types), batt_m_checker_fn_underlying_id(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ((recv.typ).type_id)), __FILE__, __LINE__).kind) == batt_m_checker_TypeKind_U8)) {
                    if (((call.has_semi) || (((int64_t)((call.effect_args)).len) != INT64_C(0))) || (((int64_t)((call.pure_args)).len) != INT64_C(0))) {
                        batt_m_checker_Checker_fail(arena, self, (call.pos), BATT_TEXT("u8[].to_text() takes no arguments"));
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                    return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_value_type(arena, (self->text_id)), .is_mut = false, .depth = (self->arena_depth) });
                }
                if (batt_text_eq((sel.name), BATT_TEXT("inspect"))) {
                    if (sel.mutate) {
                        batt_m_checker_Checker_fail(arena, self, (sel.pos), BATT_TEXT("non-mutating operation cannot be called with '#'"));
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                    if (self->in_contract) {
                        batt_m_checker_Checker_fail(arena, self, (sel.pos), BATT_TEXT("'.inspect()' is not allowed inside a contract"));
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                    if (((call.has_semi) || (((int64_t)((call.effect_args)).len) != INT64_C(0))) || (((int64_t)((call.pure_args)).len) != INT64_C(0))) {
                        batt_m_checker_Checker_fail(arena, self, (call.pos), BATT_TEXT("'.inspect()' takes no arguments"));
                        return batt_m_checker_fn_empty_expr_res(arena);
                    }
                    return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_value_type(arena, (self->text_id)), .is_mut = false, .depth = (self->arena_depth) });
                }
                batt_m_checker_Checker_fail(arena, self, (sel.pos), BATT_TEXT("unknown slice operation"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            int64_t target_tid = batt_neg_i64(INT64_C(1));
            bool can_mutate = false;
            if (sel.arrow) {
                if (!(((recv.typ).is_ptr))) {
                    batt_m_checker_Checker_fail(arena, self, (sel.pos), BATT_TEXT("cannot use '->' on non-pointer type"));
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
                target_tid = ((recv.typ).type_id);
                can_mutate = ((recv.typ).is_mut);
            } else {
                if ((recv.typ).is_ptr) {
                    batt_m_checker_Checker_fail(arena, self, (sel.pos), BATT_TEXT("direct selection on pointer type requires '->'"));
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
                target_tid = batt_m_checker_fn_underlying_id(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ((recv.typ).type_id));
                can_mutate = (recv.is_mut);
            }
            batt_m_checker_NamedType nt = _batt_mut_slice_get_m_checker_NamedType((self->types), target_tid, __FILE__, __LINE__);
            if (batt_text_eq((sel.name), BATT_TEXT("inspect"))) {
                if (sel.mutate) {
                    batt_m_checker_Checker_fail(arena, self, (sel.pos), BATT_TEXT("non-mutating operation cannot be called with '#'"));
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
                if (self->in_contract) {
                    batt_m_checker_Checker_fail(arena, self, (sel.pos), BATT_TEXT("'.inspect()' is not allowed inside a contract"));
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
                if (((nt.kind) == batt_m_checker_TypeKind_Effect) || ((nt.kind) == batt_m_checker_TypeKind_Opaque)) {
                    batt_m_checker_Checker_fail(arena, self, (sel.pos), BATT_TEXT("'.inspect()' is not supported for opaque or effect types"));
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
                if (((call.has_semi) || (((int64_t)((call.effect_args)).len) != INT64_C(0))) || (((int64_t)((call.pure_args)).len) != INT64_C(0))) {
                    batt_m_checker_Checker_fail(arena, self, (call.pos), BATT_TEXT("'.inspect()' takes no arguments"));
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
                return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_value_type(arena, (self->text_id)), .is_mut = false, .depth = (self->arena_depth) });
            }
            if ((self->in_contract) && ((nt.kind) == batt_m_checker_TypeKind_Effect)) {
                batt_m_checker_Checker_fail(arena, self, (sel.pos), BATT_TEXT("effect operation cannot be called inside a contract"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            int64_t op_idx = batt_m_checker_fn_find_op(arena, nt, (sel.name));
            if (op_idx < INT64_C(0)) {
                batt_m_checker_Checker_fail(arena, self, (sel.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("type '"), (nt.name), BATT_TEXT("' has no operation '"), (sel.name), BATT_TEXT("'") }, 5));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            batt_m_checker_OpInfo op = _batt_slice_get_m_checker_OpInfo((nt.ops), op_idx, __FILE__, __LINE__);
            if ((op.func_id) >= INT64_C(0)) {
                batt_m_checker_FuncInfo mfi = _batt_mut_slice_get_m_checker_FuncInfo((self->funcs), (op.func_id), __FILE__, __LINE__);
                bool same_mod = false;
                if (((self->cur_mod_idx) >= INT64_C(0)) && batt_text_eq((_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), (self->cur_mod_idx), __FILE__, __LINE__).name), (mfi.module_name))) {
                    same_mod = true;
                }
                if (((batt_text_len((mfi.module_name)) > INT64_C(0)) && (!(same_mod))) && (!((mfi.is_public)))) {
                    batt_m_checker_Checker_fail(arena, self, (sel.pos), BATT_TEXT("method is not public"));
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
                if ((self->in_contract) && ((op.sig).has_semi)) {
                    batt_m_checker_Checker_fail(arena, self, (sel.pos), BATT_TEXT("effectful method cannot be called inside a contract"));
                    return batt_m_checker_fn_empty_expr_res(arena);
                }
            }
            if ((op.mutate) && (!((sel.mutate)))) {
                batt_m_checker_Checker_fail(arena, self, (sel.pos), BATT_TEXT("mutating operation requires '#' at call site"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            if ((!((op.mutate))) && (sel.mutate)) {
                batt_m_checker_Checker_fail(arena, self, (sel.pos), BATT_TEXT("non-mutating operation cannot be called with '#'"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            if ((op.mutate) && (!(can_mutate))) {
                batt_m_checker_Checker_fail(arena, self, (sel.pos), BATT_TEXT("receiver is not mutable"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            if ((((((self->arena_depth) > INT64_C(0)) && (op.mutate)) && ((nt.kind) != batt_m_checker_TypeKind_Effect)) && ((recv.depth) < (self->arena_depth))) && batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), batt_m_checker_fn_value_type(arena, target_tid))) {
                batt_m_checker_Checker_fail(arena, self, (sel.pos), BATT_TEXT("cannot call mutating method on outer receiver containing references inside an 'arena' block"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            batt_m_checker_Checker_check_call_args(arena, self, call, (op.sig));
            if (self->has_err) {
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            if ((nt.kind) == batt_m_checker_TypeKind_Effect) {
                batt_m_checker_Checker_mark_eff_used(arena, self, (sel.x));
            }
            if (!(((op.sig).has_return))) {
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            int64_t d = INT64_C(0);
            if (batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ((op.sig).return_type))) {
                d = (self->arena_depth);
            }
            return ((batt_m_checker_ExprRes){ .typ = ((op.sig).return_type), .is_mut = false, .depth = d });
            break;
        }
        default: {
            batt_m_checker_Checker_fail(arena, self, (call.pos), BATT_TEXT("expression is not callable"));
            return batt_m_checker_fn_empty_expr_res(arena);
            break;
        }
        }
    }
}

static bool batt_m_checker_fn_ends_with_terminating(batt_arena *arena, batt_slice_m_ast_Stmt stmts) {
    (void)arena;
    if (((int64_t)(stmts).len) == INT64_C(0)) {
        return false;
    }
    batt_m_ast_Stmt last = _batt_slice_get_m_ast_Stmt(stmts, batt_sub_i64(((int64_t)(stmts).len), INT64_C(1)), __FILE__, __LINE__);
    {
        batt_m_ast_Stmt _batt_m_47 = last;
        switch (_batt_m_47.tag) {
        case batt_m_ast_Stmt_tag_Return: {
            return true;
            break;
        }
        case batt_m_ast_Stmt_tag_If: {
            batt_m_ast_IfStmt x = _batt_m_47.data.If;
            if (!(batt_m_checker_fn_ends_with_terminating(arena, ((x.then_block)->stmts)))) {
                return false;
            }
            {
                batt_m_ast_ElseBranch _batt_m_48 = (x.else_branch);
                switch (_batt_m_48.tag) {
                case batt_m_ast_ElseBranch_tag_None: {
                    return false;
                    break;
                }
                case batt_m_ast_ElseBranch_tag_ElseBlock: {
                    const batt_m_ast_Block *eb = _batt_m_48.data.ElseBlock;
                    return batt_m_checker_fn_ends_with_terminating(arena, (eb->stmts));
                    break;
                }
                case batt_m_ast_ElseBranch_tag_ElseIf: {
                    const batt_m_ast_IfStmt *ei = _batt_m_48.data.ElseIf;
                    batt_slice_m_ast_Stmt s = _batt_as_ro_slice_m_ast_Stmt(_batt_new_slice_copy_m_ast_Stmt(arena, (const batt_m_ast_Stmt[]){ ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_If, .data = { .If = (*(ei)) } }) }, 1));
                    return batt_m_checker_fn_ends_with_terminating(arena, s);
                    break;
                }
                case batt_m_ast_ElseBranch_tag_ElseIfLet: {
                    const batt_m_ast_IfLetStmt *eil = _batt_m_48.data.ElseIfLet;
                    batt_slice_m_ast_Stmt s = _batt_as_ro_slice_m_ast_Stmt(_batt_new_slice_copy_m_ast_Stmt(arena, (const batt_m_ast_Stmt[]){ ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_IfLet, .data = { .IfLet = (*(eil)) } }) }, 1));
                    return batt_m_checker_fn_ends_with_terminating(arena, s);
                    break;
                }
                }
            }
            break;
        }
        case batt_m_ast_Stmt_tag_IfLet: {
            batt_m_ast_IfLetStmt x = _batt_m_47.data.IfLet;
            if (!(batt_m_checker_fn_ends_with_terminating(arena, ((x.then_block)->stmts)))) {
                return false;
            }
            {
                batt_m_ast_ElseBranch _batt_m_49 = (x.else_branch);
                switch (_batt_m_49.tag) {
                case batt_m_ast_ElseBranch_tag_None: {
                    return false;
                    break;
                }
                case batt_m_ast_ElseBranch_tag_ElseBlock: {
                    const batt_m_ast_Block *eb = _batt_m_49.data.ElseBlock;
                    return batt_m_checker_fn_ends_with_terminating(arena, (eb->stmts));
                    break;
                }
                case batt_m_ast_ElseBranch_tag_ElseIf: {
                    const batt_m_ast_IfStmt *ei = _batt_m_49.data.ElseIf;
                    batt_slice_m_ast_Stmt s = _batt_as_ro_slice_m_ast_Stmt(_batt_new_slice_copy_m_ast_Stmt(arena, (const batt_m_ast_Stmt[]){ ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_If, .data = { .If = (*(ei)) } }) }, 1));
                    return batt_m_checker_fn_ends_with_terminating(arena, s);
                    break;
                }
                case batt_m_ast_ElseBranch_tag_ElseIfLet: {
                    const batt_m_ast_IfLetStmt *eil = _batt_m_49.data.ElseIfLet;
                    batt_slice_m_ast_Stmt s = _batt_as_ro_slice_m_ast_Stmt(_batt_new_slice_copy_m_ast_Stmt(arena, (const batt_m_ast_Stmt[]){ ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_IfLet, .data = { .IfLet = (*(eil)) } }) }, 1));
                    return batt_m_checker_fn_ends_with_terminating(arena, s);
                    break;
                }
                }
            }
            break;
        }
        case batt_m_ast_Stmt_tag_Match: {
            batt_m_ast_MatchStmt x = _batt_m_47.data.Match;
            if (((int64_t)((x.arms)).len) == INT64_C(0)) {
                return false;
            }
            int64_t i = INT64_C(0);
            while (i < ((int64_t)((x.arms)).len)) {
                if (!(batt_m_checker_fn_ends_with_terminating(arena, ((_batt_slice_get_m_ast_MatchArm((x.arms), i, __FILE__, __LINE__).body)->stmts)))) {
                    return false;
                }
                i = batt_add_i64(i, INT64_C(1));
            }
            return true;
            break;
        }
        case batt_m_ast_Stmt_tag_Arena: {
            batt_m_ast_ArenaStmt x = _batt_m_47.data.Arena;
            return batt_m_checker_fn_ends_with_terminating(arena, ((x.body)->stmts));
            break;
        }
        default: {
            return false;
            break;
        }
        }
    }
}

static bool batt_m_checker_fn_ends_with_diverging(batt_arena *arena, batt_slice_m_ast_Stmt stmts) {
    (void)arena;
    if (((int64_t)(stmts).len) == INT64_C(0)) {
        return false;
    }
    batt_m_ast_Stmt last = _batt_slice_get_m_ast_Stmt(stmts, batt_sub_i64(((int64_t)(stmts).len), INT64_C(1)), __FILE__, __LINE__);
    {
        batt_m_ast_Stmt _batt_m_50 = last;
        switch (_batt_m_50.tag) {
        case batt_m_ast_Stmt_tag_Return:
        case batt_m_ast_Stmt_tag_Break:
        case batt_m_ast_Stmt_tag_Continue: {
            return true;
            break;
        }
        case batt_m_ast_Stmt_tag_If: {
            batt_m_ast_IfStmt x = _batt_m_50.data.If;
            if (!(batt_m_checker_fn_ends_with_diverging(arena, ((x.then_block)->stmts)))) {
                return false;
            }
            {
                batt_m_ast_ElseBranch _batt_m_51 = (x.else_branch);
                switch (_batt_m_51.tag) {
                case batt_m_ast_ElseBranch_tag_None: {
                    return false;
                    break;
                }
                case batt_m_ast_ElseBranch_tag_ElseBlock: {
                    const batt_m_ast_Block *eb = _batt_m_51.data.ElseBlock;
                    return batt_m_checker_fn_ends_with_diverging(arena, (eb->stmts));
                    break;
                }
                case batt_m_ast_ElseBranch_tag_ElseIf: {
                    const batt_m_ast_IfStmt *ei = _batt_m_51.data.ElseIf;
                    batt_slice_m_ast_Stmt s = _batt_as_ro_slice_m_ast_Stmt(_batt_new_slice_copy_m_ast_Stmt(arena, (const batt_m_ast_Stmt[]){ ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_If, .data = { .If = (*(ei)) } }) }, 1));
                    return batt_m_checker_fn_ends_with_diverging(arena, s);
                    break;
                }
                case batt_m_ast_ElseBranch_tag_ElseIfLet: {
                    const batt_m_ast_IfLetStmt *eil = _batt_m_51.data.ElseIfLet;
                    batt_slice_m_ast_Stmt s = _batt_as_ro_slice_m_ast_Stmt(_batt_new_slice_copy_m_ast_Stmt(arena, (const batt_m_ast_Stmt[]){ ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_IfLet, .data = { .IfLet = (*(eil)) } }) }, 1));
                    return batt_m_checker_fn_ends_with_diverging(arena, s);
                    break;
                }
                }
            }
            break;
        }
        case batt_m_ast_Stmt_tag_IfLet: {
            batt_m_ast_IfLetStmt x = _batt_m_50.data.IfLet;
            if (!(batt_m_checker_fn_ends_with_diverging(arena, ((x.then_block)->stmts)))) {
                return false;
            }
            {
                batt_m_ast_ElseBranch _batt_m_52 = (x.else_branch);
                switch (_batt_m_52.tag) {
                case batt_m_ast_ElseBranch_tag_None: {
                    return false;
                    break;
                }
                case batt_m_ast_ElseBranch_tag_ElseBlock: {
                    const batt_m_ast_Block *eb = _batt_m_52.data.ElseBlock;
                    return batt_m_checker_fn_ends_with_diverging(arena, (eb->stmts));
                    break;
                }
                case batt_m_ast_ElseBranch_tag_ElseIf: {
                    const batt_m_ast_IfStmt *ei = _batt_m_52.data.ElseIf;
                    batt_slice_m_ast_Stmt s = _batt_as_ro_slice_m_ast_Stmt(_batt_new_slice_copy_m_ast_Stmt(arena, (const batt_m_ast_Stmt[]){ ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_If, .data = { .If = (*(ei)) } }) }, 1));
                    return batt_m_checker_fn_ends_with_diverging(arena, s);
                    break;
                }
                case batt_m_ast_ElseBranch_tag_ElseIfLet: {
                    const batt_m_ast_IfLetStmt *eil = _batt_m_52.data.ElseIfLet;
                    batt_slice_m_ast_Stmt s = _batt_as_ro_slice_m_ast_Stmt(_batt_new_slice_copy_m_ast_Stmt(arena, (const batt_m_ast_Stmt[]){ ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_IfLet, .data = { .IfLet = (*(eil)) } }) }, 1));
                    return batt_m_checker_fn_ends_with_diverging(arena, s);
                    break;
                }
                }
            }
            break;
        }
        case batt_m_ast_Stmt_tag_Match: {
            batt_m_ast_MatchStmt x = _batt_m_50.data.Match;
            if (((int64_t)((x.arms)).len) == INT64_C(0)) {
                return false;
            }
            int64_t i = INT64_C(0);
            while (i < ((int64_t)((x.arms)).len)) {
                if (!(batt_m_checker_fn_ends_with_diverging(arena, ((_batt_slice_get_m_ast_MatchArm((x.arms), i, __FILE__, __LINE__).body)->stmts)))) {
                    return false;
                }
                i = batt_add_i64(i, INT64_C(1));
            }
            return true;
            break;
        }
        case batt_m_ast_Stmt_tag_Arena: {
            batt_m_ast_ArenaStmt x = _batt_m_50.data.Arena;
            return batt_m_checker_fn_ends_with_diverging(arena, ((x.body)->stmts));
            break;
        }
        default: {
            return false;
            break;
        }
        }
    }
}

static void batt_m_checker_Checker_check_func_body(batt_arena *arena, batt_m_checker_Checker *self, int64_t fid) {
    (void)arena;
    (void)self;
    batt_m_checker_FuncInfo fi = _batt_mut_slice_get_m_checker_FuncInfo((self->funcs), fid, __FILE__, __LINE__);
    self->cur_func_id = fid;
    if ((fi.recv_type_id) >= INT64_C(0)) {
        self->has_method_self = true;
        self->cur_method_self = ((batt_m_checker_Type){ .is_ptr = true, .is_slice = false, .is_mut = (fi.recv_mutate), .type_id = (fi.recv_type_id) });
    } else {
        self->has_method_self = false;
        self->cur_method_self = batt_m_checker_fn_void_type(arena);
    }
    self->var_cnt = INT64_C(0);
    self->scope_level = INT64_C(0);
    self->eff_cnt = INT64_C(0);
    self->loop_depth = INT64_C(0);
    self->arena_depth = INT64_C(0);
    batt_m_checker_Checker_push_scope(arena, self);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((((fi.decl).sig).effect_params)).len)) {
        batt_m_ast_Param p = _batt_slice_get_m_ast_Param((((fi.decl).sig).effect_params), i, __FILE__, __LINE__);
        if (!(batt_text_eq((p.name), BATT_TEXT("_")))) {
            batt_m_checker_Checker_declare_var(arena, self, (p.pos), ((batt_m_checker_VarInfo){ .name = (p.name), .typ = _batt_slice_get_m_checker_Type(((fi.sig).effect_params), i, __FILE__, __LINE__), .is_mut = false, .is_param = true, .decl_depth = INT64_C(0), .val_depth = INT64_C(0), .scope_level = INT64_C(1) }));
            batt_m_checker_Checker_add_eff_param(arena, self, (p.name), (p.pos));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    int64_t j = INT64_C(0);
    while (j < ((int64_t)((((fi.decl).sig).pure_params)).len)) {
        batt_m_ast_Param p = _batt_slice_get_m_ast_Param((((fi.decl).sig).pure_params), j, __FILE__, __LINE__);
        if (!(batt_text_eq((p.name), BATT_TEXT("_")))) {
            batt_m_checker_Checker_declare_var(arena, self, (p.pos), ((batt_m_checker_VarInfo){ .name = (p.name), .typ = _batt_slice_get_m_checker_Type(((fi.sig).pure_params), j, __FILE__, __LINE__), .is_mut = false, .is_param = true, .decl_depth = INT64_C(0), .val_depth = INT64_C(0), .scope_level = INT64_C(1) }));
        }
        j = batt_add_i64(j, INT64_C(1));
    }
    batt_slice_m_ast_Stmt stmts = (((fi.decl).body)->stmts);
    int64_t k = INT64_C(0);
    while (k < ((int64_t)(stmts).len)) {
        batt_m_checker_Checker_check_stmt(arena, self, _batt_slice_get_m_ast_Stmt(stmts, k, __FILE__, __LINE__));
        if (self->has_err) {
            self->var_cnt = INT64_C(0);
            self->scope_level = INT64_C(0);
            self->eff_cnt = INT64_C(0);
            return;
        }
        k = batt_add_i64(k, INT64_C(1));
    }
    int64_t ei = INT64_C(0);
    while (ei < (self->eff_cnt)) {
        batt_m_checker_EffParamInfo ep = _batt_mut_slice_get_m_checker_EffParamInfo((self->eff_params), ei, __FILE__, __LINE__);
        if (!((ep.used))) {
            batt_m_checker_Checker_fail(arena, self, (ep.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unused effect parameter '"), (ep.name), BATT_TEXT("' (use '_' if intentionally unused)") }, 3));
            self->var_cnt = INT64_C(0);
            self->scope_level = INT64_C(0);
            self->eff_cnt = INT64_C(0);
            return;
        }
        ei = batt_add_i64(ei, INT64_C(1));
    }
    if (((fi.sig).has_return) && (!(batt_m_checker_fn_ends_with_terminating(arena, stmts)))) {
        batt_m_checker_Checker_fail(arena, self, ((fi.decl).pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("function '"), (fi.name), BATT_TEXT("' may exit without returning a value") }, 3));
    }
    self->var_cnt = INT64_C(0);
    self->scope_level = INT64_C(0);
    self->eff_cnt = INT64_C(0);
    self->has_method_self = false;
}

static void batt_m_checker_Checker_check_block(batt_arena *arena, batt_m_checker_Checker *self, const batt_m_ast_Block *b) {
    (void)arena;
    (void)self;
    batt_m_checker_Checker_push_scope(arena, self);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((b->stmts)).len)) {
        batt_m_checker_Checker_check_stmt(arena, self, _batt_slice_get_m_ast_Stmt((b->stmts), i, __FILE__, __LINE__));
        if (self->has_err) {
            batt_m_checker_Checker_pop_scope(arena, self);
            return;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    batt_m_checker_Checker_pop_scope(arena, self);
}

static void batt_m_checker_Checker_check_if_stmt(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_IfStmt s) {
    (void)arena;
    (void)self;
    batt_m_checker_Type bool_t = batt_m_checker_fn_value_type(arena, (self->bool_id));
    batt_m_checker_ExprRes cond = batt_m_checker_Checker_check_expr_expected(arena, self, (s.cond), true, bool_t);
    if (self->has_err) {
        return;
    }
    if (!(batt_m_checker_fn_type_equal(arena, batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (cond.typ)), bool_t))) {
        batt_m_checker_Checker_fail(arena, self, batt_m_ast_expr_pos(arena, (*((s.cond)))), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("if condition must be bool, got "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (cond.typ)) }, 2));
        return;
    }
    batt_m_checker_Checker_check_block(arena, self, (s.then_block));
    if (self->has_err) {
        return;
    }
    {
        batt_m_ast_ElseBranch _batt_m_53 = (s.else_branch);
        switch (_batt_m_53.tag) {
        case batt_m_ast_ElseBranch_tag_None: {
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIf: {
            const batt_m_ast_IfStmt *ei = _batt_m_53.data.ElseIf;
            batt_m_checker_Checker_check_if_stmt(arena, self, (*(ei)));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIfLet: {
            const batt_m_ast_IfLetStmt *eil = _batt_m_53.data.ElseIfLet;
            batt_m_checker_Checker_check_if_let_stmt(arena, self, (*(eil)));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseBlock: {
            const batt_m_ast_Block *eb = _batt_m_53.data.ElseBlock;
            batt_m_checker_Checker_check_block(arena, self, eb);
            break;
        }
        }
    }
}

static void batt_m_checker_Checker_check_if_let_stmt(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_IfLetStmt s) {
    (void)arena;
    (void)self;
    batt_m_checker_ExprRes target = batt_m_checker_Checker_check_expr(arena, self, (s.value));
    if (self->has_err) {
        return;
    }
    if ((((target.typ).is_ptr) || ((target.typ).is_slice)) || (((target.typ).type_id) < INT64_C(0))) {
        batt_m_checker_Checker_fail(arena, self, batt_m_ast_expr_pos(arena, (*((s.value)))), BATT_TEXT("if let target must be an enum type"));
        return;
    }
    int64_t enum_id = batt_m_checker_fn_underlying_id(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ((target.typ).type_id));
    batt_m_checker_NamedType et = _batt_mut_slice_get_m_checker_NamedType((self->types), enum_id, __FILE__, __LINE__);
    if (((et.kind) != batt_m_checker_TypeKind_IntEnum) && ((et.kind) != batt_m_checker_TypeKind_TaggedEnum)) {
        batt_m_checker_Checker_fail(arena, self, batt_m_ast_expr_pos(arena, (*((s.value)))), BATT_TEXT("if let target must be an enum type"));
        return;
    }
    batt_m_ast_MatchPattern pat = (s.pattern);
    int64_t pat_tid = batt_m_checker_Checker_lookup_type(arena, self, (pat.pos), (pat.module_name), (pat.type_name));
    if (self->has_err) {
        return;
    }
    if (pat_tid != enum_id) {
        batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("if let pattern type does not match target enum"));
        return;
    }
    batt_m_checker_Checker_push_scope(arena, self);
    if ((et.kind) == batt_m_checker_TypeKind_IntEnum) {
        if (batt_m_checker_fn_find_enum_value(arena, et, (pat.item_name)) < INT64_C(0)) {
            batt_m_checker_Checker_pop_scope(arena, self);
            batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("unknown enumerator in if let pattern"));
            return;
        }
        if (batt_text_len((pat.bind_name)) > INT64_C(0)) {
            batt_m_checker_Checker_pop_scope(arena, self);
            batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("integer enum variant has no payload"));
            return;
        }
    } else {
        int64_t vidx = batt_m_checker_fn_find_variant(arena, et, (pat.item_name));
        if (vidx < INT64_C(0)) {
            batt_m_checker_Checker_pop_scope(arena, self);
            batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("unknown variant in if let pattern"));
            return;
        }
        batt_m_checker_VariantInfo vi = _batt_slice_get_m_checker_VariantInfo((et.variants), vidx, __FILE__, __LINE__);
        if ((vi.has_payload) && (batt_text_len((pat.bind_name)) == INT64_C(0))) {
            batt_m_checker_Checker_pop_scope(arena, self);
            batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("variant requires a payload binding"));
            return;
        }
        if ((!((vi.has_payload))) && (batt_text_len((pat.bind_name)) > INT64_C(0))) {
            batt_m_checker_Checker_pop_scope(arena, self);
            batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("variant has no payload"));
            return;
        }
        if ((vi.has_payload) && (!(batt_text_eq((pat.bind_name), BATT_TEXT("_"))))) {
            int64_t bd = INT64_C(0);
            if (batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (vi.payload))) {
                bd = (target.depth);
            }
            batt_m_checker_Checker_declare_var(arena, self, (pat.pos), ((batt_m_checker_VarInfo){ .name = (pat.bind_name), .typ = (vi.payload), .is_mut = false, .is_param = false, .decl_depth = (self->arena_depth), .val_depth = bd, .scope_level = (self->scope_level) }));
            if (self->has_err) {
                batt_m_checker_Checker_pop_scope(arena, self);
                return;
            }
        }
    }
    int64_t si = INT64_C(0);
    while (si < ((int64_t)(((s.then_block)->stmts)).len)) {
        batt_m_checker_Checker_check_stmt(arena, self, _batt_slice_get_m_ast_Stmt(((s.then_block)->stmts), si, __FILE__, __LINE__));
        if (self->has_err) {
            batt_m_checker_Checker_pop_scope(arena, self);
            return;
        }
        si = batt_add_i64(si, INT64_C(1));
    }
    batt_m_checker_Checker_pop_scope(arena, self);
    {
        batt_m_ast_ElseBranch _batt_m_54 = (s.else_branch);
        switch (_batt_m_54.tag) {
        case batt_m_ast_ElseBranch_tag_None: {
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIf: {
            const batt_m_ast_IfStmt *ei = _batt_m_54.data.ElseIf;
            batt_m_checker_Checker_check_if_stmt(arena, self, (*(ei)));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIfLet: {
            const batt_m_ast_IfLetStmt *eil = _batt_m_54.data.ElseIfLet;
            batt_m_checker_Checker_check_if_let_stmt(arena, self, (*(eil)));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseBlock: {
            const batt_m_ast_Block *eb = _batt_m_54.data.ElseBlock;
            batt_m_checker_Checker_check_block(arena, self, eb);
            break;
        }
        }
    }
}

static void batt_m_checker_Checker_check_stmt(batt_arena *arena, batt_m_checker_Checker *self, batt_m_ast_Stmt stmt) {
    (void)arena;
    (void)self;
    {
        batt_m_ast_Stmt _batt_m_55 = stmt;
        switch (_batt_m_55.tag) {
        case batt_m_ast_Stmt_tag_Let: {
            batt_m_ast_LetStmt s = _batt_m_55.data.Let;
            if (batt_text_eq((s.name), BATT_TEXT("_"))) {
                batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("variable name cannot be '_'"));
                return;
            }
            bool has_exp = false;
            batt_m_checker_Type exp_t = batt_m_checker_fn_void_type(arena);
            {
                batt_m_ast_OptTypeExpr _batt_m_56 = (s.typ);
                switch (_batt_m_56.tag) {
                case batt_m_ast_OptTypeExpr_tag_Some: {
                    batt_m_ast_TypeExpr te = _batt_m_56.data.Some;
                    exp_t = batt_m_checker_Checker_resolve_type(arena, self, te);
                    if (self->has_err) {
                        return;
                    }
                    has_exp = true;
                    break;
                }
                case batt_m_ast_OptTypeExpr_tag_None: {
                    break;
                }
                }
            }
            batt_m_checker_ExprRes val = batt_m_checker_Checker_check_expr_expected(arena, self, (s.value), has_exp, exp_t);
            if (self->has_err) {
                return;
            }
            if (batt_m_checker_fn_type_is_effect(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (val.typ))) {
                batt_m_checker_Checker_fail(arena, self, (s.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("effect type "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (val.typ)), BATT_TEXT(" cannot be bound to a local variable") }, 3));
                return;
            }
            batt_m_checker_Type final_t = (val.typ);
            if (has_exp) {
                if (!(batt_m_checker_fn_type_compatible(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (val.typ), exp_t))) {
                    batt_m_checker_Checker_fail(arena, self, (s.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("variable '"), (s.name), BATT_TEXT("' type mismatch: got "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (val.typ)), BATT_TEXT(", want "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), exp_t) }, 6));
                    return;
                }
                final_t = exp_t;
            }
            int64_t vd = (val.depth);
            if (!(batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), final_t))) {
                vd = INT64_C(0);
            }
            batt_m_checker_Checker_declare_var(arena, self, (s.pos), ((batt_m_checker_VarInfo){ .name = (s.name), .typ = final_t, .is_mut = (s.is_mut), .is_param = false, .decl_depth = (self->arena_depth), .val_depth = vd, .scope_level = (self->scope_level) }));
            break;
        }
        case batt_m_ast_Stmt_tag_Assign: {
            batt_m_ast_AssignStmt s = _batt_m_55.data.Assign;
            {
                batt_m_ast_AssignTarget _batt_m_57 = (s.target);
                switch (_batt_m_57.tag) {
                case batt_m_ast_AssignTarget_tag_PtrField: {
                    batt_m_ast_PtrFieldTarget pf = _batt_m_57.data.PtrField;
                    batt_m_checker_Type pt = batt_m_checker_fn_void_type(arena);
                    int64_t p_depth = INT64_C(0);
                    if (batt_text_eq((pf.ptr_name), BATT_TEXT("self"))) {
                        if (!((self->has_method_self))) {
                            batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("'self' can only be used inside a method"));
                            return;
                        }
                        pt = (self->cur_method_self);
                        p_depth = INT64_C(0);
                    } else {
                        if (batt_text_eq((pf.ptr_name), BATT_TEXT("_"))) {
                            batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("cannot assign to '_'"));
                            return;
                        }
                        int64_t vi = batt_m_checker_Checker_lookup_var(arena, self, (pf.ptr_name));
                        if (vi < INT64_C(0)) {
                            batt_m_checker_Checker_fail(arena, self, (s.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined variable '"), (pf.ptr_name), BATT_TEXT("'") }, 3));
                            return;
                        }
                        pt = (_batt_mut_slice_get_m_checker_VarInfo((self->vars), vi, __FILE__, __LINE__).typ);
                        p_depth = (_batt_mut_slice_get_m_checker_VarInfo((self->vars), vi, __FILE__, __LINE__).val_depth);
                    }
                    if ((!((pt.is_ptr))) || (!((pt.is_mut)))) {
                        batt_m_checker_Checker_fail(arena, self, (s.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot assign field through non-mutable pointer type "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), pt) }, 2));
                        return;
                    }
                    int64_t u = batt_m_checker_fn_underlying_id(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (pt.type_id));
                    batt_m_checker_NamedType nt = _batt_mut_slice_get_m_checker_NamedType((self->types), u, __FILE__, __LINE__);
                    if ((nt.kind) != batt_m_checker_TypeKind_Struct) {
                        batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("pointer target is not a struct"));
                        return;
                    }
                    int64_t fidx = batt_m_checker_fn_find_field(arena, nt, (pf.field_name));
                    if (fidx < INT64_C(0)) {
                        batt_m_checker_Checker_fail(arena, self, (s.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("struct '"), (nt.name), BATT_TEXT("' has no field '"), (pf.field_name), BATT_TEXT("'") }, 5));
                        return;
                    }
                    batt_m_checker_Type ft = (_batt_slice_get_m_checker_FieldInfo((nt.fields), fidx, __FILE__, __LINE__).typ);
                    {
                        batt_m_ast_OptExpr _batt_m_58 = (pf.index);
                        switch (_batt_m_58.tag) {
                        case batt_m_ast_OptExpr_tag_Some: {
                            const batt_m_ast_Expr *idx_expr = _batt_m_58.data.Some;
                            if ((!((ft.is_slice))) || (!((ft.is_mut)))) {
                                batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("cannot assign element of non-mutable slice field"));
                                return;
                            }
                            batt_m_checker_Type i64_t = batt_m_checker_fn_value_type(arena, (self->i64_id));
                            batt_m_checker_ExprRes idx_r = batt_m_checker_Checker_check_expr_expected(arena, self, idx_expr, true, i64_t);
                            if (self->has_err) {
                                return;
                            }
                            if (!(batt_m_checker_fn_type_equal(arena, batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (idx_r.typ)), i64_t))) {
                                batt_m_checker_Checker_fail(arena, self, batt_m_ast_expr_pos(arena, (*(idx_expr))), BATT_TEXT("slice index must be i64"));
                                return;
                            }
                            batt_m_checker_Type elem_t = batt_m_checker_fn_value_type(arena, (ft.type_id));
                            batt_m_checker_ExprRes val_r = batt_m_checker_Checker_check_expr_expected(arena, self, (s.value), true, elem_t);
                            if (self->has_err) {
                                return;
                            }
                            if (!(batt_m_checker_fn_type_compatible(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (val_r.typ), elem_t))) {
                                batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("slice element assignment type mismatch"));
                                return;
                            }
                            if (batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), elem_t) && ((val_r.depth) > p_depth)) {
                                batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("cannot store arena-local value into outer pointer field without 'keep'"));
                                return;
                            }
                            break;
                        }
                        case batt_m_ast_OptExpr_tag_None: {
                            batt_m_checker_ExprRes val_r = batt_m_checker_Checker_check_expr_expected(arena, self, (s.value), true, ft);
                            if (self->has_err) {
                                return;
                            }
                            if (!(batt_m_checker_fn_type_compatible(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (val_r.typ), ft))) {
                                batt_m_checker_Checker_fail(arena, self, (s.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("field assignment type mismatch for '"), (pf.field_name), BATT_TEXT("': got "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (val_r.typ)), BATT_TEXT(", want "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ft) }, 6));
                                return;
                            }
                            if (batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ft) && ((val_r.depth) > p_depth)) {
                                batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("cannot store arena-local value into outer pointer field without 'keep'"));
                                return;
                            }
                            break;
                        }
                        }
                    }
                    break;
                }
                case batt_m_ast_AssignTarget_tag_Index: {
                    batt_m_ast_IndexTarget ix = _batt_m_57.data.Index;
                    if (batt_text_eq((ix.name), BATT_TEXT("_"))) {
                        batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("cannot assign to '_'"));
                        return;
                    }
                    int64_t vi = batt_m_checker_Checker_lookup_var(arena, self, (ix.name));
                    if (vi < INT64_C(0)) {
                        batt_m_checker_Checker_fail(arena, self, (s.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined variable '"), (ix.name), BATT_TEXT("'") }, 3));
                        return;
                    }
                    batt_m_checker_VarInfo v = _batt_mut_slice_get_m_checker_VarInfo((self->vars), vi, __FILE__, __LINE__);
                    if ((!(((v.typ).is_slice))) || (!(((v.typ).is_mut)))) {
                        batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("cannot assign element of non-mutable slice"));
                        return;
                    }
                    batt_m_checker_Type i64_t = batt_m_checker_fn_value_type(arena, (self->i64_id));
                    batt_m_checker_ExprRes idx_r = batt_m_checker_Checker_check_expr_expected(arena, self, (ix.index), true, i64_t);
                    if (self->has_err) {
                        return;
                    }
                    if (!(batt_m_checker_fn_type_equal(arena, batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (idx_r.typ)), i64_t))) {
                        batt_m_checker_Checker_fail(arena, self, batt_m_ast_expr_pos(arena, (*((ix.index)))), BATT_TEXT("slice index must be i64"));
                        return;
                    }
                    batt_m_checker_Type elem_t = batt_m_checker_fn_value_type(arena, ((v.typ).type_id));
                    batt_m_checker_ExprRes val_r = batt_m_checker_Checker_check_expr_expected(arena, self, (s.value), true, elem_t);
                    if (self->has_err) {
                        return;
                    }
                    if (!(batt_m_checker_fn_type_compatible(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (val_r.typ), elem_t))) {
                        batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("slice element assignment type mismatch"));
                        return;
                    }
                    if (batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), elem_t) && ((val_r.depth) > (v.val_depth))) {
                        batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("cannot store arena-local value into outer slice without 'keep'"));
                        return;
                    }
                    break;
                }
                case batt_m_ast_AssignTarget_tag_Deref: {
                    const batt_m_ast_Expr *de = _batt_m_57.data.Deref;
                    batt_m_checker_ExprRes pt_r = batt_m_checker_Checker_check_expr(arena, self, de);
                    if (self->has_err) {
                        return;
                    }
                    if ((!(((pt_r.typ).is_ptr))) || (!(((pt_r.typ).is_mut)))) {
                        batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("cannot assign through non-mutable pointer"));
                        return;
                    }
                    batt_m_checker_Type target_t = batt_m_checker_fn_value_type(arena, ((pt_r.typ).type_id));
                    batt_m_checker_ExprRes val_r = batt_m_checker_Checker_check_expr_expected(arena, self, (s.value), true, target_t);
                    if (self->has_err) {
                        return;
                    }
                    if (!(batt_m_checker_fn_type_compatible(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (val_r.typ), target_t))) {
                        batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("assignment type mismatch"));
                        return;
                    }
                    if (batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), target_t) && ((val_r.depth) > (pt_r.depth))) {
                        batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("cannot store arena-local value into outer pointer without 'keep'"));
                        return;
                    }
                    break;
                }
                case batt_m_ast_AssignTarget_tag_Var: {
                    batt_slice_text parts = _batt_m_57.data.Var;
                    batt_text root = _batt_slice_get_text(parts, INT64_C(0), __FILE__, __LINE__);
                    if (batt_text_eq(root, BATT_TEXT("_"))) {
                        batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("cannot assign to '_'"));
                        return;
                    }
                    int64_t vi = batt_m_checker_Checker_lookup_var(arena, self, root);
                    if (vi < INT64_C(0)) {
                        batt_m_checker_Checker_fail(arena, self, (s.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined variable '"), root, BATT_TEXT("'") }, 3));
                        return;
                    }
                    batt_m_checker_VarInfo v = _batt_mut_slice_get_m_checker_VarInfo((self->vars), vi, __FILE__, __LINE__);
                    if (!((v.is_mut))) {
                        batt_m_checker_Checker_fail(arena, self, (s.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot assign to immutable variable '"), root, BATT_TEXT("'") }, 3));
                        return;
                    }
                    batt_m_checker_Type cur_t = (v.typ);
                    int64_t pi = INT64_C(1);
                    while (pi < ((int64_t)(parts).len)) {
                        batt_text fname = _batt_slice_get_text(parts, pi, __FILE__, __LINE__);
                        int64_t u = batt_m_checker_fn_underlying_id(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (cur_t.type_id));
                        if (((cur_t.is_ptr) || (cur_t.is_slice)) || ((_batt_mut_slice_get_m_checker_NamedType((self->types), u, __FILE__, __LINE__).kind) != batt_m_checker_TypeKind_Struct)) {
                            batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("target has no field"));
                            return;
                        }
                        int64_t fidx = batt_m_checker_fn_find_field(arena, _batt_mut_slice_get_m_checker_NamedType((self->types), u, __FILE__, __LINE__), fname);
                        if (fidx < INT64_C(0)) {
                            batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("struct has no such field"));
                            return;
                        }
                        cur_t = (_batt_slice_get_m_checker_FieldInfo((_batt_mut_slice_get_m_checker_NamedType((self->types), u, __FILE__, __LINE__).fields), fidx, __FILE__, __LINE__).typ);
                        pi = batt_add_i64(pi, INT64_C(1));
                    }
                    batt_m_checker_ExprRes val_r = batt_m_checker_Checker_check_expr_expected(arena, self, (s.value), true, cur_t);
                    if (self->has_err) {
                        return;
                    }
                    if (!(batt_m_checker_fn_type_compatible(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (val_r.typ), cur_t))) {
                        batt_m_checker_Checker_fail(arena, self, (s.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("assignment type mismatch for '"), root, BATT_TEXT("': got "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (val_r.typ)), BATT_TEXT(", want "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), cur_t) }, 6));
                        return;
                    }
                    if (batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), cur_t)) {
                        if ((val_r.depth) > (v.decl_depth)) {
                            batt_m_checker_Checker_fail(arena, self, (s.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot assign arena-local value to outer variable '"), root, BATT_TEXT("' without 'keep'") }, 3));
                            return;
                        }
                        if ((val_r.depth) > (v.val_depth)) {
                            _batt_mut_slice_set_m_checker_VarInfo(self->vars, vi, ((batt_m_checker_VarInfo){ .name = (v.name), .typ = (v.typ), .is_mut = (v.is_mut), .is_param = (v.is_param), .decl_depth = (v.decl_depth), .val_depth = (val_r.depth), .scope_level = (v.scope_level) }), __FILE__, __LINE__);
                        }
                    }
                    break;
                }
                }
            }
            break;
        }
        case batt_m_ast_Stmt_tag_LetElse: {
            batt_m_ast_LetElseStmt s = _batt_m_55.data.LetElse;
            batt_m_checker_ExprRes target = batt_m_checker_Checker_check_expr(arena, self, (s.value));
            if (self->has_err) {
                return;
            }
            if ((((target.typ).is_ptr) || ((target.typ).is_slice)) || (((target.typ).type_id) < INT64_C(0))) {
                batt_m_checker_Checker_fail(arena, self, batt_m_ast_expr_pos(arena, (*((s.value)))), BATT_TEXT("let ... else target must be an enum type"));
                return;
            }
            int64_t enum_id = batt_m_checker_fn_underlying_id(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ((target.typ).type_id));
            batt_m_checker_NamedType et = _batt_mut_slice_get_m_checker_NamedType((self->types), enum_id, __FILE__, __LINE__);
            if (((et.kind) != batt_m_checker_TypeKind_IntEnum) && ((et.kind) != batt_m_checker_TypeKind_TaggedEnum)) {
                batt_m_checker_Checker_fail(arena, self, batt_m_ast_expr_pos(arena, (*((s.value)))), BATT_TEXT("let ... else target must be an enum type"));
                return;
            }
            batt_m_ast_MatchPattern pat = (s.pattern);
            int64_t pat_tid = batt_m_checker_Checker_lookup_type(arena, self, (pat.pos), (pat.module_name), (pat.type_name));
            if (self->has_err) {
                return;
            }
            if (pat_tid != enum_id) {
                batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("let ... else pattern type does not match target enum"));
                return;
            }
            int64_t total = ((int64_t)((et.variants)).len);
            if ((et.kind) == batt_m_checker_TypeKind_IntEnum) {
                total = ((int64_t)((et.enum_values)).len);
            }
            batt_mut_slice_bool seen = _batt_new_slice_fill_bool(arena, false, total, __FILE__, __LINE__);
            int64_t seen_cnt = INT64_C(0);
            bool has_bind = false;
            batt_m_checker_Type bind_typ = batt_m_checker_fn_void_type(arena);
            if ((et.kind) == batt_m_checker_TypeKind_IntEnum) {
                int64_t eidx = batt_m_checker_fn_find_enum_value(arena, et, (pat.item_name));
                if (eidx < INT64_C(0)) {
                    batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("unknown enumerator in let ... else pattern"));
                    return;
                }
                if (batt_text_len((pat.bind_name)) > INT64_C(0)) {
                    batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("integer enum variant has no payload"));
                    return;
                }
                _batt_mut_slice_set_bool(seen, eidx, true, __FILE__, __LINE__);
                seen_cnt = INT64_C(1);
            } else {
                int64_t vidx = batt_m_checker_fn_find_variant(arena, et, (pat.item_name));
                if (vidx < INT64_C(0)) {
                    batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("unknown variant in let ... else pattern"));
                    return;
                }
                batt_m_checker_VariantInfo vi = _batt_slice_get_m_checker_VariantInfo((et.variants), vidx, __FILE__, __LINE__);
                if ((vi.has_payload) && (batt_text_len((pat.bind_name)) == INT64_C(0))) {
                    batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("variant requires a payload binding"));
                    return;
                }
                if ((!((vi.has_payload))) && (batt_text_len((pat.bind_name)) > INT64_C(0))) {
                    batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("variant has no payload"));
                    return;
                }
                _batt_mut_slice_set_bool(seen, vidx, true, __FILE__, __LINE__);
                seen_cnt = INT64_C(1);
                if ((vi.has_payload) && (!(batt_text_eq((pat.bind_name), BATT_TEXT("_"))))) {
                    has_bind = true;
                    bind_typ = (vi.payload);
                }
            }
            if (s.has_arms) {
                bool has_wildcard = false;
                int64_t ai = INT64_C(0);
                while (ai < ((int64_t)((s.else_arms)).len)) {
                    batt_m_ast_MatchArm arm = _batt_slice_get_m_ast_MatchArm((s.else_arms), ai, __FILE__, __LINE__);
                    if (arm.is_wildcard) {
                        if (ai != batt_sub_i64(((int64_t)((s.else_arms)).len), INT64_C(1))) {
                            batt_m_checker_Checker_fail(arena, self, (arm.pos), BATT_TEXT("wildcard '_' must be the last match arm"));
                            return;
                        }
                        if (seen_cnt == total) {
                            batt_m_checker_Checker_fail(arena, self, (arm.pos), BATT_TEXT("unreachable wildcard '_' in let ... else (all variants already covered)"));
                            return;
                        }
                        has_wildcard = true;
                        batt_m_checker_Checker_check_block(arena, self, (arm.body));
                        if (self->has_err) {
                            return;
                        }
                        if (!(batt_m_checker_fn_ends_with_diverging(arena, ((arm.body)->stmts)))) {
                            batt_m_checker_Checker_fail(arena, self, (arm.pos), BATT_TEXT("let ... else arm must diverge (return, break, or continue)"));
                            return;
                        }
                        ai = batt_add_i64(ai, INT64_C(1));
                        continue;
                    }
                    bool is_or = (((int64_t)((arm.patterns)).len) > INT64_C(1));
                    int64_t pi = INT64_C(0);
                    while (pi < ((int64_t)((arm.patterns)).len)) {
                        batt_m_ast_MatchPattern ep = _batt_slice_get_m_ast_MatchPattern((arm.patterns), pi, __FILE__, __LINE__);
                        int64_t ep_tid = batt_m_checker_Checker_lookup_type(arena, self, (ep.pos), (ep.module_name), (ep.type_name));
                        if (self->has_err) {
                            return;
                        }
                        if (ep_tid != enum_id) {
                            batt_m_checker_Checker_fail(arena, self, (ep.pos), BATT_TEXT("match arm type does not match target enum"));
                            return;
                        }
                        if ((et.kind) == batt_m_checker_TypeKind_IntEnum) {
                            int64_t eidx = batt_m_checker_fn_find_enum_value(arena, et, (ep.item_name));
                            if (eidx < INT64_C(0)) {
                                batt_m_checker_Checker_fail(arena, self, (ep.pos), BATT_TEXT("unknown enumerator in match arm"));
                                return;
                            }
                            if (_batt_mut_slice_get_bool(seen, eidx, __FILE__, __LINE__)) {
                                batt_m_checker_Checker_fail(arena, self, (ep.pos), BATT_TEXT("duplicate match arm"));
                                return;
                            }
                            if (batt_text_len((ep.bind_name)) > INT64_C(0)) {
                                batt_m_checker_Checker_fail(arena, self, (ep.pos), BATT_TEXT("integer enum variant has no payload"));
                                return;
                            }
                            _batt_mut_slice_set_bool(seen, eidx, true, __FILE__, __LINE__);
                            seen_cnt = batt_add_i64(seen_cnt, INT64_C(1));
                        } else {
                            int64_t vidx = batt_m_checker_fn_find_variant(arena, et, (ep.item_name));
                            if (vidx < INT64_C(0)) {
                                batt_m_checker_Checker_fail(arena, self, (ep.pos), BATT_TEXT("unknown variant in match arm"));
                                return;
                            }
                            if (_batt_mut_slice_get_bool(seen, vidx, __FILE__, __LINE__)) {
                                batt_m_checker_Checker_fail(arena, self, (ep.pos), BATT_TEXT("duplicate match arm"));
                                return;
                            }
                            batt_m_checker_VariantInfo vi = _batt_slice_get_m_checker_VariantInfo((et.variants), vidx, __FILE__, __LINE__);
                            if ((vi.has_payload) && (batt_text_len((ep.bind_name)) == INT64_C(0))) {
                                batt_m_checker_Checker_fail(arena, self, (ep.pos), BATT_TEXT("variant requires a payload binding"));
                                return;
                            }
                            if ((!((vi.has_payload))) && (batt_text_len((ep.bind_name)) > INT64_C(0))) {
                                batt_m_checker_Checker_fail(arena, self, (ep.pos), BATT_TEXT("variant has no payload"));
                                return;
                            }
                            if ((is_or && (batt_text_len((ep.bind_name)) > INT64_C(0))) && (!(batt_text_eq((ep.bind_name), BATT_TEXT("_"))))) {
                                batt_m_checker_Checker_fail(arena, self, (ep.pos), BATT_TEXT("cannot bind variable in OR match pattern"));
                                return;
                            }
                            _batt_mut_slice_set_bool(seen, vidx, true, __FILE__, __LINE__);
                            seen_cnt = batt_add_i64(seen_cnt, INT64_C(1));
                        }
                        pi = batt_add_i64(pi, INT64_C(1));
                    }
                    if (((et.kind) == batt_m_checker_TypeKind_TaggedEnum) && (!(is_or))) {
                        batt_m_ast_MatchPattern ep0 = _batt_slice_get_m_ast_MatchPattern((arm.patterns), INT64_C(0), __FILE__, __LINE__);
                        batt_m_checker_VariantInfo vi = _batt_slice_get_m_checker_VariantInfo((et.variants), batt_m_checker_fn_find_variant(arena, et, (ep0.item_name)), __FILE__, __LINE__);
                        batt_m_checker_Checker_push_scope(arena, self);
                        if ((vi.has_payload) && (!(batt_text_eq((ep0.bind_name), BATT_TEXT("_"))))) {
                            int64_t bd = INT64_C(0);
                            if (batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (vi.payload))) {
                                bd = (target.depth);
                            }
                            batt_m_checker_Checker_declare_var(arena, self, (ep0.pos), ((batt_m_checker_VarInfo){ .name = (ep0.bind_name), .typ = (vi.payload), .is_mut = false, .is_param = false, .decl_depth = (self->arena_depth), .val_depth = bd, .scope_level = (self->scope_level) }));
                        }
                        int64_t si = INT64_C(0);
                        while (si < ((int64_t)(((arm.body)->stmts)).len)) {
                            batt_m_checker_Checker_check_stmt(arena, self, _batt_slice_get_m_ast_Stmt(((arm.body)->stmts), si, __FILE__, __LINE__));
                            if (self->has_err) {
                                batt_m_checker_Checker_pop_scope(arena, self);
                                return;
                            }
                            si = batt_add_i64(si, INT64_C(1));
                        }
                        batt_m_checker_Checker_pop_scope(arena, self);
                    } else {
                        batt_m_checker_Checker_check_block(arena, self, (arm.body));
                        if (self->has_err) {
                            return;
                        }
                    }
                    if (!(batt_m_checker_fn_ends_with_diverging(arena, ((arm.body)->stmts)))) {
                        batt_m_checker_Checker_fail(arena, self, (arm.pos), BATT_TEXT("let ... else arm must diverge (return, break, or continue)"));
                        return;
                    }
                    ai = batt_add_i64(ai, INT64_C(1));
                }
                if ((!(has_wildcard)) && (seen_cnt != total)) {
                    batt_m_checker_Checker_fail(arena, self, (s.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("non-exhaustive let ... else on "), (et.name) }, 2));
                    return;
                }
            } else {
                batt_m_checker_Checker_check_block(arena, self, (s.else_block));
                if (self->has_err) {
                    return;
                }
                if (!(batt_m_checker_fn_ends_with_diverging(arena, ((s.else_block)->stmts)))) {
                    batt_m_checker_Checker_fail(arena, self, ((s.else_block)->pos), BATT_TEXT("let ... else block must diverge (return, break, or continue)"));
                    return;
                }
            }
            if (has_bind) {
                int64_t bd = INT64_C(0);
                if (batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), bind_typ)) {
                    bd = (target.depth);
                }
                batt_m_checker_Checker_declare_var(arena, self, (pat.pos), ((batt_m_checker_VarInfo){ .name = (pat.bind_name), .typ = bind_typ, .is_mut = false, .is_param = false, .decl_depth = (self->arena_depth), .val_depth = bd, .scope_level = (self->scope_level) }));
            }
            break;
        }
        case batt_m_ast_Stmt_tag_If: {
            batt_m_ast_IfStmt s = _batt_m_55.data.If;
            batt_m_checker_Checker_check_if_stmt(arena, self, s);
            break;
        }
        case batt_m_ast_Stmt_tag_IfLet: {
            batt_m_ast_IfLetStmt s = _batt_m_55.data.IfLet;
            batt_m_checker_Checker_check_if_let_stmt(arena, self, s);
            break;
        }
        case batt_m_ast_Stmt_tag_While: {
            batt_m_ast_WhileStmt s = _batt_m_55.data.While;
            batt_m_checker_Type bool_t = batt_m_checker_fn_value_type(arena, (self->bool_id));
            batt_m_checker_ExprRes cond = batt_m_checker_Checker_check_expr_expected(arena, self, (s.cond), true, bool_t);
            if (self->has_err) {
                return;
            }
            if (!(batt_m_checker_fn_type_equal(arena, batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (cond.typ)), bool_t))) {
                batt_m_checker_Checker_fail(arena, self, batt_m_ast_expr_pos(arena, (*((s.cond)))), BATT_TEXT("while condition must be bool"));
                return;
            }
            self->loop_depth = batt_add_i64((self->loop_depth), INT64_C(1));
            batt_m_checker_Checker_check_block(arena, self, (s.body));
            self->loop_depth = batt_sub_i64((self->loop_depth), INT64_C(1));
            break;
        }
        case batt_m_ast_Stmt_tag_Arena: {
            batt_m_ast_ArenaStmt s = _batt_m_55.data.Arena;
            self->arena_depth = batt_add_i64((self->arena_depth), INT64_C(1));
            batt_m_checker_Checker_check_block(arena, self, (s.body));
            self->arena_depth = batt_sub_i64((self->arena_depth), INT64_C(1));
            break;
        }
        case batt_m_ast_Stmt_tag_Break: {
            batt_m_diag_Pos pos = _batt_m_55.data.Break;
            if ((self->loop_depth) == INT64_C(0)) {
                batt_m_checker_Checker_fail(arena, self, pos, BATT_TEXT("'break' is only allowed inside a while loop"));
            }
            break;
        }
        case batt_m_ast_Stmt_tag_Continue: {
            batt_m_diag_Pos pos = _batt_m_55.data.Continue;
            if ((self->loop_depth) == INT64_C(0)) {
                batt_m_checker_Checker_fail(arena, self, pos, BATT_TEXT("'continue' is only allowed inside a while loop"));
            }
            break;
        }
        case batt_m_ast_Stmt_tag_Match: {
            batt_m_ast_MatchStmt s = _batt_m_55.data.Match;
            batt_m_checker_ExprRes target = batt_m_checker_Checker_check_expr(arena, self, (s.target));
            if (self->has_err) {
                return;
            }
            if ((((target.typ).is_ptr) || ((target.typ).is_slice)) || (((target.typ).type_id) < INT64_C(0))) {
                batt_m_checker_Checker_fail(arena, self, batt_m_ast_expr_pos(arena, (*((s.target)))), BATT_TEXT("match target must be an enum type"));
                return;
            }
            int64_t enum_id = batt_m_checker_fn_underlying_id(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ((target.typ).type_id));
            batt_m_checker_NamedType et = _batt_mut_slice_get_m_checker_NamedType((self->types), enum_id, __FILE__, __LINE__);
            if (((et.kind) != batt_m_checker_TypeKind_IntEnum) && ((et.kind) != batt_m_checker_TypeKind_TaggedEnum)) {
                batt_m_checker_Checker_fail(arena, self, batt_m_ast_expr_pos(arena, (*((s.target)))), BATT_TEXT("match target must be an enum type"));
                return;
            }
            int64_t total = ((int64_t)((et.variants)).len);
            if ((et.kind) == batt_m_checker_TypeKind_IntEnum) {
                total = ((int64_t)((et.enum_values)).len);
            }
            batt_mut_slice_bool seen = _batt_new_slice_fill_bool(arena, false, total, __FILE__, __LINE__);
            int64_t seen_cnt = INT64_C(0);
            bool has_wildcard = false;
            int64_t ai = INT64_C(0);
            while (ai < ((int64_t)((s.arms)).len)) {
                batt_m_ast_MatchArm arm = _batt_slice_get_m_ast_MatchArm((s.arms), ai, __FILE__, __LINE__);
                if (arm.is_wildcard) {
                    if (ai != batt_sub_i64(((int64_t)((s.arms)).len), INT64_C(1))) {
                        batt_m_checker_Checker_fail(arena, self, (arm.pos), BATT_TEXT("wildcard '_' must be the last match arm"));
                        return;
                    }
                    if (seen_cnt == total) {
                        batt_m_checker_Checker_fail(arena, self, (arm.pos), BATT_TEXT("unreachable wildcard '_' in match (all variants already covered)"));
                        return;
                    }
                    has_wildcard = true;
                    batt_m_checker_Checker_check_block(arena, self, (arm.body));
                    if (self->has_err) {
                        return;
                    }
                    ai = batt_add_i64(ai, INT64_C(1));
                    continue;
                }
                bool is_or = (((int64_t)((arm.patterns)).len) > INT64_C(1));
                int64_t pi = INT64_C(0);
                while (pi < ((int64_t)((arm.patterns)).len)) {
                    batt_m_ast_MatchPattern pat = _batt_slice_get_m_ast_MatchPattern((arm.patterns), pi, __FILE__, __LINE__);
                    int64_t pat_tid = batt_m_checker_Checker_lookup_type(arena, self, (pat.pos), (pat.module_name), (pat.type_name));
                    if (self->has_err) {
                        return;
                    }
                    if (pat_tid != enum_id) {
                        batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("match arm type does not match target enum"));
                        return;
                    }
                    if ((et.kind) == batt_m_checker_TypeKind_IntEnum) {
                        int64_t eidx = batt_m_checker_fn_find_enum_value(arena, et, (pat.item_name));
                        if (eidx < INT64_C(0)) {
                            batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("unknown enumerator in match arm"));
                            return;
                        }
                        if (_batt_mut_slice_get_bool(seen, eidx, __FILE__, __LINE__)) {
                            batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("duplicate match arm"));
                            return;
                        }
                        if (batt_text_len((pat.bind_name)) > INT64_C(0)) {
                            batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("integer enum variant has no payload"));
                            return;
                        }
                        _batt_mut_slice_set_bool(seen, eidx, true, __FILE__, __LINE__);
                        seen_cnt = batt_add_i64(seen_cnt, INT64_C(1));
                    } else {
                        int64_t vidx = batt_m_checker_fn_find_variant(arena, et, (pat.item_name));
                        if (vidx < INT64_C(0)) {
                            batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("unknown variant in match arm"));
                            return;
                        }
                        if (_batt_mut_slice_get_bool(seen, vidx, __FILE__, __LINE__)) {
                            batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("duplicate match arm"));
                            return;
                        }
                        batt_m_checker_VariantInfo vi = _batt_slice_get_m_checker_VariantInfo((et.variants), vidx, __FILE__, __LINE__);
                        if ((vi.has_payload) && (batt_text_len((pat.bind_name)) == INT64_C(0))) {
                            batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("variant requires a payload binding"));
                            return;
                        }
                        if ((!((vi.has_payload))) && (batt_text_len((pat.bind_name)) > INT64_C(0))) {
                            batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("variant has no payload"));
                            return;
                        }
                        if ((is_or && (batt_text_len((pat.bind_name)) > INT64_C(0))) && (!(batt_text_eq((pat.bind_name), BATT_TEXT("_"))))) {
                            batt_m_checker_Checker_fail(arena, self, (pat.pos), BATT_TEXT("cannot bind variable in OR match pattern"));
                            return;
                        }
                        _batt_mut_slice_set_bool(seen, vidx, true, __FILE__, __LINE__);
                        seen_cnt = batt_add_i64(seen_cnt, INT64_C(1));
                    }
                    pi = batt_add_i64(pi, INT64_C(1));
                }
                if (((et.kind) == batt_m_checker_TypeKind_TaggedEnum) && (!(is_or))) {
                    batt_m_ast_MatchPattern pat0 = _batt_slice_get_m_ast_MatchPattern((arm.patterns), INT64_C(0), __FILE__, __LINE__);
                    batt_m_checker_VariantInfo vi = _batt_slice_get_m_checker_VariantInfo((et.variants), batt_m_checker_fn_find_variant(arena, et, (pat0.item_name)), __FILE__, __LINE__);
                    batt_m_checker_Checker_push_scope(arena, self);
                    if ((vi.has_payload) && (!(batt_text_eq((pat0.bind_name), BATT_TEXT("_"))))) {
                        int64_t bd = INT64_C(0);
                        if (batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (vi.payload))) {
                            bd = (target.depth);
                        }
                        batt_m_checker_Checker_declare_var(arena, self, (pat0.pos), ((batt_m_checker_VarInfo){ .name = (pat0.bind_name), .typ = (vi.payload), .is_mut = false, .is_param = false, .decl_depth = (self->arena_depth), .val_depth = bd, .scope_level = (self->scope_level) }));
                    }
                    int64_t si = INT64_C(0);
                    while (si < ((int64_t)(((arm.body)->stmts)).len)) {
                        batt_m_checker_Checker_check_stmt(arena, self, _batt_slice_get_m_ast_Stmt(((arm.body)->stmts), si, __FILE__, __LINE__));
                        if (self->has_err) {
                            batt_m_checker_Checker_pop_scope(arena, self);
                            return;
                        }
                        si = batt_add_i64(si, INT64_C(1));
                    }
                    batt_m_checker_Checker_pop_scope(arena, self);
                } else {
                    batt_m_checker_Checker_check_block(arena, self, (arm.body));
                    if (self->has_err) {
                        return;
                    }
                }
                ai = batt_add_i64(ai, INT64_C(1));
            }
            if ((!(has_wildcard)) && (seen_cnt != total)) {
                batt_m_checker_Checker_fail(arena, self, (s.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("non-exhaustive match on "), (et.name) }, 2));
            }
            break;
        }
        case batt_m_ast_Stmt_tag_Call: {
            batt_m_ast_CallStmt s = _batt_m_55.data.Call;
            {
                batt_m_ast_Expr _batt_m_59 = (*((s.expr)));
                switch (_batt_m_59.tag) {
                case batt_m_ast_Expr_tag_Call: {
                    batt_m_ast_CallExpr ce = _batt_m_59.data.Call;
                    batt_m_checker_Checker_check_call(arena, self, ce);
                    break;
                }
                default: {
                    batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("call statement expression must be a call"));
                    break;
                }
                }
            }
            break;
        }
        case batt_m_ast_Stmt_tag_Return: {
            batt_m_ast_ReturnStmt s = _batt_m_55.data.Return;
            batt_m_checker_FuncInfo fi = _batt_mut_slice_get_m_checker_FuncInfo((self->funcs), (self->cur_func_id), __FILE__, __LINE__);
            if (!(((fi.sig).has_return))) {
                {
                    batt_m_ast_OptExpr _batt_m_60 = (s.value);
                    switch (_batt_m_60.tag) {
                    case batt_m_ast_OptExpr_tag_Some: {
                        batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("cannot return a value from a void function"));
                        break;
                    }
                    case batt_m_ast_OptExpr_tag_None: {
                        break;
                    }
                    }
                }
                return;
            }
            {
                batt_m_ast_OptExpr _batt_m_61 = (s.value);
                switch (_batt_m_61.tag) {
                case batt_m_ast_OptExpr_tag_None: {
                    batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("missing return value"));
                    break;
                }
                case batt_m_ast_OptExpr_tag_Some: {
                    const batt_m_ast_Expr *val_expr = _batt_m_61.data.Some;
                    batt_m_checker_ExprRes vr = batt_m_checker_Checker_check_expr_expected(arena, self, val_expr, true, ((fi.sig).return_type));
                    if (self->has_err) {
                        return;
                    }
                    if (!(batt_m_checker_fn_type_compatible(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (vr.typ), ((fi.sig).return_type)))) {
                        batt_m_checker_Checker_fail(arena, self, (s.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("return type mismatch: got "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (vr.typ)), BATT_TEXT(", want "), batt_m_checker_fn_type_str(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ((fi.sig).return_type)) }, 4));
                        return;
                    }
                    if (batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), ((fi.sig).return_type)) && ((vr.depth) > INT64_C(0))) {
                        batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("cannot return arena-local value without 'keep'"));
                        return;
                    }
                    break;
                }
                }
            }
            break;
        }
        }
    }
}

static batt_m_checker_Type batt_m_checker_fn_void_type(batt_arena *arena) {
    (void)arena;
    return ((batt_m_checker_Type){ .is_ptr = false, .is_slice = false, .is_mut = false, .type_id = batt_neg_i64(INT64_C(1)) });
}

static batt_m_checker_Type batt_m_checker_fn_value_type(batt_arena *arena, int64_t tid) {
    (void)arena;
    return ((batt_m_checker_Type){ .is_ptr = false, .is_slice = false, .is_mut = false, .type_id = tid });
}

static int64_t batt_m_checker_fn_underlying_id(batt_arena *arena, batt_slice_m_checker_NamedType types, int64_t tid) {
    (void)arena;
    int64_t cur = tid;
    while (((cur >= INT64_C(0)) && ((_batt_slice_get_m_checker_NamedType(types, cur, __FILE__, __LINE__).kind) == batt_m_checker_TypeKind_Refined)) && ((_batt_slice_get_m_checker_NamedType(types, cur, __FILE__, __LINE__).base_id) >= INT64_C(0))) {
        cur = (_batt_slice_get_m_checker_NamedType(types, cur, __FILE__, __LINE__).base_id);
    }
    return cur;
}

static batt_m_checker_Type batt_m_checker_fn_type_underlying(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t) {
    (void)arena;
    if ((t.type_id) < INT64_C(0)) {
        return t;
    }
    return ((batt_m_checker_Type){ .is_ptr = (t.is_ptr), .is_slice = (t.is_slice), .is_mut = (t.is_mut), .type_id = batt_m_checker_fn_underlying_id(arena, types, (t.type_id)) });
}

static bool batt_m_checker_fn_type_equal(batt_arena *arena, batt_m_checker_Type a, batt_m_checker_Type b) {
    (void)arena;
    return (((((a.is_ptr) == (b.is_ptr)) && ((a.is_slice) == (b.is_slice))) && ((a.is_mut) == (b.is_mut))) && ((a.type_id) == (b.type_id)));
}

static bool batt_m_checker_fn_type_compatible(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type actual, batt_m_checker_Type target) {
    (void)arena;
    if (((actual.is_ptr) != (target.is_ptr)) || ((actual.is_slice) != (target.is_slice))) {
        return false;
    }
    if (((((actual.is_ptr) || (actual.is_slice))) && (!((actual.is_mut)))) && (target.is_mut)) {
        return false;
    }
    if (((actual.type_id) < INT64_C(0)) || ((target.type_id) < INT64_C(0))) {
        return ((actual.type_id) == (target.type_id));
    }
    return (batt_m_checker_fn_underlying_id(arena, types, (actual.type_id)) == batt_m_checker_fn_underlying_id(arena, types, (target.type_id)));
}

static bool batt_m_checker_fn_type_is_effect(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t) {
    (void)arena;
    if ((t.type_id) < INT64_C(0)) {
        return false;
    }
    int64_t u = batt_m_checker_fn_underlying_id(arena, types, (t.type_id));
    return ((_batt_slice_get_m_checker_NamedType(types, u, __FILE__, __LINE__).kind) == batt_m_checker_TypeKind_Effect);
}

static bool batt_m_checker_fn_type_is_int(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t) {
    (void)arena;
    if (((t.is_ptr) || (t.is_slice)) || ((t.type_id) < INT64_C(0))) {
        return false;
    }
    int64_t u = batt_m_checker_fn_underlying_id(arena, types, (t.type_id));
    batt_m_checker_TypeKind k = (_batt_slice_get_m_checker_NamedType(types, u, __FILE__, __LINE__).kind);
    return ((k == batt_m_checker_TypeKind_U8) || (k == batt_m_checker_TypeKind_I64));
}

static batt_text batt_m_checker_fn_type_str(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t) {
    (void)arena;
    if ((t.type_id) < INT64_C(0)) {
        return BATT_TEXT("<void>");
    }
    batt_text name = (_batt_slice_get_m_checker_NamedType(types, (t.type_id), __FILE__, __LINE__).name);
    batt_m_strbuf_StrBuf b = batt_m_strbuf_make(arena);
    if (t.is_slice) {
        if (t.is_mut) {
            batt_m_strbuf_StrBuf_push_text(arena, &(b), BATT_TEXT("mut "));
        }
        batt_m_strbuf_StrBuf_push_text(arena, &(b), name);
        batt_m_strbuf_StrBuf_push_text(arena, &(b), BATT_TEXT("[]"));
        return batt_m_strbuf_StrBuf_to_text(arena, &(b));
    }
    if (t.is_ptr) {
        if (t.is_mut) {
            batt_m_strbuf_StrBuf_push_text(arena, &(b), BATT_TEXT("mut "));
        }
        batt_m_strbuf_StrBuf_push_text(arena, &(b), name);
        batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)42));
        return batt_m_strbuf_StrBuf_to_text(arena, &(b));
    }
    return name;
}

static bool batt_m_checker_fn_contains_mut_ref_dfs(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t, batt_mut_slice_bool seen) {
    (void)arena;
    if ((t.is_ptr) || (t.is_slice)) {
        return (t.is_mut);
    }
    if ((t.type_id) < INT64_C(0)) {
        return false;
    }
    int64_t u = batt_m_checker_fn_underlying_id(arena, types, (t.type_id));
    if (_batt_mut_slice_get_bool(seen, u, __FILE__, __LINE__)) {
        return false;
    }
    _batt_mut_slice_set_bool(seen, u, true, __FILE__, __LINE__);
    batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType(types, u, __FILE__, __LINE__);
    if ((nt.kind) == batt_m_checker_TypeKind_Struct) {
        int64_t i = INT64_C(0);
        while (i < ((int64_t)((nt.fields)).len)) {
            if (batt_m_checker_fn_contains_mut_ref_dfs(arena, types, (_batt_slice_get_m_checker_FieldInfo((nt.fields), i, __FILE__, __LINE__).typ), seen)) {
                return true;
            }
            i = batt_add_i64(i, INT64_C(1));
        }
    } else if ((nt.kind) == batt_m_checker_TypeKind_TaggedEnum) {
        int64_t i = INT64_C(0);
        while (i < ((int64_t)((nt.variants)).len)) {
            batt_m_checker_VariantInfo v = _batt_slice_get_m_checker_VariantInfo((nt.variants), i, __FILE__, __LINE__);
            if ((v.has_payload) && batt_m_checker_fn_contains_mut_ref_dfs(arena, types, (v.payload), seen)) {
                return true;
            }
            i = batt_add_i64(i, INT64_C(1));
        }
    }
    return false;
}

static bool batt_m_checker_fn_type_contains_mut_ref(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t) {
    (void)arena;
    if ((t.is_ptr) || (t.is_slice)) {
        return (t.is_mut);
    }
    if ((t.type_id) < INT64_C(0)) {
        return false;
    }
    batt_mut_slice_bool seen = _batt_new_slice_fill_bool(arena, false, ((int64_t)(types).len), __FILE__, __LINE__);
    return batt_m_checker_fn_contains_mut_ref_dfs(arena, types, t, seen);
}

static bool batt_m_checker_fn_contains_arena_ref_dfs(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t, batt_mut_slice_bool seen) {
    (void)arena;
    if ((t.is_ptr) || (t.is_slice)) {
        return true;
    }
    if ((t.type_id) < INT64_C(0)) {
        return false;
    }
    int64_t u = batt_m_checker_fn_underlying_id(arena, types, (t.type_id));
    if ((_batt_slice_get_m_checker_NamedType(types, u, __FILE__, __LINE__).kind) == batt_m_checker_TypeKind_Text) {
        return true;
    }
    if (_batt_mut_slice_get_bool(seen, u, __FILE__, __LINE__)) {
        return false;
    }
    _batt_mut_slice_set_bool(seen, u, true, __FILE__, __LINE__);
    batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType(types, u, __FILE__, __LINE__);
    if ((nt.kind) == batt_m_checker_TypeKind_Struct) {
        int64_t i = INT64_C(0);
        while (i < ((int64_t)((nt.fields)).len)) {
            if (batt_m_checker_fn_contains_arena_ref_dfs(arena, types, (_batt_slice_get_m_checker_FieldInfo((nt.fields), i, __FILE__, __LINE__).typ), seen)) {
                return true;
            }
            i = batt_add_i64(i, INT64_C(1));
        }
    } else if ((nt.kind) == batt_m_checker_TypeKind_TaggedEnum) {
        int64_t i = INT64_C(0);
        while (i < ((int64_t)((nt.variants)).len)) {
            batt_m_checker_VariantInfo v = _batt_slice_get_m_checker_VariantInfo((nt.variants), i, __FILE__, __LINE__);
            if ((v.has_payload) && batt_m_checker_fn_contains_arena_ref_dfs(arena, types, (v.payload), seen)) {
                return true;
            }
            i = batt_add_i64(i, INT64_C(1));
        }
    }
    return false;
}

static bool batt_m_checker_fn_type_contains_arena_ref(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t) {
    (void)arena;
    if ((t.is_ptr) || (t.is_slice)) {
        return true;
    }
    if ((t.type_id) < INT64_C(0)) {
        return false;
    }
    int64_t u = batt_m_checker_fn_underlying_id(arena, types, (t.type_id));
    if ((_batt_slice_get_m_checker_NamedType(types, u, __FILE__, __LINE__).kind) == batt_m_checker_TypeKind_Text) {
        return true;
    }
    batt_mut_slice_bool seen = _batt_new_slice_fill_bool(arena, false, ((int64_t)(types).len), __FILE__, __LINE__);
    return batt_m_checker_fn_contains_arena_ref_dfs(arena, types, t, seen);
}

static bool batt_m_checker_fn_sig_equal(batt_arena *arena, batt_m_checker_ResolvedSig a, batt_m_checker_ResolvedSig b) {
    (void)arena;
    if ((a.has_semi) != (b.has_semi)) {
        return false;
    }
    if ((((int64_t)((a.effect_params)).len) != ((int64_t)((b.effect_params)).len)) || (((int64_t)((a.pure_params)).len) != ((int64_t)((b.pure_params)).len))) {
        return false;
    }
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((a.effect_params)).len)) {
        if (!(batt_m_checker_fn_type_equal(arena, _batt_slice_get_m_checker_Type((a.effect_params), i, __FILE__, __LINE__), _batt_slice_get_m_checker_Type((b.effect_params), i, __FILE__, __LINE__)))) {
            return false;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    int64_t j = INT64_C(0);
    while (j < ((int64_t)((a.pure_params)).len)) {
        if (!(batt_m_checker_fn_type_equal(arena, _batt_slice_get_m_checker_Type((a.pure_params), j, __FILE__, __LINE__), _batt_slice_get_m_checker_Type((b.pure_params), j, __FILE__, __LINE__)))) {
            return false;
        }
        j = batt_add_i64(j, INT64_C(1));
    }
    if ((a.has_return) != (b.has_return)) {
        return false;
    }
    if ((a.has_return) && (!(batt_m_checker_fn_type_equal(arena, (a.return_type), (b.return_type))))) {
        return false;
    }
    return true;
}

static int64_t batt_m_checker_fn_find_field(batt_arena *arena, batt_m_checker_NamedType nt, batt_text name) {
    (void)arena;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((nt.fields)).len)) {
        if (batt_text_eq((_batt_slice_get_m_checker_FieldInfo((nt.fields), i, __FILE__, __LINE__).name), name)) {
            return i;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static int64_t batt_m_checker_fn_find_enum_value(batt_arena *arena, batt_m_checker_NamedType nt, batt_text name) {
    (void)arena;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((nt.enum_values)).len)) {
        if (batt_text_eq((_batt_slice_get_m_checker_EnumValueInfo((nt.enum_values), i, __FILE__, __LINE__).name), name)) {
            return i;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static int64_t batt_m_checker_fn_find_variant(batt_arena *arena, batt_m_checker_NamedType nt, batt_text name) {
    (void)arena;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((nt.variants)).len)) {
        if (batt_text_eq((_batt_slice_get_m_checker_VariantInfo((nt.variants), i, __FILE__, __LINE__).name), name)) {
            return i;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static int64_t batt_m_checker_fn_find_op(batt_arena *arena, batt_m_checker_NamedType nt, batt_text name) {
    (void)arena;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((nt.ops)).len)) {
        if (batt_text_eq((_batt_slice_get_m_checker_OpInfo((nt.ops), i, __FILE__, __LINE__).name), name)) {
            return i;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static batt_text batt_m_codegen_emit_header(batt_arena *arena, batt_m_ast_PlatformFile pf, bool emit_lines) {
    (void)arena;
    batt_m_strbuf_StrBuf *b = _batt_new_m_strbuf_StrBuf(arena, _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__));
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt runtime>"));
    batt_m_codegen_fn_emit_runtime_header(arena, b);
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt generated>"));
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((pf.decls)).len)) {
        {
            batt_m_ast_PlatformDecl _batt_m_62 = _batt_slice_get_m_ast_PlatformDecl((pf.decls), i, __FILE__, __LINE__);
            switch (_batt_m_62.tag) {
            case batt_m_ast_PlatformDecl_tag_OpaqueType: {
                batt_m_ast_OpaqueTypeDecl d = _batt_m_62.data.OpaqueType;
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("typedef struct batt_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" batt_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(";"));
                break;
            }
            case batt_m_ast_PlatformDecl_tag_Effect: {
                batt_m_ast_EffectDecl d = _batt_m_62.data.Effect;
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("typedef struct batt_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" batt_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(";"));
                break;
            }
            case batt_m_ast_PlatformDecl_tag_RefinedType: {
                batt_m_ast_RefinedTypeDecl d = _batt_m_62.data.RefinedType;
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("typedef "));
                batt_m_strbuf_StrBuf_push_text(arena, b, batt_m_codegen_fn_c_type_name(arena, (d.base_name)));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" batt_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(";"));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("BATT_DEFINE_SLICE("));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", batt_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(")"));
                break;
            }
            case batt_m_ast_PlatformDecl_tag_Struct: {
                batt_m_ast_StructDecl d = _batt_m_62.data.Struct;
                batt_m_codegen_fn_emit_bp_struct(arena, b, d);
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("BATT_DEFINE_SLICE("));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", batt_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(")"));
                break;
            }
            case batt_m_ast_PlatformDecl_tag_Enum: {
                batt_m_ast_EnumDecl d = _batt_m_62.data.Enum;
                batt_m_codegen_fn_emit_bp_enum(arena, b, d);
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("BATT_DEFINE_SLICE("));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", batt_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(")"));
                break;
            }
            case batt_m_ast_PlatformDecl_tag_Entry: {
                batt_m_ast_EntryDecl d = _batt_m_62.data.Entry;
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
                batt_m_strbuf_StrBuf_push_text(arena, b, batt_m_codegen_fn_c_ast_return_type(arena, ((d.sig).return_type)));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" batt_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
                batt_m_strbuf_StrBuf_push_text(arena, b, batt_m_codegen_fn_format_ast_params(arena, (d.sig), BATT_TEXT("batt_arena *arena")));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
                break;
            }
            case batt_m_ast_PlatformDecl_tag_Operation: {
                batt_m_ast_OperationDecl d = _batt_m_62.data.Operation;
                batt_text recv = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, const batt_"), (d.type_name), BATT_TEXT(" *self") }, 3);
                if (d.mutate) {
                    recv = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, batt_"), (d.type_name), BATT_TEXT(" *self") }, 3);
                }
                batt_m_strbuf_StrBuf_push_text(arena, b, batt_m_codegen_fn_c_ast_return_type(arena, ((d.sig).return_type)));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" batt_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.type_name));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)95));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
                batt_m_strbuf_StrBuf_push_text(arena, b, batt_m_codegen_fn_format_ast_params(arena, (d.sig), recv));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
                break;
            }
            }
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return batt_m_strbuf_StrBuf_to_text(arena, b);
}

static batt_text batt_m_codegen_emit_source(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_text header_name, bool emit_lines) {
    (void)arena;
    batt_m_strbuf_StrBuf *b = _batt_new_m_strbuf_StrBuf(arena, _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(32768), __FILE__, __LINE__));
    batt_slice_m_codegen_UseMapEntry empty_u = ((batt_slice_m_codegen_UseMapEntry){ .ptr = NULL, .len = 0 });
    batt_slice_m_codegen_RenameEntry empty_r = ((batt_slice_m_codegen_RenameEntry){ .ptr = NULL, .len = 0 });
    batt_m_codegen_ScopeVar dummy_sv = ((batt_m_codegen_ScopeVar){ .name = BATT_TEXT(""), .typ = batt_m_codegen_fn_void_t(arena), .scope_level = INT64_C(0) });
    batt_m_codegen_HelperEntry dummy_he = ((batt_m_codegen_HelperEntry){ .key = BATT_TEXT(""), .typ = batt_m_codegen_fn_void_t(arena) });
    batt_m_codegen_Emitter *em = _batt_new_m_codegen_Emitter(arena, ((batt_m_codegen_Emitter){ .prog = prog, .emit_lines = emit_lines, .cur_mod_idx = batt_neg_i64(INT64_C(1)), .cur_uses = empty_u, .cur_func_id = batt_neg_i64(INT64_C(1)), .cur_ret_type = batt_m_codegen_fn_void_t(arena), .in_refined_pred = false, .refined_self_type = batt_m_codegen_fn_void_t(arena), .vars = _batt_new_slice_fill_m_codegen_ScopeVar(arena, dummy_sv, INT64_C(64), __FILE__, __LINE__), .var_cnt = INT64_C(0), .scope_level = INT64_C(0), .renames = empty_r, .match_seq = INT64_C(0), .arena_seq = INT64_C(0), .arena_marks = _batt_new_slice_fill_text(arena, BATT_TEXT(""), INT64_C(16), __FILE__, __LINE__), .arena_mark_cnt = INT64_C(0), .loop_arena_depths = _batt_new_slice_fill_i64(arena, INT64_C(0), INT64_C(16), __FILE__, __LINE__), .loop_depth = INT64_C(0), .new_helpers = _batt_new_slice_fill_m_codegen_HelperEntry(arena, dummy_he, INT64_C(32), __FILE__, __LINE__), .new_helper_cnt = INT64_C(0), .keep_helpers = _batt_new_slice_fill_m_codegen_HelperEntry(arena, dummy_he, INT64_C(32), __FILE__, __LINE__), .keep_helper_cnt = INT64_C(0), .inspect_helpers = _batt_new_slice_fill_m_codegen_HelperEntry(arena, dummy_he, INT64_C(32), __FILE__, __LINE__), .inspect_helper_cnt = INT64_C(0) }));
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("#include "));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
    batt_m_strbuf_StrBuf_push_c_escaped(arena, b, header_name);
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(""));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt generated>"));
    int64_t mi = INT64_C(0);
    while (mi < ((int64_t)((prog.modules)).len)) {
        batt_m_codegen_fn_emit_named_type_group(arena, b, (prog.types), (_batt_slice_get_m_checker_ModuleInfo((prog.modules), mi, __FILE__, __LINE__).all_type_ids));
        mi = batt_add_i64(mi, INT64_C(1));
    }
    batt_m_codegen_fn_emit_named_type_group(arena, b, (prog.types), (prog.main_type_ids));
    int64_t ti = INT64_C(0);
    while (ti < ((int64_t)((prog.types)).len)) {
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType((prog.types), ti, __FILE__, __LINE__);
        if ((nt.kind) == batt_m_checker_TypeKind_Refined) {
            batt_m_codegen_Emitter_emit_refined_pred(arena, em, b, nt);
        }
        ti = batt_add_i64(ti, INT64_C(1));
    }
    int64_t si = INT64_C(0);
    while (si < ((int64_t)((prog.types)).len)) {
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType((prog.types), si, __FILE__, __LINE__);
        if (((nt.kind) == batt_m_checker_TypeKind_Struct) && batt_m_codegen_fn_struct_has_refined_field(arena, (prog.types), nt)) {
            batt_m_codegen_Emitter_emit_struct_ctor(arena, em, b, nt);
        }
        si = batt_add_i64(si, INT64_C(1));
    }
    int64_t pti = INT64_C(0);
    while (pti < ((int64_t)((prog.platform_type_ids)).len)) {
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType((prog.types), _batt_slice_get_i64((prog.platform_type_ids), pti, __FILE__, __LINE__), __FILE__, __LINE__);
        int64_t oi = INT64_C(0);
        while (oi < ((int64_t)((nt.ops)).len)) {
            batt_m_checker_OpInfo op = _batt_slice_get_m_checker_OpInfo((nt.ops), oi, __FILE__, __LINE__);
            if (batt_m_codegen_fn_op_needs_wrapper(arena, (prog.types), op)) {
                em->cur_mod_idx = batt_neg_i64(INT64_C(1));
                em->cur_func_id = batt_neg_i64(INT64_C(1));
                em->cur_ret_type = ((op.sig).return_type);
                batt_m_codegen_Emitter_set_uses(arena, em, ((prog.source_file).uses));
                batt_m_codegen_Emitter_setup_param_scope(arena, em, ((op.decl).sig), (op.sig));
                batt_text recv = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, const batt_"), (nt.name), BATT_TEXT(" *self") }, 3);
                if (op.mutate) {
                    recv = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, batt_"), (nt.name), BATT_TEXT(" *self") }, 3);
                }
                batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, (prog.types), ((op.decl).sig), (op.sig), recv);
                batt_text arg_names = batt_m_codegen_fn_format_arg_names(arena, ((op.decl).sig), BATT_TEXT("arena, self"));
                batt_text ret_ct = batt_m_codegen_fn_c_resolved_return_type(arena, (prog.types), (op.sig));
                batt_text label = batt_text_join(arena, (const batt_text[]){ (nt.name), BATT_TEXT("."), (op.name) }, 3);
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("static inline "));
                batt_m_strbuf_StrBuf_push_text(arena, b, ret_ct);
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" _batt_call_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (nt.name));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)95));
                batt_m_strbuf_StrBuf_push_text(arena, b, (op.name));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
                batt_m_strbuf_StrBuf_push_text(arena, b, (fp.params_str));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(", const char *_batt_file, int _batt_line) {"));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)_batt_file;"));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)_batt_line;"));
                batt_m_codegen_Emitter_emit_param_refinements(arena, em, b, ((op.decl).sig), (op.sig), true, BATT_TEXT("    "));
                batt_m_codegen_Emitter_emit_contract_list(arena, em, b, ((op.decl).contracts), false, true, label, BATT_TEXT("    "));
                if (!(((op.sig).has_return))) {
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    batt_"));
                    batt_m_strbuf_StrBuf_push_text(arena, b, (nt.name));
                    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)95));
                    batt_m_strbuf_StrBuf_push_text(arena, b, (op.name));
                    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
                    batt_m_strbuf_StrBuf_push_text(arena, b, arg_names);
                    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
                    batt_m_codegen_Emitter_emit_contract_list(arena, em, b, ((op.decl).contracts), true, true, label, BATT_TEXT("    "));
                } else {
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    "));
                    batt_m_codegen_fn_push_param_decl(arena, b, ret_ct, BATT_TEXT("_batt_result"));
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" = batt_"));
                    batt_m_strbuf_StrBuf_push_text(arena, b, (nt.name));
                    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)95));
                    batt_m_strbuf_StrBuf_push_text(arena, b, (op.name));
                    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
                    batt_m_strbuf_StrBuf_push_text(arena, b, arg_names);
                    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
                    if (batt_m_codegen_fn_is_refined_type(arena, (prog.types), ((op.sig).return_type))) {
                        batt_text rkey = (_batt_slice_get_m_checker_NamedType((prog.types), (((op.sig).return_type).type_id), __FILE__, __LINE__).slice_key);
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    _BATT_CONTRACT_AT(_batt_pred_"));
                        batt_m_strbuf_StrBuf_push_text(arena, b, rkey);
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("(_batt_result), "));
                        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("refinement failed: "));
                        batt_m_strbuf_StrBuf_push_text(arena, b, rkey);
                        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(", _batt_file, _batt_line);"));
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
                    }
                    batt_m_codegen_Emitter_emit_contract_list(arena, em, b, ((op.decl).contracts), true, true, label, BATT_TEXT("    "));
                    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return _batt_result;"));
                }
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
            }
            oi = batt_add_i64(oi, INT64_C(1));
        }
        pti = batt_add_i64(pti, INT64_C(1));
    }
    int64_t fi_idx = INT64_C(0);
    while (fi_idx < ((int64_t)((prog.funcs)).len)) {
        batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo((prog.funcs), fi_idx, __FILE__, __LINE__);
        if (!((fi.is_entry))) {
            batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, (prog.types), ((fi.decl).sig), (fi.sig), batt_m_codegen_fn_func_leading_param(arena, (prog.types), fi));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("static "));
            batt_m_strbuf_StrBuf_push_text(arena, b, batt_m_codegen_fn_c_resolved_return_type(arena, (prog.types), (fi.sig)));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)32));
            batt_m_strbuf_StrBuf_push_text(arena, b, (fi.cname));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
            batt_m_strbuf_StrBuf_push_text(arena, b, (fp.params_str));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
        }
        fi_idx = batt_add_i64(fi_idx, INT64_C(1));
    }
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    int64_t wi = INT64_C(0);
    while (wi < ((int64_t)((prog.funcs)).len)) {
        batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo((prog.funcs), wi, __FILE__, __LINE__);
        if (batt_m_codegen_fn_func_needs_wrapper(arena, prog, fi)) {
            em->cur_func_id = wi;
            em->cur_ret_type = ((fi.sig).return_type);
            batt_m_codegen_Emitter_set_func_context(arena, em, fi);
            batt_m_codegen_Emitter_setup_param_scope(arena, em, ((fi.decl).sig), (fi.sig));
            batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, (prog.types), ((fi.decl).sig), (fi.sig), batt_m_codegen_fn_func_leading_param(arena, (prog.types), fi));
            batt_text arg_names = batt_m_codegen_fn_format_arg_names(arena, ((fi.decl).sig), batt_m_codegen_fn_func_leading_args(arena, fi));
            batt_text ret_ct = batt_m_codegen_fn_c_resolved_return_type(arena, (prog.types), (fi.sig));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("static inline "));
            batt_m_strbuf_StrBuf_push_text(arena, b, ret_ct);
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" _batt_call_fn_"));
            batt_m_strbuf_StrBuf_push_text(arena, b, (fi.cname));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
            batt_m_strbuf_StrBuf_push_text(arena, b, (fp.params_str));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(", const char *_batt_file, int _batt_line) {"));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)_batt_file;"));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)_batt_line;"));
            batt_m_codegen_Emitter_emit_param_refinements(arena, em, b, ((fi.decl).sig), (fi.sig), true, BATT_TEXT("    "));
            batt_m_codegen_Emitter_emit_func_contracts(arena, em, b, fi, false, true, BATT_TEXT("    "));
            if (!(((fi.sig).has_return))) {
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    "));
                batt_m_strbuf_StrBuf_push_text(arena, b, (fi.cname));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
                batt_m_strbuf_StrBuf_push_text(arena, b, arg_names);
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
            } else {
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    return "));
                batt_m_strbuf_StrBuf_push_text(arena, b, (fi.cname));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
                batt_m_strbuf_StrBuf_push_text(arena, b, arg_names);
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
            }
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
        }
        wi = batt_add_i64(wi, INT64_C(1));
    }
    batt_m_strbuf_StrBuf *func_buf = _batt_new_m_strbuf_StrBuf(arena, _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(32768), __FILE__, __LINE__));
    int64_t f_i = INT64_C(0);
    while (f_i < ((int64_t)((prog.funcs)).len)) {
        batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo((prog.funcs), f_i, __FILE__, __LINE__);
        if (f_i > INT64_C(0)) {
            batt_m_strbuf_StrBuf_push_byte(arena, func_buf, ((uint8_t)10));
        }
        em->cur_func_id = f_i;
        em->cur_ret_type = ((fi.sig).return_type);
        em->arena_mark_cnt = INT64_C(0);
        em->loop_depth = INT64_C(0);
        batt_m_codegen_Emitter_set_func_context(arena, em, fi);
        batt_m_codegen_Emitter_setup_param_scope(arena, em, ((fi.decl).sig), (fi.sig));
        batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, (prog.types), ((fi.decl).sig), (fi.sig), batt_m_codegen_fn_func_leading_param(arena, (prog.types), fi));
        batt_m_codegen_fn_push_line_directive(arena, func_buf, emit_lines, (((fi.decl).pos).file), (((fi.decl).pos).line));
        if (!((fi.is_entry))) {
            batt_m_strbuf_StrBuf_push_text(arena, func_buf, BATT_TEXT("static "));
        }
        batt_m_strbuf_StrBuf_push_text(arena, func_buf, batt_m_codegen_fn_c_resolved_return_type(arena, (prog.types), (fi.sig)));
        batt_m_strbuf_StrBuf_push_byte(arena, func_buf, ((uint8_t)32));
        batt_m_strbuf_StrBuf_push_text(arena, func_buf, (fi.cname));
        batt_m_strbuf_StrBuf_push_byte(arena, func_buf, ((uint8_t)40));
        batt_m_strbuf_StrBuf_push_text(arena, func_buf, (fp.params_str));
        batt_m_strbuf_StrBuf_push_line(arena, func_buf, BATT_TEXT(") {"));
        batt_m_strbuf_StrBuf_push_line(arena, func_buf, BATT_TEXT("    (void)arena;"));
        if ((fi.recv_type_id) >= INT64_C(0)) {
            batt_m_strbuf_StrBuf_push_line(arena, func_buf, BATT_TEXT("    (void)self;"));
        }
        int64_t ui = INT64_C(0);
        while (ui < ((int64_t)((fp.unused_names)).len)) {
            batt_m_strbuf_StrBuf_push_text(arena, func_buf, BATT_TEXT("    (void)"));
            batt_m_strbuf_StrBuf_push_text(arena, func_buf, _batt_slice_get_text((fp.unused_names), ui, __FILE__, __LINE__));
            batt_m_strbuf_StrBuf_push_line(arena, func_buf, BATT_TEXT(";"));
            ui = batt_add_i64(ui, INT64_C(1));
        }
        if (fi.is_entry) {
            batt_m_codegen_Emitter_emit_param_refinements(arena, em, func_buf, ((fi.decl).sig), (fi.sig), false, BATT_TEXT("    "));
            batt_m_codegen_Emitter_emit_func_contracts(arena, em, func_buf, fi, false, false, BATT_TEXT("    "));
        }
        int64_t si2 = INT64_C(0);
        while (si2 < ((int64_t)((((fi.decl).body)->stmts)).len)) {
            batt_m_codegen_Emitter_emit_stmt(arena, em, func_buf, _batt_slice_get_m_ast_Stmt((((fi.decl).body)->stmts), si2, __FILE__, __LINE__), BATT_TEXT("    "));
            si2 = batt_add_i64(si2, INT64_C(1));
        }
        if ((!(((fi.sig).has_return))) && batt_m_codegen_fn_func_has_ensures(arena, prog, fi)) {
            batt_m_codegen_Emitter_emit_func_contracts(arena, em, func_buf, fi, true, false, BATT_TEXT("    "));
        }
        batt_m_strbuf_StrBuf_push_line(arena, func_buf, BATT_TEXT("}"));
        f_i = batt_add_i64(f_i, INT64_C(1));
    }
    batt_m_codegen_Emitter_emit_new_keep_helpers(arena, em, b);
    batt_m_codegen_Emitter_emit_inspect_helpers(arena, em, b);
    batt_m_strbuf_StrBuf_push_text(arena, b, batt_m_strbuf_StrBuf_to_text(arena, func_buf));
    return batt_m_strbuf_StrBuf_to_text(arena, b);
}

static batt_text batt_m_codegen_emit_common_header(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_text header_name, bool emit_lines) {
    (void)arena;
    batt_m_strbuf_StrBuf *b = _batt_new_m_strbuf_StrBuf(arena, _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__));
    batt_m_codegen_Emitter *em = batt_m_codegen_fn_new_emitter(arena, prog, emit_lines);
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#pragma once"));
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("#include "));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
    batt_m_strbuf_StrBuf_push_c_escaped(arena, b, header_name);
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(""));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt generated>"));
    int64_t mi = INT64_C(0);
    while (mi < ((int64_t)((prog.modules)).len)) {
        batt_m_codegen_fn_emit_named_type_group(arena, b, (prog.types), (_batt_slice_get_m_checker_ModuleInfo((prog.modules), mi, __FILE__, __LINE__).all_type_ids));
        mi = batt_add_i64(mi, INT64_C(1));
    }
    int64_t pti = INT64_C(0);
    while (pti < ((int64_t)((prog.platform_type_ids)).len)) {
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType((prog.types), _batt_slice_get_i64((prog.platform_type_ids), pti, __FILE__, __LINE__), __FILE__, __LINE__);
        if ((nt.kind) == batt_m_checker_TypeKind_Refined) {
            batt_m_codegen_Emitter_emit_refined_pred(arena, em, b, nt);
        }
        pti = batt_add_i64(pti, INT64_C(1));
    }
    int64_t m2 = INT64_C(0);
    while (m2 < ((int64_t)((prog.modules)).len)) {
        batt_slice_i64 tids = (_batt_slice_get_m_checker_ModuleInfo((prog.modules), m2, __FILE__, __LINE__).all_type_ids);
        int64_t t2 = INT64_C(0);
        while (t2 < ((int64_t)(tids).len)) {
            batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType((prog.types), _batt_slice_get_i64(tids, t2, __FILE__, __LINE__), __FILE__, __LINE__);
            if ((nt.kind) == batt_m_checker_TypeKind_Refined) {
                batt_m_codegen_Emitter_emit_refined_pred(arena, em, b, nt);
            }
            t2 = batt_add_i64(t2, INT64_C(1));
        }
        m2 = batt_add_i64(m2, INT64_C(1));
    }
    int64_t ps = INT64_C(0);
    while (ps < ((int64_t)((prog.platform_type_ids)).len)) {
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType((prog.types), _batt_slice_get_i64((prog.platform_type_ids), ps, __FILE__, __LINE__), __FILE__, __LINE__);
        if (((nt.kind) == batt_m_checker_TypeKind_Struct) && batt_m_codegen_fn_struct_has_refined_field(arena, (prog.types), nt)) {
            batt_m_codegen_Emitter_emit_struct_ctor(arena, em, b, nt);
        }
        ps = batt_add_i64(ps, INT64_C(1));
    }
    int64_t m3 = INT64_C(0);
    while (m3 < ((int64_t)((prog.modules)).len)) {
        batt_slice_i64 tids = (_batt_slice_get_m_checker_ModuleInfo((prog.modules), m3, __FILE__, __LINE__).all_type_ids);
        int64_t t3 = INT64_C(0);
        while (t3 < ((int64_t)(tids).len)) {
            batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType((prog.types), _batt_slice_get_i64(tids, t3, __FILE__, __LINE__), __FILE__, __LINE__);
            if (((nt.kind) == batt_m_checker_TypeKind_Struct) && batt_m_codegen_fn_struct_has_refined_field(arena, (prog.types), nt)) {
                batt_m_codegen_Emitter_emit_struct_ctor(arena, em, b, nt);
            }
            t3 = batt_add_i64(t3, INT64_C(1));
        }
        m3 = batt_add_i64(m3, INT64_C(1));
    }
    int64_t po = INT64_C(0);
    while (po < ((int64_t)((prog.platform_type_ids)).len)) {
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType((prog.types), _batt_slice_get_i64((prog.platform_type_ids), po, __FILE__, __LINE__), __FILE__, __LINE__);
        int64_t oi = INT64_C(0);
        while (oi < ((int64_t)((nt.ops)).len)) {
            batt_m_checker_OpInfo op = _batt_slice_get_m_checker_OpInfo((nt.ops), oi, __FILE__, __LINE__);
            if (batt_m_codegen_fn_op_needs_wrapper(arena, (prog.types), op)) {
                em->cur_mod_idx = batt_neg_i64(INT64_C(1));
                em->cur_func_id = batt_neg_i64(INT64_C(1));
                em->cur_ret_type = ((op.sig).return_type);
                batt_m_codegen_Emitter_set_uses(arena, em, ((prog.source_file).uses));
                batt_m_codegen_Emitter_setup_param_scope(arena, em, ((op.decl).sig), (op.sig));
                batt_text recv = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, const batt_"), (nt.name), BATT_TEXT(" *self") }, 3);
                if (op.mutate) {
                    recv = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, batt_"), (nt.name), BATT_TEXT(" *self") }, 3);
                }
                batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, (prog.types), ((op.decl).sig), (op.sig), recv);
                batt_text arg_names = batt_m_codegen_fn_format_arg_names(arena, ((op.decl).sig), BATT_TEXT("arena, self"));
                batt_text ret_ct = batt_m_codegen_fn_c_resolved_return_type(arena, (prog.types), (op.sig));
                batt_text label = batt_text_join(arena, (const batt_text[]){ (nt.name), BATT_TEXT("."), (op.name) }, 3);
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("static inline "));
                batt_m_strbuf_StrBuf_push_text(arena, b, ret_ct);
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" _batt_call_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (nt.name));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)95));
                batt_m_strbuf_StrBuf_push_text(arena, b, (op.name));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
                batt_m_strbuf_StrBuf_push_text(arena, b, (fp.params_str));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(", const char *_batt_file, int _batt_line) {"));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)_batt_file;"));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)_batt_line;"));
                batt_m_codegen_Emitter_emit_param_refinements(arena, em, b, ((op.decl).sig), (op.sig), true, BATT_TEXT("    "));
                batt_m_codegen_Emitter_emit_contract_list(arena, em, b, ((op.decl).contracts), false, true, label, BATT_TEXT("    "));
                if (!(((op.sig).has_return))) {
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    batt_"));
                    batt_m_strbuf_StrBuf_push_text(arena, b, (nt.name));
                    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)95));
                    batt_m_strbuf_StrBuf_push_text(arena, b, (op.name));
                    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
                    batt_m_strbuf_StrBuf_push_text(arena, b, arg_names);
                    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
                    batt_m_codegen_Emitter_emit_contract_list(arena, em, b, ((op.decl).contracts), true, true, label, BATT_TEXT("    "));
                } else {
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    "));
                    batt_m_codegen_fn_push_param_decl(arena, b, ret_ct, BATT_TEXT("_batt_result"));
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" = batt_"));
                    batt_m_strbuf_StrBuf_push_text(arena, b, (nt.name));
                    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)95));
                    batt_m_strbuf_StrBuf_push_text(arena, b, (op.name));
                    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
                    batt_m_strbuf_StrBuf_push_text(arena, b, arg_names);
                    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
                    if (batt_m_codegen_fn_is_refined_type(arena, (prog.types), ((op.sig).return_type))) {
                        batt_text rkey = (_batt_slice_get_m_checker_NamedType((prog.types), (((op.sig).return_type).type_id), __FILE__, __LINE__).slice_key);
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    _BATT_CONTRACT_AT(_batt_pred_"));
                        batt_m_strbuf_StrBuf_push_text(arena, b, rkey);
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("(_batt_result), "));
                        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("refinement failed: "));
                        batt_m_strbuf_StrBuf_push_text(arena, b, rkey);
                        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(", _batt_file, _batt_line);"));
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
                    }
                    batt_m_codegen_Emitter_emit_contract_list(arena, em, b, ((op.decl).contracts), true, true, label, BATT_TEXT("    "));
                    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return _batt_result;"));
                }
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
            }
            oi = batt_add_i64(oi, INT64_C(1));
        }
        po = batt_add_i64(po, INT64_C(1));
    }
    int64_t m4 = INT64_C(0);
    while (m4 < ((int64_t)((prog.modules)).len)) {
        batt_slice_i64 pfids = (_batt_slice_get_m_checker_ModuleInfo((prog.modules), m4, __FILE__, __LINE__).pub_func_ids);
        int64_t f4 = INT64_C(0);
        while (f4 < ((int64_t)(pfids).len)) {
            int64_t fid = _batt_slice_get_i64(pfids, f4, __FILE__, __LINE__);
            batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo((prog.funcs), fid, __FILE__, __LINE__);
            batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, (prog.types), ((fi.decl).sig), (fi.sig), batt_m_codegen_fn_func_leading_param(arena, (prog.types), fi));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("extern "));
            batt_m_strbuf_StrBuf_push_text(arena, b, batt_m_codegen_fn_c_resolved_return_type(arena, (prog.types), (fi.sig)));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)32));
            batt_m_strbuf_StrBuf_push_text(arena, b, (fi.cname));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
            batt_m_strbuf_StrBuf_push_text(arena, b, (fp.params_str));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
            f4 = batt_add_i64(f4, INT64_C(1));
        }
        m4 = batt_add_i64(m4, INT64_C(1));
    }
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    int64_t m5 = INT64_C(0);
    while (m5 < ((int64_t)((prog.modules)).len)) {
        batt_slice_i64 pfids = (_batt_slice_get_m_checker_ModuleInfo((prog.modules), m5, __FILE__, __LINE__).pub_func_ids);
        int64_t f5 = INT64_C(0);
        while (f5 < ((int64_t)(pfids).len)) {
            int64_t fid = _batt_slice_get_i64(pfids, f5, __FILE__, __LINE__);
            if (batt_m_codegen_fn_func_needs_wrapper(arena, prog, _batt_slice_get_m_checker_FuncInfo((prog.funcs), fid, __FILE__, __LINE__))) {
                batt_m_codegen_Emitter_emit_func_wrapper(arena, em, b, fid);
            }
            f5 = batt_add_i64(f5, INT64_C(1));
        }
        m5 = batt_add_i64(m5, INT64_C(1));
    }
    return batt_m_strbuf_StrBuf_to_text(arena, b);
}

static batt_text batt_m_codegen_emit_module_source(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_text common_header, int64_t mod_idx, bool emit_lines) {
    (void)arena;
    batt_m_strbuf_StrBuf *b = _batt_new_m_strbuf_StrBuf(arena, _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__));
    batt_m_codegen_Emitter *em = batt_m_codegen_fn_new_emitter(arena, prog, emit_lines);
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("#include "));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
    batt_m_strbuf_StrBuf_push_c_escaped(arena, b, common_header);
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(""));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt generated>"));
    batt_slice_i64 fids = (_batt_slice_get_m_checker_ModuleInfo((prog.modules), mod_idx, __FILE__, __LINE__).all_func_ids);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(fids).len)) {
        int64_t fid = _batt_slice_get_i64(fids, i, __FILE__, __LINE__);
        batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo((prog.funcs), fid, __FILE__, __LINE__);
        if (!((fi.is_public))) {
            batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, (prog.types), ((fi.decl).sig), (fi.sig), batt_m_codegen_fn_func_leading_param(arena, (prog.types), fi));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("static "));
            batt_m_strbuf_StrBuf_push_text(arena, b, batt_m_codegen_fn_c_resolved_return_type(arena, (prog.types), (fi.sig)));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)32));
            batt_m_strbuf_StrBuf_push_text(arena, b, (fi.cname));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
            batt_m_strbuf_StrBuf_push_text(arena, b, (fp.params_str));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    int64_t w = INT64_C(0);
    while (w < ((int64_t)(fids).len)) {
        int64_t fid = _batt_slice_get_i64(fids, w, __FILE__, __LINE__);
        batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo((prog.funcs), fid, __FILE__, __LINE__);
        if ((!((fi.is_public))) && batt_m_codegen_fn_func_needs_wrapper(arena, prog, fi)) {
            batt_m_codegen_Emitter_emit_func_wrapper(arena, em, b, fid);
        }
        w = batt_add_i64(w, INT64_C(1));
    }
    batt_m_strbuf_StrBuf *func_buf = _batt_new_m_strbuf_StrBuf(arena, _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__));
    int64_t f = INT64_C(0);
    while (f < ((int64_t)(fids).len)) {
        if (f > INT64_C(0)) {
            batt_m_strbuf_StrBuf_push_byte(arena, func_buf, ((uint8_t)10));
        }
        int64_t fid = _batt_slice_get_i64(fids, f, __FILE__, __LINE__);
        batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo((prog.funcs), fid, __FILE__, __LINE__);
        batt_m_codegen_Emitter_emit_func_def(arena, em, func_buf, fid, (fi.is_public));
        f = batt_add_i64(f, INT64_C(1));
    }
    batt_m_codegen_Emitter_emit_new_keep_helpers(arena, em, b);
    batt_m_codegen_Emitter_emit_inspect_helpers(arena, em, b);
    batt_m_strbuf_StrBuf_push_text(arena, b, batt_m_strbuf_StrBuf_to_text(arena, func_buf));
    return batt_m_strbuf_StrBuf_to_text(arena, b);
}

static batt_text batt_m_codegen_emit_main_source(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_text common_header, bool emit_lines) {
    (void)arena;
    batt_m_strbuf_StrBuf *b = _batt_new_m_strbuf_StrBuf(arena, _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__));
    batt_m_codegen_Emitter *em = batt_m_codegen_fn_new_emitter(arena, prog, emit_lines);
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("#include "));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
    batt_m_strbuf_StrBuf_push_c_escaped(arena, b, common_header);
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(""));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt generated>"));
    batt_m_codegen_fn_emit_named_type_group(arena, b, (prog.types), (prog.main_type_ids));
    int64_t ti = INT64_C(0);
    while (ti < ((int64_t)((prog.main_type_ids)).len)) {
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType((prog.types), _batt_slice_get_i64((prog.main_type_ids), ti, __FILE__, __LINE__), __FILE__, __LINE__);
        if ((nt.kind) == batt_m_checker_TypeKind_Refined) {
            batt_m_codegen_Emitter_emit_refined_pred(arena, em, b, nt);
        }
        ti = batt_add_i64(ti, INT64_C(1));
    }
    int64_t si = INT64_C(0);
    while (si < ((int64_t)((prog.main_type_ids)).len)) {
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType((prog.types), _batt_slice_get_i64((prog.main_type_ids), si, __FILE__, __LINE__), __FILE__, __LINE__);
        if (((nt.kind) == batt_m_checker_TypeKind_Struct) && batt_m_codegen_fn_struct_has_refined_field(arena, (prog.types), nt)) {
            batt_m_codegen_Emitter_emit_struct_ctor(arena, em, b, nt);
        }
        si = batt_add_i64(si, INT64_C(1));
    }
    batt_slice_i64 fids = (prog.main_func_ids);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(fids).len)) {
        int64_t fid = _batt_slice_get_i64(fids, i, __FILE__, __LINE__);
        batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo((prog.funcs), fid, __FILE__, __LINE__);
        if (!((fi.is_entry))) {
            batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, (prog.types), ((fi.decl).sig), (fi.sig), batt_m_codegen_fn_func_leading_param(arena, (prog.types), fi));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("static "));
            batt_m_strbuf_StrBuf_push_text(arena, b, batt_m_codegen_fn_c_resolved_return_type(arena, (prog.types), (fi.sig)));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)32));
            batt_m_strbuf_StrBuf_push_text(arena, b, (fi.cname));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
            batt_m_strbuf_StrBuf_push_text(arena, b, (fp.params_str));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    int64_t w = INT64_C(0);
    while (w < ((int64_t)(fids).len)) {
        int64_t fid = _batt_slice_get_i64(fids, w, __FILE__, __LINE__);
        if (batt_m_codegen_fn_func_needs_wrapper(arena, prog, _batt_slice_get_m_checker_FuncInfo((prog.funcs), fid, __FILE__, __LINE__))) {
            batt_m_codegen_Emitter_emit_func_wrapper(arena, em, b, fid);
        }
        w = batt_add_i64(w, INT64_C(1));
    }
    batt_m_strbuf_StrBuf *func_buf = _batt_new_m_strbuf_StrBuf(arena, _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__));
    int64_t f = INT64_C(0);
    while (f < ((int64_t)(fids).len)) {
        if (f > INT64_C(0)) {
            batt_m_strbuf_StrBuf_push_byte(arena, func_buf, ((uint8_t)10));
        }
        int64_t fid = _batt_slice_get_i64(fids, f, __FILE__, __LINE__);
        batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo((prog.funcs), fid, __FILE__, __LINE__);
        batt_m_codegen_Emitter_emit_func_def(arena, em, func_buf, fid, (fi.is_entry));
        f = batt_add_i64(f, INT64_C(1));
    }
    batt_m_codegen_Emitter_emit_new_keep_helpers(arena, em, b);
    batt_m_codegen_Emitter_emit_inspect_helpers(arena, em, b);
    batt_m_strbuf_StrBuf_push_text(arena, b, batt_m_strbuf_StrBuf_to_text(arena, func_buf));
    return batt_m_strbuf_StrBuf_to_text(arena, b);
}

static batt_m_checker_Type batt_m_codegen_fn_void_t(batt_arena *arena) {
    (void)arena;
    return ((batt_m_checker_Type){ .is_ptr = false, .is_slice = false, .is_mut = false, .type_id = batt_neg_i64(INT64_C(1)) });
}

static batt_m_checker_Type batt_m_codegen_fn_val_t(batt_arena *arena, int64_t tid) {
    (void)arena;
    return ((batt_m_checker_Type){ .is_ptr = false, .is_slice = false, .is_mut = false, .type_id = tid });
}

static int64_t batt_m_codegen_fn_underlying_tid(batt_arena *arena, batt_slice_m_checker_NamedType types, int64_t tid) {
    (void)arena;
    int64_t cur = tid;
    while (((cur >= INT64_C(0)) && ((_batt_slice_get_m_checker_NamedType(types, cur, __FILE__, __LINE__).kind) == batt_m_checker_TypeKind_Refined)) && ((_batt_slice_get_m_checker_NamedType(types, cur, __FILE__, __LINE__).base_id) >= INT64_C(0))) {
        cur = (_batt_slice_get_m_checker_NamedType(types, cur, __FILE__, __LINE__).base_id);
    }
    return cur;
}

static bool batt_m_codegen_fn_is_refined_type(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t) {
    (void)arena;
    return ((((!((t.is_ptr))) && (!((t.is_slice)))) && ((t.type_id) >= INT64_C(0))) && ((_batt_slice_get_m_checker_NamedType(types, (t.type_id), __FILE__, __LINE__).kind) == batt_m_checker_TypeKind_Refined));
}

static bool batt_m_codegen_fn_has_any_payload(batt_arena *arena, batt_m_checker_NamedType nt) {
    (void)arena;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((nt.variants)).len)) {
        if (_batt_slice_get_m_checker_VariantInfo((nt.variants), i, __FILE__, __LINE__).has_payload) {
            return true;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return false;
}

static int64_t batt_m_codegen_fn_find_field_idx(batt_arena *arena, batt_m_checker_NamedType nt, batt_text name) {
    (void)arena;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((nt.fields)).len)) {
        if (batt_text_eq((_batt_slice_get_m_checker_FieldInfo((nt.fields), i, __FILE__, __LINE__).name), name)) {
            return i;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static int64_t batt_m_codegen_fn_find_enum_val_idx(batt_arena *arena, batt_m_checker_NamedType nt, batt_text name) {
    (void)arena;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((nt.enum_values)).len)) {
        if (batt_text_eq((_batt_slice_get_m_checker_EnumValueInfo((nt.enum_values), i, __FILE__, __LINE__).name), name)) {
            return i;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static int64_t batt_m_codegen_fn_find_variant_idx(batt_arena *arena, batt_m_checker_NamedType nt, batt_text name) {
    (void)arena;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((nt.variants)).len)) {
        if (batt_text_eq((_batt_slice_get_m_checker_VariantInfo((nt.variants), i, __FILE__, __LINE__).name), name)) {
            return i;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static int64_t batt_m_codegen_fn_find_op_idx(batt_arena *arena, batt_m_checker_NamedType nt, batt_text name) {
    (void)arena;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((nt.ops)).len)) {
        if (batt_text_eq((_batt_slice_get_m_checker_OpInfo((nt.ops), i, __FILE__, __LINE__).name), name)) {
            return i;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static void batt_m_codegen_Emitter_push_scope(batt_arena *arena, batt_m_codegen_Emitter *self) {
    (void)arena;
    (void)self;
    self->scope_level = batt_add_i64((self->scope_level), INT64_C(1));
}

static void batt_m_codegen_Emitter_pop_scope(batt_arena *arena, batt_m_codegen_Emitter *self) {
    (void)arena;
    (void)self;
    while (((self->var_cnt) > INT64_C(0)) && ((_batt_mut_slice_get_m_codegen_ScopeVar((self->vars), batt_sub_i64((self->var_cnt), INT64_C(1)), __FILE__, __LINE__).scope_level) == (self->scope_level))) {
        self->var_cnt = batt_sub_i64((self->var_cnt), INT64_C(1));
    }
    self->scope_level = batt_sub_i64((self->scope_level), INT64_C(1));
}

static void batt_m_codegen_Emitter_add_var(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text name, batt_m_checker_Type typ) {
    (void)arena;
    (void)self;
    if ((self->var_cnt) == ((int64_t)((self->vars)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->vars)).len), INT64_C(2));
        batt_m_codegen_ScopeVar dummy = ((batt_m_codegen_ScopeVar){ .name = BATT_TEXT(""), .typ = batt_m_codegen_fn_void_t(arena), .scope_level = INT64_C(0) });
        batt_mut_slice_m_codegen_ScopeVar next = _batt_new_slice_fill_m_codegen_ScopeVar(arena, dummy, nc, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < (self->var_cnt)) {
            _batt_mut_slice_set_m_codegen_ScopeVar(next, i, _batt_mut_slice_get_m_codegen_ScopeVar((self->vars), i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        self->vars = next;
    }
    _batt_mut_slice_set_m_codegen_ScopeVar(self->vars, (self->var_cnt), ((batt_m_codegen_ScopeVar){ .name = name, .typ = typ, .scope_level = (self->scope_level) }), __FILE__, __LINE__);
    self->var_cnt = batt_add_i64((self->var_cnt), INT64_C(1));
}

static int64_t batt_m_codegen_Emitter_lookup_var(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text name) {
    (void)arena;
    (void)self;
    int64_t i = batt_sub_i64((self->var_cnt), INT64_C(1));
    while (i >= INT64_C(0)) {
        if (batt_text_eq((_batt_mut_slice_get_m_codegen_ScopeVar((self->vars), i, __FILE__, __LINE__).name), name)) {
            return i;
        }
        i = batt_sub_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static batt_text batt_m_codegen_Emitter_lookup_rename(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text name) {
    (void)arena;
    (void)self;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((self->renames)).len)) {
        if (batt_text_eq((_batt_slice_get_m_codegen_RenameEntry((self->renames), i, __FILE__, __LINE__).from_name), name)) {
            return (_batt_slice_get_m_codegen_RenameEntry((self->renames), i, __FILE__, __LINE__).to_name);
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return name;
}

static void batt_m_codegen_Emitter_set_uses(batt_arena *arena, batt_m_codegen_Emitter *self, batt_slice_m_ast_UseDecl uses) {
    (void)arena;
    (void)self;
    if (((int64_t)(uses).len) == INT64_C(0)) {
        batt_slice_m_codegen_UseMapEntry empty = ((batt_slice_m_codegen_UseMapEntry){ .ptr = NULL, .len = 0 });
        self->cur_uses = empty;
        return;
    }
    batt_m_codegen_UseMapEntry dummy = ((batt_m_codegen_UseMapEntry){ .alias = BATT_TEXT(""), .mod_idx = batt_neg_i64(INT64_C(1)) });
    batt_mut_slice_m_codegen_UseMapEntry out = _batt_new_slice_fill_m_codegen_UseMapEntry(arena, dummy, ((int64_t)(uses).len), __FILE__, __LINE__);
    int64_t cnt = INT64_C(0);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(uses).len)) {
        batt_m_ast_UseDecl u = _batt_slice_get_m_ast_UseDecl(uses, i, __FILE__, __LINE__);
        int64_t j = INT64_C(0);
        while (j < ((int64_t)(((self->prog).modules)).len)) {
            if (batt_text_eq((_batt_slice_get_m_checker_ModuleInfo(((self->prog).modules), j, __FILE__, __LINE__).name), (u.name))) {
                _batt_mut_slice_set_m_codegen_UseMapEntry(out, cnt, ((batt_m_codegen_UseMapEntry){ .alias = (u.alias), .mod_idx = j }), __FILE__, __LINE__);
                cnt = batt_add_i64(cnt, INT64_C(1));
                break;
            }
            j = batt_add_i64(j, INT64_C(1));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    self->cur_uses = _batt_as_ro_slice_m_codegen_UseMapEntry(_batt_mut_slice_sub_m_codegen_UseMapEntry(out, INT64_C(0), true, cnt, __FILE__, __LINE__));
}

static int64_t batt_m_codegen_Emitter_find_use_mod(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text alias) {
    (void)arena;
    (void)self;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((self->cur_uses)).len)) {
        if (batt_text_eq((_batt_slice_get_m_codegen_UseMapEntry((self->cur_uses), i, __FILE__, __LINE__).alias), alias)) {
            return (_batt_slice_get_m_codegen_UseMapEntry((self->cur_uses), i, __FILE__, __LINE__).mod_idx);
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static int64_t batt_m_codegen_Emitter_find_type_in_ids(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_slice_i64 ids, batt_text name) {
    (void)arena;
    (void)self;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(ids).len)) {
        int64_t tid = _batt_slice_get_i64(ids, i, __FILE__, __LINE__);
        if (batt_text_eq((_batt_slice_get_m_checker_NamedType(((self->prog).types), tid, __FILE__, __LINE__).name), name)) {
            return tid;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static int64_t batt_m_codegen_Emitter_lookup_type_id(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text mod_alias, batt_text name) {
    (void)arena;
    (void)self;
    if (batt_text_len(mod_alias) > INT64_C(0)) {
        int64_t mi = batt_m_codegen_Emitter_find_use_mod(arena, self, mod_alias);
        if (mi >= INT64_C(0)) {
            return batt_m_codegen_Emitter_find_type_in_ids(arena, self, (_batt_slice_get_m_checker_ModuleInfo(((self->prog).modules), mi, __FILE__, __LINE__).pub_type_ids), name);
        }
        return batt_neg_i64(INT64_C(1));
    }
    if (batt_text_eq(name, BATT_TEXT("bool"))) {
        return INT64_C(0);
    }
    if (batt_text_eq(name, BATT_TEXT("u8"))) {
        return INT64_C(1);
    }
    if (batt_text_eq(name, BATT_TEXT("i64"))) {
        return INT64_C(2);
    }
    if (batt_text_eq(name, BATT_TEXT("text"))) {
        return INT64_C(3);
    }
    if ((self->cur_mod_idx) >= INT64_C(0)) {
        int64_t lt = batt_m_codegen_Emitter_find_type_in_ids(arena, self, (_batt_slice_get_m_checker_ModuleInfo(((self->prog).modules), (self->cur_mod_idx), __FILE__, __LINE__).all_type_ids), name);
        if (lt >= INT64_C(0)) {
            return lt;
        }
        return batt_m_codegen_Emitter_find_type_in_ids(arena, self, ((self->prog).platform_type_ids), name);
    }
    int64_t mt = batt_m_codegen_Emitter_find_type_in_ids(arena, self, ((self->prog).main_type_ids), name);
    if (mt >= INT64_C(0)) {
        return mt;
    }
    return batt_m_codegen_Emitter_find_type_in_ids(arena, self, ((self->prog).platform_type_ids), name);
}

static int64_t batt_m_codegen_Emitter_find_func_in_ids(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_slice_i64 ids, batt_text name) {
    (void)arena;
    (void)self;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(ids).len)) {
        int64_t fid = _batt_slice_get_i64(ids, i, __FILE__, __LINE__);
        batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo(((self->prog).funcs), fid, __FILE__, __LINE__);
        if (((fi.recv_type_id) < INT64_C(0)) && batt_text_eq((fi.name), name)) {
            return fid;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static batt_m_checker_Type batt_m_codegen_Emitter_resolve_type_expr(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_ast_TypeExpr te) {
    (void)arena;
    (void)self;
    int64_t tid = batt_m_codegen_Emitter_lookup_type_id(arena, self, (te.module_name), (te.name));
    return ((batt_m_checker_Type){ .is_ptr = (te.is_ptr), .is_slice = (te.is_slice), .is_mut = (te.is_mut), .type_id = tid });
}

static batt_text batt_m_codegen_fn_type_helper_key(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t) {
    (void)arena;
    batt_text sk = (_batt_slice_get_m_checker_NamedType(types, (t.type_id), __FILE__, __LINE__).slice_key);
    if (t.is_slice) {
        if (t.is_mut) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mslice_"), sk }, 2);
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("slice_"), sk }, 2);
    }
    if (t.is_ptr) {
        if (t.is_mut) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mptr_"), sk }, 2);
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("ptr_"), sk }, 2);
    }
    return sk;
}

static batt_text batt_m_codegen_Emitter_register_new_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_checker_Type t) {
    (void)arena;
    (void)self;
    batt_text key = batt_m_codegen_fn_type_helper_key(arena, ((self->prog).types), t);
    int64_t i = INT64_C(0);
    while (i < (self->new_helper_cnt)) {
        if (batt_text_eq((_batt_mut_slice_get_m_codegen_HelperEntry((self->new_helpers), i, __FILE__, __LINE__).key), key)) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_"), key }, 2);
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    if ((self->new_helper_cnt) == ((int64_t)((self->new_helpers)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->new_helpers)).len), INT64_C(2));
        batt_m_codegen_HelperEntry dummy = ((batt_m_codegen_HelperEntry){ .key = BATT_TEXT(""), .typ = batt_m_codegen_fn_void_t(arena) });
        batt_mut_slice_m_codegen_HelperEntry next = _batt_new_slice_fill_m_codegen_HelperEntry(arena, dummy, nc, __FILE__, __LINE__);
        int64_t k = INT64_C(0);
        while (k < (self->new_helper_cnt)) {
            _batt_mut_slice_set_m_codegen_HelperEntry(next, k, _batt_mut_slice_get_m_codegen_HelperEntry((self->new_helpers), k, __FILE__, __LINE__), __FILE__, __LINE__);
            k = batt_add_i64(k, INT64_C(1));
        }
        self->new_helpers = next;
    }
    _batt_mut_slice_set_m_codegen_HelperEntry(self->new_helpers, (self->new_helper_cnt), ((batt_m_codegen_HelperEntry){ .key = key, .typ = t }), __FILE__, __LINE__);
    self->new_helper_cnt = batt_add_i64((self->new_helper_cnt), INT64_C(1));
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_"), key }, 2);
}

static batt_text batt_m_codegen_Emitter_register_keep_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_checker_Type t) {
    (void)arena;
    (void)self;
    batt_text key = batt_m_codegen_fn_type_helper_key(arena, ((self->prog).types), t);
    int64_t i = INT64_C(0);
    while (i < (self->keep_helper_cnt)) {
        if (batt_text_eq((_batt_mut_slice_get_m_codegen_HelperEntry((self->keep_helpers), i, __FILE__, __LINE__).key), key)) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_keep_"), key }, 2);
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    if ((self->keep_helper_cnt) == ((int64_t)((self->keep_helpers)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->keep_helpers)).len), INT64_C(2));
        batt_m_codegen_HelperEntry dummy = ((batt_m_codegen_HelperEntry){ .key = BATT_TEXT(""), .typ = batt_m_codegen_fn_void_t(arena) });
        batt_mut_slice_m_codegen_HelperEntry next = _batt_new_slice_fill_m_codegen_HelperEntry(arena, dummy, nc, __FILE__, __LINE__);
        int64_t k = INT64_C(0);
        while (k < (self->keep_helper_cnt)) {
            _batt_mut_slice_set_m_codegen_HelperEntry(next, k, _batt_mut_slice_get_m_codegen_HelperEntry((self->keep_helpers), k, __FILE__, __LINE__), __FILE__, __LINE__);
            k = batt_add_i64(k, INT64_C(1));
        }
        self->keep_helpers = next;
    }
    _batt_mut_slice_set_m_codegen_HelperEntry(self->keep_helpers, (self->keep_helper_cnt), ((batt_m_codegen_HelperEntry){ .key = key, .typ = t }), __FILE__, __LINE__);
    self->keep_helper_cnt = batt_add_i64((self->keep_helper_cnt), INT64_C(1));
    if ((t.is_ptr) || (t.is_slice)) {
        batt_m_codegen_Emitter_register_keep_helper(arena, self, batt_m_codegen_fn_val_t(arena, (t.type_id)));
    } else if ((t.type_id) >= INT64_C(0)) {
        int64_t u = batt_m_codegen_fn_underlying_tid(arena, ((self->prog).types), (t.type_id));
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType(((self->prog).types), u, __FILE__, __LINE__);
        if ((nt.kind) == batt_m_checker_TypeKind_Struct) {
            int64_t fi = INT64_C(0);
            while (fi < ((int64_t)((nt.fields)).len)) {
                batt_m_codegen_Emitter_register_keep_helper(arena, self, (_batt_slice_get_m_checker_FieldInfo((nt.fields), fi, __FILE__, __LINE__).typ));
                fi = batt_add_i64(fi, INT64_C(1));
            }
        } else if ((nt.kind) == batt_m_checker_TypeKind_TaggedEnum) {
            int64_t vi = INT64_C(0);
            while (vi < ((int64_t)((nt.variants)).len)) {
                if (_batt_slice_get_m_checker_VariantInfo((nt.variants), vi, __FILE__, __LINE__).has_payload) {
                    batt_m_codegen_Emitter_register_keep_helper(arena, self, (_batt_slice_get_m_checker_VariantInfo((nt.variants), vi, __FILE__, __LINE__).payload));
                }
                vi = batt_add_i64(vi, INT64_C(1));
            }
        }
    }
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_keep_"), key }, 2);
}

static void batt_m_codegen_Emitter_emit_new_keep_helpers(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b) {
    (void)arena;
    (void)self;
    int64_t i = INT64_C(0);
    while (i < (self->new_helper_cnt)) {
        batt_m_codegen_HelperEntry h = _batt_mut_slice_get_m_codegen_HelperEntry((self->new_helpers), i, __FILE__, __LINE__);
        batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), (h.typ));
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("static inline "));
        batt_m_strbuf_StrBuf_push_text(arena, b, ct);
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" *_batt_new_"));
        batt_m_strbuf_StrBuf_push_text(arena, b, (h.key));
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("(batt_arena *arena, "));
        batt_m_codegen_fn_push_param_decl(arena, b, ct, BATT_TEXT("val"));
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(") {"));
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    "));
        batt_m_strbuf_StrBuf_push_text(arena, b, ct);
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" *p = BATT_ARENA_NEW(arena, "));
        batt_m_strbuf_StrBuf_push_text(arena, b, ct);
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    *p = val;"));
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return p;"));
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
        i = batt_add_i64(i, INT64_C(1));
    }
    int64_t f = INT64_C(0);
    while (f < (self->keep_helper_cnt)) {
        batt_m_codegen_HelperEntry h = _batt_mut_slice_get_m_codegen_HelperEntry((self->keep_helpers), f, __FILE__, __LINE__);
        batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), (h.typ));
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("static "));
        batt_m_strbuf_StrBuf_push_text(arena, b, ct);
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" _batt_keep_"));
        batt_m_strbuf_StrBuf_push_text(arena, b, (h.key));
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("(batt_arena *arena, "));
        batt_m_codegen_fn_push_param_decl(arena, b, ct, BATT_TEXT("val"));
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
        f = batt_add_i64(f, INT64_C(1));
    }
    if ((self->keep_helper_cnt) > INT64_C(0)) {
        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    }
    int64_t k = INT64_C(0);
    while (k < (self->keep_helper_cnt)) {
        batt_m_codegen_HelperEntry h = _batt_mut_slice_get_m_codegen_HelperEntry((self->keep_helpers), k, __FILE__, __LINE__);
        batt_m_checker_Type t = (h.typ);
        batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), t);
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("static "));
        batt_m_strbuf_StrBuf_push_text(arena, b, ct);
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" _batt_keep_"));
        batt_m_strbuf_StrBuf_push_text(arena, b, (h.key));
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("(batt_arena *arena, "));
        batt_m_codegen_fn_push_param_decl(arena, b, ct, BATT_TEXT("val"));
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(") {"));
        if (t.is_slice) {
            batt_m_checker_Type elem_t = batt_m_codegen_fn_val_t(arena, (t.type_id));
            batt_text elem_ct = batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), elem_t);
            batt_text elem_key = batt_m_codegen_fn_type_helper_key(arena, ((self->prog).types), elem_t);
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    if (val.len == 0) { return ("));
            batt_m_strbuf_StrBuf_push_text(arena, b, ct);
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("){ .ptr = NULL, .len = 0 }; }"));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    "));
            batt_m_strbuf_StrBuf_push_text(arena, b, elem_ct);
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" *p = ("));
            batt_m_strbuf_StrBuf_push_text(arena, b, elem_ct);
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" *)batt_arena_keep_alloc(arena, val.len * sizeof("));
            batt_m_strbuf_StrBuf_push_text(arena, b, elem_ct);
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("), _Alignof("));
            batt_m_strbuf_StrBuf_push_text(arena, b, elem_ct);
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("));"));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    for (size_t i = 0; i < val.len; i++) {"));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("        p[i] = _batt_keep_"));
            batt_m_strbuf_StrBuf_push_text(arena, b, elem_key);
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("(arena, val.ptr[i]);"));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    return ("));
            batt_m_strbuf_StrBuf_push_text(arena, b, ct);
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("){ .ptr = p, .len = val.len };"));
        } else if (t.is_ptr) {
            batt_m_checker_Type elem_t = batt_m_codegen_fn_val_t(arena, (t.type_id));
            batt_text elem_ct = batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), elem_t);
            batt_text elem_key = batt_m_codegen_fn_type_helper_key(arena, ((self->prog).types), elem_t);
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    "));
            batt_m_strbuf_StrBuf_push_text(arena, b, elem_ct);
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" *p = BATT_ARENA_KEEP_NEW(arena, "));
            batt_m_strbuf_StrBuf_push_text(arena, b, elem_ct);
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    *p = _batt_keep_"));
            batt_m_strbuf_StrBuf_push_text(arena, b, elem_key);
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("(arena, *val);"));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return p;"));
        } else {
            int64_t u = batt_m_codegen_fn_underlying_tid(arena, ((self->prog).types), (t.type_id));
            batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType(((self->prog).types), u, __FILE__, __LINE__);
            if ((nt.kind) == batt_m_checker_TypeKind_Text) {
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return batt_arena_keep_text(arena, val.ptr, val.len);"));
            } else if ((nt.kind) == batt_m_checker_TypeKind_Struct) {
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)arena;"));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    return ("));
                batt_m_strbuf_StrBuf_push_text(arena, b, ct);
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("){"));
                int64_t fi = INT64_C(0);
                while (fi < ((int64_t)((nt.fields)).len)) {
                    batt_text fkey = batt_m_codegen_fn_type_helper_key(arena, ((self->prog).types), (_batt_slice_get_m_checker_FieldInfo((nt.fields), fi, __FILE__, __LINE__).typ));
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("        ."));
                    batt_m_strbuf_StrBuf_push_text(arena, b, (_batt_slice_get_m_checker_FieldInfo((nt.fields), fi, __FILE__, __LINE__).name));
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" = _batt_keep_"));
                    batt_m_strbuf_StrBuf_push_text(arena, b, fkey);
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("(arena, val."));
                    batt_m_strbuf_StrBuf_push_text(arena, b, (_batt_slice_get_m_checker_FieldInfo((nt.fields), fi, __FILE__, __LINE__).name));
                    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("),"));
                    fi = batt_add_i64(fi, INT64_C(1));
                }
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    };"));
            } else if ((nt.kind) == batt_m_checker_TypeKind_TaggedEnum) {
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)arena;"));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    switch (val.tag) {"));
                int64_t vi = INT64_C(0);
                while (vi < ((int64_t)((nt.variants)).len)) {
                    batt_m_checker_VariantInfo v = _batt_slice_get_m_checker_VariantInfo((nt.variants), vi, __FILE__, __LINE__);
                    if (v.has_payload) {
                        batt_text pkey = batt_m_codegen_fn_type_helper_key(arena, ((self->prog).types), (v.payload));
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    case "));
                        batt_m_strbuf_StrBuf_push_text(arena, b, (nt.cname));
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("_tag_"));
                        batt_m_strbuf_StrBuf_push_text(arena, b, (v.name));
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(":"));
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("        val.data."));
                        batt_m_strbuf_StrBuf_push_text(arena, b, (v.name));
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" = _batt_keep_"));
                        batt_m_strbuf_StrBuf_push_text(arena, b, pkey);
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("(arena, val.data."));
                        batt_m_strbuf_StrBuf_push_text(arena, b, (v.name));
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        break;"));
                    }
                    vi = batt_add_i64(vi, INT64_C(1));
                }
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    default: break;"));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return val;"));
            } else {
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)arena;"));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return val;"));
            }
        }
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
        k = batt_add_i64(k, INT64_C(1));
    }
}

static batt_text batt_m_codegen_Emitter_register_inspect_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_checker_Type t) {
    (void)arena;
    (void)self;
    batt_text key = batt_m_codegen_fn_type_helper_key(arena, ((self->prog).types), t);
    int64_t i = INT64_C(0);
    while (i < (self->inspect_helper_cnt)) {
        if (batt_text_eq((_batt_mut_slice_get_m_codegen_HelperEntry((self->inspect_helpers), i, __FILE__, __LINE__).key), key)) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_inspect_"), key }, 2);
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    if ((self->inspect_helper_cnt) == ((int64_t)((self->inspect_helpers)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->inspect_helpers)).len), INT64_C(2));
        batt_m_codegen_HelperEntry dummy = ((batt_m_codegen_HelperEntry){ .key = BATT_TEXT(""), .typ = batt_m_codegen_fn_void_t(arena) });
        batt_mut_slice_m_codegen_HelperEntry next = _batt_new_slice_fill_m_codegen_HelperEntry(arena, dummy, nc, __FILE__, __LINE__);
        int64_t k = INT64_C(0);
        while (k < (self->inspect_helper_cnt)) {
            _batt_mut_slice_set_m_codegen_HelperEntry(next, k, _batt_mut_slice_get_m_codegen_HelperEntry((self->inspect_helpers), k, __FILE__, __LINE__), __FILE__, __LINE__);
            k = batt_add_i64(k, INT64_C(1));
        }
        self->inspect_helpers = next;
    }
    _batt_mut_slice_set_m_codegen_HelperEntry(self->inspect_helpers, (self->inspect_helper_cnt), ((batt_m_codegen_HelperEntry){ .key = key, .typ = t }), __FILE__, __LINE__);
    self->inspect_helper_cnt = batt_add_i64((self->inspect_helper_cnt), INT64_C(1));
    if (t.is_slice) {
        batt_m_codegen_Emitter_register_inspect_helper(arena, self, batt_m_codegen_fn_val_t(arena, (t.type_id)));
    } else if (t.is_ptr) {
        int64_t u = batt_m_codegen_fn_underlying_tid(arena, ((self->prog).types), (t.type_id));
        batt_m_checker_TypeKind knd = (_batt_slice_get_m_checker_NamedType(((self->prog).types), u, __FILE__, __LINE__).kind);
        if ((knd != batt_m_checker_TypeKind_Opaque) && (knd != batt_m_checker_TypeKind_Effect)) {
            batt_m_codegen_Emitter_register_inspect_helper(arena, self, batt_m_codegen_fn_val_t(arena, (t.type_id)));
        }
    } else if ((t.type_id) >= INT64_C(0)) {
        int64_t u = batt_m_codegen_fn_underlying_tid(arena, ((self->prog).types), (t.type_id));
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType(((self->prog).types), u, __FILE__, __LINE__);
        if ((nt.kind) == batt_m_checker_TypeKind_Struct) {
            int64_t fi = INT64_C(0);
            while (fi < ((int64_t)((nt.fields)).len)) {
                batt_m_codegen_Emitter_register_inspect_helper(arena, self, (_batt_slice_get_m_checker_FieldInfo((nt.fields), fi, __FILE__, __LINE__).typ));
                fi = batt_add_i64(fi, INT64_C(1));
            }
        } else if ((nt.kind) == batt_m_checker_TypeKind_TaggedEnum) {
            int64_t vi = INT64_C(0);
            while (vi < ((int64_t)((nt.variants)).len)) {
                if (_batt_slice_get_m_checker_VariantInfo((nt.variants), vi, __FILE__, __LINE__).has_payload) {
                    batt_m_codegen_Emitter_register_inspect_helper(arena, self, (_batt_slice_get_m_checker_VariantInfo((nt.variants), vi, __FILE__, __LINE__).payload));
                }
                vi = batt_add_i64(vi, INT64_C(1));
            }
        }
    }
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_inspect_"), key }, 2);
}

static void batt_m_codegen_Emitter_emit_inspect_helpers(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b) {
    (void)arena;
    (void)self;
    if ((self->inspect_helper_cnt) == INT64_C(0)) {
        return;
    }
    int64_t f = INT64_C(0);
    while (f < (self->inspect_helper_cnt)) {
        batt_m_codegen_HelperEntry h = _batt_mut_slice_get_m_codegen_HelperEntry((self->inspect_helpers), f, __FILE__, __LINE__);
        batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), (h.typ));
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("static batt_text _batt_inspect_"));
        batt_m_strbuf_StrBuf_push_text(arena, b, (h.key));
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("(batt_arena *arena, "));
        batt_m_codegen_fn_push_param_decl(arena, b, ct, BATT_TEXT("val"));
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
        f = batt_add_i64(f, INT64_C(1));
    }
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    int64_t k = INT64_C(0);
    while (k < (self->inspect_helper_cnt)) {
        batt_m_codegen_HelperEntry h = _batt_mut_slice_get_m_codegen_HelperEntry((self->inspect_helpers), k, __FILE__, __LINE__);
        batt_m_checker_Type t = (h.typ);
        batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), t);
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("static batt_text _batt_inspect_"));
        batt_m_strbuf_StrBuf_push_text(arena, b, (h.key));
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("(batt_arena *arena, "));
        batt_m_codegen_fn_push_param_decl(arena, b, ct, BATT_TEXT("val"));
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(") {"));
        if (t.is_slice) {
            batt_m_checker_Type elem_t = batt_m_codegen_fn_val_t(arena, (t.type_id));
            batt_text elem_key = batt_m_codegen_fn_type_helper_key(arena, ((self->prog).types), elem_t);
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    if (val.len == 0) { return BATT_TEXT("));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("[]"));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("); }"));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t n = val.len * 2 + 1;"));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    batt_text *items = (batt_text *)batt_arena_alloc(arena, n * sizeof(batt_text), _Alignof(batt_text));"));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t pos = 0;"));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    items[pos++] = BATT_TEXT("));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("["));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    for (size_t i = 0; i < val.len; i++) {"));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("        if (i > 0) { items[pos++] = BATT_TEXT("));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("); }"));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("        items[pos++] = _batt_inspect_"));
            batt_m_strbuf_StrBuf_push_text(arena, b, elem_key);
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("(arena, val.ptr[i]);"));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    items[pos++] = BATT_TEXT("));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("]"));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return batt_text_join(arena, items, pos);"));
        } else if (t.is_ptr) {
            int64_t u = batt_m_codegen_fn_underlying_tid(arena, ((self->prog).types), (t.type_id));
            batt_m_checker_TypeKind knd = (_batt_slice_get_m_checker_NamedType(((self->prog).types), u, __FILE__, __LINE__).kind);
            if ((knd == batt_m_checker_TypeKind_Opaque) || (knd == batt_m_checker_TypeKind_Effect)) {
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)arena;"));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)val;"));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    return BATT_TEXT("));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("<opaque>"));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
            } else {
                batt_text elem_key = batt_m_codegen_fn_type_helper_key(arena, ((self->prog).types), batt_m_codegen_fn_val_t(arena, (t.type_id)));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    return _batt_inspect_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, elem_key);
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("(arena, *val);"));
            }
        } else {
            int64_t u = batt_m_codegen_fn_underlying_tid(arena, ((self->prog).types), (t.type_id));
            batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType(((self->prog).types), u, __FILE__, __LINE__);
            if ((nt.kind) == batt_m_checker_TypeKind_Bool) {
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)arena;"));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return batt_bool_to_text(val);"));
            } else if ((nt.kind) == batt_m_checker_TypeKind_U8) {
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return batt_u8_to_text(arena, val);"));
            } else if ((nt.kind) == batt_m_checker_TypeKind_I64) {
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return batt_i64_to_text(arena, val);"));
            } else if ((nt.kind) == batt_m_checker_TypeKind_Text) {
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return batt_inspect_text(arena, val);"));
            } else if ((nt.kind) == batt_m_checker_TypeKind_IntEnum) {
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)arena;"));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    switch (val) {"));
                int64_t ei = INT64_C(0);
                while (ei < ((int64_t)((nt.enum_values)).len)) {
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    case "));
                    batt_m_strbuf_StrBuf_push_text(arena, b, (nt.cname));
                    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)95));
                    batt_m_strbuf_StrBuf_push_text(arena, b, (_batt_slice_get_m_checker_EnumValueInfo((nt.enum_values), ei, __FILE__, __LINE__).name));
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(": return BATT_TEXT("));
                    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                    batt_m_strbuf_StrBuf_push_text(arena, b, (nt.name));
                    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)46));
                    batt_m_strbuf_StrBuf_push_text(arena, b, (_batt_slice_get_m_checker_EnumValueInfo((nt.enum_values), ei, __FILE__, __LINE__).name));
                    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
                    ei = batt_add_i64(ei, INT64_C(1));
                }
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    default: return BATT_TEXT("));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                batt_m_strbuf_StrBuf_push_text(arena, b, (nt.name));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(".?"));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
            } else if ((nt.kind) == batt_m_checker_TypeKind_Struct) {
                if (((int64_t)((nt.fields)).len) == INT64_C(0)) {
                    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)arena;"));
                    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)val;"));
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    return BATT_TEXT("));
                    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                    batt_m_strbuf_StrBuf_push_text(arena, b, (nt.name));
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" {}"));
                    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
                } else {
                    int64_t part_cnt = batt_add_i64(batt_mul_i64(((int64_t)((nt.fields)).len), INT64_C(2)), INT64_C(1));
                    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    const batt_text parts[] = {"));
                    int64_t fi = INT64_C(0);
                    while (fi < ((int64_t)((nt.fields)).len)) {
                        batt_text fkey = batt_m_codegen_fn_type_helper_key(arena, ((self->prog).types), (_batt_slice_get_m_checker_FieldInfo((nt.fields), fi, __FILE__, __LINE__).typ));
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("        BATT_TEXT("));
                        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                        if (fi == INT64_C(0)) {
                            batt_m_strbuf_StrBuf_push_text(arena, b, (nt.name));
                            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" { "));
                        } else {
                            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
                        }
                        batt_m_strbuf_StrBuf_push_text(arena, b, (_batt_slice_get_m_checker_FieldInfo((nt.fields), fi, __FILE__, __LINE__).name));
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(": "));
                        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("),"));
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("        _batt_inspect_"));
                        batt_m_strbuf_StrBuf_push_text(arena, b, fkey);
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("(arena, val."));
                        batt_m_strbuf_StrBuf_push_text(arena, b, (_batt_slice_get_m_checker_FieldInfo((nt.fields), fi, __FILE__, __LINE__).name));
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("),"));
                        fi = batt_add_i64(fi, INT64_C(1));
                    }
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("        BATT_TEXT("));
                    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" }"));
                    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("),"));
                    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    };"));
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    return batt_text_join(arena, parts, "));
                    batt_m_strbuf_StrBuf_push_i64(arena, b, part_cnt);
                    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
                }
            } else if ((nt.kind) == batt_m_checker_TypeKind_TaggedEnum) {
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)arena;"));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    switch (val.tag) {"));
                int64_t vi = INT64_C(0);
                while (vi < ((int64_t)((nt.variants)).len)) {
                    batt_m_checker_VariantInfo v = _batt_slice_get_m_checker_VariantInfo((nt.variants), vi, __FILE__, __LINE__);
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    case "));
                    batt_m_strbuf_StrBuf_push_text(arena, b, (nt.cname));
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("_tag_"));
                    batt_m_strbuf_StrBuf_push_text(arena, b, (v.name));
                    if (!((v.has_payload))) {
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(": return BATT_TEXT("));
                        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                        batt_m_strbuf_StrBuf_push_text(arena, b, (nt.name));
                        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)46));
                        batt_m_strbuf_StrBuf_push_text(arena, b, (v.name));
                        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
                    } else {
                        batt_text pkey = batt_m_codegen_fn_type_helper_key(arena, ((self->prog).types), (v.payload));
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(": {"));
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("        const batt_text parts[3] = { BATT_TEXT("));
                        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                        batt_m_strbuf_StrBuf_push_text(arena, b, (nt.name));
                        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)46));
                        batt_m_strbuf_StrBuf_push_text(arena, b, (v.name));
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("("));
                        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("), _batt_inspect_"));
                        batt_m_strbuf_StrBuf_push_text(arena, b, pkey);
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("(arena, val.data."));
                        batt_m_strbuf_StrBuf_push_text(arena, b, (v.name));
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("), BATT_TEXT("));
                        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(")"));
                        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(") };"));
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        return batt_text_join(arena, parts, 3);"));
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
                    }
                    vi = batt_add_i64(vi, INT64_C(1));
                }
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    default: return BATT_TEXT("));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                batt_m_strbuf_StrBuf_push_text(arena, b, (nt.name));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(".?"));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
            } else {
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)arena;"));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)val;"));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    return BATT_TEXT("));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("<opaque>"));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
            }
        }
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
        k = batt_add_i64(k, INT64_C(1));
    }
}

static void batt_m_codegen_fn_emit_named_type_group(batt_arena *arena, batt_m_strbuf_StrBuf *b, batt_slice_m_checker_NamedType types, batt_slice_i64 ids) {
    (void)arena;
    if (((int64_t)(ids).len) == INT64_C(0)) {
        return;
    }
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(ids).len)) {
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType(types, _batt_slice_get_i64(ids, i, __FILE__, __LINE__), __FILE__, __LINE__);
        if ((nt.kind) == batt_m_checker_TypeKind_Refined) {
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("typedef "));
            batt_m_strbuf_StrBuf_push_text(arena, b, (_batt_slice_get_m_checker_NamedType(types, (nt.base_id), __FILE__, __LINE__).cname));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)32));
            batt_m_strbuf_StrBuf_push_text(arena, b, (nt.cname));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(";"));
        } else if ((nt.kind) == batt_m_checker_TypeKind_IntEnum) {
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("typedef enum "));
            batt_m_strbuf_StrBuf_push_text(arena, b, (nt.cname));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(" : int32_t {"));
            int64_t j = INT64_C(0);
            while (j < ((int64_t)((nt.enum_values)).len)) {
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    "));
                batt_m_strbuf_StrBuf_push_text(arena, b, (nt.cname));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)95));
                batt_m_strbuf_StrBuf_push_text(arena, b, (_batt_slice_get_m_checker_EnumValueInfo((nt.enum_values), j, __FILE__, __LINE__).name));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" = "));
                batt_m_strbuf_StrBuf_push_i64(arena, b, (_batt_slice_get_m_checker_EnumValueInfo((nt.enum_values), j, __FILE__, __LINE__).value));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(","));
                j = batt_add_i64(j, INT64_C(1));
            }
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("} "));
            batt_m_strbuf_StrBuf_push_text(arena, b, (nt.cname));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(";"));
        } else if (((nt.kind) == batt_m_checker_TypeKind_Struct) || ((nt.kind) == batt_m_checker_TypeKind_TaggedEnum)) {
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("typedef struct "));
            batt_m_strbuf_StrBuf_push_text(arena, b, (nt.cname));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)32));
            batt_m_strbuf_StrBuf_push_text(arena, b, (nt.cname));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(";"));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    int64_t s = INT64_C(0);
    while (s < ((int64_t)(ids).len)) {
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType(types, _batt_slice_get_i64(ids, s, __FILE__, __LINE__), __FILE__, __LINE__);
        if (((((nt.kind) == batt_m_checker_TypeKind_Refined) || ((nt.kind) == batt_m_checker_TypeKind_IntEnum)) || ((nt.kind) == batt_m_checker_TypeKind_Struct)) || ((nt.kind) == batt_m_checker_TypeKind_TaggedEnum)) {
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("BATT_DECLARE_SLICE("));
            batt_m_strbuf_StrBuf_push_text(arena, b, (nt.slice_key));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            batt_m_strbuf_StrBuf_push_text(arena, b, (nt.cname));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(")"));
        }
        s = batt_add_i64(s, INT64_C(1));
    }
    batt_mut_slice_bool emitted = _batt_new_slice_fill_bool(arena, false, ((int64_t)(types).len), __FILE__, __LINE__);
    bool progress = true;
    while (progress) {
        progress = false;
        int64_t idx = INT64_C(0);
        while (idx < ((int64_t)(ids).len)) {
            int64_t tid = _batt_slice_get_i64(ids, idx, __FILE__, __LINE__);
            if (!(_batt_mut_slice_get_bool(emitted, tid, __FILE__, __LINE__))) {
                batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType(types, tid, __FILE__, __LINE__);
                if ((nt.kind) == batt_m_checker_TypeKind_Struct) {
                    bool ready = true;
                    int64_t fi = INT64_C(0);
                    while (fi < ((int64_t)((nt.fields)).len)) {
                        batt_m_checker_Type ft = (_batt_slice_get_m_checker_FieldInfo((nt.fields), fi, __FILE__, __LINE__).typ);
                        if (((!((ft.is_ptr))) && (!((ft.is_slice)))) && ((ft.type_id) >= INT64_C(0))) {
                            int64_t dep = batt_m_codegen_fn_underlying_tid(arena, types, (ft.type_id));
                            batt_m_checker_TypeKind dk = (_batt_slice_get_m_checker_NamedType(types, dep, __FILE__, __LINE__).kind);
                            if ((((dk == batt_m_checker_TypeKind_Struct) || (dk == batt_m_checker_TypeKind_TaggedEnum))) && (!(_batt_mut_slice_get_bool(emitted, dep, __FILE__, __LINE__)))) {
                                bool in_grp = false;
                                int64_t g = INT64_C(0);
                                while (g < ((int64_t)(ids).len)) {
                                    if (_batt_slice_get_i64(ids, g, __FILE__, __LINE__) == dep) {
                                        in_grp = true;
                                        break;
                                    }
                                    g = batt_add_i64(g, INT64_C(1));
                                }
                                if (in_grp) {
                                    ready = false;
                                    break;
                                }
                            }
                        }
                        fi = batt_add_i64(fi, INT64_C(1));
                    }
                    if (ready) {
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("struct "));
                        batt_m_strbuf_StrBuf_push_text(arena, b, (nt.cname));
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(" {"));
                        int64_t fi2 = INT64_C(0);
                        while (fi2 < ((int64_t)((nt.fields)).len)) {
                            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    "));
                            batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, types, (_batt_slice_get_m_checker_FieldInfo((nt.fields), fi2, __FILE__, __LINE__).typ)), (_batt_slice_get_m_checker_FieldInfo((nt.fields), fi2, __FILE__, __LINE__).name));
                            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(";"));
                            fi2 = batt_add_i64(fi2, INT64_C(1));
                        }
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("};"));
                        _batt_mut_slice_set_bool(emitted, tid, true, __FILE__, __LINE__);
                        progress = true;
                    }
                } else if ((nt.kind) == batt_m_checker_TypeKind_TaggedEnum) {
                    bool ready = true;
                    int64_t vi = INT64_C(0);
                    while (vi < ((int64_t)((nt.variants)).len)) {
                        batt_m_checker_VariantInfo v = _batt_slice_get_m_checker_VariantInfo((nt.variants), vi, __FILE__, __LINE__);
                        if ((((v.has_payload) && (!(((v.payload).is_ptr)))) && (!(((v.payload).is_slice)))) && (((v.payload).type_id) >= INT64_C(0))) {
                            int64_t dep = batt_m_codegen_fn_underlying_tid(arena, types, ((v.payload).type_id));
                            batt_m_checker_TypeKind dk = (_batt_slice_get_m_checker_NamedType(types, dep, __FILE__, __LINE__).kind);
                            if ((((dk == batt_m_checker_TypeKind_Struct) || (dk == batt_m_checker_TypeKind_TaggedEnum))) && (!(_batt_mut_slice_get_bool(emitted, dep, __FILE__, __LINE__)))) {
                                bool in_grp = false;
                                int64_t g = INT64_C(0);
                                while (g < ((int64_t)(ids).len)) {
                                    if (_batt_slice_get_i64(ids, g, __FILE__, __LINE__) == dep) {
                                        in_grp = true;
                                        break;
                                    }
                                    g = batt_add_i64(g, INT64_C(1));
                                }
                                if (in_grp) {
                                    ready = false;
                                    break;
                                }
                            }
                        }
                        vi = batt_add_i64(vi, INT64_C(1));
                    }
                    if (ready) {
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("typedef enum "));
                        batt_m_strbuf_StrBuf_push_text(arena, b, (nt.cname));
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("_tag : int32_t {"));
                        int64_t vi2 = INT64_C(0);
                        while (vi2 < ((int64_t)((nt.variants)).len)) {
                            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    "));
                            batt_m_strbuf_StrBuf_push_text(arena, b, (nt.cname));
                            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("_tag_"));
                            batt_m_strbuf_StrBuf_push_text(arena, b, (_batt_slice_get_m_checker_VariantInfo((nt.variants), vi2, __FILE__, __LINE__).name));
                            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" = "));
                            batt_m_strbuf_StrBuf_push_i64(arena, b, (_batt_slice_get_m_checker_VariantInfo((nt.variants), vi2, __FILE__, __LINE__).tag));
                            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(","));
                            vi2 = batt_add_i64(vi2, INT64_C(1));
                        }
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("} "));
                        batt_m_strbuf_StrBuf_push_text(arena, b, (nt.cname));
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("_tag;"));
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("struct "));
                        batt_m_strbuf_StrBuf_push_text(arena, b, (nt.cname));
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(" {"));
                        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    "));
                        batt_m_strbuf_StrBuf_push_text(arena, b, (nt.cname));
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("_tag tag;"));
                        if (batt_m_codegen_fn_has_any_payload(arena, nt)) {
                            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    union {"));
                            int64_t vi3 = INT64_C(0);
                            while (vi3 < ((int64_t)((nt.variants)).len)) {
                                if (_batt_slice_get_m_checker_VariantInfo((nt.variants), vi3, __FILE__, __LINE__).has_payload) {
                                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("        "));
                                    batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, types, (_batt_slice_get_m_checker_VariantInfo((nt.variants), vi3, __FILE__, __LINE__).payload)), (_batt_slice_get_m_checker_VariantInfo((nt.variants), vi3, __FILE__, __LINE__).name));
                                    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(";"));
                                }
                                vi3 = batt_add_i64(vi3, INT64_C(1));
                            }
                            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    } data;"));
                        }
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("};"));
                        _batt_mut_slice_set_bool(emitted, tid, true, __FILE__, __LINE__);
                        progress = true;
                    }
                } else {
                    _batt_mut_slice_set_bool(emitted, tid, true, __FILE__, __LINE__);
                }
            }
            idx = batt_add_i64(idx, INT64_C(1));
        }
    }
    int64_t o = INT64_C(0);
    while (o < ((int64_t)(ids).len)) {
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType(types, _batt_slice_get_i64(ids, o, __FILE__, __LINE__), __FILE__, __LINE__);
        if (((((nt.kind) == batt_m_checker_TypeKind_Refined) || ((nt.kind) == batt_m_checker_TypeKind_IntEnum)) || ((nt.kind) == batt_m_checker_TypeKind_Struct)) || ((nt.kind) == batt_m_checker_TypeKind_TaggedEnum)) {
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("BATT_DEFINE_SLICE_OPS("));
            batt_m_strbuf_StrBuf_push_text(arena, b, (nt.slice_key));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            batt_m_strbuf_StrBuf_push_text(arena, b, (nt.cname));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(")"));
        }
        o = batt_add_i64(o, INT64_C(1));
    }
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
}

static batt_m_codegen_FormattedParams batt_m_codegen_fn_format_resolved_params(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_ast_Signature ast_sig, batt_m_checker_ResolvedSig sig, batt_text leading) {
    (void)arena;
    batt_m_strbuf_StrBuf *b = _batt_new_m_strbuf_StrBuf(arena, batt_m_strbuf_make(arena));
    int64_t count = INT64_C(0);
    if (batt_text_len(leading) > INT64_C(0)) {
        batt_m_strbuf_StrBuf_push_text(arena, b, leading);
        count = INT64_C(1);
    }
    int64_t total_p = batt_add_i64(((int64_t)((ast_sig.effect_params)).len), ((int64_t)((ast_sig.pure_params)).len));
    batt_mut_slice_text unused = _batt_new_slice_fill_text(arena, BATT_TEXT(""), total_p, __FILE__, __LINE__);
    int64_t unused_cnt = INT64_C(0);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((ast_sig.effect_params)).len)) {
        batt_m_ast_Param p = _batt_slice_get_m_ast_Param((ast_sig.effect_params), i, __FILE__, __LINE__);
        if (count > INT64_C(0)) {
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
        }
        batt_text pname = (p.name);
        if (batt_text_eq(pname, BATT_TEXT("_"))) {
            pname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_unused_"), batt_i64_to_text(arena, unused_cnt) }, 2);
            _batt_mut_slice_set_text(unused, unused_cnt, pname, __FILE__, __LINE__);
            unused_cnt = batt_add_i64(unused_cnt, INT64_C(1));
        }
        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, types, _batt_slice_get_m_checker_Type((sig.effect_params), i, __FILE__, __LINE__)), pname);
        count = batt_add_i64(count, INT64_C(1));
        i = batt_add_i64(i, INT64_C(1));
    }
    int64_t j = INT64_C(0);
    while (j < ((int64_t)((ast_sig.pure_params)).len)) {
        batt_m_ast_Param p = _batt_slice_get_m_ast_Param((ast_sig.pure_params), j, __FILE__, __LINE__);
        if (count > INT64_C(0)) {
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
        }
        batt_text pname = (p.name);
        if (batt_text_eq(pname, BATT_TEXT("_"))) {
            pname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_unused_"), batt_i64_to_text(arena, unused_cnt) }, 2);
            _batt_mut_slice_set_text(unused, unused_cnt, pname, __FILE__, __LINE__);
            unused_cnt = batt_add_i64(unused_cnt, INT64_C(1));
        }
        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, types, _batt_slice_get_m_checker_Type((sig.pure_params), j, __FILE__, __LINE__)), pname);
        count = batt_add_i64(count, INT64_C(1));
        j = batt_add_i64(j, INT64_C(1));
    }
    if (count == INT64_C(0)) {
        return ((batt_m_codegen_FormattedParams){ .params_str = BATT_TEXT("void"), .unused_names = _batt_as_ro_slice_text(_batt_mut_slice_sub_text(unused, INT64_C(0), true, unused_cnt, __FILE__, __LINE__)) });
    }
    return ((batt_m_codegen_FormattedParams){ .params_str = batt_m_strbuf_StrBuf_to_text(arena, b), .unused_names = _batt_as_ro_slice_text(_batt_mut_slice_sub_text(unused, INT64_C(0), true, unused_cnt, __FILE__, __LINE__)) });
}

static batt_text batt_m_codegen_fn_format_arg_names(batt_arena *arena, batt_m_ast_Signature ast_sig, batt_text leading) {
    (void)arena;
    batt_m_strbuf_StrBuf *b = _batt_new_m_strbuf_StrBuf(arena, batt_m_strbuf_make(arena));
    int64_t count = INT64_C(0);
    if (batt_text_len(leading) > INT64_C(0)) {
        batt_m_strbuf_StrBuf_push_text(arena, b, leading);
        count = INT64_C(1);
    }
    int64_t unused_cnt = INT64_C(0);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((ast_sig.effect_params)).len)) {
        if (count > INT64_C(0)) {
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
        }
        batt_m_ast_Param p = _batt_slice_get_m_ast_Param((ast_sig.effect_params), i, __FILE__, __LINE__);
        if (batt_text_eq((p.name), BATT_TEXT("_"))) {
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("_batt_unused_"));
            batt_m_strbuf_StrBuf_push_i64(arena, b, unused_cnt);
            unused_cnt = batt_add_i64(unused_cnt, INT64_C(1));
        } else {
            batt_m_strbuf_StrBuf_push_text(arena, b, (p.name));
        }
        count = batt_add_i64(count, INT64_C(1));
        i = batt_add_i64(i, INT64_C(1));
    }
    int64_t j = INT64_C(0);
    while (j < ((int64_t)((ast_sig.pure_params)).len)) {
        if (count > INT64_C(0)) {
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
        }
        batt_m_ast_Param p = _batt_slice_get_m_ast_Param((ast_sig.pure_params), j, __FILE__, __LINE__);
        if (batt_text_eq((p.name), BATT_TEXT("_"))) {
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("_batt_unused_"));
            batt_m_strbuf_StrBuf_push_i64(arena, b, unused_cnt);
            unused_cnt = batt_add_i64(unused_cnt, INT64_C(1));
        } else {
            batt_m_strbuf_StrBuf_push_text(arena, b, (p.name));
        }
        count = batt_add_i64(count, INT64_C(1));
        j = batt_add_i64(j, INT64_C(1));
    }
    return batt_m_strbuf_StrBuf_to_text(arena, b);
}

static batt_text batt_m_codegen_fn_func_leading_param(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_FuncInfo fi) {
    (void)arena;
    if ((fi.recv_type_id) >= INT64_C(0)) {
        batt_text cn = (_batt_slice_get_m_checker_NamedType(types, (fi.recv_type_id), __FILE__, __LINE__).cname);
        if (fi.recv_mutate) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, "), cn, BATT_TEXT(" *self") }, 3);
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, const "), cn, BATT_TEXT(" *self") }, 3);
    }
    return BATT_TEXT("batt_arena *arena");
}

static batt_text batt_m_codegen_fn_func_leading_args(batt_arena *arena, batt_m_checker_FuncInfo fi) {
    (void)arena;
    if ((fi.recv_type_id) >= INT64_C(0)) {
        return BATT_TEXT("arena, self");
    }
    return BATT_TEXT("arena");
}

static bool batt_m_codegen_fn_has_contract_kind(batt_arena *arena, batt_slice_m_ast_ContractClause contracts, bool want_ensures) {
    (void)arena;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(contracts).len)) {
        if ((_batt_slice_get_m_ast_ContractClause(contracts, i, __FILE__, __LINE__).is_ensures) == want_ensures) {
            return true;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return false;
}

static bool batt_m_codegen_fn_has_refined_param(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_ResolvedSig sig) {
    (void)arena;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((sig.pure_params)).len)) {
        if (batt_m_codegen_fn_is_refined_type(arena, types, _batt_slice_get_m_checker_Type((sig.pure_params), i, __FILE__, __LINE__))) {
            return true;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return false;
}

static bool batt_m_codegen_fn_func_has_requires(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_m_checker_FuncInfo fi) {
    (void)arena;
    if (batt_m_codegen_fn_has_contract_kind(arena, ((fi.decl).contracts), false)) {
        return true;
    }
    if ((fi.has_header_decl) && batt_m_codegen_fn_has_contract_kind(arena, ((fi.header_decl).contracts), false)) {
        return true;
    }
    if (((fi.entry_idx) >= INT64_C(0)) && batt_m_codegen_fn_has_contract_kind(arena, ((_batt_slice_get_m_checker_EntryInfo((prog.entries), (fi.entry_idx), __FILE__, __LINE__).decl).contracts), false)) {
        return true;
    }
    return false;
}

static bool batt_m_codegen_fn_func_has_ensures(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_m_checker_FuncInfo fi) {
    (void)arena;
    if (batt_m_codegen_fn_has_contract_kind(arena, ((fi.decl).contracts), true)) {
        return true;
    }
    if ((fi.has_header_decl) && batt_m_codegen_fn_has_contract_kind(arena, ((fi.header_decl).contracts), true)) {
        return true;
    }
    if (((fi.entry_idx) >= INT64_C(0)) && batt_m_codegen_fn_has_contract_kind(arena, ((_batt_slice_get_m_checker_EntryInfo((prog.entries), (fi.entry_idx), __FILE__, __LINE__).decl).contracts), true)) {
        return true;
    }
    return false;
}

static bool batt_m_codegen_fn_func_needs_wrapper(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_m_checker_FuncInfo fi) {
    (void)arena;
    return (batt_m_codegen_fn_has_refined_param(arena, (prog.types), (fi.sig)) || batt_m_codegen_fn_func_has_requires(arena, prog, fi));
}

static bool batt_m_codegen_fn_op_needs_wrapper(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_OpInfo op) {
    (void)arena;
    if (!((op.has_decl))) {
        return false;
    }
    if (batt_m_codegen_fn_has_refined_param(arena, types, (op.sig))) {
        return true;
    }
    if (((op.sig).has_return) && batt_m_codegen_fn_is_refined_type(arena, types, ((op.sig).return_type))) {
        return true;
    }
    return (((int64_t)(((op.decl).contracts)).len) > INT64_C(0));
}

static bool batt_m_codegen_fn_struct_has_refined_field(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_NamedType nt) {
    (void)arena;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((nt.fields)).len)) {
        if (batt_m_codegen_fn_is_refined_type(arena, types, (_batt_slice_get_m_checker_FieldInfo((nt.fields), i, __FILE__, __LINE__).typ))) {
            return true;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return false;
}

static void batt_m_codegen_Emitter_emit_refined_pred(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_checker_NamedType nt) {
    (void)arena;
    (void)self;
    if (!((nt.has_refined_decl))) {
        return;
    }
    batt_text base_ct = (_batt_slice_get_m_checker_NamedType(((self->prog).types), (nt.base_id), __FILE__, __LINE__).cname);
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
    batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), (((nt.refined_decl).pos).file), (((nt.refined_decl).pos).line));
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("static inline bool _batt_pred_"));
    batt_m_strbuf_StrBuf_push_text(arena, b, (nt.slice_key));
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("("));
    batt_m_codegen_fn_push_param_decl(arena, b, base_ct, BATT_TEXT("self"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(") {"));
    self->in_refined_pred = true;
    self->refined_self_type = batt_m_codegen_fn_val_t(arena, (nt.base_id));
    batt_m_codegen_EmittedExpr cond = batt_m_codegen_Emitter_emit_expr(arena, self, ((nt.refined_decl).cond));
    self->in_refined_pred = false;
    if ((_batt_slice_get_m_checker_NamedType(((self->prog).types), (nt.base_id), __FILE__, __LINE__).kind) == batt_m_checker_TypeKind_Refined) {
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    if (!_batt_pred_"));
        batt_m_strbuf_StrBuf_push_text(arena, b, (_batt_slice_get_m_checker_NamedType(((self->prog).types), (nt.base_id), __FILE__, __LINE__).slice_key));
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("(self)) { return false; }"));
    }
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    return "));
    batt_m_strbuf_StrBuf_push_text(arena, b, (cond.code));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(";"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
}

static void batt_m_codegen_Emitter_emit_struct_ctor(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_checker_NamedType nt) {
    (void)arena;
    (void)self;
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("static inline "));
    batt_m_strbuf_StrBuf_push_text(arena, b, (nt.cname));
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" _batt_ctor_"));
    batt_m_strbuf_StrBuf_push_text(arena, b, (nt.slice_key));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((nt.fields)).len)) {
        if (i > INT64_C(0)) {
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
        }
        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), (_batt_slice_get_m_checker_FieldInfo((nt.fields), i, __FILE__, __LINE__).typ)), (_batt_slice_get_m_checker_FieldInfo((nt.fields), i, __FILE__, __LINE__).name));
        i = batt_add_i64(i, INT64_C(1));
    }
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(", const char *_batt_file, int _batt_line) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)_batt_file;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)_batt_line;"));
    int64_t j = INT64_C(0);
    while (j < ((int64_t)((nt.fields)).len)) {
        if (batt_m_codegen_fn_is_refined_type(arena, ((self->prog).types), (_batt_slice_get_m_checker_FieldInfo((nt.fields), j, __FILE__, __LINE__).typ))) {
            batt_text rkey = (_batt_slice_get_m_checker_NamedType(((self->prog).types), ((_batt_slice_get_m_checker_FieldInfo((nt.fields), j, __FILE__, __LINE__).typ).type_id), __FILE__, __LINE__).slice_key);
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    _BATT_CONTRACT_AT(_batt_pred_"));
            batt_m_strbuf_StrBuf_push_text(arena, b, rkey);
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
            batt_m_strbuf_StrBuf_push_text(arena, b, (_batt_slice_get_m_checker_FieldInfo((nt.fields), j, __FILE__, __LINE__).name));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("), "));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("refinement failed: "));
            batt_m_strbuf_StrBuf_push_text(arena, b, rkey);
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(", _batt_file, _batt_line);"));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
        }
        j = batt_add_i64(j, INT64_C(1));
    }
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    return ("));
    batt_m_strbuf_StrBuf_push_text(arena, b, (nt.cname));
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("){ "));
    int64_t k = INT64_C(0);
    while (k < ((int64_t)((nt.fields)).len)) {
        if (k > INT64_C(0)) {
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
        }
        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)46));
        batt_m_strbuf_StrBuf_push_text(arena, b, (_batt_slice_get_m_checker_FieldInfo((nt.fields), k, __FILE__, __LINE__).name));
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" = "));
        batt_m_strbuf_StrBuf_push_text(arena, b, (_batt_slice_get_m_checker_FieldInfo((nt.fields), k, __FILE__, __LINE__).name));
        k = batt_add_i64(k, INT64_C(1));
    }
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(" };"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
}

static void batt_m_codegen_Emitter_emit_param_refinements(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_ast_Signature ast_sig, batt_m_checker_ResolvedSig sig, bool at_call_site, batt_text indent) {
    (void)arena;
    (void)self;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((ast_sig.pure_params)).len)) {
        batt_m_ast_Param p = _batt_slice_get_m_ast_Param((ast_sig.pure_params), i, __FILE__, __LINE__);
        batt_m_checker_Type pt = _batt_slice_get_m_checker_Type((sig.pure_params), i, __FILE__, __LINE__);
        if ((!(batt_text_eq((p.name), BATT_TEXT("_")))) && batt_m_codegen_fn_is_refined_type(arena, ((self->prog).types), pt)) {
            batt_text rkey = (_batt_slice_get_m_checker_NamedType(((self->prog).types), (pt.type_id), __FILE__, __LINE__).slice_key);
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
            if (at_call_site) {
                batt_m_strbuf_StrBuf_push_text(arena, b, indent);
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("_BATT_CONTRACT_AT(_batt_pred_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, rkey);
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
                batt_m_strbuf_StrBuf_push_text(arena, b, (p.name));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("), "));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("refinement failed: "));
                batt_m_strbuf_StrBuf_push_text(arena, b, rkey);
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(", _batt_file, _batt_line);"));
            } else {
                batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), ((p.pos).file), ((p.pos).line));
                batt_m_strbuf_StrBuf_push_text(arena, b, indent);
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("_BATT_CONTRACT(_batt_pred_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, rkey);
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
                batt_m_strbuf_StrBuf_push_text(arena, b, (p.name));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("), "));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("refinement failed: "));
                batt_m_strbuf_StrBuf_push_text(arena, b, rkey);
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
            }
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
}

static batt_slice_m_codegen_RenameEntry batt_m_codegen_fn_build_renames(batt_arena *arena, batt_m_ast_Signature from_sig, batt_m_ast_Signature to_sig) {
    (void)arena;
    int64_t total = batt_add_i64(((int64_t)((from_sig.effect_params)).len), ((int64_t)((from_sig.pure_params)).len));
    if (total == INT64_C(0)) {
        batt_slice_m_codegen_RenameEntry empty = ((batt_slice_m_codegen_RenameEntry){ .ptr = NULL, .len = 0 });
        return empty;
    }
    batt_m_codegen_RenameEntry dummy = ((batt_m_codegen_RenameEntry){ .from_name = BATT_TEXT(""), .to_name = BATT_TEXT("") });
    batt_mut_slice_m_codegen_RenameEntry out = _batt_new_slice_fill_m_codegen_RenameEntry(arena, dummy, total, __FILE__, __LINE__);
    int64_t cnt = INT64_C(0);
    int64_t i = INT64_C(0);
    while ((i < ((int64_t)((from_sig.effect_params)).len)) && (i < ((int64_t)((to_sig.effect_params)).len))) {
        batt_text a = (_batt_slice_get_m_ast_Param((from_sig.effect_params), i, __FILE__, __LINE__).name);
        batt_text b = (_batt_slice_get_m_ast_Param((to_sig.effect_params), i, __FILE__, __LINE__).name);
        if (((!(batt_text_eq(a, BATT_TEXT("_")))) && (!(batt_text_eq(b, BATT_TEXT("_"))))) && (!(batt_text_eq(a, b)))) {
            _batt_mut_slice_set_m_codegen_RenameEntry(out, cnt, ((batt_m_codegen_RenameEntry){ .from_name = a, .to_name = b }), __FILE__, __LINE__);
            cnt = batt_add_i64(cnt, INT64_C(1));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    int64_t j = INT64_C(0);
    while ((j < ((int64_t)((from_sig.pure_params)).len)) && (j < ((int64_t)((to_sig.pure_params)).len))) {
        batt_text a = (_batt_slice_get_m_ast_Param((from_sig.pure_params), j, __FILE__, __LINE__).name);
        batt_text b = (_batt_slice_get_m_ast_Param((to_sig.pure_params), j, __FILE__, __LINE__).name);
        if (((!(batt_text_eq(a, BATT_TEXT("_")))) && (!(batt_text_eq(b, BATT_TEXT("_"))))) && (!(batt_text_eq(a, b)))) {
            _batt_mut_slice_set_m_codegen_RenameEntry(out, cnt, ((batt_m_codegen_RenameEntry){ .from_name = a, .to_name = b }), __FILE__, __LINE__);
            cnt = batt_add_i64(cnt, INT64_C(1));
        }
        j = batt_add_i64(j, INT64_C(1));
    }
    return _batt_as_ro_slice_m_codegen_RenameEntry(_batt_mut_slice_sub_m_codegen_RenameEntry(out, INT64_C(0), true, cnt, __FILE__, __LINE__));
}

static void batt_m_codegen_Emitter_emit_contract_list(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_slice_m_ast_ContractClause contracts, bool want_ensures, bool at_call_site, batt_text label, batt_text indent) {
    (void)arena;
    (void)self;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(contracts).len)) {
        batt_m_ast_ContractClause cl = _batt_slice_get_m_ast_ContractClause(contracts, i, __FILE__, __LINE__);
        if ((cl.is_ensures) == want_ensures) {
            batt_m_codegen_EmittedExpr cond = batt_m_codegen_Emitter_emit_expr(arena, self, (cl.cond));
            batt_text kind_s = BATT_TEXT("requires");
            if (want_ensures) {
                kind_s = BATT_TEXT("ensures");
            }
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
            if (at_call_site) {
                batt_m_strbuf_StrBuf_push_text(arena, b, indent);
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("_BATT_CONTRACT_AT("));
                batt_m_strbuf_StrBuf_push_text(arena, b, (cond.code));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                batt_m_strbuf_StrBuf_push_text(arena, b, kind_s);
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" failed: "));
                batt_m_strbuf_StrBuf_push_c_escaped(arena, b, label);
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(", _batt_file, _batt_line);"));
            } else {
                batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), ((cl.pos).file), ((cl.pos).line));
                batt_m_strbuf_StrBuf_push_text(arena, b, indent);
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("_BATT_CONTRACT("));
                batt_m_strbuf_StrBuf_push_text(arena, b, (cond.code));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                batt_m_strbuf_StrBuf_push_text(arena, b, kind_s);
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" failed: "));
                batt_m_strbuf_StrBuf_push_c_escaped(arena, b, label);
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
            }
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
}

static void batt_m_codegen_Emitter_emit_func_contracts(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_checker_FuncInfo fi, bool want_ensures, bool at_call_site, batt_text indent) {
    (void)arena;
    (void)self;
    if ((fi.entry_idx) >= INT64_C(0)) {
        batt_m_ast_EntryDecl ed = (_batt_slice_get_m_checker_EntryInfo(((self->prog).entries), (fi.entry_idx), __FILE__, __LINE__).decl);
        self->renames = batt_m_codegen_fn_build_renames(arena, (ed.sig), ((fi.decl).sig));
        batt_m_codegen_Emitter_emit_contract_list(arena, self, b, (ed.contracts), want_ensures, at_call_site, (fi.name), indent);
        batt_slice_m_codegen_RenameEntry empty = ((batt_slice_m_codegen_RenameEntry){ .ptr = NULL, .len = 0 });
        self->renames = empty;
    }
    if (fi.has_header_decl) {
        self->renames = batt_m_codegen_fn_build_renames(arena, ((fi.header_decl).sig), ((fi.decl).sig));
        batt_m_codegen_Emitter_emit_contract_list(arena, self, b, ((fi.header_decl).contracts), want_ensures, at_call_site, (fi.name), indent);
        batt_slice_m_codegen_RenameEntry empty = ((batt_slice_m_codegen_RenameEntry){ .ptr = NULL, .len = 0 });
        self->renames = empty;
    }
    batt_m_codegen_Emitter_emit_contract_list(arena, self, b, ((fi.decl).contracts), want_ensures, at_call_site, (fi.name), indent);
}

static void batt_m_codegen_Emitter_setup_param_scope(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_ast_Signature ast_sig, batt_m_checker_ResolvedSig sig) {
    (void)arena;
    (void)self;
    self->var_cnt = INT64_C(0);
    self->scope_level = INT64_C(0);
    batt_m_codegen_Emitter_push_scope(arena, self);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((ast_sig.effect_params)).len)) {
        batt_m_ast_Param p = _batt_slice_get_m_ast_Param((ast_sig.effect_params), i, __FILE__, __LINE__);
        if (!(batt_text_eq((p.name), BATT_TEXT("_")))) {
            batt_m_codegen_Emitter_add_var(arena, self, (p.name), _batt_slice_get_m_checker_Type((sig.effect_params), i, __FILE__, __LINE__));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    int64_t j = INT64_C(0);
    while (j < ((int64_t)((ast_sig.pure_params)).len)) {
        batt_m_ast_Param p = _batt_slice_get_m_ast_Param((ast_sig.pure_params), j, __FILE__, __LINE__);
        if (!(batt_text_eq((p.name), BATT_TEXT("_")))) {
            batt_m_codegen_Emitter_add_var(arena, self, (p.name), _batt_slice_get_m_checker_Type((sig.pure_params), j, __FILE__, __LINE__));
        }
        j = batt_add_i64(j, INT64_C(1));
    }
}

static void batt_m_codegen_Emitter_set_func_context(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_checker_FuncInfo fi) {
    (void)arena;
    (void)self;
    if (batt_text_len((fi.module_name)) == INT64_C(0)) {
        self->cur_mod_idx = batt_neg_i64(INT64_C(1));
        batt_m_codegen_Emitter_set_uses(arena, self, (((self->prog).source_file).uses));
        return;
    }
    int64_t mi = INT64_C(0);
    while (mi < ((int64_t)(((self->prog).modules)).len)) {
        batt_m_checker_ModuleInfo m = _batt_slice_get_m_checker_ModuleInfo(((self->prog).modules), mi, __FILE__, __LINE__);
        if (batt_text_eq((m.name), (fi.module_name))) {
            self->cur_mod_idx = mi;
            int64_t fidx = INT64_C(0);
            while (fidx < ((int64_t)(((m.mod_ast).files)).len)) {
                batt_m_ast_SourceFile sf = _batt_slice_get_m_ast_SourceFile(((m.mod_ast).files), fidx, __FILE__, __LINE__);
                if (batt_text_eq((sf.filename), (((fi.decl).pos).file))) {
                    batt_m_codegen_Emitter_set_uses(arena, self, (sf.uses));
                    return;
                }
                fidx = batt_add_i64(fidx, INT64_C(1));
            }
            batt_m_codegen_Emitter_set_uses(arena, self, (((m.mod_ast).header).uses));
            return;
        }
        mi = batt_add_i64(mi, INT64_C(1));
    }
}

static batt_text batt_m_codegen_Emitter_adapt_slice_ro(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text code, batt_m_checker_Type actual, batt_m_checker_Type target) {
    (void)arena;
    (void)self;
    if ((((actual.is_slice) && (actual.is_mut)) && (target.is_slice)) && (!((target.is_mut)))) {
        batt_text sk = (_batt_slice_get_m_checker_NamedType(((self->prog).types), (actual.type_id), __FILE__, __LINE__).slice_key);
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_as_ro_slice_"), sk, BATT_TEXT("("), code, BATT_TEXT(")") }, 5);
    }
    return code;
}

static batt_text batt_m_codegen_Emitter_emit_expr_as(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_ast_Expr *expr, batt_m_checker_Type target) {
    (void)arena;
    (void)self;
    batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, expr, true, target);
    return batt_m_codegen_Emitter_adapt_slice_ro(arena, self, (r.code), (r.typ), target);
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_expr(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_ast_Expr *expr) {
    (void)arena;
    (void)self;
    return batt_m_codegen_Emitter_emit_expr_expected(arena, self, expr, false, batt_m_codegen_fn_void_t(arena));
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_expr_expected(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_ast_Expr *expr, bool has_exp, batt_m_checker_Type exp_t) {
    (void)arena;
    (void)self;
    {
        batt_m_ast_Expr _batt_m_63 = (*(expr));
        switch (_batt_m_63.tag) {
        case batt_m_ast_Expr_tag_Ident: {
            batt_m_ast_IdentExpr e = _batt_m_63.data.Ident;
            batt_text name = batt_m_codegen_Emitter_lookup_rename(arena, self, (e.name));
            int64_t vi = batt_m_codegen_Emitter_lookup_var(arena, self, name);
            if (vi >= INT64_C(0)) {
                return ((batt_m_codegen_EmittedExpr){ .code = name, .typ = (_batt_mut_slice_get_m_codegen_ScopeVar((self->vars), vi, __FILE__, __LINE__).typ) });
            }
            return ((batt_m_codegen_EmittedExpr){ .code = name, .typ = batt_m_codegen_fn_void_t(arena) });
            break;
        }
        case batt_m_ast_Expr_tag_Result: {
            return ((batt_m_codegen_EmittedExpr){ .code = BATT_TEXT("_batt_result"), .typ = (self->cur_ret_type) });
            break;
        }
        case batt_m_ast_Expr_tag_SelfExpr: {
            if (self->in_refined_pred) {
                return ((batt_m_codegen_EmittedExpr){ .code = BATT_TEXT("self"), .typ = (self->refined_self_type) });
            }
            batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo(((self->prog).funcs), (self->cur_func_id), __FILE__, __LINE__);
            batt_m_checker_Type st = ((batt_m_checker_Type){ .is_ptr = true, .is_slice = false, .is_mut = (fi.recv_mutate), .type_id = (fi.recv_type_id) });
            return ((batt_m_codegen_EmittedExpr){ .code = BATT_TEXT("self"), .typ = st });
            break;
        }
        case batt_m_ast_Expr_tag_Int: {
            batt_m_ast_IntLit e = _batt_m_63.data.Int;
            if (((has_exp && (!((exp_t.is_ptr)))) && (!((exp_t.is_slice)))) && ((exp_t.type_id) >= INT64_C(0))) {
                int64_t u = batt_m_codegen_fn_underlying_tid(arena, ((self->prog).types), (exp_t.type_id));
                if ((_batt_slice_get_m_checker_NamedType(((self->prog).types), u, __FILE__, __LINE__).kind) == batt_m_checker_TypeKind_U8) {
                    return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("((uint8_t)"), (e.value), BATT_TEXT(")") }, 3), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(1)) });
                }
            }
            return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("INT64_C("), (e.value), BATT_TEXT(")") }, 3), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(2)) });
            break;
        }
        case batt_m_ast_Expr_tag_Byte: {
            batt_m_ast_ByteLit e = _batt_m_63.data.Byte;
            return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("((uint8_t)"), batt_u8_to_text(arena, (e.value)), BATT_TEXT(")") }, 3), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(1)) });
            break;
        }
        case batt_m_ast_Expr_tag_Bool: {
            batt_m_ast_BoolLit e = _batt_m_63.data.Bool;
            if (e.value) {
                return ((batt_m_codegen_EmittedExpr){ .code = BATT_TEXT("true"), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(0)) });
            }
            return ((batt_m_codegen_EmittedExpr){ .code = BATT_TEXT("false"), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(0)) });
            break;
        }
        case batt_m_ast_Expr_tag_String: {
            batt_m_ast_StringLit e = _batt_m_63.data.String;
            batt_m_strbuf_StrBuf b = batt_m_strbuf_make(arena);
            batt_m_strbuf_StrBuf_push_text(arena, &(b), BATT_TEXT("BATT_TEXT("));
            batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)34));
            batt_m_strbuf_StrBuf_push_c_escaped(arena, &(b), (e.value));
            batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)34));
            batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)41));
            return ((batt_m_codegen_EmittedExpr){ .code = batt_m_strbuf_StrBuf_to_text(arena, &(b)), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(3)) });
            break;
        }
        case batt_m_ast_Expr_tag_Interp: {
            batt_m_ast_InterpExpr e = _batt_m_63.data.Interp;
            int64_t max_parts = batt_add_i64(((int64_t)((e.parts)).len), ((int64_t)((e.exprs)).len));
            batt_mut_slice_text items = _batt_new_slice_fill_text(arena, BATT_TEXT(""), max_parts, __FILE__, __LINE__);
            int64_t cnt = INT64_C(0);
            int64_t i = INT64_C(0);
            while (i < ((int64_t)((e.parts)).len)) {
                if (batt_text_len(_batt_slice_get_text((e.parts), i, __FILE__, __LINE__)) > INT64_C(0)) {
                    batt_m_strbuf_StrBuf lb = batt_m_strbuf_make(arena);
                    batt_m_strbuf_StrBuf_push_text(arena, &(lb), BATT_TEXT("BATT_TEXT("));
                    batt_m_strbuf_StrBuf_push_byte(arena, &(lb), ((uint8_t)34));
                    batt_m_strbuf_StrBuf_push_c_escaped(arena, &(lb), _batt_slice_get_text((e.parts), i, __FILE__, __LINE__));
                    batt_m_strbuf_StrBuf_push_byte(arena, &(lb), ((uint8_t)34));
                    batt_m_strbuf_StrBuf_push_byte(arena, &(lb), ((uint8_t)41));
                    _batt_mut_slice_set_text(items, cnt, batt_m_strbuf_StrBuf_to_text(arena, &(lb)), __FILE__, __LINE__);
                    cnt = batt_add_i64(cnt, INT64_C(1));
                }
                if (i < ((int64_t)((e.exprs)).len)) {
                    batt_m_codegen_EmittedExpr er = batt_m_codegen_Emitter_emit_expr(arena, self, _batt_new_m_ast_Expr(arena, _batt_slice_get_m_ast_Expr((e.exprs), i, __FILE__, __LINE__)));
                    if ((er.typ).is_slice) {
                        if ((er.typ).is_mut) {
                            _batt_mut_slice_set_text(items, cnt, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_mut_u8_slice_to_text(arena, "), (er.code), BATT_TEXT(")") }, 3), __FILE__, __LINE__);
                        } else {
                            _batt_mut_slice_set_text(items, cnt, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_u8_slice_to_text(arena, "), (er.code), BATT_TEXT(")") }, 3), __FILE__, __LINE__);
                        }
                    } else {
                        int64_t u = batt_m_codegen_fn_underlying_tid(arena, ((self->prog).types), ((er.typ).type_id));
                        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType(((self->prog).types), u, __FILE__, __LINE__);
                        int64_t oidx = batt_m_codegen_fn_find_op_idx(arena, nt, BATT_TEXT("to_text"));
                        batt_m_checker_OpInfo op = _batt_slice_get_m_checker_OpInfo((nt.ops), oidx, __FILE__, __LINE__);
                        if (op.is_builtin) {
                            if ((nt.kind) == batt_m_checker_TypeKind_Text) {
                                _batt_mut_slice_set_text(items, cnt, (er.code), __FILE__, __LINE__);
                            } else if (op.needs_arena) {
                                _batt_mut_slice_set_text(items, cnt, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), (nt.name), BATT_TEXT("_to_text(arena, "), (er.code), BATT_TEXT(")") }, 5), __FILE__, __LINE__);
                            } else {
                                _batt_mut_slice_set_text(items, cnt, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), (nt.name), BATT_TEXT("_to_text("), (er.code), BATT_TEXT(")") }, 5), __FILE__, __LINE__);
                            }
                        } else {
                            batt_m_checker_FuncInfo mfi = _batt_slice_get_m_checker_FuncInfo(((self->prog).funcs), (op.func_id), __FILE__, __LINE__);
                            batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), batt_m_codegen_fn_val_t(arena, u));
                            if (batt_m_codegen_fn_func_needs_wrapper(arena, (self->prog), mfi)) {
                                _batt_mut_slice_set_text(items, cnt, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_call_fn_"), (mfi.cname), BATT_TEXT("(arena, ((const "), ct, BATT_TEXT("[1]){ ("), (er.code), BATT_TEXT(") }), __FILE__, __LINE__)") }, 7), __FILE__, __LINE__);
                            } else {
                                _batt_mut_slice_set_text(items, cnt, batt_text_join(arena, (const batt_text[]){ (mfi.cname), BATT_TEXT("(arena, ((const "), ct, BATT_TEXT("[1]){ ("), (er.code), BATT_TEXT(") }))") }, 6), __FILE__, __LINE__);
                            }
                        }
                    }
                    cnt = batt_add_i64(cnt, INT64_C(1));
                }
                i = batt_add_i64(i, INT64_C(1));
            }
            if (cnt == INT64_C(0)) {
                return ((batt_m_codegen_EmittedExpr){ .code = BATT_TEXT("BATT_TEXT(\"\")"), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(3)) });
            }
            if (cnt == INT64_C(1)) {
                return ((batt_m_codegen_EmittedExpr){ .code = _batt_mut_slice_get_text(items, INT64_C(0), __FILE__, __LINE__), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(3)) });
            }
            batt_m_strbuf_StrBuf jb = batt_m_strbuf_make(arena);
            batt_m_strbuf_StrBuf_push_text(arena, &(jb), BATT_TEXT("batt_text_join(arena, (const batt_text[]){ "));
            int64_t k = INT64_C(0);
            while (k < cnt) {
                if (k > INT64_C(0)) {
                    batt_m_strbuf_StrBuf_push_text(arena, &(jb), BATT_TEXT(", "));
                }
                batt_m_strbuf_StrBuf_push_text(arena, &(jb), _batt_mut_slice_get_text(items, k, __FILE__, __LINE__));
                k = batt_add_i64(k, INT64_C(1));
            }
            batt_m_strbuf_StrBuf_push_text(arena, &(jb), BATT_TEXT(" }, "));
            batt_m_strbuf_StrBuf_push_i64(arena, &(jb), cnt);
            batt_m_strbuf_StrBuf_push_byte(arena, &(jb), ((uint8_t)41));
            return ((batt_m_codegen_EmittedExpr){ .code = batt_m_strbuf_StrBuf_to_text(arena, &(jb)), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(3)) });
            break;
        }
        case batt_m_ast_Expr_tag_Paren: {
            batt_m_ast_ParenExpr e = _batt_m_63.data.Paren;
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, (e.expr), has_exp, exp_t);
            return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), (r.code), BATT_TEXT(")") }, 3), .typ = (r.typ) });
            break;
        }
        case batt_m_ast_Expr_tag_Deref: {
            batt_m_ast_DerefExpr e = _batt_m_63.data.Deref;
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr(arena, self, (e.expr));
            return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(*("), (r.code), BATT_TEXT("))") }, 3), .typ = batt_m_codegen_fn_val_t(arena, ((r.typ).type_id)) });
            break;
        }
        case batt_m_ast_Expr_tag_Unary: {
            batt_m_ast_UnaryExpr e = _batt_m_63.data.Unary;
            if ((e.op) == batt_m_token_Kind_Bang) {
                batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, (e.expr), true, batt_m_codegen_fn_val_t(arena, INT64_C(0)));
                return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(!("), (r.code), BATT_TEXT("))") }, 3), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(0)) });
            }
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, (e.expr), true, batt_m_codegen_fn_val_t(arena, INT64_C(2)));
            return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_neg_i64("), (r.code), BATT_TEXT(")") }, 3), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(2)) });
            break;
        }
        case batt_m_ast_Expr_tag_New: {
            batt_m_ast_NewExpr e = _batt_m_63.data.New;
            bool inner_has_exp = false;
            batt_m_checker_Type inner_exp = batt_m_codegen_fn_void_t(arena);
            if ((has_exp && (exp_t.is_ptr)) && ((exp_t.type_id) >= INT64_C(0))) {
                inner_has_exp = true;
                inner_exp = batt_m_codegen_fn_val_t(arena, (exp_t.type_id));
            }
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, (e.expr), inner_has_exp, inner_exp);
            batt_m_checker_Type elem_t = (r.typ);
            batt_text val_code = (r.code);
            if (inner_has_exp) {
                elem_t = inner_exp;
                val_code = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, (r.code), (r.typ), inner_exp);
            }
            batt_text helper = batt_m_codegen_Emitter_register_new_helper(arena, self, elem_t);
            bool is_mut = true;
            if ((has_exp && (exp_t.is_ptr)) && (!((exp_t.is_mut)))) {
                is_mut = false;
            }
            batt_m_checker_Type ptr_t = ((batt_m_checker_Type){ .is_ptr = true, .is_slice = false, .is_mut = is_mut, .type_id = (elem_t.type_id) });
            return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ helper, BATT_TEXT("(arena, "), val_code, BATT_TEXT(")") }, 4), .typ = ptr_t });
            break;
        }
        case batt_m_ast_Expr_tag_NewSlice: {
            batt_m_ast_NewSliceExpr e = _batt_m_63.data.NewSlice;
            bool has_elem = false;
            batt_m_checker_Type elem_t = batt_m_codegen_fn_void_t(arena);
            bool is_mut = true;
            if ((has_exp && (exp_t.is_slice)) && ((exp_t.type_id) >= INT64_C(0))) {
                has_elem = true;
                elem_t = batt_m_codegen_fn_val_t(arena, (exp_t.type_id));
                is_mut = (exp_t.is_mut);
            }
            {
                batt_m_ast_OptExpr _batt_m_64 = (e.init);
                switch (_batt_m_64.tag) {
                case batt_m_ast_OptExpr_tag_Some: {
                    const batt_m_ast_Expr *init_e = _batt_m_64.data.Some;
                    batt_m_codegen_EmittedExpr ir = batt_m_codegen_Emitter_emit_expr_expected(arena, self, init_e, has_elem, elem_t);
                    batt_m_checker_Type final_et = (ir.typ);
                    batt_text init_code = (ir.code);
                    if (has_elem) {
                        final_et = elem_t;
                        init_code = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, (ir.code), (ir.typ), elem_t);
                    }
                    batt_text len_code = BATT_TEXT("0");
                    {
                        batt_m_ast_OptExpr _batt_m_65 = (e.len_expr);
                        if (_batt_m_65.tag == batt_m_ast_OptExpr_tag_Some) {
                            const batt_m_ast_Expr *le = _batt_m_65.data.Some;
                            batt_m_codegen_EmittedExpr lr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, le, true, batt_m_codegen_fn_val_t(arena, INT64_C(2)));
                            len_code = (lr.code);
                        }
                    }
                    batt_text sk = (_batt_slice_get_m_checker_NamedType(((self->prog).types), (final_et.type_id), __FILE__, __LINE__).slice_key);
                    batt_text code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_slice_fill_"), sk, BATT_TEXT("(arena, "), init_code, BATT_TEXT(", "), len_code, BATT_TEXT(", __FILE__, __LINE__)") }, 7);
                    batt_m_checker_Type res_t = ((batt_m_checker_Type){ .is_ptr = false, .is_slice = true, .is_mut = is_mut, .type_id = (final_et.type_id) });
                    if (!(is_mut)) {
                        code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_as_ro_slice_"), sk, BATT_TEXT("("), code, BATT_TEXT(")") }, 5);
                    }
                    return ((batt_m_codegen_EmittedExpr){ .code = code, .typ = res_t });
                    break;
                }
                case batt_m_ast_OptExpr_tag_None: {
                    if (((int64_t)((e.elems)).len) == INT64_C(0)) {
                        batt_text sk = (_batt_slice_get_m_checker_NamedType(((self->prog).types), (elem_t.type_id), __FILE__, __LINE__).slice_key);
                        batt_m_checker_Type res_t = ((batt_m_checker_Type){ .is_ptr = false, .is_slice = true, .is_mut = is_mut, .type_id = (elem_t.type_id) });
                        batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), res_t);
                        return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(("), ct, BATT_TEXT("){ .ptr = NULL, .len = 0 })") }, 3), .typ = res_t });
                    }
                    batt_m_codegen_EmittedExpr first_r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, _batt_new_m_ast_Expr(arena, _batt_slice_get_m_ast_Expr((e.elems), INT64_C(0), __FILE__, __LINE__)), has_elem, elem_t);
                    batt_m_checker_Type final_et = (first_r.typ);
                    if (has_elem) {
                        final_et = elem_t;
                    }
                    batt_text sk = (_batt_slice_get_m_checker_NamedType(((self->prog).types), (final_et.type_id), __FILE__, __LINE__).slice_key);
                    batt_text elem_ct = batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), final_et);
                    batt_m_strbuf_StrBuf b = batt_m_strbuf_make(arena);
                    batt_m_strbuf_StrBuf_push_text(arena, &(b), BATT_TEXT("_batt_new_slice_copy_"));
                    batt_m_strbuf_StrBuf_push_text(arena, &(b), sk);
                    batt_m_strbuf_StrBuf_push_text(arena, &(b), BATT_TEXT("(arena, (const "));
                    batt_m_strbuf_StrBuf_push_text(arena, &(b), elem_ct);
                    batt_m_strbuf_StrBuf_push_text(arena, &(b), BATT_TEXT("[]){ "));
                    batt_m_strbuf_StrBuf_push_text(arena, &(b), batt_m_codegen_Emitter_adapt_slice_ro(arena, self, (first_r.code), (first_r.typ), final_et));
                    int64_t i = INT64_C(1);
                    while (i < ((int64_t)((e.elems)).len)) {
                        batt_m_strbuf_StrBuf_push_text(arena, &(b), BATT_TEXT(", "));
                        batt_m_strbuf_StrBuf_push_text(arena, &(b), batt_m_codegen_Emitter_emit_expr_as(arena, self, _batt_new_m_ast_Expr(arena, _batt_slice_get_m_ast_Expr((e.elems), i, __FILE__, __LINE__)), final_et));
                        i = batt_add_i64(i, INT64_C(1));
                    }
                    batt_m_strbuf_StrBuf_push_text(arena, &(b), BATT_TEXT(" }, "));
                    batt_m_strbuf_StrBuf_push_i64(arena, &(b), ((int64_t)((e.elems)).len));
                    batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)41));
                    batt_text code = batt_m_strbuf_StrBuf_to_text(arena, &(b));
                    batt_m_checker_Type res_t = ((batt_m_checker_Type){ .is_ptr = false, .is_slice = true, .is_mut = is_mut, .type_id = (final_et.type_id) });
                    if (!(is_mut)) {
                        code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_as_ro_slice_"), sk, BATT_TEXT("("), code, BATT_TEXT(")") }, 5);
                    }
                    return ((batt_m_codegen_EmittedExpr){ .code = code, .typ = res_t });
                    break;
                }
                }
            }
            break;
        }
        case batt_m_ast_Expr_tag_Keep: {
            batt_m_ast_KeepExpr e = _batt_m_63.data.Keep;
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, (e.expr), has_exp, exp_t);
            batt_text helper = batt_m_codegen_Emitter_register_keep_helper(arena, self, (r.typ));
            return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ helper, BATT_TEXT("(arena, "), (r.code), BATT_TEXT(")") }, 4), .typ = (r.typ) });
            break;
        }
        case batt_m_ast_Expr_tag_Index: {
            batt_m_ast_IndexExpr e = _batt_m_63.data.Index;
            batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, (e.x));
            batt_m_codegen_EmittedExpr ir = batt_m_codegen_Emitter_emit_expr_expected(arena, self, (e.index), true, batt_m_codegen_fn_val_t(arena, INT64_C(2)));
            batt_text sk = (_batt_slice_get_m_checker_NamedType(((self->prog).types), ((xr.typ).type_id), __FILE__, __LINE__).slice_key);
            batt_text fn_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_slice_get_"), sk }, 2);
            if ((xr.typ).is_mut) {
                fn_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_mut_slice_get_"), sk }, 2);
            }
            return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ fn_name, BATT_TEXT("("), (xr.code), BATT_TEXT(", "), (ir.code), BATT_TEXT(", __FILE__, __LINE__)") }, 6), .typ = batt_m_codegen_fn_val_t(arena, ((xr.typ).type_id)) });
            break;
        }
        case batt_m_ast_Expr_tag_Slice: {
            batt_m_ast_SliceExpr e = _batt_m_63.data.Slice;
            batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, (e.x));
            batt_text lo_code = BATT_TEXT("INT64_C(0)");
            {
                batt_m_ast_OptExpr _batt_m_66 = (e.low);
                if (_batt_m_66.tag == batt_m_ast_OptExpr_tag_Some) {
                    const batt_m_ast_Expr *lo = _batt_m_66.data.Some;
                    batt_m_codegen_EmittedExpr lr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, lo, true, batt_m_codegen_fn_val_t(arena, INT64_C(2)));
                    lo_code = (lr.code);
                }
            }
            batt_text has_hi = BATT_TEXT("false");
            batt_text hi_code = BATT_TEXT("INT64_C(0)");
            {
                batt_m_ast_OptExpr _batt_m_67 = (e.high);
                if (_batt_m_67.tag == batt_m_ast_OptExpr_tag_Some) {
                    const batt_m_ast_Expr *hi = _batt_m_67.data.Some;
                    batt_m_codegen_EmittedExpr hr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, hi, true, batt_m_codegen_fn_val_t(arena, INT64_C(2)));
                    has_hi = BATT_TEXT("true");
                    hi_code = (hr.code);
                }
            }
            if (!(((xr.typ).is_slice))) {
                return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_text_sub("), (xr.code), BATT_TEXT(", "), lo_code, BATT_TEXT(", "), has_hi, BATT_TEXT(", "), hi_code, BATT_TEXT(")") }, 9), .typ = (xr.typ) });
            }
            batt_text sk = (_batt_slice_get_m_checker_NamedType(((self->prog).types), ((xr.typ).type_id), __FILE__, __LINE__).slice_key);
            if ((xr.typ).is_mut) {
                return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_mut_slice_sub_"), sk, BATT_TEXT("("), (xr.code), BATT_TEXT(", "), lo_code, BATT_TEXT(", "), has_hi, BATT_TEXT(", "), hi_code, BATT_TEXT(", __FILE__, __LINE__)") }, 11), .typ = (xr.typ) });
            }
            return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_slice_sub_"), sk, BATT_TEXT("("), (xr.code), BATT_TEXT(", "), lo_code, BATT_TEXT(", "), has_hi, BATT_TEXT(", "), hi_code, BATT_TEXT(", __FILE__, __LINE__)") }, 11), .typ = (xr.typ) });
            break;
        }
        case batt_m_ast_Expr_tag_StructLit: {
            batt_m_ast_StructLit e = _batt_m_63.data.StructLit;
            int64_t tid = batt_m_codegen_Emitter_lookup_type_id(arena, self, (e.module_name), (e.type_name));
            int64_t u = batt_m_codegen_fn_underlying_tid(arena, ((self->prog).types), tid);
            batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType(((self->prog).types), u, __FILE__, __LINE__);
            batt_m_strbuf_StrBuf b = batt_m_strbuf_make(arena);
            if (batt_m_codegen_fn_struct_has_refined_field(arena, ((self->prog).types), nt)) {
                batt_m_strbuf_StrBuf_push_text(arena, &(b), BATT_TEXT("_batt_ctor_"));
                batt_m_strbuf_StrBuf_push_text(arena, &(b), (nt.slice_key));
                batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)40));
                int64_t fi = INT64_C(0);
                while (fi < ((int64_t)((nt.fields)).len)) {
                    if (fi > INT64_C(0)) {
                        batt_m_strbuf_StrBuf_push_text(arena, &(b), BATT_TEXT(", "));
                    }
                    batt_m_checker_FieldInfo f = _batt_slice_get_m_checker_FieldInfo((nt.fields), fi, __FILE__, __LINE__);
                    int64_t j = INT64_C(0);
                    while (j < ((int64_t)((e.fields)).len)) {
                        if (batt_text_eq((_batt_slice_get_m_ast_FieldInit((e.fields), j, __FILE__, __LINE__).name), (f.name))) {
                            batt_m_strbuf_StrBuf_push_text(arena, &(b), batt_m_codegen_Emitter_emit_expr_as(arena, self, (_batt_slice_get_m_ast_FieldInit((e.fields), j, __FILE__, __LINE__).value), (f.typ)));
                            break;
                        }
                        j = batt_add_i64(j, INT64_C(1));
                    }
                    fi = batt_add_i64(fi, INT64_C(1));
                }
                batt_m_strbuf_StrBuf_push_text(arena, &(b), BATT_TEXT(", __FILE__, __LINE__)"));
            } else {
                batt_m_strbuf_StrBuf_push_text(arena, &(b), BATT_TEXT("(("));
                batt_m_strbuf_StrBuf_push_text(arena, &(b), (nt.cname));
                batt_m_strbuf_StrBuf_push_text(arena, &(b), BATT_TEXT("){ "));
                int64_t i = INT64_C(0);
                while (i < ((int64_t)((e.fields)).len)) {
                    if (i > INT64_C(0)) {
                        batt_m_strbuf_StrBuf_push_text(arena, &(b), BATT_TEXT(", "));
                    }
                    batt_m_ast_FieldInit finit = _batt_slice_get_m_ast_FieldInit((e.fields), i, __FILE__, __LINE__);
                    int64_t fidx = batt_m_codegen_fn_find_field_idx(arena, nt, (finit.name));
                    batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)46));
                    batt_m_strbuf_StrBuf_push_text(arena, &(b), (finit.name));
                    batt_m_strbuf_StrBuf_push_text(arena, &(b), BATT_TEXT(" = "));
                    batt_m_strbuf_StrBuf_push_text(arena, &(b), batt_m_codegen_Emitter_emit_expr_as(arena, self, (finit.value), (_batt_slice_get_m_checker_FieldInfo((nt.fields), fidx, __FILE__, __LINE__).typ)));
                    i = batt_add_i64(i, INT64_C(1));
                }
                batt_m_strbuf_StrBuf_push_text(arena, &(b), BATT_TEXT(" })"));
            }
            return ((batt_m_codegen_EmittedExpr){ .code = batt_m_strbuf_StrBuf_to_text(arena, &(b)), .typ = batt_m_codegen_fn_val_t(arena, tid) });
            break;
        }
        case batt_m_ast_Expr_tag_Binary: {
            batt_m_ast_BinaryExpr e = _batt_m_63.data.Binary;
            return batt_m_codegen_Emitter_emit_binary_expr(arena, self, e);
            break;
        }
        case batt_m_ast_Expr_tag_Selector: {
            batt_m_ast_SelectorExpr e = _batt_m_63.data.Selector;
            return batt_m_codegen_Emitter_emit_selector_expr(arena, self, e);
            break;
        }
        case batt_m_ast_Expr_tag_Call: {
            batt_m_ast_CallExpr e = _batt_m_63.data.Call;
            return batt_m_codegen_Emitter_emit_call_expr(arena, self, e);
            break;
        }
        }
    }
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_binary_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_ast_BinaryExpr e) {
    (void)arena;
    (void)self;
    if (((e.op) == batt_m_token_Kind_And) || ((e.op) == batt_m_token_Kind_Or)) {
        batt_m_codegen_EmittedExpr lr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, (e.left), true, batt_m_codegen_fn_val_t(arena, INT64_C(0)));
        batt_m_codegen_EmittedExpr rr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, (e.right), true, batt_m_codegen_fn_val_t(arena, INT64_C(0)));
        batt_text op_s = BATT_TEXT(" && ");
        if ((e.op) == batt_m_token_Kind_Or) {
            op_s = BATT_TEXT(" || ");
        }
        return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), (lr.code), op_s, (rr.code), BATT_TEXT(")") }, 5), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(0)) });
    }
    batt_m_codegen_EmittedExpr lr = batt_m_codegen_Emitter_emit_expr(arena, self, (e.left));
    batt_m_codegen_EmittedExpr rr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, (e.right), true, (lr.typ));
    int64_t lu = batt_m_codegen_fn_underlying_tid(arena, ((self->prog).types), ((lr.typ).type_id));
    bool is_u8 = ((_batt_slice_get_m_checker_NamedType(((self->prog).types), lu, __FILE__, __LINE__).kind) == batt_m_checker_TypeKind_U8);
    if ((((((e.op) == batt_m_token_Kind_Plus) || ((e.op) == batt_m_token_Kind_Minus)) || ((e.op) == batt_m_token_Kind_Star)) || ((e.op) == batt_m_token_Kind_Slash)) || ((e.op) == batt_m_token_Kind_Percent)) {
        batt_text fn_name = BATT_TEXT("");
        if (is_u8) {
            if ((e.op) == batt_m_token_Kind_Plus) {
                fn_name = BATT_TEXT("batt_add_u8");
            } else if ((e.op) == batt_m_token_Kind_Minus) {
                fn_name = BATT_TEXT("batt_sub_u8");
            } else if ((e.op) == batt_m_token_Kind_Star) {
                fn_name = BATT_TEXT("batt_mul_u8");
            } else if ((e.op) == batt_m_token_Kind_Slash) {
                fn_name = BATT_TEXT("batt_div_u8");
            } else {
                fn_name = BATT_TEXT("batt_mod_u8");
            }
        } else {
            if ((e.op) == batt_m_token_Kind_Plus) {
                fn_name = BATT_TEXT("batt_add_i64");
            } else if ((e.op) == batt_m_token_Kind_Minus) {
                fn_name = BATT_TEXT("batt_sub_i64");
            } else if ((e.op) == batt_m_token_Kind_Star) {
                fn_name = BATT_TEXT("batt_mul_i64");
            } else if ((e.op) == batt_m_token_Kind_Slash) {
                fn_name = BATT_TEXT("batt_div_i64");
            } else {
                fn_name = BATT_TEXT("batt_mod_i64");
            }
        }
        return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ fn_name, BATT_TEXT("("), (lr.code), BATT_TEXT(", "), (rr.code), BATT_TEXT(")") }, 6), .typ = batt_m_codegen_fn_val_t(arena, lu) });
    }
    batt_text op_s = BATT_TEXT(" == ");
    if ((e.op) == batt_m_token_Kind_Neq) {
        op_s = BATT_TEXT(" != ");
    } else if ((e.op) == batt_m_token_Kind_Lt) {
        op_s = BATT_TEXT(" < ");
    } else if ((e.op) == batt_m_token_Kind_Le) {
        op_s = BATT_TEXT(" <= ");
    } else if ((e.op) == batt_m_token_Kind_Gt) {
        op_s = BATT_TEXT(" > ");
    } else if ((e.op) == batt_m_token_Kind_Ge) {
        op_s = BATT_TEXT(" >= ");
    }
    return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), (lr.code), op_s, (rr.code), BATT_TEXT(")") }, 5), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(0)) });
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_enum_sel(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t tid, batt_text item_name) {
    (void)arena;
    (void)self;
    batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType(((self->prog).types), tid, __FILE__, __LINE__);
    if ((nt.kind) == batt_m_checker_TypeKind_IntEnum) {
        return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ (nt.cname), BATT_TEXT("_"), item_name }, 3), .typ = batt_m_codegen_fn_val_t(arena, tid) });
    }
    return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(("), (nt.cname), BATT_TEXT("){ .tag = "), (nt.cname), BATT_TEXT("_tag_"), item_name, BATT_TEXT(" })") }, 7), .typ = batt_m_codegen_fn_val_t(arena, tid) });
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_selector_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_ast_SelectorExpr e) {
    (void)arena;
    (void)self;
    if ((!((e.arrow))) && (!((e.mutate)))) {
        {
            batt_m_ast_Expr _batt_m_68 = (*((e.x)));
            switch (_batt_m_68.tag) {
            case batt_m_ast_Expr_tag_Ident: {
                batt_m_ast_IdentExpr id = _batt_m_68.data.Ident;
                if (batt_m_codegen_Emitter_lookup_var(arena, self, (id.name)) < INT64_C(0)) {
                    int64_t tid = batt_m_codegen_Emitter_lookup_type_id(arena, self, BATT_TEXT(""), (id.name));
                    if (tid >= INT64_C(0)) {
                        batt_m_checker_TypeKind k = (_batt_slice_get_m_checker_NamedType(((self->prog).types), tid, __FILE__, __LINE__).kind);
                        if ((k == batt_m_checker_TypeKind_IntEnum) || (k == batt_m_checker_TypeKind_TaggedEnum)) {
                            return batt_m_codegen_Emitter_emit_enum_sel(arena, self, tid, (e.name));
                        }
                    }
                }
                break;
            }
            case batt_m_ast_Expr_tag_Selector: {
                batt_m_ast_SelectorExpr inner = _batt_m_68.data.Selector;
                if ((!((inner.arrow))) && (!((inner.mutate)))) {
                    {
                        batt_m_ast_Expr _batt_m_69 = (*((inner.x)));
                        switch (_batt_m_69.tag) {
                        case batt_m_ast_Expr_tag_Ident: {
                            batt_m_ast_IdentExpr mod_id = _batt_m_69.data.Ident;
                            int64_t mi = batt_m_codegen_Emitter_find_use_mod(arena, self, (mod_id.name));
                            if (mi >= INT64_C(0)) {
                                int64_t tid = batt_m_codegen_Emitter_find_type_in_ids(arena, self, (_batt_slice_get_m_checker_ModuleInfo(((self->prog).modules), mi, __FILE__, __LINE__).pub_type_ids), (inner.name));
                                if (tid >= INT64_C(0)) {
                                    batt_m_checker_TypeKind k = (_batt_slice_get_m_checker_NamedType(((self->prog).types), tid, __FILE__, __LINE__).kind);
                                    if ((k == batt_m_checker_TypeKind_IntEnum) || (k == batt_m_checker_TypeKind_TaggedEnum)) {
                                        return batt_m_codegen_Emitter_emit_enum_sel(arena, self, tid, (e.name));
                                    }
                                }
                            }
                            break;
                        }
                        default: {
                            break;
                        }
                        }
                    }
                }
                break;
            }
            default: {
                break;
            }
            }
        }
    }
    batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, (e.x));
    int64_t u = batt_m_codegen_fn_underlying_tid(arena, ((self->prog).types), ((xr.typ).type_id));
    int64_t fidx = batt_m_codegen_fn_find_field_idx(arena, _batt_slice_get_m_checker_NamedType(((self->prog).types), u, __FILE__, __LINE__), (e.name));
    batt_m_checker_Type ft = (_batt_slice_get_m_checker_FieldInfo((_batt_slice_get_m_checker_NamedType(((self->prog).types), u, __FILE__, __LINE__).fields), fidx, __FILE__, __LINE__).typ);
    if (e.arrow) {
        return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), (xr.code), BATT_TEXT("->"), (e.name), BATT_TEXT(")") }, 5), .typ = ft });
    }
    return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), (xr.code), BATT_TEXT("."), (e.name), BATT_TEXT(")") }, 5), .typ = ft });
}

static void batt_m_codegen_Emitter_emit_call_args_list(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_ast_CallExpr call, batt_m_checker_ResolvedSig sig, bool has_leading) {
    (void)arena;
    (void)self;
    int64_t cnt = INT64_C(0);
    if (has_leading) {
        cnt = INT64_C(1);
    }
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((call.effect_args)).len)) {
        if (cnt > INT64_C(0)) {
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
        }
        batt_m_strbuf_StrBuf_push_text(arena, b, batt_m_codegen_Emitter_emit_expr_as(arena, self, (_batt_slice_get_m_ast_CallArg((call.effect_args), i, __FILE__, __LINE__).expr), _batt_slice_get_m_checker_Type((sig.effect_params), i, __FILE__, __LINE__)));
        cnt = batt_add_i64(cnt, INT64_C(1));
        i = batt_add_i64(i, INT64_C(1));
    }
    int64_t j = INT64_C(0);
    while (j < ((int64_t)((call.pure_args)).len)) {
        if (cnt > INT64_C(0)) {
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
        }
        batt_m_strbuf_StrBuf_push_text(arena, b, batt_m_codegen_Emitter_emit_expr_as(arena, self, (_batt_slice_get_m_ast_CallArg((call.pure_args), j, __FILE__, __LINE__).expr), _batt_slice_get_m_checker_Type((sig.pure_params), j, __FILE__, __LINE__)));
        cnt = batt_add_i64(cnt, INT64_C(1));
        j = batt_add_i64(j, INT64_C(1));
    }
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_func_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_ast_CallExpr call, int64_t fid) {
    (void)arena;
    (void)self;
    batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo(((self->prog).funcs), fid, __FILE__, __LINE__);
    batt_m_strbuf_StrBuf *b = _batt_new_m_strbuf_StrBuf(arena, batt_m_strbuf_make(arena));
    bool wrapped = batt_m_codegen_fn_func_needs_wrapper(arena, (self->prog), fi);
    if (wrapped) {
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("_batt_call_fn_"));
        batt_m_strbuf_StrBuf_push_text(arena, b, (fi.cname));
    } else {
        batt_m_strbuf_StrBuf_push_text(arena, b, (fi.cname));
    }
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("(arena"));
    batt_m_codegen_Emitter_emit_call_args_list(arena, self, b, call, (fi.sig), true);
    if (wrapped) {
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", __FILE__, __LINE__"));
    }
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)41));
    if (!(((fi.sig).has_return))) {
        return ((batt_m_codegen_EmittedExpr){ .code = batt_m_strbuf_StrBuf_to_text(arena, b), .typ = batt_m_codegen_fn_void_t(arena) });
    }
    return ((batt_m_codegen_EmittedExpr){ .code = batt_m_strbuf_StrBuf_to_text(arena, b), .typ = ((fi.sig).return_type) });
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_variant_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_ast_CallExpr call, int64_t tid, batt_text vname) {
    (void)arena;
    (void)self;
    batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType(((self->prog).types), tid, __FILE__, __LINE__);
    int64_t vidx = batt_m_codegen_fn_find_variant_idx(arena, nt, vname);
    batt_m_checker_Type pt = (_batt_slice_get_m_checker_VariantInfo((nt.variants), vidx, __FILE__, __LINE__).payload);
    batt_text arg_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, (_batt_slice_get_m_ast_CallArg((call.pure_args), INT64_C(0), __FILE__, __LINE__).expr), pt);
    return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(("), (nt.cname), BATT_TEXT("){ .tag = "), (nt.cname), BATT_TEXT("_tag_"), vname, BATT_TEXT(", .data = { ."), vname, BATT_TEXT(" = "), arg_code, BATT_TEXT(" } })") }, 11), .typ = batt_m_codegen_fn_val_t(arena, tid) });
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_call_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_ast_CallExpr call) {
    (void)arena;
    (void)self;
    {
        batt_m_ast_Expr _batt_m_70 = (*((call.callee)));
        switch (_batt_m_70.tag) {
        case batt_m_ast_Expr_tag_Ident: {
            batt_m_ast_IdentExpr id = _batt_m_70.data.Ident;
            int64_t fid = batt_neg_i64(INT64_C(1));
            if ((self->cur_mod_idx) >= INT64_C(0)) {
                fid = batt_m_codegen_Emitter_find_func_in_ids(arena, self, (_batt_slice_get_m_checker_ModuleInfo(((self->prog).modules), (self->cur_mod_idx), __FILE__, __LINE__).all_func_ids), (id.name));
            } else {
                fid = batt_m_codegen_Emitter_find_func_in_ids(arena, self, ((self->prog).main_func_ids), (id.name));
            }
            return batt_m_codegen_Emitter_emit_func_call(arena, self, call, fid);
            break;
        }
        case batt_m_ast_Expr_tag_Selector: {
            batt_m_ast_SelectorExpr sel = _batt_m_70.data.Selector;
            if ((!((sel.arrow))) && (!((sel.mutate)))) {
                {
                    batt_m_ast_Expr _batt_m_71 = (*((sel.x)));
                    switch (_batt_m_71.tag) {
                    case batt_m_ast_Expr_tag_Ident: {
                        batt_m_ast_IdentExpr id = _batt_m_71.data.Ident;
                        if (batt_m_codegen_Emitter_lookup_var(arena, self, (id.name)) < INT64_C(0)) {
                            int64_t mi = batt_m_codegen_Emitter_find_use_mod(arena, self, (id.name));
                            if (mi >= INT64_C(0)) {
                                int64_t fid = batt_m_codegen_Emitter_find_func_in_ids(arena, self, (_batt_slice_get_m_checker_ModuleInfo(((self->prog).modules), mi, __FILE__, __LINE__).pub_func_ids), (sel.name));
                                return batt_m_codegen_Emitter_emit_func_call(arena, self, call, fid);
                            }
                            int64_t tid = batt_m_codegen_Emitter_lookup_type_id(arena, self, BATT_TEXT(""), (id.name));
                            if ((tid >= INT64_C(0)) && ((_batt_slice_get_m_checker_NamedType(((self->prog).types), tid, __FILE__, __LINE__).kind) == batt_m_checker_TypeKind_TaggedEnum)) {
                                return batt_m_codegen_Emitter_emit_variant_call(arena, self, call, tid, (sel.name));
                            }
                        }
                        break;
                    }
                    case batt_m_ast_Expr_tag_Selector: {
                        batt_m_ast_SelectorExpr inner = _batt_m_71.data.Selector;
                        if ((!((inner.arrow))) && (!((inner.mutate)))) {
                            {
                                batt_m_ast_Expr _batt_m_72 = (*((inner.x)));
                                switch (_batt_m_72.tag) {
                                case batt_m_ast_Expr_tag_Ident: {
                                    batt_m_ast_IdentExpr mod_id = _batt_m_72.data.Ident;
                                    int64_t mi = batt_m_codegen_Emitter_find_use_mod(arena, self, (mod_id.name));
                                    if (mi >= INT64_C(0)) {
                                        int64_t tid = batt_m_codegen_Emitter_find_type_in_ids(arena, self, (_batt_slice_get_m_checker_ModuleInfo(((self->prog).modules), mi, __FILE__, __LINE__).pub_type_ids), (inner.name));
                                        if ((tid >= INT64_C(0)) && ((_batt_slice_get_m_checker_NamedType(((self->prog).types), tid, __FILE__, __LINE__).kind) == batt_m_checker_TypeKind_TaggedEnum)) {
                                            return batt_m_codegen_Emitter_emit_variant_call(arena, self, call, tid, (sel.name));
                                        }
                                    }
                                    break;
                                }
                                default: {
                                    break;
                                }
                                }
                            }
                        }
                        break;
                    }
                    default: {
                        break;
                    }
                    }
                }
            }
            batt_m_codegen_EmittedExpr recv = batt_m_codegen_Emitter_emit_expr(arena, self, (sel.x));
            if ((recv.typ).is_slice) {
                if (batt_text_eq((sel.name), BATT_TEXT("len"))) {
                    return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("((int64_t)("), (recv.code), BATT_TEXT(").len)") }, 3), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(2)) });
                }
                if (batt_text_eq((sel.name), BATT_TEXT("inspect"))) {
                    batt_text helper = batt_m_codegen_Emitter_register_inspect_helper(arena, self, (recv.typ));
                    return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ helper, BATT_TEXT("(arena, "), (recv.code), BATT_TEXT(")") }, 4), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(3)) });
                }
                if ((recv.typ).is_mut) {
                    return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_mut_u8_slice_to_text(arena, "), (recv.code), BATT_TEXT(")") }, 3), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(3)) });
                }
                return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_u8_slice_to_text(arena, "), (recv.code), BATT_TEXT(")") }, 3), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(3)) });
            }
            int64_t target_tid = ((recv.typ).type_id);
            if (!((sel.arrow))) {
                target_tid = batt_m_codegen_fn_underlying_tid(arena, ((self->prog).types), ((recv.typ).type_id));
            }
            if (batt_text_eq((sel.name), BATT_TEXT("inspect"))) {
                batt_text helper = batt_m_codegen_Emitter_register_inspect_helper(arena, self, batt_m_codegen_fn_val_t(arena, target_tid));
                batt_text arg_code = (recv.code);
                if (sel.arrow) {
                    arg_code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(*("), (recv.code), BATT_TEXT("))") }, 3);
                }
                return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ helper, BATT_TEXT("(arena, "), arg_code, BATT_TEXT(")") }, 4), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(3)) });
            }
            batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType(((self->prog).types), target_tid, __FILE__, __LINE__);
            int64_t oidx = batt_m_codegen_fn_find_op_idx(arena, nt, (sel.name));
            batt_m_checker_OpInfo op = _batt_slice_get_m_checker_OpInfo((nt.ops), oidx, __FILE__, __LINE__);
            if (op.is_builtin) {
                batt_m_strbuf_StrBuf *b = _batt_new_m_strbuf_StrBuf(arena, batt_m_strbuf_make(arena));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("batt_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (nt.name));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)95));
                batt_m_strbuf_StrBuf_push_text(arena, b, (op.name));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
                if (op.needs_arena) {
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("arena, "));
                }
                batt_m_strbuf_StrBuf_push_text(arena, b, (recv.code));
                batt_m_codegen_Emitter_emit_call_args_list(arena, self, b, call, (op.sig), true);
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)41));
                return ((batt_m_codegen_EmittedExpr){ .code = batt_m_strbuf_StrBuf_to_text(arena, b), .typ = ((op.sig).return_type) });
            }
            batt_text recv_arg = (recv.code);
            if (!((sel.arrow))) {
                recv_arg = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("&("), (recv.code), BATT_TEXT(")") }, 3);
            }
            if ((op.func_id) >= INT64_C(0)) {
                batt_m_checker_FuncInfo mfi = _batt_slice_get_m_checker_FuncInfo(((self->prog).funcs), (op.func_id), __FILE__, __LINE__);
                bool wrapped = batt_m_codegen_fn_func_needs_wrapper(arena, (self->prog), mfi);
                batt_m_strbuf_StrBuf *b = _batt_new_m_strbuf_StrBuf(arena, batt_m_strbuf_make(arena));
                if (wrapped) {
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("_batt_call_fn_"));
                    batt_m_strbuf_StrBuf_push_text(arena, b, (mfi.cname));
                } else {
                    batt_m_strbuf_StrBuf_push_text(arena, b, (mfi.cname));
                }
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("(arena, "));
                batt_m_strbuf_StrBuf_push_text(arena, b, recv_arg);
                batt_m_codegen_Emitter_emit_call_args_list(arena, self, b, call, (mfi.sig), true);
                if (wrapped) {
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", __FILE__, __LINE__"));
                }
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)41));
                if (!(((mfi.sig).has_return))) {
                    return ((batt_m_codegen_EmittedExpr){ .code = batt_m_strbuf_StrBuf_to_text(arena, b), .typ = batt_m_codegen_fn_void_t(arena) });
                }
                return ((batt_m_codegen_EmittedExpr){ .code = batt_m_strbuf_StrBuf_to_text(arena, b), .typ = ((mfi.sig).return_type) });
            }
            bool wrapped = batt_m_codegen_fn_op_needs_wrapper(arena, ((self->prog).types), op);
            batt_m_strbuf_StrBuf *b = _batt_new_m_strbuf_StrBuf(arena, batt_m_strbuf_make(arena));
            if (wrapped) {
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("_batt_call_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (nt.name));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)95));
                batt_m_strbuf_StrBuf_push_text(arena, b, (op.name));
            } else {
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("batt_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (nt.name));
                batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)95));
                batt_m_strbuf_StrBuf_push_text(arena, b, (op.name));
            }
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("(arena, "));
            batt_m_strbuf_StrBuf_push_text(arena, b, recv_arg);
            batt_m_codegen_Emitter_emit_call_args_list(arena, self, b, call, (op.sig), true);
            if (wrapped) {
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", __FILE__, __LINE__"));
            }
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)41));
            if (!(((op.sig).has_return))) {
                return ((batt_m_codegen_EmittedExpr){ .code = batt_m_strbuf_StrBuf_to_text(arena, b), .typ = batt_m_codegen_fn_void_t(arena) });
            }
            return ((batt_m_codegen_EmittedExpr){ .code = batt_m_strbuf_StrBuf_to_text(arena, b), .typ = ((op.sig).return_type) });
            break;
        }
        default: {
            return ((batt_m_codegen_EmittedExpr){ .code = BATT_TEXT(""), .typ = batt_m_codegen_fn_void_t(arena) });
            break;
        }
        }
    }
}

static batt_text batt_m_codegen_fn_c_type_name(batt_arena *arena, batt_text name) {
    (void)arena;
    if (batt_text_eq(name, BATT_TEXT("bool"))) {
        return BATT_TEXT("bool");
    }
    if (batt_text_eq(name, BATT_TEXT("u8"))) {
        return BATT_TEXT("uint8_t");
    }
    if (batt_text_eq(name, BATT_TEXT("i64"))) {
        return BATT_TEXT("int64_t");
    }
    if (batt_text_eq(name, BATT_TEXT("text"))) {
        return BATT_TEXT("batt_text");
    }
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), name }, 2);
}

static batt_text batt_m_codegen_fn_c_ast_type(batt_arena *arena, batt_m_ast_TypeExpr te) {
    (void)arena;
    if (te.is_slice) {
        if (te.is_mut) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_mut_slice_"), (te.name) }, 2);
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_slice_"), (te.name) }, 2);
    }
    batt_text base = batt_m_codegen_fn_c_type_name(arena, (te.name));
    if (te.is_ptr) {
        if (te.is_mut) {
            return batt_text_join(arena, (const batt_text[]){ base, BATT_TEXT(" *") }, 2);
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("const "), base, BATT_TEXT(" *") }, 3);
    }
    return base;
}

static batt_text batt_m_codegen_fn_c_ast_return_type(batt_arena *arena, batt_m_ast_OptTypeExpr rt) {
    (void)arena;
    {
        batt_m_ast_OptTypeExpr _batt_m_73 = rt;
        switch (_batt_m_73.tag) {
        case batt_m_ast_OptTypeExpr_tag_None: {
            return BATT_TEXT("void");
            break;
        }
        case batt_m_ast_OptTypeExpr_tag_Some: {
            batt_m_ast_TypeExpr te = _batt_m_73.data.Some;
            return batt_m_codegen_fn_c_ast_type(arena, te);
            break;
        }
        }
    }
}

static batt_text batt_m_codegen_fn_c_resolved_type(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t) {
    (void)arena;
    if ((t.type_id) < INT64_C(0)) {
        return BATT_TEXT("void");
    }
    batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType(types, (t.type_id), __FILE__, __LINE__);
    if (t.is_slice) {
        if (t.is_mut) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_mut_slice_"), (nt.slice_key) }, 2);
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_slice_"), (nt.slice_key) }, 2);
    }
    if (t.is_ptr) {
        if (t.is_mut) {
            return batt_text_join(arena, (const batt_text[]){ (nt.cname), BATT_TEXT(" *") }, 2);
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("const "), (nt.cname), BATT_TEXT(" *") }, 3);
    }
    return (nt.cname);
}

static batt_text batt_m_codegen_fn_c_resolved_return_type(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_ResolvedSig sig) {
    (void)arena;
    if (!((sig.has_return))) {
        return BATT_TEXT("void");
    }
    return batt_m_codegen_fn_c_resolved_type(arena, types, (sig.return_type));
}

static void batt_m_codegen_fn_push_param_decl(batt_arena *arena, batt_m_strbuf_StrBuf *b, batt_text ctype, batt_text name) {
    (void)arena;
    batt_m_strbuf_StrBuf_push_text(arena, b, ctype);
    if ((batt_text_len(ctype) == INT64_C(0)) || (batt_text_byte(ctype, batt_sub_i64(batt_text_len(ctype), INT64_C(1))) != ((uint8_t)42))) {
        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)32));
    }
    batt_m_strbuf_StrBuf_push_text(arena, b, name);
}

static batt_text batt_m_codegen_fn_format_ast_params(batt_arena *arena, batt_m_ast_Signature sig, batt_text leading) {
    (void)arena;
    batt_m_strbuf_StrBuf *b = _batt_new_m_strbuf_StrBuf(arena, batt_m_strbuf_make(arena));
    int64_t count = INT64_C(0);
    if (batt_text_len(leading) > INT64_C(0)) {
        batt_m_strbuf_StrBuf_push_text(arena, b, leading);
        count = INT64_C(1);
    }
    int64_t unused_idx = INT64_C(0);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((sig.effect_params)).len)) {
        batt_m_ast_Param p = _batt_slice_get_m_ast_Param((sig.effect_params), i, __FILE__, __LINE__);
        if (count > INT64_C(0)) {
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
        }
        batt_text pname = (p.name);
        if (batt_text_eq(pname, BATT_TEXT("_"))) {
            pname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_unused_"), batt_i64_to_text(arena, unused_idx) }, 2);
            unused_idx = batt_add_i64(unused_idx, INT64_C(1));
        }
        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_ast_type(arena, (p.typ)), pname);
        count = batt_add_i64(count, INT64_C(1));
        i = batt_add_i64(i, INT64_C(1));
    }
    int64_t j = INT64_C(0);
    while (j < ((int64_t)((sig.pure_params)).len)) {
        batt_m_ast_Param p = _batt_slice_get_m_ast_Param((sig.pure_params), j, __FILE__, __LINE__);
        if (count > INT64_C(0)) {
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
        }
        batt_text pname = (p.name);
        if (batt_text_eq(pname, BATT_TEXT("_"))) {
            pname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_unused_"), batt_i64_to_text(arena, unused_idx) }, 2);
            unused_idx = batt_add_i64(unused_idx, INT64_C(1));
        }
        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_ast_type(arena, (p.typ)), pname);
        count = batt_add_i64(count, INT64_C(1));
        j = batt_add_i64(j, INT64_C(1));
    }
    if (count == INT64_C(0)) {
        return BATT_TEXT("void");
    }
    return batt_m_strbuf_StrBuf_to_text(arena, b);
}

static void batt_m_codegen_fn_emit_bp_struct(batt_arena *arena, batt_m_strbuf_StrBuf *b, batt_m_ast_StructDecl d) {
    (void)arena;
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("typedef struct batt_"));
    batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(" {"));
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((d.fields)).len)) {
        batt_m_ast_FieldDecl f = _batt_slice_get_m_ast_FieldDecl((d.fields), i, __FILE__, __LINE__);
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    "));
        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_ast_type(arena, (f.typ)), (f.name));
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(";"));
        i = batt_add_i64(i, INT64_C(1));
    }
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("} batt_"));
    batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(";"));
}

static void batt_m_codegen_fn_emit_bp_enum(batt_arena *arena, batt_m_strbuf_StrBuf *b, batt_m_ast_EnumDecl d) {
    (void)arena;
    bool is_int_enum = false;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((d.items)).len)) {
        if (batt_text_len((_batt_slice_get_m_ast_Enumerator((d.items), i, __FILE__, __LINE__).value)) > INT64_C(0)) {
            is_int_enum = true;
            break;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    if (is_int_enum) {
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("typedef enum batt_"));
        batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(" : int32_t {"));
        int64_t j = INT64_C(0);
        while (j < ((int64_t)((d.items)).len)) {
            batt_m_ast_Enumerator it = _batt_slice_get_m_ast_Enumerator((d.items), j, __FILE__, __LINE__);
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    batt_"));
            batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
            batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)95));
            batt_m_strbuf_StrBuf_push_text(arena, b, (it.name));
            batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" = "));
            batt_m_strbuf_StrBuf_push_text(arena, b, (it.value));
            batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(","));
            j = batt_add_i64(j, INT64_C(1));
        }
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("} batt_"));
        batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(";"));
        return;
    }
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("typedef enum batt_"));
    batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("_tag : int32_t {"));
    int64_t j = INT64_C(0);
    while (j < ((int64_t)((d.items)).len)) {
        batt_m_ast_Enumerator it = _batt_slice_get_m_ast_Enumerator((d.items), j, __FILE__, __LINE__);
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    batt_"));
        batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("_tag_"));
        batt_m_strbuf_StrBuf_push_text(arena, b, (it.name));
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" = "));
        batt_m_strbuf_StrBuf_push_i64(arena, b, j);
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(","));
        j = batt_add_i64(j, INT64_C(1));
    }
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("} batt_"));
    batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("_tag;"));
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("typedef struct batt_"));
    batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(" {"));
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    batt_"));
    batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("_tag tag;"));
    bool has_payload = false;
    int64_t k = INT64_C(0);
    while (k < ((int64_t)((d.items)).len)) {
        {
            batt_m_ast_OptTypeExpr _batt_m_74 = (_batt_slice_get_m_ast_Enumerator((d.items), k, __FILE__, __LINE__).payload);
            switch (_batt_m_74.tag) {
            case batt_m_ast_OptTypeExpr_tag_Some: {
                has_payload = true;
                break;
            }
            case batt_m_ast_OptTypeExpr_tag_None: {
                break;
            }
            }
        }
        k = batt_add_i64(k, INT64_C(1));
    }
    if (has_payload) {
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    union {"));
        int64_t p = INT64_C(0);
        while (p < ((int64_t)((d.items)).len)) {
            {
                batt_m_ast_OptTypeExpr _batt_m_75 = (_batt_slice_get_m_ast_Enumerator((d.items), p, __FILE__, __LINE__).payload);
                switch (_batt_m_75.tag) {
                case batt_m_ast_OptTypeExpr_tag_Some: {
                    batt_m_ast_TypeExpr te = _batt_m_75.data.Some;
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("        "));
                    batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_ast_type(arena, te), (_batt_slice_get_m_ast_Enumerator((d.items), p, __FILE__, __LINE__).name));
                    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(";"));
                    break;
                }
                case batt_m_ast_OptTypeExpr_tag_None: {
                    break;
                }
                }
            }
            p = batt_add_i64(p, INT64_C(1));
        }
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    } data;"));
    }
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("} batt_"));
    batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(";"));
}

static void batt_m_codegen_fn_push_line_directive(batt_arena *arena, batt_m_strbuf_StrBuf *b, bool emit_lines, batt_text file, int64_t line) {
    (void)arena;
    if (((!(emit_lines)) || (batt_text_len(file) == INT64_C(0))) || (line <= INT64_C(0))) {
        return;
    }
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("#line "));
    batt_m_strbuf_StrBuf_push_i64(arena, b, line);
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" "));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
    batt_m_strbuf_StrBuf_push_c_escaped(arena, b, file);
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
}

static void batt_m_codegen_fn_push_synthetic_line(batt_arena *arena, batt_m_strbuf_StrBuf *b, bool emit_lines, batt_text tag) {
    (void)arena;
    if (!(emit_lines)) {
        return;
    }
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("#line 1 "));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
    batt_m_strbuf_StrBuf_push_text(arena, b, tag);
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
}

static void batt_m_codegen_fn_emit_runtime_header(batt_arena *arena, batt_m_strbuf_StrBuf *b) {
    (void)arena;
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#pragma once"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#include <stdbool.h>"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#include <stddef.h>"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#include <stdint.h>"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#include <stdlib.h>"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#include <string.h>"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifdef BATT_UNCHECKED"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define BATT_NO_CONTRACTS"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define _BATT_ASSERT(cond, msg) ((void)0)"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define _BATT_ASSERT_AT(cond, msg, file, line) do { (void)(file); (void)(line); } while (0)"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#else"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#include <stdio.h>"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline void _batt_fail(const char *file, int line, const char *msg) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    fprintf(stderr, \"%s:%d: %s\\n\", file, line, msg);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    abort();"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define _BATT_ASSERT(cond, msg) do { if (!(cond)) { _batt_fail(__FILE__, __LINE__, (msg)); } } while (0)"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define _BATT_ASSERT_AT(cond, msg, file, line) do { if (!(cond)) { _batt_fail((file), (line), (msg)); } } while (0)"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifdef BATT_NO_CONTRACTS"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define _BATT_CONTRACT(cond, msg) ((void)0)"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define _BATT_CONTRACT_AT(cond, msg, file, line) do { (void)(file); (void)(line); } while (0)"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#else"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define _BATT_CONTRACT(cond, msg) _BATT_ASSERT((cond), (msg))"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define _BATT_CONTRACT_AT(cond, msg, file, line) _BATT_ASSERT_AT((cond), (msg), (file), (line))"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline int64_t _batt_add_i64_at(int64_t a, int64_t b, const char *file, int line) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifdef BATT_UNCHECKED"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)file; (void)line;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return a + b;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#else"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    int64_t r = 0;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    _BATT_ASSERT_AT(!__builtin_add_overflow(a, b, &r), \"i64 addition overflow\", file, line);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return r;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define batt_add_i64(a, b) _batt_add_i64_at((a), (b), __FILE__, __LINE__)"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline int64_t _batt_sub_i64_at(int64_t a, int64_t b, const char *file, int line) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifdef BATT_UNCHECKED"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)file; (void)line;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return a - b;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#else"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    int64_t r = 0;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    _BATT_ASSERT_AT(!__builtin_sub_overflow(a, b, &r), \"i64 subtraction overflow\", file, line);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return r;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define batt_sub_i64(a, b) _batt_sub_i64_at((a), (b), __FILE__, __LINE__)"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline int64_t _batt_mul_i64_at(int64_t a, int64_t b, const char *file, int line) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifdef BATT_UNCHECKED"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)file; (void)line;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return a * b;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#else"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    int64_t r = 0;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    _BATT_ASSERT_AT(!__builtin_mul_overflow(a, b, &r), \"i64 multiplication overflow\", file, line);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return r;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define batt_mul_i64(a, b) _batt_mul_i64_at((a), (b), __FILE__, __LINE__)"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline int64_t _batt_neg_i64_at(int64_t a, const char *file, int line) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifdef BATT_UNCHECKED"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)file; (void)line;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return -a;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#else"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    _BATT_ASSERT_AT(a != INT64_MIN, \"i64 negation overflow\", file, line);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return -a;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define batt_neg_i64(a) _batt_neg_i64_at((a), __FILE__, __LINE__)"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline int64_t _batt_div_i64_at(int64_t a, int64_t b, const char *file, int line) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    _BATT_ASSERT_AT(b != 0, \"division by zero\", file, line);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    _BATT_ASSERT_AT(!(a == INT64_MIN && b == -1), \"i64 division overflow\", file, line);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return a / b;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define batt_div_i64(a, b) _batt_div_i64_at((a), (b), __FILE__, __LINE__)"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline int64_t _batt_mod_i64_at(int64_t a, int64_t b, const char *file, int line) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    _BATT_ASSERT_AT(b != 0, \"division by zero\", file, line);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    _BATT_ASSERT_AT(!(a == INT64_MIN && b == -1), \"i64 remainder overflow\", file, line);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return a % b;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define batt_mod_i64(a, b) _batt_mod_i64_at((a), (b), __FILE__, __LINE__)"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline uint8_t _batt_add_u8_at(uint8_t a, uint8_t b, const char *file, int line) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifdef BATT_UNCHECKED"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)file; (void)line;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return (uint8_t)(a + b);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#else"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    uint8_t r = 0;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    _BATT_ASSERT_AT(!__builtin_add_overflow(a, b, &r), \"u8 addition overflow\", file, line);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return r;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define batt_add_u8(a, b) _batt_add_u8_at((a), (b), __FILE__, __LINE__)"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline uint8_t _batt_sub_u8_at(uint8_t a, uint8_t b, const char *file, int line) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifdef BATT_UNCHECKED"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)file; (void)line;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return (uint8_t)(a - b);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#else"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    uint8_t r = 0;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    _BATT_ASSERT_AT(!__builtin_sub_overflow(a, b, &r), \"u8 subtraction overflow\", file, line);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return r;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define batt_sub_u8(a, b) _batt_sub_u8_at((a), (b), __FILE__, __LINE__)"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline uint8_t _batt_mul_u8_at(uint8_t a, uint8_t b, const char *file, int line) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifdef BATT_UNCHECKED"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)file; (void)line;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return (uint8_t)(a * b);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#else"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    uint8_t r = 0;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    _BATT_ASSERT_AT(!__builtin_mul_overflow(a, b, &r), \"u8 multiplication overflow\", file, line);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return r;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define batt_mul_u8(a, b) _batt_mul_u8_at((a), (b), __FILE__, __LINE__)"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline uint8_t _batt_div_u8_at(uint8_t a, uint8_t b, const char *file, int line) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    _BATT_ASSERT_AT(b != 0, \"division by zero\", file, line);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return (uint8_t)(a / b);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define batt_div_u8(a, b) _batt_div_u8_at((a), (b), __FILE__, __LINE__)"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline uint8_t _batt_mod_u8_at(uint8_t a, uint8_t b, const char *file, int line) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    _BATT_ASSERT_AT(b != 0, \"division by zero\", file, line);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return (uint8_t)(a % b);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define batt_mod_u8(a, b) _batt_mod_u8_at((a), (b), __FILE__, __LINE__)"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("typedef struct {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    const uint8_t *ptr;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t len;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("} batt_text;"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define BATT_TEXT(lit) ((batt_text){ .ptr = (const uint8_t *)(lit), .len = sizeof(lit) - 1 })"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline batt_text batt_text_from_cstr(const char *s) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (s == NULL) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        return (batt_text){ .ptr = NULL, .len = 0 };"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return (batt_text){ .ptr = (const uint8_t *)s, .len = strlen(s) };"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline batt_text batt_text_from_bytes(const void *ptr, size_t len) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return (batt_text){ .ptr = (const uint8_t *)ptr, .len = len };"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline int64_t batt_text_len(batt_text s) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return (int64_t)s.len;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline uint8_t _batt_text_byte_at(batt_text s, int64_t index, const char *file, int line) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    _BATT_ASSERT_AT(index >= 0 && (size_t)index < s.len, \"text.byte index out of bounds\", file, line);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return s.ptr[index];"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define batt_text_byte(s, index) _batt_text_byte_at((s), (index), __FILE__, __LINE__)"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline bool batt_text_eq(batt_text a, batt_text b) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (a.len != b.len) { return false; }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    for (size_t i = 0; i < a.len; i++) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (a.ptr[i] != b.ptr[i]) { return false; }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return true;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline bool batt_text_starts_with(batt_text s, batt_text prefix) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (prefix.len > s.len) { return false; }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    for (size_t i = 0; i < prefix.len; i++) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (s.ptr[i] != prefix.ptr[i]) { return false; }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return true;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline bool batt_text_ends_with(batt_text s, batt_text suffix) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (suffix.len > s.len) { return false; }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t off = s.len - suffix.len;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    for (size_t i = 0; i < suffix.len; i++) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (s.ptr[off + i] != suffix.ptr[i]) { return false; }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return true;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline int64_t batt_u8_to_i64(uint8_t b) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return (int64_t)b;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline uint8_t _batt_i64_to_u8_at(int64_t n, const char *file, int line) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    _BATT_ASSERT_AT(n >= 0 && n <= 255, \"i64.to_u8 out of range\", file, line);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return (uint8_t)n;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define batt_i64_to_u8(n) _batt_i64_to_u8_at((n), __FILE__, __LINE__)"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline batt_text _batt_text_sub_at(batt_text s, int64_t lo, bool has_hi, int64_t hi, const char *file, int line) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    int64_t end = has_hi ? hi : (int64_t)s.len;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    _BATT_ASSERT_AT(lo >= 0 && lo <= end && (size_t)end <= s.len, \"slice bounds out of range\", file, line);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t n = (size_t)(end - lo);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return (batt_text){ .ptr = n == 0 ? s.ptr : s.ptr + (size_t)lo, .len = n };"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define batt_text_sub(s, lo, has_hi, hi) _batt_text_sub_at((s), (lo), (has_hi), (hi), __FILE__, __LINE__)"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("typedef struct batt_arena_chunk {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    struct batt_arena_chunk *next;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    uint8_t *base;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t cap;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t pos;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("} batt_arena_chunk;"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("typedef struct batt_arena_lane {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    uint8_t *fixed_base;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t fixed_cap;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t fixed_pos;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    batt_arena_chunk *head;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    batt_arena_chunk *cur;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("} batt_arena_lane;"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("typedef struct batt_arena {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    batt_arena_lane lanes[2];"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    int active;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    bool growable;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t chunk_size;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("} batt_arena;"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("typedef struct batt_arena_mark {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    int prev_active;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    batt_arena_chunk *cur;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t pos;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("} batt_arena_mark;"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline batt_arena batt_arena_init_fixed(void *buf, size_t size) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t half = size / 2;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    uint8_t *raw = (uint8_t *)buf;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    batt_arena a = {0};"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    a.lanes[0].fixed_base = raw;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    a.lanes[0].fixed_cap = half;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    a.lanes[1].fixed_base = raw + half;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    a.lanes[1].fixed_cap = size - half;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    a.active = 0;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    a.growable = false;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return a;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline batt_arena batt_arena_init_growable(size_t initial_chunk_size) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    batt_arena a = {0};"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    a.active = 0;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    a.growable = true;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    a.chunk_size = initial_chunk_size > 0 ? initial_chunk_size : 4096;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return a;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline void batt_arena_destroy(batt_arena *arena) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (!arena->growable) { return; }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    for (int i = 0; i < 2; i++) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        batt_arena_chunk *c = arena->lanes[i].head;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        while (c != NULL) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            batt_arena_chunk *next = c->next;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            free(c->base);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            free(c);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            c = next;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        arena->lanes[i].head = NULL;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        arena->lanes[i].cur = NULL;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline void *_batt_arena_alloc_lane(batt_arena *arena, int lane_idx, size_t size, size_t align) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (align == 0) { align = 1; }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    batt_arena_lane *lane = &arena->lanes[lane_idx];"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (!arena->growable) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        size_t off = (lane->fixed_pos + (align - 1)) & ~(align - 1);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        bool ok = (off >= lane->fixed_pos) && (size <= lane->fixed_cap) && (off <= lane->fixed_cap - size);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifdef BATT_UNCHECKED"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (!ok) { abort(); }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#else"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (!ok) { _batt_fail(__FILE__, __LINE__, \"arena out of memory\"); }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        void *p = lane->fixed_base + off;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        lane->fixed_pos = off + size;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        return p;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    while (lane->cur != NULL) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        size_t off = (lane->cur->pos + (align - 1)) & ~(align - 1);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (off >= lane->cur->pos && size <= lane->cur->cap && off <= lane->cur->cap - size) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            void *p = lane->cur->base + off;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            lane->cur->pos = off + size;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            return p;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (lane->cur->next == NULL) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            break;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        lane->cur = lane->cur->next;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t cap = arena->chunk_size;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (size + align > cap) { cap = size + align; }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    batt_arena_chunk *chunk = (batt_arena_chunk *)malloc(sizeof(batt_arena_chunk));"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    uint8_t *base = (uint8_t *)malloc(cap);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifdef BATT_UNCHECKED"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (chunk == NULL || base == NULL) { abort(); }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#else"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (chunk == NULL || base == NULL) { _batt_fail(__FILE__, __LINE__, \"arena out of memory\"); }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    chunk->next = NULL;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    chunk->base = base;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    chunk->cap = cap;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    chunk->pos = size;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (lane->head == NULL) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        lane->head = chunk;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    } else {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        lane->cur->next = chunk;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    lane->cur = chunk;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return base;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline void *batt_arena_alloc(batt_arena *arena, size_t size, size_t align) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return _batt_arena_alloc_lane(arena, arena->active, size, align);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline void *batt_arena_keep_alloc(batt_arena *arena, size_t size, size_t align) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return _batt_arena_alloc_lane(arena, 1 - arena->active, size, align);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define BATT_ARENA_NEW(arena, T) ((T *)batt_arena_alloc((arena), sizeof(T), _Alignof(T)))"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define BATT_ARENA_KEEP_NEW(arena, T) ((T *)batt_arena_keep_alloc((arena), sizeof(T), _Alignof(T)))"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline batt_text batt_arena_copy_text(batt_arena *arena, const void *src, size_t len) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (len == 0) { return BATT_TEXT(\"\"); }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    uint8_t *dst = (uint8_t *)batt_arena_alloc(arena, len, 1);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    memcpy(dst, src, len);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return (batt_text){ .ptr = dst, .len = len };"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline batt_text batt_arena_keep_text(batt_arena *arena, const void *src, size_t len) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (len == 0) { return BATT_TEXT(\"\"); }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    uint8_t *dst = (uint8_t *)batt_arena_keep_alloc(arena, len, 1);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    memcpy(dst, src, len);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return (batt_text){ .ptr = dst, .len = len };"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline batt_arena_mark batt_arena_enter(batt_arena *arena) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    int prev = arena->active;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    int next = 1 - prev;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    batt_arena_lane *lane = &arena->lanes[next];"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    batt_arena_mark m;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    m.prev_active = prev;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    m.cur = lane->cur;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    m.pos = arena->growable ? (lane->cur != NULL ? lane->cur->pos : 0) : lane->fixed_pos;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    arena->active = next;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return m;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline void batt_arena_leave(batt_arena *arena, batt_arena_mark mark) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    batt_arena_lane *lane = &arena->lanes[arena->active];"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (!arena->growable) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        lane->fixed_pos = mark.pos;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    } else {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (mark.cur != NULL) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            lane->cur = mark.cur;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            lane->cur->pos = mark.pos;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            for (batt_arena_chunk *c = lane->cur->next; c != NULL; c = c->next) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                c->pos = 0;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        } else {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            for (batt_arena_chunk *c = lane->head; c != NULL; c = c->next) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                c->pos = 0;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            lane->cur = lane->head;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    arena->active = mark.prev_active;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define BATT_DECLARE_SLICE(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    typedef struct { const ElemC *ptr; size_t len; } batt_slice_##Name; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    typedef struct { ElemC *ptr; size_t len; } batt_mut_slice_##Name;"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define BATT_DEFINE_SLICE_OPS(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    static inline batt_slice_##Name _batt_as_ro_slice_##Name(batt_mut_slice_##Name s) { \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        return (batt_slice_##Name){ .ptr = s.ptr, .len = s.len }; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    } \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    static inline ElemC _batt_slice_get_##Name(batt_slice_##Name s, int64_t idx, const char *file, int line) { \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        _BATT_ASSERT_AT(idx >= 0 && (size_t)idx < s.len, \"slice index out of bounds\", file, line); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        return s.ptr[idx]; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    } \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    static inline ElemC _batt_mut_slice_get_##Name(batt_mut_slice_##Name s, int64_t idx, const char *file, int line) { \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        _BATT_ASSERT_AT(idx >= 0 && (size_t)idx < s.len, \"slice index out of bounds\", file, line); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        return s.ptr[idx]; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    } \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    static inline void _batt_mut_slice_set_##Name(batt_mut_slice_##Name s, int64_t idx, ElemC val, const char *file, int line) { \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        _BATT_ASSERT_AT(idx >= 0 && (size_t)idx < s.len, \"slice index out of bounds\", file, line); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        s.ptr[idx] = val; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    } \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    static inline batt_slice_##Name _batt_slice_sub_##Name(batt_slice_##Name s, int64_t lo, bool has_hi, int64_t hi, const char *file, int line) { \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        int64_t end = has_hi ? hi : (int64_t)s.len; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        _BATT_ASSERT_AT(lo >= 0 && lo <= end && (size_t)end <= s.len, \"slice bounds out of range\", file, line); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        size_t n = (size_t)(end - lo); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        return (batt_slice_##Name){ .ptr = n == 0 ? s.ptr : s.ptr + (size_t)lo, .len = n }; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    } \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    static inline batt_mut_slice_##Name _batt_mut_slice_sub_##Name(batt_mut_slice_##Name s, int64_t lo, bool has_hi, int64_t hi, const char *file, int line) { \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        int64_t end = has_hi ? hi : (int64_t)s.len; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        _BATT_ASSERT_AT(lo >= 0 && lo <= end && (size_t)end <= s.len, \"slice bounds out of range\", file, line); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        size_t n = (size_t)(end - lo); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        return (batt_mut_slice_##Name){ .ptr = n == 0 ? s.ptr : s.ptr + (size_t)lo, .len = n }; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    } \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    static inline batt_mut_slice_##Name _batt_new_slice_fill_##Name(batt_arena *arena, ElemC init, int64_t len, const char *file, int line) { \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        _BATT_ASSERT_AT(len >= 0, \"slice length must be non-negative\", file, line); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (len <= 0) { return (batt_mut_slice_##Name){ .ptr = NULL, .len = 0 }; } \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        ElemC *p = (ElemC *)batt_arena_alloc(arena, (size_t)len * sizeof(ElemC), _Alignof(ElemC)); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        for (int64_t i = 0; i < len; i++) { p[i] = init; } \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        return (batt_mut_slice_##Name){ .ptr = p, .len = (size_t)len }; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    } \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    static inline batt_mut_slice_##Name _batt_new_slice_copy_##Name(batt_arena *arena, const ElemC *src, size_t len) { \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (len == 0) { return (batt_mut_slice_##Name){ .ptr = NULL, .len = 0 }; } \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        ElemC *p = (ElemC *)batt_arena_alloc(arena, len * sizeof(ElemC), _Alignof(ElemC)); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        memcpy(p, src, len * sizeof(ElemC)); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        return (batt_mut_slice_##Name){ .ptr = p, .len = len }; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define BATT_DEFINE_SLICE(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    BATT_DECLARE_SLICE(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    BATT_DEFINE_SLICE_OPS(Name, ElemC)"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("BATT_DEFINE_SLICE(bool, bool)"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("BATT_DEFINE_SLICE(u8, uint8_t)"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("BATT_DEFINE_SLICE(i64, int64_t)"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("BATT_DEFINE_SLICE(text, batt_text)"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline batt_text _batt_text_concat_at(batt_arena *arena, batt_text a, batt_text b, const char *file, int line) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (a.len == 0 && b.len == 0) { return BATT_TEXT(\"\"); }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    _BATT_ASSERT_AT(a.len <= SIZE_MAX - b.len, \"text.concat length overflow\", file, line);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t total = a.len + b.len;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    uint8_t *dst = (uint8_t *)batt_arena_alloc(arena, total, 1);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (a.len > 0) { memcpy(dst, a.ptr, a.len); }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (b.len > 0) { memcpy(dst + a.len, b.ptr, b.len); }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return (batt_text){ .ptr = dst, .len = total };"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define batt_text_concat(arena, a, b) _batt_text_concat_at((arena), (a), (b), __FILE__, __LINE__)"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline batt_text batt_u8_slice_to_text(batt_arena *arena, batt_slice_u8 s) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return batt_arena_copy_text(arena, s.ptr, s.len);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline batt_text batt_mut_u8_slice_to_text(batt_arena *arena, batt_mut_slice_u8 s) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return batt_arena_copy_text(arena, s.ptr, s.len);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline batt_text batt_bool_to_text(bool v) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return v ? BATT_TEXT(\"true\") : BATT_TEXT(\"false\");"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline batt_text batt_u8_to_text(batt_arena *arena, uint8_t v) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    uint8_t buf[4];"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t i = 4;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    do {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        buf[--i] = (uint8_t)('0' + (v % 10));"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        v = (uint8_t)(v / 10);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    } while (v > 0);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return batt_arena_copy_text(arena, buf + i, 4 - i);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline batt_text batt_i64_to_text(batt_arena *arena, int64_t v) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    uint8_t buf[24];"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t i = 24;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    bool neg = v < 0;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    uint64_t uv = neg ? (uint64_t)(-(v + 1)) + 1u : (uint64_t)v;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    do {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        buf[--i] = (uint8_t)('0' + (uv % 10u));"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        uv /= 10u;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    } while (uv > 0);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (neg) { buf[--i] = '-'; }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return batt_arena_copy_text(arena, buf + i, 24 - i);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline batt_text batt_text_to_text(batt_text s) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return s;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline batt_text batt_text_join(batt_arena *arena, const batt_text *parts, size_t count) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t total = 0;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    for (size_t i = 0; i < count; i++) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        total += parts[i].len;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (total == 0) { return BATT_TEXT(\"\"); }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    uint8_t *dst = (uint8_t *)batt_arena_alloc(arena, total, 1);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t off = 0;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    for (size_t i = 0; i < count; i++) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (parts[i].len > 0) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            memcpy(dst + off, parts[i].ptr, parts[i].len);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            off += parts[i].len;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return (batt_text){ .ptr = dst, .len = total };"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static inline batt_text batt_inspect_text(batt_arena *arena, batt_text s) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t total = 2;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    for (size_t i = 0; i < s.len; i++) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        uint8_t c = s.ptr[i];"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (c == 10 || c == 13 || c == 9 || c == 92 || c == 34 || c == 0) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            total += 2;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        } else {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            total += 1;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    uint8_t *dst = (uint8_t *)batt_arena_alloc(arena, total, 1);"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t pos = 0;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    dst[pos++] = 34;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    for (size_t i = 0; i < s.len; i++) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        uint8_t c = s.ptr[i];"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (c == 10) { dst[pos++] = 92; dst[pos++] = 'n'; }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        else if (c == 13) { dst[pos++] = 92; dst[pos++] = 'r'; }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        else if (c == 9) { dst[pos++] = 92; dst[pos++] = 't'; }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        else if (c == 92) { dst[pos++] = 92; dst[pos++] = 92; }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        else if (c == 34) { dst[pos++] = 92; dst[pos++] = 34; }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        else if (c == 0) { dst[pos++] = 92; dst[pos++] = '0'; }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        else { dst[pos++] = c; }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    dst[pos++] = 34;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return (batt_text){ .ptr = dst, .len = pos };"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
}

static batt_m_codegen_Emitter * batt_m_codegen_fn_new_emitter(batt_arena *arena, batt_m_checker_CheckedProgram prog, bool emit_lines) {
    (void)arena;
    batt_slice_m_codegen_UseMapEntry empty_u = ((batt_slice_m_codegen_UseMapEntry){ .ptr = NULL, .len = 0 });
    batt_slice_m_codegen_RenameEntry empty_r = ((batt_slice_m_codegen_RenameEntry){ .ptr = NULL, .len = 0 });
    batt_m_codegen_ScopeVar dummy_sv = ((batt_m_codegen_ScopeVar){ .name = BATT_TEXT(""), .typ = batt_m_codegen_fn_void_t(arena), .scope_level = INT64_C(0) });
    batt_m_codegen_HelperEntry dummy_he = ((batt_m_codegen_HelperEntry){ .key = BATT_TEXT(""), .typ = batt_m_codegen_fn_void_t(arena) });
    return _batt_new_m_codegen_Emitter(arena, ((batt_m_codegen_Emitter){ .prog = prog, .emit_lines = emit_lines, .cur_mod_idx = batt_neg_i64(INT64_C(1)), .cur_uses = empty_u, .cur_func_id = batt_neg_i64(INT64_C(1)), .cur_ret_type = batt_m_codegen_fn_void_t(arena), .in_refined_pred = false, .refined_self_type = batt_m_codegen_fn_void_t(arena), .vars = _batt_new_slice_fill_m_codegen_ScopeVar(arena, dummy_sv, INT64_C(64), __FILE__, __LINE__), .var_cnt = INT64_C(0), .scope_level = INT64_C(0), .renames = empty_r, .match_seq = INT64_C(0), .arena_seq = INT64_C(0), .arena_marks = _batt_new_slice_fill_text(arena, BATT_TEXT(""), INT64_C(16), __FILE__, __LINE__), .arena_mark_cnt = INT64_C(0), .loop_arena_depths = _batt_new_slice_fill_i64(arena, INT64_C(0), INT64_C(16), __FILE__, __LINE__), .loop_depth = INT64_C(0), .new_helpers = _batt_new_slice_fill_m_codegen_HelperEntry(arena, dummy_he, INT64_C(32), __FILE__, __LINE__), .new_helper_cnt = INT64_C(0), .keep_helpers = _batt_new_slice_fill_m_codegen_HelperEntry(arena, dummy_he, INT64_C(32), __FILE__, __LINE__), .keep_helper_cnt = INT64_C(0), .inspect_helpers = _batt_new_slice_fill_m_codegen_HelperEntry(arena, dummy_he, INT64_C(32), __FILE__, __LINE__), .inspect_helper_cnt = INT64_C(0) }));
}

static void batt_m_codegen_Emitter_emit_func_wrapper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, int64_t fi_idx) {
    (void)arena;
    (void)self;
    batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo(((self->prog).funcs), fi_idx, __FILE__, __LINE__);
    self->cur_func_id = fi_idx;
    self->cur_ret_type = ((fi.sig).return_type);
    batt_m_codegen_Emitter_set_func_context(arena, self, fi);
    batt_m_codegen_Emitter_setup_param_scope(arena, self, ((fi.decl).sig), (fi.sig));
    batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, ((self->prog).types), ((fi.decl).sig), (fi.sig), batt_m_codegen_fn_func_leading_param(arena, ((self->prog).types), fi));
    batt_text arg_names = batt_m_codegen_fn_format_arg_names(arena, ((fi.decl).sig), batt_m_codegen_fn_func_leading_args(arena, fi));
    batt_text ret_ct = batt_m_codegen_fn_c_resolved_return_type(arena, ((self->prog).types), (fi.sig));
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("static inline "));
    batt_m_strbuf_StrBuf_push_text(arena, b, ret_ct);
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" _batt_call_fn_"));
    batt_m_strbuf_StrBuf_push_text(arena, b, (fi.cname));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
    batt_m_strbuf_StrBuf_push_text(arena, b, (fp.params_str));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(", const char *_batt_file, int _batt_line) {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)_batt_file;"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)_batt_line;"));
    batt_m_codegen_Emitter_emit_param_refinements(arena, self, b, ((fi.decl).sig), (fi.sig), true, BATT_TEXT("    "));
    batt_m_codegen_Emitter_emit_func_contracts(arena, self, b, fi, false, true, BATT_TEXT("    "));
    if (!(((fi.sig).has_return))) {
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    "));
        batt_m_strbuf_StrBuf_push_text(arena, b, (fi.cname));
        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
        batt_m_strbuf_StrBuf_push_text(arena, b, arg_names);
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
    } else {
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    return "));
        batt_m_strbuf_StrBuf_push_text(arena, b, (fi.cname));
        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
        batt_m_strbuf_StrBuf_push_text(arena, b, arg_names);
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(");"));
    }
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
}

static void batt_m_codegen_Emitter_emit_func_def(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, int64_t fi_idx, bool is_extern) {
    (void)arena;
    (void)self;
    batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo(((self->prog).funcs), fi_idx, __FILE__, __LINE__);
    self->cur_func_id = fi_idx;
    self->cur_ret_type = ((fi.sig).return_type);
    self->arena_mark_cnt = INT64_C(0);
    self->loop_depth = INT64_C(0);
    batt_m_codegen_Emitter_set_func_context(arena, self, fi);
    batt_m_codegen_Emitter_setup_param_scope(arena, self, ((fi.decl).sig), (fi.sig));
    batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, ((self->prog).types), ((fi.decl).sig), (fi.sig), batt_m_codegen_fn_func_leading_param(arena, ((self->prog).types), fi));
    batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), (((fi.decl).pos).file), (((fi.decl).pos).line));
    if (!(is_extern)) {
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("static "));
    }
    batt_m_strbuf_StrBuf_push_text(arena, b, batt_m_codegen_fn_c_resolved_return_type(arena, ((self->prog).types), (fi.sig)));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)32));
    batt_m_strbuf_StrBuf_push_text(arena, b, (fi.cname));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)40));
    batt_m_strbuf_StrBuf_push_text(arena, b, (fp.params_str));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(") {"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)arena;"));
    if ((fi.recv_type_id) >= INT64_C(0)) {
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)self;"));
    }
    int64_t ui = INT64_C(0);
    while (ui < ((int64_t)((fp.unused_names)).len)) {
        batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    (void)"));
        batt_m_strbuf_StrBuf_push_text(arena, b, _batt_slice_get_text((fp.unused_names), ui, __FILE__, __LINE__));
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(";"));
        ui = batt_add_i64(ui, INT64_C(1));
    }
    if (fi.is_entry) {
        batt_m_codegen_Emitter_emit_param_refinements(arena, self, b, ((fi.decl).sig), (fi.sig), false, BATT_TEXT("    "));
        batt_m_codegen_Emitter_emit_func_contracts(arena, self, b, fi, false, false, BATT_TEXT("    "));
    }
    int64_t si = INT64_C(0);
    while (si < ((int64_t)((((fi.decl).body)->stmts)).len)) {
        batt_m_codegen_Emitter_emit_stmt(arena, self, b, _batt_slice_get_m_ast_Stmt((((fi.decl).body)->stmts), si, __FILE__, __LINE__), BATT_TEXT("    "));
        si = batt_add_i64(si, INT64_C(1));
    }
    if ((!(((fi.sig).has_return))) && batt_m_codegen_fn_func_has_ensures(arena, (self->prog), fi)) {
        batt_m_codegen_Emitter_emit_func_contracts(arena, self, b, fi, true, false, BATT_TEXT("    "));
    }
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
}

static void batt_m_codegen_Emitter_emit_refinement_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_diag_Pos pos, batt_m_checker_Type t, batt_text expr_code, batt_text indent) {
    (void)arena;
    (void)self;
    if (!(batt_m_codegen_fn_is_refined_type(arena, ((self->prog).types), t))) {
        return;
    }
    batt_text rkey = (_batt_slice_get_m_checker_NamedType(((self->prog).types), (t.type_id), __FILE__, __LINE__).slice_key);
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
    batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), (pos.file), (pos.line));
    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_BATT_CONTRACT(_batt_pred_"), rkey, BATT_TEXT("("), expr_code, BATT_TEXT("), \"refinement failed: "), rkey, BATT_TEXT("\");") }, 8));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
}

static void batt_m_codegen_Emitter_emit_unwind_arenas(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, int64_t down_to, batt_text indent) {
    (void)arena;
    (void)self;
    int64_t i = batt_sub_i64((self->arena_mark_cnt), INT64_C(1));
    while (i >= down_to) {
        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("batt_arena_leave(arena, "), _batt_mut_slice_get_text((self->arena_marks), i, __FILE__, __LINE__), BATT_TEXT(");") }, 4));
        i = batt_sub_i64(i, INT64_C(1));
    }
}

static void batt_m_codegen_Emitter_emit_block_stmts(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_slice_m_ast_Stmt stmts, batt_text indent) {
    (void)arena;
    (void)self;
    batt_m_codegen_Emitter_push_scope(arena, self);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(stmts).len)) {
        batt_m_codegen_Emitter_emit_stmt(arena, self, b, _batt_slice_get_m_ast_Stmt(stmts, i, __FILE__, __LINE__), indent);
        i = batt_add_i64(i, INT64_C(1));
    }
    batt_m_codegen_Emitter_pop_scope(arena, self);
}

static batt_text batt_m_codegen_fn_strip_outer_parens(batt_arena *arena, batt_text s) {
    (void)arena;
    if (((batt_text_len(s) >= INT64_C(2)) && (batt_text_byte(s, INT64_C(0)) == ((uint8_t)40))) && (batt_text_byte(s, batt_sub_i64(batt_text_len(s), INT64_C(1))) == ((uint8_t)41))) {
        return batt_text_sub(s, INT64_C(1), true, batt_sub_i64(batt_text_len(s), INT64_C(1)));
    }
    return s;
}

static void batt_m_codegen_Emitter_emit_if_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_ast_IfStmt s, batt_text indent, bool is_else_if) {
    (void)arena;
    (void)self;
    batt_m_codegen_EmittedExpr cond = batt_m_codegen_Emitter_emit_expr(arena, self, (s.cond));
    if (!(is_else_if)) {
        batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), ((s.pos).file), ((s.pos).line));
        batt_m_strbuf_StrBuf_push_text(arena, b, indent);
    }
    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("if ("), batt_m_codegen_fn_strip_outer_parens(arena, (cond.code)), BATT_TEXT(") {") }, 3));
    batt_m_codegen_Emitter_emit_block_stmts(arena, self, b, ((s.then_block)->stmts), batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
    {
        batt_m_ast_ElseBranch _batt_m_76 = (s.else_branch);
        switch (_batt_m_76.tag) {
        case batt_m_ast_ElseBranch_tag_None: {
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIf: {
            const batt_m_ast_IfStmt *ei = _batt_m_76.data.ElseIf;
            batt_m_strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("} else ") }, 2));
            batt_m_codegen_Emitter_emit_if_stmt(arena, self, b, (*(ei)), indent, true);
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIfLet: {
            const batt_m_ast_IfLetStmt *eil = _batt_m_76.data.ElseIfLet;
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("} else {") }, 2));
            batt_m_codegen_Emitter_emit_if_let_stmt(arena, self, b, (*(eil)), batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseBlock: {
            const batt_m_ast_Block *eb = _batt_m_76.data.ElseBlock;
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("} else {") }, 2));
            batt_m_codegen_Emitter_emit_block_stmts(arena, self, b, (eb->stmts), batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        }
    }
}

static void batt_m_codegen_Emitter_emit_if_let_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_ast_IfLetStmt s, batt_text indent) {
    (void)arena;
    (void)self;
    batt_m_codegen_EmittedExpr tr = batt_m_codegen_Emitter_emit_expr(arena, self, (s.value));
    int64_t enum_tid = batt_m_codegen_fn_underlying_tid(arena, ((self->prog).types), ((tr.typ).type_id));
    batt_m_checker_NamedType et = _batt_slice_get_m_checker_NamedType(((self->prog).types), enum_tid, __FILE__, __LINE__);
    batt_text mvar = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_m_"), batt_i64_to_text(arena, (self->match_seq)) }, 2);
    self->match_seq = batt_add_i64((self->match_seq), INT64_C(1));
    batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), ((s.pos).file), ((s.pos).line));
    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
    batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
    batt_m_strbuf_StrBuf_push_text(arena, b, inner);
    batt_m_codegen_fn_push_param_decl(arena, b, (et.cname), mvar);
    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), (tr.code), BATT_TEXT(";") }, 3));
    batt_m_ast_MatchPattern pat = (s.pattern);
    if ((et.kind) == batt_m_checker_TypeKind_IntEnum) {
        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("if ("), mvar, BATT_TEXT(" == "), (et.cname), BATT_TEXT("_"), (pat.item_name), BATT_TEXT(") {") }, 8));
    } else {
        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("if ("), mvar, BATT_TEXT(".tag == "), (et.cname), BATT_TEXT("_tag_"), (pat.item_name), BATT_TEXT(") {") }, 8));
    }
    batt_text body_ind = batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("    ") }, 2);
    batt_m_codegen_Emitter_push_scope(arena, self);
    if ((((et.kind) == batt_m_checker_TypeKind_TaggedEnum) && (batt_text_len((pat.bind_name)) > INT64_C(0))) && (!(batt_text_eq((pat.bind_name), BATT_TEXT("_"))))) {
        int64_t vidx = batt_m_codegen_fn_find_variant_idx(arena, et, (pat.item_name));
        batt_m_checker_Type pt = (_batt_slice_get_m_checker_VariantInfo((et.variants), vidx, __FILE__, __LINE__).payload);
        batt_m_strbuf_StrBuf_push_text(arena, b, body_ind);
        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), pt), (pat.bind_name));
        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), mvar, BATT_TEXT(".data."), (pat.item_name), BATT_TEXT(";") }, 5));
        batt_m_codegen_Emitter_add_var(arena, self, (pat.bind_name), pt);
    }
    int64_t si = INT64_C(0);
    while (si < ((int64_t)(((s.then_block)->stmts)).len)) {
        batt_m_codegen_Emitter_emit_stmt(arena, self, b, _batt_slice_get_m_ast_Stmt(((s.then_block)->stmts), si, __FILE__, __LINE__), body_ind);
        si = batt_add_i64(si, INT64_C(1));
    }
    batt_m_codegen_Emitter_pop_scope(arena, self);
    {
        batt_m_ast_ElseBranch _batt_m_77 = (s.else_branch);
        switch (_batt_m_77.tag) {
        case batt_m_ast_ElseBranch_tag_None: {
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIf: {
            const batt_m_ast_IfStmt *ei = _batt_m_77.data.ElseIf;
            batt_m_strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("} else ") }, 2));
            batt_m_codegen_Emitter_emit_if_stmt(arena, self, b, (*(ei)), inner, true);
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIfLet: {
            const batt_m_ast_IfLetStmt *eil = _batt_m_77.data.ElseIfLet;
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("} else {") }, 2));
            batt_m_codegen_Emitter_emit_if_let_stmt(arena, self, b, (*(eil)), body_ind);
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseBlock: {
            const batt_m_ast_Block *eb = _batt_m_77.data.ElseBlock;
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("} else {") }, 2));
            batt_m_codegen_Emitter_emit_block_stmts(arena, self, b, (eb->stmts), body_ind);
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
            break;
        }
        }
    }
    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
}

static void batt_m_codegen_Emitter_emit_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_ast_Stmt stmt, batt_text indent) {
    (void)arena;
    (void)self;
    {
        batt_m_ast_Stmt _batt_m_78 = stmt;
        switch (_batt_m_78.tag) {
        case batt_m_ast_Stmt_tag_Let: {
            batt_m_ast_LetStmt s = _batt_m_78.data.Let;
            bool has_exp = false;
            batt_m_checker_Type target_t = batt_m_codegen_fn_void_t(arena);
            {
                batt_m_ast_OptTypeExpr _batt_m_79 = (s.typ);
                switch (_batt_m_79.tag) {
                case batt_m_ast_OptTypeExpr_tag_Some: {
                    batt_m_ast_TypeExpr te = _batt_m_79.data.Some;
                    target_t = batt_m_codegen_Emitter_resolve_type_expr(arena, self, te);
                    has_exp = true;
                    break;
                }
                case batt_m_ast_OptTypeExpr_tag_None: {
                    break;
                }
                }
            }
            batt_m_codegen_EmittedExpr val = batt_m_codegen_Emitter_emit_expr_expected(arena, self, (s.value), has_exp, target_t);
            batt_m_checker_Type final_t = (val.typ);
            batt_text code = (val.code);
            if (has_exp) {
                final_t = target_t;
                code = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, (val.code), (val.typ), target_t);
            }
            batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), ((s.pos).file), ((s.pos).line));
            batt_m_strbuf_StrBuf_push_text(arena, b, indent);
            batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), final_t), (s.name));
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), code, BATT_TEXT(";") }, 3));
            batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, (s.pos), final_t, (s.name), indent);
            batt_m_codegen_Emitter_add_var(arena, self, (s.name), final_t);
            break;
        }
        case batt_m_ast_Stmt_tag_Assign: {
            batt_m_ast_AssignStmt s = _batt_m_78.data.Assign;
            batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), ((s.pos).file), ((s.pos).line));
            {
                batt_m_ast_AssignTarget _batt_m_80 = (s.target);
                switch (_batt_m_80.tag) {
                case batt_m_ast_AssignTarget_tag_PtrField: {
                    batt_m_ast_PtrFieldTarget pf = _batt_m_80.data.PtrField;
                    batt_m_checker_Type pt = batt_m_codegen_fn_void_t(arena);
                    if (batt_text_eq((pf.ptr_name), BATT_TEXT("self"))) {
                        batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo(((self->prog).funcs), (self->cur_func_id), __FILE__, __LINE__);
                        pt = ((batt_m_checker_Type){ .is_ptr = true, .is_slice = false, .is_mut = (fi.recv_mutate), .type_id = (fi.recv_type_id) });
                    } else {
                        int64_t vi = batt_m_codegen_Emitter_lookup_var(arena, self, (pf.ptr_name));
                        pt = (_batt_mut_slice_get_m_codegen_ScopeVar((self->vars), vi, __FILE__, __LINE__).typ);
                    }
                    int64_t u = batt_m_codegen_fn_underlying_tid(arena, ((self->prog).types), (pt.type_id));
                    int64_t fidx = batt_m_codegen_fn_find_field_idx(arena, _batt_slice_get_m_checker_NamedType(((self->prog).types), u, __FILE__, __LINE__), (pf.field_name));
                    batt_m_checker_Type ft = (_batt_slice_get_m_checker_FieldInfo((_batt_slice_get_m_checker_NamedType(((self->prog).types), u, __FILE__, __LINE__).fields), fidx, __FILE__, __LINE__).typ);
                    {
                        batt_m_ast_OptExpr _batt_m_81 = (pf.index);
                        switch (_batt_m_81.tag) {
                        case batt_m_ast_OptExpr_tag_Some: {
                            const batt_m_ast_Expr *idx_e = _batt_m_81.data.Some;
                            batt_m_codegen_EmittedExpr idx_r = batt_m_codegen_Emitter_emit_expr(arena, self, idx_e);
                            batt_m_checker_Type elem_t = batt_m_codegen_fn_val_t(arena, (ft.type_id));
                            batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, (s.value), elem_t);
                            batt_text sk = (_batt_slice_get_m_checker_NamedType(((self->prog).types), (ft.type_id), __FILE__, __LINE__).slice_key);
                            if (batt_m_codegen_fn_is_refined_type(arena, ((self->prog).types), elem_t)) {
                                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
                                batt_m_strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
                                batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), elem_t), BATT_TEXT("_batt_v"));
                                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 3));
                                batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, (s.pos), elem_t, BATT_TEXT("_batt_v"), batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
                                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    _batt_mut_slice_set_"), sk, BATT_TEXT("("), (pf.ptr_name), BATT_TEXT("->"), (pf.field_name), BATT_TEXT(", "), (idx_r.code), BATT_TEXT(", _batt_v, __FILE__, __LINE__);") }, 10));
                                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
                            } else {
                                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_batt_mut_slice_set_"), sk, BATT_TEXT("("), (pf.ptr_name), BATT_TEXT("->"), (pf.field_name), BATT_TEXT(", "), (idx_r.code), BATT_TEXT(", "), val_code, BATT_TEXT(", __FILE__, __LINE__);") }, 12));
                            }
                            break;
                        }
                        case batt_m_ast_OptExpr_tag_None: {
                            batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, (s.value), ft);
                            batt_text lhs = batt_text_join(arena, (const batt_text[]){ (pf.ptr_name), BATT_TEXT("->"), (pf.field_name) }, 3);
                            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, lhs, BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 5));
                            batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, (s.pos), ft, lhs, indent);
                            break;
                        }
                        }
                    }
                    break;
                }
                case batt_m_ast_AssignTarget_tag_Index: {
                    batt_m_ast_IndexTarget ix = _batt_m_80.data.Index;
                    int64_t vi = batt_m_codegen_Emitter_lookup_var(arena, self, (ix.name));
                    batt_m_checker_Type st = (_batt_mut_slice_get_m_codegen_ScopeVar((self->vars), vi, __FILE__, __LINE__).typ);
                    batt_m_checker_Type elem_t = batt_m_codegen_fn_val_t(arena, (st.type_id));
                    batt_m_codegen_EmittedExpr idx_r = batt_m_codegen_Emitter_emit_expr(arena, self, (ix.index));
                    batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, (s.value), elem_t);
                    batt_text sk = (_batt_slice_get_m_checker_NamedType(((self->prog).types), (st.type_id), __FILE__, __LINE__).slice_key);
                    if (batt_m_codegen_fn_is_refined_type(arena, ((self->prog).types), elem_t)) {
                        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
                        batt_m_strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
                        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), elem_t), BATT_TEXT("_batt_v"));
                        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 3));
                        batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, (s.pos), elem_t, BATT_TEXT("_batt_v"), batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
                        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    _batt_mut_slice_set_"), sk, BATT_TEXT("("), (ix.name), BATT_TEXT(", "), (idx_r.code), BATT_TEXT(", _batt_v, __FILE__, __LINE__);") }, 8));
                        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
                    } else {
                        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_batt_mut_slice_set_"), sk, BATT_TEXT("("), (ix.name), BATT_TEXT(", "), (idx_r.code), BATT_TEXT(", "), val_code, BATT_TEXT(", __FILE__, __LINE__);") }, 10));
                    }
                    break;
                }
                case batt_m_ast_AssignTarget_tag_Deref: {
                    const batt_m_ast_Expr *de = _batt_m_80.data.Deref;
                    batt_m_codegen_EmittedExpr dr = batt_m_codegen_Emitter_emit_expr(arena, self, de);
                    batt_m_checker_Type target_t = batt_m_codegen_fn_val_t(arena, ((dr.typ).type_id));
                    batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, (s.value), target_t);
                    batt_text lhs = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*("), (dr.code), BATT_TEXT(")") }, 3);
                    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, lhs, BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 5));
                    batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, (s.pos), target_t, lhs, indent);
                    break;
                }
                case batt_m_ast_AssignTarget_tag_Var: {
                    batt_slice_text parts = _batt_m_80.data.Var;
                    int64_t vi = batt_m_codegen_Emitter_lookup_var(arena, self, _batt_slice_get_text(parts, INT64_C(0), __FILE__, __LINE__));
                    batt_m_checker_Type cur_t = (_batt_mut_slice_get_m_codegen_ScopeVar((self->vars), vi, __FILE__, __LINE__).typ);
                    batt_m_strbuf_StrBuf lhs_b = batt_m_strbuf_make(arena);
                    batt_m_strbuf_StrBuf_push_text(arena, &(lhs_b), _batt_slice_get_text(parts, INT64_C(0), __FILE__, __LINE__));
                    int64_t pi = INT64_C(1);
                    while (pi < ((int64_t)(parts).len)) {
                        int64_t u = batt_m_codegen_fn_underlying_tid(arena, ((self->prog).types), (cur_t.type_id));
                        int64_t fidx = batt_m_codegen_fn_find_field_idx(arena, _batt_slice_get_m_checker_NamedType(((self->prog).types), u, __FILE__, __LINE__), _batt_slice_get_text(parts, pi, __FILE__, __LINE__));
                        cur_t = (_batt_slice_get_m_checker_FieldInfo((_batt_slice_get_m_checker_NamedType(((self->prog).types), u, __FILE__, __LINE__).fields), fidx, __FILE__, __LINE__).typ);
                        batt_m_strbuf_StrBuf_push_byte(arena, &(lhs_b), ((uint8_t)46));
                        batt_m_strbuf_StrBuf_push_text(arena, &(lhs_b), _batt_slice_get_text(parts, pi, __FILE__, __LINE__));
                        pi = batt_add_i64(pi, INT64_C(1));
                    }
                    batt_text lhs = batt_m_strbuf_StrBuf_to_text(arena, &(lhs_b));
                    batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, (s.value), cur_t);
                    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, lhs, BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 5));
                    batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, (s.pos), cur_t, lhs, indent);
                    break;
                }
                }
            }
            break;
        }
        case batt_m_ast_Stmt_tag_LetElse: {
            batt_m_ast_LetElseStmt s = _batt_m_78.data.LetElse;
            batt_m_codegen_EmittedExpr tr = batt_m_codegen_Emitter_emit_expr(arena, self, (s.value));
            int64_t enum_tid = batt_m_codegen_fn_underlying_tid(arena, ((self->prog).types), ((tr.typ).type_id));
            batt_m_checker_NamedType et = _batt_slice_get_m_checker_NamedType(((self->prog).types), enum_tid, __FILE__, __LINE__);
            batt_text mvar = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_m_"), batt_i64_to_text(arena, (self->match_seq)) }, 2);
            self->match_seq = batt_add_i64((self->match_seq), INT64_C(1));
            batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), ((s.pos).file), ((s.pos).line));
            batt_m_strbuf_StrBuf_push_text(arena, b, indent);
            batt_m_codegen_fn_push_param_decl(arena, b, (et.cname), mvar);
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), (tr.code), BATT_TEXT(";") }, 3));
            batt_text sep = BATT_TEXT("_tag_");
            if ((et.kind) == batt_m_checker_TypeKind_IntEnum) {
                sep = BATT_TEXT("_");
                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("switch ("), mvar, BATT_TEXT(") {") }, 4));
            } else {
                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("switch ("), mvar, BATT_TEXT(".tag) {") }, 4));
            }
            batt_m_ast_MatchPattern pat = (s.pattern);
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("case "), (et.cname), sep, (pat.item_name), BATT_TEXT(": break;") }, 6));
            batt_text arm_ind = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
            if (s.has_arms) {
                int64_t ai = INT64_C(0);
                while (ai < ((int64_t)((s.else_arms)).len)) {
                    batt_m_ast_MatchArm arm = _batt_slice_get_m_ast_MatchArm((s.else_arms), ai, __FILE__, __LINE__);
                    if (arm.is_wildcard) {
                        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("default: {") }, 2));
                    } else {
                        int64_t pi = INT64_C(0);
                        while (pi < ((int64_t)((arm.patterns)).len)) {
                            batt_m_ast_MatchPattern ep = _batt_slice_get_m_ast_MatchPattern((arm.patterns), pi, __FILE__, __LINE__);
                            if (pi == batt_sub_i64(((int64_t)((arm.patterns)).len), INT64_C(1))) {
                                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("case "), (et.cname), sep, (ep.item_name), BATT_TEXT(": {") }, 6));
                            } else {
                                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("case "), (et.cname), sep, (ep.item_name), BATT_TEXT(":") }, 6));
                            }
                            pi = batt_add_i64(pi, INT64_C(1));
                        }
                    }
                    batt_m_codegen_Emitter_push_scope(arena, self);
                    if (((!((arm.is_wildcard))) && ((et.kind) == batt_m_checker_TypeKind_TaggedEnum)) && (((int64_t)((arm.patterns)).len) == INT64_C(1))) {
                        batt_m_ast_MatchPattern ep0 = _batt_slice_get_m_ast_MatchPattern((arm.patterns), INT64_C(0), __FILE__, __LINE__);
                        if ((batt_text_len((ep0.bind_name)) > INT64_C(0)) && (!(batt_text_eq((ep0.bind_name), BATT_TEXT("_"))))) {
                            int64_t vidx = batt_m_codegen_fn_find_variant_idx(arena, et, (ep0.item_name));
                            batt_m_checker_Type pt = (_batt_slice_get_m_checker_VariantInfo((et.variants), vidx, __FILE__, __LINE__).payload);
                            batt_m_strbuf_StrBuf_push_text(arena, b, arm_ind);
                            batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), pt), (ep0.bind_name));
                            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), mvar, BATT_TEXT(".data."), (ep0.item_name), BATT_TEXT(";") }, 5));
                            batt_m_codegen_Emitter_add_var(arena, self, (ep0.bind_name), pt);
                        }
                    }
                    int64_t si = INT64_C(0);
                    while (si < ((int64_t)(((arm.body)->stmts)).len)) {
                        batt_m_codegen_Emitter_emit_stmt(arena, self, b, _batt_slice_get_m_ast_Stmt(((arm.body)->stmts), si, __FILE__, __LINE__), arm_ind);
                        si = batt_add_i64(si, INT64_C(1));
                    }
                    batt_m_codegen_Emitter_pop_scope(arena, self);
                    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("break;") }, 2));
                    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
                    ai = batt_add_i64(ai, INT64_C(1));
                }
            } else {
                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("default: {") }, 2));
                batt_m_codegen_Emitter_emit_block_stmts(arena, self, b, ((s.else_block)->stmts), arm_ind);
                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("break;") }, 2));
                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            }
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            if ((((et.kind) == batt_m_checker_TypeKind_TaggedEnum) && (batt_text_len((pat.bind_name)) > INT64_C(0))) && (!(batt_text_eq((pat.bind_name), BATT_TEXT("_"))))) {
                int64_t vidx = batt_m_codegen_fn_find_variant_idx(arena, et, (pat.item_name));
                batt_m_checker_Type pt = (_batt_slice_get_m_checker_VariantInfo((et.variants), vidx, __FILE__, __LINE__).payload);
                batt_m_strbuf_StrBuf_push_text(arena, b, indent);
                batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), pt), (pat.bind_name));
                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), mvar, BATT_TEXT(".data."), (pat.item_name), BATT_TEXT(";") }, 5));
                batt_m_codegen_Emitter_add_var(arena, self, (pat.bind_name), pt);
            }
            break;
        }
        case batt_m_ast_Stmt_tag_If: {
            batt_m_ast_IfStmt s = _batt_m_78.data.If;
            batt_m_codegen_Emitter_emit_if_stmt(arena, self, b, s, indent, false);
            break;
        }
        case batt_m_ast_Stmt_tag_IfLet: {
            batt_m_ast_IfLetStmt s = _batt_m_78.data.IfLet;
            batt_m_codegen_Emitter_emit_if_let_stmt(arena, self, b, s, indent);
            break;
        }
        case batt_m_ast_Stmt_tag_While: {
            batt_m_ast_WhileStmt s = _batt_m_78.data.While;
            batt_m_codegen_EmittedExpr cond = batt_m_codegen_Emitter_emit_expr(arena, self, (s.cond));
            batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), ((s.pos).file), ((s.pos).line));
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("while ("), batt_m_codegen_fn_strip_outer_parens(arena, (cond.code)), BATT_TEXT(") {") }, 4));
            if ((self->loop_depth) == ((int64_t)((self->loop_arena_depths)).len)) {
                int64_t nc = batt_mul_i64(((int64_t)((self->loop_arena_depths)).len), INT64_C(2));
                batt_mut_slice_i64 next = _batt_new_slice_fill_i64(arena, INT64_C(0), nc, __FILE__, __LINE__);
                int64_t i = INT64_C(0);
                while (i < (self->loop_depth)) {
                    _batt_mut_slice_set_i64(next, i, _batt_mut_slice_get_i64((self->loop_arena_depths), i, __FILE__, __LINE__), __FILE__, __LINE__);
                    i = batt_add_i64(i, INT64_C(1));
                }
                self->loop_arena_depths = next;
            }
            _batt_mut_slice_set_i64(self->loop_arena_depths, (self->loop_depth), (self->arena_mark_cnt), __FILE__, __LINE__);
            self->loop_depth = batt_add_i64((self->loop_depth), INT64_C(1));
            batt_m_codegen_Emitter_emit_block_stmts(arena, self, b, ((s.body)->stmts), batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
            self->loop_depth = batt_sub_i64((self->loop_depth), INT64_C(1));
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_ast_Stmt_tag_Arena: {
            batt_m_ast_ArenaStmt s = _batt_m_78.data.Arena;
            batt_text mark_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_am_"), batt_i64_to_text(arena, (self->arena_seq)) }, 2);
            self->arena_seq = batt_add_i64((self->arena_seq), INT64_C(1));
            batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), ((s.pos).file), ((s.pos).line));
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
            batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("batt_arena_mark "), mark_name, BATT_TEXT(" = batt_arena_enter(arena);") }, 4));
            if ((self->arena_mark_cnt) == ((int64_t)((self->arena_marks)).len)) {
                int64_t nc = batt_mul_i64(((int64_t)((self->arena_marks)).len), INT64_C(2));
                batt_mut_slice_text next = _batt_new_slice_fill_text(arena, BATT_TEXT(""), nc, __FILE__, __LINE__);
                int64_t i = INT64_C(0);
                while (i < (self->arena_mark_cnt)) {
                    _batt_mut_slice_set_text(next, i, _batt_mut_slice_get_text((self->arena_marks), i, __FILE__, __LINE__), __FILE__, __LINE__);
                    i = batt_add_i64(i, INT64_C(1));
                }
                self->arena_marks = next;
            }
            _batt_mut_slice_set_text(self->arena_marks, (self->arena_mark_cnt), mark_name, __FILE__, __LINE__);
            self->arena_mark_cnt = batt_add_i64((self->arena_mark_cnt), INT64_C(1));
            batt_m_codegen_Emitter_emit_block_stmts(arena, self, b, ((s.body)->stmts), inner);
            self->arena_mark_cnt = batt_sub_i64((self->arena_mark_cnt), INT64_C(1));
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("batt_arena_leave(arena, "), mark_name, BATT_TEXT(");") }, 4));
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_ast_Stmt_tag_Break: {
            batt_m_diag_Pos pos = _batt_m_78.data.Break;
            batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), (pos.file), (pos.line));
            int64_t base_d = _batt_mut_slice_get_i64((self->loop_arena_depths), batt_sub_i64((self->loop_depth), INT64_C(1)), __FILE__, __LINE__);
            batt_m_codegen_Emitter_emit_unwind_arenas(arena, self, b, base_d, indent);
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("break;") }, 2));
            break;
        }
        case batt_m_ast_Stmt_tag_Continue: {
            batt_m_diag_Pos pos = _batt_m_78.data.Continue;
            batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), (pos.file), (pos.line));
            int64_t base_d = _batt_mut_slice_get_i64((self->loop_arena_depths), batt_sub_i64((self->loop_depth), INT64_C(1)), __FILE__, __LINE__);
            batt_m_codegen_Emitter_emit_unwind_arenas(arena, self, b, base_d, indent);
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("continue;") }, 2));
            break;
        }
        case batt_m_ast_Stmt_tag_Match: {
            batt_m_ast_MatchStmt s = _batt_m_78.data.Match;
            batt_m_codegen_EmittedExpr tr = batt_m_codegen_Emitter_emit_expr(arena, self, (s.target));
            int64_t enum_tid = batt_m_codegen_fn_underlying_tid(arena, ((self->prog).types), ((tr.typ).type_id));
            batt_m_checker_NamedType et = _batt_slice_get_m_checker_NamedType(((self->prog).types), enum_tid, __FILE__, __LINE__);
            batt_text mvar = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_m_"), batt_i64_to_text(arena, (self->match_seq)) }, 2);
            self->match_seq = batt_add_i64((self->match_seq), INT64_C(1));
            batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), ((s.pos).file), ((s.pos).line));
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
            batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
            batt_m_strbuf_StrBuf_push_text(arena, b, inner);
            batt_m_codegen_fn_push_param_decl(arena, b, (et.cname), mvar);
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), (tr.code), BATT_TEXT(";") }, 3));
            if ((et.kind) == batt_m_checker_TypeKind_IntEnum) {
                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("switch ("), mvar, BATT_TEXT(") {") }, 4));
            } else {
                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("switch ("), mvar, BATT_TEXT(".tag) {") }, 4));
            }
            int64_t ai = INT64_C(0);
            while (ai < ((int64_t)((s.arms)).len)) {
                batt_m_ast_MatchArm arm = _batt_slice_get_m_ast_MatchArm((s.arms), ai, __FILE__, __LINE__);
                if (arm.is_wildcard) {
                    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("default: {") }, 2));
                } else {
                    batt_text sep = BATT_TEXT("_tag_");
                    if ((et.kind) == batt_m_checker_TypeKind_IntEnum) {
                        sep = BATT_TEXT("_");
                    }
                    int64_t pi = INT64_C(0);
                    while (pi < ((int64_t)((arm.patterns)).len)) {
                        batt_m_ast_MatchPattern pat = _batt_slice_get_m_ast_MatchPattern((arm.patterns), pi, __FILE__, __LINE__);
                        if (pi == batt_sub_i64(((int64_t)((arm.patterns)).len), INT64_C(1))) {
                            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("case "), (et.cname), sep, (pat.item_name), BATT_TEXT(": {") }, 6));
                        } else {
                            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("case "), (et.cname), sep, (pat.item_name), BATT_TEXT(":") }, 6));
                        }
                        pi = batt_add_i64(pi, INT64_C(1));
                    }
                }
                batt_text body_ind = batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("    ") }, 2);
                batt_m_codegen_Emitter_push_scope(arena, self);
                if (((!((arm.is_wildcard))) && ((et.kind) == batt_m_checker_TypeKind_TaggedEnum)) && (((int64_t)((arm.patterns)).len) == INT64_C(1))) {
                    batt_m_ast_MatchPattern pat0 = _batt_slice_get_m_ast_MatchPattern((arm.patterns), INT64_C(0), __FILE__, __LINE__);
                    if ((batt_text_len((pat0.bind_name)) > INT64_C(0)) && (!(batt_text_eq((pat0.bind_name), BATT_TEXT("_"))))) {
                        int64_t vidx = batt_m_codegen_fn_find_variant_idx(arena, et, (pat0.item_name));
                        batt_m_checker_Type pt = (_batt_slice_get_m_checker_VariantInfo((et.variants), vidx, __FILE__, __LINE__).payload);
                        batt_m_strbuf_StrBuf_push_text(arena, b, body_ind);
                        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), pt), (pat0.bind_name));
                        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), mvar, BATT_TEXT(".data."), (pat0.item_name), BATT_TEXT(";") }, 5));
                        batt_m_codegen_Emitter_add_var(arena, self, (pat0.bind_name), pt);
                    }
                }
                int64_t si = INT64_C(0);
                while (si < ((int64_t)(((arm.body)->stmts)).len)) {
                    batt_m_codegen_Emitter_emit_stmt(arena, self, b, _batt_slice_get_m_ast_Stmt(((arm.body)->stmts), si, __FILE__, __LINE__), body_ind);
                    si = batt_add_i64(si, INT64_C(1));
                }
                batt_m_codegen_Emitter_pop_scope(arena, self);
                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ body_ind, BATT_TEXT("break;") }, 2));
                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
                ai = batt_add_i64(ai, INT64_C(1));
            }
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_ast_Stmt_tag_Call: {
            batt_m_ast_CallStmt s = _batt_m_78.data.Call;
            batt_m_codegen_EmittedExpr er = batt_m_codegen_Emitter_emit_expr(arena, self, (s.expr));
            batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), ((s.pos).file), ((s.pos).line));
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, (er.code), BATT_TEXT(";") }, 3));
            break;
        }
        case batt_m_ast_Stmt_tag_Return: {
            batt_m_ast_ReturnStmt s = _batt_m_78.data.Return;
            batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo(((self->prog).funcs), (self->cur_func_id), __FILE__, __LINE__);
            batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), ((s.pos).file), ((s.pos).line));
            {
                batt_m_ast_OptExpr _batt_m_82 = (s.value);
                switch (_batt_m_82.tag) {
                case batt_m_ast_OptExpr_tag_None: {
                    if (batt_m_codegen_fn_func_has_ensures(arena, (self->prog), fi)) {
                        batt_m_codegen_Emitter_emit_func_contracts(arena, self, b, fi, true, false, indent);
                    }
                    batt_m_codegen_Emitter_emit_unwind_arenas(arena, self, b, INT64_C(0), indent);
                    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("return;") }, 2));
                    break;
                }
                case batt_m_ast_OptExpr_tag_Some: {
                    const batt_m_ast_Expr *val_expr = _batt_m_82.data.Some;
                    batt_m_checker_Type ret_t = ((fi.sig).return_type);
                    batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, val_expr, ret_t);
                    bool needs_tmp = ((((self->arena_mark_cnt) > INT64_C(0)) || batt_m_codegen_fn_is_refined_type(arena, ((self->prog).types), ret_t)) || batt_m_codegen_fn_func_has_ensures(arena, (self->prog), fi));
                    if (needs_tmp) {
                        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
                        batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
                        batt_m_strbuf_StrBuf_push_text(arena, b, inner);
                        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), ret_t), BATT_TEXT("_batt_result"));
                        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 3));
                        batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, (s.pos), ret_t, BATT_TEXT("_batt_result"), inner);
                        if (batt_m_codegen_fn_func_has_ensures(arena, (self->prog), fi)) {
                            batt_m_codegen_Emitter_emit_func_contracts(arena, self, b, fi, true, false, inner);
                        }
                        batt_m_codegen_Emitter_emit_unwind_arenas(arena, self, b, INT64_C(0), inner);
                        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("return _batt_result;") }, 2));
                        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
                    } else {
                        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("return "), val_code, BATT_TEXT(";") }, 4));
                    }
                    break;
                }
                }
            }
            break;
        }
        }
    }
}

static void batt_fn_print_usage(batt_arena *arena, batt_Cli *cli) {
    (void)arena;
    batt_Cli_eprintln(arena, cli, BATT_TEXT("usage: batt <command> [options] <file.bt>"));
    batt_Cli_eprintln(arena, cli, BATT_TEXT(""));
    batt_Cli_eprintln(arena, cli, BATT_TEXT("commands:"));
    batt_Cli_eprintln(arena, cli, BATT_TEXT("  check    type-check and validate a batt program"));
    batt_Cli_eprintln(arena, cli, BATT_TEXT("  build    compile a batt program to an executable"));
    batt_Cli_eprintln(arena, cli, BATT_TEXT("  run      compile and run a batt program"));
    batt_Cli_eprintln(arena, cli, BATT_TEXT("  emit     emit generated C23 source to stdout"));
    batt_Cli_eprintln(arena, cli, BATT_TEXT("  version  print batt version"));
}

static int64_t batt_fn_inspect_toml(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text path) {
    (void)arena;
    batt_ReadResult _batt_m_83 = batt_Fs_read_file(arena, fs, path);
    switch (_batt_m_83.tag) {
    case batt_ReadResult_tag_Ok: break;
    case batt_ReadResult_tag_NotFound: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, path, INT64_C(0), INT64_C(0)), BATT_TEXT("file not found"))));
        return INT64_C(1);
        break;
    }
    case batt_ReadResult_tag_IoError: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, path, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read file"))));
        return INT64_C(1);
        break;
    }
    }
    batt_text content = _batt_m_83.data.Ok;
    batt_m_toml_ParseResult _batt_m_84 = batt_m_toml_parse(arena, path, content);
    switch (_batt_m_84.tag) {
    case batt_m_toml_ParseResult_tag_Ok: break;
    case batt_m_toml_ParseResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_84.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
        break;
    }
    }
    batt_m_toml_Document doc = _batt_m_84.data.Ok;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((doc.entries)).len)) {
        batt_m_toml_Entry e = _batt_slice_get_m_toml_Entry((doc.entries), i, __FILE__, __LINE__);
        batt_m_strbuf_StrBuf line = batt_m_strbuf_make(arena);
        if (batt_text_len((e.section)) > INT64_C(0)) {
            batt_m_strbuf_StrBuf_push_text(arena, &(line), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("["), (e.section), BATT_TEXT("] ") }, 3));
        }
        batt_m_strbuf_StrBuf_push_text(arena, &(line), batt_text_join(arena, (const batt_text[]){ (e.key), BATT_TEXT(" = ") }, 2));
        {
            batt_m_toml_Value _batt_m_85 = (e.value);
            switch (_batt_m_85.tag) {
            case batt_m_toml_Value_tag_Str: {
                batt_text s = _batt_m_85.data.Str;
                batt_m_strbuf_StrBuf_push_text(arena, &(line), s);
                break;
            }
            case batt_m_toml_Value_tag_StrList: {
                batt_slice_text items = _batt_m_85.data.StrList;
                batt_m_strbuf_StrBuf_push_byte(arena, &(line), ((uint8_t)91));
                int64_t j = INT64_C(0);
                while (j < ((int64_t)(items).len)) {
                    if (j > INT64_C(0)) {
                        batt_m_strbuf_StrBuf_push_text(arena, &(line), BATT_TEXT(", "));
                    }
                    batt_m_strbuf_StrBuf_push_text(arena, &(line), _batt_slice_get_text(items, j, __FILE__, __LINE__));
                    j = batt_add_i64(j, INT64_C(1));
                }
                batt_m_strbuf_StrBuf_push_byte(arena, &(line), ((uint8_t)93));
                break;
            }
            }
        }
        batt_Cli_println(arena, cli, batt_m_strbuf_StrBuf_to_text(arena, &(line)));
        i = batt_add_i64(i, INT64_C(1));
    }
    return INT64_C(0);
}

static int64_t batt_fn_inspect_parse(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text path) {
    (void)arena;
    batt_ReadResult _batt_m_86 = batt_Fs_read_file(arena, fs, path);
    switch (_batt_m_86.tag) {
    case batt_ReadResult_tag_Ok: break;
    case batt_ReadResult_tag_NotFound: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, path, INT64_C(0), INT64_C(0)), BATT_TEXT("file not found"))));
        return INT64_C(1);
        break;
    }
    case batt_ReadResult_tag_IoError: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, path, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read file"))));
        return INT64_C(1);
        break;
    }
    }
    batt_text content = _batt_m_86.data.Ok;
    if (batt_text_ends_with(path, BATT_TEXT(".bp"))) {
        batt_m_parser_ParsePlatformResult _batt_m_87 = batt_m_parser_parse_platform(arena, path, content);
        switch (_batt_m_87.tag) {
        case batt_m_parser_ParsePlatformResult_tag_Ok: break;
        case batt_m_parser_ParsePlatformResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_87.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            return INT64_C(1);
            break;
        }
        }
        batt_m_ast_PlatformFile pf = _batt_m_87.data.Ok;
        batt_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("platform "), path, BATT_TEXT(": "), batt_i64_to_text(arena, ((int64_t)((pf.decls)).len)), BATT_TEXT(" decls") }, 5));
        return INT64_C(0);
    }
    if (batt_text_ends_with(path, BATT_TEXT(".bh"))) {
        batt_m_parser_ParseHeaderResult _batt_m_88 = batt_m_parser_parse_header(arena, path, content);
        switch (_batt_m_88.tag) {
        case batt_m_parser_ParseHeaderResult_tag_Ok: break;
        case batt_m_parser_ParseHeaderResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_88.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            return INT64_C(1);
            break;
        }
        }
        batt_m_ast_HeaderFile hf = _batt_m_88.data.Ok;
        batt_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("header "), path, BATT_TEXT(": "), batt_i64_to_text(arena, ((int64_t)((hf.structs)).len)), BATT_TEXT(" structs, "), batt_i64_to_text(arena, ((int64_t)((hf.enums)).len)), BATT_TEXT(" enums, "), batt_i64_to_text(arena, ((int64_t)((hf.func_sigs)).len)), BATT_TEXT(" fns") }, 9));
        return INT64_C(0);
    }
    batt_m_parser_ParseSourceResult _batt_m_89 = batt_m_parser_parse_source(arena, path, content);
    switch (_batt_m_89.tag) {
    case batt_m_parser_ParseSourceResult_tag_Ok: break;
    case batt_m_parser_ParseSourceResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_89.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
        break;
    }
    }
    batt_m_ast_SourceFile sf = _batt_m_89.data.Ok;
    batt_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("source "), path, BATT_TEXT(": "), batt_i64_to_text(arena, ((int64_t)((sf.structs)).len)), BATT_TEXT(" structs, "), batt_i64_to_text(arena, ((int64_t)((sf.enums)).len)), BATT_TEXT(" enums, "), batt_i64_to_text(arena, ((int64_t)((sf.funcs)).len)), BATT_TEXT(" fns") }, 9));
    return INT64_C(0);
}

static int64_t batt_fn_inspect_load(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Env *env, batt_text main_path, batt_slice_text plat_paths) {
    (void)arena;
    batt_ReadResult _batt_m_90 = batt_Fs_read_file(arena, fs, main_path);
    switch (_batt_m_90.tag) {
    case batt_ReadResult_tag_Ok: break;
    case batt_ReadResult_tag_NotFound: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, main_path, INT64_C(0), INT64_C(0)), BATT_TEXT("file not found"))));
        return INT64_C(1);
        break;
    }
    case batt_ReadResult_tag_IoError: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, main_path, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read file"))));
        return INT64_C(1);
        break;
    }
    }
    batt_text content = _batt_m_90.data.Ok;
    batt_m_parser_ParseSourceResult _batt_m_91 = batt_m_parser_parse_source(arena, main_path, content);
    switch (_batt_m_91.tag) {
    case batt_m_parser_ParseSourceResult_tag_Ok: break;
    case batt_m_parser_ParseSourceResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_91.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
        break;
    }
    }
    batt_m_ast_SourceFile sf = _batt_m_91.data.Ok;
    if (batt_text_len((sf.platform_name)) == INT64_C(0)) {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, main_path, INT64_C(1), INT64_C(1)), BATT_TEXT("missing 'platform' declaration"))));
        return INT64_C(1);
    }
    batt_m_manifest_ResolveResult _batt_m_92 = batt_m_manifest_resolve(arena, fs, env, (sf.platform_name), plat_paths);
    switch (_batt_m_92.tag) {
    case batt_m_manifest_ResolveResult_tag_Ok: break;
    case batt_m_manifest_ResolveResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_92.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
        break;
    }
    }
    batt_m_manifest_Manifest m = _batt_m_92.data.Ok;
    batt_text bp_p = batt_m_manifest_bp_path(arena, m);
    batt_ReadResult _batt_m_93 = batt_Fs_read_file(arena, fs, bp_p);
    switch (_batt_m_93.tag) {
    case batt_ReadResult_tag_Ok: break;
    case batt_ReadResult_tag_NotFound: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, bp_p, INT64_C(0), INT64_C(0)), BATT_TEXT("platform .bp file not found"))));
        return INT64_C(1);
        break;
    }
    case batt_ReadResult_tag_IoError: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, bp_p, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read platform .bp file"))));
        return INT64_C(1);
        break;
    }
    }
    batt_text bp_src = _batt_m_93.data.Ok;
    batt_m_parser_ParsePlatformResult _batt_m_94 = batt_m_parser_parse_platform(arena, bp_p, bp_src);
    switch (_batt_m_94.tag) {
    case batt_m_parser_ParsePlatformResult_tag_Ok: break;
    case batt_m_parser_ParsePlatformResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_94.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
        break;
    }
    }
    batt_m_loader_LoadResult _batt_m_95 = batt_m_loader_load(arena, fs, sf, batt_m_strbuf_path_dir(arena, main_path), batt_m_manifest_modules_dir(arena, m));
    switch (_batt_m_95.tag) {
    case batt_m_loader_LoadResult_tag_Ok: break;
    case batt_m_loader_LoadResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_95.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
        break;
    }
    }
    batt_slice_m_loader_Module mods = _batt_m_95.data.Ok;
    batt_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("platform "), (m.name), BATT_TEXT(" ("), (m.version), BATT_TEXT("): "), batt_i64_to_text(arena, ((int64_t)(mods).len)), BATT_TEXT(" modules") }, 7));
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(mods).len)) {
        batt_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("  "), (_batt_slice_get_m_loader_Module(mods, i, __FILE__, __LINE__).name), BATT_TEXT(" ("), batt_i64_to_text(arena, ((int64_t)((_batt_slice_get_m_loader_Module(mods, i, __FILE__, __LINE__).files)).len)), BATT_TEXT(" files)") }, 5));
        i = batt_add_i64(i, INT64_C(1));
    }
    return INT64_C(0);
}

static int64_t batt_fn_run_check(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Env *env, batt_text main_path, batt_slice_text plat_paths) {
    (void)arena;
    {
        batt_arena_mark _batt_am_0 = batt_arena_enter(arena);
        batt_ReadResult _batt_m_96 = batt_Fs_read_file(arena, fs, main_path);
        switch (_batt_m_96.tag) {
        case batt_ReadResult_tag_Ok: break;
        case batt_ReadResult_tag_NotFound: {
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, main_path, INT64_C(0), INT64_C(0)), BATT_TEXT("file not found"))));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_0);
                return _batt_result;
            }
            break;
        }
        case batt_ReadResult_tag_IoError: {
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, main_path, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read file"))));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_0);
                return _batt_result;
            }
            break;
        }
        }
        batt_text content = _batt_m_96.data.Ok;
        batt_m_parser_ParseSourceResult _batt_m_97 = batt_m_parser_parse_source(arena, main_path, content);
        switch (_batt_m_97.tag) {
        case batt_m_parser_ParseSourceResult_tag_Ok: break;
        case batt_m_parser_ParseSourceResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_97.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_0);
                return _batt_result;
            }
            break;
        }
        }
        batt_m_ast_SourceFile sf = _batt_m_97.data.Ok;
        if (batt_text_len((sf.platform_name)) == INT64_C(0)) {
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, main_path, INT64_C(1), INT64_C(1)), BATT_TEXT("missing 'platform' declaration"))));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_0);
                return _batt_result;
            }
        }
        batt_m_manifest_ResolveResult _batt_m_98 = batt_m_manifest_resolve(arena, fs, env, (sf.platform_name), plat_paths);
        switch (_batt_m_98.tag) {
        case batt_m_manifest_ResolveResult_tag_Ok: break;
        case batt_m_manifest_ResolveResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_98.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_0);
                return _batt_result;
            }
            break;
        }
        }
        batt_m_manifest_Manifest m = _batt_m_98.data.Ok;
        batt_text bp_p = batt_m_manifest_bp_path(arena, m);
        batt_ReadResult _batt_m_99 = batt_Fs_read_file(arena, fs, bp_p);
        switch (_batt_m_99.tag) {
        case batt_ReadResult_tag_Ok: break;
        case batt_ReadResult_tag_NotFound: {
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, bp_p, INT64_C(0), INT64_C(0)), BATT_TEXT("platform .bp file not found"))));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_0);
                return _batt_result;
            }
            break;
        }
        case batt_ReadResult_tag_IoError: {
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, bp_p, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read platform .bp file"))));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_0);
                return _batt_result;
            }
            break;
        }
        }
        batt_text bp_src = _batt_m_99.data.Ok;
        batt_m_parser_ParsePlatformResult _batt_m_100 = batt_m_parser_parse_platform(arena, bp_p, bp_src);
        switch (_batt_m_100.tag) {
        case batt_m_parser_ParsePlatformResult_tag_Ok: break;
        case batt_m_parser_ParsePlatformResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_100.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_0);
                return _batt_result;
            }
            break;
        }
        }
        batt_m_ast_PlatformFile pf = _batt_m_100.data.Ok;
        batt_m_loader_LoadResult _batt_m_101 = batt_m_loader_load(arena, fs, sf, batt_m_strbuf_path_dir(arena, main_path), batt_m_manifest_modules_dir(arena, m));
        switch (_batt_m_101.tag) {
        case batt_m_loader_LoadResult_tag_Ok: break;
        case batt_m_loader_LoadResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_101.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_0);
                return _batt_result;
            }
            break;
        }
        }
        batt_slice_m_loader_Module mods = _batt_m_101.data.Ok;
        batt_m_checker_CheckResult _batt_m_102 = batt_m_checker_check_program(arena, pf, mods, sf);
        switch (_batt_m_102.tag) {
        case batt_m_checker_CheckResult_tag_Ok: break;
        case batt_m_checker_CheckResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_102.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_0);
                return _batt_result;
            }
            break;
        }
        }
        {
            int64_t _batt_result = INT64_C(0);
            batt_arena_leave(arena, _batt_am_0);
            return _batt_result;
        }
        batt_arena_leave(arena, _batt_am_0);
    }
    return INT64_C(0);
}

static int64_t batt_fn_run_emit_bp(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text bp_path) {
    (void)arena;
    {
        batt_arena_mark _batt_am_1 = batt_arena_enter(arena);
        batt_ReadResult _batt_m_103 = batt_Fs_read_file(arena, fs, bp_path);
        switch (_batt_m_103.tag) {
        case batt_ReadResult_tag_Ok: break;
        case batt_ReadResult_tag_NotFound: {
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, bp_path, INT64_C(0), INT64_C(0)), BATT_TEXT("file not found"))));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_1);
                return _batt_result;
            }
            break;
        }
        case batt_ReadResult_tag_IoError: {
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, bp_path, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read file"))));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_1);
                return _batt_result;
            }
            break;
        }
        }
        batt_text src = _batt_m_103.data.Ok;
        batt_m_parser_ParsePlatformResult _batt_m_104 = batt_m_parser_parse_platform(arena, bp_path, src);
        switch (_batt_m_104.tag) {
        case batt_m_parser_ParsePlatformResult_tag_Ok: break;
        case batt_m_parser_ParsePlatformResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_104.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_1);
                return _batt_result;
            }
            break;
        }
        }
        batt_m_ast_PlatformFile pf = _batt_m_104.data.Ok;
        batt_Cli_print(arena, cli, batt_m_codegen_emit_header(arena, pf, false));
        {
            int64_t _batt_result = INT64_C(0);
            batt_arena_leave(arena, _batt_am_1);
            return _batt_result;
        }
        batt_arena_leave(arena, _batt_am_1);
    }
    return INT64_C(1);
}

static int64_t batt_fn_emit_loaded_source(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_m_ast_SourceFile sf, batt_text main_path, batt_m_manifest_Manifest m) {
    (void)arena;
    batt_text bp_p = batt_m_manifest_bp_path(arena, m);
    batt_ReadResult _batt_m_105 = batt_Fs_read_file(arena, fs, bp_p);
    switch (_batt_m_105.tag) {
    case batt_ReadResult_tag_Ok: break;
    case batt_ReadResult_tag_NotFound: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, bp_p, INT64_C(0), INT64_C(0)), BATT_TEXT("platform .bp file not found"))));
        return INT64_C(1);
        break;
    }
    case batt_ReadResult_tag_IoError: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, bp_p, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read platform .bp file"))));
        return INT64_C(1);
        break;
    }
    }
    batt_text bp_src = _batt_m_105.data.Ok;
    batt_m_parser_ParsePlatformResult _batt_m_106 = batt_m_parser_parse_platform(arena, bp_p, bp_src);
    switch (_batt_m_106.tag) {
    case batt_m_parser_ParsePlatformResult_tag_Ok: break;
    case batt_m_parser_ParsePlatformResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_106.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
        break;
    }
    }
    batt_m_ast_PlatformFile pf = _batt_m_106.data.Ok;
    batt_m_loader_LoadResult _batt_m_107 = batt_m_loader_load(arena, fs, sf, batt_m_strbuf_path_dir(arena, main_path), batt_m_manifest_modules_dir(arena, m));
    switch (_batt_m_107.tag) {
    case batt_m_loader_LoadResult_tag_Ok: break;
    case batt_m_loader_LoadResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_107.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
        break;
    }
    }
    batt_slice_m_loader_Module mods = _batt_m_107.data.Ok;
    batt_m_checker_CheckResult _batt_m_108 = batt_m_checker_check_program(arena, pf, mods, sf);
    switch (_batt_m_108.tag) {
    case batt_m_checker_CheckResult_tag_Ok: break;
    case batt_m_checker_CheckResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_108.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
        break;
    }
    }
    batt_m_checker_CheckedProgram prog = _batt_m_108.data.Ok;
    batt_text hdr_name = batt_text_join(arena, (const batt_text[]){ (m.name), BATT_TEXT(".h") }, 2);
    batt_Cli_print(arena, cli, batt_m_codegen_emit_source(arena, prog, hdr_name, false));
    return INT64_C(0);
}

static int64_t batt_fn_run_emit(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Env *env, batt_text target, batt_slice_text plat_paths) {
    (void)arena;
    if (batt_text_ends_with(target, BATT_TEXT(".bp"))) {
        return batt_fn_run_emit_bp(arena, cli, fs, target);
    }
    {
        batt_arena_mark _batt_am_2 = batt_arena_enter(arena);
        batt_ReadResult _batt_m_109 = batt_Fs_read_file(arena, fs, target);
        switch (_batt_m_109.tag) {
        case batt_ReadResult_tag_Ok: break;
        case batt_ReadResult_tag_NotFound: {
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, target, INT64_C(0), INT64_C(0)), BATT_TEXT("file not found"))));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_2);
                return _batt_result;
            }
            break;
        }
        case batt_ReadResult_tag_IoError: {
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, target, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read file"))));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_2);
                return _batt_result;
            }
            break;
        }
        }
        batt_text content = _batt_m_109.data.Ok;
        batt_m_parser_ParseSourceResult _batt_m_110 = batt_m_parser_parse_source(arena, target, content);
        switch (_batt_m_110.tag) {
        case batt_m_parser_ParseSourceResult_tag_Ok: break;
        case batt_m_parser_ParseSourceResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_110.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_2);
                return _batt_result;
            }
            break;
        }
        }
        batt_m_ast_SourceFile sf = _batt_m_110.data.Ok;
        if (batt_text_len((sf.platform_name)) == INT64_C(0)) {
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, target, INT64_C(1), INT64_C(1)), BATT_TEXT("missing 'platform' declaration"))));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_2);
                return _batt_result;
            }
        }
        batt_m_manifest_ResolveResult _batt_m_111 = batt_m_manifest_resolve(arena, fs, env, (sf.platform_name), plat_paths);
        switch (_batt_m_111.tag) {
        case batt_m_manifest_ResolveResult_tag_Ok: break;
        case batt_m_manifest_ResolveResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_111.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_2);
                return _batt_result;
            }
            break;
        }
        }
        batt_m_manifest_Manifest m = _batt_m_111.data.Ok;
        {
            int64_t _batt_result = batt_fn_emit_loaded_source(arena, cli, fs, sf, target, m);
            batt_arena_leave(arena, _batt_am_2);
            return _batt_result;
        }
        batt_arena_leave(arena, _batt_am_2);
    }
    return INT64_C(1);
}

static batt_mut_slice_text batt_fn_append_text_item(batt_arena *arena, batt_mut_slice_text arr, int64_t cnt, batt_text val) {
    (void)arena;
    batt_mut_slice_text cur = arr;
    if (cnt == ((int64_t)(cur).len)) {
        int64_t nc = batt_mul_i64(((int64_t)(cur).len), INT64_C(2));
        batt_mut_slice_text next = _batt_new_slice_fill_text(arena, BATT_TEXT(""), nc, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < cnt) {
            _batt_mut_slice_set_text(next, i, _batt_mut_slice_get_text(cur, i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        cur = next;
    }
    _batt_mut_slice_set_text(cur, cnt, val, __FILE__, __LINE__);
    return cur;
}

static batt_BuildOpts batt_fn_parse_build_opts(batt_arena *arena, batt_Cli *cli, int64_t start_idx, int64_t argc, bool allow_output) {
    (void)arena;
    batt_mut_slice_text ppaths = _batt_new_slice_fill_text(arena, BATT_TEXT(""), INT64_C(4), __FILE__, __LINE__);
    int64_t pcnt = INT64_C(0);
    batt_mut_slice_text rargs = _batt_new_slice_fill_text(arena, BATT_TEXT(""), INT64_C(8), __FILE__, __LINE__);
    int64_t rcnt = INT64_C(0);
    batt_text target = BATT_TEXT("");
    batt_text output = BATT_TEXT("");
    bool no_contracts = false;
    bool unchecked = false;
    int64_t i = start_idx;
    while (i < argc) {
        batt_text a = _batt_call_Cli_arg(arena, cli, i, __FILE__, __LINE__);
        if (batt_text_eq(a, BATT_TEXT("--"))) {
            int64_t j = batt_add_i64(i, INT64_C(1));
            while (j < argc) {
                rargs = batt_fn_append_text_item(arena, rargs, rcnt, _batt_call_Cli_arg(arena, cli, j, __FILE__, __LINE__));
                rcnt = batt_add_i64(rcnt, INT64_C(1));
                j = batt_add_i64(j, INT64_C(1));
            }
            break;
        }
        if (batt_text_eq(a, BATT_TEXT("-P")) && (batt_add_i64(i, INT64_C(1)) < argc)) {
            ppaths = batt_fn_append_text_item(arena, ppaths, pcnt, _batt_call_Cli_arg(arena, cli, batt_add_i64(i, INT64_C(1)), __FILE__, __LINE__));
            pcnt = batt_add_i64(pcnt, INT64_C(1));
            i = batt_add_i64(i, INT64_C(2));
        } else if ((allow_output && batt_text_eq(a, BATT_TEXT("-o"))) && (batt_add_i64(i, INT64_C(1)) < argc)) {
            output = _batt_call_Cli_arg(arena, cli, batt_add_i64(i, INT64_C(1)), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(2));
        } else if (batt_text_eq(a, BATT_TEXT("--no-contracts"))) {
            no_contracts = true;
            i = batt_add_i64(i, INT64_C(1));
        } else if (batt_text_eq(a, BATT_TEXT("--unchecked"))) {
            unchecked = true;
            i = batt_add_i64(i, INT64_C(1));
        } else if (batt_text_len(target) == INT64_C(0)) {
            target = a;
            i = batt_add_i64(i, INT64_C(1));
        } else {
            rargs = batt_fn_append_text_item(arena, rargs, rcnt, a);
            rcnt = batt_add_i64(rcnt, INT64_C(1));
            i = batt_add_i64(i, INT64_C(1));
        }
    }
    return ((batt_BuildOpts){ .target = target, .output = output, .plat_paths = _batt_as_ro_slice_text(_batt_mut_slice_sub_text(ppaths, INT64_C(0), true, pcnt, __FILE__, __LINE__)), .no_contracts = no_contracts, .unchecked = unchecked, .run_args = _batt_as_ro_slice_text(_batt_mut_slice_sub_text(rargs, INT64_C(0), true, rcnt, __FILE__, __LINE__)) });
}

static batt_HashState batt_fn_make_hash(batt_arena *arena) {
    (void)arena;
    return ((batt_HashState){ .h1 = INT64_C(5381), .h2 = INT64_C(7919), .total_len = INT64_C(0) });
}

static void batt_HashState_update_text(batt_arena *arena, batt_HashState *self, batt_text s) {
    (void)arena;
    (void)self;
    int64_t n = batt_text_len(s);
    int64_t a = (self->h1);
    int64_t b = (self->h2);
    int64_t i = INT64_C(0);
    while (i < n) {
        int64_t v = batt_u8_to_i64(batt_text_byte(s, i));
        a = batt_mod_i64((batt_add_i64(batt_mul_i64(a, INT64_C(131)), v)), INT64_C(2147483647));
        b = batt_mod_i64((batt_add_i64(batt_mul_i64(b, INT64_C(137)), v)), INT64_C(2147483629));
        i = batt_add_i64(i, INT64_C(1));
    }
    a = batt_mod_i64((batt_add_i64(batt_mul_i64(a, INT64_C(131)), INT64_C(257))), INT64_C(2147483647));
    b = batt_mod_i64((batt_add_i64(batt_mul_i64(b, INT64_C(137)), INT64_C(263))), INT64_C(2147483629));
    self->h1 = a;
    self->h2 = b;
    self->total_len = batt_add_i64((self->total_len), n);
}

static batt_text batt_HashState_to_key(batt_arena *arena, const batt_HashState *self) {
    (void)arena;
    (void)self;
    batt_m_strbuf_StrBuf b = _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(40), __FILE__, __LINE__);
    batt_m_strbuf_StrBuf_push_i64(arena, &(b), (self->h1));
    batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)95));
    batt_m_strbuf_StrBuf_push_i64(arena, &(b), (self->h2));
    batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)95));
    batt_m_strbuf_StrBuf_push_i64(arena, &(b), (self->total_len));
    return batt_m_strbuf_StrBuf_to_text(arena, &(b));
}

static batt_text batt_fn_resolve_cache_dir(batt_arena *arena, batt_Fs *fs, batt_Env *env) {
    (void)arena;
    batt_text dir = BATT_TEXT("");
    {
        batt_EnvResult _batt_m_112 = batt_Env_get(arena, env, BATT_TEXT("BATT_CACHE_DIR"));
        switch (_batt_m_112.tag) {
        case batt_EnvResult_tag_Found: {
            batt_text v = _batt_m_112.data.Found;
            if (batt_text_len(v) > INT64_C(0)) {
                dir = v;
            }
            break;
        }
        case batt_EnvResult_tag_NotFound: {
            break;
        }
        }
    }
    if (batt_text_len(dir) == INT64_C(0)) {
        batt_text tmp = BATT_TEXT("/tmp");
        {
            batt_EnvResult _batt_m_113 = batt_Env_get(arena, env, BATT_TEXT("TMPDIR"));
            switch (_batt_m_113.tag) {
            case batt_EnvResult_tag_Found: {
                batt_text v = _batt_m_113.data.Found;
                if (batt_text_len(v) > INT64_C(0)) {
                    tmp = v;
                }
                break;
            }
            case batt_EnvResult_tag_NotFound: {
                break;
            }
            }
        }
        dir = batt_m_strbuf_path_join(arena, tmp, BATT_TEXT("batt_cache"));
    }
    batt_Fs_mkdir_all(arena, fs, dir);
    return dir;
}

static batt_text batt_fn_compile_unit_cached(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_text cache_dir, batt_text tmp_dir, batt_text unit_name, batt_text c_code, batt_text existing_c_path, batt_HashState base_hash, batt_BuildOpts opts, batt_slice_text cflags) {
    (void)arena;
    batt_HashState h = base_hash;
    batt_HashState_update_text(arena, &(h), c_code);
    batt_text obj_path = batt_m_strbuf_path_join(arena, cache_dir, batt_text_join(arena, (const batt_text[]){ batt_HashState_to_key(arena, &(h)), BATT_TEXT(".o") }, 2));
    {
        batt_PathKind _batt_m_114 = batt_Fs_stat(arena, fs, obj_path);
        switch (_batt_m_114) {
        case batt_PathKind_File: {
            return obj_path;
            break;
        }
        case batt_PathKind_Missing:
        case batt_PathKind_Dir:
        case batt_PathKind_Other: {
            break;
        }
        }
    }
    batt_text c_path = existing_c_path;
    if (batt_text_len(c_path) == INT64_C(0)) {
        c_path = batt_m_strbuf_path_join(arena, tmp_dir, batt_text_join(arena, (const batt_text[]){ unit_name, BATT_TEXT(".c") }, 2));
        {
            batt_IoStatus _batt_m_115 = batt_Fs_write_file(arena, fs, c_path, c_code);
            switch (_batt_m_115) {
            case batt_IoStatus_Ok: {
                break;
            }
            case batt_IoStatus_Err: {
                batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated C unit"));
                return BATT_TEXT("");
                break;
            }
            }
        }
    }
    batt_mut_slice_text argv = _batt_new_slice_fill_text(arena, BATT_TEXT(""), INT64_C(16), __FILE__, __LINE__);
    int64_t ac = INT64_C(0);
    argv = batt_fn_append_text_item(arena, argv, ac, BATT_TEXT("clang"));
    ac = batt_add_i64(ac, INT64_C(1));
    argv = batt_fn_append_text_item(arena, argv, ac, BATT_TEXT("-std=c23"));
    ac = batt_add_i64(ac, INT64_C(1));
    argv = batt_fn_append_text_item(arena, argv, ac, BATT_TEXT("-c"));
    ac = batt_add_i64(ac, INT64_C(1));
    argv = batt_fn_append_text_item(arena, argv, ac, BATT_TEXT("-I"));
    ac = batt_add_i64(ac, INT64_C(1));
    argv = batt_fn_append_text_item(arena, argv, ac, tmp_dir);
    ac = batt_add_i64(ac, INT64_C(1));
    if (opts.no_contracts) {
        argv = batt_fn_append_text_item(arena, argv, ac, BATT_TEXT("-DBATT_NO_CONTRACTS"));
        ac = batt_add_i64(ac, INT64_C(1));
    }
    if (opts.unchecked) {
        argv = batt_fn_append_text_item(arena, argv, ac, BATT_TEXT("-DBATT_UNCHECKED"));
        ac = batt_add_i64(ac, INT64_C(1));
    }
    int64_t ci = INT64_C(0);
    while (ci < ((int64_t)(cflags).len)) {
        argv = batt_fn_append_text_item(arena, argv, ac, _batt_slice_get_text(cflags, ci, __FILE__, __LINE__));
        ac = batt_add_i64(ac, INT64_C(1));
        ci = batt_add_i64(ci, INT64_C(1));
    }
    argv = batt_fn_append_text_item(arena, argv, ac, c_path);
    ac = batt_add_i64(ac, INT64_C(1));
    argv = batt_fn_append_text_item(arena, argv, ac, BATT_TEXT("-o"));
    ac = batt_add_i64(ac, INT64_C(1));
    argv = batt_fn_append_text_item(arena, argv, ac, obj_path);
    ac = batt_add_i64(ac, INT64_C(1));
    batt_ProcOutput res = _batt_call_Proc_exec(arena, proc, _batt_as_ro_slice_text(_batt_mut_slice_sub_text(argv, INT64_C(0), true, ac, __FILE__, __LINE__)), __FILE__, __LINE__);
    if ((res.exit_code) != INT64_C(0)) {
        if (batt_text_len((res.err)) > INT64_C(0)) {
            batt_Cli_eprint(arena, cli, (res.err));
        } else {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("error: clang compilation failed"));
        }
        return BATT_TEXT("");
    }
    return obj_path;
}

static int64_t batt_fn_compile_to_binary(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_Env *env, batt_BuildOpts opts, batt_text out_path, batt_text tmp_dir) {
    (void)arena;
    batt_ReadResult _batt_m_116 = batt_Fs_read_file(arena, fs, (opts.target));
    switch (_batt_m_116.tag) {
    case batt_ReadResult_tag_Ok: break;
    case batt_ReadResult_tag_NotFound: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, (opts.target), INT64_C(0), INT64_C(0)), BATT_TEXT("file not found"))));
        return INT64_C(1);
        break;
    }
    case batt_ReadResult_tag_IoError: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, (opts.target), INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read file"))));
        return INT64_C(1);
        break;
    }
    }
    batt_text src_content = _batt_m_116.data.Ok;
    batt_m_parser_ParseSourceResult _batt_m_117 = batt_m_parser_parse_source(arena, (opts.target), src_content);
    switch (_batt_m_117.tag) {
    case batt_m_parser_ParseSourceResult_tag_Ok: break;
    case batt_m_parser_ParseSourceResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_117.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
        break;
    }
    }
    batt_m_ast_SourceFile sf = _batt_m_117.data.Ok;
    if (batt_text_len((sf.platform_name)) == INT64_C(0)) {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, (opts.target), INT64_C(1), INT64_C(1)), BATT_TEXT("missing 'platform' declaration"))));
        return INT64_C(1);
    }
    batt_m_manifest_ResolveResult _batt_m_118 = batt_m_manifest_resolve(arena, fs, env, (sf.platform_name), (opts.plat_paths));
    switch (_batt_m_118.tag) {
    case batt_m_manifest_ResolveResult_tag_Ok: break;
    case batt_m_manifest_ResolveResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_118.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
        break;
    }
    }
    batt_m_manifest_Manifest m = _batt_m_118.data.Ok;
    batt_text bp_p = batt_m_manifest_bp_path(arena, m);
    batt_ReadResult _batt_m_119 = batt_Fs_read_file(arena, fs, bp_p);
    switch (_batt_m_119.tag) {
    case batt_ReadResult_tag_Ok: break;
    case batt_ReadResult_tag_NotFound: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, bp_p, INT64_C(0), INT64_C(0)), BATT_TEXT("platform .bp file not found"))));
        return INT64_C(1);
        break;
    }
    case batt_ReadResult_tag_IoError: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, bp_p, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read platform .bp file"))));
        return INT64_C(1);
        break;
    }
    }
    batt_text bp_src = _batt_m_119.data.Ok;
    batt_m_parser_ParsePlatformResult _batt_m_120 = batt_m_parser_parse_platform(arena, bp_p, bp_src);
    switch (_batt_m_120.tag) {
    case batt_m_parser_ParsePlatformResult_tag_Ok: break;
    case batt_m_parser_ParsePlatformResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_120.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
        break;
    }
    }
    batt_m_ast_PlatformFile pf = _batt_m_120.data.Ok;
    batt_m_loader_LoadResult _batt_m_121 = batt_m_loader_load(arena, fs, sf, batt_m_strbuf_path_dir(arena, (opts.target)), batt_m_manifest_modules_dir(arena, m));
    switch (_batt_m_121.tag) {
    case batt_m_loader_LoadResult_tag_Ok: break;
    case batt_m_loader_LoadResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_121.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
        break;
    }
    }
    batt_slice_m_loader_Module mods = _batt_m_121.data.Ok;
    batt_m_checker_CheckResult _batt_m_122 = batt_m_checker_check_program(arena, pf, mods, sf);
    switch (_batt_m_122.tag) {
    case batt_m_checker_CheckResult_tag_Ok: break;
    case batt_m_checker_CheckResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_122.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
        break;
    }
    }
    batt_m_checker_CheckedProgram prog = _batt_m_122.data.Ok;
    batt_text hdr_name = batt_text_join(arena, (const batt_text[]){ (m.name), BATT_TEXT(".h") }, 2);
    batt_text common_name = BATT_TEXT("_batt_common.h");
    batt_text hdr_path = batt_m_strbuf_path_join(arena, tmp_dir, hdr_name);
    batt_text common_path = batt_m_strbuf_path_join(arena, tmp_dir, common_name);
    batt_text hdr_code = batt_m_codegen_emit_header(arena, pf, true);
    batt_text common_code = batt_m_codegen_emit_common_header(arena, prog, hdr_name, true);
    batt_IoStatus _batt_m_123 = batt_Fs_write_file(arena, fs, hdr_path, hdr_code);
    switch (_batt_m_123) {
    case batt_IoStatus_Ok: break;
    default: {
        batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated header"));
        return INT64_C(1);
        break;
    }
    }
    batt_IoStatus _batt_m_124 = batt_Fs_write_file(arena, fs, common_path, common_code);
    switch (_batt_m_124) {
    case batt_IoStatus_Ok: break;
    default: {
        batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write common header"));
        return INT64_C(1);
        break;
    }
    }
    batt_text osn = batt_Env_os_name(arena, env);
    batt_m_manifest_FlagsResult _batt_m_125 = batt_m_manifest_resolve_build_flags(arena, proc, m, osn);
    switch (_batt_m_125.tag) {
    case batt_m_manifest_FlagsResult_tag_Ok: break;
    case batt_m_manifest_FlagsResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_125.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
        break;
    }
    }
    batt_m_manifest_ResolvedFlags flags = _batt_m_125.data.Ok;
    batt_text cache_dir = batt_fn_resolve_cache_dir(arena, fs, env);
    batt_HashState hdr_hash = batt_fn_make_hash(arena);
    batt_HashState_update_text(arena, &(hdr_hash), BATT_TEXT("batt_obj_v1"));
    batt_HashState_update_text(arena, &(hdr_hash), osn);
    if (opts.no_contracts) {
        batt_HashState_update_text(arena, &(hdr_hash), BATT_TEXT("NC"));
    }
    if (opts.unchecked) {
        batt_HashState_update_text(arena, &(hdr_hash), BATT_TEXT("UC"));
    }
    int64_t cfi = INT64_C(0);
    while (cfi < ((int64_t)((flags.cflags)).len)) {
        batt_HashState_update_text(arena, &(hdr_hash), _batt_slice_get_text((flags.cflags), cfi, __FILE__, __LINE__));
        cfi = batt_add_i64(cfi, INT64_C(1));
    }
    batt_HashState_update_text(arena, &(hdr_hash), hdr_code);
    batt_HashState mod_base_hash = hdr_hash;
    batt_HashState_update_text(arena, &(mod_base_hash), common_code);
    batt_mut_slice_text objs = _batt_new_slice_fill_text(arena, BATT_TEXT(""), INT64_C(16), __FILE__, __LINE__);
    int64_t obj_cnt = INT64_C(0);
    int64_t mi = INT64_C(0);
    while (mi < ((int64_t)((prog.modules)).len)) {
        batt_text mod_c = batt_m_codegen_emit_module_source(arena, prog, common_name, mi, true);
        batt_text unit_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), (_batt_slice_get_m_checker_ModuleInfo((prog.modules), mi, __FILE__, __LINE__).name) }, 2);
        batt_text obj = batt_fn_compile_unit_cached(arena, cli, fs, proc, cache_dir, tmp_dir, unit_name, mod_c, BATT_TEXT(""), mod_base_hash, opts, (flags.cflags));
        if (batt_text_len(obj) == INT64_C(0)) {
            return INT64_C(1);
        }
        objs = batt_fn_append_text_item(arena, objs, obj_cnt, obj);
        obj_cnt = batt_add_i64(obj_cnt, INT64_C(1));
        mi = batt_add_i64(mi, INT64_C(1));
    }
    batt_text main_c = batt_m_codegen_emit_main_source(arena, prog, common_name, true);
    batt_text main_obj = batt_fn_compile_unit_cached(arena, cli, fs, proc, cache_dir, tmp_dir, BATT_TEXT("main"), main_c, BATT_TEXT(""), mod_base_hash, opts, (flags.cflags));
    if (batt_text_len(main_obj) == INT64_C(0)) {
        return INT64_C(1);
    }
    objs = batt_fn_append_text_item(arena, objs, obj_cnt, main_obj);
    obj_cnt = batt_add_i64(obj_cnt, INT64_C(1));
    batt_slice_text impls = batt_m_manifest_impl_paths(arena, m);
    int64_t ii = INT64_C(0);
    while (ii < ((int64_t)(impls).len)) {
        batt_text impl_p = _batt_slice_get_text(impls, ii, __FILE__, __LINE__);
        batt_ReadResult _batt_m_126 = batt_Fs_read_file(arena, fs, impl_p);
        switch (_batt_m_126.tag) {
        case batt_ReadResult_tag_Ok: break;
        case batt_ReadResult_tag_NotFound: {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("error: platform impl C file not found"));
            return INT64_C(1);
            break;
        }
        case batt_ReadResult_tag_IoError: {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to read platform impl C file"));
            return INT64_C(1);
            break;
        }
        }
        batt_text impl_src = _batt_m_126.data.Ok;
        batt_text impl_obj = batt_fn_compile_unit_cached(arena, cli, fs, proc, cache_dir, tmp_dir, BATT_TEXT("impl"), impl_src, impl_p, hdr_hash, opts, (flags.cflags));
        if (batt_text_len(impl_obj) == INT64_C(0)) {
            return INT64_C(1);
        }
        objs = batt_fn_append_text_item(arena, objs, obj_cnt, impl_obj);
        obj_cnt = batt_add_i64(obj_cnt, INT64_C(1));
        ii = batt_add_i64(ii, INT64_C(1));
    }
    batt_mut_slice_text argv = _batt_new_slice_fill_text(arena, BATT_TEXT(""), INT64_C(16), __FILE__, __LINE__);
    int64_t ac = INT64_C(0);
    argv = batt_fn_append_text_item(arena, argv, ac, BATT_TEXT("clang"));
    ac = batt_add_i64(ac, INT64_C(1));
    int64_t oi = INT64_C(0);
    while (oi < obj_cnt) {
        argv = batt_fn_append_text_item(arena, argv, ac, _batt_mut_slice_get_text(objs, oi, __FILE__, __LINE__));
        ac = batt_add_i64(ac, INT64_C(1));
        oi = batt_add_i64(oi, INT64_C(1));
    }
    int64_t li = INT64_C(0);
    while (li < ((int64_t)((flags.ldflags)).len)) {
        argv = batt_fn_append_text_item(arena, argv, ac, _batt_slice_get_text((flags.ldflags), li, __FILE__, __LINE__));
        ac = batt_add_i64(ac, INT64_C(1));
        li = batt_add_i64(li, INT64_C(1));
    }
    argv = batt_fn_append_text_item(arena, argv, ac, BATT_TEXT("-o"));
    ac = batt_add_i64(ac, INT64_C(1));
    argv = batt_fn_append_text_item(arena, argv, ac, out_path);
    ac = batt_add_i64(ac, INT64_C(1));
    batt_ProcOutput res = _batt_call_Proc_exec(arena, proc, _batt_as_ro_slice_text(_batt_mut_slice_sub_text(argv, INT64_C(0), true, ac, __FILE__, __LINE__)), __FILE__, __LINE__);
    if ((res.exit_code) != INT64_C(0)) {
        if (batt_text_len((res.err)) > INT64_C(0)) {
            batt_Cli_eprint(arena, cli, (res.err));
        } else {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("error: clang link failed"));
        }
        return INT64_C(1);
    }
    return INT64_C(0);
}

static int64_t batt_fn_run_build(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_Env *env, batt_BuildOpts opts) {
    (void)arena;
    batt_text out_path = (opts.output);
    if (batt_text_len(out_path) == INT64_C(0)) {
        out_path = batt_m_strbuf_path_trim_ext(arena, batt_m_strbuf_path_base(arena, (opts.target)));
    }
    {
        batt_arena_mark _batt_am_3 = batt_arena_enter(arena);
        batt_PathResult _batt_m_127 = batt_Fs_mkdir_temp(arena, fs, BATT_TEXT("batt_build_"));
        switch (_batt_m_127.tag) {
        case batt_PathResult_tag_Ok: break;
        default: {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to create temporary directory"));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_3);
                return _batt_result;
            }
            break;
        }
        }
        batt_text tmp_dir = _batt_m_127.data.Ok;
        int64_t code = batt_fn_compile_to_binary(arena, cli, fs, proc, env, opts, out_path, tmp_dir);
        batt_Fs_remove_all(arena, fs, tmp_dir);
        {
            int64_t _batt_result = code;
            batt_arena_leave(arena, _batt_am_3);
            return _batt_result;
        }
        batt_arena_leave(arena, _batt_am_3);
    }
    return INT64_C(1);
}

static int64_t batt_fn_run_exec(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_Env *env, batt_BuildOpts opts) {
    (void)arena;
    {
        batt_arena_mark _batt_am_4 = batt_arena_enter(arena);
        batt_PathResult _batt_m_128 = batt_Fs_mkdir_temp(arena, fs, BATT_TEXT("batt_run_"));
        switch (_batt_m_128.tag) {
        case batt_PathResult_tag_Ok: break;
        default: {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to create temporary directory"));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_4);
                return _batt_result;
            }
            break;
        }
        }
        batt_text tmp_dir = _batt_m_128.data.Ok;
        batt_text bin_path = batt_m_strbuf_path_join(arena, tmp_dir, BATT_TEXT("app"));
        int64_t code = batt_fn_compile_to_binary(arena, cli, fs, proc, env, opts, bin_path, tmp_dir);
        if (code != INT64_C(0)) {
            batt_Fs_remove_all(arena, fs, tmp_dir);
            {
                int64_t _batt_result = code;
                batt_arena_leave(arena, _batt_am_4);
                return _batt_result;
            }
        }
        batt_mut_slice_text argv = _batt_new_slice_fill_text(arena, BATT_TEXT(""), batt_add_i64(((int64_t)((opts.run_args)).len), INT64_C(1)), __FILE__, __LINE__);
        _batt_mut_slice_set_text(argv, INT64_C(0), bin_path, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < ((int64_t)((opts.run_args)).len)) {
            _batt_mut_slice_set_text(argv, batt_add_i64(i, INT64_C(1)), _batt_slice_get_text((opts.run_args), i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        int64_t run_code = _batt_call_Proc_run_passthrough(arena, proc, _batt_as_ro_slice_text(_batt_mut_slice_sub_text(argv, INT64_C(0), true, batt_add_i64(((int64_t)((opts.run_args)).len), INT64_C(1)), __FILE__, __LINE__)), __FILE__, __LINE__);
        batt_Fs_remove_all(arena, fs, tmp_dir);
        {
            int64_t _batt_result = run_code;
            batt_arena_leave(arena, _batt_am_4);
            return _batt_result;
        }
        batt_arena_leave(arena, _batt_am_4);
    }
    return INT64_C(1);
}

int64_t batt_app_main(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_Env *env) {
    (void)arena;
    int64_t argc = _batt_call_Cli_arg_count(arena, cli, __FILE__, __LINE__);
    if (argc == INT64_C(0)) {
        batt_fn_print_usage(arena, cli);
        return INT64_C(2);
    }
    batt_text cmd = _batt_call_Cli_arg(arena, cli, INT64_C(0), __FILE__, __LINE__);
    if ((batt_text_eq(cmd, BATT_TEXT("version")) || batt_text_eq(cmd, BATT_TEXT("--version"))) || batt_text_eq(cmd, BATT_TEXT("-v"))) {
        batt_Cli_println(arena, cli, BATT_TEXT("batt 0.3.0-dev"));
        return INT64_C(0);
    }
    if ((batt_text_eq(cmd, BATT_TEXT("help")) || batt_text_eq(cmd, BATT_TEXT("--help"))) || batt_text_eq(cmd, BATT_TEXT("-h"))) {
        batt_fn_print_usage(arena, cli);
        return INT64_C(0);
    }
    if (batt_text_eq(cmd, BATT_TEXT("dump-toml"))) {
        if (argc < INT64_C(2)) {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("usage: batt dump-toml <file.toml>"));
            return INT64_C(2);
        }
        return batt_fn_inspect_toml(arena, cli, fs, _batt_call_Cli_arg(arena, cli, INT64_C(1), __FILE__, __LINE__));
    }
    if (batt_text_eq(cmd, BATT_TEXT("parse"))) {
        if (argc < INT64_C(2)) {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("usage: batt parse <file.bt|file.bh|file.bp>"));
            return INT64_C(2);
        }
        return batt_fn_inspect_parse(arena, cli, fs, _batt_call_Cli_arg(arena, cli, INT64_C(1), __FILE__, __LINE__));
    }
    if (batt_text_eq(cmd, BATT_TEXT("load"))) {
        int64_t cap = INT64_C(4);
        batt_mut_slice_text ppaths = _batt_new_slice_fill_text(arena, BATT_TEXT(""), cap, __FILE__, __LINE__);
        int64_t pcnt = INT64_C(0);
        batt_text target = BATT_TEXT("");
        int64_t i = INT64_C(1);
        while (i < argc) {
            batt_text a = _batt_call_Cli_arg(arena, cli, i, __FILE__, __LINE__);
            if (batt_text_eq(a, BATT_TEXT("-P")) && (batt_add_i64(i, INT64_C(1)) < argc)) {
                if (pcnt == cap) {
                    int64_t nc = batt_mul_i64(cap, INT64_C(2));
                    batt_mut_slice_text np = _batt_new_slice_fill_text(arena, BATT_TEXT(""), nc, __FILE__, __LINE__);
                    int64_t k = INT64_C(0);
                    while (k < pcnt) {
                        _batt_mut_slice_set_text(np, k, _batt_mut_slice_get_text(ppaths, k, __FILE__, __LINE__), __FILE__, __LINE__);
                        k = batt_add_i64(k, INT64_C(1));
                    }
                    ppaths = np;
                    cap = nc;
                }
                _batt_mut_slice_set_text(ppaths, pcnt, _batt_call_Cli_arg(arena, cli, batt_add_i64(i, INT64_C(1)), __FILE__, __LINE__), __FILE__, __LINE__);
                pcnt = batt_add_i64(pcnt, INT64_C(1));
                i = batt_add_i64(i, INT64_C(2));
            } else {
                target = a;
                i = batt_add_i64(i, INT64_C(1));
            }
        }
        if (batt_text_len(target) == INT64_C(0)) {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("usage: batt load [-P <dir>] <file.bt>"));
            return INT64_C(2);
        }
        return batt_fn_inspect_load(arena, cli, fs, env, target, _batt_as_ro_slice_text(_batt_mut_slice_sub_text(ppaths, INT64_C(0), true, pcnt, __FILE__, __LINE__)));
    }
    if (batt_text_eq(cmd, BATT_TEXT("check"))) {
        int64_t cap = INT64_C(4);
        batt_mut_slice_text ppaths = _batt_new_slice_fill_text(arena, BATT_TEXT(""), cap, __FILE__, __LINE__);
        int64_t pcnt = INT64_C(0);
        batt_text target = BATT_TEXT("");
        int64_t i = INT64_C(1);
        while (i < argc) {
            batt_text a = _batt_call_Cli_arg(arena, cli, i, __FILE__, __LINE__);
            if (batt_text_eq(a, BATT_TEXT("-P")) && (batt_add_i64(i, INT64_C(1)) < argc)) {
                if (pcnt == cap) {
                    int64_t nc = batt_mul_i64(cap, INT64_C(2));
                    batt_mut_slice_text np = _batt_new_slice_fill_text(arena, BATT_TEXT(""), nc, __FILE__, __LINE__);
                    int64_t k = INT64_C(0);
                    while (k < pcnt) {
                        _batt_mut_slice_set_text(np, k, _batt_mut_slice_get_text(ppaths, k, __FILE__, __LINE__), __FILE__, __LINE__);
                        k = batt_add_i64(k, INT64_C(1));
                    }
                    ppaths = np;
                    cap = nc;
                }
                _batt_mut_slice_set_text(ppaths, pcnt, _batt_call_Cli_arg(arena, cli, batt_add_i64(i, INT64_C(1)), __FILE__, __LINE__), __FILE__, __LINE__);
                pcnt = batt_add_i64(pcnt, INT64_C(1));
                i = batt_add_i64(i, INT64_C(2));
            } else {
                target = a;
                i = batt_add_i64(i, INT64_C(1));
            }
        }
        if (batt_text_len(target) == INT64_C(0)) {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("usage: batt check [-P <dir>] <file.bt>"));
            return INT64_C(2);
        }
        return batt_fn_run_check(arena, cli, fs, env, target, _batt_as_ro_slice_text(_batt_mut_slice_sub_text(ppaths, INT64_C(0), true, pcnt, __FILE__, __LINE__)));
    }
    if (batt_text_eq(cmd, BATT_TEXT("emit"))) {
        int64_t cap = INT64_C(4);
        batt_mut_slice_text ppaths = _batt_new_slice_fill_text(arena, BATT_TEXT(""), cap, __FILE__, __LINE__);
        int64_t pcnt = INT64_C(0);
        batt_text target = BATT_TEXT("");
        int64_t i = INT64_C(1);
        while (i < argc) {
            batt_text a = _batt_call_Cli_arg(arena, cli, i, __FILE__, __LINE__);
            if (batt_text_eq(a, BATT_TEXT("-P")) && (batt_add_i64(i, INT64_C(1)) < argc)) {
                if (pcnt == cap) {
                    int64_t nc = batt_mul_i64(cap, INT64_C(2));
                    batt_mut_slice_text np = _batt_new_slice_fill_text(arena, BATT_TEXT(""), nc, __FILE__, __LINE__);
                    int64_t k = INT64_C(0);
                    while (k < pcnt) {
                        _batt_mut_slice_set_text(np, k, _batt_mut_slice_get_text(ppaths, k, __FILE__, __LINE__), __FILE__, __LINE__);
                        k = batt_add_i64(k, INT64_C(1));
                    }
                    ppaths = np;
                    cap = nc;
                }
                _batt_mut_slice_set_text(ppaths, pcnt, _batt_call_Cli_arg(arena, cli, batt_add_i64(i, INT64_C(1)), __FILE__, __LINE__), __FILE__, __LINE__);
                pcnt = batt_add_i64(pcnt, INT64_C(1));
                i = batt_add_i64(i, INT64_C(2));
            } else {
                target = a;
                i = batt_add_i64(i, INT64_C(1));
            }
        }
        if (batt_text_len(target) == INT64_C(0)) {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("usage: batt emit [-P <dir>] <file.bt|file.bp>"));
            return INT64_C(2);
        }
        return batt_fn_run_emit(arena, cli, fs, env, target, _batt_as_ro_slice_text(_batt_mut_slice_sub_text(ppaths, INT64_C(0), true, pcnt, __FILE__, __LINE__)));
    }
    if (batt_text_eq(cmd, BATT_TEXT("build"))) {
        batt_BuildOpts opts = batt_fn_parse_build_opts(arena, cli, INT64_C(1), argc, true);
        if (batt_text_len((opts.target)) == INT64_C(0)) {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("usage: batt build [-P <dir>] [-o <out>] [--no-contracts] [--unchecked] <file.bt>"));
            return INT64_C(2);
        }
        return batt_fn_run_build(arena, cli, fs, proc, env, opts);
    }
    if (batt_text_eq(cmd, BATT_TEXT("run"))) {
        batt_BuildOpts opts = batt_fn_parse_build_opts(arena, cli, INT64_C(1), argc, false);
        if (batt_text_len((opts.target)) == INT64_C(0)) {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("usage: batt run [-P <dir>] [--no-contracts] [--unchecked] <file.bt> [-- <args>...]"));
            return INT64_C(2);
        }
        return batt_fn_run_exec(arena, cli, fs, proc, env, opts);
    }
    batt_Cli_eprintln(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("error: unknown command '"), cmd, BATT_TEXT("'") }, 3));
    batt_fn_print_usage(arena, cli);
    return INT64_C(2);
}
