#include "_batt_plat.h"
#include "mod_parser.h"
#include "mod_ast.h"
#include "mod_diag.h"
#include "mod_lexer.h"
#include "mod_strbuf.h"
#include "mod_token.h"

typedef struct batt_m_parser_Parser batt_m_parser_Parser;
typedef struct batt_m_parser_TypeRef batt_m_parser_TypeRef;
BATT_DECLARE_SLICE(m_parser_Parser, batt_m_parser_Parser)
BATT_DECLARE_SLICE(m_parser_TypeRef, batt_m_parser_TypeRef)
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
static batt_slice_m_ast_UseTypeArg batt_m_parser_Parser_parse_use_type_args(batt_arena *arena, batt_m_parser_Parser *self);
static batt_slice_m_ast_UseDecl batt_m_parser_Parser_parse_use_decls(batt_arena *arena, batt_m_parser_Parser *self);
static batt_slice_m_ast_TypeParamDecl batt_m_parser_Parser_parse_type_param_decls(batt_arena *arena, batt_m_parser_Parser *self);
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
static batt_m_ast_Stmt batt_m_parser_Parser_parse_for_stmt(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_MatchPattern batt_m_parser_Parser_parse_match_pattern(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_MatchArm batt_m_parser_Parser_parse_match_arm(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_Stmt batt_m_parser_Parser_parse_match_stmt(batt_arena *arena, batt_m_parser_Parser *self);
static batt_m_ast_Stmt batt_m_parser_Parser_parse_stmt(batt_arena *arena, batt_m_parser_Parser *self);

#ifndef _BATT_OP_get_m_token_Token
#define _BATT_OP_get_m_token_Token
BATT_DEFINE_SLICE_GET(m_token_Token, batt_m_token_Token)
#endif
#ifndef _BATT_OP_new_fill_m_ast_Param
#define _BATT_OP_new_fill_m_ast_Param
BATT_DEFINE_NEW_SLICE_FILL(m_ast_Param, batt_m_ast_Param)
#endif
#ifndef _BATT_OP_mut_get_m_ast_Param
#define _BATT_OP_mut_get_m_ast_Param
BATT_DEFINE_MUT_SLICE_GET(m_ast_Param, batt_m_ast_Param)
#endif
#ifndef _BATT_OP_mut_set_m_ast_Param
#define _BATT_OP_mut_set_m_ast_Param
BATT_DEFINE_MUT_SLICE_SET(m_ast_Param, batt_m_ast_Param)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_Param
#define _BATT_OP_mut_sub_m_ast_Param
BATT_DEFINE_MUT_SLICE_SUB(m_ast_Param, batt_m_ast_Param)
#endif
#ifndef _BATT_OP_as_ro_m_ast_Param
#define _BATT_OP_as_ro_m_ast_Param
BATT_DEFINE_SLICE_AS_RO(m_ast_Param, batt_m_ast_Param)
#endif
#ifndef _BATT_OP_new_fill_m_ast_ContractClause
#define _BATT_OP_new_fill_m_ast_ContractClause
BATT_DEFINE_NEW_SLICE_FILL(m_ast_ContractClause, batt_m_ast_ContractClause)
#endif
#ifndef _BATT_OP_mut_get_m_ast_ContractClause
#define _BATT_OP_mut_get_m_ast_ContractClause
BATT_DEFINE_MUT_SLICE_GET(m_ast_ContractClause, batt_m_ast_ContractClause)
#endif
#ifndef _BATT_OP_mut_set_m_ast_ContractClause
#define _BATT_OP_mut_set_m_ast_ContractClause
BATT_DEFINE_MUT_SLICE_SET(m_ast_ContractClause, batt_m_ast_ContractClause)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_ContractClause
#define _BATT_OP_mut_sub_m_ast_ContractClause
BATT_DEFINE_MUT_SLICE_SUB(m_ast_ContractClause, batt_m_ast_ContractClause)
#endif
#ifndef _BATT_OP_as_ro_m_ast_ContractClause
#define _BATT_OP_as_ro_m_ast_ContractClause
BATT_DEFINE_SLICE_AS_RO(m_ast_ContractClause, batt_m_ast_ContractClause)
#endif
#ifndef _BATT_OP_new_fill_m_ast_UseTypeArg
#define _BATT_OP_new_fill_m_ast_UseTypeArg
BATT_DEFINE_NEW_SLICE_FILL(m_ast_UseTypeArg, batt_m_ast_UseTypeArg)
#endif
#ifndef _BATT_OP_mut_get_m_ast_UseTypeArg
#define _BATT_OP_mut_get_m_ast_UseTypeArg
BATT_DEFINE_MUT_SLICE_GET(m_ast_UseTypeArg, batt_m_ast_UseTypeArg)
#endif
#ifndef _BATT_OP_mut_set_m_ast_UseTypeArg
#define _BATT_OP_mut_set_m_ast_UseTypeArg
BATT_DEFINE_MUT_SLICE_SET(m_ast_UseTypeArg, batt_m_ast_UseTypeArg)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_UseTypeArg
#define _BATT_OP_mut_sub_m_ast_UseTypeArg
BATT_DEFINE_MUT_SLICE_SUB(m_ast_UseTypeArg, batt_m_ast_UseTypeArg)
#endif
#ifndef _BATT_OP_as_ro_m_ast_UseTypeArg
#define _BATT_OP_as_ro_m_ast_UseTypeArg
BATT_DEFINE_SLICE_AS_RO(m_ast_UseTypeArg, batt_m_ast_UseTypeArg)
#endif
#ifndef _BATT_OP_new_fill_m_ast_UseDecl
#define _BATT_OP_new_fill_m_ast_UseDecl
BATT_DEFINE_NEW_SLICE_FILL(m_ast_UseDecl, batt_m_ast_UseDecl)
#endif
#ifndef _BATT_OP_mut_get_m_ast_UseDecl
#define _BATT_OP_mut_get_m_ast_UseDecl
BATT_DEFINE_MUT_SLICE_GET(m_ast_UseDecl, batt_m_ast_UseDecl)
#endif
#ifndef _BATT_OP_mut_set_m_ast_UseDecl
#define _BATT_OP_mut_set_m_ast_UseDecl
BATT_DEFINE_MUT_SLICE_SET(m_ast_UseDecl, batt_m_ast_UseDecl)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_UseDecl
#define _BATT_OP_mut_sub_m_ast_UseDecl
BATT_DEFINE_MUT_SLICE_SUB(m_ast_UseDecl, batt_m_ast_UseDecl)
#endif
#ifndef _BATT_OP_as_ro_m_ast_UseDecl
#define _BATT_OP_as_ro_m_ast_UseDecl
BATT_DEFINE_SLICE_AS_RO(m_ast_UseDecl, batt_m_ast_UseDecl)
#endif
#ifndef _BATT_OP_new_fill_m_ast_TypeParamDecl
#define _BATT_OP_new_fill_m_ast_TypeParamDecl
BATT_DEFINE_NEW_SLICE_FILL(m_ast_TypeParamDecl, batt_m_ast_TypeParamDecl)
#endif
#ifndef _BATT_OP_mut_get_m_ast_TypeParamDecl
#define _BATT_OP_mut_get_m_ast_TypeParamDecl
BATT_DEFINE_MUT_SLICE_GET(m_ast_TypeParamDecl, batt_m_ast_TypeParamDecl)
#endif
#ifndef _BATT_OP_mut_set_m_ast_TypeParamDecl
#define _BATT_OP_mut_set_m_ast_TypeParamDecl
BATT_DEFINE_MUT_SLICE_SET(m_ast_TypeParamDecl, batt_m_ast_TypeParamDecl)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_TypeParamDecl
#define _BATT_OP_mut_sub_m_ast_TypeParamDecl
BATT_DEFINE_MUT_SLICE_SUB(m_ast_TypeParamDecl, batt_m_ast_TypeParamDecl)
#endif
#ifndef _BATT_OP_as_ro_m_ast_TypeParamDecl
#define _BATT_OP_as_ro_m_ast_TypeParamDecl
BATT_DEFINE_SLICE_AS_RO(m_ast_TypeParamDecl, batt_m_ast_TypeParamDecl)
#endif
#ifndef _BATT_OP_new_fill_m_ast_FieldDecl
#define _BATT_OP_new_fill_m_ast_FieldDecl
BATT_DEFINE_NEW_SLICE_FILL(m_ast_FieldDecl, batt_m_ast_FieldDecl)
#endif
#ifndef _BATT_OP_mut_get_m_ast_FieldDecl
#define _BATT_OP_mut_get_m_ast_FieldDecl
BATT_DEFINE_MUT_SLICE_GET(m_ast_FieldDecl, batt_m_ast_FieldDecl)
#endif
#ifndef _BATT_OP_mut_set_m_ast_FieldDecl
#define _BATT_OP_mut_set_m_ast_FieldDecl
BATT_DEFINE_MUT_SLICE_SET(m_ast_FieldDecl, batt_m_ast_FieldDecl)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_FieldDecl
#define _BATT_OP_mut_sub_m_ast_FieldDecl
BATT_DEFINE_MUT_SLICE_SUB(m_ast_FieldDecl, batt_m_ast_FieldDecl)
#endif
#ifndef _BATT_OP_as_ro_m_ast_FieldDecl
#define _BATT_OP_as_ro_m_ast_FieldDecl
BATT_DEFINE_SLICE_AS_RO(m_ast_FieldDecl, batt_m_ast_FieldDecl)
#endif
#ifndef _BATT_OP_new_fill_m_ast_Enumerator
#define _BATT_OP_new_fill_m_ast_Enumerator
BATT_DEFINE_NEW_SLICE_FILL(m_ast_Enumerator, batt_m_ast_Enumerator)
#endif
#ifndef _BATT_OP_mut_get_m_ast_Enumerator
#define _BATT_OP_mut_get_m_ast_Enumerator
BATT_DEFINE_MUT_SLICE_GET(m_ast_Enumerator, batt_m_ast_Enumerator)
#endif
#ifndef _BATT_OP_mut_set_m_ast_Enumerator
#define _BATT_OP_mut_set_m_ast_Enumerator
BATT_DEFINE_MUT_SLICE_SET(m_ast_Enumerator, batt_m_ast_Enumerator)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_Enumerator
#define _BATT_OP_mut_sub_m_ast_Enumerator
BATT_DEFINE_MUT_SLICE_SUB(m_ast_Enumerator, batt_m_ast_Enumerator)
#endif
#ifndef _BATT_OP_as_ro_m_ast_Enumerator
#define _BATT_OP_as_ro_m_ast_Enumerator
BATT_DEFINE_SLICE_AS_RO(m_ast_Enumerator, batt_m_ast_Enumerator)
#endif
#ifndef _BATT_OP_new_fill_m_ast_RefinedTypeDecl
#define _BATT_OP_new_fill_m_ast_RefinedTypeDecl
BATT_DEFINE_NEW_SLICE_FILL(m_ast_RefinedTypeDecl, batt_m_ast_RefinedTypeDecl)
#endif
#ifndef _BATT_OP_new_fill_m_ast_StructDecl
#define _BATT_OP_new_fill_m_ast_StructDecl
BATT_DEFINE_NEW_SLICE_FILL(m_ast_StructDecl, batt_m_ast_StructDecl)
#endif
#ifndef _BATT_OP_new_fill_m_ast_EnumDecl
#define _BATT_OP_new_fill_m_ast_EnumDecl
BATT_DEFINE_NEW_SLICE_FILL(m_ast_EnumDecl, batt_m_ast_EnumDecl)
#endif
#ifndef _BATT_OP_new_fill_m_ast_FuncSigDecl
#define _BATT_OP_new_fill_m_ast_FuncSigDecl
BATT_DEFINE_NEW_SLICE_FILL(m_ast_FuncSigDecl, batt_m_ast_FuncSigDecl)
#endif
#ifndef _BATT_OP_mut_get_m_ast_RefinedTypeDecl
#define _BATT_OP_mut_get_m_ast_RefinedTypeDecl
BATT_DEFINE_MUT_SLICE_GET(m_ast_RefinedTypeDecl, batt_m_ast_RefinedTypeDecl)
#endif
#ifndef _BATT_OP_mut_set_m_ast_RefinedTypeDecl
#define _BATT_OP_mut_set_m_ast_RefinedTypeDecl
BATT_DEFINE_MUT_SLICE_SET(m_ast_RefinedTypeDecl, batt_m_ast_RefinedTypeDecl)
#endif
#ifndef _BATT_OP_mut_get_m_ast_StructDecl
#define _BATT_OP_mut_get_m_ast_StructDecl
BATT_DEFINE_MUT_SLICE_GET(m_ast_StructDecl, batt_m_ast_StructDecl)
#endif
#ifndef _BATT_OP_mut_set_m_ast_StructDecl
#define _BATT_OP_mut_set_m_ast_StructDecl
BATT_DEFINE_MUT_SLICE_SET(m_ast_StructDecl, batt_m_ast_StructDecl)
#endif
#ifndef _BATT_OP_mut_get_m_ast_EnumDecl
#define _BATT_OP_mut_get_m_ast_EnumDecl
BATT_DEFINE_MUT_SLICE_GET(m_ast_EnumDecl, batt_m_ast_EnumDecl)
#endif
#ifndef _BATT_OP_mut_set_m_ast_EnumDecl
#define _BATT_OP_mut_set_m_ast_EnumDecl
BATT_DEFINE_MUT_SLICE_SET(m_ast_EnumDecl, batt_m_ast_EnumDecl)
#endif
#ifndef _BATT_OP_mut_get_m_ast_FuncSigDecl
#define _BATT_OP_mut_get_m_ast_FuncSigDecl
BATT_DEFINE_MUT_SLICE_GET(m_ast_FuncSigDecl, batt_m_ast_FuncSigDecl)
#endif
#ifndef _BATT_OP_mut_set_m_ast_FuncSigDecl
#define _BATT_OP_mut_set_m_ast_FuncSigDecl
BATT_DEFINE_MUT_SLICE_SET(m_ast_FuncSigDecl, batt_m_ast_FuncSigDecl)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_RefinedTypeDecl
#define _BATT_OP_mut_sub_m_ast_RefinedTypeDecl
BATT_DEFINE_MUT_SLICE_SUB(m_ast_RefinedTypeDecl, batt_m_ast_RefinedTypeDecl)
#endif
#ifndef _BATT_OP_as_ro_m_ast_RefinedTypeDecl
#define _BATT_OP_as_ro_m_ast_RefinedTypeDecl
BATT_DEFINE_SLICE_AS_RO(m_ast_RefinedTypeDecl, batt_m_ast_RefinedTypeDecl)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_StructDecl
#define _BATT_OP_mut_sub_m_ast_StructDecl
BATT_DEFINE_MUT_SLICE_SUB(m_ast_StructDecl, batt_m_ast_StructDecl)
#endif
#ifndef _BATT_OP_as_ro_m_ast_StructDecl
#define _BATT_OP_as_ro_m_ast_StructDecl
BATT_DEFINE_SLICE_AS_RO(m_ast_StructDecl, batt_m_ast_StructDecl)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_EnumDecl
#define _BATT_OP_mut_sub_m_ast_EnumDecl
BATT_DEFINE_MUT_SLICE_SUB(m_ast_EnumDecl, batt_m_ast_EnumDecl)
#endif
#ifndef _BATT_OP_as_ro_m_ast_EnumDecl
#define _BATT_OP_as_ro_m_ast_EnumDecl
BATT_DEFINE_SLICE_AS_RO(m_ast_EnumDecl, batt_m_ast_EnumDecl)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_FuncSigDecl
#define _BATT_OP_mut_sub_m_ast_FuncSigDecl
BATT_DEFINE_MUT_SLICE_SUB(m_ast_FuncSigDecl, batt_m_ast_FuncSigDecl)
#endif
#ifndef _BATT_OP_as_ro_m_ast_FuncSigDecl
#define _BATT_OP_as_ro_m_ast_FuncSigDecl
BATT_DEFINE_SLICE_AS_RO(m_ast_FuncSigDecl, batt_m_ast_FuncSigDecl)
#endif
#ifndef _BATT_OP_new_fill_m_ast_FuncDecl
#define _BATT_OP_new_fill_m_ast_FuncDecl
BATT_DEFINE_NEW_SLICE_FILL(m_ast_FuncDecl, batt_m_ast_FuncDecl)
#endif
#ifndef _BATT_OP_mut_get_m_ast_FuncDecl
#define _BATT_OP_mut_get_m_ast_FuncDecl
BATT_DEFINE_MUT_SLICE_GET(m_ast_FuncDecl, batt_m_ast_FuncDecl)
#endif
#ifndef _BATT_OP_mut_set_m_ast_FuncDecl
#define _BATT_OP_mut_set_m_ast_FuncDecl
BATT_DEFINE_MUT_SLICE_SET(m_ast_FuncDecl, batt_m_ast_FuncDecl)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_FuncDecl
#define _BATT_OP_mut_sub_m_ast_FuncDecl
BATT_DEFINE_MUT_SLICE_SUB(m_ast_FuncDecl, batt_m_ast_FuncDecl)
#endif
#ifndef _BATT_OP_as_ro_m_ast_FuncDecl
#define _BATT_OP_as_ro_m_ast_FuncDecl
BATT_DEFINE_SLICE_AS_RO(m_ast_FuncDecl, batt_m_ast_FuncDecl)
#endif
#ifndef _BATT_OP_new_fill_m_ast_PlatformDecl
#define _BATT_OP_new_fill_m_ast_PlatformDecl
BATT_DEFINE_NEW_SLICE_FILL(m_ast_PlatformDecl, batt_m_ast_PlatformDecl)
#endif
#ifndef _BATT_OP_mut_get_m_ast_PlatformDecl
#define _BATT_OP_mut_get_m_ast_PlatformDecl
BATT_DEFINE_MUT_SLICE_GET(m_ast_PlatformDecl, batt_m_ast_PlatformDecl)
#endif
#ifndef _BATT_OP_mut_set_m_ast_PlatformDecl
#define _BATT_OP_mut_set_m_ast_PlatformDecl
BATT_DEFINE_MUT_SLICE_SET(m_ast_PlatformDecl, batt_m_ast_PlatformDecl)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_PlatformDecl
#define _BATT_OP_mut_sub_m_ast_PlatformDecl
BATT_DEFINE_MUT_SLICE_SUB(m_ast_PlatformDecl, batt_m_ast_PlatformDecl)
#endif
#ifndef _BATT_OP_as_ro_m_ast_PlatformDecl
#define _BATT_OP_as_ro_m_ast_PlatformDecl
BATT_DEFINE_SLICE_AS_RO(m_ast_PlatformDecl, batt_m_ast_PlatformDecl)
#endif
#ifndef _BATT_OP_new_fill_m_ast_Expr
#define _BATT_OP_new_fill_m_ast_Expr
BATT_DEFINE_NEW_SLICE_FILL(m_ast_Expr, batt_m_ast_Expr)
#endif
#ifndef _BATT_OP_mut_get_m_ast_Expr
#define _BATT_OP_mut_get_m_ast_Expr
BATT_DEFINE_MUT_SLICE_GET(m_ast_Expr, batt_m_ast_Expr)
#endif
#ifndef _BATT_OP_mut_set_m_ast_Expr
#define _BATT_OP_mut_set_m_ast_Expr
BATT_DEFINE_MUT_SLICE_SET(m_ast_Expr, batt_m_ast_Expr)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_Expr
#define _BATT_OP_mut_sub_m_ast_Expr
BATT_DEFINE_MUT_SLICE_SUB(m_ast_Expr, batt_m_ast_Expr)
#endif
#ifndef _BATT_OP_as_ro_m_ast_Expr
#define _BATT_OP_as_ro_m_ast_Expr
BATT_DEFINE_SLICE_AS_RO(m_ast_Expr, batt_m_ast_Expr)
#endif
#ifndef _BATT_OP_new_fill_m_ast_FieldInit
#define _BATT_OP_new_fill_m_ast_FieldInit
BATT_DEFINE_NEW_SLICE_FILL(m_ast_FieldInit, batt_m_ast_FieldInit)
#endif
#ifndef _BATT_OP_mut_get_m_ast_FieldInit
#define _BATT_OP_mut_get_m_ast_FieldInit
BATT_DEFINE_MUT_SLICE_GET(m_ast_FieldInit, batt_m_ast_FieldInit)
#endif
#ifndef _BATT_OP_mut_set_m_ast_FieldInit
#define _BATT_OP_mut_set_m_ast_FieldInit
BATT_DEFINE_MUT_SLICE_SET(m_ast_FieldInit, batt_m_ast_FieldInit)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_FieldInit
#define _BATT_OP_mut_sub_m_ast_FieldInit
BATT_DEFINE_MUT_SLICE_SUB(m_ast_FieldInit, batt_m_ast_FieldInit)
#endif
#ifndef _BATT_OP_as_ro_m_ast_FieldInit
#define _BATT_OP_as_ro_m_ast_FieldInit
BATT_DEFINE_SLICE_AS_RO(m_ast_FieldInit, batt_m_ast_FieldInit)
#endif
#ifndef _BATT_OP_new_fill_m_ast_CallArg
#define _BATT_OP_new_fill_m_ast_CallArg
BATT_DEFINE_NEW_SLICE_FILL(m_ast_CallArg, batt_m_ast_CallArg)
#endif
#ifndef _BATT_OP_mut_get_m_ast_CallArg
#define _BATT_OP_mut_get_m_ast_CallArg
BATT_DEFINE_MUT_SLICE_GET(m_ast_CallArg, batt_m_ast_CallArg)
#endif
#ifndef _BATT_OP_mut_set_m_ast_CallArg
#define _BATT_OP_mut_set_m_ast_CallArg
BATT_DEFINE_MUT_SLICE_SET(m_ast_CallArg, batt_m_ast_CallArg)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_CallArg
#define _BATT_OP_mut_sub_m_ast_CallArg
BATT_DEFINE_MUT_SLICE_SUB(m_ast_CallArg, batt_m_ast_CallArg)
#endif
#ifndef _BATT_OP_as_ro_m_ast_CallArg
#define _BATT_OP_as_ro_m_ast_CallArg
BATT_DEFINE_SLICE_AS_RO(m_ast_CallArg, batt_m_ast_CallArg)
#endif
#ifndef _BATT_OP_new_fill_m_ast_Stmt
#define _BATT_OP_new_fill_m_ast_Stmt
BATT_DEFINE_NEW_SLICE_FILL(m_ast_Stmt, batt_m_ast_Stmt)
#endif
#ifndef _BATT_OP_mut_set_m_ast_Stmt
#define _BATT_OP_mut_set_m_ast_Stmt
BATT_DEFINE_MUT_SLICE_SET(m_ast_Stmt, batt_m_ast_Stmt)
#endif
#ifndef _BATT_OP_mut_get_m_ast_Stmt
#define _BATT_OP_mut_get_m_ast_Stmt
BATT_DEFINE_MUT_SLICE_GET(m_ast_Stmt, batt_m_ast_Stmt)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_Stmt
#define _BATT_OP_mut_sub_m_ast_Stmt
BATT_DEFINE_MUT_SLICE_SUB(m_ast_Stmt, batt_m_ast_Stmt)
#endif
#ifndef _BATT_OP_as_ro_m_ast_Stmt
#define _BATT_OP_as_ro_m_ast_Stmt
BATT_DEFINE_SLICE_AS_RO(m_ast_Stmt, batt_m_ast_Stmt)
#endif
#ifndef _BATT_OP_new_fill_m_ast_MatchArm
#define _BATT_OP_new_fill_m_ast_MatchArm
BATT_DEFINE_NEW_SLICE_FILL(m_ast_MatchArm, batt_m_ast_MatchArm)
#endif
#ifndef _BATT_OP_mut_get_m_ast_MatchArm
#define _BATT_OP_mut_get_m_ast_MatchArm
BATT_DEFINE_MUT_SLICE_GET(m_ast_MatchArm, batt_m_ast_MatchArm)
#endif
#ifndef _BATT_OP_mut_set_m_ast_MatchArm
#define _BATT_OP_mut_set_m_ast_MatchArm
BATT_DEFINE_MUT_SLICE_SET(m_ast_MatchArm, batt_m_ast_MatchArm)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_MatchArm
#define _BATT_OP_mut_sub_m_ast_MatchArm
BATT_DEFINE_MUT_SLICE_SUB(m_ast_MatchArm, batt_m_ast_MatchArm)
#endif
#ifndef _BATT_OP_as_ro_m_ast_MatchArm
#define _BATT_OP_as_ro_m_ast_MatchArm
BATT_DEFINE_SLICE_AS_RO(m_ast_MatchArm, batt_m_ast_MatchArm)
#endif
#ifndef _BATT_OP_new_fill_m_ast_MatchPattern
#define _BATT_OP_new_fill_m_ast_MatchPattern
BATT_DEFINE_NEW_SLICE_FILL(m_ast_MatchPattern, batt_m_ast_MatchPattern)
#endif
#ifndef _BATT_OP_mut_get_m_ast_MatchPattern
#define _BATT_OP_mut_get_m_ast_MatchPattern
BATT_DEFINE_MUT_SLICE_GET(m_ast_MatchPattern, batt_m_ast_MatchPattern)
#endif
#ifndef _BATT_OP_mut_set_m_ast_MatchPattern
#define _BATT_OP_mut_set_m_ast_MatchPattern
BATT_DEFINE_MUT_SLICE_SET(m_ast_MatchPattern, batt_m_ast_MatchPattern)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_MatchPattern
#define _BATT_OP_mut_sub_m_ast_MatchPattern
BATT_DEFINE_MUT_SLICE_SUB(m_ast_MatchPattern, batt_m_ast_MatchPattern)
#endif
#ifndef _BATT_OP_as_ro_m_ast_MatchPattern
#define _BATT_OP_as_ro_m_ast_MatchPattern
BATT_DEFINE_SLICE_AS_RO(m_ast_MatchPattern, batt_m_ast_MatchPattern)
#endif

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

batt_m_parser_ParseSourceResult batt_m_parser_parse_source(batt_arena *arena, batt_text filename, batt_text src) {
    (void)arena;
    {
        batt_m_lexer_LexResult _batt_m_0 = batt_m_lexer_lex(arena, filename, src);
        switch (_batt_m_0.tag) {
        case batt_m_lexer_LexResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_0.data.Err;
            return ((batt_m_parser_ParseSourceResult){ .tag = batt_m_parser_ParseSourceResult_tag_Err, .data = { .Err = d } });
        }
        case batt_m_lexer_LexResult_tag_Ok: {
            batt_slice_m_token_Token toks = _batt_m_0.data.Ok;
            batt_m_parser_Parser p = batt_m_parser_fn_make_parser(arena, toks);
            batt_m_ast_SourceFile sf = batt_m_parser_Parser_parse_source_file(arena, &(p), filename);
            if (p.has_err) {
                return ((batt_m_parser_ParseSourceResult){ .tag = batt_m_parser_ParseSourceResult_tag_Err, .data = { .Err = (p.err) } });
            }
            return ((batt_m_parser_ParseSourceResult){ .tag = batt_m_parser_ParseSourceResult_tag_Ok, .data = { .Ok = sf } });
        }
        }
    }
}

batt_m_parser_ParseHeaderResult batt_m_parser_parse_header(batt_arena *arena, batt_text filename, batt_text src) {
    (void)arena;
    {
        batt_m_lexer_LexResult _batt_m_1 = batt_m_lexer_lex(arena, filename, src);
        switch (_batt_m_1.tag) {
        case batt_m_lexer_LexResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_1.data.Err;
            return ((batt_m_parser_ParseHeaderResult){ .tag = batt_m_parser_ParseHeaderResult_tag_Err, .data = { .Err = d } });
        }
        case batt_m_lexer_LexResult_tag_Ok: {
            batt_slice_m_token_Token toks = _batt_m_1.data.Ok;
            batt_m_parser_Parser p = batt_m_parser_fn_make_parser(arena, toks);
            batt_m_ast_HeaderFile hf = batt_m_parser_Parser_parse_header_file(arena, &(p), filename);
            if (p.has_err) {
                return ((batt_m_parser_ParseHeaderResult){ .tag = batt_m_parser_ParseHeaderResult_tag_Err, .data = { .Err = (p.err) } });
            }
            return ((batt_m_parser_ParseHeaderResult){ .tag = batt_m_parser_ParseHeaderResult_tag_Ok, .data = { .Ok = hf } });
        }
        }
    }
}

batt_m_parser_ParsePlatformResult batt_m_parser_parse_platform(batt_arena *arena, batt_text filename, batt_text src) {
    (void)arena;
    {
        batt_m_lexer_LexResult _batt_m_2 = batt_m_lexer_lex(arena, filename, src);
        switch (_batt_m_2.tag) {
        case batt_m_lexer_LexResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_2.data.Err;
            return ((batt_m_parser_ParsePlatformResult){ .tag = batt_m_parser_ParsePlatformResult_tag_Err, .data = { .Err = d } });
        }
        case batt_m_lexer_LexResult_tag_Ok: {
            batt_slice_m_token_Token toks = _batt_m_2.data.Ok;
            batt_m_parser_Parser p = batt_m_parser_fn_make_parser(arena, toks);
            batt_m_ast_PlatformFile pf = batt_m_parser_Parser_parse_platform_file(arena, &(p), filename);
            if (p.has_err) {
                return ((batt_m_parser_ParsePlatformResult){ .tag = batt_m_parser_ParsePlatformResult_tag_Err, .data = { .Err = (p.err) } });
            }
            return ((batt_m_parser_ParsePlatformResult){ .tag = batt_m_parser_ParsePlatformResult_tag_Ok, .data = { .Ok = pf } });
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
        batt_m_ast_Param prm = batt_m_parser_Parser_parse_param(arena, self);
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
        _batt_mut_slice_set_m_ast_Param(items, count, prm, __FILE__, __LINE__);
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

static batt_slice_m_ast_UseTypeArg batt_m_parser_Parser_parse_use_type_args(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_diag_Pos zpos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0));
    batt_m_ast_TypeExpr dummy_te = ((batt_m_ast_TypeExpr){ .pos = zpos, .is_mut = false, .is_ptr = false, .is_slice = false, .module_name = BATT_TEXT(""), .name = BATT_TEXT("") });
    batt_m_ast_UseTypeArg dummy = ((batt_m_ast_UseTypeArg){ .pos = zpos, .param_name = BATT_TEXT(""), .typ = dummy_te });
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_LParen);
    int64_t cap = INT64_C(4);
    batt_mut_slice_m_ast_UseTypeArg items = _batt_new_slice_fill_m_ast_UseTypeArg(arena, dummy, cap, __FILE__, __LINE__);
    int64_t count = INT64_C(0);
    while (((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) != batt_m_token_Kind_RParen)) && ((batt_m_parser_Parser_cur(arena, self).kind) != batt_m_token_Kind_Eof)) {
        batt_m_token_Token ptok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
        batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Assign);
        batt_m_ast_TypeExpr te = batt_m_parser_Parser_parse_type(arena, self);
        if (self->has_err) {
            batt_slice_m_ast_UseTypeArg empty = ((batt_slice_m_ast_UseTypeArg){ .ptr = NULL, .len = 0 });
            return empty;
        }
        if (count == cap) {
            int64_t nc = batt_mul_i64(cap, INT64_C(2));
            batt_mut_slice_m_ast_UseTypeArg ni = _batt_new_slice_fill_m_ast_UseTypeArg(arena, dummy, nc, __FILE__, __LINE__);
            int64_t i = INT64_C(0);
            while (i < count) {
                _batt_mut_slice_set_m_ast_UseTypeArg(ni, i, _batt_mut_slice_get_m_ast_UseTypeArg(items, i, __FILE__, __LINE__), __FILE__, __LINE__);
                i = batt_add_i64(i, INT64_C(1));
            }
            items = ni;
            cap = nc;
        }
        _batt_mut_slice_set_m_ast_UseTypeArg(items, count, ((batt_m_ast_UseTypeArg){ .pos = (ptok.pos), .param_name = (ptok.lit), .typ = te }), __FILE__, __LINE__);
        count = batt_add_i64(count, INT64_C(1));
        if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Comma) {
            batt_m_parser_Parser_next(arena, self);
        } else {
            break;
        }
    }
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RParen);
    return _batt_as_ro_slice_m_ast_UseTypeArg(_batt_mut_slice_sub_m_ast_UseTypeArg(items, INT64_C(0), true, count, __FILE__, __LINE__));
}

