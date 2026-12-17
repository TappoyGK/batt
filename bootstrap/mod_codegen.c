#include "_batt_plat.h"
#include "mod_codegen.h"
#include "mod_ast.h"
#include "mod_checker.h"
#include "mod_diag.h"
#include "mod_strbuf.h"
#include "mod_token.h"

typedef struct batt_m_codegen_UseMapEntry batt_m_codegen_UseMapEntry;
typedef struct batt_m_codegen_RenameEntry batt_m_codegen_RenameEntry;
typedef struct batt_m_codegen_ScopeVar batt_m_codegen_ScopeVar;
typedef struct batt_m_codegen_HelperEntry batt_m_codegen_HelperEntry;
typedef struct batt_m_codegen_SliceOpEntry batt_m_codegen_SliceOpEntry;
typedef struct batt_m_codegen_Emitter batt_m_codegen_Emitter;
typedef struct batt_m_codegen_FormattedParams batt_m_codegen_FormattedParams;
typedef struct batt_m_codegen_EmittedExpr batt_m_codegen_EmittedExpr;
BATT_DECLARE_SLICE(m_codegen_UseMapEntry, batt_m_codegen_UseMapEntry)
BATT_DECLARE_SLICE(m_codegen_RenameEntry, batt_m_codegen_RenameEntry)
BATT_DECLARE_SLICE(m_codegen_ScopeVar, batt_m_codegen_ScopeVar)
BATT_DECLARE_SLICE(m_codegen_HelperEntry, batt_m_codegen_HelperEntry)
BATT_DECLARE_SLICE(m_codegen_SliceOpEntry, batt_m_codegen_SliceOpEntry)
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
struct batt_m_codegen_SliceOpEntry {
    batt_text op;
    batt_text macro_name;
    int64_t type_id;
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
    batt_mut_slice_m_codegen_SliceOpEntry slice_op_helpers;
    int64_t slice_op_cnt;
};
struct batt_m_codegen_FormattedParams {
    batt_text params_str;
    batt_slice_text unused_names;
};
struct batt_m_codegen_EmittedExpr {
    batt_text code;
    batt_m_checker_Type typ;
};

static batt_m_checker_Type batt_m_codegen_fn_void_t(batt_arena *arena);
static batt_m_checker_Type batt_m_codegen_fn_val_t(batt_arena *arena, int64_t tid);
static int64_t batt_m_codegen_fn_underlying_tid(batt_arena *arena, batt_slice_m_checker_NamedType types, int64_t tid);
static bool batt_m_codegen_fn_is_refined_type(batt_arena *arena, batt_slice_m_checker_NamedType types, batt_m_checker_Type t);
static bool batt_m_codegen_fn_has_any_payload(batt_arena *arena, batt_m_checker_NamedType nt);
static int64_t batt_m_codegen_fn_find_field_idx(batt_arena *arena, batt_m_checker_NamedType nt, batt_text name);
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
static bool batt_m_codegen_Emitter_is_platform_type_id(batt_arena *arena, const batt_m_codegen_Emitter *self, int64_t tid);
static void batt_m_codegen_Emitter_use_slice_op(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text op, batt_text macro_name, int64_t tid);
static void batt_m_codegen_Emitter_emit_slice_op_helpers(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b);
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
static batt_text batt_m_codegen_Emitter_adapt_slice_ro(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text code, batt_m_checker_Type actual, batt_m_checker_Type target);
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
static bool batt_m_codegen_fn_contains_i64(batt_arena *arena, batt_slice_i64 ids, int64_t target);
static batt_slice_i64 batt_m_codegen_fn_private_type_ids(batt_arena *arena, batt_slice_i64 all_ids, batt_slice_i64 pub_ids);
static int64_t batt_m_codegen_fn_emit_use_includes(batt_arena *arena, batt_m_strbuf_StrBuf *b, batt_slice_m_ast_UseDecl uses, batt_mut_slice_text emitted, int64_t emitted_cnt);
static void batt_m_codegen_Emitter_emit_refinement_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_diag_Pos pos, batt_m_checker_Type t, batt_text expr_code, batt_text indent);
static void batt_m_codegen_Emitter_emit_unwind_arenas(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, int64_t down_to, batt_text indent);
static void batt_m_codegen_Emitter_emit_block_stmts(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_slice_m_ast_Stmt stmts, batt_text indent);
static bool batt_m_codegen_fn_stmts_end_with_return_or_continue(batt_arena *arena, batt_slice_m_ast_Stmt stmts);
static batt_text batt_m_codegen_fn_strip_outer_parens(batt_arena *arena, batt_text s);
static void batt_m_codegen_Emitter_emit_if_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_ast_IfStmt s, batt_text indent, bool is_else_if);
static void batt_m_codegen_Emitter_emit_if_let_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_ast_IfLetStmt s, batt_text indent);
static void batt_m_codegen_Emitter_emit_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b, batt_m_ast_Stmt stmt, batt_text indent);

