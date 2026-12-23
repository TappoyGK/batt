#include "_batt_plat.h"
#include "mod_batt_lang__parser.h"
#include "mod_batt_lang__ast.h"
#include "mod_util__diag.h"
#include "mod_batt_lang__lexer.h"
#include "mod_util__strbuf.h"
#include "mod_batt_lang__token.h"
#include "mod_util__list__T_batt_lang__ast_Param.h"
#include "mod_util__list__T_batt_lang__ast_ContractClause.h"
#include "mod_util__list__T_batt_lang__ast_UseTypeArg.h"
#include "mod_util__list__T_batt_lang__ast_UseDecl.h"
#include "mod_util__list__T_batt_lang__ast_TypeParamDecl.h"
#include "mod_util__list__T_batt_lang__ast_FieldDecl.h"
#include "mod_util__list__T_batt_lang__ast_Enumerator.h"
#include "mod_util__list__T_batt_lang__ast_RefinedTypeDecl.h"
#include "mod_util__list__T_batt_lang__ast_FnShapeDecl.h"
#include "mod_util__list__T_batt_lang__ast_StructDecl.h"
#include "mod_util__list__T_batt_lang__ast_EnumDecl.h"
#include "mod_util__list__T_batt_lang__ast_FuncSigDecl.h"
#include "mod_util__list__T_batt_lang__ast_FuncDecl.h"
#include "mod_util__list__T_batt_lang__ast_TestDecl.h"
#include "mod_util__list__T_batt_lang__ast_EffectItem.h"
#include "mod_util__list__T_batt_lang__ast_EntryDecl.h"
#include "mod_util__list__T_text.h"
#include "mod_util__list__T_batt_lang__ast_Expr.h"
#include "mod_util__list__T_batt_lang__ast_FieldInit.h"
#include "mod_util__list__T_batt_lang__ast_CallArg.h"
#include "mod_util__list__T_batt_lang__ast_OrElseExpr.h"
#include "mod_util__list__T_batt_lang__ast_Stmt.h"
#include "mod_util__list__T_batt_lang__ast_MatchArm.h"
#include "mod_util__list__T_batt_lang__ast_MatchPattern.h"

typedef struct batt_m_batt_lang__parser_Parser batt_m_batt_lang__parser_Parser;
typedef struct batt_m_batt_lang__parser_TypeRef batt_m_batt_lang__parser_TypeRef;
BATT_DECLARE_SLICE(m_batt_lang__parser_Parser, batt_m_batt_lang__parser_Parser)
BATT_DECLARE_SLICE(m_batt_lang__parser_TypeRef, batt_m_batt_lang__parser_TypeRef)
struct batt_m_batt_lang__parser_Parser {
    batt_slice_m_batt_lang__token_Token tokens;
    int64_t pos;
    bool no_struct_lit;
    int64_t depth;
    int64_t deepest;
    int64_t else_if_units;
    bool has_err;
    batt_m_util__diag_Diag err;
};
struct batt_m_batt_lang__parser_TypeRef {
    batt_m_util__diag_Pos pos;
    batt_text module_name;
    batt_text name;
};
BATT_DEFINE_OPT(m_batt_lang__parser_Parser, batt_m_batt_lang__parser_Parser)
BATT_DEFINE_OPT(m_batt_lang__parser_TypeRef, batt_m_batt_lang__parser_TypeRef)

#ifndef _BATT_OPT_slice_text
#define _BATT_OPT_slice_text
typedef struct batt_opt_slice_text { bool ok; batt_slice_text value; } batt_opt_slice_text;
#endif
#ifndef _BATT_OPT_ptr_m_batt_lang__ast_Expr
#define _BATT_OPT_ptr_m_batt_lang__ast_Expr
typedef struct batt_opt_ptr_m_batt_lang__ast_Expr { bool ok; const batt_m_batt_lang__ast_Expr *value; } batt_opt_ptr_m_batt_lang__ast_Expr;
#endif