static batt_slice_m_ast_UseDecl batt_m_parser_Parser_parse_use_decls(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_slice_m_ast_UseTypeArg empty_args = ((batt_slice_m_ast_UseTypeArg){ .ptr = NULL, .len = 0 });
    batt_m_ast_UseDecl dummy = ((batt_m_ast_UseDecl){ .pos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), .pkg_name = BATT_TEXT(""), .name = BATT_TEXT(""), .args = empty_args, .alias = BATT_TEXT("") });
    int64_t cap = INT64_C(8);
    batt_mut_slice_m_ast_UseDecl items = _batt_new_slice_fill_m_ast_UseDecl(arena, dummy, cap, __FILE__, __LINE__);
    int64_t count = INT64_C(0);
    while ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Use) {
        batt_m_token_Token use_tok = batt_m_parser_Parser_next(arena, self);
        batt_m_token_Token first_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
        if (self->has_err) {
            batt_slice_m_ast_UseDecl empty = ((batt_slice_m_ast_UseDecl){ .ptr = NULL, .len = 0 });
            return empty;
        }
        batt_text pkg_name = BATT_TEXT("");
        batt_text mod_name = (first_tok.lit);
        if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Dot) {
            batt_m_parser_Parser_next(arena, self);
            batt_m_token_Token second_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
            if (self->has_err) {
                batt_slice_m_ast_UseDecl empty = ((batt_slice_m_ast_UseDecl){ .ptr = NULL, .len = 0 });
                return empty;
            }
            pkg_name = (first_tok.lit);
            mod_name = (second_tok.lit);
        }
        batt_slice_m_ast_UseTypeArg uargs = empty_args;
        if ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_LParen) {
            uargs = batt_m_parser_Parser_parse_use_type_args(arena, self);
            if (self->has_err) {
                batt_slice_m_ast_UseDecl empty = ((batt_slice_m_ast_UseDecl){ .ptr = NULL, .len = 0 });
                return empty;
            }
        }
        batt_text alias = mod_name;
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
        _batt_mut_slice_set_m_ast_UseDecl(items, count, ((batt_m_ast_UseDecl){ .pos = (use_tok.pos), .pkg_name = pkg_name, .name = mod_name, .args = uargs, .alias = alias }), __FILE__, __LINE__);
        count = batt_add_i64(count, INT64_C(1));
    }
    return _batt_as_ro_slice_m_ast_UseDecl(_batt_mut_slice_sub_m_ast_UseDecl(items, INT64_C(0), true, count, __FILE__, __LINE__));
}