#ifndef _BATT_OP_get_m_ast_PlatformDecl
#define _BATT_OP_get_m_ast_PlatformDecl
BATT_DEFINE_SLICE_GET(m_ast_PlatformDecl, batt_m_ast_PlatformDecl)
#endif
#ifndef _BATT_OP_get_m_checker_NamedType
#define _BATT_OP_get_m_checker_NamedType
BATT_DEFINE_SLICE_GET(m_checker_NamedType, batt_m_checker_NamedType)
#endif
#ifndef _BATT_OP_get_m_checker_OpInfo
#define _BATT_OP_get_m_checker_OpInfo
BATT_DEFINE_SLICE_GET(m_checker_OpInfo, batt_m_checker_OpInfo)
#endif
#ifndef _BATT_OP_get_m_checker_ModuleInfo
#define _BATT_OP_get_m_checker_ModuleInfo
BATT_DEFINE_SLICE_GET(m_checker_ModuleInfo, batt_m_checker_ModuleInfo)
#endif
#ifndef _BATT_OP_get_m_checker_FuncInfo
#define _BATT_OP_get_m_checker_FuncInfo
BATT_DEFINE_SLICE_GET(m_checker_FuncInfo, batt_m_checker_FuncInfo)
#endif
#ifndef _BATT_OP_get_m_ast_SourceFile
#define _BATT_OP_get_m_ast_SourceFile
BATT_DEFINE_SLICE_GET(m_ast_SourceFile, batt_m_ast_SourceFile)
#endif
#ifndef _BATT_OP_get_m_checker_VariantInfo
#define _BATT_OP_get_m_checker_VariantInfo
BATT_DEFINE_SLICE_GET(m_checker_VariantInfo, batt_m_checker_VariantInfo)
#endif
#ifndef _BATT_OP_get_m_checker_FieldInfo
#define _BATT_OP_get_m_checker_FieldInfo
BATT_DEFINE_SLICE_GET(m_checker_FieldInfo, batt_m_checker_FieldInfo)
#endif
#ifndef _BATT_OP_mut_get_m_codegen_ScopeVar
#define _BATT_OP_mut_get_m_codegen_ScopeVar
BATT_DEFINE_MUT_SLICE_GET(m_codegen_ScopeVar, batt_m_codegen_ScopeVar)
#endif
#ifndef _BATT_OP_new_fill_m_codegen_ScopeVar
#define _BATT_OP_new_fill_m_codegen_ScopeVar
BATT_DEFINE_NEW_SLICE_FILL(m_codegen_ScopeVar, batt_m_codegen_ScopeVar)
#endif
#ifndef _BATT_OP_mut_set_m_codegen_ScopeVar
#define _BATT_OP_mut_set_m_codegen_ScopeVar
BATT_DEFINE_MUT_SLICE_SET(m_codegen_ScopeVar, batt_m_codegen_ScopeVar)
#endif
#ifndef _BATT_OP_get_m_codegen_RenameEntry
#define _BATT_OP_get_m_codegen_RenameEntry
BATT_DEFINE_SLICE_GET(m_codegen_RenameEntry, batt_m_codegen_RenameEntry)
#endif
#ifndef _BATT_OP_new_fill_m_codegen_UseMapEntry
#define _BATT_OP_new_fill_m_codegen_UseMapEntry
BATT_DEFINE_NEW_SLICE_FILL(m_codegen_UseMapEntry, batt_m_codegen_UseMapEntry)
#endif
#ifndef _BATT_OP_get_m_ast_UseDecl
#define _BATT_OP_get_m_ast_UseDecl
BATT_DEFINE_SLICE_GET(m_ast_UseDecl, batt_m_ast_UseDecl)
#endif
#ifndef _BATT_OP_mut_set_m_codegen_UseMapEntry
#define _BATT_OP_mut_set_m_codegen_UseMapEntry
BATT_DEFINE_MUT_SLICE_SET(m_codegen_UseMapEntry, batt_m_codegen_UseMapEntry)
#endif
#ifndef _BATT_OP_mut_sub_m_codegen_UseMapEntry
#define _BATT_OP_mut_sub_m_codegen_UseMapEntry
BATT_DEFINE_MUT_SLICE_SUB(m_codegen_UseMapEntry, batt_m_codegen_UseMapEntry)
#endif
#ifndef _BATT_OP_as_ro_m_codegen_UseMapEntry
#define _BATT_OP_as_ro_m_codegen_UseMapEntry
BATT_DEFINE_SLICE_AS_RO(m_codegen_UseMapEntry, batt_m_codegen_UseMapEntry)
#endif
#ifndef _BATT_OP_get_m_codegen_UseMapEntry
#define _BATT_OP_get_m_codegen_UseMapEntry
BATT_DEFINE_SLICE_GET(m_codegen_UseMapEntry, batt_m_codegen_UseMapEntry)
#endif
#ifndef _BATT_OP_mut_get_m_codegen_SliceOpEntry
#define _BATT_OP_mut_get_m_codegen_SliceOpEntry
BATT_DEFINE_MUT_SLICE_GET(m_codegen_SliceOpEntry, batt_m_codegen_SliceOpEntry)
#endif
#ifndef _BATT_OP_new_fill_m_codegen_SliceOpEntry
#define _BATT_OP_new_fill_m_codegen_SliceOpEntry
BATT_DEFINE_NEW_SLICE_FILL(m_codegen_SliceOpEntry, batt_m_codegen_SliceOpEntry)
#endif
#ifndef _BATT_OP_mut_set_m_codegen_SliceOpEntry
#define _BATT_OP_mut_set_m_codegen_SliceOpEntry
BATT_DEFINE_MUT_SLICE_SET(m_codegen_SliceOpEntry, batt_m_codegen_SliceOpEntry)
#endif
#ifndef _BATT_OP_mut_get_m_codegen_HelperEntry
#define _BATT_OP_mut_get_m_codegen_HelperEntry
BATT_DEFINE_MUT_SLICE_GET(m_codegen_HelperEntry, batt_m_codegen_HelperEntry)
#endif
#ifndef _BATT_OP_new_fill_m_codegen_HelperEntry
#define _BATT_OP_new_fill_m_codegen_HelperEntry
BATT_DEFINE_NEW_SLICE_FILL(m_codegen_HelperEntry, batt_m_codegen_HelperEntry)
#endif
#ifndef _BATT_OP_mut_set_m_codegen_HelperEntry
#define _BATT_OP_mut_set_m_codegen_HelperEntry
BATT_DEFINE_MUT_SLICE_SET(m_codegen_HelperEntry, batt_m_codegen_HelperEntry)
#endif
#ifndef _BATT_OP_get_m_checker_EnumValueInfo
#define _BATT_OP_get_m_checker_EnumValueInfo
BATT_DEFINE_SLICE_GET(m_checker_EnumValueInfo, batt_m_checker_EnumValueInfo)
#endif
#ifndef _BATT_OP_get_m_ast_Param
#define _BATT_OP_get_m_ast_Param
BATT_DEFINE_SLICE_GET(m_ast_Param, batt_m_ast_Param)
#endif
#ifndef _BATT_OP_get_m_checker_Type
#define _BATT_OP_get_m_checker_Type
BATT_DEFINE_SLICE_GET(m_checker_Type, batt_m_checker_Type)
#endif
#ifndef _BATT_OP_get_m_ast_ContractClause
#define _BATT_OP_get_m_ast_ContractClause
BATT_DEFINE_SLICE_GET(m_ast_ContractClause, batt_m_ast_ContractClause)
#endif
#ifndef _BATT_OP_get_m_checker_EntryInfo
#define _BATT_OP_get_m_checker_EntryInfo
BATT_DEFINE_SLICE_GET(m_checker_EntryInfo, batt_m_checker_EntryInfo)
#endif
#ifndef _BATT_OP_new_fill_m_codegen_RenameEntry
#define _BATT_OP_new_fill_m_codegen_RenameEntry
BATT_DEFINE_NEW_SLICE_FILL(m_codegen_RenameEntry, batt_m_codegen_RenameEntry)
#endif
#ifndef _BATT_OP_mut_set_m_codegen_RenameEntry
#define _BATT_OP_mut_set_m_codegen_RenameEntry
BATT_DEFINE_MUT_SLICE_SET(m_codegen_RenameEntry, batt_m_codegen_RenameEntry)
#endif
#ifndef _BATT_OP_mut_sub_m_codegen_RenameEntry
#define _BATT_OP_mut_sub_m_codegen_RenameEntry
BATT_DEFINE_MUT_SLICE_SUB(m_codegen_RenameEntry, batt_m_codegen_RenameEntry)
#endif
#ifndef _BATT_OP_as_ro_m_codegen_RenameEntry
#define _BATT_OP_as_ro_m_codegen_RenameEntry
BATT_DEFINE_SLICE_AS_RO(m_codegen_RenameEntry, batt_m_codegen_RenameEntry)
#endif
#ifndef _BATT_OP_get_m_ast_Expr
#define _BATT_OP_get_m_ast_Expr
BATT_DEFINE_SLICE_GET(m_ast_Expr, batt_m_ast_Expr)
#endif
#ifndef _BATT_OP_get_m_ast_FieldInit
#define _BATT_OP_get_m_ast_FieldInit
BATT_DEFINE_SLICE_GET(m_ast_FieldInit, batt_m_ast_FieldInit)
#endif
#ifndef _BATT_OP_get_m_ast_CallArg
#define _BATT_OP_get_m_ast_CallArg
BATT_DEFINE_SLICE_GET(m_ast_CallArg, batt_m_ast_CallArg)
#endif
#ifndef _BATT_OP_get_m_ast_FieldDecl
#define _BATT_OP_get_m_ast_FieldDecl
BATT_DEFINE_SLICE_GET(m_ast_FieldDecl, batt_m_ast_FieldDecl)
#endif
#ifndef _BATT_OP_get_m_ast_Enumerator
#define _BATT_OP_get_m_ast_Enumerator
BATT_DEFINE_SLICE_GET(m_ast_Enumerator, batt_m_ast_Enumerator)
#endif
#ifndef _BATT_OP_get_m_ast_Stmt
#define _BATT_OP_get_m_ast_Stmt
BATT_DEFINE_SLICE_GET(m_ast_Stmt, batt_m_ast_Stmt)
#endif
#ifndef _BATT_OP_get_m_ast_MatchArm
#define _BATT_OP_get_m_ast_MatchArm
BATT_DEFINE_SLICE_GET(m_ast_MatchArm, batt_m_ast_MatchArm)
#endif
#ifndef _BATT_OP_get_m_ast_MatchPattern
#define _BATT_OP_get_m_ast_MatchPattern
BATT_DEFINE_SLICE_GET(m_ast_MatchPattern, batt_m_ast_MatchPattern)
#endif

static inline batt_m_strbuf_StrBuf *_batt_new_m_strbuf_StrBuf(batt_arena *arena, batt_m_strbuf_StrBuf val) {
    batt_m_strbuf_StrBuf *p = BATT_ARENA_NEW(arena, batt_m_strbuf_StrBuf);
    *p = val;
    return p;
}

static inline batt_m_ast_Expr *_batt_new_m_ast_Expr(batt_arena *arena, batt_m_ast_Expr val) {
    batt_m_ast_Expr *p = BATT_ARENA_NEW(arena, batt_m_ast_Expr);
    *p = val;
    return p;
}

static inline batt_m_codegen_Emitter *_batt_new_m_codegen_Emitter(batt_arena *arena, batt_m_codegen_Emitter val) {
    batt_m_codegen_Emitter *p = BATT_ARENA_NEW(arena, batt_m_codegen_Emitter);
    *p = val;
    return p;
}