static batt_m_batt_lang__parser_Parser batt_m_batt_lang__parser_fn_make_parser(batt_arena *arena, batt_slice_m_batt_lang__token_Token tokens);
static batt_m_batt_lang__token_Token batt_m_batt_lang__parser_Parser_cur(batt_arena *arena, const batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__token_Token batt_m_batt_lang__parser_Parser_peek(batt_arena *arena, const batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__token_Token batt_m_batt_lang__parser_Parser_peek_at(batt_arena *arena, const batt_m_batt_lang__parser_Parser *self, int64_t offset);
static batt_m_batt_lang__token_Token batt_m_batt_lang__parser_Parser_next(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static void batt_m_batt_lang__parser_Parser_fail(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_util__diag_Pos pos, batt_text msg);
static void batt_m_batt_lang__parser_Parser_fail_expected(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_util__diag_Pos pos, batt_text expected, batt_m_batt_lang__token_Kind got);
static int64_t batt_m_batt_lang__parser_fn_max_levels(batt_arena *arena);
static int64_t batt_m_batt_lang__parser_fn_level_cost(batt_arena *arena);
static int64_t batt_m_batt_lang__parser_fn_chain_cost(batt_arena *arena);
static int64_t batt_m_batt_lang__parser_fn_else_if_cost(batt_arena *arena);
static bool batt_m_batt_lang__parser_Parser_is_too_deep(batt_arena *arena, const batt_m_batt_lang__parser_Parser *self);
static void batt_m_batt_lang__parser_Parser_fail_depth(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_util__diag_Pos pos, batt_text what);
static void batt_m_batt_lang__parser_Parser_go_down(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, int64_t cost);
static bool batt_m_batt_lang__parser_Parser_enter(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_util__diag_Pos pos);
static bool batt_m_batt_lang__parser_Parser_enter_by(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, int64_t cost, batt_m_util__diag_Pos pos);
static bool batt_m_batt_lang__parser_Parser_enter_else_if(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_util__diag_Pos pos);
static void batt_m_batt_lang__parser_Parser_leave_else_if(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static void batt_m_batt_lang__parser_Parser_leave(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, int64_t cost);
static int64_t batt_m_batt_lang__parser_Parser_start_chain(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static void batt_m_batt_lang__parser_Parser_link(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_util__diag_Pos pos);
static void batt_m_batt_lang__parser_Parser_link_from(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, int64_t start, batt_m_util__diag_Pos pos);
static void batt_m_batt_lang__parser_Parser_link_binary(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_util__diag_Pos pos);
static void batt_m_batt_lang__parser_Parser_end_chain(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, int64_t outer);
static void batt_m_batt_lang__parser_Parser_advance(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__token_Token batt_m_batt_lang__parser_Parser_expect(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_batt_lang__token_Kind kind);
static void batt_m_batt_lang__parser_Parser_skip(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_batt_lang__token_Kind kind);
static void batt_m_batt_lang__parser_Parser_skip_optional_newline(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_fn_dummy_expr(batt_arena *arena, batt_m_util__diag_Pos pos);
static const batt_m_batt_lang__ast_Block * batt_m_batt_lang__parser_fn_dummy_block(batt_arena *arena, batt_m_util__diag_Pos pos);
static batt_m_batt_lang__ast_TypeExpr batt_m_batt_lang__parser_fn_dummy_type(batt_arena *arena, batt_m_util__diag_Pos pos);
static batt_m_batt_lang__ast_Signature batt_m_batt_lang__parser_fn_dummy_sig(batt_arena *arena, batt_m_util__diag_Pos pos);
static batt_m_batt_lang__parser_TypeRef batt_m_batt_lang__parser_Parser_parse_type_ref(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_TypeExpr batt_m_batt_lang__parser_Parser_parse_type(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_Param batt_m_batt_lang__parser_Parser_parse_param(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_slice_m_batt_lang__ast_Param batt_m_batt_lang__parser_Parser_parse_param_list(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_text batt_m_batt_lang__parser_fn_type_expr_name(batt_arena *arena, batt_m_batt_lang__ast_TypeExpr te);
static batt_m_batt_lang__ast_Signature batt_m_batt_lang__parser_Parser_parse_signature(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_slice_m_batt_lang__ast_ContractClause batt_m_batt_lang__parser_Parser_parse_contracts(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_slice_m_batt_lang__ast_WhenUnmut batt_m_batt_lang__parser_Parser_parse_when_clauses(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_slice_m_batt_lang__ast_WhenUnmut batt_m_batt_lang__parser_Parser_parse_when_tail(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_slice_m_batt_lang__ast_WhenUnmut head);
static batt_slice_m_batt_lang__ast_UseTypeArg batt_m_batt_lang__parser_Parser_parse_use_type_args(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_slice_m_batt_lang__ast_UseDecl batt_m_batt_lang__parser_Parser_parse_use_decls(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_slice_m_batt_lang__ast_TypeParamDecl batt_m_batt_lang__parser_Parser_parse_type_param_decls(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_RefinedTypeDecl batt_m_batt_lang__parser_Parser_parse_refined_type_rest(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_util__diag_Pos pos, batt_text name);
static batt_m_batt_lang__ast_RefinedTypeDecl batt_m_batt_lang__parser_Parser_parse_refined_type_decl(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_FieldDecl batt_m_batt_lang__parser_Parser_parse_field_decl(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_StructDecl batt_m_batt_lang__parser_Parser_parse_struct_decl_ex(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, bool is_impl, bool is_opaque, bool is_sealed, batt_m_util__diag_Pos start_pos);
static batt_m_batt_lang__ast_StructDecl batt_m_batt_lang__parser_Parser_parse_struct_decl(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_Enumerator batt_m_batt_lang__parser_Parser_parse_enumerator(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_EnumDecl batt_m_batt_lang__parser_Parser_parse_enum_decl_ex(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, bool is_impl, bool is_opaque, bool is_sealed, batt_m_util__diag_Pos start_pos);
static batt_m_batt_lang__ast_EnumDecl batt_m_batt_lang__parser_Parser_parse_enum_decl(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_FuncDecl batt_m_batt_lang__parser_Parser_parse_func_decl_with_impl(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, bool is_impl, batt_m_util__diag_Pos impl_pos);
static batt_m_batt_lang__ast_FnShapeDecl batt_m_batt_lang__parser_Parser_parse_fnshape_decl(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_HeaderFile batt_m_batt_lang__parser_Parser_parse_header_file(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_text filename);
static batt_m_batt_lang__ast_TestDecl batt_m_batt_lang__parser_Parser_parse_test_decl(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_batt_lang__ast_TestKind kind);
static batt_m_batt_lang__ast_SourceFile batt_m_batt_lang__parser_Parser_parse_source_file(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_text filename);
static batt_m_batt_lang__ast_EffectItem batt_m_batt_lang__parser_Parser_parse_effect_item(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_EffectFile batt_m_batt_lang__parser_Parser_parse_effect_file(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_text filename);
static batt_m_batt_lang__ast_PlatformFile batt_m_batt_lang__parser_Parser_parse_platform_file(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_text filename);
static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_expr(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_expr_no_struct_lit(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_or(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_and(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static bool batt_m_batt_lang__parser_fn_is_rel_op(batt_arena *arena, batt_m_batt_lang__token_Kind k);
static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_rel(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_add(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_mul(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_unary_operand(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_unary(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static bool batt_m_batt_lang__parser_fn_is_suffix_start(batt_arena *arena, batt_m_batt_lang__token_Kind k);
static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_primary_expr(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_operand(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_FieldInit batt_m_batt_lang__parser_Parser_parse_field_init(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_struct_lit(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_util__diag_Pos pos, batt_text mod_name, batt_text type_name);
static batt_m_batt_lang__ast_CallArg batt_m_batt_lang__parser_Parser_parse_call_arg(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_slice_m_batt_lang__ast_CallArg batt_m_batt_lang__parser_Parser_parse_call_arg_list(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_arguments(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, const batt_m_batt_lang__ast_Expr *callee);
static const batt_m_batt_lang__ast_Block * batt_m_batt_lang__parser_Parser_parse_block(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static bool batt_m_batt_lang__parser_Parser_is_ptr_field_assign_target(batt_arena *arena, const batt_m_batt_lang__parser_Parser *self);
static bool batt_m_batt_lang__parser_Parser_is_index_assign_target(batt_arena *arena, const batt_m_batt_lang__parser_Parser *self);
static bool batt_m_batt_lang__parser_Parser_is_assign_target(batt_arena *arena, const batt_m_batt_lang__parser_Parser *self);
static bool batt_m_batt_lang__parser_Parser_is_match_arm_start(batt_arena *arena, const batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_Stmt batt_m_batt_lang__parser_Parser_parse_let_else_stmt(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_batt_lang__token_Token let_tok);
static batt_m_batt_lang__ast_Stmt batt_m_batt_lang__parser_Parser_parse_let_stmt(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_ElseBranch batt_m_batt_lang__parser_Parser_parse_else_branch(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_IfLetStmt batt_m_batt_lang__parser_Parser_parse_if_let_stmt_node(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_IfStmt batt_m_batt_lang__parser_Parser_parse_if_stmt_node(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_Stmt batt_m_batt_lang__parser_Parser_parse_while_stmt(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_Stmt batt_m_batt_lang__parser_Parser_parse_for_stmt(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_MatchPattern batt_m_batt_lang__parser_Parser_parse_match_pattern(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_MatchArm batt_m_batt_lang__parser_Parser_parse_match_arm(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_Stmt batt_m_batt_lang__parser_Parser_parse_match_stmt(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_m_batt_lang__ast_Stmt batt_m_batt_lang__parser_Parser_parse_stmt(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);
static batt_opt_slice_text batt_m_batt_lang__parser_fn_var_path(batt_arena *arena, const batt_m_batt_lang__ast_Expr *e);
static batt_m_batt_lang__ast_Stmt batt_m_batt_lang__parser_Parser_parse_stmt_here(batt_arena *arena, batt_m_batt_lang__parser_Parser *self);

static inline batt_m_batt_lang__ast_Expr *_batt_new_m_batt_lang__ast_Expr(batt_arena *arena, batt_m_batt_lang__ast_Expr val) {
    batt_m_batt_lang__ast_Expr *p = BATT_ARENA_NEW(arena, batt_m_batt_lang__ast_Expr);
    *p = val;
    return p;
}

static inline batt_m_batt_lang__ast_Block *_batt_new_m_batt_lang__ast_Block(batt_arena *arena, batt_m_batt_lang__ast_Block val) {
    batt_m_batt_lang__ast_Block *p = BATT_ARENA_NEW(arena, batt_m_batt_lang__ast_Block);
    *p = val;
    return p;
}

static inline batt_m_batt_lang__ast_IfLetStmt *_batt_new_m_batt_lang__ast_IfLetStmt(batt_arena *arena, batt_m_batt_lang__ast_IfLetStmt val) {
    batt_m_batt_lang__ast_IfLetStmt *p = BATT_ARENA_NEW(arena, batt_m_batt_lang__ast_IfLetStmt);
    *p = val;
    return p;
}

static inline batt_m_batt_lang__ast_IfStmt *_batt_new_m_batt_lang__ast_IfStmt(batt_arena *arena, batt_m_batt_lang__ast_IfStmt val) {
    batt_m_batt_lang__ast_IfStmt *p = BATT_ARENA_NEW(arena, batt_m_batt_lang__ast_IfStmt);
    *p = val;
    return p;
}

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__parser_Parser _batt_call_fn_batt_m_batt_lang__parser_fn_make_parser(batt_arena *arena, batt_slice_m_batt_lang__token_Token tokens, const char *, int) {
    return batt_m_batt_lang__parser_fn_make_parser(arena, tokens);
}
#else
static inline batt_m_batt_lang__parser_Parser _batt_call_fn_batt_m_batt_lang__parser_fn_make_parser(batt_arena *arena, batt_slice_m_batt_lang__token_Token tokens, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(!(tokens->len == 0), "requires failed: make_parser", _batt_file, _batt_line);
    return batt_m_batt_lang__parser_fn_make_parser(arena, tokens);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__token_Token _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(batt_arena *arena, const batt_m_batt_lang__parser_Parser *self, const char *, int) {
    return batt_m_batt_lang__parser_Parser_cur(arena, self);
}
#else
static inline batt_m_batt_lang__token_Token _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(batt_arena *arena, const batt_m_batt_lang__parser_Parser *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((!((*(&self->tokens))->len == 0) && (self->pos >= INT64_C(0))), "requires failed: cur", _batt_file, _batt_line);
    return batt_m_batt_lang__parser_Parser_cur(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__token_Token _batt_call_fn_batt_m_batt_lang__parser_Parser_peek(batt_arena *arena, const batt_m_batt_lang__parser_Parser *self, const char *, int) {
    return batt_m_batt_lang__parser_Parser_peek(arena, self);
}
#else
static inline batt_m_batt_lang__token_Token _batt_call_fn_batt_m_batt_lang__parser_Parser_peek(batt_arena *arena, const batt_m_batt_lang__parser_Parser *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((!((*(&self->tokens))->len == 0) && (self->pos >= INT64_C(0))), "requires failed: peek", _batt_file, _batt_line);
    return batt_m_batt_lang__parser_Parser_peek(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__token_Token _batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(batt_arena *arena, const batt_m_batt_lang__parser_Parser *self, int64_t offset, const char *, int) {
    return batt_m_batt_lang__parser_Parser_peek_at(arena, self, offset);
}
#else
static inline batt_m_batt_lang__token_Token _batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(batt_arena *arena, const batt_m_batt_lang__parser_Parser *self, int64_t offset, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((!((*(&self->tokens))->len == 0) && (self->pos >= INT64_C(0))) && (offset >= INT64_C(0))), "requires failed: peek_at", _batt_file, _batt_line);
    return batt_m_batt_lang__parser_Parser_peek_at(arena, self, offset);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__token_Token _batt_call_fn_batt_m_batt_lang__parser_Parser_next(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, const char *, int) {
    return batt_m_batt_lang__parser_Parser_next(arena, self);
}
#else
static inline batt_m_batt_lang__token_Token _batt_call_fn_batt_m_batt_lang__parser_Parser_next(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((!((*(&self->tokens))->len == 0) && (self->pos >= INT64_C(0))), "requires failed: next", _batt_file, _batt_line);
    return batt_m_batt_lang__parser_Parser_next(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, const char *, int) {
    batt_m_batt_lang__parser_Parser_advance(arena, self);
}
#else
static inline void _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((!((*(&self->tokens))->len == 0) && (self->pos >= INT64_C(0))), "requires failed: advance", _batt_file, _batt_line);
    batt_m_batt_lang__parser_Parser_advance(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__ast_StructDecl _batt_call_fn_batt_m_batt_lang__parser_Parser_parse_struct_decl_ex(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, bool is_impl, bool is_opaque, bool is_sealed, batt_m_util__diag_Pos start_pos, const char *, int) {
    return batt_m_batt_lang__parser_Parser_parse_struct_decl_ex(arena, self, is_impl, is_opaque, is_sealed, start_pos);
}
#else
static inline batt_m_batt_lang__ast_StructDecl _batt_call_fn_batt_m_batt_lang__parser_Parser_parse_struct_decl_ex(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, bool is_impl, bool is_opaque, bool is_sealed, batt_m_util__diag_Pos start_pos, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(!(is_opaque && is_sealed), "requires failed: parse_struct_decl_ex", _batt_file, _batt_line);
    return batt_m_batt_lang__parser_Parser_parse_struct_decl_ex(arena, self, is_impl, is_opaque, is_sealed, start_pos);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__ast_EnumDecl _batt_call_fn_batt_m_batt_lang__parser_Parser_parse_enum_decl_ex(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, bool is_impl, bool is_opaque, bool is_sealed, batt_m_util__diag_Pos start_pos, const char *, int) {
    return batt_m_batt_lang__parser_Parser_parse_enum_decl_ex(arena, self, is_impl, is_opaque, is_sealed, start_pos);
}
#else
static inline batt_m_batt_lang__ast_EnumDecl _batt_call_fn_batt_m_batt_lang__parser_Parser_parse_enum_decl_ex(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, bool is_impl, bool is_opaque, bool is_sealed, batt_m_util__diag_Pos start_pos, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(!(is_opaque && is_sealed), "requires failed: parse_enum_decl_ex", _batt_file, _batt_line);
    return batt_m_batt_lang__parser_Parser_parse_enum_decl_ex(arena, self, is_impl, is_opaque, is_sealed, start_pos);
}
#endif

batt_m_batt_lang__parser_ParseSourceResult batt_m_batt_lang__parser_parse_source(batt_arena *arena, batt_text filename, batt_text src) {
    batt_m_batt_lang__lexer_LexResult _batt_m_0 = batt_m_batt_lang__lexer_lex(arena, filename, src);
    if (_batt_m_0.tag != batt_m_batt_lang__lexer_LexResult_tag_Ok) {
        return (batt_m_batt_lang__parser_ParseSourceResult){ .tag = batt_m_batt_lang__parser_ParseSourceResult_tag_Err, .data = { .Err = _batt_m_0.data.Err } };
    }
    batt_slice_m_batt_lang__token_Token toks = _batt_m_0.data.Ok;
    batt_m_batt_lang__parser_Parser p = _batt_call_fn_batt_m_batt_lang__parser_fn_make_parser(arena, toks, __FILE__, __LINE__);
    batt_m_batt_lang__ast_SourceFile sf = batt_m_batt_lang__parser_Parser_parse_source_file(arena, &p, filename);
    if (p.has_err) {
        return (batt_m_batt_lang__parser_ParseSourceResult){ .tag = batt_m_batt_lang__parser_ParseSourceResult_tag_Err, .data = { .Err = p.err } };
    }
    return (batt_m_batt_lang__parser_ParseSourceResult){ .tag = batt_m_batt_lang__parser_ParseSourceResult_tag_Ok, .data = { .Ok = sf } };
}

batt_m_batt_lang__parser_ParseHeaderResult batt_m_batt_lang__parser_parse_header(batt_arena *arena, batt_text filename, batt_text src) {
    batt_m_batt_lang__lexer_LexResult _batt_m_0 = batt_m_batt_lang__lexer_lex(arena, filename, src);
    if (_batt_m_0.tag != batt_m_batt_lang__lexer_LexResult_tag_Ok) {
        return (batt_m_batt_lang__parser_ParseHeaderResult){ .tag = batt_m_batt_lang__parser_ParseHeaderResult_tag_Err, .data = { .Err = _batt_m_0.data.Err } };
    }
    batt_slice_m_batt_lang__token_Token toks = _batt_m_0.data.Ok;
    batt_m_batt_lang__parser_Parser p = _batt_call_fn_batt_m_batt_lang__parser_fn_make_parser(arena, toks, __FILE__, __LINE__);
    batt_m_batt_lang__ast_HeaderFile hf = batt_m_batt_lang__parser_Parser_parse_header_file(arena, &p, filename);
    if (p.has_err) {
        return (batt_m_batt_lang__parser_ParseHeaderResult){ .tag = batt_m_batt_lang__parser_ParseHeaderResult_tag_Err, .data = { .Err = p.err } };
    }
    return (batt_m_batt_lang__parser_ParseHeaderResult){ .tag = batt_m_batt_lang__parser_ParseHeaderResult_tag_Ok, .data = { .Ok = hf } };
}

batt_m_batt_lang__parser_ParsePlatformResult batt_m_batt_lang__parser_parse_platform(batt_arena *arena, batt_text filename, batt_text src) {
    batt_m_batt_lang__lexer_LexResult _batt_m_0 = batt_m_batt_lang__lexer_lex(arena, filename, src);
    if (_batt_m_0.tag != batt_m_batt_lang__lexer_LexResult_tag_Ok) {
        return (batt_m_batt_lang__parser_ParsePlatformResult){ .tag = batt_m_batt_lang__parser_ParsePlatformResult_tag_Err, .data = { .Err = _batt_m_0.data.Err } };
    }
    batt_slice_m_batt_lang__token_Token toks = _batt_m_0.data.Ok;
    batt_m_batt_lang__parser_Parser p = _batt_call_fn_batt_m_batt_lang__parser_fn_make_parser(arena, toks, __FILE__, __LINE__);
    batt_m_batt_lang__ast_PlatformFile pf = batt_m_batt_lang__parser_Parser_parse_platform_file(arena, &p, filename);
    if (p.has_err) {
        return (batt_m_batt_lang__parser_ParsePlatformResult){ .tag = batt_m_batt_lang__parser_ParsePlatformResult_tag_Err, .data = { .Err = p.err } };
    }
    return (batt_m_batt_lang__parser_ParsePlatformResult){ .tag = batt_m_batt_lang__parser_ParsePlatformResult_tag_Ok, .data = { .Ok = pf } };
}

batt_m_batt_lang__parser_ParseEffectResult batt_m_batt_lang__parser_parse_effect(batt_arena *arena, batt_text filename, batt_text src) {
    batt_m_batt_lang__lexer_LexResult _batt_m_0 = batt_m_batt_lang__lexer_lex(arena, filename, src);
    if (_batt_m_0.tag != batt_m_batt_lang__lexer_LexResult_tag_Ok) {
        return (batt_m_batt_lang__parser_ParseEffectResult){ .tag = batt_m_batt_lang__parser_ParseEffectResult_tag_Err, .data = { .Err = _batt_m_0.data.Err } };
    }
    batt_slice_m_batt_lang__token_Token toks = _batt_m_0.data.Ok;
    batt_m_batt_lang__parser_Parser p = _batt_call_fn_batt_m_batt_lang__parser_fn_make_parser(arena, toks, __FILE__, __LINE__);
    batt_m_batt_lang__ast_EffectFile ef = batt_m_batt_lang__parser_Parser_parse_effect_file(arena, &p, filename);
    if (p.has_err) {
        return (batt_m_batt_lang__parser_ParseEffectResult){ .tag = batt_m_batt_lang__parser_ParseEffectResult_tag_Err, .data = { .Err = p.err } };
    }
    return (batt_m_batt_lang__parser_ParseEffectResult){ .tag = batt_m_batt_lang__parser_ParseEffectResult_tag_Ok, .data = { .Ok = ef } };
}

static batt_m_batt_lang__parser_Parser batt_m_batt_lang__parser_fn_make_parser(batt_arena *arena, batt_slice_m_batt_lang__token_Token tokens) {
    {
        batt_m_batt_lang__parser_Parser _batt_result = (batt_m_batt_lang__parser_Parser){
            .tokens = tokens,
            .pos = INT64_C(0),
            .no_struct_lit = false,
            .depth = INT64_C(0),
            .deepest = INT64_C(0),
            .else_if_units = INT64_C(0),
            .has_err = false,
            .err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("")),
        };
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((_batt_result.pos == INT64_C(0)) && !_batt_result.has_err), "ensures failed: make_parser");
#endif
        return _batt_result;
    }
}

static batt_m_batt_lang__token_Token batt_m_batt_lang__parser_Parser_cur(batt_arena *, const batt_m_batt_lang__parser_Parser *self) {
    int64_t n = (int64_t)(*(&self->tokens))->len;
    if (self->pos >= n) {
        return _batt_slice_get_m_batt_lang__token_Token(self->tokens, batt_sub_i64(n, INT64_C(1)), __FILE__, __LINE__);
    }
    return _batt_slice_get_m_batt_lang__token_Token(self->tokens, self->pos, __FILE__, __LINE__);
}

static batt_m_batt_lang__token_Token batt_m_batt_lang__parser_Parser_peek(batt_arena *, const batt_m_batt_lang__parser_Parser *self) {
    int64_t n = (int64_t)(*(&self->tokens))->len;
    if (batt_add_i64(self->pos, INT64_C(1)) >= n) {
        return _batt_slice_get_m_batt_lang__token_Token(self->tokens, batt_sub_i64(n, INT64_C(1)), __FILE__, __LINE__);
    }
    return _batt_slice_get_m_batt_lang__token_Token(self->tokens, batt_add_i64(self->pos, INT64_C(1)), __FILE__, __LINE__);
}

static batt_m_batt_lang__token_Token batt_m_batt_lang__parser_Parser_peek_at(batt_arena *, const batt_m_batt_lang__parser_Parser *self, int64_t offset) {
    int64_t n = (int64_t)(*(&self->tokens))->len;
    int64_t idx = batt_add_i64(self->pos, offset);
    if (idx >= n) {
        return _batt_slice_get_m_batt_lang__token_Token(self->tokens, batt_sub_i64(n, INT64_C(1)), __FILE__, __LINE__);
    }
    return _batt_slice_get_m_batt_lang__token_Token(self->tokens, idx, __FILE__, __LINE__);
}

static batt_m_batt_lang__token_Token batt_m_batt_lang__parser_Parser_next(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__);
    if (self->pos < batt_sub_i64((int64_t)(*(&self->tokens))->len, INT64_C(1))) {
        self->pos = batt_add_i64(self->pos, INT64_C(1));
    }
    {
        batt_m_batt_lang__token_Token _batt_result = tok;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((self->pos < (int64_t)(*(&self->tokens))->len), "ensures failed: next");
#endif
        return _batt_result;
    }
}

static void batt_m_batt_lang__parser_Parser_fail(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_util__diag_Pos pos, batt_text msg) {
    if (!self->has_err) {
        self->has_err = true;
        self->err = batt_m_util__diag_make(arena, pos, msg);
    }
}

static void batt_m_batt_lang__parser_Parser_fail_expected(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_util__diag_Pos pos, batt_text expected, batt_m_batt_lang__token_Kind got) {
    batt_m_batt_lang__parser_Parser_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("expected "), expected, BATT_TEXT(", got "), batt_m_batt_lang__token_kind_name(arena, got) }, 4));
}

static int64_t batt_m_batt_lang__parser_fn_max_levels(batt_arena *) {
    return INT64_C(100);
}

static int64_t batt_m_batt_lang__parser_fn_level_cost(batt_arena *) {
    return INT64_C(20);
}

static int64_t batt_m_batt_lang__parser_fn_chain_cost(batt_arena *) {
    return INT64_C(5);
}

static int64_t batt_m_batt_lang__parser_fn_else_if_cost(batt_arena *) {
    return INT64_C(2);
}

static bool batt_m_batt_lang__parser_Parser_is_too_deep(batt_arena *arena, const batt_m_batt_lang__parser_Parser *self) {
    return (self->deepest > batt_mul_i64(batt_m_batt_lang__parser_fn_max_levels(arena), batt_m_batt_lang__parser_fn_level_cost(arena)));
}

static void batt_m_batt_lang__parser_Parser_fail_depth(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_util__diag_Pos pos, batt_text what) {
    batt_text cause = what;
    if (self->else_if_units > batt_div_i64(batt_mul_i64(batt_m_batt_lang__parser_fn_max_levels(arena), batt_m_batt_lang__parser_fn_level_cost(arena)), INT64_C(2))) {
        cause = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'else if' chain too long ("), batt_i64_to_text(arena, batt_div_i64(batt_m_batt_lang__parser_fn_level_cost(arena), batt_m_batt_lang__parser_fn_else_if_cost(arena))), BATT_TEXT(" in a row count as one level; ") }, 3);
    }
    batt_m_batt_lang__parser_Parser_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ cause, BATT_TEXT("limit: "), batt_i64_to_text(arena, batt_m_batt_lang__parser_fn_max_levels(arena)), BATT_TEXT(" levels)") }, 4));
}

static void batt_m_batt_lang__parser_Parser_go_down(batt_arena *, batt_m_batt_lang__parser_Parser *self, int64_t cost) {
    self->depth = batt_add_i64(self->depth, cost);
    if (self->depth > self->deepest) {
        self->deepest = self->depth;
    }
}

static bool batt_m_batt_lang__parser_Parser_enter(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_util__diag_Pos pos) {
    return batt_m_batt_lang__parser_Parser_enter_by(arena, self, batt_m_batt_lang__parser_fn_level_cost(arena), pos);
}

static bool batt_m_batt_lang__parser_Parser_enter_by(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, int64_t cost, batt_m_util__diag_Pos pos) {
    batt_m_batt_lang__parser_Parser_go_down(arena, self, cost);
    if (batt_m_batt_lang__parser_Parser_is_too_deep(arena, self)) {
        batt_m_batt_lang__parser_Parser_fail_depth(arena, self, pos, BATT_TEXT("nested too deeply ("));
        return false;
    }
    return true;
}

static bool batt_m_batt_lang__parser_Parser_enter_else_if(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_util__diag_Pos pos) {
    self->else_if_units = batt_add_i64(self->else_if_units, batt_m_batt_lang__parser_fn_else_if_cost(arena));
    return batt_m_batt_lang__parser_Parser_enter_by(arena, self, batt_m_batt_lang__parser_fn_else_if_cost(arena), pos);
}

static void batt_m_batt_lang__parser_Parser_leave_else_if(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    self->else_if_units = batt_sub_i64(self->else_if_units, batt_m_batt_lang__parser_fn_else_if_cost(arena));
    batt_m_batt_lang__parser_Parser_leave(arena, self, batt_m_batt_lang__parser_fn_else_if_cost(arena));
}

static void batt_m_batt_lang__parser_Parser_leave(batt_arena *, batt_m_batt_lang__parser_Parser *self, int64_t cost) {
    self->depth = batt_sub_i64(self->depth, cost);
}

static int64_t batt_m_batt_lang__parser_Parser_start_chain(batt_arena *, batt_m_batt_lang__parser_Parser *self) {
    int64_t outer = self->deepest;
    self->deepest = self->depth;
    return outer;
}

static void batt_m_batt_lang__parser_Parser_link(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_util__diag_Pos pos) {
    batt_m_batt_lang__parser_Parser_link_from(arena, self, self->depth, pos);
}

static void batt_m_batt_lang__parser_Parser_link_from(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, int64_t start, batt_m_util__diag_Pos pos) {
    self->deepest = batt_add_i64(self->deepest, batt_m_batt_lang__parser_fn_chain_cost(arena));
    if (!batt_m_batt_lang__parser_Parser_is_too_deep(arena, self)) {
        return;
    }
    batt_text what = BATT_TEXT("nested too deeply (");
    if (batt_add_i64(start, batt_m_batt_lang__parser_fn_level_cost(arena)) <= batt_mul_i64(batt_m_batt_lang__parser_fn_max_levels(arena), batt_m_batt_lang__parser_fn_level_cost(arena))) {
        what = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("chain too long ("), batt_i64_to_text(arena, batt_div_i64(batt_m_batt_lang__parser_fn_level_cost(arena), batt_m_batt_lang__parser_fn_chain_cost(arena))), BATT_TEXT(" operators in a row count as one level; ") }, 3);
    }
    batt_m_batt_lang__parser_Parser_fail_depth(arena, self, pos, what);
}

static void batt_m_batt_lang__parser_Parser_link_binary(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_util__diag_Pos pos) {
    batt_m_batt_lang__parser_Parser_link(arena, self, pos);
    batt_m_batt_lang__parser_Parser_enter(arena, self, pos);
}

static void batt_m_batt_lang__parser_Parser_end_chain(batt_arena *, batt_m_batt_lang__parser_Parser *self, int64_t outer) {
    if (outer > self->deepest) {
        self->deepest = outer;
    }
}

static void batt_m_batt_lang__parser_Parser_advance(batt_arena *, batt_m_batt_lang__parser_Parser *self) {
    if (self->pos < batt_sub_i64((int64_t)(*(&self->tokens))->len, INT64_C(1))) {
        self->pos = batt_add_i64(self->pos, INT64_C(1));
    }
#ifndef BATT_NO_CONTRACTS
    _BATT_CONTRACT((self->pos < (int64_t)(*(&self->tokens))->len), "ensures failed: advance");
#endif
}

static batt_m_batt_lang__token_Token batt_m_batt_lang__parser_Parser_expect(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_batt_lang__token_Kind kind) {
    batt_m_batt_lang__token_Token tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__);
    if (tok.kind != kind) {
        batt_m_batt_lang__parser_Parser_fail_expected(arena, self, tok.pos, batt_m_batt_lang__token_kind_name(arena, kind), tok.kind);
        return tok;
    }
    return _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
}

static void batt_m_batt_lang__parser_Parser_skip(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_batt_lang__token_Kind kind) {
    batt_m_batt_lang__token_Token tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__);
    if (tok.kind != kind) {
        batt_m_batt_lang__parser_Parser_fail_expected(arena, self, tok.pos, batt_m_batt_lang__token_kind_name(arena, kind), tok.kind);
        return;
    }
    _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
}

static void batt_m_batt_lang__parser_Parser_skip_optional_newline(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Newline) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
    }
}

static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_fn_dummy_expr(batt_arena *arena, batt_m_util__diag_Pos pos) {
    return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_Bool, .data = { .Bool = (batt_m_batt_lang__ast_BoolLit){ .pos = pos, .value = false } } });
}

static const batt_m_batt_lang__ast_Block * batt_m_batt_lang__parser_fn_dummy_block(batt_arena *arena, batt_m_util__diag_Pos pos) {
    batt_slice_m_batt_lang__ast_Stmt empty = _batt_as_ro_slice_m_batt_lang__ast_Stmt(_batt_new_slice_empty_m_batt_lang__ast_Stmt(arena));
    return _batt_new_m_batt_lang__ast_Block(arena, (batt_m_batt_lang__ast_Block){ .pos = pos, .stmts = empty });
}

static batt_m_batt_lang__ast_TypeExpr batt_m_batt_lang__parser_fn_dummy_type(batt_arena *, batt_m_util__diag_Pos pos) {
    return (batt_m_batt_lang__ast_TypeExpr){
        .pos = pos,
        .is_mut = false,
        .is_ptr = false,
        .is_slice = false,
        .module_name = BATT_TEXT(""),
        .name = BATT_TEXT(""),
    };
}

static batt_m_batt_lang__ast_Signature batt_m_batt_lang__parser_fn_dummy_sig(batt_arena *arena, batt_m_util__diag_Pos pos) {
    batt_slice_m_batt_lang__ast_Param ep = _batt_as_ro_slice_m_batt_lang__ast_Param(_batt_new_slice_empty_m_batt_lang__ast_Param(arena));
    batt_slice_m_batt_lang__ast_Param pp = _batt_as_ro_slice_m_batt_lang__ast_Param(_batt_new_slice_empty_m_batt_lang__ast_Param(arena));
    return (batt_m_batt_lang__ast_Signature){
        .pos = pos,
        .has_semi = false,
        .effect_params = ep,
        .pure_params = pp,
        .return_type = ((batt_m_batt_lang__ast_OptTypeExpr){ .tag = batt_m_batt_lang__ast_OptTypeExpr_tag_None }),
        .can_be_none = false,
    };
}

static batt_m_batt_lang__parser_TypeRef batt_m_batt_lang__parser_Parser_parse_type_ref(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token first = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
    if (self->has_err) {
        return (batt_m_batt_lang__parser_TypeRef){ .pos = first.pos, .module_name = BATT_TEXT(""), .name = BATT_TEXT("") };
    }
    if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Dot) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__token_Token second = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
        return (batt_m_batt_lang__parser_TypeRef){ .pos = first.pos, .module_name = first.lit, .name = second.lit };
    }
    return (batt_m_batt_lang__parser_TypeRef){ .pos = first.pos, .module_name = BATT_TEXT(""), .name = first.lit };
}

static batt_m_batt_lang__ast_TypeExpr batt_m_batt_lang__parser_Parser_parse_type(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__);
    bool is_mut = false;
    if (tok.kind == batt_m_batt_lang__token_Kind_Mut) {
        is_mut = true;
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
    }
    batt_m_batt_lang__parser_TypeRef tr = batt_m_batt_lang__parser_Parser_parse_type_ref(arena, self);
    if (self->has_err) {
        return batt_m_batt_lang__parser_fn_dummy_type(arena, tok.pos);
    }
    bool is_ptr = false;
    bool is_slice = false;
    if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Star) {
        is_ptr = true;
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
    } else if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_LBrack) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RBrack);
        if (self->has_err) {
            return batt_m_batt_lang__parser_fn_dummy_type(arena, tok.pos);
        }
        is_slice = true;
    }
    if ((is_mut && !is_ptr) && !is_slice) {
        batt_m_batt_lang__parser_Parser_fail(arena, self, tok.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'mut' type requires pointer '*' or slice '[]' (did you mean 'mut "), tr.name, BATT_TEXT("*' or 'mut "), tr.name, BATT_TEXT("[]'?)") }, 5));
        return batt_m_batt_lang__parser_fn_dummy_type(arena, tok.pos);
    }
    return (batt_m_batt_lang__ast_TypeExpr){
        .pos = tok.pos,
        .is_mut = is_mut,
        .is_ptr = is_ptr,
        .is_slice = is_slice,
        .module_name = tr.module_name,
        .name = tr.name,
    };
}

static batt_m_batt_lang__ast_Param batt_m_batt_lang__parser_Parser_parse_param(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    bool hash = false;
    if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Hash) {
        hash = true;
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
    }
    batt_m_batt_lang__token_Token name_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_Param){
            .pos = name_tok.pos,
            .hash = false,
            .name = BATT_TEXT(""),
            .typ = batt_m_batt_lang__parser_fn_dummy_type(arena, name_tok.pos),
        };
    }
    if (hash && batt_text_eq(name_tok.lit, BATT_TEXT("_"))) {
        batt_m_batt_lang__parser_Parser_fail(arena, self, name_tok.pos, BATT_TEXT("'#' cannot be declared on the blank parameter '_'"));
        return (batt_m_batt_lang__ast_Param){
            .pos = name_tok.pos,
            .hash = false,
            .name = BATT_TEXT(""),
            .typ = batt_m_batt_lang__parser_fn_dummy_type(arena, name_tok.pos),
        };
    }
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Colon);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_Param){
            .pos = name_tok.pos,
            .hash = false,
            .name = BATT_TEXT(""),
            .typ = batt_m_batt_lang__parser_fn_dummy_type(arena, name_tok.pos),
        };
    }
    batt_m_batt_lang__ast_TypeExpr typ = batt_m_batt_lang__parser_Parser_parse_type(arena, self);
    return (batt_m_batt_lang__ast_Param){ .pos = name_tok.pos, .hash = hash, .name = name_tok.lit, .typ = typ };
}

static batt_slice_m_batt_lang__ast_Param batt_m_batt_lang__parser_Parser_parse_param_list(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__ast_Param first = batt_m_batt_lang__parser_Parser_parse_param(arena, self);
    if (self->has_err) {
        batt_slice_m_batt_lang__ast_Param empty = _batt_as_ro_slice_m_batt_lang__ast_Param(_batt_new_slice_empty_m_batt_lang__ast_Param(arena));
        return empty;
    }
    batt_m_util__list__T_batt_lang__ast_Param_List items = batt_m_util__list__T_batt_lang__ast_Param_make(arena);
    batt_m_util__list__T_batt_lang__ast_Param_List_push(arena, &items, first);
    while (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Comma) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__ast_Param prm = batt_m_batt_lang__parser_Parser_parse_param(arena, self);
        if (self->has_err) {
            batt_slice_m_batt_lang__ast_Param empty = _batt_as_ro_slice_m_batt_lang__ast_Param(_batt_new_slice_empty_m_batt_lang__ast_Param(arena));
            return empty;
        }
        batt_m_util__list__T_batt_lang__ast_Param_List_push(arena, &items, prm);
    }
    return batt_m_util__list__T_batt_lang__ast_Param_List_slice(arena, &items);
}

static batt_text batt_m_batt_lang__parser_fn_type_expr_name(batt_arena *arena, batt_m_batt_lang__ast_TypeExpr te) {
    if (batt_text_is_empty(te.module_name)) {
        return te.name;
    }
    return batt_text_join(arena, (const batt_text[]){ te.module_name, BATT_TEXT("."), te.name }, 3);
}

static batt_m_batt_lang__ast_Signature batt_m_batt_lang__parser_Parser_parse_signature(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token lp = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_LParen);
    if (self->has_err) {
        return batt_m_batt_lang__parser_fn_dummy_sig(arena, lp.pos);
    }
    bool has_semi = false;
    batt_slice_m_batt_lang__ast_Param effect_params = _batt_as_ro_slice_m_batt_lang__ast_Param(_batt_new_slice_empty_m_batt_lang__ast_Param(arena));
    batt_slice_m_batt_lang__ast_Param pure_params = _batt_as_ro_slice_m_batt_lang__ast_Param(_batt_new_slice_empty_m_batt_lang__ast_Param(arena));
    if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_RParen) {
        batt_slice_m_batt_lang__ast_Param first_list = batt_m_batt_lang__parser_Parser_parse_param_list(arena, self);
        if (self->has_err) {
            return batt_m_batt_lang__parser_fn_dummy_sig(arena, lp.pos);
        }
        if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Semi) {
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
            has_semi = true;
            batt_mut_slice_m_batt_lang__ast_Param eps = _batt_new_slice_cap_m_batt_lang__ast_Param(arena, (int64_t)first_list->len, __FILE__, __LINE__);
            {
                batt_slice_m_batt_lang__ast_Param _batt_it_0 = first_list;
                for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                    batt_m_batt_lang__ast_Param ep = _batt_it_0->ptr[_batt_i_0];
                    if (ep.hash) {
                        batt_m_batt_lang__parser_Parser_fail(arena, self, ep.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'#' is not declared on effect parameters (write '"), ep.name, BATT_TEXT(": "), batt_m_batt_lang__parser_fn_type_expr_name(arena, ep.typ), BATT_TEXT("' before ';')") }, 5));
                        return batt_m_batt_lang__parser_fn_dummy_sig(arena, lp.pos);
                    }
                    if ((ep.typ.is_mut || ep.typ.is_ptr) || ep.typ.is_slice) {
                        batt_m_batt_lang__parser_Parser_fail(arena, self, ep.typ.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("effect parameter '"), ep.name, BATT_TEXT("' is written without 'mut', '*' or '[]' (write '"), ep.name, BATT_TEXT(": "), batt_m_batt_lang__parser_fn_type_expr_name(arena, ep.typ), BATT_TEXT("')") }, 7));
                        return batt_m_batt_lang__parser_fn_dummy_sig(arena, lp.pos);
                    }
                    _batt_mut_slice_push_m_batt_lang__ast_Param(eps, (batt_m_batt_lang__ast_Param){
                        .pos = ep.pos,
                        .hash = false,
                        .name = ep.name,
                        .typ = (batt_m_batt_lang__ast_TypeExpr){
                            .pos = ep.typ.pos,
                            .is_mut = true,
                            .is_ptr = true,
                            .is_slice = false,
                            .module_name = ep.typ.module_name,
                            .name = ep.typ.name,
                        },
                    }, __FILE__, __LINE__);
                }
            }
            effect_params = _batt_as_ro_slice_m_batt_lang__ast_Param(eps);
            if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_RParen) {
                pure_params = batt_m_batt_lang__parser_Parser_parse_param_list(arena, self);
                if (self->has_err) {
                    return batt_m_batt_lang__parser_fn_dummy_sig(arena, lp.pos);
                }
            }
        } else {
            pure_params = first_list;
        }
    }
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RParen);
    if (self->has_err) {
        return batt_m_batt_lang__parser_fn_dummy_sig(arena, lp.pos);
    }
    batt_m_batt_lang__ast_OptTypeExpr ret_type = ((batt_m_batt_lang__ast_OptTypeExpr){ .tag = batt_m_batt_lang__ast_OptTypeExpr_tag_None });
    bool can_be_none = false;
    if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Arrow) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__ast_TypeExpr rt = batt_m_batt_lang__parser_Parser_parse_type(arena, self);
        if (self->has_err) {
            return batt_m_batt_lang__parser_fn_dummy_sig(arena, lp.pos);
        }
        ret_type = (batt_m_batt_lang__ast_OptTypeExpr){ .tag = batt_m_batt_lang__ast_OptTypeExpr_tag_Some, .data = { .Some = rt } };
        if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_OrKw) {
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
            batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_None);
            if (self->has_err) {
                return batt_m_batt_lang__parser_fn_dummy_sig(arena, lp.pos);
            }
            can_be_none = true;
        }
    }
    return (batt_m_batt_lang__ast_Signature){
        .pos = lp.pos,
        .has_semi = has_semi,
        .effect_params = effect_params,
        .pure_params = pure_params,
        .return_type = ret_type,
        .can_be_none = can_be_none,
    };
}

static batt_slice_m_batt_lang__ast_ContractClause batt_m_batt_lang__parser_Parser_parse_contracts(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_util__list__T_batt_lang__ast_ContractClause_List items = batt_m_util__list__T_batt_lang__ast_ContractClause_make(arena);
    while ((_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Newline) && ((_batt_call_fn_batt_m_batt_lang__parser_Parser_peek(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Requires) || (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Ensures))) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__token_Token kw = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
        const batt_m_batt_lang__ast_Expr *cond = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
        if (self->has_err) {
            batt_slice_m_batt_lang__ast_ContractClause empty = _batt_as_ro_slice_m_batt_lang__ast_ContractClause(_batt_new_slice_empty_m_batt_lang__ast_ContractClause(arena));
            return empty;
        }
        batt_m_util__list__T_batt_lang__ast_ContractClause_List_push(arena, &items, (batt_m_batt_lang__ast_ContractClause){
            .pos = kw.pos,
            .is_ensures = (kw.kind == batt_m_batt_lang__token_Kind_Ensures),
            .cond = cond,
        });
    }
    return batt_m_util__list__T_batt_lang__ast_ContractClause_List_slice(arena, &items);
}

static batt_slice_m_batt_lang__ast_WhenUnmut batt_m_batt_lang__parser_Parser_parse_when_clauses(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_slice_m_batt_lang__ast_WhenUnmut items = _batt_as_ro_slice_m_batt_lang__ast_WhenUnmut(_batt_new_slice_empty_m_batt_lang__ast_WhenUnmut(arena));
    while (((!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Newline)) && (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Ident)) && batt_text_eq(_batt_call_fn_batt_m_batt_lang__parser_Parser_peek(arena, self, __FILE__, __LINE__).lit, BATT_TEXT("when"))) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__token_Token ut = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__);
        if ((ut.kind != batt_m_batt_lang__token_Kind_Ident) || !batt_text_eq(ut.lit, BATT_TEXT("unmut"))) {
            batt_m_batt_lang__parser_Parser_fail(arena, self, ut.pos, BATT_TEXT("expected 'unmut' after 'when' (write 'when unmut T')"));
            return items;
        }
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        while (!self->has_err) {
            batt_m_batt_lang__token_Token nt = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
            if (self->has_err) {
                return items;
            }
            batt_mut_slice_m_batt_lang__ast_WhenUnmut next = _batt_new_slice_cap_m_batt_lang__ast_WhenUnmut(arena, batt_add_i64((int64_t)items->len, INT64_C(1)), __FILE__, __LINE__);
            {
                batt_slice_m_batt_lang__ast_WhenUnmut _batt_it_0 = items;
                for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                    batt_m_batt_lang__ast_WhenUnmut it = _batt_it_0->ptr[_batt_i_0];
                    _batt_mut_slice_push_m_batt_lang__ast_WhenUnmut(next, it, __FILE__, __LINE__);
                }
            }
            _batt_mut_slice_push_m_batt_lang__ast_WhenUnmut(next, (batt_m_batt_lang__ast_WhenUnmut){ .pos = nt.pos, .name = nt.lit }, __FILE__, __LINE__);
            items = _batt_as_ro_slice_m_batt_lang__ast_WhenUnmut(next);
            if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_Comma) {
                break;
            }
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        }
    }
    return items;
}

static batt_slice_m_batt_lang__ast_WhenUnmut batt_m_batt_lang__parser_Parser_parse_when_tail(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_slice_m_batt_lang__ast_WhenUnmut head) {
    batt_slice_m_batt_lang__ast_WhenUnmut tail = batt_m_batt_lang__parser_Parser_parse_when_clauses(arena, self);
    if (tail->len == 0) {
        return head;
    }
    batt_mut_slice_m_batt_lang__ast_WhenUnmut out = _batt_new_slice_cap_m_batt_lang__ast_WhenUnmut(arena, batt_add_i64((int64_t)head->len, (int64_t)tail->len), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_WhenUnmut _batt_it_0 = head;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_WhenUnmut w = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_m_batt_lang__ast_WhenUnmut(out, w, __FILE__, __LINE__);
        }
    }
    {
        batt_slice_m_batt_lang__ast_WhenUnmut _batt_it_1 = tail;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__ast_WhenUnmut w = _batt_it_1->ptr[_batt_i_1];
            _batt_mut_slice_push_m_batt_lang__ast_WhenUnmut(out, w, __FILE__, __LINE__);
        }
    }
    return _batt_as_ro_slice_m_batt_lang__ast_WhenUnmut(out);
}

static batt_slice_m_batt_lang__ast_UseTypeArg batt_m_batt_lang__parser_Parser_parse_use_type_args(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_LParen);
    batt_m_util__list__T_batt_lang__ast_UseTypeArg_List items = batt_m_util__list__T_batt_lang__ast_UseTypeArg_make(arena);
    while ((!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_RParen)) && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_Eof)) {
        batt_m_batt_lang__token_Token ptok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
        batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Assign);
        batt_m_batt_lang__ast_TypeExpr te = batt_m_batt_lang__parser_Parser_parse_type(arena, self);
        if (self->has_err) {
            batt_slice_m_batt_lang__ast_UseTypeArg empty = _batt_as_ro_slice_m_batt_lang__ast_UseTypeArg(_batt_new_slice_empty_m_batt_lang__ast_UseTypeArg(arena));
            return empty;
        }
        batt_m_util__list__T_batt_lang__ast_UseTypeArg_List_push(arena, &items, (batt_m_batt_lang__ast_UseTypeArg){ .pos = ptok.pos, .param_name = ptok.lit, .typ = te });
        if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Comma) {
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        } else {
            break;
        }
    }
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RParen);
    return batt_m_util__list__T_batt_lang__ast_UseTypeArg_List_slice(arena, &items);
}

static batt_slice_m_batt_lang__ast_UseDecl batt_m_batt_lang__parser_Parser_parse_use_decls(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_slice_m_batt_lang__ast_UseTypeArg empty_args = _batt_as_ro_slice_m_batt_lang__ast_UseTypeArg(_batt_new_slice_empty_m_batt_lang__ast_UseTypeArg(arena));
    batt_m_util__list__T_batt_lang__ast_UseDecl_List items = batt_m_util__list__T_batt_lang__ast_UseDecl_make(arena);
    while (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Use) {
        batt_m_batt_lang__token_Token use_tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__token_Token first_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
        if (self->has_err) {
            batt_slice_m_batt_lang__ast_UseDecl empty = _batt_as_ro_slice_m_batt_lang__ast_UseDecl(_batt_new_slice_empty_m_batt_lang__ast_UseDecl(arena));
            return empty;
        }
        batt_text pkg_name = BATT_TEXT("");
        batt_text mod_name = first_tok.lit;
        if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Dot) {
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
            batt_m_batt_lang__token_Token second_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
            if (self->has_err) {
                batt_slice_m_batt_lang__ast_UseDecl empty = _batt_as_ro_slice_m_batt_lang__ast_UseDecl(_batt_new_slice_empty_m_batt_lang__ast_UseDecl(arena));
                return empty;
            }
            pkg_name = first_tok.lit;
            mod_name = second_tok.lit;
        }
        batt_slice_m_batt_lang__ast_UseTypeArg uargs = empty_args;
        if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_LParen) {
            uargs = batt_m_batt_lang__parser_Parser_parse_use_type_args(arena, self);
            if (self->has_err) {
                batt_slice_m_batt_lang__ast_UseDecl empty = _batt_as_ro_slice_m_batt_lang__ast_UseDecl(_batt_new_slice_empty_m_batt_lang__ast_UseDecl(arena));
                return empty;
            }
        }
        batt_text alias = mod_name;
        if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_As) {
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
            batt_m_batt_lang__token_Token alias_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
            if (self->has_err) {
                batt_slice_m_batt_lang__ast_UseDecl empty = _batt_as_ro_slice_m_batt_lang__ast_UseDecl(_batt_new_slice_empty_m_batt_lang__ast_UseDecl(arena));
                return empty;
            }
            alias = alias_tok.lit;
        }
        batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
        if (self->has_err) {
            batt_slice_m_batt_lang__ast_UseDecl empty = _batt_as_ro_slice_m_batt_lang__ast_UseDecl(_batt_new_slice_empty_m_batt_lang__ast_UseDecl(arena));
            return empty;
        }
        batt_m_util__list__T_batt_lang__ast_UseDecl_List_push(arena, &items, (batt_m_batt_lang__ast_UseDecl){
            .pos = use_tok.pos,
            .pkg_name = pkg_name,
            .name = mod_name,
            .args = uargs,
            .alias = alias,
        });
    }
    return batt_m_util__list__T_batt_lang__ast_UseDecl_List_slice(arena, &items);
}

static batt_slice_m_batt_lang__ast_TypeParamDecl batt_m_batt_lang__parser_Parser_parse_type_param_decls(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_util__list__T_batt_lang__ast_TypeParamDecl_List items = batt_m_util__list__T_batt_lang__ast_TypeParamDecl_make(arena);
    while (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Param) {
        batt_m_batt_lang__token_Token pt = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
        bool unmut = false;
        if (((_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Ident) && batt_text_eq(_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).lit, BATT_TEXT("unmut"))) && (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Ident)) {
            unmut = true;
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        }
        batt_m_batt_lang__token_Token nt = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
        batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
        if (self->has_err) {
            batt_slice_m_batt_lang__ast_TypeParamDecl empty = _batt_as_ro_slice_m_batt_lang__ast_TypeParamDecl(_batt_new_slice_empty_m_batt_lang__ast_TypeParamDecl(arena));
            return empty;
        }
        batt_m_util__list__T_batt_lang__ast_TypeParamDecl_List_push(arena, &items, (batt_m_batt_lang__ast_TypeParamDecl){ .pos = pt.pos, .name = nt.lit, .unmut = unmut });
    }
    return batt_m_util__list__T_batt_lang__ast_TypeParamDecl_List_slice(arena, &items);
}

