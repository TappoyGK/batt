#pragma once
#include "_batt_plat.h"
#include "mod_diag.h"
#include "mod_token.h"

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

extern batt_m_diag_Pos batt_m_ast_expr_pos(batt_arena *arena, batt_m_ast_Expr e);
extern batt_m_diag_Pos batt_m_ast_stmt_pos(batt_arena *arena, batt_m_ast_Stmt s);