static batt_slice_m_ast_TypeParamDecl batt_m_parser_Parser_parse_type_param_decls(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_ast_TypeParamDecl dummy = ((batt_m_ast_TypeParamDecl){ .pos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), .name = BATT_TEXT("") });
    int64_t cap = INT64_C(4);
    batt_mut_slice_m_ast_TypeParamDecl items = _batt_new_slice_fill_m_ast_TypeParamDecl(arena, dummy, cap, __FILE__, __LINE__);
    int64_t count = INT64_C(0);
    while ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Param) {
        batt_m_token_Token pt = batt_m_parser_Parser_next(arena, self);
        batt_m_token_Token nt = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
        batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Newline);
        if (self->has_err) {
            batt_slice_m_ast_TypeParamDecl empty = ((batt_slice_m_ast_TypeParamDecl){ .ptr = NULL, .len = 0 });
            return empty;
        }
        if (count == cap) {
            int64_t nc = batt_mul_i64(cap, INT64_C(2));
            batt_mut_slice_m_ast_TypeParamDecl ni = _batt_new_slice_fill_m_ast_TypeParamDecl(arena, dummy, nc, __FILE__, __LINE__);
            int64_t i = INT64_C(0);
            while (i < count) {
                _batt_mut_slice_set_m_ast_TypeParamDecl(ni, i, _batt_mut_slice_get_m_ast_TypeParamDecl(items, i, __FILE__, __LINE__), __FILE__, __LINE__);
                i = batt_add_i64(i, INT64_C(1));
            }
            items = ni;
            cap = nc;
        }
        _batt_mut_slice_set_m_ast_TypeParamDecl(items, count, ((batt_m_ast_TypeParamDecl){ .pos = (pt.pos), .name = (nt.lit) }), __FILE__, __LINE__);
        count = batt_add_i64(count, INT64_C(1));
    }
    return _batt_as_ro_slice_m_ast_TypeParamDecl(_batt_mut_slice_sub_m_ast_TypeParamDecl(items, INT64_C(0), true, count, __FILE__, __LINE__));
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
    batt_slice_m_ast_TypeParamDecl type_params = batt_m_parser_Parser_parse_type_param_decls(arena, self);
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
    return ((batt_m_ast_HeaderFile){ .filename = filename, .platform_pos = plat_pos, .platform_name = plat_name, .type_params = type_params, .uses = uses, .types = _batt_as_ro_slice_m_ast_RefinedTypeDecl(_batt_mut_slice_sub_m_ast_RefinedTypeDecl(types, INT64_C(0), true, t_cnt, __FILE__, __LINE__)), .structs = _batt_as_ro_slice_m_ast_StructDecl(_batt_mut_slice_sub_m_ast_StructDecl(structs, INT64_C(0), true, s_cnt, __FILE__, __LINE__)), .enums = _batt_as_ro_slice_m_ast_EnumDecl(_batt_mut_slice_sub_m_ast_EnumDecl(enums, INT64_C(0), true, e_cnt, __FILE__, __LINE__)), .func_sigs = _batt_as_ro_slice_m_ast_FuncSigDecl(_batt_mut_slice_sub_m_ast_FuncSigDecl(funcs, INT64_C(0), true, f_cnt, __FILE__, __LINE__)) });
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
    if ((tok.kind) == batt_m_token_Kind_Embed) {
        batt_m_parser_Parser_next(arena, self);
        batt_m_token_Token path_tok = batt_m_parser_Parser_cur(arena, self);
        if ((path_tok.kind) == batt_m_token_Kind_InterpStart) {
            batt_m_parser_Parser_fail(arena, self, (path_tok.pos), BATT_TEXT("embed path must be a constant string literal without interpolation"));
            return batt_m_parser_fn_dummy_expr(arena, (tok.pos));
        }
        if ((path_tok.kind) != batt_m_token_Kind_String) {
            batt_m_parser_Parser_fail(arena, self, (path_tok.pos), BATT_TEXT("expected string literal path after 'embed'"));
            return batt_m_parser_fn_dummy_expr(arena, (tok.pos));
        }
        batt_m_parser_Parser_next(arena, self);
        batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_As);
        if (self->has_err) {
            return batt_m_parser_fn_dummy_expr(arena, (tok.pos));
        }
        batt_m_token_Token type_tok = batt_m_parser_Parser_cur(arena, self);
        if (((type_tok.kind) == batt_m_token_Kind_Ident) && batt_text_eq((type_tok.lit), BATT_TEXT("text"))) {
            batt_m_parser_Parser_next(arena, self);
            return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Embed, .data = { .Embed = ((batt_m_ast_EmbedExpr){ .pos = (tok.pos), .path = (path_tok.lit), .is_bytes = false }) } }));
        }
        if (((type_tok.kind) == batt_m_token_Kind_Ident) && batt_text_eq((type_tok.lit), BATT_TEXT("u8"))) {
            batt_m_parser_Parser_next(arena, self);
            batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_LBrack);
            batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_RBrack);
            return _batt_new_m_ast_Expr(arena, ((batt_m_ast_Expr){ .tag = batt_m_ast_Expr_tag_Embed, .data = { .Embed = ((batt_m_ast_EmbedExpr){ .pos = (tok.pos), .path = (path_tok.lit), .is_bytes = true }) } }));
        }
        batt_m_parser_Parser_fail(arena, self, (type_tok.pos), BATT_TEXT("expected 'text' or 'u8[]' after 'as' in embed expression"));
        return batt_m_parser_fn_dummy_expr(arena, (tok.pos));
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