static batt_m_batt_lang__ast_RefinedTypeDecl batt_m_batt_lang__parser_Parser_parse_refined_type_rest(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_util__diag_Pos pos, batt_text name) {
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Assign);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_RefinedTypeDecl){
            .pos = pos,
            .name = name,
            .base_module = BATT_TEXT(""),
            .base_name = BATT_TEXT(""),
            .cond = batt_m_batt_lang__parser_fn_dummy_expr(arena, pos),
        };
    }
    batt_m_batt_lang__parser_TypeRef tr = batt_m_batt_lang__parser_Parser_parse_type_ref(arena, self);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_RefinedTypeDecl){
            .pos = pos,
            .name = name,
            .base_module = BATT_TEXT(""),
            .base_name = BATT_TEXT(""),
            .cond = batt_m_batt_lang__parser_fn_dummy_expr(arena, pos),
        };
    }
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Where);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_RefinedTypeDecl){
            .pos = pos,
            .name = name,
            .base_module = BATT_TEXT(""),
            .base_name = BATT_TEXT(""),
            .cond = batt_m_batt_lang__parser_fn_dummy_expr(arena, pos),
        };
    }
    const batt_m_batt_lang__ast_Expr *cond = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
    return (batt_m_batt_lang__ast_RefinedTypeDecl){
        .pos = pos,
        .name = name,
        .base_module = tr.module_name,
        .base_name = tr.name,
        .cond = cond,
    };
}

static batt_m_batt_lang__ast_RefinedTypeDecl batt_m_batt_lang__parser_Parser_parse_refined_type_decl(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token type_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Type);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_RefinedTypeDecl){
            .pos = type_tok.pos,
            .name = BATT_TEXT(""),
            .base_module = BATT_TEXT(""),
            .base_name = BATT_TEXT(""),
            .cond = batt_m_batt_lang__parser_fn_dummy_expr(arena, type_tok.pos),
        };
    }
    batt_m_batt_lang__token_Token name_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_RefinedTypeDecl){
            .pos = type_tok.pos,
            .name = BATT_TEXT(""),
            .base_module = BATT_TEXT(""),
            .base_name = BATT_TEXT(""),
            .cond = batt_m_batt_lang__parser_fn_dummy_expr(arena, type_tok.pos),
        };
    }
    return batt_m_batt_lang__parser_Parser_parse_refined_type_rest(arena, self, type_tok.pos, name_tok.lit);
}

static batt_m_batt_lang__ast_FieldDecl batt_m_batt_lang__parser_Parser_parse_field_decl(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token name_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_FieldDecl){
            .pos = name_tok.pos,
            .name = BATT_TEXT(""),
            .typ = batt_m_batt_lang__parser_fn_dummy_type(arena, name_tok.pos),
        };
    }
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Colon);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_FieldDecl){
            .pos = name_tok.pos,
            .name = BATT_TEXT(""),
            .typ = batt_m_batt_lang__parser_fn_dummy_type(arena, name_tok.pos),
        };
    }
    batt_m_batt_lang__ast_TypeExpr typ = batt_m_batt_lang__parser_Parser_parse_type(arena, self);
    return (batt_m_batt_lang__ast_FieldDecl){ .pos = name_tok.pos, .name = name_tok.lit, .typ = typ };
}

static batt_m_batt_lang__ast_StructDecl batt_m_batt_lang__parser_Parser_parse_struct_decl_ex(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, bool is_impl, bool is_opaque, bool is_sealed, batt_m_util__diag_Pos start_pos) {
    batt_m_batt_lang__token_Token st_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Struct);
    batt_m_util__diag_Pos pos = start_pos;
    if ((!is_impl && !is_opaque) && !is_sealed) {
        pos = st_tok.pos;
    }
    batt_slice_m_batt_lang__ast_FieldDecl empty_fields = _batt_as_ro_slice_m_batt_lang__ast_FieldDecl(_batt_new_slice_empty_m_batt_lang__ast_FieldDecl(arena));
    if (self->has_err) {
        return (batt_m_batt_lang__ast_StructDecl){
            .pos = pos,
            .is_impl = is_impl,
            .is_opaque = is_opaque,
            .is_sealed = is_sealed,
            .name = BATT_TEXT(""),
            .fields = empty_fields,
        };
    }
    batt_m_batt_lang__token_Token name_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_StructDecl){
            .pos = pos,
            .is_impl = is_impl,
            .is_opaque = is_opaque,
            .is_sealed = is_sealed,
            .name = BATT_TEXT(""),
            .fields = empty_fields,
        };
    }
    if (is_opaque) {
        return (batt_m_batt_lang__ast_StructDecl){
            .pos = pos,
            .is_impl = false,
            .is_opaque = true,
            .is_sealed = false,
            .name = name_tok.lit,
            .fields = empty_fields,
        };
    }
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_LBrace);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_StructDecl){
            .pos = pos,
            .is_impl = is_impl,
            .is_opaque = false,
            .is_sealed = is_sealed,
            .name = BATT_TEXT(""),
            .fields = empty_fields,
        };
    }
    batt_m_batt_lang__parser_Parser_skip_optional_newline(arena, self);
    batt_m_batt_lang__ast_FieldDecl first = batt_m_batt_lang__parser_Parser_parse_field_decl(arena, self);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_StructDecl){
            .pos = pos,
            .is_impl = is_impl,
            .is_opaque = false,
            .is_sealed = is_sealed,
            .name = BATT_TEXT(""),
            .fields = empty_fields,
        };
    }
    batt_m_util__list__T_batt_lang__ast_FieldDecl_List fields = batt_m_util__list__T_batt_lang__ast_FieldDecl_make(arena);
    batt_m_util__list__T_batt_lang__ast_FieldDecl_List_push(arena, &fields, first);
    while (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Comma) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__parser_Parser_skip_optional_newline(arena, self);
        if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_RBrace) {
            break;
        }
        batt_m_batt_lang__ast_FieldDecl field = batt_m_batt_lang__parser_Parser_parse_field_decl(arena, self);
        if (self->has_err) {
            return (batt_m_batt_lang__ast_StructDecl){
                .pos = pos,
                .is_impl = is_impl,
                .is_opaque = false,
                .is_sealed = is_sealed,
                .name = BATT_TEXT(""),
                .fields = empty_fields,
            };
        }
        batt_m_util__list__T_batt_lang__ast_FieldDecl_List_push(arena, &fields, field);
    }
    batt_m_batt_lang__parser_Parser_skip_optional_newline(arena, self);
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RBrace);
    return (batt_m_batt_lang__ast_StructDecl){
        .pos = pos,
        .is_impl = is_impl,
        .is_opaque = false,
        .is_sealed = is_sealed,
        .name = name_tok.lit,
        .fields = batt_m_util__list__T_batt_lang__ast_FieldDecl_List_slice(arena, &fields),
    };
}

static batt_m_batt_lang__ast_StructDecl batt_m_batt_lang__parser_Parser_parse_struct_decl(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    return _batt_call_fn_batt_m_batt_lang__parser_Parser_parse_struct_decl_ex(arena, self, false, false, false, _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).pos, __FILE__, __LINE__);
}

