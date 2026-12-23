#pragma once
#include "_batt_plat.h"
#include "mod_util__diag.h"
#include "mod_batt_lang__token.h"

typedef struct batt_m_batt_lang__ast_TypeExpr batt_m_batt_lang__ast_TypeExpr;
typedef struct batt_m_batt_lang__ast_Param batt_m_batt_lang__ast_Param;
typedef struct batt_m_batt_lang__ast_Signature batt_m_batt_lang__ast_Signature;
typedef struct batt_m_batt_lang__ast_ContractClause batt_m_batt_lang__ast_ContractClause;
typedef struct batt_m_batt_lang__ast_TypeParamDecl batt_m_batt_lang__ast_TypeParamDecl;
typedef struct batt_m_batt_lang__ast_WhenUnmut batt_m_batt_lang__ast_WhenUnmut;
typedef struct batt_m_batt_lang__ast_UseTypeArg batt_m_batt_lang__ast_UseTypeArg;
typedef struct batt_m_batt_lang__ast_UseDecl batt_m_batt_lang__ast_UseDecl;
typedef struct batt_m_batt_lang__ast_FieldDecl batt_m_batt_lang__ast_FieldDecl;
typedef struct batt_m_batt_lang__ast_StructDecl batt_m_batt_lang__ast_StructDecl;
typedef struct batt_m_batt_lang__ast_Enumerator batt_m_batt_lang__ast_Enumerator;
typedef struct batt_m_batt_lang__ast_EnumDecl batt_m_batt_lang__ast_EnumDecl;
typedef struct batt_m_batt_lang__ast_RefinedTypeDecl batt_m_batt_lang__ast_RefinedTypeDecl;
typedef struct batt_m_batt_lang__ast_FnShapeDecl batt_m_batt_lang__ast_FnShapeDecl;
typedef struct batt_m_batt_lang__ast_FuncSigDecl batt_m_batt_lang__ast_FuncSigDecl;
typedef struct batt_m_batt_lang__ast_FuncDecl batt_m_batt_lang__ast_FuncDecl;
typedef struct batt_m_batt_lang__ast_HeaderFile batt_m_batt_lang__ast_HeaderFile;
typedef struct batt_m_batt_lang__ast_TestDecl batt_m_batt_lang__ast_TestDecl;
typedef struct batt_m_batt_lang__ast_SourceFile batt_m_batt_lang__ast_SourceFile;
typedef struct batt_m_batt_lang__ast_EffectDecl batt_m_batt_lang__ast_EffectDecl;
typedef struct batt_m_batt_lang__ast_ExternCDecl batt_m_batt_lang__ast_ExternCDecl;
typedef struct batt_m_batt_lang__ast_EntryDecl batt_m_batt_lang__ast_EntryDecl;
typedef struct batt_m_batt_lang__ast_OperationDecl batt_m_batt_lang__ast_OperationDecl;
typedef struct batt_m_batt_lang__ast_EffectFile batt_m_batt_lang__ast_EffectFile;
typedef struct batt_m_batt_lang__ast_PlatformFile batt_m_batt_lang__ast_PlatformFile;
typedef struct batt_m_batt_lang__ast_Block batt_m_batt_lang__ast_Block;
typedef struct batt_m_batt_lang__ast_LetStmt batt_m_batt_lang__ast_LetStmt;
typedef struct batt_m_batt_lang__ast_PtrFieldTarget batt_m_batt_lang__ast_PtrFieldTarget;
typedef struct batt_m_batt_lang__ast_IndexTarget batt_m_batt_lang__ast_IndexTarget;
typedef struct batt_m_batt_lang__ast_AssignStmt batt_m_batt_lang__ast_AssignStmt;
typedef struct batt_m_batt_lang__ast_IfStmt batt_m_batt_lang__ast_IfStmt;
typedef struct batt_m_batt_lang__ast_IfLetStmt batt_m_batt_lang__ast_IfLetStmt;
typedef struct batt_m_batt_lang__ast_LetElseStmt batt_m_batt_lang__ast_LetElseStmt;
typedef struct batt_m_batt_lang__ast_WhileStmt batt_m_batt_lang__ast_WhileStmt;
typedef struct batt_m_batt_lang__ast_ForStmt batt_m_batt_lang__ast_ForStmt;
typedef struct batt_m_batt_lang__ast_MatchPattern batt_m_batt_lang__ast_MatchPattern;
typedef struct batt_m_batt_lang__ast_MatchArm batt_m_batt_lang__ast_MatchArm;
typedef struct batt_m_batt_lang__ast_MatchStmt batt_m_batt_lang__ast_MatchStmt;
typedef struct batt_m_batt_lang__ast_CallStmt batt_m_batt_lang__ast_CallStmt;
typedef struct batt_m_batt_lang__ast_ReturnStmt batt_m_batt_lang__ast_ReturnStmt;
typedef struct batt_m_batt_lang__ast_AssertStmt batt_m_batt_lang__ast_AssertStmt;
typedef struct batt_m_batt_lang__ast_IdentExpr batt_m_batt_lang__ast_IdentExpr;
typedef struct batt_m_batt_lang__ast_IntLit batt_m_batt_lang__ast_IntLit;
typedef struct batt_m_batt_lang__ast_ByteLit batt_m_batt_lang__ast_ByteLit;
typedef struct batt_m_batt_lang__ast_BoolLit batt_m_batt_lang__ast_BoolLit;
typedef struct batt_m_batt_lang__ast_StringLit batt_m_batt_lang__ast_StringLit;
typedef struct batt_m_batt_lang__ast_InterpExpr batt_m_batt_lang__ast_InterpExpr;
typedef struct batt_m_batt_lang__ast_FieldInit batt_m_batt_lang__ast_FieldInit;
typedef struct batt_m_batt_lang__ast_StructLit batt_m_batt_lang__ast_StructLit;
typedef struct batt_m_batt_lang__ast_ParenExpr batt_m_batt_lang__ast_ParenExpr;
typedef struct batt_m_batt_lang__ast_DerefExpr batt_m_batt_lang__ast_DerefExpr;
typedef struct batt_m_batt_lang__ast_UnaryExpr batt_m_batt_lang__ast_UnaryExpr;
typedef struct batt_m_batt_lang__ast_NewExpr batt_m_batt_lang__ast_NewExpr;
typedef struct batt_m_batt_lang__ast_NewSliceExpr batt_m_batt_lang__ast_NewSliceExpr;
typedef struct batt_m_batt_lang__ast_IndexExpr batt_m_batt_lang__ast_IndexExpr;
typedef struct batt_m_batt_lang__ast_SliceExpr batt_m_batt_lang__ast_SliceExpr;
typedef struct batt_m_batt_lang__ast_BinaryExpr batt_m_batt_lang__ast_BinaryExpr;
typedef struct batt_m_batt_lang__ast_SelectorExpr batt_m_batt_lang__ast_SelectorExpr;
typedef struct batt_m_batt_lang__ast_CallArg batt_m_batt_lang__ast_CallArg;
typedef struct batt_m_batt_lang__ast_CallExpr batt_m_batt_lang__ast_CallExpr;
typedef struct batt_m_batt_lang__ast_EmbedExpr batt_m_batt_lang__ast_EmbedExpr;
typedef struct batt_m_batt_lang__ast_OrElseExpr batt_m_batt_lang__ast_OrElseExpr;
typedef struct batt_m_batt_lang__ast_AnonFnExpr batt_m_batt_lang__ast_AnonFnExpr;
typedef struct batt_m_batt_lang__ast_OptTypeExpr batt_m_batt_lang__ast_OptTypeExpr;
typedef enum batt_m_batt_lang__ast_TestKind : int32_t {
    batt_m_batt_lang__ast_TestKind_Test = 0,
    batt_m_batt_lang__ast_TestKind_Smoke = 1,
    batt_m_batt_lang__ast_TestKind_Trap = 2,
} batt_m_batt_lang__ast_TestKind;
typedef struct batt_m_batt_lang__ast_EffectItem batt_m_batt_lang__ast_EffectItem;
typedef struct batt_m_batt_lang__ast_AssignTarget batt_m_batt_lang__ast_AssignTarget;
typedef struct batt_m_batt_lang__ast_ElseBranch batt_m_batt_lang__ast_ElseBranch;
typedef struct batt_m_batt_lang__ast_Stmt batt_m_batt_lang__ast_Stmt;
typedef struct batt_m_batt_lang__ast_OptExpr batt_m_batt_lang__ast_OptExpr;
typedef struct batt_m_batt_lang__ast_Expr batt_m_batt_lang__ast_Expr;
BATT_DECLARE_SLICE(m_batt_lang__ast_TypeExpr, batt_m_batt_lang__ast_TypeExpr)
BATT_DECLARE_SLICE(m_batt_lang__ast_Param, batt_m_batt_lang__ast_Param)
BATT_DECLARE_SLICE(m_batt_lang__ast_Signature, batt_m_batt_lang__ast_Signature)
BATT_DECLARE_SLICE(m_batt_lang__ast_ContractClause, batt_m_batt_lang__ast_ContractClause)
BATT_DECLARE_SLICE(m_batt_lang__ast_TypeParamDecl, batt_m_batt_lang__ast_TypeParamDecl)
BATT_DECLARE_SLICE(m_batt_lang__ast_WhenUnmut, batt_m_batt_lang__ast_WhenUnmut)
BATT_DECLARE_SLICE(m_batt_lang__ast_UseTypeArg, batt_m_batt_lang__ast_UseTypeArg)
BATT_DECLARE_SLICE(m_batt_lang__ast_UseDecl, batt_m_batt_lang__ast_UseDecl)
BATT_DECLARE_SLICE(m_batt_lang__ast_FieldDecl, batt_m_batt_lang__ast_FieldDecl)
BATT_DECLARE_SLICE(m_batt_lang__ast_StructDecl, batt_m_batt_lang__ast_StructDecl)
BATT_DECLARE_SLICE(m_batt_lang__ast_Enumerator, batt_m_batt_lang__ast_Enumerator)
BATT_DECLARE_SLICE(m_batt_lang__ast_EnumDecl, batt_m_batt_lang__ast_EnumDecl)
BATT_DECLARE_SLICE(m_batt_lang__ast_RefinedTypeDecl, batt_m_batt_lang__ast_RefinedTypeDecl)
BATT_DECLARE_SLICE(m_batt_lang__ast_FnShapeDecl, batt_m_batt_lang__ast_FnShapeDecl)
BATT_DECLARE_SLICE(m_batt_lang__ast_FuncSigDecl, batt_m_batt_lang__ast_FuncSigDecl)
BATT_DECLARE_SLICE(m_batt_lang__ast_FuncDecl, batt_m_batt_lang__ast_FuncDecl)
BATT_DECLARE_SLICE(m_batt_lang__ast_HeaderFile, batt_m_batt_lang__ast_HeaderFile)
BATT_DECLARE_SLICE(m_batt_lang__ast_TestDecl, batt_m_batt_lang__ast_TestDecl)
BATT_DECLARE_SLICE(m_batt_lang__ast_SourceFile, batt_m_batt_lang__ast_SourceFile)
BATT_DECLARE_SLICE(m_batt_lang__ast_EffectDecl, batt_m_batt_lang__ast_EffectDecl)
BATT_DECLARE_SLICE(m_batt_lang__ast_ExternCDecl, batt_m_batt_lang__ast_ExternCDecl)
BATT_DECLARE_SLICE(m_batt_lang__ast_EntryDecl, batt_m_batt_lang__ast_EntryDecl)
BATT_DECLARE_SLICE(m_batt_lang__ast_OperationDecl, batt_m_batt_lang__ast_OperationDecl)
BATT_DECLARE_SLICE(m_batt_lang__ast_EffectFile, batt_m_batt_lang__ast_EffectFile)
BATT_DECLARE_SLICE(m_batt_lang__ast_PlatformFile, batt_m_batt_lang__ast_PlatformFile)
BATT_DECLARE_SLICE(m_batt_lang__ast_Block, batt_m_batt_lang__ast_Block)
BATT_DECLARE_SLICE(m_batt_lang__ast_LetStmt, batt_m_batt_lang__ast_LetStmt)
BATT_DECLARE_SLICE(m_batt_lang__ast_PtrFieldTarget, batt_m_batt_lang__ast_PtrFieldTarget)
BATT_DECLARE_SLICE(m_batt_lang__ast_IndexTarget, batt_m_batt_lang__ast_IndexTarget)
BATT_DECLARE_SLICE(m_batt_lang__ast_AssignStmt, batt_m_batt_lang__ast_AssignStmt)
BATT_DECLARE_SLICE(m_batt_lang__ast_IfStmt, batt_m_batt_lang__ast_IfStmt)
BATT_DECLARE_SLICE(m_batt_lang__ast_IfLetStmt, batt_m_batt_lang__ast_IfLetStmt)
BATT_DECLARE_SLICE(m_batt_lang__ast_LetElseStmt, batt_m_batt_lang__ast_LetElseStmt)
BATT_DECLARE_SLICE(m_batt_lang__ast_WhileStmt, batt_m_batt_lang__ast_WhileStmt)
BATT_DECLARE_SLICE(m_batt_lang__ast_ForStmt, batt_m_batt_lang__ast_ForStmt)
BATT_DECLARE_SLICE(m_batt_lang__ast_MatchPattern, batt_m_batt_lang__ast_MatchPattern)
BATT_DECLARE_SLICE(m_batt_lang__ast_MatchArm, batt_m_batt_lang__ast_MatchArm)
BATT_DECLARE_SLICE(m_batt_lang__ast_MatchStmt, batt_m_batt_lang__ast_MatchStmt)
BATT_DECLARE_SLICE(m_batt_lang__ast_CallStmt, batt_m_batt_lang__ast_CallStmt)
BATT_DECLARE_SLICE(m_batt_lang__ast_ReturnStmt, batt_m_batt_lang__ast_ReturnStmt)
BATT_DECLARE_SLICE(m_batt_lang__ast_AssertStmt, batt_m_batt_lang__ast_AssertStmt)
BATT_DECLARE_SLICE(m_batt_lang__ast_IdentExpr, batt_m_batt_lang__ast_IdentExpr)
BATT_DECLARE_SLICE(m_batt_lang__ast_IntLit, batt_m_batt_lang__ast_IntLit)
BATT_DECLARE_SLICE(m_batt_lang__ast_ByteLit, batt_m_batt_lang__ast_ByteLit)
BATT_DECLARE_SLICE(m_batt_lang__ast_BoolLit, batt_m_batt_lang__ast_BoolLit)
BATT_DECLARE_SLICE(m_batt_lang__ast_StringLit, batt_m_batt_lang__ast_StringLit)
BATT_DECLARE_SLICE(m_batt_lang__ast_InterpExpr, batt_m_batt_lang__ast_InterpExpr)
BATT_DECLARE_SLICE(m_batt_lang__ast_FieldInit, batt_m_batt_lang__ast_FieldInit)
BATT_DECLARE_SLICE(m_batt_lang__ast_StructLit, batt_m_batt_lang__ast_StructLit)
BATT_DECLARE_SLICE(m_batt_lang__ast_ParenExpr, batt_m_batt_lang__ast_ParenExpr)
BATT_DECLARE_SLICE(m_batt_lang__ast_DerefExpr, batt_m_batt_lang__ast_DerefExpr)
BATT_DECLARE_SLICE(m_batt_lang__ast_UnaryExpr, batt_m_batt_lang__ast_UnaryExpr)
BATT_DECLARE_SLICE(m_batt_lang__ast_NewExpr, batt_m_batt_lang__ast_NewExpr)
BATT_DECLARE_SLICE(m_batt_lang__ast_NewSliceExpr, batt_m_batt_lang__ast_NewSliceExpr)
BATT_DECLARE_SLICE(m_batt_lang__ast_IndexExpr, batt_m_batt_lang__ast_IndexExpr)
BATT_DECLARE_SLICE(m_batt_lang__ast_SliceExpr, batt_m_batt_lang__ast_SliceExpr)
BATT_DECLARE_SLICE(m_batt_lang__ast_BinaryExpr, batt_m_batt_lang__ast_BinaryExpr)
BATT_DECLARE_SLICE(m_batt_lang__ast_SelectorExpr, batt_m_batt_lang__ast_SelectorExpr)
BATT_DECLARE_SLICE(m_batt_lang__ast_CallArg, batt_m_batt_lang__ast_CallArg)
BATT_DECLARE_SLICE(m_batt_lang__ast_CallExpr, batt_m_batt_lang__ast_CallExpr)
BATT_DECLARE_SLICE(m_batt_lang__ast_EmbedExpr, batt_m_batt_lang__ast_EmbedExpr)
BATT_DECLARE_SLICE(m_batt_lang__ast_OrElseExpr, batt_m_batt_lang__ast_OrElseExpr)
BATT_DECLARE_SLICE(m_batt_lang__ast_AnonFnExpr, batt_m_batt_lang__ast_AnonFnExpr)
BATT_DECLARE_SLICE(m_batt_lang__ast_OptTypeExpr, batt_m_batt_lang__ast_OptTypeExpr)
BATT_DECLARE_SLICE(m_batt_lang__ast_TestKind, batt_m_batt_lang__ast_TestKind)
BATT_DECLARE_SLICE(m_batt_lang__ast_EffectItem, batt_m_batt_lang__ast_EffectItem)
BATT_DECLARE_SLICE(m_batt_lang__ast_AssignTarget, batt_m_batt_lang__ast_AssignTarget)
BATT_DECLARE_SLICE(m_batt_lang__ast_ElseBranch, batt_m_batt_lang__ast_ElseBranch)
BATT_DECLARE_SLICE(m_batt_lang__ast_Stmt, batt_m_batt_lang__ast_Stmt)
BATT_DECLARE_SLICE(m_batt_lang__ast_OptExpr, batt_m_batt_lang__ast_OptExpr)
BATT_DECLARE_SLICE(m_batt_lang__ast_Expr, batt_m_batt_lang__ast_Expr)
struct batt_m_batt_lang__ast_TypeExpr {
    batt_m_util__diag_Pos pos;
    bool is_mut;
    bool is_ptr;
    bool is_slice;
    batt_text module_name;
    batt_text name;
};
struct batt_m_batt_lang__ast_Param {
    batt_m_util__diag_Pos pos;
    bool hash;
    batt_text name;
    batt_m_batt_lang__ast_TypeExpr typ;
};
struct batt_m_batt_lang__ast_ContractClause {
    batt_m_util__diag_Pos pos;
    bool is_ensures;
    const batt_m_batt_lang__ast_Expr *cond;
};
struct batt_m_batt_lang__ast_TypeParamDecl {
    batt_m_util__diag_Pos pos;
    batt_text name;
    bool unmut;
};
struct batt_m_batt_lang__ast_WhenUnmut {
    batt_m_util__diag_Pos pos;
    batt_text name;
};
struct batt_m_batt_lang__ast_UseTypeArg {
    batt_m_util__diag_Pos pos;
    batt_text param_name;
    batt_m_batt_lang__ast_TypeExpr typ;
};
struct batt_m_batt_lang__ast_UseDecl {
    batt_m_util__diag_Pos pos;
    batt_text pkg_name;
    batt_text name;
    batt_slice_m_batt_lang__ast_UseTypeArg args;
    batt_text alias;
};
struct batt_m_batt_lang__ast_FieldDecl {
    batt_m_util__diag_Pos pos;
    batt_text name;
    batt_m_batt_lang__ast_TypeExpr typ;
};
struct batt_m_batt_lang__ast_StructDecl {
    batt_m_util__diag_Pos pos;
    bool is_impl;
    bool is_opaque;
    bool is_sealed;
    batt_text name;
    batt_slice_m_batt_lang__ast_FieldDecl fields;
};
struct batt_m_batt_lang__ast_EnumDecl {
    batt_m_util__diag_Pos pos;
    bool is_impl;
    bool is_opaque;
    bool is_sealed;
    batt_text name;
    batt_slice_m_batt_lang__ast_Enumerator items;
};
struct batt_m_batt_lang__ast_RefinedTypeDecl {
    batt_m_util__diag_Pos pos;
    batt_text name;
    batt_text base_module;
    batt_text base_name;
    const batt_m_batt_lang__ast_Expr *cond;
};
struct batt_m_batt_lang__ast_HeaderFile {
    batt_text filename;
    batt_m_util__diag_Pos platform_pos;
    batt_text platform_name;
    batt_slice_m_batt_lang__ast_TypeParamDecl type_params;
    batt_slice_m_batt_lang__ast_UseDecl uses;
    batt_slice_m_batt_lang__ast_RefinedTypeDecl types;
    batt_slice_m_batt_lang__ast_FnShapeDecl fn_shapes;
    batt_slice_m_batt_lang__ast_StructDecl structs;
    batt_slice_m_batt_lang__ast_EnumDecl enums;
    batt_slice_m_batt_lang__ast_FuncSigDecl func_sigs;
};
struct batt_m_batt_lang__ast_TestDecl {
    batt_m_util__diag_Pos pos;
    batt_m_batt_lang__ast_TestKind kind;
    batt_text name;
    batt_text expect_msg;
    const batt_m_batt_lang__ast_Block *body;
};
struct batt_m_batt_lang__ast_SourceFile {
    batt_text filename;
    batt_m_util__diag_Pos platform_pos;
    batt_text platform_name;
    batt_slice_m_batt_lang__ast_UseDecl uses;
    batt_slice_m_batt_lang__ast_RefinedTypeDecl types;
    batt_slice_m_batt_lang__ast_FnShapeDecl fn_shapes;
    batt_slice_m_batt_lang__ast_StructDecl structs;
    batt_slice_m_batt_lang__ast_EnumDecl enums;
    batt_slice_m_batt_lang__ast_FuncDecl funcs;
    batt_slice_m_batt_lang__ast_TestDecl tests;
};
struct batt_m_batt_lang__ast_EffectDecl {
    batt_m_util__diag_Pos pos;
    batt_text name;
};
struct batt_m_batt_lang__ast_ExternCDecl {
    batt_m_util__diag_Pos pos;
    batt_text code;
};
struct batt_m_batt_lang__ast_EffectFile {
    batt_text filename;
    batt_slice_m_batt_lang__ast_EffectItem decls;
};
struct batt_m_batt_lang__ast_PlatformFile {
    batt_text filename;
    batt_slice_m_batt_lang__ast_UseDecl uses;
    batt_slice_m_batt_lang__ast_EntryDecl entries;
};
struct batt_m_batt_lang__ast_Block {
    batt_m_util__diag_Pos pos;
    batt_slice_m_batt_lang__ast_Stmt stmts;
};
struct batt_m_batt_lang__ast_IndexTarget {
    batt_text name;
    const batt_m_batt_lang__ast_Expr *index;
};
struct batt_m_batt_lang__ast_WhileStmt {
    batt_m_util__diag_Pos pos;
    const batt_m_batt_lang__ast_Expr *cond;
    const batt_m_batt_lang__ast_Block *body;
};
struct batt_m_batt_lang__ast_ForStmt {
    batt_m_util__diag_Pos pos;
    bool has_idx;
    batt_text idx_var;
    batt_text val_var;
    bool val_is_ptr;
    bool is_range;
    bool is_inclusive;
    const batt_m_batt_lang__ast_Expr *iter_expr;
    const batt_m_batt_lang__ast_Expr *end_expr;
    const batt_m_batt_lang__ast_Block *body;
};
struct batt_m_batt_lang__ast_MatchPattern {
    batt_m_util__diag_Pos pos;
    batt_text module_name;
    batt_text type_name;
    batt_text item_name;
    batt_text bind_name;
    bool bind_is_ptr;
};
struct batt_m_batt_lang__ast_MatchArm {
    batt_m_util__diag_Pos pos;
    bool is_wildcard;
    batt_slice_m_batt_lang__ast_MatchPattern patterns;
    const batt_m_batt_lang__ast_Block *body;
};
struct batt_m_batt_lang__ast_MatchStmt {
    batt_m_util__diag_Pos pos;
    const batt_m_batt_lang__ast_Expr *target;
    batt_slice_m_batt_lang__ast_MatchArm arms;
};
struct batt_m_batt_lang__ast_CallStmt {
    batt_m_util__diag_Pos pos;
    const batt_m_batt_lang__ast_Expr *expr;
};
struct batt_m_batt_lang__ast_AssertStmt {
    batt_m_util__diag_Pos pos;
    const batt_m_batt_lang__ast_Expr *cond;
    bool has_msg;
    const batt_m_batt_lang__ast_Expr *msg;
};
struct batt_m_batt_lang__ast_IdentExpr {
    batt_m_util__diag_Pos pos;
    batt_text name;
};
struct batt_m_batt_lang__ast_IntLit {
    batt_m_util__diag_Pos pos;
    batt_text value;
};
struct batt_m_batt_lang__ast_ByteLit {
    batt_m_util__diag_Pos pos;
    uint8_t value;
};
struct batt_m_batt_lang__ast_BoolLit {
    batt_m_util__diag_Pos pos;
    bool value;
};
struct batt_m_batt_lang__ast_StringLit {
    batt_m_util__diag_Pos pos;
    batt_text value;
};
struct batt_m_batt_lang__ast_InterpExpr {
    batt_m_util__diag_Pos pos;
    batt_slice_text parts;
    batt_slice_m_batt_lang__ast_Expr exprs;
};
struct batt_m_batt_lang__ast_FieldInit {
    batt_m_util__diag_Pos pos;
    batt_text name;
    const batt_m_batt_lang__ast_Expr *value;
};
struct batt_m_batt_lang__ast_StructLit {
    batt_m_util__diag_Pos pos;
    batt_text module_name;
    batt_text type_name;
    batt_slice_m_batt_lang__ast_FieldInit fields;
};
struct batt_m_batt_lang__ast_ParenExpr {
    batt_m_util__diag_Pos pos;
    const batt_m_batt_lang__ast_Expr *expr;
};
struct batt_m_batt_lang__ast_DerefExpr {
    batt_m_util__diag_Pos pos;
    const batt_m_batt_lang__ast_Expr *expr;
};
struct batt_m_batt_lang__ast_UnaryExpr {
    batt_m_util__diag_Pos pos;
    batt_m_batt_lang__token_Kind op;
    const batt_m_batt_lang__ast_Expr *expr;
};
struct batt_m_batt_lang__ast_NewExpr {
    batt_m_util__diag_Pos pos;
    const batt_m_batt_lang__ast_Expr *expr;
};
struct batt_m_batt_lang__ast_IndexExpr {
    batt_m_util__diag_Pos pos;
    const batt_m_batt_lang__ast_Expr *x;
    const batt_m_batt_lang__ast_Expr *index;
};
struct batt_m_batt_lang__ast_BinaryExpr {
    batt_m_util__diag_Pos pos;
    batt_m_batt_lang__token_Kind op;
    const batt_m_batt_lang__ast_Expr *left;
    const batt_m_batt_lang__ast_Expr *right;
};
struct batt_m_batt_lang__ast_SelectorExpr {
    batt_m_util__diag_Pos pos;
    const batt_m_batt_lang__ast_Expr *x;
    bool arrow;
    bool mutate;
    bool effect_op;
    batt_text name;
};
struct batt_m_batt_lang__ast_CallArg {
    batt_m_util__diag_Pos pos;
    bool mutate;
    const batt_m_batt_lang__ast_Expr *expr;
};
struct batt_m_batt_lang__ast_CallExpr {
    batt_m_util__diag_Pos pos;
    const batt_m_batt_lang__ast_Expr *callee;
    bool has_semi;
    batt_slice_m_batt_lang__ast_CallArg effect_args;
    batt_slice_m_batt_lang__ast_CallArg pure_args;
};
struct batt_m_batt_lang__ast_EmbedExpr {
    batt_m_util__diag_Pos pos;
    batt_text path;
    bool is_bytes;
};
struct batt_m_batt_lang__ast_OrElseExpr {
    batt_m_util__diag_Pos pos;
    const batt_m_batt_lang__ast_Expr *expr;
    const batt_m_batt_lang__ast_Expr *fallback;
};
typedef enum batt_m_batt_lang__ast_OptTypeExpr_tag : int32_t {
    batt_m_batt_lang__ast_OptTypeExpr_tag_None = 0,
    batt_m_batt_lang__ast_OptTypeExpr_tag_Some = 1,
} batt_m_batt_lang__ast_OptTypeExpr_tag;
struct batt_m_batt_lang__ast_OptTypeExpr {
    batt_m_batt_lang__ast_OptTypeExpr_tag tag;
    union {
        batt_m_batt_lang__ast_TypeExpr Some;
    } data;
};
typedef enum batt_m_batt_lang__ast_ElseBranch_tag : int32_t {
    batt_m_batt_lang__ast_ElseBranch_tag_None = 0,
    batt_m_batt_lang__ast_ElseBranch_tag_ElseIf = 1,
    batt_m_batt_lang__ast_ElseBranch_tag_ElseIfLet = 2,
    batt_m_batt_lang__ast_ElseBranch_tag_ElseBlock = 3,
} batt_m_batt_lang__ast_ElseBranch_tag;
struct batt_m_batt_lang__ast_ElseBranch {
    batt_m_batt_lang__ast_ElseBranch_tag tag;
    union {
        const batt_m_batt_lang__ast_IfStmt *ElseIf;
        const batt_m_batt_lang__ast_IfLetStmt *ElseIfLet;
        const batt_m_batt_lang__ast_Block *ElseBlock;
    } data;
};
typedef enum batt_m_batt_lang__ast_OptExpr_tag : int32_t {
    batt_m_batt_lang__ast_OptExpr_tag_None = 0,
    batt_m_batt_lang__ast_OptExpr_tag_Some = 1,
} batt_m_batt_lang__ast_OptExpr_tag;
struct batt_m_batt_lang__ast_OptExpr {
    batt_m_batt_lang__ast_OptExpr_tag tag;
    union {
        const batt_m_batt_lang__ast_Expr *Some;
    } data;
};
struct batt_m_batt_lang__ast_Signature {
    batt_m_util__diag_Pos pos;
    bool has_semi;
    batt_slice_m_batt_lang__ast_Param effect_params;
    batt_slice_m_batt_lang__ast_Param pure_params;
    batt_m_batt_lang__ast_OptTypeExpr return_type;
    bool can_be_none;
};
struct batt_m_batt_lang__ast_Enumerator {
    batt_m_util__diag_Pos pos;
    batt_text name;
    batt_text value;
    batt_m_batt_lang__ast_OptTypeExpr payload;
};
struct batt_m_batt_lang__ast_FnShapeDecl {
    batt_m_util__diag_Pos pos;
    batt_text name;
    batt_m_batt_lang__ast_Signature sig;
};
struct batt_m_batt_lang__ast_FuncSigDecl {
    batt_m_util__diag_Pos pos;
    batt_text recv_type;
    bool recv_mutate;
    batt_text name;
    batt_m_batt_lang__ast_Signature sig;
    batt_slice_m_batt_lang__ast_ContractClause contracts;
    batt_slice_m_batt_lang__ast_WhenUnmut when_unmut;
};
struct batt_m_batt_lang__ast_FuncDecl {
    batt_m_util__diag_Pos pos;
    bool is_impl;
    bool is_arena;
    batt_text recv_type;
    bool recv_mutate;
    batt_text name;
    batt_m_batt_lang__ast_Signature sig;
    batt_slice_m_batt_lang__ast_ContractClause contracts;
    batt_slice_m_batt_lang__ast_WhenUnmut when_unmut;
    const batt_m_batt_lang__ast_Block *body;
};
struct batt_m_batt_lang__ast_EntryDecl {
    batt_m_util__diag_Pos pos;
    batt_text name;
    batt_m_batt_lang__ast_Signature sig;
    batt_slice_m_batt_lang__ast_ContractClause contracts;
};
struct batt_m_batt_lang__ast_OperationDecl {
    batt_m_util__diag_Pos pos;
    batt_text type_name;
    bool mutate;
    batt_text name;
    batt_m_batt_lang__ast_Signature sig;
    batt_slice_m_batt_lang__ast_ContractClause contracts;
};
struct batt_m_batt_lang__ast_LetStmt {
    batt_m_util__diag_Pos pos;
    bool is_mut;
    batt_text name;
    batt_m_batt_lang__ast_OptTypeExpr typ;
    const batt_m_batt_lang__ast_Expr *value;
};
struct batt_m_batt_lang__ast_PtrFieldTarget {
    batt_text ptr_name;
    batt_text field_name;
    batt_m_batt_lang__ast_OptExpr index;
};
struct batt_m_batt_lang__ast_IfStmt {
    batt_m_util__diag_Pos pos;
    const batt_m_batt_lang__ast_Expr *cond;
    const batt_m_batt_lang__ast_Block *then_block;
    batt_m_batt_lang__ast_ElseBranch else_branch;
};
struct batt_m_batt_lang__ast_IfLetStmt {
    batt_m_util__diag_Pos pos;
    bool is_opt;
    batt_m_batt_lang__ast_MatchPattern pattern;
    const batt_m_batt_lang__ast_Expr *value;
    const batt_m_batt_lang__ast_Block *then_block;
    batt_m_batt_lang__ast_ElseBranch else_branch;
};
struct batt_m_batt_lang__ast_LetElseStmt {
    batt_m_util__diag_Pos pos;
    bool is_opt;
    bool opt_is_mut;
    batt_m_batt_lang__ast_OptTypeExpr opt_typ;
    batt_m_batt_lang__ast_MatchPattern pattern;
    const batt_m_batt_lang__ast_Expr *value;
    bool propagate;
    bool has_arms;
    const batt_m_batt_lang__ast_Block *else_block;
    batt_slice_m_batt_lang__ast_MatchArm else_arms;
};
struct batt_m_batt_lang__ast_ReturnStmt {
    batt_m_util__diag_Pos pos;
    batt_m_batt_lang__ast_OptExpr value;
};
struct batt_m_batt_lang__ast_NewSliceExpr {
    batt_m_util__diag_Pos pos;
    batt_slice_m_batt_lang__ast_Expr elems;
    batt_m_batt_lang__ast_OptExpr init;
    batt_m_batt_lang__ast_OptExpr len_expr;
};
struct batt_m_batt_lang__ast_SliceExpr {
    batt_m_util__diag_Pos pos;
    const batt_m_batt_lang__ast_Expr *x;
    batt_m_batt_lang__ast_OptExpr low;
    batt_m_batt_lang__ast_OptExpr high;
};
struct batt_m_batt_lang__ast_AnonFnExpr {
    batt_m_util__diag_Pos pos;
    bool is_arena;
    batt_m_batt_lang__ast_Signature sig;
    const batt_m_batt_lang__ast_Block *body;
};
typedef enum batt_m_batt_lang__ast_EffectItem_tag : int32_t {
    batt_m_batt_lang__ast_EffectItem_tag_Effect = 0,
    batt_m_batt_lang__ast_EffectItem_tag_RefinedType = 1,
    batt_m_batt_lang__ast_EffectItem_tag_FnShape = 2,
    batt_m_batt_lang__ast_EffectItem_tag_Struct = 3,
    batt_m_batt_lang__ast_EffectItem_tag_Enum = 4,
    batt_m_batt_lang__ast_EffectItem_tag_Operation = 5,
    batt_m_batt_lang__ast_EffectItem_tag_ExternC = 6,
} batt_m_batt_lang__ast_EffectItem_tag;
struct batt_m_batt_lang__ast_EffectItem {
    batt_m_batt_lang__ast_EffectItem_tag tag;
    union {
        batt_m_batt_lang__ast_EffectDecl Effect;
        batt_m_batt_lang__ast_RefinedTypeDecl RefinedType;
        batt_m_batt_lang__ast_FnShapeDecl FnShape;
        batt_m_batt_lang__ast_StructDecl Struct;
        batt_m_batt_lang__ast_EnumDecl Enum;
        batt_m_batt_lang__ast_OperationDecl Operation;
        batt_m_batt_lang__ast_ExternCDecl ExternC;
    } data;
};
typedef enum batt_m_batt_lang__ast_AssignTarget_tag : int32_t {
    batt_m_batt_lang__ast_AssignTarget_tag_Var = 0,
    batt_m_batt_lang__ast_AssignTarget_tag_Deref = 1,
    batt_m_batt_lang__ast_AssignTarget_tag_Index = 2,
    batt_m_batt_lang__ast_AssignTarget_tag_PtrField = 3,
    batt_m_batt_lang__ast_AssignTarget_tag_Chain = 4,
} batt_m_batt_lang__ast_AssignTarget_tag;
struct batt_m_batt_lang__ast_AssignTarget {
    batt_m_batt_lang__ast_AssignTarget_tag tag;
    union {
        batt_slice_text Var;
        const batt_m_batt_lang__ast_Expr *Deref;
        batt_m_batt_lang__ast_IndexTarget Index;
        batt_m_batt_lang__ast_PtrFieldTarget PtrField;
        const batt_m_batt_lang__ast_Expr *Chain;
    } data;
};
typedef enum batt_m_batt_lang__ast_Expr_tag : int32_t {
    batt_m_batt_lang__ast_Expr_tag_Ident = 0,
    batt_m_batt_lang__ast_Expr_tag_Result = 1,
    batt_m_batt_lang__ast_Expr_tag_SelfExpr = 2,
    batt_m_batt_lang__ast_Expr_tag_NoneLit = 3,
    batt_m_batt_lang__ast_Expr_tag_Int = 4,
    batt_m_batt_lang__ast_Expr_tag_Byte = 5,
    batt_m_batt_lang__ast_Expr_tag_Bool = 6,
    batt_m_batt_lang__ast_Expr_tag_String = 7,
    batt_m_batt_lang__ast_Expr_tag_Interp = 8,
    batt_m_batt_lang__ast_Expr_tag_Embed = 9,
    batt_m_batt_lang__ast_Expr_tag_StructLit = 10,
    batt_m_batt_lang__ast_Expr_tag_Paren = 11,
    batt_m_batt_lang__ast_Expr_tag_Deref = 12,
    batt_m_batt_lang__ast_Expr_tag_Unary = 13,
    batt_m_batt_lang__ast_Expr_tag_New = 14,
    batt_m_batt_lang__ast_Expr_tag_NewSlice = 15,
    batt_m_batt_lang__ast_Expr_tag_Index = 16,
    batt_m_batt_lang__ast_Expr_tag_Slice = 17,
    batt_m_batt_lang__ast_Expr_tag_Binary = 18,
    batt_m_batt_lang__ast_Expr_tag_OrElse = 19,
    batt_m_batt_lang__ast_Expr_tag_Selector = 20,
    batt_m_batt_lang__ast_Expr_tag_Call = 21,
    batt_m_batt_lang__ast_Expr_tag_AnonFn = 22,
} batt_m_batt_lang__ast_Expr_tag;
struct batt_m_batt_lang__ast_Expr {
    batt_m_batt_lang__ast_Expr_tag tag;
    union {
        batt_m_batt_lang__ast_IdentExpr Ident;
        batt_m_util__diag_Pos Result;
        batt_m_util__diag_Pos SelfExpr;
        batt_m_util__diag_Pos NoneLit;
        batt_m_batt_lang__ast_IntLit Int;
        batt_m_batt_lang__ast_ByteLit Byte;
        batt_m_batt_lang__ast_BoolLit Bool;
        batt_m_batt_lang__ast_StringLit String;
        batt_m_batt_lang__ast_InterpExpr Interp;
        batt_m_batt_lang__ast_EmbedExpr Embed;
        batt_m_batt_lang__ast_StructLit StructLit;
        batt_m_batt_lang__ast_ParenExpr Paren;
        batt_m_batt_lang__ast_DerefExpr Deref;
        batt_m_batt_lang__ast_UnaryExpr Unary;
        batt_m_batt_lang__ast_NewExpr New;
        batt_m_batt_lang__ast_NewSliceExpr NewSlice;
        batt_m_batt_lang__ast_IndexExpr Index;
        batt_m_batt_lang__ast_SliceExpr Slice;
        batt_m_batt_lang__ast_BinaryExpr Binary;
        batt_m_batt_lang__ast_OrElseExpr OrElse;
        batt_m_batt_lang__ast_SelectorExpr Selector;
        batt_m_batt_lang__ast_CallExpr Call;
        batt_m_batt_lang__ast_AnonFnExpr AnonFn;
    } data;
};
struct batt_m_batt_lang__ast_AssignStmt {
    batt_m_util__diag_Pos pos;
    batt_m_batt_lang__ast_AssignTarget target;
    const batt_m_batt_lang__ast_Expr *value;
};
typedef enum batt_m_batt_lang__ast_Stmt_tag : int32_t {
    batt_m_batt_lang__ast_Stmt_tag_Let = 0,
    batt_m_batt_lang__ast_Stmt_tag_LetElse = 1,
    batt_m_batt_lang__ast_Stmt_tag_Assign = 2,
    batt_m_batt_lang__ast_Stmt_tag_If = 3,
    batt_m_batt_lang__ast_Stmt_tag_IfLet = 4,
    batt_m_batt_lang__ast_Stmt_tag_While = 5,
    batt_m_batt_lang__ast_Stmt_tag_For = 6,
    batt_m_batt_lang__ast_Stmt_tag_Match = 7,
    batt_m_batt_lang__ast_Stmt_tag_Break = 8,
    batt_m_batt_lang__ast_Stmt_tag_Continue = 9,
    batt_m_batt_lang__ast_Stmt_tag_Call = 10,
    batt_m_batt_lang__ast_Stmt_tag_Return = 11,
    batt_m_batt_lang__ast_Stmt_tag_Assert = 12,
} batt_m_batt_lang__ast_Stmt_tag;
struct batt_m_batt_lang__ast_Stmt {
    batt_m_batt_lang__ast_Stmt_tag tag;
    union {
        batt_m_batt_lang__ast_LetStmt Let;
        batt_m_batt_lang__ast_LetElseStmt LetElse;
        batt_m_batt_lang__ast_AssignStmt Assign;
        batt_m_batt_lang__ast_IfStmt If;
        batt_m_batt_lang__ast_IfLetStmt IfLet;
        batt_m_batt_lang__ast_WhileStmt While;
        batt_m_batt_lang__ast_ForStmt For;
        batt_m_batt_lang__ast_MatchStmt Match;
        batt_m_util__diag_Pos Break;
        batt_m_util__diag_Pos Continue;
        batt_m_batt_lang__ast_CallStmt Call;
        batt_m_batt_lang__ast_ReturnStmt Return;
        batt_m_batt_lang__ast_AssertStmt Assert;
    } data;
};
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_TypeExpr, batt_m_batt_lang__ast_TypeExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_Param, batt_m_batt_lang__ast_Param)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_Signature, batt_m_batt_lang__ast_Signature)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_ContractClause, batt_m_batt_lang__ast_ContractClause)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_TypeParamDecl, batt_m_batt_lang__ast_TypeParamDecl)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_WhenUnmut, batt_m_batt_lang__ast_WhenUnmut)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_UseTypeArg, batt_m_batt_lang__ast_UseTypeArg)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_UseDecl, batt_m_batt_lang__ast_UseDecl)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_FieldDecl, batt_m_batt_lang__ast_FieldDecl)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_StructDecl, batt_m_batt_lang__ast_StructDecl)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_Enumerator, batt_m_batt_lang__ast_Enumerator)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_EnumDecl, batt_m_batt_lang__ast_EnumDecl)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_RefinedTypeDecl, batt_m_batt_lang__ast_RefinedTypeDecl)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_FnShapeDecl, batt_m_batt_lang__ast_FnShapeDecl)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_FuncSigDecl, batt_m_batt_lang__ast_FuncSigDecl)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_FuncDecl, batt_m_batt_lang__ast_FuncDecl)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_HeaderFile, batt_m_batt_lang__ast_HeaderFile)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_TestDecl, batt_m_batt_lang__ast_TestDecl)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_SourceFile, batt_m_batt_lang__ast_SourceFile)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_EffectDecl, batt_m_batt_lang__ast_EffectDecl)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_ExternCDecl, batt_m_batt_lang__ast_ExternCDecl)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_EntryDecl, batt_m_batt_lang__ast_EntryDecl)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_OperationDecl, batt_m_batt_lang__ast_OperationDecl)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_EffectFile, batt_m_batt_lang__ast_EffectFile)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_PlatformFile, batt_m_batt_lang__ast_PlatformFile)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_Block, batt_m_batt_lang__ast_Block)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_LetStmt, batt_m_batt_lang__ast_LetStmt)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_PtrFieldTarget, batt_m_batt_lang__ast_PtrFieldTarget)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_IndexTarget, batt_m_batt_lang__ast_IndexTarget)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_AssignStmt, batt_m_batt_lang__ast_AssignStmt)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_IfStmt, batt_m_batt_lang__ast_IfStmt)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_IfLetStmt, batt_m_batt_lang__ast_IfLetStmt)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_LetElseStmt, batt_m_batt_lang__ast_LetElseStmt)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_WhileStmt, batt_m_batt_lang__ast_WhileStmt)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_ForStmt, batt_m_batt_lang__ast_ForStmt)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_MatchPattern, batt_m_batt_lang__ast_MatchPattern)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_MatchArm, batt_m_batt_lang__ast_MatchArm)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_MatchStmt, batt_m_batt_lang__ast_MatchStmt)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_CallStmt, batt_m_batt_lang__ast_CallStmt)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_ReturnStmt, batt_m_batt_lang__ast_ReturnStmt)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_AssertStmt, batt_m_batt_lang__ast_AssertStmt)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_IdentExpr, batt_m_batt_lang__ast_IdentExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_IntLit, batt_m_batt_lang__ast_IntLit)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_ByteLit, batt_m_batt_lang__ast_ByteLit)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_BoolLit, batt_m_batt_lang__ast_BoolLit)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_StringLit, batt_m_batt_lang__ast_StringLit)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_InterpExpr, batt_m_batt_lang__ast_InterpExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_FieldInit, batt_m_batt_lang__ast_FieldInit)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_StructLit, batt_m_batt_lang__ast_StructLit)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_ParenExpr, batt_m_batt_lang__ast_ParenExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_DerefExpr, batt_m_batt_lang__ast_DerefExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_UnaryExpr, batt_m_batt_lang__ast_UnaryExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_NewExpr, batt_m_batt_lang__ast_NewExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_NewSliceExpr, batt_m_batt_lang__ast_NewSliceExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_IndexExpr, batt_m_batt_lang__ast_IndexExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_SliceExpr, batt_m_batt_lang__ast_SliceExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_BinaryExpr, batt_m_batt_lang__ast_BinaryExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_SelectorExpr, batt_m_batt_lang__ast_SelectorExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_CallArg, batt_m_batt_lang__ast_CallArg)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_CallExpr, batt_m_batt_lang__ast_CallExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_EmbedExpr, batt_m_batt_lang__ast_EmbedExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_OrElseExpr, batt_m_batt_lang__ast_OrElseExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_AnonFnExpr, batt_m_batt_lang__ast_AnonFnExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_OptTypeExpr, batt_m_batt_lang__ast_OptTypeExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_TestKind, batt_m_batt_lang__ast_TestKind)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_EffectItem, batt_m_batt_lang__ast_EffectItem)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_AssignTarget, batt_m_batt_lang__ast_AssignTarget)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_ElseBranch, batt_m_batt_lang__ast_ElseBranch)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_Stmt, batt_m_batt_lang__ast_Stmt)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_OptExpr, batt_m_batt_lang__ast_OptExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__ast_Expr, batt_m_batt_lang__ast_Expr)