batt_text batt_m_codegen_emit_header(batt_arena *arena, batt_m_ast_PlatformFile pf, bool emit_lines) {
    (void)arena;
    batt_m_strbuf_StrBuf *b = _batt_new_m_strbuf_StrBuf(arena, _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__));
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt runtime>"));
    batt_m_codegen_fn_emit_runtime_header(arena, b);
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt generated>"));
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((pf.decls)).len)) {
        {
            batt_m_ast_PlatformDecl _batt_m_0 = _batt_slice_get_m_ast_PlatformDecl((pf.decls), i, __FILE__, __LINE__);
            switch (_batt_m_0.tag) {
            case batt_m_ast_PlatformDecl_tag_OpaqueType: {
                batt_m_ast_OpaqueTypeDecl d = _batt_m_0.data.OpaqueType;
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("typedef struct batt_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" batt_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(";"));
                break;
            }
            case batt_m_ast_PlatformDecl_tag_Effect: {
                batt_m_ast_EffectDecl d = _batt_m_0.data.Effect;
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("typedef struct batt_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" batt_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(";"));
                break;
            }
            case batt_m_ast_PlatformDecl_tag_RefinedType: {
                batt_m_ast_RefinedTypeDecl d = _batt_m_0.data.RefinedType;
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
                batt_m_ast_StructDecl d = _batt_m_0.data.Struct;
                batt_m_codegen_fn_emit_bp_struct(arena, b, d);
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("BATT_DEFINE_SLICE("));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", batt_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(")"));
                break;
            }
            case batt_m_ast_PlatformDecl_tag_Enum: {
                batt_m_ast_EnumDecl d = _batt_m_0.data.Enum;
                batt_m_codegen_fn_emit_bp_enum(arena, b, d);
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("BATT_DEFINE_SLICE("));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", batt_"));
                batt_m_strbuf_StrBuf_push_text(arena, b, (d.name));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(")"));
                break;
            }
            case batt_m_ast_PlatformDecl_tag_Entry: {
                batt_m_ast_EntryDecl d = _batt_m_0.data.Entry;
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
                batt_m_ast_OperationDecl d = _batt_m_0.data.Operation;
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

batt_text batt_m_codegen_emit_platform_header(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_text header_name, bool emit_lines) {
    (void)arena;
    batt_m_strbuf_StrBuf *b = _batt_new_m_strbuf_StrBuf(arena, _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(8192), __FILE__, __LINE__));
    batt_m_codegen_Emitter *em = batt_m_codegen_fn_new_emitter(arena, prog, emit_lines);
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#pragma once"));
    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("#include "));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
    batt_m_strbuf_StrBuf_push_c_escaped(arena, b, header_name);
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)34));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT(""));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt generated>"));
    int64_t pti = INT64_C(0);
    while (pti < ((int64_t)((prog.platform_type_ids)).len)) {
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType((prog.types), _batt_slice_get_i64((prog.platform_type_ids), pti, __FILE__, __LINE__), __FILE__, __LINE__);
        if ((nt.kind) == batt_m_checker_TypeKind_Refined) {
            batt_m_codegen_Emitter_emit_refined_pred(arena, em, b, nt);
        }
        pti = batt_add_i64(pti, INT64_C(1));
    }
    int64_t ps = INT64_C(0);
    while (ps < ((int64_t)((prog.platform_type_ids)).len)) {
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType((prog.types), _batt_slice_get_i64((prog.platform_type_ids), ps, __FILE__, __LINE__), __FILE__, __LINE__);
        if (((nt.kind) == batt_m_checker_TypeKind_Struct) && batt_m_codegen_fn_struct_has_refined_field(arena, (prog.types), nt)) {
            batt_m_codegen_Emitter_emit_struct_ctor(arena, em, b, nt);
        }
        ps = batt_add_i64(ps, INT64_C(1));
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
                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static inline "), ret_ct, BATT_TEXT(" _batt_call_"), (nt.name), BATT_TEXT("_"), (op.name), BATT_TEXT("("), (fp.params_str), BATT_TEXT(", const char *_batt_file, int _batt_line) {") }, 9));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)_batt_file;"));
                batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    (void)_batt_line;"));
                batt_m_codegen_Emitter_emit_param_refinements(arena, em, b, ((op.decl).sig), (op.sig), true, BATT_TEXT("    "));
                batt_m_codegen_Emitter_emit_contract_list(arena, em, b, ((op.decl).contracts), false, true, label, BATT_TEXT("    "));
                if (!(((op.sig).has_return))) {
                    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    batt_"), (nt.name), BATT_TEXT("_"), (op.name), BATT_TEXT("("), arg_names, BATT_TEXT(");") }, 7));
                    batt_m_codegen_Emitter_emit_contract_list(arena, em, b, ((op.decl).contracts), true, true, label, BATT_TEXT("    "));
                } else {
                    batt_m_strbuf_StrBuf_push_text(arena, b, BATT_TEXT("    "));
                    batt_m_codegen_fn_push_param_decl(arena, b, ret_ct, BATT_TEXT("_batt_result"));
                    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = batt_"), (nt.name), BATT_TEXT("_"), (op.name), BATT_TEXT("("), arg_names, BATT_TEXT(");") }, 7));
                    if (batt_m_codegen_fn_is_refined_type(arena, (prog.types), ((op.sig).return_type))) {
                        batt_text rkey = (_batt_slice_get_m_checker_NamedType((prog.types), (((op.sig).return_type).type_id), __FILE__, __LINE__).slice_key);
                        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
                        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    _BATT_CONTRACT_AT(_batt_pred_"), rkey, BATT_TEXT("(_batt_result), \"refinement failed: "), rkey, BATT_TEXT("\", _batt_file, _batt_line);") }, 5));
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
    return batt_m_strbuf_StrBuf_to_text(arena, b);
}

batt_text batt_m_codegen_emit_module_header(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_text plat_header, int64_t mod_idx, bool emit_lines) {
    (void)arena;
    batt_m_strbuf_StrBuf *b = _batt_new_m_strbuf_StrBuf(arena, _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(8192), __FILE__, __LINE__));
    batt_m_codegen_Emitter *em = batt_m_codegen_fn_new_emitter(arena, prog, emit_lines);
    batt_m_checker_ModuleInfo m = _batt_slice_get_m_checker_ModuleInfo((prog.modules), mod_idx, __FILE__, __LINE__);
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#pragma once"));
    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#include \""), plat_header, BATT_TEXT("\"") }, 3));
    batt_mut_slice_text emitted_inc = _batt_new_slice_fill_text(arena, BATT_TEXT(""), batt_add_i64(((int64_t)((prog.modules)).len), INT64_C(1)), __FILE__, __LINE__);
    batt_m_codegen_fn_emit_use_includes(arena, b, (((m.mod_ast).header).uses), emitted_inc, INT64_C(0));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt generated>"));
    batt_m_codegen_fn_emit_named_type_group(arena, b, (prog.types), (m.pub_type_ids));
    int64_t ti = INT64_C(0);
    while (ti < ((int64_t)((m.pub_type_ids)).len)) {
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType((prog.types), _batt_slice_get_i64((m.pub_type_ids), ti, __FILE__, __LINE__), __FILE__, __LINE__);
        if ((nt.kind) == batt_m_checker_TypeKind_Refined) {
            batt_m_codegen_Emitter_emit_refined_pred(arena, em, b, nt);
        }
        ti = batt_add_i64(ti, INT64_C(1));
    }
    int64_t si = INT64_C(0);
    while (si < ((int64_t)((m.pub_type_ids)).len)) {
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType((prog.types), _batt_slice_get_i64((m.pub_type_ids), si, __FILE__, __LINE__), __FILE__, __LINE__);
        if (((nt.kind) == batt_m_checker_TypeKind_Struct) && batt_m_codegen_fn_struct_has_refined_field(arena, (prog.types), nt)) {
            batt_m_codegen_Emitter_emit_struct_ctor(arena, em, b, nt);
        }
        si = batt_add_i64(si, INT64_C(1));
    }
    batt_slice_i64 pfids = (m.pub_func_ids);
    int64_t f4 = INT64_C(0);
    while (f4 < ((int64_t)(pfids).len)) {
        int64_t fid = _batt_slice_get_i64(pfids, f4, __FILE__, __LINE__);
        batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo((prog.funcs), fid, __FILE__, __LINE__);
        batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, (prog.types), ((fi.decl).sig), (fi.sig), batt_m_codegen_fn_func_leading_param(arena, (prog.types), fi));
        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("extern "), batt_m_codegen_fn_c_resolved_return_type(arena, (prog.types), (fi.sig)), BATT_TEXT(" "), (fi.cname), BATT_TEXT("("), (fp.params_str), BATT_TEXT(");") }, 7));
        f4 = batt_add_i64(f4, INT64_C(1));
    }
    if (((int64_t)(pfids).len) > INT64_C(0)) {
        batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    }
    batt_m_strbuf_StrBuf *wrap_buf = _batt_new_m_strbuf_StrBuf(arena, _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(4096), __FILE__, __LINE__));
    int64_t f5 = INT64_C(0);
    while (f5 < ((int64_t)(pfids).len)) {
        int64_t fid = _batt_slice_get_i64(pfids, f5, __FILE__, __LINE__);
        if (batt_m_codegen_fn_func_needs_wrapper(arena, prog, _batt_slice_get_m_checker_FuncInfo((prog.funcs), fid, __FILE__, __LINE__))) {
            batt_m_codegen_Emitter_emit_func_wrapper(arena, em, wrap_buf, fid);
        }
        f5 = batt_add_i64(f5, INT64_C(1));
    }
    batt_m_codegen_Emitter_emit_slice_op_helpers(arena, em, b);
    batt_m_strbuf_StrBuf_push_text(arena, b, batt_m_strbuf_StrBuf_to_text(arena, wrap_buf));
    return batt_m_strbuf_StrBuf_to_text(arena, b);
}