static batt_m_batt_lang__ast_Enumerator batt_m_batt_lang__parser_Parser_parse_enumerator(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token name_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_Enumerator){
            .pos = name_tok.pos,
            .name = BATT_TEXT(""),
            .value = BATT_TEXT(""),
            .payload = ((batt_m_batt_lang__ast_OptTypeExpr){ .tag = batt_m_batt_lang__ast_OptTypeExpr_tag_None }),
        };
    }
    if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Assign) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__token_Token val_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Decimal);
        return (batt_m_batt_lang__ast_Enumerator){
            .pos = name_tok.pos,
            .name = name_tok.lit,
            .value = val_tok.lit,
            .payload = ((batt_m_batt_lang__ast_OptTypeExpr){ .tag = batt_m_batt_lang__ast_OptTypeExpr_tag_None }),
        };
    }
    if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_LParen) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__ast_TypeExpr typ = batt_m_batt_lang__parser_Parser_parse_type(arena, self);
        if (self->has_err) {
            return (batt_m_batt_lang__ast_Enumerator){
                .pos = name_tok.pos,
                .name = name_tok.lit,
                .value = BATT_TEXT(""),
                .payload = ((batt_m_batt_lang__ast_OptTypeExpr){ .tag = batt_m_batt_lang__ast_OptTypeExpr_tag_None }),
            };
        }
        batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RParen);
        return (batt_m_batt_lang__ast_Enumerator){
            .pos = name_tok.pos,
            .name = name_tok.lit,
            .value = BATT_TEXT(""),
            .payload = (batt_m_batt_lang__ast_OptTypeExpr){ .tag = batt_m_batt_lang__ast_OptTypeExpr_tag_Some, .data = { .Some = typ } },
        };
    }
    return (batt_m_batt_lang__ast_Enumerator){
        .pos = name_tok.pos,
        .name = name_tok.lit,
        .value = BATT_TEXT(""),
        .payload = ((batt_m_batt_lang__ast_OptTypeExpr){ .tag = batt_m_batt_lang__ast_OptTypeExpr_tag_None }),
    };
}

static batt_m_batt_lang__ast_EnumDecl batt_m_batt_lang__parser_Parser_parse_enum_decl_ex(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, bool is_impl, bool is_opaque, bool is_sealed, batt_m_util__diag_Pos start_pos) {
    batt_m_batt_lang__token_Token enum_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Enum);
    batt_m_util__diag_Pos pos = start_pos;
    if ((!is_impl && !is_opaque) && !is_sealed) {
        pos = enum_tok.pos;
    }
    batt_slice_m_batt_lang__ast_Enumerator empty_items = _batt_as_ro_slice_m_batt_lang__ast_Enumerator(_batt_new_slice_empty_m_batt_lang__ast_Enumerator(arena));
    if (self->has_err) {
        return (batt_m_batt_lang__ast_EnumDecl){
            .pos = pos,
            .is_impl = is_impl,
            .is_opaque = is_opaque,
            .is_sealed = is_sealed,
            .name = BATT_TEXT(""),
            .items = empty_items,
        };
    }
    batt_m_batt_lang__token_Token name_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_EnumDecl){
            .pos = pos,
            .is_impl = is_impl,
            .is_opaque = is_opaque,
            .is_sealed = is_sealed,
            .name = BATT_TEXT(""),
            .items = empty_items,
        };
    }
    if (is_opaque) {
        return (batt_m_batt_lang__ast_EnumDecl){
            .pos = pos,
            .is_impl = false,
            .is_opaque = true,
            .is_sealed = false,
            .name = name_tok.lit,
            .items = empty_items,
        };
    }
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_LBrace);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_EnumDecl){
            .pos = pos,
            .is_impl = is_impl,
            .is_opaque = false,
            .is_sealed = is_sealed,
            .name = BATT_TEXT(""),
            .items = empty_items,
        };
    }
    batt_m_batt_lang__parser_Parser_skip_optional_newline(arena, self);
    batt_m_batt_lang__ast_Enumerator first = batt_m_batt_lang__parser_Parser_parse_enumerator(arena, self);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_EnumDecl){
            .pos = pos,
            .is_impl = is_impl,
            .is_opaque = false,
            .is_sealed = is_sealed,
            .name = BATT_TEXT(""),
            .items = empty_items,
        };
    }
    batt_m_util__list__T_batt_lang__ast_Enumerator_List items = batt_m_util__list__T_batt_lang__ast_Enumerator_make(arena);
    batt_m_util__list__T_batt_lang__ast_Enumerator_List_push(arena, &items, first);
    while (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Comma) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__parser_Parser_skip_optional_newline(arena, self);
        if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_RBrace) {
            break;
        }
        batt_m_batt_lang__ast_Enumerator item = batt_m_batt_lang__parser_Parser_parse_enumerator(arena, self);
        if (self->has_err) {
            return (batt_m_batt_lang__ast_EnumDecl){
                .pos = pos,
                .is_impl = is_impl,
                .is_opaque = false,
                .is_sealed = is_sealed,
                .name = BATT_TEXT(""),
                .items = empty_items,
            };
        }
        batt_m_util__list__T_batt_lang__ast_Enumerator_List_push(arena, &items, item);
    }
    batt_m_batt_lang__parser_Parser_skip_optional_newline(arena, self);
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RBrace);
    return (batt_m_batt_lang__ast_EnumDecl){
        .pos = pos,
        .is_impl = is_impl,
        .is_opaque = false,
        .is_sealed = is_sealed,
        .name = name_tok.lit,
        .items = batt_m_util__list__T_batt_lang__ast_Enumerator_List_slice(arena, &items),
    };
}

static batt_m_batt_lang__ast_EnumDecl batt_m_batt_lang__parser_Parser_parse_enum_decl(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    return _batt_call_fn_batt_m_batt_lang__parser_Parser_parse_enum_decl_ex(arena, self, false, false, false, _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).pos, __FILE__, __LINE__);
}

static batt_m_batt_lang__ast_FuncDecl batt_m_batt_lang__parser_Parser_parse_func_decl_with_impl(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, bool is_impl, batt_m_util__diag_Pos impl_pos) {
    batt_m_util__diag_Pos start_pos = impl_pos;
    if (!is_impl) {
        start_pos = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).pos;
    }
    bool is_arena = (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Arena);
    if (is_arena) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
    }
    batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Fn);
    batt_slice_m_batt_lang__ast_ContractClause empty_contracts = _batt_as_ro_slice_m_batt_lang__ast_ContractClause(_batt_new_slice_empty_m_batt_lang__ast_ContractClause(arena));
    batt_slice_m_batt_lang__ast_WhenUnmut no_when = _batt_as_ro_slice_m_batt_lang__ast_WhenUnmut(_batt_new_slice_empty_m_batt_lang__ast_WhenUnmut(arena));
    if (self->has_err) {
        return (batt_m_batt_lang__ast_FuncDecl){
            .pos = start_pos,
            .is_impl = is_impl,
            .is_arena = is_arena,
            .recv_type = BATT_TEXT(""),
            .recv_mutate = false,
            .name = BATT_TEXT(""),
            .sig = batt_m_batt_lang__parser_fn_dummy_sig(arena, start_pos),
            .contracts = empty_contracts,
            .when_unmut = no_when,
            .body = batt_m_batt_lang__parser_fn_dummy_block(arena, start_pos),
        };
    }
    batt_m_batt_lang__token_Token name_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_FuncDecl){
            .pos = start_pos,
            .is_impl = is_impl,
            .is_arena = is_arena,
            .recv_type = BATT_TEXT(""),
            .recv_mutate = false,
            .name = BATT_TEXT(""),
            .sig = batt_m_batt_lang__parser_fn_dummy_sig(arena, start_pos),
            .contracts = empty_contracts,
            .when_unmut = no_when,
            .body = batt_m_batt_lang__parser_fn_dummy_block(arena, start_pos),
        };
    }
    batt_text recv_type = BATT_TEXT("");
    bool recv_mutate = false;
    batt_text fn_name = name_tok.lit;
    if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Dot) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        recv_type = name_tok.lit;
        if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Hash) {
            recv_mutate = true;
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        }
        batt_m_batt_lang__token_Token m_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
        if (self->has_err) {
            return (batt_m_batt_lang__ast_FuncDecl){
                .pos = start_pos,
                .is_impl = is_impl,
                .is_arena = is_arena,
                .recv_type = BATT_TEXT(""),
                .recv_mutate = false,
                .name = BATT_TEXT(""),
                .sig = batt_m_batt_lang__parser_fn_dummy_sig(arena, start_pos),
                .contracts = empty_contracts,
                .when_unmut = no_when,
                .body = batt_m_batt_lang__parser_fn_dummy_block(arena, start_pos),
            };
        }
        fn_name = m_tok.lit;
    }
    batt_m_batt_lang__ast_Signature sig = batt_m_batt_lang__parser_Parser_parse_signature(arena, self);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_FuncDecl){
            .pos = start_pos,
            .is_impl = is_impl,
            .is_arena = is_arena,
            .recv_type = recv_type,
            .recv_mutate = recv_mutate,
            .name = fn_name,
            .sig = sig,
            .contracts = empty_contracts,
            .when_unmut = no_when,
            .body = batt_m_batt_lang__parser_fn_dummy_block(arena, start_pos),
        };
    }
    batt_slice_m_batt_lang__ast_WhenUnmut when_a = batt_m_batt_lang__parser_Parser_parse_when_clauses(arena, self);
    batt_slice_m_batt_lang__ast_ContractClause contracts = batt_m_batt_lang__parser_Parser_parse_contracts(arena, self);
    batt_slice_m_batt_lang__ast_WhenUnmut when_unmut = batt_m_batt_lang__parser_Parser_parse_when_tail(arena, self, when_a);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_FuncDecl){
            .pos = start_pos,
            .is_impl = is_impl,
            .is_arena = is_arena,
            .recv_type = recv_type,
            .recv_mutate = recv_mutate,
            .name = fn_name,
            .sig = sig,
            .contracts = contracts,
            .when_unmut = when_unmut,
            .body = batt_m_batt_lang__parser_fn_dummy_block(arena, start_pos),
        };
    }
    batt_m_batt_lang__parser_Parser_skip_optional_newline(arena, self);
    const batt_m_batt_lang__ast_Block *body = batt_m_batt_lang__parser_Parser_parse_block(arena, self);
    return (batt_m_batt_lang__ast_FuncDecl){
        .pos = start_pos,
        .is_impl = is_impl,
        .is_arena = is_arena,
        .recv_type = recv_type,
        .recv_mutate = recv_mutate,
        .name = fn_name,
        .sig = sig,
        .contracts = contracts,
        .when_unmut = when_unmut,
        .body = body,
    };
}

static batt_m_batt_lang__ast_FnShapeDecl batt_m_batt_lang__parser_Parser_parse_fnshape_decl(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token fs_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_FnShape);
    batt_m_batt_lang__token_Token name_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
    batt_m_batt_lang__ast_Signature sig = batt_m_batt_lang__parser_Parser_parse_signature(arena, self);
    return (batt_m_batt_lang__ast_FnShapeDecl){ .pos = fs_tok.pos, .name = name_tok.lit, .sig = sig };
}

static batt_m_batt_lang__ast_HeaderFile batt_m_batt_lang__parser_Parser_parse_header_file(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_text filename) {
    batt_m_util__diag_Pos plat_pos = _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, INT64_C(0), INT64_C(0), __FILE__, __LINE__);
    batt_text plat_name = BATT_TEXT("");
    if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Platform) {
        batt_m_batt_lang__token_Token pt = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__token_Token nt = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
        batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
        plat_pos = pt.pos;
        plat_name = nt.lit;
    }
    if ((batt_text_ends_with(filename, BATT_TEXT(".h.bt")) && !batt_text_ends_with(filename, BATT_TEXT(".ph.bt"))) && !batt_text_is_empty(plat_name)) {
        batt_m_batt_lang__parser_Parser_fail(arena, self, plat_pos, BATT_TEXT("pure header '.h.bt' cannot declare 'platform' (use '.ph.bt')"));
    }
    if (batt_text_ends_with(filename, BATT_TEXT(".ph.bt")) && batt_text_is_empty(plat_name)) {
        batt_m_batt_lang__parser_Parser_fail(arena, self, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, INT64_C(1), INT64_C(1), __FILE__, __LINE__), BATT_TEXT("platform header '.ph.bt' must declare 'platform <name>'"));
    }
    batt_slice_m_batt_lang__ast_TypeParamDecl type_params = batt_m_batt_lang__parser_Parser_parse_type_param_decls(arena, self);
    batt_slice_m_batt_lang__ast_UseDecl uses = batt_m_batt_lang__parser_Parser_parse_use_decls(arena, self);
    batt_m_util__list__T_batt_lang__ast_RefinedTypeDecl_List types = batt_m_util__list__T_batt_lang__ast_RefinedTypeDecl_make(arena);
    batt_m_util__list__T_batt_lang__ast_FnShapeDecl_List fn_shapes = batt_m_util__list__T_batt_lang__ast_FnShapeDecl_make(arena);
    batt_m_util__list__T_batt_lang__ast_StructDecl_List structs = batt_m_util__list__T_batt_lang__ast_StructDecl_make(arena);
    batt_m_util__list__T_batt_lang__ast_EnumDecl_List enums = batt_m_util__list__T_batt_lang__ast_EnumDecl_make(arena);
    batt_m_util__list__T_batt_lang__ast_FuncSigDecl_List funcs = batt_m_util__list__T_batt_lang__ast_FuncSigDecl_make(arena);
    while (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_Eof)) {
        batt_m_batt_lang__token_Kind k = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind;
        if (k == batt_m_batt_lang__token_Kind_Type) {
            batt_m_batt_lang__ast_RefinedTypeDecl rt = batt_m_batt_lang__parser_Parser_parse_refined_type_decl(arena, self);
            batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
            batt_m_util__list__T_batt_lang__ast_RefinedTypeDecl_List_push(arena, &types, rt);
        } else if (k == batt_m_batt_lang__token_Kind_FnShape) {
            batt_m_batt_lang__ast_FnShapeDecl fsh = batt_m_batt_lang__parser_Parser_parse_fnshape_decl(arena, self);
            batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
            batt_m_util__list__T_batt_lang__ast_FnShapeDecl_List_push(arena, &fn_shapes, fsh);
        } else if (k == batt_m_batt_lang__token_Kind_Opaque) {
            batt_m_batt_lang__token_Token op_tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
            batt_m_batt_lang__token_Kind nk = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind;
            if (nk == batt_m_batt_lang__token_Kind_Struct) {
                batt_m_batt_lang__ast_StructDecl st = _batt_call_fn_batt_m_batt_lang__parser_Parser_parse_struct_decl_ex(arena, self, false, true, false, op_tok.pos, __FILE__, __LINE__);
                batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
                batt_m_util__list__T_batt_lang__ast_StructDecl_List_push(arena, &structs, st);
            } else if (nk == batt_m_batt_lang__token_Kind_Enum) {
                batt_m_batt_lang__ast_EnumDecl en = _batt_call_fn_batt_m_batt_lang__parser_Parser_parse_enum_decl_ex(arena, self, false, true, false, op_tok.pos, __FILE__, __LINE__);
                batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
                batt_m_util__list__T_batt_lang__ast_EnumDecl_List_push(arena, &enums, en);
            } else {
                batt_m_batt_lang__parser_Parser_fail_expected(arena, self, _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).pos, BATT_TEXT("'struct' or 'enum' after 'opaque'"), nk);
            }
        } else if (k == batt_m_batt_lang__token_Kind_Sealed) {
            batt_m_batt_lang__token_Token sd_tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
            batt_m_batt_lang__token_Kind nk = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind;
            if (nk == batt_m_batt_lang__token_Kind_Struct) {
                batt_m_batt_lang__ast_StructDecl st = _batt_call_fn_batt_m_batt_lang__parser_Parser_parse_struct_decl_ex(arena, self, false, false, true, sd_tok.pos, __FILE__, __LINE__);
                batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
                batt_m_util__list__T_batt_lang__ast_StructDecl_List_push(arena, &structs, st);
            } else if (nk == batt_m_batt_lang__token_Kind_Enum) {
                batt_m_batt_lang__ast_EnumDecl en = _batt_call_fn_batt_m_batt_lang__parser_Parser_parse_enum_decl_ex(arena, self, false, false, true, sd_tok.pos, __FILE__, __LINE__);
                batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
                batt_m_util__list__T_batt_lang__ast_EnumDecl_List_push(arena, &enums, en);
            } else {
                batt_m_batt_lang__parser_Parser_fail_expected(arena, self, _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).pos, BATT_TEXT("'struct' or 'enum' after 'sealed'"), nk);
            }
        } else if (k == batt_m_batt_lang__token_Kind_Struct) {
            batt_m_batt_lang__ast_StructDecl st = batt_m_batt_lang__parser_Parser_parse_struct_decl(arena, self);
            batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
            batt_m_util__list__T_batt_lang__ast_StructDecl_List_push(arena, &structs, st);
        } else if (k == batt_m_batt_lang__token_Kind_Enum) {
            batt_m_batt_lang__ast_EnumDecl en = batt_m_batt_lang__parser_Parser_parse_enum_decl(arena, self);
            batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
            batt_m_util__list__T_batt_lang__ast_EnumDecl_List_push(arena, &enums, en);
        } else if (k == batt_m_batt_lang__token_Kind_Fn) {
            batt_m_batt_lang__token_Token fn_tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
            batt_m_batt_lang__token_Token name_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
            batt_text recv_type = BATT_TEXT("");
            bool recv_mutate = false;
            batt_text fn_name = name_tok.lit;
            if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Dot)) {
                _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
                recv_type = name_tok.lit;
                if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Hash) {
                    recv_mutate = true;
                    _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
                }
                batt_m_batt_lang__token_Token m_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
                fn_name = m_tok.lit;
            }
            batt_m_batt_lang__ast_Signature sig = batt_m_batt_lang__parser_Parser_parse_signature(arena, self);
            batt_slice_m_batt_lang__ast_WhenUnmut when_a = batt_m_batt_lang__parser_Parser_parse_when_clauses(arena, self);
            batt_slice_m_batt_lang__ast_ContractClause contracts = batt_m_batt_lang__parser_Parser_parse_contracts(arena, self);
            batt_slice_m_batt_lang__ast_WhenUnmut when_unmut = batt_m_batt_lang__parser_Parser_parse_when_tail(arena, self, when_a);
            batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
            batt_m_util__list__T_batt_lang__ast_FuncSigDecl_List_push(arena, &funcs, (batt_m_batt_lang__ast_FuncSigDecl){
                .pos = fn_tok.pos,
                .recv_type = recv_type,
                .recv_mutate = recv_mutate,
                .name = fn_name,
                .sig = sig,
                .contracts = contracts,
                .when_unmut = when_unmut,
            });
        } else if (k == batt_m_batt_lang__token_Kind_Arena) {
            batt_m_batt_lang__parser_Parser_fail(arena, self, _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).pos, BATT_TEXT("'arena' is not written in a header (write it on the definition)"));
        } else {
            batt_m_batt_lang__token_Token tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__);
            batt_m_batt_lang__parser_Parser_fail_expected(arena, self, tok.pos, BATT_TEXT("header declaration"), tok.kind);
        }
    }
    return (batt_m_batt_lang__ast_HeaderFile){
        .filename = filename,
        .platform_pos = plat_pos,
        .platform_name = plat_name,
        .type_params = type_params,
        .uses = uses,
        .types = batt_m_util__list__T_batt_lang__ast_RefinedTypeDecl_List_slice(arena, &types),
        .fn_shapes = batt_m_util__list__T_batt_lang__ast_FnShapeDecl_List_slice(arena, &fn_shapes),
        .structs = batt_m_util__list__T_batt_lang__ast_StructDecl_List_slice(arena, &structs),
        .enums = batt_m_util__list__T_batt_lang__ast_EnumDecl_List_slice(arena, &enums),
        .func_sigs = batt_m_util__list__T_batt_lang__ast_FuncSigDecl_List_slice(arena, &funcs),
    };
}

static batt_m_batt_lang__ast_TestDecl batt_m_batt_lang__parser_Parser_parse_test_decl(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_batt_lang__ast_TestKind kind) {
    batt_m_batt_lang__token_Token tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
    batt_m_batt_lang__token_Token name_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_String);
    if (self->has_err) {
        return (batt_m_batt_lang__ast_TestDecl){
            .pos = tok.pos,
            .kind = kind,
            .name = BATT_TEXT(""),
            .expect_msg = BATT_TEXT(""),
            .body = batt_m_batt_lang__parser_fn_dummy_block(arena, tok.pos),
        };
    }
    batt_text expect_msg = BATT_TEXT("");
    if (kind == batt_m_batt_lang__ast_TestKind_Trap) {
        batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Comma);
        batt_m_batt_lang__token_Token expect_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_String);
        if (self->has_err) {
            return (batt_m_batt_lang__ast_TestDecl){
                .pos = tok.pos,
                .kind = kind,
                .name = name_tok.lit,
                .expect_msg = BATT_TEXT(""),
                .body = batt_m_batt_lang__parser_fn_dummy_block(arena, tok.pos),
            };
        }
        if (batt_text_is_empty(expect_tok.lit)) {
            batt_m_batt_lang__parser_Parser_fail(arena, self, expect_tok.pos, BATT_TEXT("trap expected message cannot be empty"));
            return (batt_m_batt_lang__ast_TestDecl){
                .pos = tok.pos,
                .kind = kind,
                .name = name_tok.lit,
                .expect_msg = BATT_TEXT(""),
                .body = batt_m_batt_lang__parser_fn_dummy_block(arena, tok.pos),
            };
        }
        {
            batt_text _batt_it_0 = expect_tok.lit;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0.len; _batt_i_0++) {
                uint8_t b = _batt_it_0.ptr[_batt_i_0];
                if (b == (uint8_t)0) {
                    batt_m_batt_lang__parser_Parser_fail(arena, self, expect_tok.pos, BATT_TEXT("trap expected message cannot contain NUL byte"));
                    return (batt_m_batt_lang__ast_TestDecl){
                        .pos = tok.pos,
                        .kind = kind,
                        .name = name_tok.lit,
                        .expect_msg = BATT_TEXT(""),
                        .body = batt_m_batt_lang__parser_fn_dummy_block(arena, tok.pos),
                    };
                }
            }
        }
        expect_msg = expect_tok.lit;
    }
    batt_m_batt_lang__parser_Parser_skip_optional_newline(arena, self);
    const batt_m_batt_lang__ast_Block *body = batt_m_batt_lang__parser_Parser_parse_block(arena, self);
    return (batt_m_batt_lang__ast_TestDecl){
        .pos = tok.pos,
        .kind = kind,
        .name = name_tok.lit,
        .expect_msg = expect_msg,
        .body = body,
    };
}