#ifndef _BATT_OPT_ptr_m_batt_lang__ast_Expr
#define _BATT_OPT_ptr_m_batt_lang__ast_Expr
typedef struct batt_opt_ptr_m_batt_lang__ast_Expr { bool ok; const batt_m_batt_lang__ast_Expr *value; } batt_opt_ptr_m_batt_lang__ast_Expr;
#endif

extern batt_m_util__diag_Pos batt_m_batt_lang__ast_expr_pos(batt_arena *arena, batt_m_batt_lang__ast_Expr e);
extern int64_t batt_m_batt_lang__ast_chain_len(batt_arena *arena, const batt_m_batt_lang__ast_Expr *e);
extern const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__ast_chain_at(batt_arena *arena, const batt_m_batt_lang__ast_Expr *e, int64_t n);
extern batt_opt_ptr_m_batt_lang__ast_Expr batt_m_batt_lang__ast_field_owner(batt_arena *arena, const batt_m_batt_lang__ast_Expr *e);
extern batt_slice_m_batt_lang__ast_OrElseExpr batt_m_batt_lang__ast_or_chain(batt_arena *arena, batt_m_batt_lang__ast_OrElseExpr e);
extern batt_m_util__diag_Pos batt_m_batt_lang__ast_stmt_pos(batt_arena *arena, batt_m_batt_lang__ast_Stmt s);

#ifdef BATT_NO_CONTRACTS
static inline const batt_m_batt_lang__ast_Expr * _batt_call_fn_batt_m_batt_lang__ast_chain_at(batt_arena *arena, const batt_m_batt_lang__ast_Expr *e, int64_t n, const char *, int) {
    return batt_m_batt_lang__ast_chain_at(arena, e, n);
}
#else
static inline const batt_m_batt_lang__ast_Expr * _batt_call_fn_batt_m_batt_lang__ast_chain_at(batt_arena *arena, const batt_m_batt_lang__ast_Expr *e, int64_t n, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((n >= INT64_C(0)), "requires failed: chain_at", _batt_file, _batt_line);
    return batt_m_batt_lang__ast_chain_at(arena, e, n);
}
#endif