batt_text batt_m_codegen_emit_module_source(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_text plat_header, int64_t mod_idx, bool emit_lines) {
    (void)arena;
    batt_m_strbuf_StrBuf *b = _batt_new_m_strbuf_StrBuf(arena, _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__));
    batt_m_codegen_Emitter *em = batt_m_codegen_fn_new_emitter(arena, prog, emit_lines);
    batt_m_checker_ModuleInfo m = _batt_slice_get_m_checker_ModuleInfo((prog.modules), mod_idx, __FILE__, __LINE__);
    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#include \""), plat_header, BATT_TEXT("\"") }, 3));
    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#include \"mod_"), (m.name), BATT_TEXT(".h\"") }, 3));
    batt_mut_slice_text emitted_inc = _batt_new_slice_fill_text(arena, BATT_TEXT(""), batt_add_i64(((int64_t)((prog.modules)).len), INT64_C(1)), __FILE__, __LINE__);
    _batt_mut_slice_set_text(emitted_inc, INT64_C(0), (m.name), __FILE__, __LINE__);
    int64_t inc_cnt = INT64_C(1);
    inc_cnt = batt_m_codegen_fn_emit_use_includes(arena, b, (((m.mod_ast).header).uses), emitted_inc, inc_cnt);
    int64_t ufi = INT64_C(0);
    while (ufi < ((int64_t)(((m.mod_ast).files)).len)) {
        inc_cnt = batt_m_codegen_fn_emit_use_includes(arena, b, (_batt_slice_get_m_ast_SourceFile(((m.mod_ast).files), ufi, __FILE__, __LINE__).uses), emitted_inc, inc_cnt);
        ufi = batt_add_i64(ufi, INT64_C(1));
    }
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt generated>"));
    batt_slice_i64 priv_tids = batt_m_codegen_fn_private_type_ids(arena, (m.all_type_ids), (m.pub_type_ids));
    batt_m_codegen_fn_emit_named_type_group(arena, b, (prog.types), priv_tids);
    int64_t ti = INT64_C(0);
    while (ti < ((int64_t)(priv_tids).len)) {
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType((prog.types), _batt_slice_get_i64(priv_tids, ti, __FILE__, __LINE__), __FILE__, __LINE__);
        if ((nt.kind) == batt_m_checker_TypeKind_Refined) {
            batt_m_codegen_Emitter_emit_refined_pred(arena, em, b, nt);
        }
        ti = batt_add_i64(ti, INT64_C(1));
    }
    int64_t si = INT64_C(0);
    while (si < ((int64_t)(priv_tids).len)) {
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType((prog.types), _batt_slice_get_i64(priv_tids, si, __FILE__, __LINE__), __FILE__, __LINE__);
        if (((nt.kind) == batt_m_checker_TypeKind_Struct) && batt_m_codegen_fn_struct_has_refined_field(arena, (prog.types), nt)) {
            batt_m_codegen_Emitter_emit_struct_ctor(arena, em, b, nt);
        }
        si = batt_add_i64(si, INT64_C(1));
    }
    batt_slice_i64 fids = (m.all_func_ids);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(fids).len)) {
        int64_t fid = _batt_slice_get_i64(fids, i, __FILE__, __LINE__);
        batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo((prog.funcs), fid, __FILE__, __LINE__);
        if (!((fi.is_public))) {
            batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, (prog.types), ((fi.decl).sig), (fi.sig), batt_m_codegen_fn_func_leading_param(arena, (prog.types), fi));
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static "), batt_m_codegen_fn_c_resolved_return_type(arena, (prog.types), (fi.sig)), BATT_TEXT(" "), (fi.cname), BATT_TEXT("("), (fp.params_str), BATT_TEXT(");") }, 7));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf *func_buf = _batt_new_m_strbuf_StrBuf(arena, _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__));
    int64_t w = INT64_C(0);
    while (w < ((int64_t)(fids).len)) {
        int64_t fid = _batt_slice_get_i64(fids, w, __FILE__, __LINE__);
        batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo((prog.funcs), fid, __FILE__, __LINE__);
        if ((!((fi.is_public))) && batt_m_codegen_fn_func_needs_wrapper(arena, prog, fi)) {
            batt_m_codegen_Emitter_emit_func_wrapper(arena, em, func_buf, fid);
        }
        w = batt_add_i64(w, INT64_C(1));
    }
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
    batt_m_codegen_Emitter_emit_slice_op_helpers(arena, em, b);
    batt_m_codegen_Emitter_emit_new_keep_helpers(arena, em, b);
    batt_m_codegen_Emitter_emit_inspect_helpers(arena, em, b);
    batt_m_strbuf_StrBuf_push_text(arena, b, batt_m_strbuf_StrBuf_to_text(arena, func_buf));
    return batt_m_strbuf_StrBuf_to_text(arena, b);
}

batt_text batt_m_codegen_emit_main_source(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_text plat_header, bool emit_lines) {
    (void)arena;
    batt_m_strbuf_StrBuf *b = _batt_new_m_strbuf_StrBuf(arena, _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__));
    batt_m_codegen_Emitter *em = batt_m_codegen_fn_new_emitter(arena, prog, emit_lines);
    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#include \""), plat_header, BATT_TEXT("\"") }, 3));
    batt_mut_slice_text emitted_inc = _batt_new_slice_fill_text(arena, BATT_TEXT(""), batt_add_i64(((int64_t)((prog.modules)).len), INT64_C(1)), __FILE__, __LINE__);
    batt_m_codegen_fn_emit_use_includes(arena, b, ((prog.source_file).uses), emitted_inc, INT64_C(0));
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
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static "), batt_m_codegen_fn_c_resolved_return_type(arena, (prog.types), (fi.sig)), BATT_TEXT(" "), (fi.cname), BATT_TEXT("("), (fp.params_str), BATT_TEXT(");") }, 7));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf *func_buf = _batt_new_m_strbuf_StrBuf(arena, _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__));
    int64_t w = INT64_C(0);
    while (w < ((int64_t)(fids).len)) {
        int64_t fid = _batt_slice_get_i64(fids, w, __FILE__, __LINE__);
        if (batt_m_codegen_fn_func_needs_wrapper(arena, prog, _batt_slice_get_m_checker_FuncInfo((prog.funcs), fid, __FILE__, __LINE__))) {
            batt_m_codegen_Emitter_emit_func_wrapper(arena, em, func_buf, fid);
        }
        w = batt_add_i64(w, INT64_C(1));
    }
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
    batt_m_codegen_Emitter_emit_slice_op_helpers(arena, em, b);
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

static bool batt_m_codegen_Emitter_is_platform_type_id(batt_arena *arena, const batt_m_codegen_Emitter *self, int64_t tid) {
    (void)arena;
    (void)self;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(((self->prog).platform_type_ids)).len)) {
        if (_batt_slice_get_i64(((self->prog).platform_type_ids), i, __FILE__, __LINE__) == tid) {
            return true;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return false;
}

static void batt_m_codegen_Emitter_use_slice_op(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text op, batt_text macro_name, int64_t tid) {
    (void)arena;
    (void)self;
    if ((tid <= INT64_C(3)) || batt_m_codegen_Emitter_is_platform_type_id(arena, self, tid)) {
        return;
    }
    int64_t i = INT64_C(0);
    while (i < (self->slice_op_cnt)) {
        if (((_batt_mut_slice_get_m_codegen_SliceOpEntry((self->slice_op_helpers), i, __FILE__, __LINE__).type_id) == tid) && batt_text_eq((_batt_mut_slice_get_m_codegen_SliceOpEntry((self->slice_op_helpers), i, __FILE__, __LINE__).op), op)) {
            return;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    if ((self->slice_op_cnt) == ((int64_t)((self->slice_op_helpers)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->slice_op_helpers)).len), INT64_C(2));
        batt_m_codegen_SliceOpEntry dummy = ((batt_m_codegen_SliceOpEntry){ .op = BATT_TEXT(""), .macro_name = BATT_TEXT(""), .type_id = batt_neg_i64(INT64_C(1)) });
        batt_mut_slice_m_codegen_SliceOpEntry next = _batt_new_slice_fill_m_codegen_SliceOpEntry(arena, dummy, nc, __FILE__, __LINE__);
        int64_t k = INT64_C(0);
        while (k < (self->slice_op_cnt)) {
            _batt_mut_slice_set_m_codegen_SliceOpEntry(next, k, _batt_mut_slice_get_m_codegen_SliceOpEntry((self->slice_op_helpers), k, __FILE__, __LINE__), __FILE__, __LINE__);
            k = batt_add_i64(k, INT64_C(1));
        }
        self->slice_op_helpers = next;
    }
    _batt_mut_slice_set_m_codegen_SliceOpEntry(self->slice_op_helpers, (self->slice_op_cnt), ((batt_m_codegen_SliceOpEntry){ .op = op, .macro_name = macro_name, .type_id = tid }), __FILE__, __LINE__);
    self->slice_op_cnt = batt_add_i64((self->slice_op_cnt), INT64_C(1));
}

static void batt_m_codegen_Emitter_emit_slice_op_helpers(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_strbuf_StrBuf *b) {
    (void)arena;
    (void)self;
    if ((self->slice_op_cnt) == INT64_C(0)) {
        return;
    }
    int64_t i = INT64_C(0);
    while (i < (self->slice_op_cnt)) {
        batt_m_codegen_SliceOpEntry e = _batt_mut_slice_get_m_codegen_SliceOpEntry((self->slice_op_helpers), i, __FILE__, __LINE__);
        batt_m_checker_NamedType nt = _batt_slice_get_m_checker_NamedType(((self->prog).types), (e.type_id), __FILE__, __LINE__);
        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#ifndef _BATT_OP_"), (e.op), BATT_TEXT("_"), (nt.slice_key) }, 4));
        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#define _BATT_OP_"), (e.op), BATT_TEXT("_"), (nt.slice_key) }, 4));
        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ (e.macro_name), BATT_TEXT("("), (nt.slice_key), BATT_TEXT(", "), (nt.cname), BATT_TEXT(")") }, 6));
        batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
        i = batt_add_i64(i, INT64_C(1));
    }
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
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