static batt_m_batt_lang__ast_SourceFile batt_m_batt_lang__parser_Parser_parse_source_file(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_text filename) {
    batt_m_util__diag_Pos plat_pos = _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, INT64_C(0), INT64_C(0), __FILE__, __LINE__);
    batt_text plat_name = BATT_TEXT("");
    if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Platform) {
        batt_m_batt_lang__token_Token pt = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__token_Token nt = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
        batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
        plat_pos = pt.pos;
        plat_name = nt.lit;
    }
    if (batt_text_ends_with(filename, BATT_TEXT(".p.bt"))) {
        if (batt_text_is_empty(plat_name)) {
            batt_m_batt_lang__parser_Parser_fail(arena, self, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, INT64_C(1), INT64_C(1), __FILE__, __LINE__), BATT_TEXT("platform source '.p.bt' must declare 'platform <name>'"));
        }
    } else if (((((batt_text_ends_with(filename, BATT_TEXT(".bt")) && !batt_text_ends_with(filename, BATT_TEXT(".h.bt"))) && !batt_text_ends_with(filename, BATT_TEXT(".ph.bt"))) && !batt_text_ends_with(filename, BATT_TEXT(".platform.bt"))) && !batt_text_ends_with(filename, BATT_TEXT(".effect.bt"))) && !batt_text_is_empty(plat_name)) {
        batt_m_batt_lang__parser_Parser_fail(arena, self, plat_pos, BATT_TEXT("pure source '.bt' cannot declare 'platform' (use '.p.bt')"));
    }
    batt_slice_m_batt_lang__ast_UseDecl uses = batt_m_batt_lang__parser_Parser_parse_use_decls(arena, self);
    batt_m_util__list__T_batt_lang__ast_RefinedTypeDecl_List types = batt_m_util__list__T_batt_lang__ast_RefinedTypeDecl_make(arena);
    batt_m_util__list__T_batt_lang__ast_FnShapeDecl_List fn_shapes = batt_m_util__list__T_batt_lang__ast_FnShapeDecl_make(arena);
    batt_m_util__list__T_batt_lang__ast_StructDecl_List structs = batt_m_util__list__T_batt_lang__ast_StructDecl_make(arena);
    batt_m_util__list__T_batt_lang__ast_EnumDecl_List enums = batt_m_util__list__T_batt_lang__ast_EnumDecl_make(arena);
    batt_m_util__list__T_batt_lang__ast_FuncDecl_List funcs = batt_m_util__list__T_batt_lang__ast_FuncDecl_make(arena);
    batt_m_util__list__T_batt_lang__ast_TestDecl_List tests = batt_m_util__list__T_batt_lang__ast_TestDecl_make(arena);
    while (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_Eof)) {
        batt_m_batt_lang__token_Kind k = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind;
        if (k == batt_m_batt_lang__token_Kind_Type) {
            batt_m_batt_lang__ast_RefinedTypeDecl rt = batt_m_batt_lang__parser_Parser_parse_refined_type_decl(arena, self);
            batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
            batt_m_util__list__T_batt_lang__ast_RefinedTypeDecl_List_push(arena, &types, rt);
        } else if (k == batt_m_batt_lang__token_Kind_FnShape) {
            batt_m_batt_lang__ast_FnShapeDecl fsh = batt_m_batt_lang__parser_Parser_parse_fnshape_decl(arena, self);
            batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
            batt_m_util__list__T_batt_lang__ast_FnShapeDecl_List_push(arena, &fn_shapes, fsh);
        } else if (k == batt_m_batt_lang__token_Kind_Struct) {
            batt_m_batt_lang__ast_StructDecl st = batt_m_batt_lang__parser_Parser_parse_struct_decl(arena, self);
            batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
            batt_m_util__list__T_batt_lang__ast_StructDecl_List_push(arena, &structs, st);
        } else if (k == batt_m_batt_lang__token_Kind_Enum) {
            batt_m_batt_lang__ast_EnumDecl en = batt_m_batt_lang__parser_Parser_parse_enum_decl(arena, self);
            batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
            batt_m_util__list__T_batt_lang__ast_EnumDecl_List_push(arena, &enums, en);
        } else if (k == batt_m_batt_lang__token_Kind_Impl) {
            batt_m_batt_lang__token_Token impl_tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
            batt_m_batt_lang__token_Kind nk = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind;
            if (nk == batt_m_batt_lang__token_Kind_Struct) {
                batt_m_batt_lang__ast_StructDecl st = _batt_call_fn_batt_m_batt_lang__parser_Parser_parse_struct_decl_ex(arena, self, true, false, false, impl_tok.pos, __FILE__, __LINE__);
                batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
                batt_m_util__list__T_batt_lang__ast_StructDecl_List_push(arena, &structs, st);
            } else if (nk == batt_m_batt_lang__token_Kind_Enum) {
                batt_m_batt_lang__ast_EnumDecl en = _batt_call_fn_batt_m_batt_lang__parser_Parser_parse_enum_decl_ex(arena, self, true, false, false, impl_tok.pos, __FILE__, __LINE__);
                batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
                batt_m_util__list__T_batt_lang__ast_EnumDecl_List_push(arena, &enums, en);
            } else if ((nk == batt_m_batt_lang__token_Kind_Fn) || (nk == batt_m_batt_lang__token_Kind_Arena)) {
                batt_m_batt_lang__ast_FuncDecl f = batt_m_batt_lang__parser_Parser_parse_func_decl_with_impl(arena, self, true, impl_tok.pos);
                batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
                batt_m_util__list__T_batt_lang__ast_FuncDecl_List_push(arena, &funcs, f);
            } else {
                batt_m_batt_lang__parser_Parser_fail_expected(arena, self, _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).pos, BATT_TEXT("'fn', 'arena fn', 'struct', or 'enum' after 'impl'"), nk);
            }
        } else if (((k == batt_m_batt_lang__token_Kind_Test) || (k == batt_m_batt_lang__token_Kind_Smoke)) || (k == batt_m_batt_lang__token_Kind_Trap)) {
            batt_m_batt_lang__ast_TestKind tkind = batt_m_batt_lang__ast_TestKind_Test;
            if (k == batt_m_batt_lang__token_Kind_Smoke) {
                tkind = batt_m_batt_lang__ast_TestKind_Smoke;
            } else if (k == batt_m_batt_lang__token_Kind_Trap) {
                tkind = batt_m_batt_lang__ast_TestKind_Trap;
            }
            batt_m_batt_lang__ast_TestDecl td = batt_m_batt_lang__parser_Parser_parse_test_decl(arena, self, tkind);
            if (!self->has_err && !batt_text_ends_with(filename, BATT_TEXT(".test.bt"))) {
                batt_m_batt_lang__parser_Parser_fail(arena, self, td.pos, BATT_TEXT("'test', 'smoke', and 'trap' declarations are only allowed in '.test.bt' files"));
            }
            batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
            batt_m_util__list__T_batt_lang__ast_TestDecl_List_push(arena, &tests, td);
        } else {
            batt_m_batt_lang__ast_FuncDecl f = batt_m_batt_lang__parser_Parser_parse_func_decl_with_impl(arena, self, false, _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).pos);
            batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
            batt_m_util__list__T_batt_lang__ast_FuncDecl_List_push(arena, &funcs, f);
        }
    }
    return (batt_m_batt_lang__ast_SourceFile){
        .filename = filename,
        .platform_pos = plat_pos,
        .platform_name = plat_name,
        .uses = uses,
        .types = batt_m_util__list__T_batt_lang__ast_RefinedTypeDecl_List_slice(arena, &types),
        .fn_shapes = batt_m_util__list__T_batt_lang__ast_FnShapeDecl_List_slice(arena, &fn_shapes),
        .structs = batt_m_util__list__T_batt_lang__ast_StructDecl_List_slice(arena, &structs),
        .enums = batt_m_util__list__T_batt_lang__ast_EnumDecl_List_slice(arena, &enums),
        .funcs = batt_m_util__list__T_batt_lang__ast_FuncDecl_List_slice(arena, &funcs),
        .tests = batt_m_util__list__T_batt_lang__ast_TestDecl_List_slice(arena, &tests),
    };
}

static batt_m_batt_lang__ast_EffectItem batt_m_batt_lang__parser_Parser_parse_effect_item(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__);
    if (tok.kind == batt_m_batt_lang__token_Kind_Type) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__token_Token name = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
        if (!self->has_err) {
            if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_Assign) {
                batt_m_batt_lang__parser_Parser_fail(arena, self, tok.pos, BATT_TEXT("opaque 'type' is not allowed in '.effect.bt' (use 'effect' or refined 'type T = Base where ...')"));
                return (batt_m_batt_lang__ast_EffectItem){ .tag = batt_m_batt_lang__ast_EffectItem_tag_Effect, .data = { .Effect = (batt_m_batt_lang__ast_EffectDecl){ .pos = tok.pos, .name = BATT_TEXT("") } } };
            }
            return (batt_m_batt_lang__ast_EffectItem){ .tag = batt_m_batt_lang__ast_EffectItem_tag_RefinedType, .data = { .RefinedType = batt_m_batt_lang__parser_Parser_parse_refined_type_rest(arena, self, tok.pos, name.lit) } };
        }
        return (batt_m_batt_lang__ast_EffectItem){ .tag = batt_m_batt_lang__ast_EffectItem_tag_Effect, .data = { .Effect = (batt_m_batt_lang__ast_EffectDecl){ .pos = tok.pos, .name = BATT_TEXT("") } } };
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_FnShape) {
        return (batt_m_batt_lang__ast_EffectItem){ .tag = batt_m_batt_lang__ast_EffectItem_tag_FnShape, .data = { .FnShape = batt_m_batt_lang__parser_Parser_parse_fnshape_decl(arena, self) } };
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_Effect) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__token_Token name = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
        return (batt_m_batt_lang__ast_EffectItem){ .tag = batt_m_batt_lang__ast_EffectItem_tag_Effect, .data = { .Effect = (batt_m_batt_lang__ast_EffectDecl){ .pos = tok.pos, .name = name.lit } } };
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_Struct) {
        return (batt_m_batt_lang__ast_EffectItem){ .tag = batt_m_batt_lang__ast_EffectItem_tag_Struct, .data = { .Struct = batt_m_batt_lang__parser_Parser_parse_struct_decl(arena, self) } };
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_Enum) {
        return (batt_m_batt_lang__ast_EffectItem){ .tag = batt_m_batt_lang__ast_EffectItem_tag_Enum, .data = { .Enum = batt_m_batt_lang__parser_Parser_parse_enum_decl(arena, self) } };
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_Fn) {
        batt_m_batt_lang__token_Token fn_tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__token_Token type_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
        if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_TildeArrow)) {
            batt_m_batt_lang__parser_Parser_fail(arena, self, _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("effect operations are declared as 'fn "), type_tok.lit, BATT_TEXT("~>name(...)'") }, 3));
            return (batt_m_batt_lang__ast_EffectItem){ .tag = batt_m_batt_lang__ast_EffectItem_tag_Effect, .data = { .Effect = (batt_m_batt_lang__ast_EffectDecl){ .pos = tok.pos, .name = BATT_TEXT("") } } };
        }
        batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_TildeArrow);
        bool mutate = true;
        batt_m_batt_lang__token_Token name_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
        batt_m_batt_lang__ast_Signature sig = batt_m_batt_lang__parser_Parser_parse_signature(arena, self);
        batt_slice_m_batt_lang__ast_ContractClause contracts = batt_m_batt_lang__parser_Parser_parse_contracts(arena, self);
        return (batt_m_batt_lang__ast_EffectItem){
            .tag = batt_m_batt_lang__ast_EffectItem_tag_Operation,
            .data = {
                .Operation = (batt_m_batt_lang__ast_OperationDecl){
                    .pos = fn_tok.pos,
                    .type_name = type_tok.lit,
                    .mutate = mutate,
                    .name = name_tok.lit,
                    .sig = sig,
                    .contracts = contracts,
                },
            },
        };
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_ExternC) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        return (batt_m_batt_lang__ast_EffectItem){ .tag = batt_m_batt_lang__ast_EffectItem_tag_ExternC, .data = { .ExternC = (batt_m_batt_lang__ast_ExternCDecl){ .pos = tok.pos, .code = tok.lit } } };
    }
    batt_m_batt_lang__parser_Parser_fail_expected(arena, self, tok.pos, BATT_TEXT("effect declaration"), tok.kind);
    return (batt_m_batt_lang__ast_EffectItem){ .tag = batt_m_batt_lang__ast_EffectItem_tag_Effect, .data = { .Effect = (batt_m_batt_lang__ast_EffectDecl){ .pos = tok.pos, .name = BATT_TEXT("") } } };
}

static batt_m_batt_lang__ast_EffectFile batt_m_batt_lang__parser_Parser_parse_effect_file(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_text filename) {
    batt_m_util__list__T_batt_lang__ast_EffectItem_List decls = batt_m_util__list__T_batt_lang__ast_EffectItem_make(arena);
    while (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_Eof)) {
        batt_m_batt_lang__ast_EffectItem d = batt_m_batt_lang__parser_Parser_parse_effect_item(arena, self);
        batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
        batt_m_util__list__T_batt_lang__ast_EffectItem_List_push(arena, &decls, d);
    }
    return (batt_m_batt_lang__ast_EffectFile){
        .filename = filename,
        .decls = batt_m_util__list__T_batt_lang__ast_EffectItem_List_slice(arena, &decls),
    };
}

static batt_m_batt_lang__ast_PlatformFile batt_m_batt_lang__parser_Parser_parse_platform_file(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_text filename) {
    batt_slice_m_batt_lang__ast_UseDecl uses = batt_m_batt_lang__parser_Parser_parse_use_decls(arena, self);
    batt_m_util__list__T_batt_lang__ast_EntryDecl_List entries = batt_m_util__list__T_batt_lang__ast_EntryDecl_make(arena);
    while (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_Eof)) {
        batt_m_batt_lang__token_Token tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__);
        if (tok.kind != batt_m_batt_lang__token_Kind_Entry) {
            batt_m_batt_lang__parser_Parser_fail_expected(arena, self, tok.pos, BATT_TEXT("platform entry declaration ('entry fn')"), tok.kind);
            break;
        }
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Fn);
        batt_m_batt_lang__token_Token name = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
        batt_m_batt_lang__ast_Signature sig = batt_m_batt_lang__parser_Parser_parse_signature(arena, self);
        batt_slice_m_batt_lang__ast_ContractClause contracts = batt_m_batt_lang__parser_Parser_parse_contracts(arena, self);
        batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Newline);
        batt_m_util__list__T_batt_lang__ast_EntryDecl_List_push(arena, &entries, (batt_m_batt_lang__ast_EntryDecl){ .pos = tok.pos, .name = name.lit, .sig = sig, .contracts = contracts });
    }
    return (batt_m_batt_lang__ast_PlatformFile){
        .filename = filename,
        .uses = uses,
        .entries = batt_m_util__list__T_batt_lang__ast_EntryDecl_List_slice(arena, &entries),
    };
}

static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_expr(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_util__diag_Pos pos = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).pos;
    if (!batt_m_batt_lang__parser_Parser_enter(arena, self, pos)) {
        return batt_m_batt_lang__parser_fn_dummy_expr(arena, pos);
    }
    int64_t start = self->depth;
    batt_m_util__list__T_batt_lang__ast_OrElseExpr_List lefts = batt_m_util__list__T_batt_lang__ast_OrElseExpr_make(arena);
    int64_t outer = batt_m_batt_lang__parser_Parser_start_chain(arena, self);
    const batt_m_batt_lang__ast_Expr *expr = batt_m_batt_lang__parser_Parser_parse_or(arena, self);
    while (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_OrKw)) {
        batt_m_batt_lang__token_Token tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__parser_Parser_link_from(arena, self, start, tok.pos);
        batt_m_batt_lang__parser_Parser_end_chain(arena, self, outer);
        batt_m_batt_lang__parser_Parser_go_down(arena, self, batt_m_batt_lang__parser_fn_chain_cost(arena));
        batt_m_util__list__T_batt_lang__ast_OrElseExpr_List_push(arena, &lefts, (batt_m_batt_lang__ast_OrElseExpr){ .pos = tok.pos, .expr = expr, .fallback = expr });
        outer = batt_m_batt_lang__parser_Parser_start_chain(arena, self);
        expr = batt_m_batt_lang__parser_Parser_parse_or(arena, self);
    }
    batt_m_batt_lang__parser_Parser_end_chain(arena, self, outer);
    batt_slice_m_batt_lang__ast_OrElseExpr ls = batt_m_util__list__T_batt_lang__ast_OrElseExpr_List_slice(arena, &lefts);
    int64_t i = (int64_t)ls->len;
    while (i > INT64_C(0)) {
        i = batt_sub_i64(i, INT64_C(1));
        expr = _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){
            .tag = batt_m_batt_lang__ast_Expr_tag_OrElse,
            .data = {
                .OrElse = (batt_m_batt_lang__ast_OrElseExpr){
                    .pos = _batt_slice_ptr_m_batt_lang__ast_OrElseExpr(ls, i, __FILE__, __LINE__)->pos,
                    .expr = _batt_slice_ptr_m_batt_lang__ast_OrElseExpr(ls, i, __FILE__, __LINE__)->expr,
                    .fallback = expr,
                },
            },
        });
        batt_m_batt_lang__parser_Parser_leave(arena, self, batt_m_batt_lang__parser_fn_chain_cost(arena));
    }
    batt_m_batt_lang__parser_Parser_leave(arena, self, batt_m_batt_lang__parser_fn_level_cost(arena));
    return expr;
}

static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_expr_no_struct_lit(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    bool prev = self->no_struct_lit;
    self->no_struct_lit = true;
    const batt_m_batt_lang__ast_Expr *expr = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
    self->no_struct_lit = prev;
    return expr;
}

static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_or(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    int64_t outer = batt_m_batt_lang__parser_Parser_start_chain(arena, self);
    const batt_m_batt_lang__ast_Expr *left = batt_m_batt_lang__parser_Parser_parse_and(arena, self);
    while (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Or)) {
        batt_m_batt_lang__token_Token op = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__parser_Parser_link_binary(arena, self, op.pos);
        const batt_m_batt_lang__ast_Expr *right = batt_m_batt_lang__parser_Parser_parse_and(arena, self);
        batt_m_batt_lang__parser_Parser_leave(arena, self, batt_m_batt_lang__parser_fn_level_cost(arena));
        left = _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_Binary, .data = { .Binary = (batt_m_batt_lang__ast_BinaryExpr){ .pos = op.pos, .op = op.kind, .left = left, .right = right } } });
    }
    batt_m_batt_lang__parser_Parser_end_chain(arena, self, outer);
    return left;
}

static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_and(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    int64_t outer = batt_m_batt_lang__parser_Parser_start_chain(arena, self);
    const batt_m_batt_lang__ast_Expr *left = batt_m_batt_lang__parser_Parser_parse_rel(arena, self);
    while (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_And)) {
        batt_m_batt_lang__token_Token op = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__parser_Parser_link_binary(arena, self, op.pos);
        const batt_m_batt_lang__ast_Expr *right = batt_m_batt_lang__parser_Parser_parse_rel(arena, self);
        batt_m_batt_lang__parser_Parser_leave(arena, self, batt_m_batt_lang__parser_fn_level_cost(arena));
        left = _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_Binary, .data = { .Binary = (batt_m_batt_lang__ast_BinaryExpr){ .pos = op.pos, .op = op.kind, .left = left, .right = right } } });
    }
    batt_m_batt_lang__parser_Parser_end_chain(arena, self, outer);
    return left;
}

static bool batt_m_batt_lang__parser_fn_is_rel_op(batt_arena *, batt_m_batt_lang__token_Kind k) {
    return ((((((k == batt_m_batt_lang__token_Kind_Eq) || (k == batt_m_batt_lang__token_Kind_Neq)) || (k == batt_m_batt_lang__token_Kind_Lt)) || (k == batt_m_batt_lang__token_Kind_Le)) || (k == batt_m_batt_lang__token_Kind_Gt)) || (k == batt_m_batt_lang__token_Kind_Ge));
}

static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_rel(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    int64_t outer = batt_m_batt_lang__parser_Parser_start_chain(arena, self);
    const batt_m_batt_lang__ast_Expr *left = batt_m_batt_lang__parser_Parser_parse_add(arena, self);
    while (!self->has_err && batt_m_batt_lang__parser_fn_is_rel_op(arena, _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind)) {
        batt_m_batt_lang__token_Token op = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__parser_Parser_link_binary(arena, self, op.pos);
        const batt_m_batt_lang__ast_Expr *right = batt_m_batt_lang__parser_Parser_parse_add(arena, self);
        batt_m_batt_lang__parser_Parser_leave(arena, self, batt_m_batt_lang__parser_fn_level_cost(arena));
        left = _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_Binary, .data = { .Binary = (batt_m_batt_lang__ast_BinaryExpr){ .pos = op.pos, .op = op.kind, .left = left, .right = right } } });
    }
    batt_m_batt_lang__parser_Parser_end_chain(arena, self, outer);
    return left;
}

static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_add(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    int64_t outer = batt_m_batt_lang__parser_Parser_start_chain(arena, self);
    const batt_m_batt_lang__ast_Expr *left = batt_m_batt_lang__parser_Parser_parse_mul(arena, self);
    while (!self->has_err && ((_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Plus) || (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Minus))) {
        batt_m_batt_lang__token_Token op = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__parser_Parser_link_binary(arena, self, op.pos);
        const batt_m_batt_lang__ast_Expr *right = batt_m_batt_lang__parser_Parser_parse_mul(arena, self);
        batt_m_batt_lang__parser_Parser_leave(arena, self, batt_m_batt_lang__parser_fn_level_cost(arena));
        left = _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_Binary, .data = { .Binary = (batt_m_batt_lang__ast_BinaryExpr){ .pos = op.pos, .op = op.kind, .left = left, .right = right } } });
    }
    batt_m_batt_lang__parser_Parser_end_chain(arena, self, outer);
    return left;
}