static batt_m_ast_Stmt batt_m_parser_Parser_parse_for_stmt(batt_arena *arena, batt_m_parser_Parser *self) {
    (void)arena;
    (void)self;
    batt_m_token_Token for_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_For);
    batt_m_token_Token first_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
    bool has_idx = false;
    batt_text idx_var = BATT_TEXT("");
    batt_text val_var = (first_tok.lit);
    if ((!((self->has_err))) && ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_Comma)) {
        batt_m_parser_Parser_next(arena, self);
        batt_m_token_Token second_tok = batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_Ident);
        has_idx = true;
        idx_var = (first_tok.lit);
        val_var = (second_tok.lit);
    }
    batt_m_parser_Parser_expect(arena, self, batt_m_token_Kind_In);
    const batt_m_ast_Expr *iter_expr = batt_m_parser_Parser_parse_expr_no_struct_lit(arena, self);
    bool is_range = false;
    bool is_inclusive = false;
    const batt_m_ast_Expr *end_expr = iter_expr;
    if ((!((self->has_err))) && ((((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_DotDotLt) || ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_DotDotEq)))) {
        is_range = true;
        is_inclusive = ((batt_m_parser_Parser_cur(arena, self).kind) == batt_m_token_Kind_DotDotEq);
        batt_m_parser_Parser_next(arena, self);
        end_expr = batt_m_parser_Parser_parse_expr_no_struct_lit(arena, self);
    }
    batt_m_parser_Parser_skip_optional_newline(arena, self);
    const batt_m_ast_Block *body = batt_m_parser_Parser_parse_block(arena, self);
    return ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_For, .data = { .For = ((batt_m_ast_ForStmt){ .pos = (for_tok.pos), .has_idx = has_idx, .idx_var = idx_var, .val_var = val_var, .is_range = is_range, .is_inclusive = is_inclusive, .iter_expr = iter_expr, .end_expr = end_expr, .body = body }) } });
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
    if ((tok.kind) == batt_m_token_Kind_For) {
        return batt_m_parser_Parser_parse_for_stmt(arena, self);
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