static batt_text batt_m_codegen_Emitter_adapt_slice_ro(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text code, batt_m_checker_Type actual, batt_m_checker_Type target) {
    (void)arena;
    (void)self;
    if ((((actual.is_slice) && (actual.is_mut)) && (target.is_slice)) && (!((target.is_mut)))) {
        batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("as_ro"), BATT_TEXT("BATT_DEFINE_SLICE_AS_RO"), (actual.type_id));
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
        batt_m_ast_Expr _batt_m_1 = (*(expr));
        switch (_batt_m_1.tag) {
        case batt_m_ast_Expr_tag_Ident: {
            batt_m_ast_IdentExpr e = _batt_m_1.data.Ident;
            batt_text name = batt_m_codegen_Emitter_lookup_rename(arena, self, (e.name));
            int64_t vi = batt_m_codegen_Emitter_lookup_var(arena, self, name);
            if (vi >= INT64_C(0)) {
                return ((batt_m_codegen_EmittedExpr){ .code = name, .typ = (_batt_mut_slice_get_m_codegen_ScopeVar((self->vars), vi, __FILE__, __LINE__).typ) });
            }
            return ((batt_m_codegen_EmittedExpr){ .code = name, .typ = batt_m_codegen_fn_void_t(arena) });
        }
        case batt_m_ast_Expr_tag_Result: {
            return ((batt_m_codegen_EmittedExpr){ .code = BATT_TEXT("_batt_result"), .typ = (self->cur_ret_type) });
        }
        case batt_m_ast_Expr_tag_SelfExpr: {
            if (self->in_refined_pred) {
                return ((batt_m_codegen_EmittedExpr){ .code = BATT_TEXT("self"), .typ = (self->refined_self_type) });
            }
            batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo(((self->prog).funcs), (self->cur_func_id), __FILE__, __LINE__);
            batt_m_checker_Type st = ((batt_m_checker_Type){ .is_ptr = true, .is_slice = false, .is_mut = (fi.recv_mutate), .type_id = (fi.recv_type_id) });
            return ((batt_m_codegen_EmittedExpr){ .code = BATT_TEXT("self"), .typ = st });
        }
        case batt_m_ast_Expr_tag_Int: {
            batt_m_ast_IntLit e = _batt_m_1.data.Int;
            if (((has_exp && (!((exp_t.is_ptr)))) && (!((exp_t.is_slice)))) && ((exp_t.type_id) >= INT64_C(0))) {
                int64_t u = batt_m_codegen_fn_underlying_tid(arena, ((self->prog).types), (exp_t.type_id));
                if ((_batt_slice_get_m_checker_NamedType(((self->prog).types), u, __FILE__, __LINE__).kind) == batt_m_checker_TypeKind_U8) {
                    return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("((uint8_t)"), (e.value), BATT_TEXT(")") }, 3), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(1)) });
                }
            }
            return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("INT64_C("), (e.value), BATT_TEXT(")") }, 3), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(2)) });
        }
        case batt_m_ast_Expr_tag_Byte: {
            batt_m_ast_ByteLit e = _batt_m_1.data.Byte;
            return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("((uint8_t)"), batt_u8_to_text(arena, (e.value)), BATT_TEXT(")") }, 3), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(1)) });
        }
        case batt_m_ast_Expr_tag_Bool: {
            batt_m_ast_BoolLit e = _batt_m_1.data.Bool;
            if (e.value) {
                return ((batt_m_codegen_EmittedExpr){ .code = BATT_TEXT("true"), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(0)) });
            }
            return ((batt_m_codegen_EmittedExpr){ .code = BATT_TEXT("false"), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(0)) });
        }
        case batt_m_ast_Expr_tag_String: {
            batt_m_ast_StringLit e = _batt_m_1.data.String;
            batt_m_strbuf_StrBuf b = batt_m_strbuf_make(arena);
            batt_m_strbuf_StrBuf_push_text(arena, &(b), BATT_TEXT("BATT_TEXT("));
            batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)34));
            batt_m_strbuf_StrBuf_push_c_escaped(arena, &(b), (e.value));
            batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)34));
            batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)41));
            return ((batt_m_codegen_EmittedExpr){ .code = batt_m_strbuf_StrBuf_to_text(arena, &(b)), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(3)) });
        }
        case batt_m_ast_Expr_tag_Interp: {
            batt_m_ast_InterpExpr e = _batt_m_1.data.Interp;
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
        }
        case batt_m_ast_Expr_tag_Paren: {
            batt_m_ast_ParenExpr e = _batt_m_1.data.Paren;
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, (e.expr), has_exp, exp_t);
            return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), (r.code), BATT_TEXT(")") }, 3), .typ = (r.typ) });
        }
        case batt_m_ast_Expr_tag_Deref: {
            batt_m_ast_DerefExpr e = _batt_m_1.data.Deref;
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr(arena, self, (e.expr));
            return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(*("), (r.code), BATT_TEXT("))") }, 3), .typ = batt_m_codegen_fn_val_t(arena, ((r.typ).type_id)) });
        }
        case batt_m_ast_Expr_tag_Unary: {
            batt_m_ast_UnaryExpr e = _batt_m_1.data.Unary;
            if ((e.op) == batt_m_token_Kind_Bang) {
                batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, (e.expr), true, batt_m_codegen_fn_val_t(arena, INT64_C(0)));
                return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(!("), (r.code), BATT_TEXT("))") }, 3), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(0)) });
            }
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, (e.expr), true, batt_m_codegen_fn_val_t(arena, INT64_C(2)));
            return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_neg_i64("), (r.code), BATT_TEXT(")") }, 3), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(2)) });
        }
        case batt_m_ast_Expr_tag_New: {
            batt_m_ast_NewExpr e = _batt_m_1.data.New;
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
        }
        case batt_m_ast_Expr_tag_NewSlice: {
            batt_m_ast_NewSliceExpr e = _batt_m_1.data.NewSlice;
            bool has_elem = false;
            batt_m_checker_Type elem_t = batt_m_codegen_fn_void_t(arena);
            bool is_mut = true;
            if ((has_exp && (exp_t.is_slice)) && ((exp_t.type_id) >= INT64_C(0))) {
                has_elem = true;
                elem_t = batt_m_codegen_fn_val_t(arena, (exp_t.type_id));
                is_mut = (exp_t.is_mut);
            }
            {
                batt_m_ast_OptExpr _batt_m_2 = (e.init);
                switch (_batt_m_2.tag) {
                case batt_m_ast_OptExpr_tag_Some: {
                    const batt_m_ast_Expr *init_e = _batt_m_2.data.Some;
                    batt_m_codegen_EmittedExpr ir = batt_m_codegen_Emitter_emit_expr_expected(arena, self, init_e, has_elem, elem_t);
                    batt_m_checker_Type final_et = (ir.typ);
                    batt_text init_code = (ir.code);
                    if (has_elem) {
                        final_et = elem_t;
                        init_code = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, (ir.code), (ir.typ), elem_t);
                    }
                    batt_text len_code = BATT_TEXT("0");
                    {
                        batt_m_ast_OptExpr _batt_m_3 = (e.len_expr);
                        if (_batt_m_3.tag == batt_m_ast_OptExpr_tag_Some) {
                            const batt_m_ast_Expr *le = _batt_m_3.data.Some;
                            batt_m_codegen_EmittedExpr lr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, le, true, batt_m_codegen_fn_val_t(arena, INT64_C(2)));
                            len_code = (lr.code);
                        }
                    }
                    batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("new_fill"), BATT_TEXT("BATT_DEFINE_NEW_SLICE_FILL"), (final_et.type_id));
                    batt_text sk = (_batt_slice_get_m_checker_NamedType(((self->prog).types), (final_et.type_id), __FILE__, __LINE__).slice_key);
                    batt_text code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_slice_fill_"), sk, BATT_TEXT("(arena, "), init_code, BATT_TEXT(", "), len_code, BATT_TEXT(", __FILE__, __LINE__)") }, 7);
                    batt_m_checker_Type res_t = ((batt_m_checker_Type){ .is_ptr = false, .is_slice = true, .is_mut = is_mut, .type_id = (final_et.type_id) });
                    if (!(is_mut)) {
                        batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("as_ro"), BATT_TEXT("BATT_DEFINE_SLICE_AS_RO"), (final_et.type_id));
                        code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_as_ro_slice_"), sk, BATT_TEXT("("), code, BATT_TEXT(")") }, 5);
                    }
                    return ((batt_m_codegen_EmittedExpr){ .code = code, .typ = res_t });
                }
                case batt_m_ast_OptExpr_tag_None: {
                    if (((int64_t)((e.elems)).len) == INT64_C(0)) {
                        batt_m_checker_Type res_t = ((batt_m_checker_Type){ .is_ptr = false, .is_slice = true, .is_mut = is_mut, .type_id = (elem_t.type_id) });
                        batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, ((self->prog).types), res_t);
                        return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(("), ct, BATT_TEXT("){ .ptr = NULL, .len = 0 })") }, 3), .typ = res_t });
                    }
                    batt_m_codegen_EmittedExpr first_r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, _batt_new_m_ast_Expr(arena, _batt_slice_get_m_ast_Expr((e.elems), INT64_C(0), __FILE__, __LINE__)), has_elem, elem_t);
                    batt_m_checker_Type final_et = (first_r.typ);
                    if (has_elem) {
                        final_et = elem_t;
                    }
                    batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("new_copy"), BATT_TEXT("BATT_DEFINE_NEW_SLICE_COPY"), (final_et.type_id));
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
                        batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("as_ro"), BATT_TEXT("BATT_DEFINE_SLICE_AS_RO"), (final_et.type_id));
                        code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_as_ro_slice_"), sk, BATT_TEXT("("), code, BATT_TEXT(")") }, 5);
                    }
                    return ((batt_m_codegen_EmittedExpr){ .code = code, .typ = res_t });
                }
                }
            }
            break;
        }
        case batt_m_ast_Expr_tag_Keep: {
            batt_m_ast_KeepExpr e = _batt_m_1.data.Keep;
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, (e.expr), has_exp, exp_t);
            batt_text helper = batt_m_codegen_Emitter_register_keep_helper(arena, self, (r.typ));
            return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ helper, BATT_TEXT("(arena, "), (r.code), BATT_TEXT(")") }, 4), .typ = (r.typ) });
        }
        case batt_m_ast_Expr_tag_Index: {
            batt_m_ast_IndexExpr e = _batt_m_1.data.Index;
            batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, (e.x));
            batt_m_codegen_EmittedExpr ir = batt_m_codegen_Emitter_emit_expr_expected(arena, self, (e.index), true, batt_m_codegen_fn_val_t(arena, INT64_C(2)));
            batt_text sk = (_batt_slice_get_m_checker_NamedType(((self->prog).types), ((xr.typ).type_id), __FILE__, __LINE__).slice_key);
            batt_text fn_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_slice_get_"), sk }, 2);
            if ((xr.typ).is_mut) {
                batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("mut_get"), BATT_TEXT("BATT_DEFINE_MUT_SLICE_GET"), ((xr.typ).type_id));
                fn_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_mut_slice_get_"), sk }, 2);
            } else {
                batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("get"), BATT_TEXT("BATT_DEFINE_SLICE_GET"), ((xr.typ).type_id));
            }
            return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ fn_name, BATT_TEXT("("), (xr.code), BATT_TEXT(", "), (ir.code), BATT_TEXT(", __FILE__, __LINE__)") }, 6), .typ = batt_m_codegen_fn_val_t(arena, ((xr.typ).type_id)) });
        }
        case batt_m_ast_Expr_tag_Slice: {
            batt_m_ast_SliceExpr e = _batt_m_1.data.Slice;
            batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, (e.x));
            batt_text lo_code = BATT_TEXT("INT64_C(0)");
            {
                batt_m_ast_OptExpr _batt_m_4 = (e.low);
                if (_batt_m_4.tag == batt_m_ast_OptExpr_tag_Some) {
                    const batt_m_ast_Expr *lo = _batt_m_4.data.Some;
                    batt_m_codegen_EmittedExpr lr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, lo, true, batt_m_codegen_fn_val_t(arena, INT64_C(2)));
                    lo_code = (lr.code);
                }
            }
            batt_text has_hi = BATT_TEXT("false");
            batt_text hi_code = BATT_TEXT("INT64_C(0)");
            {
                batt_m_ast_OptExpr _batt_m_5 = (e.high);
                if (_batt_m_5.tag == batt_m_ast_OptExpr_tag_Some) {
                    const batt_m_ast_Expr *hi = _batt_m_5.data.Some;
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
                batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("mut_sub"), BATT_TEXT("BATT_DEFINE_MUT_SLICE_SUB"), ((xr.typ).type_id));
                return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_mut_slice_sub_"), sk, BATT_TEXT("("), (xr.code), BATT_TEXT(", "), lo_code, BATT_TEXT(", "), has_hi, BATT_TEXT(", "), hi_code, BATT_TEXT(", __FILE__, __LINE__)") }, 11), .typ = (xr.typ) });
            }
            batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("sub"), BATT_TEXT("BATT_DEFINE_SLICE_SUB"), ((xr.typ).type_id));
            return ((batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_slice_sub_"), sk, BATT_TEXT("("), (xr.code), BATT_TEXT(", "), lo_code, BATT_TEXT(", "), has_hi, BATT_TEXT(", "), hi_code, BATT_TEXT(", __FILE__, __LINE__)") }, 11), .typ = (xr.typ) });
        }
        case batt_m_ast_Expr_tag_StructLit: {
            batt_m_ast_StructLit e = _batt_m_1.data.StructLit;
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
        }
        case batt_m_ast_Expr_tag_Binary: {
            batt_m_ast_BinaryExpr e = _batt_m_1.data.Binary;
            return batt_m_codegen_Emitter_emit_binary_expr(arena, self, e);
        }
        case batt_m_ast_Expr_tag_Selector: {
            batt_m_ast_SelectorExpr e = _batt_m_1.data.Selector;
            return batt_m_codegen_Emitter_emit_selector_expr(arena, self, e);
        }
        case batt_m_ast_Expr_tag_Call: {
            batt_m_ast_CallExpr e = _batt_m_1.data.Call;
            return batt_m_codegen_Emitter_emit_call_expr(arena, self, e);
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
            batt_m_ast_Expr _batt_m_6 = (*((e.x)));
            switch (_batt_m_6.tag) {
            case batt_m_ast_Expr_tag_Ident: {
                batt_m_ast_IdentExpr id = _batt_m_6.data.Ident;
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
                batt_m_ast_SelectorExpr inner = _batt_m_6.data.Selector;
                if ((!((inner.arrow))) && (!((inner.mutate)))) {
                    {
                        batt_m_ast_Expr _batt_m_7 = (*((inner.x)));
                        switch (_batt_m_7.tag) {
                        case batt_m_ast_Expr_tag_Ident: {
                            batt_m_ast_IdentExpr mod_id = _batt_m_7.data.Ident;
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
        batt_m_ast_Expr _batt_m_8 = (*((call.callee)));
        switch (_batt_m_8.tag) {
        case batt_m_ast_Expr_tag_Ident: {
            batt_m_ast_IdentExpr id = _batt_m_8.data.Ident;
            int64_t fid = batt_neg_i64(INT64_C(1));
            if ((self->cur_mod_idx) >= INT64_C(0)) {
                fid = batt_m_codegen_Emitter_find_func_in_ids(arena, self, (_batt_slice_get_m_checker_ModuleInfo(((self->prog).modules), (self->cur_mod_idx), __FILE__, __LINE__).all_func_ids), (id.name));
            } else {
                fid = batt_m_codegen_Emitter_find_func_in_ids(arena, self, ((self->prog).main_func_ids), (id.name));
            }
            return batt_m_codegen_Emitter_emit_func_call(arena, self, call, fid);
        }
        case batt_m_ast_Expr_tag_Selector: {
            batt_m_ast_SelectorExpr sel = _batt_m_8.data.Selector;
            if ((!((sel.arrow))) && (!((sel.mutate)))) {
                {
                    batt_m_ast_Expr _batt_m_9 = (*((sel.x)));
                    switch (_batt_m_9.tag) {
                    case batt_m_ast_Expr_tag_Ident: {
                        batt_m_ast_IdentExpr id = _batt_m_9.data.Ident;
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
                        batt_m_ast_SelectorExpr inner = _batt_m_9.data.Selector;
                        if ((!((inner.arrow))) && (!((inner.mutate)))) {
                            {
                                batt_m_ast_Expr _batt_m_10 = (*((inner.x)));
                                switch (_batt_m_10.tag) {
                                case batt_m_ast_Expr_tag_Ident: {
                                    batt_m_ast_IdentExpr mod_id = _batt_m_10.data.Ident;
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
        }
        default: {
            return ((batt_m_codegen_EmittedExpr){ .code = BATT_TEXT(""), .typ = batt_m_codegen_fn_void_t(arena) });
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
        batt_m_ast_OptTypeExpr _batt_m_11 = rt;
        switch (_batt_m_11.tag) {
        case batt_m_ast_OptTypeExpr_tag_None: {
            return BATT_TEXT("void");
        }
        case batt_m_ast_OptTypeExpr_tag_Some: {
            batt_m_ast_TypeExpr te = _batt_m_11.data.Some;
            return batt_m_codegen_fn_c_ast_type(arena, te);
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
            batt_m_ast_OptTypeExpr _batt_m_12 = (_batt_slice_get_m_ast_Enumerator((d.items), k, __FILE__, __LINE__).payload);
            switch (_batt_m_12.tag) {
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
                batt_m_ast_OptTypeExpr _batt_m_13 = (_batt_slice_get_m_ast_Enumerator((d.items), p, __FILE__, __LINE__).payload);
                switch (_batt_m_13.tag) {
                case batt_m_ast_OptTypeExpr_tag_Some: {
                    batt_m_ast_TypeExpr te = _batt_m_13.data.Some;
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
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define BATT_DEFINE_SLICE_AS_RO(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    static inline batt_slice_##Name _batt_as_ro_slice_##Name(batt_mut_slice_##Name s) { \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        return (batt_slice_##Name){ .ptr = s.ptr, .len = s.len }; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define BATT_DEFINE_SLICE_GET(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    static inline ElemC _batt_slice_get_##Name(batt_slice_##Name s, int64_t idx, const char *file, int line) { \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        _BATT_ASSERT_AT(idx >= 0 && (size_t)idx < s.len, \"slice index out of bounds\", file, line); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        return s.ptr[idx]; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define BATT_DEFINE_MUT_SLICE_GET(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    static inline ElemC _batt_mut_slice_get_##Name(batt_mut_slice_##Name s, int64_t idx, const char *file, int line) { \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        _BATT_ASSERT_AT(idx >= 0 && (size_t)idx < s.len, \"slice index out of bounds\", file, line); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        return s.ptr[idx]; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define BATT_DEFINE_MUT_SLICE_SET(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    static inline void _batt_mut_slice_set_##Name(batt_mut_slice_##Name s, int64_t idx, ElemC val, const char *file, int line) { \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        _BATT_ASSERT_AT(idx >= 0 && (size_t)idx < s.len, \"slice index out of bounds\", file, line); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        s.ptr[idx] = val; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define BATT_DEFINE_SLICE_SUB(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    static inline batt_slice_##Name _batt_slice_sub_##Name(batt_slice_##Name s, int64_t lo, bool has_hi, int64_t hi, const char *file, int line) { \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        int64_t end = has_hi ? hi : (int64_t)s.len; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        _BATT_ASSERT_AT(lo >= 0 && lo <= end && (size_t)end <= s.len, \"slice bounds out of range\", file, line); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        size_t n = (size_t)(end - lo); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        return (batt_slice_##Name){ .ptr = n == 0 ? s.ptr : s.ptr + (size_t)lo, .len = n }; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define BATT_DEFINE_MUT_SLICE_SUB(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    static inline batt_mut_slice_##Name _batt_mut_slice_sub_##Name(batt_mut_slice_##Name s, int64_t lo, bool has_hi, int64_t hi, const char *file, int line) { \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        int64_t end = has_hi ? hi : (int64_t)s.len; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        _BATT_ASSERT_AT(lo >= 0 && lo <= end && (size_t)end <= s.len, \"slice bounds out of range\", file, line); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        size_t n = (size_t)(end - lo); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        return (batt_mut_slice_##Name){ .ptr = n == 0 ? s.ptr : s.ptr + (size_t)lo, .len = n }; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define BATT_DEFINE_NEW_SLICE_FILL(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    static inline batt_mut_slice_##Name _batt_new_slice_fill_##Name(batt_arena *arena, ElemC init, int64_t len, const char *file, int line) { \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        _BATT_ASSERT_AT(len >= 0, \"slice length must be non-negative\", file, line); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (len <= 0) { return (batt_mut_slice_##Name){ .ptr = NULL, .len = 0 }; } \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        ElemC *p = (ElemC *)batt_arena_alloc(arena, (size_t)len * sizeof(ElemC), _Alignof(ElemC)); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        for (int64_t i = 0; i < len; i++) { p[i] = init; } \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        return (batt_mut_slice_##Name){ .ptr = p, .len = (size_t)len }; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define BATT_DEFINE_NEW_SLICE_COPY(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    static inline batt_mut_slice_##Name _batt_new_slice_copy_##Name(batt_arena *arena, const ElemC *src, size_t len) { \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (len == 0) { return (batt_mut_slice_##Name){ .ptr = NULL, .len = 0 }; } \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        ElemC *p = (ElemC *)batt_arena_alloc(arena, len * sizeof(ElemC), _Alignof(ElemC)); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        memcpy(p, src, len * sizeof(ElemC)); \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        return (batt_mut_slice_##Name){ .ptr = p, .len = len }; \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_strbuf_StrBuf_push_byte(arena, b, ((uint8_t)10));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#define BATT_DEFINE_SLICE_OPS(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    BATT_DEFINE_SLICE_AS_RO(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    BATT_DEFINE_SLICE_GET(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    BATT_DEFINE_MUT_SLICE_GET(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    BATT_DEFINE_MUT_SLICE_SET(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    BATT_DEFINE_SLICE_SUB(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    BATT_DEFINE_MUT_SLICE_SUB(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    BATT_DEFINE_NEW_SLICE_FILL(Name, ElemC) \\"));
    batt_m_strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    BATT_DEFINE_NEW_SLICE_COPY(Name, ElemC)"));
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
    batt_m_codegen_SliceOpEntry dummy_so = ((batt_m_codegen_SliceOpEntry){ .op = BATT_TEXT(""), .macro_name = BATT_TEXT(""), .type_id = batt_neg_i64(INT64_C(1)) });
    return _batt_new_m_codegen_Emitter(arena, ((batt_m_codegen_Emitter){ .prog = prog, .emit_lines = emit_lines, .cur_mod_idx = batt_neg_i64(INT64_C(1)), .cur_uses = empty_u, .cur_func_id = batt_neg_i64(INT64_C(1)), .cur_ret_type = batt_m_codegen_fn_void_t(arena), .in_refined_pred = false, .refined_self_type = batt_m_codegen_fn_void_t(arena), .vars = _batt_new_slice_fill_m_codegen_ScopeVar(arena, dummy_sv, INT64_C(64), __FILE__, __LINE__), .var_cnt = INT64_C(0), .scope_level = INT64_C(0), .renames = empty_r, .match_seq = INT64_C(0), .arena_seq = INT64_C(0), .arena_marks = _batt_new_slice_fill_text(arena, BATT_TEXT(""), INT64_C(16), __FILE__, __LINE__), .arena_mark_cnt = INT64_C(0), .loop_arena_depths = _batt_new_slice_fill_i64(arena, INT64_C(0), INT64_C(16), __FILE__, __LINE__), .loop_depth = INT64_C(0), .new_helpers = _batt_new_slice_fill_m_codegen_HelperEntry(arena, dummy_he, INT64_C(32), __FILE__, __LINE__), .new_helper_cnt = INT64_C(0), .keep_helpers = _batt_new_slice_fill_m_codegen_HelperEntry(arena, dummy_he, INT64_C(32), __FILE__, __LINE__), .keep_helper_cnt = INT64_C(0), .inspect_helpers = _batt_new_slice_fill_m_codegen_HelperEntry(arena, dummy_he, INT64_C(32), __FILE__, __LINE__), .inspect_helper_cnt = INT64_C(0), .slice_op_helpers = _batt_new_slice_fill_m_codegen_SliceOpEntry(arena, dummy_so, INT64_C(32), __FILE__, __LINE__), .slice_op_cnt = INT64_C(0) }));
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

static bool batt_m_codegen_fn_contains_i64(batt_arena *arena, batt_slice_i64 ids, int64_t target) {
    (void)arena;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(ids).len)) {
        if (_batt_slice_get_i64(ids, i, __FILE__, __LINE__) == target) {
            return true;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return false;
}

static batt_slice_i64 batt_m_codegen_fn_private_type_ids(batt_arena *arena, batt_slice_i64 all_ids, batt_slice_i64 pub_ids) {
    (void)arena;
    if (((int64_t)(all_ids).len) == ((int64_t)(pub_ids).len)) {
        batt_slice_i64 empty = ((batt_slice_i64){ .ptr = NULL, .len = 0 });
        return empty;
    }
    batt_mut_slice_i64 out = _batt_new_slice_fill_i64(arena, INT64_C(0), ((int64_t)(all_ids).len), __FILE__, __LINE__);
    int64_t cnt = INT64_C(0);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(all_ids).len)) {
        if (!(batt_m_codegen_fn_contains_i64(arena, pub_ids, _batt_slice_get_i64(all_ids, i, __FILE__, __LINE__)))) {
            _batt_mut_slice_set_i64(out, cnt, _batt_slice_get_i64(all_ids, i, __FILE__, __LINE__), __FILE__, __LINE__);
            cnt = batt_add_i64(cnt, INT64_C(1));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return _batt_as_ro_slice_i64(_batt_mut_slice_sub_i64(out, INT64_C(0), true, cnt, __FILE__, __LINE__));
}

static int64_t batt_m_codegen_fn_emit_use_includes(batt_arena *arena, batt_m_strbuf_StrBuf *b, batt_slice_m_ast_UseDecl uses, batt_mut_slice_text emitted, int64_t emitted_cnt) {
    (void)arena;
    int64_t cnt = emitted_cnt;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(uses).len)) {
        batt_text uname = (_batt_slice_get_m_ast_UseDecl(uses, i, __FILE__, __LINE__).name);
        bool seen = false;
        int64_t k = INT64_C(0);
        while (k < cnt) {
            if (batt_text_eq(_batt_mut_slice_get_text(emitted, k, __FILE__, __LINE__), uname)) {
                seen = true;
                break;
            }
            k = batt_add_i64(k, INT64_C(1));
        }
        if (!(seen)) {
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#include \"mod_"), uname, BATT_TEXT(".h\"") }, 3));
            _batt_mut_slice_set_text(emitted, cnt, uname, __FILE__, __LINE__);
            cnt = batt_add_i64(cnt, INT64_C(1));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return cnt;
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

static bool batt_m_codegen_fn_stmts_end_with_return_or_continue(batt_arena *arena, batt_slice_m_ast_Stmt stmts) {
    (void)arena;
    if (((int64_t)(stmts).len) == INT64_C(0)) {
        return false;
    }
    {
        batt_m_ast_Stmt _batt_m_14 = _batt_slice_get_m_ast_Stmt(stmts, batt_sub_i64(((int64_t)(stmts).len), INT64_C(1)), __FILE__, __LINE__);
        switch (_batt_m_14.tag) {
        case batt_m_ast_Stmt_tag_Return:
        case batt_m_ast_Stmt_tag_Continue: {
            return true;
        }
        default: {
            return false;
        }
        }
    }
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
        batt_m_ast_ElseBranch _batt_m_15 = (s.else_branch);
        switch (_batt_m_15.tag) {
        case batt_m_ast_ElseBranch_tag_None: {
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIf: {
            const batt_m_ast_IfStmt *ei = _batt_m_15.data.ElseIf;
            batt_m_strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("} else ") }, 2));
            batt_m_codegen_Emitter_emit_if_stmt(arena, self, b, (*(ei)), indent, true);
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIfLet: {
            const batt_m_ast_IfLetStmt *eil = _batt_m_15.data.ElseIfLet;
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("} else {") }, 2));
            batt_m_codegen_Emitter_emit_if_let_stmt(arena, self, b, (*(eil)), batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseBlock: {
            const batt_m_ast_Block *eb = _batt_m_15.data.ElseBlock;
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
        batt_m_ast_ElseBranch _batt_m_16 = (s.else_branch);
        switch (_batt_m_16.tag) {
        case batt_m_ast_ElseBranch_tag_None: {
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIf: {
            const batt_m_ast_IfStmt *ei = _batt_m_16.data.ElseIf;
            batt_m_strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("} else ") }, 2));
            batt_m_codegen_Emitter_emit_if_stmt(arena, self, b, (*(ei)), inner, true);
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIfLet: {
            const batt_m_ast_IfLetStmt *eil = _batt_m_16.data.ElseIfLet;
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("} else {") }, 2));
            batt_m_codegen_Emitter_emit_if_let_stmt(arena, self, b, (*(eil)), body_ind);
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseBlock: {
            const batt_m_ast_Block *eb = _batt_m_16.data.ElseBlock;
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
        batt_m_ast_Stmt _batt_m_17 = stmt;
        switch (_batt_m_17.tag) {
        case batt_m_ast_Stmt_tag_Let: {
            batt_m_ast_LetStmt s = _batt_m_17.data.Let;
            bool has_exp = false;
            batt_m_checker_Type target_t = batt_m_codegen_fn_void_t(arena);
            {
                batt_m_ast_OptTypeExpr _batt_m_18 = (s.typ);
                switch (_batt_m_18.tag) {
                case batt_m_ast_OptTypeExpr_tag_Some: {
                    batt_m_ast_TypeExpr te = _batt_m_18.data.Some;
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
            batt_m_ast_AssignStmt s = _batt_m_17.data.Assign;
            batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), ((s.pos).file), ((s.pos).line));
            {
                batt_m_ast_AssignTarget _batt_m_19 = (s.target);
                switch (_batt_m_19.tag) {
                case batt_m_ast_AssignTarget_tag_PtrField: {
                    batt_m_ast_PtrFieldTarget pf = _batt_m_19.data.PtrField;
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
                        batt_m_ast_OptExpr _batt_m_20 = (pf.index);
                        switch (_batt_m_20.tag) {
                        case batt_m_ast_OptExpr_tag_Some: {
                            const batt_m_ast_Expr *idx_e = _batt_m_20.data.Some;
                            batt_m_codegen_EmittedExpr idx_r = batt_m_codegen_Emitter_emit_expr(arena, self, idx_e);
                            batt_m_checker_Type elem_t = batt_m_codegen_fn_val_t(arena, (ft.type_id));
                            batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, (s.value), elem_t);
                            batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("mut_set"), BATT_TEXT("BATT_DEFINE_MUT_SLICE_SET"), (ft.type_id));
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
                    batt_m_ast_IndexTarget ix = _batt_m_19.data.Index;
                    int64_t vi = batt_m_codegen_Emitter_lookup_var(arena, self, (ix.name));
                    batt_m_checker_Type st = (_batt_mut_slice_get_m_codegen_ScopeVar((self->vars), vi, __FILE__, __LINE__).typ);
                    batt_m_checker_Type elem_t = batt_m_codegen_fn_val_t(arena, (st.type_id));
                    batt_m_codegen_EmittedExpr idx_r = batt_m_codegen_Emitter_emit_expr(arena, self, (ix.index));
                    batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, (s.value), elem_t);
                    batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("mut_set"), BATT_TEXT("BATT_DEFINE_MUT_SLICE_SET"), (st.type_id));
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
                    const batt_m_ast_Expr *de = _batt_m_19.data.Deref;
                    batt_m_codegen_EmittedExpr dr = batt_m_codegen_Emitter_emit_expr(arena, self, de);
                    batt_m_checker_Type target_t = batt_m_codegen_fn_val_t(arena, ((dr.typ).type_id));
                    batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, (s.value), target_t);
                    batt_text lhs = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*("), (dr.code), BATT_TEXT(")") }, 3);
                    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, lhs, BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 5));
                    batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, (s.pos), target_t, lhs, indent);
                    break;
                }
                case batt_m_ast_AssignTarget_tag_Var: {
                    batt_slice_text parts = _batt_m_19.data.Var;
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
            batt_m_ast_LetElseStmt s = _batt_m_17.data.LetElse;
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
                    if (!(batt_m_codegen_fn_stmts_end_with_return_or_continue(arena, ((arm.body)->stmts)))) {
                        batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("break;") }, 2));
                    }
                    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
                    ai = batt_add_i64(ai, INT64_C(1));
                }
            } else {
                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("default: {") }, 2));
                batt_m_codegen_Emitter_emit_block_stmts(arena, self, b, ((s.else_block)->stmts), arm_ind);
                if (!(batt_m_codegen_fn_stmts_end_with_return_or_continue(arena, ((s.else_block)->stmts)))) {
                    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("break;") }, 2));
                }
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
            batt_m_ast_IfStmt s = _batt_m_17.data.If;
            batt_m_codegen_Emitter_emit_if_stmt(arena, self, b, s, indent, false);
            break;
        }
        case batt_m_ast_Stmt_tag_IfLet: {
            batt_m_ast_IfLetStmt s = _batt_m_17.data.IfLet;
            batt_m_codegen_Emitter_emit_if_let_stmt(arena, self, b, s, indent);
            break;
        }
        case batt_m_ast_Stmt_tag_While: {
            batt_m_ast_WhileStmt s = _batt_m_17.data.While;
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
            batt_m_ast_ArenaStmt s = _batt_m_17.data.Arena;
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
            if (!(batt_m_codegen_fn_stmts_end_with_return_or_continue(arena, ((s.body)->stmts)))) {
                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("batt_arena_leave(arena, "), mark_name, BATT_TEXT(");") }, 4));
            }
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_ast_Stmt_tag_Break: {
            batt_m_diag_Pos pos = _batt_m_17.data.Break;
            batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), (pos.file), (pos.line));
            int64_t base_d = _batt_mut_slice_get_i64((self->loop_arena_depths), batt_sub_i64((self->loop_depth), INT64_C(1)), __FILE__, __LINE__);
            batt_m_codegen_Emitter_emit_unwind_arenas(arena, self, b, base_d, indent);
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("break;") }, 2));
            break;
        }
        case batt_m_ast_Stmt_tag_Continue: {
            batt_m_diag_Pos pos = _batt_m_17.data.Continue;
            batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), (pos.file), (pos.line));
            int64_t base_d = _batt_mut_slice_get_i64((self->loop_arena_depths), batt_sub_i64((self->loop_depth), INT64_C(1)), __FILE__, __LINE__);
            batt_m_codegen_Emitter_emit_unwind_arenas(arena, self, b, base_d, indent);
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("continue;") }, 2));
            break;
        }
        case batt_m_ast_Stmt_tag_Match: {
            batt_m_ast_MatchStmt s = _batt_m_17.data.Match;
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
                if (!(batt_m_codegen_fn_stmts_end_with_return_or_continue(arena, ((arm.body)->stmts)))) {
                    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ body_ind, BATT_TEXT("break;") }, 2));
                }
                batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
                ai = batt_add_i64(ai, INT64_C(1));
            }
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_ast_Stmt_tag_Call: {
            batt_m_ast_CallStmt s = _batt_m_17.data.Call;
            batt_m_codegen_EmittedExpr er = batt_m_codegen_Emitter_emit_expr(arena, self, (s.expr));
            batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), ((s.pos).file), ((s.pos).line));
            batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, (er.code), BATT_TEXT(";") }, 3));
            break;
        }
        case batt_m_ast_Stmt_tag_Return: {
            batt_m_ast_ReturnStmt s = _batt_m_17.data.Return;
            batt_m_checker_FuncInfo fi = _batt_slice_get_m_checker_FuncInfo(((self->prog).funcs), (self->cur_func_id), __FILE__, __LINE__);
            batt_m_codegen_fn_push_line_directive(arena, b, (self->emit_lines), ((s.pos).file), ((s.pos).line));
            {
                batt_m_ast_OptExpr _batt_m_21 = (s.value);
                switch (_batt_m_21.tag) {
                case batt_m_ast_OptExpr_tag_None: {
                    if (batt_m_codegen_fn_func_has_ensures(arena, (self->prog), fi)) {
                        batt_m_codegen_Emitter_emit_func_contracts(arena, self, b, fi, true, false, indent);
                    }
                    batt_m_codegen_Emitter_emit_unwind_arenas(arena, self, b, INT64_C(0), indent);
                    batt_m_strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("return;") }, 2));
                    break;
                }
                case batt_m_ast_OptExpr_tag_Some: {
                    const batt_m_ast_Expr *val_expr = _batt_m_21.data.Some;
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