static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_mul(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    int64_t outer = batt_m_batt_lang__parser_Parser_start_chain(arena, self);
    const batt_m_batt_lang__ast_Expr *left = batt_m_batt_lang__parser_Parser_parse_unary(arena, self);
    while (!self->has_err && (((_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Star) || (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Slash)) || (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Percent))) {
        batt_m_batt_lang__token_Token op = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__parser_Parser_link_binary(arena, self, op.pos);
        const batt_m_batt_lang__ast_Expr *right = batt_m_batt_lang__parser_Parser_parse_unary(arena, self);
        batt_m_batt_lang__parser_Parser_leave(arena, self, batt_m_batt_lang__parser_fn_level_cost(arena));
        left = _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_Binary, .data = { .Binary = (batt_m_batt_lang__ast_BinaryExpr){ .pos = op.pos, .op = op.kind, .left = left, .right = right } } });
    }
    batt_m_batt_lang__parser_Parser_end_chain(arena, self, outer);
    return left;
}

static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_unary_operand(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_util__diag_Pos pos = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).pos;
    if (!batt_m_batt_lang__parser_Parser_enter(arena, self, pos)) {
        return batt_m_batt_lang__parser_fn_dummy_expr(arena, pos);
    }
    const batt_m_batt_lang__ast_Expr *expr = batt_m_batt_lang__parser_Parser_parse_unary(arena, self);
    batt_m_batt_lang__parser_Parser_leave(arena, self, batt_m_batt_lang__parser_fn_level_cost(arena));
    return expr;
}

static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_unary(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Kind k = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind;
    if (k == batt_m_batt_lang__token_Kind_New) {
        batt_m_batt_lang__token_Token tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
        if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_LBrack) {
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
            batt_slice_m_batt_lang__ast_Expr empty_elems = _batt_as_ro_slice_m_batt_lang__ast_Expr(_batt_new_slice_empty_m_batt_lang__ast_Expr(arena));
            if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_RBrack) {
                _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
                return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){
                    .tag = batt_m_batt_lang__ast_Expr_tag_NewSlice,
                    .data = {
                        .NewSlice = (batt_m_batt_lang__ast_NewSliceExpr){
                            .pos = tok.pos,
                            .elems = empty_elems,
                            .init = ((batt_m_batt_lang__ast_OptExpr){ .tag = batt_m_batt_lang__ast_OptExpr_tag_None }),
                            .len_expr = ((batt_m_batt_lang__ast_OptExpr){ .tag = batt_m_batt_lang__ast_OptExpr_tag_None }),
                        },
                    },
                });
            }
            if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Semi) {
                _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
                const batt_m_batt_lang__ast_Expr *cap_expr = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
                batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RBrack);
                return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){
                    .tag = batt_m_batt_lang__ast_Expr_tag_NewSlice,
                    .data = {
                        .NewSlice = (batt_m_batt_lang__ast_NewSliceExpr){
                            .pos = tok.pos,
                            .elems = empty_elems,
                            .init = ((batt_m_batt_lang__ast_OptExpr){ .tag = batt_m_batt_lang__ast_OptExpr_tag_None }),
                            .len_expr = (batt_m_batt_lang__ast_OptExpr){ .tag = batt_m_batt_lang__ast_OptExpr_tag_Some, .data = { .Some = cap_expr } },
                        },
                    },
                });
            }
            const batt_m_batt_lang__ast_Expr *first = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
            if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Semi)) {
                _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
                const batt_m_batt_lang__ast_Expr *len_expr = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
                batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RBrack);
                return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){
                    .tag = batt_m_batt_lang__ast_Expr_tag_NewSlice,
                    .data = {
                        .NewSlice = (batt_m_batt_lang__ast_NewSliceExpr){
                            .pos = tok.pos,
                            .elems = empty_elems,
                            .init = (batt_m_batt_lang__ast_OptExpr){ .tag = batt_m_batt_lang__ast_OptExpr_tag_Some, .data = { .Some = first } },
                            .len_expr = (batt_m_batt_lang__ast_OptExpr){ .tag = batt_m_batt_lang__ast_OptExpr_tag_Some, .data = { .Some = len_expr } },
                        },
                    },
                });
            }
            batt_m_util__list__T_batt_lang__ast_Expr_List elems = batt_m_util__list__T_batt_lang__ast_Expr_make(arena);
            batt_m_util__list__T_batt_lang__ast_Expr_List_push(arena, &elems, *first);
            while (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Comma)) {
                _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
                if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_RBrack) {
                    break;
                }
                const batt_m_batt_lang__ast_Expr *el = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
                batt_m_util__list__T_batt_lang__ast_Expr_List_push(arena, &elems, *el);
            }
            batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RBrack);
            return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){
                .tag = batt_m_batt_lang__ast_Expr_tag_NewSlice,
                .data = {
                    .NewSlice = (batt_m_batt_lang__ast_NewSliceExpr){
                        .pos = tok.pos,
                        .elems = batt_m_util__list__T_batt_lang__ast_Expr_List_slice(arena, &elems),
                        .init = ((batt_m_batt_lang__ast_OptExpr){ .tag = batt_m_batt_lang__ast_OptExpr_tag_None }),
                        .len_expr = ((batt_m_batt_lang__ast_OptExpr){ .tag = batt_m_batt_lang__ast_OptExpr_tag_None }),
                    },
                },
            });
        }
        const batt_m_batt_lang__ast_Expr *inner = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
        return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_New, .data = { .New = (batt_m_batt_lang__ast_NewExpr){ .pos = tok.pos, .expr = inner } } });
    }
    if (k == batt_m_batt_lang__token_Kind_Star) {
        batt_m_batt_lang__token_Token tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
        const batt_m_batt_lang__ast_Expr *inner = batt_m_batt_lang__parser_Parser_parse_unary_operand(arena, self);
        return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_Deref, .data = { .Deref = (batt_m_batt_lang__ast_DerefExpr){ .pos = tok.pos, .expr = inner } } });
    }
    if (((k == batt_m_batt_lang__token_Kind_Minus) || (k == batt_m_batt_lang__token_Kind_Bang)) || (k == batt_m_batt_lang__token_Kind_Amp)) {
        batt_m_batt_lang__token_Token tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
        const batt_m_batt_lang__ast_Expr *inner = batt_m_batt_lang__parser_Parser_parse_unary_operand(arena, self);
        return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_Unary, .data = { .Unary = (batt_m_batt_lang__ast_UnaryExpr){ .pos = tok.pos, .op = tok.kind, .expr = inner } } });
    }
    return batt_m_batt_lang__parser_Parser_parse_primary_expr(arena, self);
}

static bool batt_m_batt_lang__parser_fn_is_suffix_start(batt_arena *, batt_m_batt_lang__token_Kind k) {
    return (((((k == batt_m_batt_lang__token_Kind_Dot) || (k == batt_m_batt_lang__token_Kind_Arrow)) || (k == batt_m_batt_lang__token_Kind_TildeArrow)) || (k == batt_m_batt_lang__token_Kind_LParen)) || (k == batt_m_batt_lang__token_Kind_LBrack));
}

static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_primary_expr(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    int64_t outer = batt_m_batt_lang__parser_Parser_start_chain(arena, self);
    const batt_m_batt_lang__ast_Expr *expr = batt_m_batt_lang__parser_Parser_parse_operand(arena, self);
    while (!self->has_err && batt_m_batt_lang__parser_fn_is_suffix_start(arena, _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind)) {
        batt_m_batt_lang__token_Token tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__parser_Parser_link(arena, self, tok.pos);
        if (tok.kind == batt_m_batt_lang__token_Kind_TildeArrow) {
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
            if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Hash) {
                batt_m_batt_lang__parser_Parser_fail(arena, self, _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).pos, BATT_TEXT("'#' cannot follow '~>' (effect operations are called as 'e~>name(...)')"));
                return expr;
            }
            batt_m_batt_lang__token_Token name_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
            expr = _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){
                .tag = batt_m_batt_lang__ast_Expr_tag_Selector,
                .data = {
                    .Selector = (batt_m_batt_lang__ast_SelectorExpr){
                        .pos = tok.pos,
                        .x = expr,
                        .arrow = true,
                        .mutate = true,
                        .effect_op = true,
                        .name = name_tok.lit,
                    },
                },
            });
        } else if ((tok.kind == batt_m_batt_lang__token_Kind_Dot) || (tok.kind == batt_m_batt_lang__token_Kind_Arrow)) {
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
            bool is_arrow = (tok.kind == batt_m_batt_lang__token_Kind_Arrow);
            bool mutate = false;
            if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Hash) {
                mutate = true;
                _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
            }
            batt_m_batt_lang__token_Token name_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
            expr = _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){
                .tag = batt_m_batt_lang__ast_Expr_tag_Selector,
                .data = {
                    .Selector = (batt_m_batt_lang__ast_SelectorExpr){
                        .pos = tok.pos,
                        .x = expr,
                        .arrow = is_arrow,
                        .mutate = mutate,
                        .effect_op = false,
                        .name = name_tok.lit,
                    },
                },
            });
        } else if (tok.kind == batt_m_batt_lang__token_Kind_LParen) {
            expr = batt_m_batt_lang__parser_Parser_parse_arguments(arena, self, expr);
        } else {
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
            if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Colon) {
                _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
                batt_m_batt_lang__ast_OptExpr high = ((batt_m_batt_lang__ast_OptExpr){ .tag = batt_m_batt_lang__ast_OptExpr_tag_None });
                if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_RBrack) {
                    high = (batt_m_batt_lang__ast_OptExpr){ .tag = batt_m_batt_lang__ast_OptExpr_tag_Some, .data = { .Some = batt_m_batt_lang__parser_Parser_parse_expr(arena, self) } };
                }
                batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RBrack);
                expr = _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){
                    .tag = batt_m_batt_lang__ast_Expr_tag_Slice,
                    .data = {
                        .Slice = (batt_m_batt_lang__ast_SliceExpr){
                            .pos = tok.pos,
                            .x = expr,
                            .low = ((batt_m_batt_lang__ast_OptExpr){ .tag = batt_m_batt_lang__ast_OptExpr_tag_None }),
                            .high = high,
                        },
                    },
                });
            } else {
                const batt_m_batt_lang__ast_Expr *first = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
                if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Colon)) {
                    _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
                    batt_m_batt_lang__ast_OptExpr high = ((batt_m_batt_lang__ast_OptExpr){ .tag = batt_m_batt_lang__ast_OptExpr_tag_None });
                    if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_RBrack) {
                        high = (batt_m_batt_lang__ast_OptExpr){ .tag = batt_m_batt_lang__ast_OptExpr_tag_Some, .data = { .Some = batt_m_batt_lang__parser_Parser_parse_expr(arena, self) } };
                    }
                    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RBrack);
                    expr = _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){
                        .tag = batt_m_batt_lang__ast_Expr_tag_Slice,
                        .data = {
                            .Slice = (batt_m_batt_lang__ast_SliceExpr){
                                .pos = tok.pos,
                                .x = expr,
                                .low = (batt_m_batt_lang__ast_OptExpr){ .tag = batt_m_batt_lang__ast_OptExpr_tag_Some, .data = { .Some = first } },
                                .high = high,
                            },
                        },
                    });
                } else {
                    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RBrack);
                    expr = _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_Index, .data = { .Index = (batt_m_batt_lang__ast_IndexExpr){ .pos = tok.pos, .x = expr, .index = first } } });
                }
            }
        }
    }
    batt_m_batt_lang__parser_Parser_end_chain(arena, self, outer);
    return expr;
}

static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_operand(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__);
    if (tok.kind == batt_m_batt_lang__token_Kind_Ident) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        if (!self->no_struct_lit && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_LBrace)) {
            return batt_m_batt_lang__parser_Parser_parse_struct_lit(arena, self, tok.pos, BATT_TEXT(""), tok.lit);
        }
        if (((!self->no_struct_lit && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Dot)) && (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Ident)) && (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, INT64_C(2), __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_LBrace)) {
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
            batt_m_batt_lang__token_Token type_tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
            return batt_m_batt_lang__parser_Parser_parse_struct_lit(arena, self, tok.pos, tok.lit, type_tok.lit);
        }
        return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_Ident, .data = { .Ident = (batt_m_batt_lang__ast_IdentExpr){ .pos = tok.pos, .name = tok.lit } } });
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_Result) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_Result, .data = { .Result = tok.pos } });
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_Embed) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__token_Token path_tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__);
        if (path_tok.kind == batt_m_batt_lang__token_Kind_InterpStart) {
            batt_m_batt_lang__parser_Parser_fail(arena, self, path_tok.pos, BATT_TEXT("embed path must be a constant string literal without interpolation"));
            return batt_m_batt_lang__parser_fn_dummy_expr(arena, tok.pos);
        }
        if (path_tok.kind != batt_m_batt_lang__token_Kind_String) {
            batt_m_batt_lang__parser_Parser_fail(arena, self, path_tok.pos, BATT_TEXT("expected string literal path after 'embed'"));
            return batt_m_batt_lang__parser_fn_dummy_expr(arena, tok.pos);
        }
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_As);
        if (self->has_err) {
            return batt_m_batt_lang__parser_fn_dummy_expr(arena, tok.pos);
        }
        batt_m_batt_lang__token_Token type_tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__);
        if ((type_tok.kind == batt_m_batt_lang__token_Kind_Ident) && batt_text_eq(type_tok.lit, BATT_TEXT("text"))) {
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
            return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_Embed, .data = { .Embed = (batt_m_batt_lang__ast_EmbedExpr){ .pos = tok.pos, .path = path_tok.lit, .is_bytes = false } } });
        }
        if ((type_tok.kind == batt_m_batt_lang__token_Kind_Ident) && batt_text_eq(type_tok.lit, BATT_TEXT("u8"))) {
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
            batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_LBrack);
            batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RBrack);
            return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_Embed, .data = { .Embed = (batt_m_batt_lang__ast_EmbedExpr){ .pos = tok.pos, .path = path_tok.lit, .is_bytes = true } } });
        }
        batt_m_batt_lang__parser_Parser_fail(arena, self, type_tok.pos, BATT_TEXT("expected 'text' or 'u8[]' after 'as' in embed expression"));
        return batt_m_batt_lang__parser_fn_dummy_expr(arena, tok.pos);
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_Self) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_SelfExpr, .data = { .SelfExpr = tok.pos } });
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_None) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_NoneLit, .data = { .NoneLit = tok.pos } });
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_Decimal) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_Int, .data = { .Int = (batt_m_batt_lang__ast_IntLit){ .pos = tok.pos, .value = tok.lit } } });
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_Byte) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_Byte, .data = { .Byte = (batt_m_batt_lang__ast_ByteLit){ .pos = tok.pos, .value = batt_text_byte(tok.lit, INT64_C(0)) } } });
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_True) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_Bool, .data = { .Bool = (batt_m_batt_lang__ast_BoolLit){ .pos = tok.pos, .value = true } } });
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_False) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_Bool, .data = { .Bool = (batt_m_batt_lang__ast_BoolLit){ .pos = tok.pos, .value = false } } });
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_String) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_String, .data = { .String = (batt_m_batt_lang__ast_StringLit){ .pos = tok.pos, .value = tok.lit } } });
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_InterpStart) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_util__list__T_text_List parts = batt_m_util__list__T_text_make(arena);
        batt_m_util__list__T_text_List_push(arena, &parts, tok.lit);
        batt_m_util__list__T_batt_lang__ast_Expr_List exprs = batt_m_util__list__T_batt_lang__ast_Expr_make(arena);
        bool prev_nsl = self->no_struct_lit;
        self->no_struct_lit = false;
        while (!self->has_err) {
            const batt_m_batt_lang__ast_Expr *ex = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
            if (self->has_err) {
                break;
            }
            batt_m_util__list__T_batt_lang__ast_Expr_List_push(arena, &exprs, *ex);
            batt_m_batt_lang__token_Token cur = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__);
            if (cur.kind == batt_m_batt_lang__token_Kind_InterpMid) {
                _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
                batt_m_util__list__T_text_List_push(arena, &parts, cur.lit);
            } else if (cur.kind == batt_m_batt_lang__token_Kind_InterpEnd) {
                _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
                batt_m_util__list__T_text_List_push(arena, &parts, cur.lit);
                break;
            } else {
                batt_m_batt_lang__parser_Parser_fail_expected(arena, self, cur.pos, BATT_TEXT("'}'"), cur.kind);
                break;
            }
        }
        self->no_struct_lit = prev_nsl;
        return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){
            .tag = batt_m_batt_lang__ast_Expr_tag_Interp,
            .data = {
                .Interp = (batt_m_batt_lang__ast_InterpExpr){
                    .pos = tok.pos,
                    .parts = batt_m_util__list__T_text_List_slice(arena, &parts),
                    .exprs = batt_m_util__list__T_batt_lang__ast_Expr_List_slice(arena, &exprs),
                },
            },
        });
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_LParen) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        bool prev = self->no_struct_lit;
        self->no_struct_lit = false;
        const batt_m_batt_lang__ast_Expr *inner = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
        self->no_struct_lit = prev;
        batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RParen);
        return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_Paren, .data = { .Paren = (batt_m_batt_lang__ast_ParenExpr){ .pos = tok.pos, .expr = inner } } });
    }
    if ((tok.kind == batt_m_batt_lang__token_Kind_Fn) || (tok.kind == batt_m_batt_lang__token_Kind_Arena)) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        bool is_arena = (tok.kind == batt_m_batt_lang__token_Kind_Arena);
        if (is_arena) {
            if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_Fn) {
                batt_m_batt_lang__parser_Parser_fail_expected(arena, self, _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).pos, BATT_TEXT("'fn' after 'arena'"), _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind);
                return batt_m_batt_lang__parser_fn_dummy_expr(arena, tok.pos);
            }
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        }
        bool prev = self->no_struct_lit;
        self->no_struct_lit = false;
        batt_m_batt_lang__ast_Signature sig = batt_m_batt_lang__parser_Parser_parse_signature(arena, self);
        const batt_m_batt_lang__ast_Block *body = batt_m_batt_lang__parser_Parser_parse_block(arena, self);
        self->no_struct_lit = prev;
        return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_AnonFn, .data = { .AnonFn = (batt_m_batt_lang__ast_AnonFnExpr){ .pos = tok.pos, .is_arena = is_arena, .sig = sig, .body = body } } });
    }
    batt_m_batt_lang__parser_Parser_fail_expected(arena, self, tok.pos, BATT_TEXT("expression"), tok.kind);
    return batt_m_batt_lang__parser_fn_dummy_expr(arena, tok.pos);
}

static batt_m_batt_lang__ast_FieldInit batt_m_batt_lang__parser_Parser_parse_field_init(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token name_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Colon);
    const batt_m_batt_lang__ast_Expr *val = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
    return (batt_m_batt_lang__ast_FieldInit){ .pos = name_tok.pos, .name = name_tok.lit, .value = val };
}

static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_struct_lit(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_util__diag_Pos pos, batt_text mod_name, batt_text type_name) {
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_LBrace);
    batt_m_batt_lang__parser_Parser_skip_optional_newline(arena, self);
    batt_m_batt_lang__ast_FieldInit first = batt_m_batt_lang__parser_Parser_parse_field_init(arena, self);
    batt_m_util__list__T_batt_lang__ast_FieldInit_List fields = batt_m_util__list__T_batt_lang__ast_FieldInit_make(arena);
    batt_m_util__list__T_batt_lang__ast_FieldInit_List_push(arena, &fields, first);
    while (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Comma)) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__parser_Parser_skip_optional_newline(arena, self);
        if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_RBrace) {
            break;
        }
        batt_m_util__list__T_batt_lang__ast_FieldInit_List_push(arena, &fields, batt_m_batt_lang__parser_Parser_parse_field_init(arena, self));
    }
    batt_m_batt_lang__parser_Parser_skip_optional_newline(arena, self);
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RBrace);
    return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){
        .tag = batt_m_batt_lang__ast_Expr_tag_StructLit,
        .data = {
            .StructLit = (batt_m_batt_lang__ast_StructLit){
                .pos = pos,
                .module_name = mod_name,
                .type_name = type_name,
                .fields = batt_m_util__list__T_batt_lang__ast_FieldInit_List_slice(arena, &fields),
            },
        },
    });
}

static batt_m_batt_lang__ast_CallArg batt_m_batt_lang__parser_Parser_parse_call_arg(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_util__diag_Pos pos = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).pos;
    bool mutate = false;
    if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Hash) {
        mutate = true;
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
    }
    const batt_m_batt_lang__ast_Expr *expr = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
    return (batt_m_batt_lang__ast_CallArg){ .pos = pos, .mutate = mutate, .expr = expr };
}

static batt_slice_m_batt_lang__ast_CallArg batt_m_batt_lang__parser_Parser_parse_call_arg_list(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__ast_CallArg first = batt_m_batt_lang__parser_Parser_parse_call_arg(arena, self);
    batt_m_util__list__T_batt_lang__ast_CallArg_List items = batt_m_util__list__T_batt_lang__ast_CallArg_make(arena);
    batt_m_util__list__T_batt_lang__ast_CallArg_List_push(arena, &items, first);
    while (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Comma)) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_util__list__T_batt_lang__ast_CallArg_List_push(arena, &items, batt_m_batt_lang__parser_Parser_parse_call_arg(arena, self));
    }
    return batt_m_util__list__T_batt_lang__ast_CallArg_List_slice(arena, &items);
}

static const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__parser_Parser_parse_arguments(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, const batt_m_batt_lang__ast_Expr *callee) {
    batt_m_batt_lang__token_Token lp = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_LParen);
    bool has_semi = false;
    batt_slice_m_batt_lang__ast_CallArg effect_args = _batt_as_ro_slice_m_batt_lang__ast_CallArg(_batt_new_slice_empty_m_batt_lang__ast_CallArg(arena));
    batt_slice_m_batt_lang__ast_CallArg pure_args = _batt_as_ro_slice_m_batt_lang__ast_CallArg(_batt_new_slice_empty_m_batt_lang__ast_CallArg(arena));
    if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_RParen)) {
        batt_slice_m_batt_lang__ast_CallArg first_list = batt_m_batt_lang__parser_Parser_parse_call_arg_list(arena, self);
        if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Semi)) {
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
            has_semi = true;
            batt_mut_slice_m_batt_lang__ast_CallArg eargs = _batt_new_slice_cap_m_batt_lang__ast_CallArg(arena, (int64_t)first_list->len, __FILE__, __LINE__);
            {
                batt_slice_m_batt_lang__ast_CallArg _batt_it_0 = first_list;
                for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                    batt_m_batt_lang__ast_CallArg ea = _batt_it_0->ptr[_batt_i_0];
                    if (ea.mutate) {
                        batt_m_batt_lang__parser_Parser_fail(arena, self, ea.pos, BATT_TEXT("'#' is not written on effect arguments (pass effects before ';' as 'f(cli, fs; ...)')"));
                        return callee;
                    }
                    _batt_mut_slice_push_m_batt_lang__ast_CallArg(eargs, (batt_m_batt_lang__ast_CallArg){ .pos = ea.pos, .mutate = true, .expr = ea.expr }, __FILE__, __LINE__);
                }
            }
            effect_args = _batt_as_ro_slice_m_batt_lang__ast_CallArg(eargs);
            if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_RParen) {
                pure_args = batt_m_batt_lang__parser_Parser_parse_call_arg_list(arena, self);
            }
        } else {
            pure_args = first_list;
        }
    }
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RParen);
    return _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){
        .tag = batt_m_batt_lang__ast_Expr_tag_Call,
        .data = {
            .Call = (batt_m_batt_lang__ast_CallExpr){
                .pos = lp.pos,
                .callee = callee,
                .has_semi = has_semi,
                .effect_args = effect_args,
                .pure_args = pure_args,
            },
        },
    });
}

static const batt_m_batt_lang__ast_Block * batt_m_batt_lang__parser_Parser_parse_block(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token lb = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_LBrace);
    if (self->has_err) {
        return batt_m_batt_lang__parser_fn_dummy_block(arena, lb.pos);
    }
    batt_m_batt_lang__parser_Parser_skip_optional_newline(arena, self);
    batt_m_util__list__T_batt_lang__ast_Stmt_List stmts = batt_m_util__list__T_batt_lang__ast_Stmt_make(arena);
    if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_RBrace) {
        batt_m_batt_lang__ast_Stmt first = batt_m_batt_lang__parser_Parser_parse_stmt(arena, self);
        if (self->has_err) {
            return batt_m_batt_lang__parser_fn_dummy_block(arena, lb.pos);
        }
        batt_m_util__list__T_batt_lang__ast_Stmt_List_push(arena, &stmts, first);
        while (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Newline) {
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
            if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_RBrace) {
                break;
            }
            batt_m_batt_lang__ast_Stmt s = batt_m_batt_lang__parser_Parser_parse_stmt(arena, self);
            if (self->has_err) {
                return batt_m_batt_lang__parser_fn_dummy_block(arena, lb.pos);
            }
            batt_m_util__list__T_batt_lang__ast_Stmt_List_push(arena, &stmts, s);
        }
    }
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RBrace);
    return _batt_new_m_batt_lang__ast_Block(arena, (batt_m_batt_lang__ast_Block){
        .pos = lb.pos,
        .stmts = batt_m_util__list__T_batt_lang__ast_Stmt_List_slice(arena, &stmts),
    });
}

static bool batt_m_batt_lang__parser_Parser_is_ptr_field_assign_target(batt_arena *arena, const batt_m_batt_lang__parser_Parser *self) {
    if ((_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, INT64_C(1), __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_Arrow) || (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, INT64_C(2), __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_Ident)) {
        return false;
    }
    if (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, INT64_C(3), __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Assign) {
        return true;
    }
    if (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, INT64_C(3), __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_LBrack) {
        return false;
    }
    int64_t depth = INT64_C(0);
    int64_t off = INT64_C(3);
    while (true) {
        batt_m_batt_lang__token_Kind k = _batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, off, __FILE__, __LINE__).kind;
        if ((k == batt_m_batt_lang__token_Kind_Eof) || (k == batt_m_batt_lang__token_Kind_Newline)) {
            return false;
        }
        if (k == batt_m_batt_lang__token_Kind_LBrack) {
            depth = batt_add_i64(depth, INT64_C(1));
        } else if (k == batt_m_batt_lang__token_Kind_RBrack) {
            depth = batt_sub_i64(depth, INT64_C(1));
            if (depth == INT64_C(0)) {
                return (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, batt_add_i64(off, INT64_C(1)), __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Assign);
            }
        }
        off = batt_add_i64(off, INT64_C(1));
    }
    return false;
}

static bool batt_m_batt_lang__parser_Parser_is_index_assign_target(batt_arena *arena, const batt_m_batt_lang__parser_Parser *self) {
    if (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, INT64_C(1), __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_LBrack) {
        return false;
    }
    int64_t depth = INT64_C(0);
    int64_t off = INT64_C(1);
    while (true) {
        batt_m_batt_lang__token_Kind k = _batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, off, __FILE__, __LINE__).kind;
        if ((k == batt_m_batt_lang__token_Kind_Eof) || (k == batt_m_batt_lang__token_Kind_Newline)) {
            return false;
        }
        if (k == batt_m_batt_lang__token_Kind_LBrack) {
            depth = batt_add_i64(depth, INT64_C(1));
        } else if (k == batt_m_batt_lang__token_Kind_RBrack) {
            depth = batt_sub_i64(depth, INT64_C(1));
            if (depth == INT64_C(0)) {
                return (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, batt_add_i64(off, INT64_C(1)), __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Assign);
            }
        }
        off = batt_add_i64(off, INT64_C(1));
    }
    return false;
}

static bool batt_m_batt_lang__parser_Parser_is_assign_target(batt_arena *arena, const batt_m_batt_lang__parser_Parser *self) {
    int64_t off = INT64_C(1);
    while (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, off, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Dot) {
        if (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, batt_add_i64(off, INT64_C(1)), __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_Ident) {
            return false;
        }
        off = batt_add_i64(off, INT64_C(2));
    }
    return (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, off, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Assign);
}

static bool batt_m_batt_lang__parser_Parser_is_match_arm_start(batt_arena *arena, const batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token t0 = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__);
    if (((t0.kind == batt_m_batt_lang__token_Kind_Ident) && batt_text_eq(t0.lit, BATT_TEXT("_"))) && (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, INT64_C(1), __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_FatArrow)) {
        return true;
    }
    if (((t0.kind == batt_m_batt_lang__token_Kind_Ident) && (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, INT64_C(1), __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Dot)) && (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, INT64_C(2), __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Ident)) {
        int64_t off = INT64_C(3);
        if ((_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, off, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Dot) && (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, batt_add_i64(off, INT64_C(1)), __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Ident)) {
            off = batt_add_i64(off, INT64_C(2));
        }
        if (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, off, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_LParen) {
            if ((_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, batt_add_i64(off, INT64_C(1)), __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Ident) && (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, batt_add_i64(off, INT64_C(2)), __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_RParen)) {
                off = batt_add_i64(off, INT64_C(3));
            } else {
                return false;
            }
        }
        batt_m_batt_lang__token_Kind nk = _batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, off, __FILE__, __LINE__).kind;
        return ((nk == batt_m_batt_lang__token_Kind_FatArrow) || (nk == batt_m_batt_lang__token_Kind_Pipe));
    }
    return false;
}

static batt_m_batt_lang__ast_Stmt batt_m_batt_lang__parser_Parser_parse_let_else_stmt(batt_arena *arena, batt_m_batt_lang__parser_Parser *self, batt_m_batt_lang__token_Token let_tok) {
    batt_m_batt_lang__ast_MatchPattern pat = batt_m_batt_lang__parser_Parser_parse_match_pattern(arena, self);
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Assign);
    const batt_m_batt_lang__ast_Expr *val = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
    bool propagate = false;
    if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Question)) {
        propagate = true;
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
    }
    if (propagate && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_Else)) {
        batt_slice_m_batt_lang__ast_MatchArm empty_a = _batt_as_ro_slice_m_batt_lang__ast_MatchArm(_batt_new_slice_empty_m_batt_lang__ast_MatchArm(arena));
        return (batt_m_batt_lang__ast_Stmt){
            .tag = batt_m_batt_lang__ast_Stmt_tag_LetElse,
            .data = {
                .LetElse = (batt_m_batt_lang__ast_LetElseStmt){
                    .pos = let_tok.pos,
                    .is_opt = false,
                    .opt_is_mut = false,
                    .opt_typ = ((batt_m_batt_lang__ast_OptTypeExpr){ .tag = batt_m_batt_lang__ast_OptTypeExpr_tag_None }),
                    .pattern = pat,
                    .value = val,
                    .propagate = true,
                    .has_arms = true,
                    .else_block = batt_m_batt_lang__parser_fn_dummy_block(arena, let_tok.pos),
                    .else_arms = empty_a,
                },
            },
        };
    }
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Else);
    batt_m_batt_lang__token_Token lb = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_LBrace);
    if (self->has_err) {
        batt_slice_m_batt_lang__ast_MatchArm empty_a = _batt_as_ro_slice_m_batt_lang__ast_MatchArm(_batt_new_slice_empty_m_batt_lang__ast_MatchArm(arena));
        return (batt_m_batt_lang__ast_Stmt){
            .tag = batt_m_batt_lang__ast_Stmt_tag_LetElse,
            .data = {
                .LetElse = (batt_m_batt_lang__ast_LetElseStmt){
                    .pos = let_tok.pos,
                    .is_opt = false,
                    .opt_is_mut = false,
                    .opt_typ = ((batt_m_batt_lang__ast_OptTypeExpr){ .tag = batt_m_batt_lang__ast_OptTypeExpr_tag_None }),
                    .pattern = pat,
                    .value = val,
                    .propagate = propagate,
                    .has_arms = false,
                    .else_block = batt_m_batt_lang__parser_fn_dummy_block(arena, lb.pos),
                    .else_arms = empty_a,
                },
            },
        };
    }
    batt_m_batt_lang__parser_Parser_skip_optional_newline(arena, self);
    if (batt_m_batt_lang__parser_Parser_is_match_arm_start(arena, self)) {
        batt_m_batt_lang__ast_MatchArm first = batt_m_batt_lang__parser_Parser_parse_match_arm(arena, self);
        batt_m_util__list__T_batt_lang__ast_MatchArm_List arms = batt_m_util__list__T_batt_lang__ast_MatchArm_make(arena);
        batt_m_util__list__T_batt_lang__ast_MatchArm_List_push(arena, &arms, first);
        while (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Newline)) {
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
            if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_RBrace) {
                break;
            }
            batt_m_util__list__T_batt_lang__ast_MatchArm_List_push(arena, &arms, batt_m_batt_lang__parser_Parser_parse_match_arm(arena, self));
        }
        batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RBrace);
        return (batt_m_batt_lang__ast_Stmt){
            .tag = batt_m_batt_lang__ast_Stmt_tag_LetElse,
            .data = {
                .LetElse = (batt_m_batt_lang__ast_LetElseStmt){
                    .pos = let_tok.pos,
                    .is_opt = false,
                    .opt_is_mut = false,
                    .opt_typ = ((batt_m_batt_lang__ast_OptTypeExpr){ .tag = batt_m_batt_lang__ast_OptTypeExpr_tag_None }),
                    .pattern = pat,
                    .value = val,
                    .propagate = propagate,
                    .has_arms = true,
                    .else_block = batt_m_batt_lang__parser_fn_dummy_block(arena, lb.pos),
                    .else_arms = batt_m_util__list__T_batt_lang__ast_MatchArm_List_slice(arena, &arms),
                },
            },
        };
    }
    if (propagate) {
        batt_m_batt_lang__parser_Parser_fail(arena, self, lb.pos, BATT_TEXT("let ... = expr? else requires match arms"));
        batt_slice_m_batt_lang__ast_MatchArm empty_a = _batt_as_ro_slice_m_batt_lang__ast_MatchArm(_batt_new_slice_empty_m_batt_lang__ast_MatchArm(arena));
        return (batt_m_batt_lang__ast_Stmt){
            .tag = batt_m_batt_lang__ast_Stmt_tag_LetElse,
            .data = {
                .LetElse = (batt_m_batt_lang__ast_LetElseStmt){
                    .pos = let_tok.pos,
                    .is_opt = false,
                    .opt_is_mut = false,
                    .opt_typ = ((batt_m_batt_lang__ast_OptTypeExpr){ .tag = batt_m_batt_lang__ast_OptTypeExpr_tag_None }),
                    .pattern = pat,
                    .value = val,
                    .propagate = true,
                    .has_arms = true,
                    .else_block = batt_m_batt_lang__parser_fn_dummy_block(arena, lb.pos),
                    .else_arms = empty_a,
                },
            },
        };
    }
    batt_m_util__list__T_batt_lang__ast_Stmt_List stmts = batt_m_util__list__T_batt_lang__ast_Stmt_make(arena);
    if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind != batt_m_batt_lang__token_Kind_RBrace) {
        batt_m_batt_lang__ast_Stmt first = batt_m_batt_lang__parser_Parser_parse_stmt(arena, self);
        if (!self->has_err) {
            batt_m_util__list__T_batt_lang__ast_Stmt_List_push(arena, &stmts, first);
            while (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Newline) {
                _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
                if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_RBrace) {
                    break;
                }
                batt_m_batt_lang__ast_Stmt s = batt_m_batt_lang__parser_Parser_parse_stmt(arena, self);
                if (self->has_err) {
                    break;
                }
                batt_m_util__list__T_batt_lang__ast_Stmt_List_push(arena, &stmts, s);
            }
        }
    }
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RBrace);
    batt_slice_m_batt_lang__ast_MatchArm empty_a = _batt_as_ro_slice_m_batt_lang__ast_MatchArm(_batt_new_slice_empty_m_batt_lang__ast_MatchArm(arena));
    return (batt_m_batt_lang__ast_Stmt){
        .tag = batt_m_batt_lang__ast_Stmt_tag_LetElse,
        .data = {
            .LetElse = (batt_m_batt_lang__ast_LetElseStmt){
                .pos = let_tok.pos,
                .is_opt = false,
                .opt_is_mut = false,
                .opt_typ = ((batt_m_batt_lang__ast_OptTypeExpr){ .tag = batt_m_batt_lang__ast_OptTypeExpr_tag_None }),
                .pattern = pat,
                .value = val,
                .propagate = false,
                .has_arms = false,
                .else_block = _batt_new_m_batt_lang__ast_Block(arena, (batt_m_batt_lang__ast_Block){
                    .pos = lb.pos,
                    .stmts = batt_m_util__list__T_batt_lang__ast_Stmt_List_slice(arena, &stmts),
                }),
                .else_arms = empty_a,
            },
        },
    };
}

static batt_m_batt_lang__ast_Stmt batt_m_batt_lang__parser_Parser_parse_let_stmt(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token let_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Let);
    if ((!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Ident)) && (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, INT64_C(1), __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Dot)) {
        return batt_m_batt_lang__parser_Parser_parse_let_else_stmt(arena, self, let_tok);
    }
    bool is_mut = false;
    if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Mut)) {
        is_mut = true;
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
    }
    batt_m_batt_lang__token_Token name_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
    batt_m_batt_lang__ast_OptTypeExpr typ = ((batt_m_batt_lang__ast_OptTypeExpr){ .tag = batt_m_batt_lang__ast_OptTypeExpr_tag_None });
    if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Colon)) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        typ = (batt_m_batt_lang__ast_OptTypeExpr){ .tag = batt_m_batt_lang__ast_OptTypeExpr_tag_Some, .data = { .Some = batt_m_batt_lang__parser_Parser_parse_type(arena, self) } };
    }
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Assign);
    const batt_m_batt_lang__ast_Expr *val = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
    if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Question)) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Else) {
            batt_m_batt_lang__parser_Parser_fail(arena, self, _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).pos, BATT_TEXT("let x = expr? does not accept 'else' (use 'let x = expr else { ... }' instead)"));
        }
        batt_slice_m_batt_lang__ast_MatchArm empty_a = _batt_as_ro_slice_m_batt_lang__ast_MatchArm(_batt_new_slice_empty_m_batt_lang__ast_MatchArm(arena));
        batt_m_batt_lang__ast_MatchPattern pat = (batt_m_batt_lang__ast_MatchPattern){
            .pos = name_tok.pos,
            .module_name = BATT_TEXT(""),
            .type_name = BATT_TEXT(""),
            .item_name = BATT_TEXT(""),
            .bind_name = name_tok.lit,
            .bind_is_ptr = false,
        };
        return (batt_m_batt_lang__ast_Stmt){
            .tag = batt_m_batt_lang__ast_Stmt_tag_LetElse,
            .data = {
                .LetElse = (batt_m_batt_lang__ast_LetElseStmt){
                    .pos = let_tok.pos,
                    .is_opt = true,
                    .opt_is_mut = is_mut,
                    .opt_typ = typ,
                    .pattern = pat,
                    .value = val,
                    .propagate = true,
                    .has_arms = false,
                    .else_block = batt_m_batt_lang__parser_fn_dummy_block(arena, let_tok.pos),
                    .else_arms = empty_a,
                },
            },
        };
    }
    if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Else)) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        const batt_m_batt_lang__ast_Block *blk = batt_m_batt_lang__parser_Parser_parse_block(arena, self);
        batt_slice_m_batt_lang__ast_MatchArm empty_a = _batt_as_ro_slice_m_batt_lang__ast_MatchArm(_batt_new_slice_empty_m_batt_lang__ast_MatchArm(arena));
        batt_m_batt_lang__ast_MatchPattern pat = (batt_m_batt_lang__ast_MatchPattern){
            .pos = name_tok.pos,
            .module_name = BATT_TEXT(""),
            .type_name = BATT_TEXT(""),
            .item_name = BATT_TEXT(""),
            .bind_name = name_tok.lit,
            .bind_is_ptr = false,
        };
        return (batt_m_batt_lang__ast_Stmt){
            .tag = batt_m_batt_lang__ast_Stmt_tag_LetElse,
            .data = {
                .LetElse = (batt_m_batt_lang__ast_LetElseStmt){
                    .pos = let_tok.pos,
                    .is_opt = true,
                    .opt_is_mut = is_mut,
                    .opt_typ = typ,
                    .pattern = pat,
                    .value = val,
                    .propagate = false,
                    .has_arms = false,
                    .else_block = blk,
                    .else_arms = empty_a,
                },
            },
        };
    }
    return (batt_m_batt_lang__ast_Stmt){
        .tag = batt_m_batt_lang__ast_Stmt_tag_Let,
        .data = {
            .Let = (batt_m_batt_lang__ast_LetStmt){
                .pos = let_tok.pos,
                .is_mut = is_mut,
                .name = name_tok.lit,
                .typ = typ,
                .value = val,
            },
        },
    };
}

static batt_m_batt_lang__ast_ElseBranch batt_m_batt_lang__parser_Parser_parse_else_branch(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__ast_ElseBranch eb = ((batt_m_batt_lang__ast_ElseBranch){ .tag = batt_m_batt_lang__ast_ElseBranch_tag_None });
    if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Else)) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_If) {
            if (!batt_m_batt_lang__parser_Parser_enter_else_if(arena, self, _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).pos)) {
                return eb;
            }
            if (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, INT64_C(1), __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Let) {
                batt_m_batt_lang__ast_IfLetStmt nested_let = batt_m_batt_lang__parser_Parser_parse_if_let_stmt_node(arena, self);
                eb = (batt_m_batt_lang__ast_ElseBranch){ .tag = batt_m_batt_lang__ast_ElseBranch_tag_ElseIfLet, .data = { .ElseIfLet = _batt_new_m_batt_lang__ast_IfLetStmt(arena, nested_let) } };
            } else {
                batt_m_batt_lang__ast_IfStmt nested = batt_m_batt_lang__parser_Parser_parse_if_stmt_node(arena, self);
                eb = (batt_m_batt_lang__ast_ElseBranch){ .tag = batt_m_batt_lang__ast_ElseBranch_tag_ElseIf, .data = { .ElseIf = _batt_new_m_batt_lang__ast_IfStmt(arena, nested) } };
            }
            batt_m_batt_lang__parser_Parser_leave_else_if(arena, self);
        } else {
            const batt_m_batt_lang__ast_Block *else_blk = batt_m_batt_lang__parser_Parser_parse_block(arena, self);
            eb = (batt_m_batt_lang__ast_ElseBranch){ .tag = batt_m_batt_lang__ast_ElseBranch_tag_ElseBlock, .data = { .ElseBlock = else_blk } };
        }
    }
    return eb;
}

static batt_m_batt_lang__ast_IfLetStmt batt_m_batt_lang__parser_Parser_parse_if_let_stmt_node(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token if_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_If);
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Let);
    if ((!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Ident)) && (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, INT64_C(1), __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Assign)) {
        batt_m_batt_lang__token_Token name_tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Assign);
        const batt_m_batt_lang__ast_Expr *val = batt_m_batt_lang__parser_Parser_parse_expr_no_struct_lit(arena, self);
        const batt_m_batt_lang__ast_Block *then_blk = batt_m_batt_lang__parser_Parser_parse_block(arena, self);
        batt_m_batt_lang__ast_ElseBranch eb = batt_m_batt_lang__parser_Parser_parse_else_branch(arena, self);
        batt_m_batt_lang__ast_MatchPattern pat = (batt_m_batt_lang__ast_MatchPattern){
            .pos = name_tok.pos,
            .module_name = BATT_TEXT(""),
            .type_name = BATT_TEXT(""),
            .item_name = BATT_TEXT(""),
            .bind_name = name_tok.lit,
            .bind_is_ptr = false,
        };
        return (batt_m_batt_lang__ast_IfLetStmt){
            .pos = if_tok.pos,
            .is_opt = true,
            .pattern = pat,
            .value = val,
            .then_block = then_blk,
            .else_branch = eb,
        };
    }
    batt_m_batt_lang__ast_MatchPattern pat = batt_m_batt_lang__parser_Parser_parse_match_pattern(arena, self);
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Assign);
    const batt_m_batt_lang__ast_Expr *val = batt_m_batt_lang__parser_Parser_parse_expr_no_struct_lit(arena, self);
    const batt_m_batt_lang__ast_Block *then_blk = batt_m_batt_lang__parser_Parser_parse_block(arena, self);
    batt_m_batt_lang__ast_ElseBranch eb = batt_m_batt_lang__parser_Parser_parse_else_branch(arena, self);
    return (batt_m_batt_lang__ast_IfLetStmt){
        .pos = if_tok.pos,
        .is_opt = false,
        .pattern = pat,
        .value = val,
        .then_block = then_blk,
        .else_branch = eb,
    };
}

static batt_m_batt_lang__ast_IfStmt batt_m_batt_lang__parser_Parser_parse_if_stmt_node(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token if_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_If);
    const batt_m_batt_lang__ast_Expr *cond = batt_m_batt_lang__parser_Parser_parse_expr_no_struct_lit(arena, self);
    const batt_m_batt_lang__ast_Block *then_blk = batt_m_batt_lang__parser_Parser_parse_block(arena, self);
    batt_m_batt_lang__ast_ElseBranch eb = batt_m_batt_lang__parser_Parser_parse_else_branch(arena, self);
    return (batt_m_batt_lang__ast_IfStmt){ .pos = if_tok.pos, .cond = cond, .then_block = then_blk, .else_branch = eb };
}

static batt_m_batt_lang__ast_Stmt batt_m_batt_lang__parser_Parser_parse_while_stmt(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token while_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_While);
    const batt_m_batt_lang__ast_Expr *cond = batt_m_batt_lang__parser_Parser_parse_expr_no_struct_lit(arena, self);
    batt_m_batt_lang__parser_Parser_skip_optional_newline(arena, self);
    const batt_m_batt_lang__ast_Block *body = batt_m_batt_lang__parser_Parser_parse_block(arena, self);
    return (batt_m_batt_lang__ast_Stmt){ .tag = batt_m_batt_lang__ast_Stmt_tag_While, .data = { .While = (batt_m_batt_lang__ast_WhileStmt){ .pos = while_tok.pos, .cond = cond, .body = body } } };
}

static batt_m_batt_lang__ast_Stmt batt_m_batt_lang__parser_Parser_parse_for_stmt(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token for_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_For);
    batt_m_batt_lang__token_Token first_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
    bool has_idx = false;
    batt_text idx_var = BATT_TEXT("");
    batt_text val_var = first_tok.lit;
    bool val_is_ptr = false;
    if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Comma)) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__token_Token second_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
        has_idx = true;
        idx_var = first_tok.lit;
        val_var = second_tok.lit;
    }
    if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Star)) {
        val_is_ptr = true;
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
    }
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_In);
    const batt_m_batt_lang__ast_Expr *iter_expr = batt_m_batt_lang__parser_Parser_parse_expr_no_struct_lit(arena, self);
    bool is_range = false;
    bool is_inclusive = false;
    const batt_m_batt_lang__ast_Expr *end_expr = iter_expr;
    if (!self->has_err && ((_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_DotDotLt) || (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_DotDotEq))) {
        is_range = true;
        is_inclusive = (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_DotDotEq);
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        end_expr = batt_m_batt_lang__parser_Parser_parse_expr_no_struct_lit(arena, self);
    }
    batt_m_batt_lang__parser_Parser_skip_optional_newline(arena, self);
    const batt_m_batt_lang__ast_Block *body = batt_m_batt_lang__parser_Parser_parse_block(arena, self);
    return (batt_m_batt_lang__ast_Stmt){
        .tag = batt_m_batt_lang__ast_Stmt_tag_For,
        .data = {
            .For = (batt_m_batt_lang__ast_ForStmt){
                .pos = for_tok.pos,
                .has_idx = has_idx,
                .idx_var = idx_var,
                .val_var = val_var,
                .val_is_ptr = val_is_ptr,
                .is_range = is_range,
                .is_inclusive = is_inclusive,
                .iter_expr = iter_expr,
                .end_expr = end_expr,
                .body = body,
            },
        },
    };
}

static batt_m_batt_lang__ast_MatchPattern batt_m_batt_lang__parser_Parser_parse_match_pattern(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token first = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Dot);
    batt_m_batt_lang__token_Token second = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
    batt_text mod_name = BATT_TEXT("");
    batt_text type_name = first.lit;
    batt_text item_name = second.lit;
    if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Dot)) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__token_Token third = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
        mod_name = first.lit;
        type_name = second.lit;
        item_name = third.lit;
    }
    batt_text bind_name = BATT_TEXT("");
    bool bind_is_ptr = false;
    if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_LParen)) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__token_Token bind_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
        bind_name = bind_tok.lit;
        if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Star)) {
            bind_is_ptr = true;
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        }
        batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RParen);
    }
    return (batt_m_batt_lang__ast_MatchPattern){
        .pos = first.pos,
        .module_name = mod_name,
        .type_name = type_name,
        .item_name = item_name,
        .bind_name = bind_name,
        .bind_is_ptr = bind_is_ptr,
    };
}

static batt_m_batt_lang__ast_MatchArm batt_m_batt_lang__parser_Parser_parse_match_arm(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    if ((_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Ident) && batt_text_eq(_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).lit, BATT_TEXT("_"))) {
        batt_m_batt_lang__token_Token wt = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_FatArrow);
        const batt_m_batt_lang__ast_Block *body = batt_m_batt_lang__parser_Parser_parse_block(arena, self);
        batt_slice_m_batt_lang__ast_MatchPattern empty = _batt_as_ro_slice_m_batt_lang__ast_MatchPattern(_batt_new_slice_empty_m_batt_lang__ast_MatchPattern(arena));
        return (batt_m_batt_lang__ast_MatchArm){ .pos = wt.pos, .is_wildcard = true, .patterns = empty, .body = body };
    }
    batt_m_batt_lang__ast_MatchPattern first = batt_m_batt_lang__parser_Parser_parse_match_pattern(arena, self);
    batt_m_util__list__T_batt_lang__ast_MatchPattern_List pats = batt_m_util__list__T_batt_lang__ast_MatchPattern_make(arena);
    batt_m_util__list__T_batt_lang__ast_MatchPattern_List_push(arena, &pats, first);
    while (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Pipe)) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__parser_Parser_skip_optional_newline(arena, self);
        batt_m_util__list__T_batt_lang__ast_MatchPattern_List_push(arena, &pats, batt_m_batt_lang__parser_Parser_parse_match_pattern(arena, self));
    }
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_FatArrow);
    const batt_m_batt_lang__ast_Block *body = batt_m_batt_lang__parser_Parser_parse_block(arena, self);
    return (batt_m_batt_lang__ast_MatchArm){
        .pos = first.pos,
        .is_wildcard = false,
        .patterns = batt_m_util__list__T_batt_lang__ast_MatchPattern_List_slice(arena, &pats),
        .body = body,
    };
}

static batt_m_batt_lang__ast_Stmt batt_m_batt_lang__parser_Parser_parse_match_stmt(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token match_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Match);
    const batt_m_batt_lang__ast_Expr *target = batt_m_batt_lang__parser_Parser_parse_expr_no_struct_lit(arena, self);
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_LBrace);
    batt_m_batt_lang__parser_Parser_skip_optional_newline(arena, self);
    batt_m_batt_lang__ast_MatchArm first = batt_m_batt_lang__parser_Parser_parse_match_arm(arena, self);
    batt_m_util__list__T_batt_lang__ast_MatchArm_List arms = batt_m_util__list__T_batt_lang__ast_MatchArm_make(arena);
    batt_m_util__list__T_batt_lang__ast_MatchArm_List_push(arena, &arms, first);
    while (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Newline)) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        if (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_RBrace) {
            break;
        }
        batt_m_util__list__T_batt_lang__ast_MatchArm_List_push(arena, &arms, batt_m_batt_lang__parser_Parser_parse_match_arm(arena, self));
    }
    batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RBrace);
    return (batt_m_batt_lang__ast_Stmt){
        .tag = batt_m_batt_lang__ast_Stmt_tag_Match,
        .data = {
            .Match = (batt_m_batt_lang__ast_MatchStmt){
                .pos = match_tok.pos,
                .target = target,
                .arms = batt_m_util__list__T_batt_lang__ast_MatchArm_List_slice(arena, &arms),
            },
        },
    };
}

static batt_m_batt_lang__ast_Stmt batt_m_batt_lang__parser_Parser_parse_stmt(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_util__diag_Pos pos = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).pos;
    if (!batt_m_batt_lang__parser_Parser_enter(arena, self, pos)) {
        return (batt_m_batt_lang__ast_Stmt){ .tag = batt_m_batt_lang__ast_Stmt_tag_Break, .data = { .Break = pos } };
    }
    batt_m_batt_lang__ast_Stmt s = batt_m_batt_lang__parser_Parser_parse_stmt_here(arena, self);
    batt_m_batt_lang__parser_Parser_leave(arena, self, batt_m_batt_lang__parser_fn_level_cost(arena));
    return s;
}

static batt_opt_slice_text batt_m_batt_lang__parser_fn_var_path(batt_arena *arena, const batt_m_batt_lang__ast_Expr *e) {
    batt_m_util__list__T_text_List names = batt_m_util__list__T_text_make(arena);
    const batt_m_batt_lang__ast_Expr *cur = e;
    while (true) {
        {
            const batt_m_batt_lang__ast_Expr *_batt_m_0 = cur;
            if (_batt_m_0->tag == batt_m_batt_lang__ast_Expr_tag_Paren) {
                batt_m_batt_lang__ast_ParenExpr p = _batt_m_0->data.Paren;
                cur = p.expr;
            }
            if (_batt_m_0->tag == batt_m_batt_lang__ast_Expr_tag_Ident) {
                batt_m_batt_lang__ast_IdentExpr id = _batt_m_0->data.Ident;
                batt_m_util__list__T_text_List_push(arena, &names, id.name);
                break;
            }
            if (_batt_m_0->tag != batt_m_batt_lang__ast_Expr_tag_Paren && _batt_m_0->tag != batt_m_batt_lang__ast_Expr_tag_Ident) {
                batt_opt_ptr_m_batt_lang__ast_Expr _batt_m_1 = batt_m_batt_lang__ast_field_owner(arena, cur);
                if (!_batt_m_1.ok) {
                    return (batt_opt_slice_text){ .ok = false };
                }
                const batt_m_batt_lang__ast_Expr *owner = _batt_m_1.value;
                {
                    const batt_m_batt_lang__ast_Expr *_batt_m_2 = cur;
                    if (_batt_m_2->tag == batt_m_batt_lang__ast_Expr_tag_Selector) {
                        batt_m_batt_lang__ast_SelectorExpr s = _batt_m_2->data.Selector;
                        batt_m_util__list__T_text_List_push(arena, &names, s.name);
                    }
                }
                cur = owner;
            }
        }
    }
    batt_slice_text inner_last = batt_m_util__list__T_text_List_slice(arena, &names);
    batt_mut_slice_text path = _batt_new_slice_cap_text(arena, (int64_t)inner_last->len, __FILE__, __LINE__);
    {
        int64_t _batt_s_3 = INT64_C(1);
        int64_t _batt_e_3 = (int64_t)inner_last->len;
        bool _batt_go_3 = (_batt_s_3 <= _batt_e_3);
        for (int64_t i = _batt_s_3; _batt_go_3; _batt_go_3 = (i < _batt_e_3), i = _batt_go_3 ? (i + 1) : i) {
            _batt_mut_slice_push_text(path, _batt_slice_get_text(inner_last, batt_sub_i64((int64_t)inner_last->len, i), __FILE__, __LINE__), __FILE__, __LINE__);
        }
    }
    return (batt_opt_slice_text){ .ok = true, .value = _batt_as_ro_slice_text(path) };
}

static batt_m_batt_lang__ast_Stmt batt_m_batt_lang__parser_Parser_parse_stmt_here(batt_arena *arena, batt_m_batt_lang__parser_Parser *self) {
    batt_m_batt_lang__token_Token tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__);
    if (tok.kind == batt_m_batt_lang__token_Kind_Let) {
        return batt_m_batt_lang__parser_Parser_parse_let_stmt(arena, self);
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_If) {
        if (_batt_call_fn_batt_m_batt_lang__parser_Parser_peek_at(arena, self, INT64_C(1), __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Let) {
            return (batt_m_batt_lang__ast_Stmt){ .tag = batt_m_batt_lang__ast_Stmt_tag_IfLet, .data = { .IfLet = batt_m_batt_lang__parser_Parser_parse_if_let_stmt_node(arena, self) } };
        }
        return (batt_m_batt_lang__ast_Stmt){ .tag = batt_m_batt_lang__ast_Stmt_tag_If, .data = { .If = batt_m_batt_lang__parser_Parser_parse_if_stmt_node(arena, self) } };
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_While) {
        return batt_m_batt_lang__parser_Parser_parse_while_stmt(arena, self);
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_For) {
        return batt_m_batt_lang__parser_Parser_parse_for_stmt(arena, self);
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_Match) {
        return batt_m_batt_lang__parser_Parser_parse_match_stmt(arena, self);
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_Star) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        const batt_m_batt_lang__ast_Expr *target = batt_m_batt_lang__parser_Parser_parse_unary(arena, self);
        batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Assign);
        const batt_m_batt_lang__ast_Expr *val = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
        return (batt_m_batt_lang__ast_Stmt){
            .tag = batt_m_batt_lang__ast_Stmt_tag_Assign,
            .data = {
                .Assign = (batt_m_batt_lang__ast_AssignStmt){
                    .pos = tok.pos,
                    .target = (batt_m_batt_lang__ast_AssignTarget){ .tag = batt_m_batt_lang__ast_AssignTarget_tag_Deref, .data = { .Deref = target } },
                    .value = val,
                },
            },
        };
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_Break) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        return (batt_m_batt_lang__ast_Stmt){ .tag = batt_m_batt_lang__ast_Stmt_tag_Break, .data = { .Break = tok.pos } };
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_Continue) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        return (batt_m_batt_lang__ast_Stmt){ .tag = batt_m_batt_lang__ast_Stmt_tag_Continue, .data = { .Continue = tok.pos } };
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_Assert) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        const batt_m_batt_lang__ast_Expr *cond = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
        bool has_msg = false;
        const batt_m_batt_lang__ast_Expr *msg = cond;
        if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Comma)) {
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
            has_msg = true;
            msg = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
        }
        return (batt_m_batt_lang__ast_Stmt){ .tag = batt_m_batt_lang__ast_Stmt_tag_Assert, .data = { .Assert = (batt_m_batt_lang__ast_AssertStmt){ .pos = tok.pos, .cond = cond, .has_msg = has_msg, .msg = msg } } };
    }
    if (tok.kind == batt_m_batt_lang__token_Kind_Return) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        if ((_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Newline) || (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_RBrace)) {
            return (batt_m_batt_lang__ast_Stmt){
                .tag = batt_m_batt_lang__ast_Stmt_tag_Return,
                .data = {
                    .Return = (batt_m_batt_lang__ast_ReturnStmt){
                        .pos = tok.pos,
                        .value = ((batt_m_batt_lang__ast_OptExpr){ .tag = batt_m_batt_lang__ast_OptExpr_tag_None }),
                    },
                },
            };
        }
        const batt_m_batt_lang__ast_Expr *val = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
        return (batt_m_batt_lang__ast_Stmt){
            .tag = batt_m_batt_lang__ast_Stmt_tag_Return,
            .data = {
                .Return = (batt_m_batt_lang__ast_ReturnStmt){
                    .pos = tok.pos,
                    .value = (batt_m_batt_lang__ast_OptExpr){ .tag = batt_m_batt_lang__ast_OptExpr_tag_Some, .data = { .Some = val } },
                },
            },
        };
    }
    if ((tok.kind == batt_m_batt_lang__token_Kind_Ident) || (tok.kind == batt_m_batt_lang__token_Kind_Self)) {
        if (batt_m_batt_lang__parser_Parser_is_ptr_field_assign_target(arena, self)) {
            batt_m_batt_lang__token_Token ptr_tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
            batt_m_batt_lang__token_Token field_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
            batt_m_batt_lang__ast_OptExpr idx_opt = ((batt_m_batt_lang__ast_OptExpr){ .tag = batt_m_batt_lang__ast_OptExpr_tag_None });
            if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_LBrack)) {
                _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
                const batt_m_batt_lang__ast_Expr *idx_expr = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
                batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RBrack);
                idx_opt = (batt_m_batt_lang__ast_OptExpr){ .tag = batt_m_batt_lang__ast_OptExpr_tag_Some, .data = { .Some = idx_expr } };
            }
            batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Assign);
            const batt_m_batt_lang__ast_Expr *val = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
            return (batt_m_batt_lang__ast_Stmt){
                .tag = batt_m_batt_lang__ast_Stmt_tag_Assign,
                .data = {
                    .Assign = (batt_m_batt_lang__ast_AssignStmt){
                        .pos = tok.pos,
                        .target = (batt_m_batt_lang__ast_AssignTarget){ .tag = batt_m_batt_lang__ast_AssignTarget_tag_PtrField, .data = { .PtrField = (batt_m_batt_lang__ast_PtrFieldTarget){ .ptr_name = ptr_tok.lit, .field_name = field_tok.lit, .index = idx_opt } } },
                        .value = val,
                    },
                },
            };
        }
        if ((tok.kind == batt_m_batt_lang__token_Kind_Ident) && batt_m_batt_lang__parser_Parser_is_index_assign_target(arena, self)) {
            batt_m_batt_lang__token_Token id_tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
            const batt_m_batt_lang__ast_Expr *idx_expr = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
            batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_RBrack);
            batt_m_batt_lang__parser_Parser_skip(arena, self, batt_m_batt_lang__token_Kind_Assign);
            const batt_m_batt_lang__ast_Expr *val = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
            return (batt_m_batt_lang__ast_Stmt){
                .tag = batt_m_batt_lang__ast_Stmt_tag_Assign,
                .data = {
                    .Assign = (batt_m_batt_lang__ast_AssignStmt){
                        .pos = tok.pos,
                        .target = (batt_m_batt_lang__ast_AssignTarget){ .tag = batt_m_batt_lang__ast_AssignTarget_tag_Index, .data = { .Index = (batt_m_batt_lang__ast_IndexTarget){ .name = id_tok.lit, .index = idx_expr } } },
                        .value = val,
                    },
                },
            };
        }
        if ((tok.kind == batt_m_batt_lang__token_Kind_Ident) && batt_m_batt_lang__parser_Parser_is_assign_target(arena, self)) {
            batt_m_batt_lang__token_Token id_tok = _batt_call_fn_batt_m_batt_lang__parser_Parser_next(arena, self, __FILE__, __LINE__);
            batt_m_util__list__T_text_List parts = batt_m_util__list__T_text_make(arena);
            batt_m_util__list__T_text_List_push(arena, &parts, id_tok.lit);
            while (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Dot) {
                _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
                batt_m_batt_lang__token_Token field_tok = batt_m_batt_lang__parser_Parser_expect(arena, self, batt_m_batt_lang__token_Kind_Ident);
                batt_m_util__list__T_text_List_push(arena, &parts, field_tok.lit);
            }
            _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
            const batt_m_batt_lang__ast_Expr *val = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
            return (batt_m_batt_lang__ast_Stmt){
                .tag = batt_m_batt_lang__ast_Stmt_tag_Assign,
                .data = {
                    .Assign = (batt_m_batt_lang__ast_AssignStmt){
                        .pos = tok.pos,
                        .target = (batt_m_batt_lang__ast_AssignTarget){ .tag = batt_m_batt_lang__ast_AssignTarget_tag_Var, .data = { .Var = batt_m_util__list__T_text_List_slice(arena, &parts) } },
                        .value = val,
                    },
                },
            };
        }
    }
    const batt_m_batt_lang__ast_Expr *expr = batt_m_batt_lang__parser_Parser_parse_primary_expr(arena, self);
    if (!self->has_err && (_batt_call_fn_batt_m_batt_lang__parser_Parser_cur(arena, self, __FILE__, __LINE__).kind == batt_m_batt_lang__token_Kind_Assign)) {
        _batt_call_fn_batt_m_batt_lang__parser_Parser_advance(arena, self, __FILE__, __LINE__);
        const batt_m_batt_lang__ast_Expr *val = batt_m_batt_lang__parser_Parser_parse_expr(arena, self);
        batt_m_batt_lang__ast_AssignTarget target = (batt_m_batt_lang__ast_AssignTarget){ .tag = batt_m_batt_lang__ast_AssignTarget_tag_Chain, .data = { .Chain = expr } };
        {
            batt_opt_slice_text _batt_m_0 = batt_m_batt_lang__parser_fn_var_path(arena, expr);
            if (_batt_m_0.ok) {
                batt_slice_text path = _batt_m_0.value;
                target = (batt_m_batt_lang__ast_AssignTarget){ .tag = batt_m_batt_lang__ast_AssignTarget_tag_Var, .data = { .Var = path } };
            }
        }
        return (batt_m_batt_lang__ast_Stmt){ .tag = batt_m_batt_lang__ast_Stmt_tag_Assign, .data = { .Assign = (batt_m_batt_lang__ast_AssignStmt){ .pos = tok.pos, .target = target, .value = val } } };
    }
    return (batt_m_batt_lang__ast_Stmt){ .tag = batt_m_batt_lang__ast_Stmt_tag_Call, .data = { .Call = (batt_m_batt_lang__ast_CallStmt){ .pos = tok.pos, .expr = expr } } };
}
