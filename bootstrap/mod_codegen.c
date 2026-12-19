#include "_batt_plat.h"
#include "mod_codegen.h"
#include "mod_batt_lang__ast.h"
#include "mod_batt_lang__checker.h"
#include "mod_batt_lang__loader.h"
#include "mod_util__diag.h"
#include "mod_util__strbuf.h"
#include "mod_util__list__T_i64.h"
#include "mod_util__list__T_text.h"
#include "mod_batt_lang__token.h"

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
    batt_m_batt_lang__checker_Type typ;
    int64_t scope_level;
};
struct batt_m_codegen_HelperEntry {
    batt_text key;
    batt_m_batt_lang__checker_Type typ;
};
struct batt_m_codegen_SliceOpEntry {
    batt_text op;
    batt_text macro_name;
    int64_t type_id;
};
struct batt_m_codegen_Emitter {
    batt_m_batt_lang__checker_CheckedProgram prog;
    batt_slice_m_batt_lang__loader_Module raw_mods;
    bool emit_lines;
    int64_t cur_mod_idx;
    batt_slice_m_codegen_UseMapEntry cur_uses;
    int64_t cur_func_id;
    batt_m_batt_lang__checker_Type cur_ret_type;
    bool in_refined_pred;
    batt_m_batt_lang__checker_Type refined_self_type;
    batt_mut_slice_m_codegen_ScopeVar vars;
    int64_t var_cnt;
    int64_t scope_level;
    batt_slice_m_codegen_RenameEntry renames;
    int64_t match_seq;
    int64_t arena_seq;
    batt_m_util__list__T_text_List *arena_marks;
    batt_m_util__list__T_i64_List *loop_arena_depths;
    batt_mut_slice_m_codegen_HelperEntry new_helpers;
    int64_t new_helper_cnt;
    batt_mut_slice_m_codegen_HelperEntry keep_helpers;
    int64_t keep_helper_cnt;
    batt_mut_slice_m_codegen_HelperEntry inspect_helpers;
    int64_t inspect_helper_cnt;
    batt_mut_slice_m_codegen_SliceOpEntry slice_op_helpers;
    int64_t slice_op_cnt;
    batt_m_util__list__T_i64_List *embed_helpers;
    bool in_anon_fn;
    int64_t anon_fn_seq;
    batt_m_util__strbuf_StrBuf *anon_fns;
    batt_m_util__list__T_i64_List *fnval_thunks;
    batt_text cur_indent;
};
struct batt_m_codegen_FormattedParams {
    batt_text params_str;
    batt_slice_text unused_names;
};
struct batt_m_codegen_EmittedExpr {
    batt_text code;
    batt_m_batt_lang__checker_Type typ;
};

static batt_m_batt_lang__checker_Type batt_m_codegen_fn_void_t(batt_arena *arena);
static batt_m_batt_lang__checker_Type batt_m_codegen_fn_val_t(batt_arena *arena, int64_t tid);
static int64_t batt_m_codegen_fn_underlying_tid(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, int64_t tid);
static bool batt_m_codegen_fn_is_refined_type(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t);
static bool batt_m_codegen_fn_has_any_payload(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt);
static int64_t batt_m_codegen_fn_find_field_idx(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, batt_text name);
static int64_t batt_m_codegen_fn_find_variant_idx(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, batt_text name);
static int64_t batt_m_codegen_fn_find_op_idx(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, batt_text name);
static void batt_m_codegen_Emitter_push_scope(batt_arena *arena, batt_m_codegen_Emitter *self);
static void batt_m_codegen_Emitter_pop_scope(batt_arena *arena, batt_m_codegen_Emitter *self);
static void batt_m_codegen_Emitter_add_var(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text name, batt_m_batt_lang__checker_Type typ);
static int64_t batt_m_codegen_Emitter_lookup_var(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text name);
static batt_text batt_m_codegen_Emitter_lookup_rename(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text name);
static void batt_m_codegen_Emitter_set_uses(batt_arena *arena, batt_m_codegen_Emitter *self, batt_slice_m_batt_lang__ast_UseDecl uses);
static int64_t batt_m_codegen_Emitter_find_use_mod(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text alias);
static int64_t batt_m_codegen_Emitter_find_type_in_ids(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_slice_i64 ids, batt_text name);
static int64_t batt_m_codegen_Emitter_find_effect_idx(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text alias);
static int64_t batt_m_codegen_Emitter_lookup_type_id(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text mod_alias, batt_text name);
static int64_t batt_m_codegen_Emitter_find_func_in_ids(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_slice_i64 ids, batt_text name);
static int64_t batt_m_codegen_Emitter_lookup_type_in_canon(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text canon_mod, batt_text name);
static batt_m_batt_lang__checker_Type batt_m_codegen_Emitter_resolve_type_expr(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_TypeExpr te);
static batt_text batt_m_codegen_fn_type_helper_key(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t);
static bool batt_m_codegen_Emitter_is_platform_type_id(batt_arena *arena, const batt_m_codegen_Emitter *self, int64_t tid);
static void batt_m_codegen_Emitter_use_slice_op(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text op, batt_text macro_name, int64_t tid);
static batt_text batt_m_codegen_Emitter_register_embed_helper(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t asset_idx);
static void batt_m_codegen_Emitter_emit_embed_helpers(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b);
static void batt_m_codegen_Emitter_emit_slice_op_helpers(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b);
static batt_text batt_m_codegen_Emitter_register_new_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t);
static bool batt_m_codegen_Emitter_is_external_opaque_ptr(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t);
static void batt_m_codegen_Emitter_ensure_keep_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t);
static batt_text batt_m_codegen_Emitter_register_keep_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t);
static void batt_m_codegen_Emitter_emit_new_keep_helpers(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b);
static void batt_m_codegen_Emitter_ensure_inspect_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t);
static batt_text batt_m_codegen_Emitter_register_inspect_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t);
static void batt_m_codegen_Emitter_emit_inspect_helpers(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b);
static void batt_m_codegen_fn_emit_named_type_group(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__checker_NamedType types, batt_slice_i64 ids);
static batt_m_codegen_FormattedParams batt_m_codegen_fn_format_resolved_params(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__ast_Signature ast_sig, batt_m_batt_lang__checker_ResolvedSig sig, batt_text leading, bool omit_unused);
static batt_text batt_m_codegen_fn_format_arg_names(batt_arena *arena, batt_m_batt_lang__ast_Signature ast_sig, batt_text leading);
static batt_text batt_m_codegen_fn_func_leading_param_used(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_FuncInfo fi, bool use_arena, bool use_self);
static batt_text batt_m_codegen_fn_func_leading_param(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_FuncInfo fi);
static batt_text batt_m_codegen_fn_func_leading_args(batt_arena *arena, batt_m_batt_lang__checker_FuncInfo fi);
static bool batt_m_codegen_fn_has_contract_kind(batt_arena *arena, batt_slice_m_batt_lang__ast_ContractClause contracts, bool want_ensures);
static bool batt_m_codegen_fn_has_refined_param(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_ResolvedSig sig);
static bool batt_m_codegen_fn_func_has_requires(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_FuncInfo fi);
static bool batt_m_codegen_fn_func_has_ensures(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_FuncInfo fi);
static bool batt_m_codegen_fn_func_needs_wrapper(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_FuncInfo fi);
static bool batt_m_codegen_fn_op_needs_wrapper(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_OpInfo op);
static bool batt_m_codegen_fn_struct_has_refined_field(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_NamedType nt);
static void batt_m_codegen_Emitter_emit_refined_pred(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt);
static void batt_m_codegen_Emitter_emit_struct_ctor(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt);
static void batt_m_codegen_Emitter_emit_param_refinements(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__ast_Signature ast_sig, batt_m_batt_lang__checker_ResolvedSig sig, bool at_call_site, batt_text indent);
static batt_slice_m_codegen_RenameEntry batt_m_codegen_fn_build_renames(batt_arena *arena, batt_m_batt_lang__ast_Signature from_sig, batt_m_batt_lang__ast_Signature to_sig);
static void batt_m_codegen_Emitter_emit_contract_list(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__ast_ContractClause contracts, bool want_ensures, bool at_call_site, batt_text label, batt_text indent);
static void batt_m_codegen_Emitter_emit_func_contracts(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_FuncInfo fi, bool want_ensures, bool at_call_site, batt_text indent);
static void batt_m_codegen_Emitter_setup_param_scope(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_Signature ast_sig, batt_m_batt_lang__checker_ResolvedSig sig);
static void batt_m_codegen_Emitter_set_func_context(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncInfo fi);
static batt_text batt_m_codegen_Emitter_adapt_slice_ro(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text code, batt_m_batt_lang__checker_Type actual, batt_m_batt_lang__checker_Type target);
static batt_text batt_m_codegen_Emitter_emit_expr_as(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr, batt_m_batt_lang__checker_Type target);
static bool batt_m_codegen_fn_has_inner_newline(batt_arena *arena, batt_text s);
static bool batt_m_codegen_fn_contains_newline(batt_arena *arena, batt_text s);
static batt_text batt_m_codegen_fn_emit_c_text_lit(batt_arena *arena, batt_text s, batt_text base_indent);
static bool batt_m_codegen_fn_is_c_lvalue_expr(batt_arena *arena, const batt_m_batt_lang__ast_Expr *e);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_expr(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_expr_expected(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr, bool has_exp, batt_m_batt_lang__checker_Type exp_t);
static bool batt_m_codegen_fn_c_sig_equal(batt_arena *arena, batt_m_batt_lang__checker_ResolvedSig a, batt_m_batt_lang__checker_ResolvedSig b);
static int64_t batt_m_codegen_Emitter_find_fn_type_id(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ResolvedSig sig);
static batt_m_batt_lang__checker_ResolvedSig batt_m_codegen_Emitter_resolve_sig_types(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_Signature ast_sig);
static batt_text batt_m_codegen_Emitter_emit_fnval_ref(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t fid);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_anon_fn(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_AnonFnExpr af);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_binary_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_BinaryExpr e);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_enum_sel(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t tid, batt_text item_name);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_selector_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_SelectorExpr e);
static void batt_m_codegen_Emitter_emit_call_args_list(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__ast_CallExpr call, batt_m_batt_lang__checker_ResolvedSig sig, bool has_leading);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_func_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, int64_t fid);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_variant_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, int64_t tid, batt_text vname);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_fn_value_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, batt_text callee_code, batt_m_batt_lang__checker_Type callee_t);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_call_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call);
static batt_text batt_m_codegen_fn_c_builtin_type_name(batt_arena *arena, batt_text name);
static batt_text batt_m_codegen_fn_c_eff_type_name(batt_arena *arena, batt_text pkg_name, batt_text name);
static batt_text batt_m_codegen_fn_c_eff_slice_key(batt_arena *arena, batt_text pkg_name, batt_text name);
static batt_text batt_m_codegen_fn_c_eff_ast_type(batt_arena *arena, batt_text pkg_name, batt_m_batt_lang__ast_TypeExpr te);
static batt_text batt_m_codegen_fn_c_eff_ast_return_type(batt_arena *arena, batt_text pkg_name, batt_m_batt_lang__ast_OptTypeExpr rt);
static batt_text batt_m_codegen_fn_find_eff_pkg_by_alias(batt_arena *arena, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_text alias);
static batt_text batt_m_codegen_fn_c_plat_ast_type(batt_arena *arena, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_m_batt_lang__ast_TypeExpr te);
static batt_text batt_m_codegen_fn_c_plat_ast_return_type(batt_arena *arena, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_m_batt_lang__ast_OptTypeExpr rt);
static batt_text batt_m_codegen_fn_c_resolved_type(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t);
static batt_text batt_m_codegen_fn_c_resolved_return_type(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_ResolvedSig sig);
static batt_text batt_m_codegen_fn_fmt_param_decl(batt_arena *arena, batt_text ctype, batt_text name);
static void batt_m_codegen_fn_push_param_decl(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_text ctype, batt_text name);
static batt_text batt_m_codegen_fn_format_eff_ast_params(batt_arena *arena, batt_text pkg_name, batt_m_batt_lang__ast_Signature sig, batt_text leading);
static batt_text batt_m_codegen_fn_format_plat_ast_params(batt_arena *arena, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_m_batt_lang__ast_Signature sig, batt_text leading);
static void batt_m_codegen_fn_emit_eff_struct(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_text pkg_name, batt_m_batt_lang__ast_StructDecl d);
static void batt_m_codegen_fn_emit_eff_enum(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_text pkg_name, batt_m_batt_lang__ast_EnumDecl d);
static void batt_m_codegen_fn_push_line_directive(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, bool emit_lines, batt_text file, int64_t line);
static void batt_m_codegen_fn_push_synthetic_line(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, bool emit_lines, batt_text tag);
static void batt_m_codegen_fn_emit_runtime_header(batt_arena *arena, batt_m_util__strbuf_StrBuf *b);
static batt_slice_m_batt_lang__loader_Module batt_m_codegen_fn_extract_raw_mods(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog);
static batt_m_codegen_Emitter * batt_m_codegen_fn_new_emitter(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, bool emit_lines);
static bool batt_m_codegen_fn_is_c_ident_char(batt_arena *arena, uint8_t ch);
static bool batt_m_codegen_fn_uses_c_ident(batt_arena *arena, batt_text code, batt_text ident);
static void batt_m_codegen_Emitter_emit_func_wrapper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, int64_t fi_idx);
static batt_text batt_m_codegen_fn_strip_contract_lines(batt_arena *arena, batt_text code);
static void batt_m_codegen_Emitter_emit_func_def(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, int64_t fi_idx, bool is_extern);
static bool batt_m_codegen_fn_contains_i64(batt_arena *arena, batt_slice_i64 ids, int64_t target);
static batt_slice_i64 batt_m_codegen_fn_private_type_ids(batt_arena *arena, batt_slice_i64 all_ids, batt_slice_i64 pub_ids);
static void batt_m_codegen_fn_emit_include_if_new(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_text uname, batt_mut_slice_text emitted, int64_t *emitted_cnt);
static void batt_m_codegen_fn_emit_bind_includes(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__loader_TypeParamBind binds, batt_mut_slice_text emitted, int64_t *emitted_cnt);
static void batt_m_codegen_fn_emit_use_includes(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__loader_Module raw_mods, batt_text owner_pkg, batt_slice_m_batt_lang__loader_TypeParamBind owner_binds, batt_slice_m_batt_lang__ast_UseDecl uses, batt_mut_slice_text emitted, int64_t *emitted_cnt);
static void batt_m_codegen_Emitter_emit_refinement_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_Type t, batt_text expr_code, batt_text indent);
static void batt_m_codegen_Emitter_emit_unwind_arenas(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, int64_t down_to, batt_text indent);
static void batt_m_codegen_Emitter_emit_block_stmts(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__ast_Stmt stmts, batt_text indent);
static bool batt_m_codegen_fn_stmts_end_with_return_or_continue(batt_arena *arena, batt_slice_m_batt_lang__ast_Stmt stmts);
static batt_text batt_m_codegen_fn_strip_outer_parens(batt_arena *arena, batt_text s);
static void batt_m_codegen_Emitter_emit_if_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__ast_IfStmt s, batt_text indent, bool is_else_if);
static void batt_m_codegen_Emitter_emit_if_let_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__ast_IfLetStmt s, batt_text indent);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_lvalue_expr(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *e);
static bool batt_m_codegen_fn_else_branch_contains_loop_break(batt_arena *arena, batt_m_batt_lang__ast_ElseBranch eb);
static bool batt_m_codegen_fn_arms_contain_loop_break(batt_arena *arena, batt_slice_m_batt_lang__ast_MatchArm arms);
static bool batt_m_codegen_fn_stmts_contain_loop_break(batt_arena *arena, batt_slice_m_batt_lang__ast_Stmt stmts);
static int64_t batt_m_codegen_fn_find_enum_val_idx(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, batt_text name);
static void batt_m_codegen_Emitter_emit_return_val(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__diag_Pos pos, batt_text val_code, batt_text indent);
static void batt_m_codegen_Emitter_emit_propagate_variant(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__diag_Pos pos, batt_text mvar, int64_t enum_tid, batt_m_batt_lang__checker_NamedType et, int64_t ret_enum_tid, batt_m_batt_lang__checker_NamedType ret_et, int64_t idx, batt_text indent);
static void batt_m_codegen_Emitter_emit_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__ast_Stmt stmt, batt_text indent);

#ifndef _BATT_OP_get_m_batt_lang__checker_NamedType
#define _BATT_OP_get_m_batt_lang__checker_NamedType
BATT_DEFINE_SLICE_GET(m_batt_lang__checker_NamedType, batt_m_batt_lang__checker_NamedType)
#endif
#ifndef _BATT_OP_get_m_batt_lang__checker_ModuleInfo
#define _BATT_OP_get_m_batt_lang__checker_ModuleInfo
BATT_DEFINE_SLICE_GET(m_batt_lang__checker_ModuleInfo, batt_m_batt_lang__checker_ModuleInfo)
#endif
#ifndef _BATT_OP_get_m_batt_lang__checker_FuncInfo
#define _BATT_OP_get_m_batt_lang__checker_FuncInfo
BATT_DEFINE_SLICE_GET(m_batt_lang__checker_FuncInfo, batt_m_batt_lang__checker_FuncInfo)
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
#ifndef _BATT_OP_new_fill_m_codegen_UseMapEntry
#define _BATT_OP_new_fill_m_codegen_UseMapEntry
BATT_DEFINE_NEW_SLICE_FILL(m_codegen_UseMapEntry, batt_m_codegen_UseMapEntry)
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
#ifndef _BATT_OP_get_m_batt_lang__checker_EffectInfo
#define _BATT_OP_get_m_batt_lang__checker_EffectInfo
BATT_DEFINE_SLICE_GET(m_batt_lang__checker_EffectInfo, batt_m_batt_lang__checker_EffectInfo)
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
#ifndef _BATT_OP_get_m_batt_lang__loader_EmbedAsset
#define _BATT_OP_get_m_batt_lang__loader_EmbedAsset
BATT_DEFINE_SLICE_GET(m_batt_lang__loader_EmbedAsset, batt_m_batt_lang__loader_EmbedAsset)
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
#ifndef _BATT_OP_get_m_batt_lang__checker_Type
#define _BATT_OP_get_m_batt_lang__checker_Type
BATT_DEFINE_SLICE_GET(m_batt_lang__checker_Type, batt_m_batt_lang__checker_Type)
#endif
#ifndef _BATT_OP_get_m_batt_lang__checker_EntryInfo
#define _BATT_OP_get_m_batt_lang__checker_EntryInfo
BATT_DEFINE_SLICE_GET(m_batt_lang__checker_EntryInfo, batt_m_batt_lang__checker_EntryInfo)
#endif
#ifndef _BATT_OP_new_fill_m_codegen_RenameEntry
#define _BATT_OP_new_fill_m_codegen_RenameEntry
BATT_DEFINE_NEW_SLICE_FILL(m_codegen_RenameEntry, batt_m_codegen_RenameEntry)
#endif
#ifndef _BATT_OP_get_m_batt_lang__ast_Param
#define _BATT_OP_get_m_batt_lang__ast_Param
BATT_DEFINE_SLICE_GET(m_batt_lang__ast_Param, batt_m_batt_lang__ast_Param)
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
#ifndef _BATT_OP_get_m_batt_lang__ast_Expr
#define _BATT_OP_get_m_batt_lang__ast_Expr
BATT_DEFINE_SLICE_GET(m_batt_lang__ast_Expr, batt_m_batt_lang__ast_Expr)
#endif
#ifndef _BATT_OP_get_m_batt_lang__checker_OpInfo
#define _BATT_OP_get_m_batt_lang__checker_OpInfo
BATT_DEFINE_SLICE_GET(m_batt_lang__checker_OpInfo, batt_m_batt_lang__checker_OpInfo)
#endif
#ifndef _BATT_OP_get_m_batt_lang__checker_FieldInfo
#define _BATT_OP_get_m_batt_lang__checker_FieldInfo
BATT_DEFINE_SLICE_GET(m_batt_lang__checker_FieldInfo, batt_m_batt_lang__checker_FieldInfo)
#endif
#ifndef _BATT_OP_new_fill_m_batt_lang__checker_Type
#define _BATT_OP_new_fill_m_batt_lang__checker_Type
BATT_DEFINE_NEW_SLICE_FILL(m_batt_lang__checker_Type, batt_m_batt_lang__checker_Type)
#endif
#ifndef _BATT_OP_mut_set_m_batt_lang__checker_Type
#define _BATT_OP_mut_set_m_batt_lang__checker_Type
BATT_DEFINE_MUT_SLICE_SET(m_batt_lang__checker_Type, batt_m_batt_lang__checker_Type)
#endif
#ifndef _BATT_OP_mut_sub_m_batt_lang__checker_Type
#define _BATT_OP_mut_sub_m_batt_lang__checker_Type
BATT_DEFINE_MUT_SLICE_SUB(m_batt_lang__checker_Type, batt_m_batt_lang__checker_Type)
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__checker_Type
#define _BATT_OP_as_ro_m_batt_lang__checker_Type
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__checker_Type, batt_m_batt_lang__checker_Type)
#endif
#ifndef _BATT_OP_get_m_batt_lang__checker_VariantInfo
#define _BATT_OP_get_m_batt_lang__checker_VariantInfo
BATT_DEFINE_SLICE_GET(m_batt_lang__checker_VariantInfo, batt_m_batt_lang__checker_VariantInfo)
#endif
#ifndef _BATT_OP_get_m_batt_lang__ast_CallArg
#define _BATT_OP_get_m_batt_lang__ast_CallArg
BATT_DEFINE_SLICE_GET(m_batt_lang__ast_CallArg, batt_m_batt_lang__ast_CallArg)
#endif
#ifndef _BATT_OP_new_fill_m_batt_lang__loader_Module
#define _BATT_OP_new_fill_m_batt_lang__loader_Module
BATT_DEFINE_NEW_SLICE_FILL(m_batt_lang__loader_Module, batt_m_batt_lang__loader_Module)
#endif
#ifndef _BATT_OP_mut_set_m_batt_lang__loader_Module
#define _BATT_OP_mut_set_m_batt_lang__loader_Module
BATT_DEFINE_MUT_SLICE_SET(m_batt_lang__loader_Module, batt_m_batt_lang__loader_Module)
#endif
#ifndef _BATT_OP_mut_sub_m_batt_lang__loader_Module
#define _BATT_OP_mut_sub_m_batt_lang__loader_Module
BATT_DEFINE_MUT_SLICE_SUB(m_batt_lang__loader_Module, batt_m_batt_lang__loader_Module)
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__loader_Module
#define _BATT_OP_as_ro_m_batt_lang__loader_Module
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__loader_Module, batt_m_batt_lang__loader_Module)
#endif
#ifndef _BATT_OP_get_m_batt_lang__ast_Stmt
#define _BATT_OP_get_m_batt_lang__ast_Stmt
BATT_DEFINE_SLICE_GET(m_batt_lang__ast_Stmt, batt_m_batt_lang__ast_Stmt)
#endif
#ifndef _BATT_OP_get_m_batt_lang__checker_EnumValueInfo
#define _BATT_OP_get_m_batt_lang__checker_EnumValueInfo
BATT_DEFINE_SLICE_GET(m_batt_lang__checker_EnumValueInfo, batt_m_batt_lang__checker_EnumValueInfo)
#endif
#ifndef _BATT_OP_get_m_batt_lang__ast_MatchPattern
#define _BATT_OP_get_m_batt_lang__ast_MatchPattern
BATT_DEFINE_SLICE_GET(m_batt_lang__ast_MatchPattern, batt_m_batt_lang__ast_MatchPattern)
#endif
#ifndef _BATT_OP_get_m_batt_lang__ast_MatchArm
#define _BATT_OP_get_m_batt_lang__ast_MatchArm
BATT_DEFINE_SLICE_GET(m_batt_lang__ast_MatchArm, batt_m_batt_lang__ast_MatchArm)
#endif

static const uint8_t _batt_embed_0[] = {
#embed "embeds/e0_runtime.h"
};

static inline int64_t *_batt_new_i64(batt_arena *arena, int64_t val) {
    int64_t *p = BATT_ARENA_NEW(arena, int64_t);
    *p = val;
    return p;
}

static inline batt_m_batt_lang__ast_Expr *_batt_new_m_batt_lang__ast_Expr(batt_arena *arena, batt_m_batt_lang__ast_Expr val) {
    batt_m_batt_lang__ast_Expr *p = BATT_ARENA_NEW(arena, batt_m_batt_lang__ast_Expr);
    *p = val;
    return p;
}

static inline batt_m_util__list__T_text_List *_batt_new_m_util__list__T_text_List(batt_arena *arena, batt_m_util__list__T_text_List val) {
    batt_m_util__list__T_text_List *p = BATT_ARENA_NEW(arena, batt_m_util__list__T_text_List);
    *p = val;
    return p;
}

static inline batt_m_util__list__T_i64_List *_batt_new_m_util__list__T_i64_List(batt_arena *arena, batt_m_util__list__T_i64_List val) {
    batt_m_util__list__T_i64_List *p = BATT_ARENA_NEW(arena, batt_m_util__list__T_i64_List);
    *p = val;
    return p;
}

static inline batt_m_codegen_Emitter *_batt_new_m_codegen_Emitter(batt_arena *arena, batt_m_codegen_Emitter val) {
    batt_m_codegen_Emitter *p = BATT_ARENA_NEW(arena, batt_m_codegen_Emitter);
    *p = val;
    return p;
}

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_codegen_fn_underlying_tid(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, int64_t tid, const char *, int) {
    return batt_m_codegen_fn_underlying_tid(arena, types, tid);
}
#else
static inline int64_t _batt_call_fn_batt_m_codegen_fn_underlying_tid(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, int64_t tid, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((tid >= batt_neg_i64(INT64_C(1))) && (tid < (int64_t)types.len)), "requires failed: underlying_tid", _batt_file, _batt_line);
    return batt_m_codegen_fn_underlying_tid(arena, types, tid);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_codegen_Emitter_push_scope(batt_arena *arena, batt_m_codegen_Emitter *self, const char *, int) {
    batt_m_codegen_Emitter_push_scope(arena, self);
}
#else
static inline void _batt_call_fn_batt_m_codegen_Emitter_push_scope(batt_arena *arena, batt_m_codegen_Emitter *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((self->scope_level >= INT64_C(0)), "requires failed: push_scope", _batt_file, _batt_line);
    batt_m_codegen_Emitter_push_scope(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_codegen_Emitter_pop_scope(batt_arena *arena, batt_m_codegen_Emitter *self, const char *, int) {
    batt_m_codegen_Emitter_pop_scope(arena, self);
}
#else
static inline void _batt_call_fn_batt_m_codegen_Emitter_pop_scope(batt_arena *arena, batt_m_codegen_Emitter *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((self->scope_level > INT64_C(0)), "requires failed: pop_scope", _batt_file, _batt_line);
    batt_m_codegen_Emitter_pop_scope(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_codegen_Emitter_add_var(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text name, batt_m_batt_lang__checker_Type typ, const char *, int) {
    batt_m_codegen_Emitter_add_var(arena, self, name, typ);
}
#else
static inline void _batt_call_fn_batt_m_codegen_Emitter_add_var(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text name, batt_m_batt_lang__checker_Type typ, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)self->vars.len > INT64_C(0)), "requires failed: add_var", _batt_file, _batt_line);
    batt_m_codegen_Emitter_add_var(arena, self, name, typ);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_text _batt_call_fn_batt_m_codegen_Emitter_emit_fnval_ref(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t fid, const char *, int) {
    return batt_m_codegen_Emitter_emit_fnval_ref(arena, self, fid);
}
#else
static inline batt_text _batt_call_fn_batt_m_codegen_Emitter_emit_fnval_ref(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t fid, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((fid >= INT64_C(0)) && (fid < (int64_t)self->prog.funcs.len)), "requires failed: emit_fnval_ref", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_fnval_ref(arena, self, fid);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_codegen_EmittedExpr _batt_call_fn_batt_m_codegen_Emitter_emit_enum_sel(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t tid, batt_text item_name, const char *, int) {
    return batt_m_codegen_Emitter_emit_enum_sel(arena, self, tid, item_name);
}
#else
static inline batt_m_codegen_EmittedExpr _batt_call_fn_batt_m_codegen_Emitter_emit_enum_sel(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t tid, batt_text item_name, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((tid >= INT64_C(0)) && (tid < (int64_t)self->prog.types.len)), "requires failed: emit_enum_sel", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_enum_sel(arena, self, tid, item_name);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_codegen_EmittedExpr _batt_call_fn_batt_m_codegen_Emitter_emit_func_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, int64_t fid, const char *, int) {
    return batt_m_codegen_Emitter_emit_func_call(arena, self, call, fid);
}
#else
static inline batt_m_codegen_EmittedExpr _batt_call_fn_batt_m_codegen_Emitter_emit_func_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, int64_t fid, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((fid >= INT64_C(0)) && (fid < (int64_t)self->prog.funcs.len)), "requires failed: emit_func_call", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_func_call(arena, self, call, fid);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_codegen_EmittedExpr _batt_call_fn_batt_m_codegen_Emitter_emit_variant_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, int64_t tid, batt_text vname, const char *, int) {
    return batt_m_codegen_Emitter_emit_variant_call(arena, self, call, tid, vname);
}
#else
static inline batt_m_codegen_EmittedExpr _batt_call_fn_batt_m_codegen_Emitter_emit_variant_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, int64_t tid, batt_text vname, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((tid >= INT64_C(0)) && (tid < (int64_t)self->prog.types.len)), "requires failed: emit_variant_call", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_variant_call(arena, self, call, tid, vname);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_codegen_Emitter_emit_unwind_arenas(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, int64_t down_to, batt_text indent, const char *, int) {
    batt_m_codegen_Emitter_emit_unwind_arenas(arena, self, b, down_to, indent);
}
#else
static inline void _batt_call_fn_batt_m_codegen_Emitter_emit_unwind_arenas(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, int64_t down_to, batt_text indent, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((down_to >= INT64_C(0)) && (down_to <= batt_m_util__list__T_text_List_len(arena, self->arena_marks))), "requires failed: emit_unwind_arenas", _batt_file, _batt_line);
    batt_m_codegen_Emitter_emit_unwind_arenas(arena, self, b, down_to, indent);
}
#endif

batt_text batt_m_codegen_emit_runtime_only_header(batt_arena *arena, bool emit_lines) {
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__);
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt runtime>"));
    batt_m_codegen_fn_emit_runtime_header(arena, b);
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

batt_text batt_m_codegen_emit_effect_header(batt_arena *arena, batt_m_batt_lang__loader_LoadedEffect eff, bool emit_lines) {
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(4096), __FILE__, __LINE__);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(
        "#pragma once\n"
        "#include \"_batt_runtime.h\"\n"
    ));
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("<batt effect "), eff.pkg_name, BATT_TEXT(">") }, 3));
    batt_text pkg = eff.pkg_name;
    {
        batt_slice_m_batt_lang__ast_EffectItem _batt_it_0 = eff.file.decls;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0.len; _batt_i_0++) {
            batt_m_batt_lang__ast_EffectItem decl = _batt_it_0.ptr[_batt_i_0];
            {
                batt_m_batt_lang__ast_EffectItem _batt_m_1 = decl;
                switch (_batt_m_1.tag) {
                case batt_m_batt_lang__ast_EffectItem_tag_Effect: {
                    batt_m_batt_lang__ast_EffectDecl d = _batt_m_1.data.Effect;
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("typedef struct batt_"), pkg, BATT_TEXT("_"), d.name, BATT_TEXT(" batt_"), pkg, BATT_TEXT("_"), d.name, BATT_TEXT(";") }, 9));
                    break;
                }
                case batt_m_batt_lang__ast_EffectItem_tag_RefinedType: {
                    batt_m_batt_lang__ast_RefinedTypeDecl d = _batt_m_1.data.RefinedType;
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("typedef "),
                        batt_m_codegen_fn_c_eff_type_name(arena, pkg, d.base_name),
                        BATT_TEXT(" batt_"),
                        pkg,
                        BATT_TEXT("_"),
                        d.name,
                        BATT_TEXT(
                            ";\n"
                            "BATT_DEFINE_SLICE(e_"
                        ),
                        pkg,
                        BATT_TEXT("_"),
                        d.name,
                        BATT_TEXT(", batt_"),
                        pkg,
                        BATT_TEXT("_"),
                        d.name,
                        BATT_TEXT(")"),
                    }, 15));
                    break;
                }
                case batt_m_batt_lang__ast_EffectItem_tag_FnShape: {
                    batt_m_batt_lang__ast_FnShapeDecl d = _batt_m_1.data.FnShape;
                    batt_m_util__strbuf_StrBuf *pb = batt_m_util__strbuf_make(arena);
                    batt_m_util__strbuf_StrBuf_push_text(arena, pb, BATT_TEXT("batt_arena *"));
                    {
                        batt_slice_m_batt_lang__ast_Param _batt_it_2 = d.sig.effect_params;
                        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2.len; _batt_i_2++) {
                            batt_m_batt_lang__ast_Param p = _batt_it_2.ptr[_batt_i_2];
                            batt_m_util__strbuf_StrBuf_push_text(arena, pb, BATT_TEXT(", "));
                            batt_m_util__strbuf_StrBuf_push_text(arena, pb, batt_m_codegen_fn_c_eff_ast_type(arena, pkg, p.typ));
                        }
                    }
                    {
                        batt_slice_m_batt_lang__ast_Param _batt_it_3 = d.sig.pure_params;
                        for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3.len; _batt_i_3++) {
                            batt_m_batt_lang__ast_Param p = _batt_it_3.ptr[_batt_i_3];
                            batt_m_util__strbuf_StrBuf_push_text(arena, pb, BATT_TEXT(", "));
                            batt_m_util__strbuf_StrBuf_push_text(arena, pb, batt_m_codegen_fn_c_eff_ast_type(arena, pkg, p.typ));
                        }
                    }
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("typedef "),
                        batt_m_codegen_fn_c_eff_ast_return_type(arena, pkg, d.sig.return_type),
                        BATT_TEXT(" (*batt_"),
                        pkg,
                        BATT_TEXT("_"),
                        d.name,
                        BATT_TEXT(")("),
                        batt_m_util__strbuf_StrBuf_to_text(arena, pb),
                        BATT_TEXT(
                            ");\n"
                            "BATT_DEFINE_SLICE(e_"
                        ),
                        pkg,
                        BATT_TEXT("_"),
                        d.name,
                        BATT_TEXT(", batt_"),
                        pkg,
                        BATT_TEXT("_"),
                        d.name,
                        BATT_TEXT(")"),
                    }, 17));
                    break;
                }
                case batt_m_batt_lang__ast_EffectItem_tag_Struct: {
                    batt_m_batt_lang__ast_StructDecl d = _batt_m_1.data.Struct;
                    batt_m_codegen_fn_emit_eff_struct(arena, b, pkg, d);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("BATT_DEFINE_SLICE(e_"), pkg, BATT_TEXT("_"), d.name, BATT_TEXT(", batt_"), pkg, BATT_TEXT("_"), d.name, BATT_TEXT(")") }, 9));
                    break;
                }
                case batt_m_batt_lang__ast_EffectItem_tag_Enum: {
                    batt_m_batt_lang__ast_EnumDecl d = _batt_m_1.data.Enum;
                    batt_m_codegen_fn_emit_eff_enum(arena, b, pkg, d);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("BATT_DEFINE_SLICE(e_"), pkg, BATT_TEXT("_"), d.name, BATT_TEXT(", batt_"), pkg, BATT_TEXT("_"), d.name, BATT_TEXT(")") }, 9));
                    break;
                }
                case batt_m_batt_lang__ast_EffectItem_tag_Operation: {
                    batt_m_batt_lang__ast_OperationDecl d = _batt_m_1.data.Operation;
                    batt_text recv = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, const batt_"), pkg, BATT_TEXT("_"), d.type_name, BATT_TEXT(" *self") }, 5);
                    if (d.mutate) {
                        recv = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, batt_"), pkg, BATT_TEXT("_"), d.type_name, BATT_TEXT(" *self") }, 5);
                    }
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ batt_m_codegen_fn_c_eff_ast_return_type(arena, pkg, d.sig.return_type), BATT_TEXT(" batt_"), pkg, BATT_TEXT("_"), d.type_name, BATT_TEXT("_"), d.name, BATT_TEXT("("), batt_m_codegen_fn_format_eff_ast_params(arena, pkg, d.sig, recv), BATT_TEXT(");") }, 10));
                    break;
                }
                case batt_m_batt_lang__ast_EffectItem_tag_ExternC: {
                    batt_m_batt_lang__ast_ExternCDecl d = _batt_m_1.data.ExternC;
                    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_m_util__strbuf_text_trim(arena, d.code));
                    break;
                }
                }
            }
        }
    }
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

batt_text batt_m_codegen_emit_header(batt_arena *arena, batt_m_batt_lang__ast_PlatformFile pf, batt_slice_m_batt_lang__loader_LoadedEffect effects, bool emit_lines) {
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(4096), __FILE__, __LINE__);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(
        "#pragma once\n"
        "#include \"_batt_runtime.h\""
    ));
    {
        batt_slice_m_batt_lang__loader_LoadedEffect _batt_it_4 = effects;
        for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4.len; _batt_i_4++) {
            batt_m_batt_lang__loader_LoadedEffect eff = _batt_it_4.ptr[_batt_i_4];
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#include \"eff_"), eff.pkg_name, BATT_TEXT(".h\"") }, 3));
        }
    }
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt platform>"));
    {
        batt_slice_m_batt_lang__ast_EntryDecl _batt_it_5 = pf.entries;
        for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5.len; _batt_i_5++) {
            batt_m_batt_lang__ast_EntryDecl d = _batt_it_5.ptr[_batt_i_5];
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ batt_m_codegen_fn_c_plat_ast_return_type(arena, effects, d.sig.return_type), BATT_TEXT(" batt_"), d.name, BATT_TEXT("("), batt_m_codegen_fn_format_plat_ast_params(arena, effects, d.sig, BATT_TEXT("batt_arena *arena")), BATT_TEXT(");") }, 6));
        }
    }
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

batt_text batt_m_codegen_emit_platform_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text header_name, bool emit_lines) {
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(8192), __FILE__, __LINE__);
    batt_m_codegen_Emitter *em = batt_m_codegen_fn_new_emitter(arena, prog, emit_lines);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#pragma once"));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("#include "));
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)34);
    batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, header_name);
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)34);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(""));
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt generated>"));
    {
        batt_slice_i64 _batt_it_6 = prog.platform_type_ids;
        for (size_t _batt_i_6 = 0; _batt_i_6 < _batt_it_6.len; _batt_i_6++) {
            int64_t pid = _batt_it_6.ptr[_batt_i_6];
            batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(prog.types, pid, __FILE__, __LINE__);
            if (nt.kind == batt_m_batt_lang__checker_TypeKind_Refined) {
                batt_m_codegen_Emitter_emit_refined_pred(arena, em, b, nt);
            }
        }
    }
    {
        batt_slice_i64 _batt_it_7 = prog.platform_type_ids;
        for (size_t _batt_i_7 = 0; _batt_i_7 < _batt_it_7.len; _batt_i_7++) {
            int64_t pid = _batt_it_7.ptr[_batt_i_7];
            batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(prog.types, pid, __FILE__, __LINE__);
            if ((nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) && batt_m_codegen_fn_struct_has_refined_field(arena, prog.types, nt)) {
                batt_m_codegen_Emitter_emit_struct_ctor(arena, em, b, nt);
            }
        }
    }
    {
        batt_slice_i64 _batt_it_8 = prog.platform_type_ids;
        for (size_t _batt_i_8 = 0; _batt_i_8 < _batt_it_8.len; _batt_i_8++) {
            int64_t pid = _batt_it_8.ptr[_batt_i_8];
            batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(prog.types, pid, __FILE__, __LINE__);
            {
                batt_slice_m_batt_lang__checker_OpInfo _batt_it_9 = nt.ops;
                for (size_t _batt_i_9 = 0; _batt_i_9 < _batt_it_9.len; _batt_i_9++) {
                    batt_m_batt_lang__checker_OpInfo op = _batt_it_9.ptr[_batt_i_9];
                    if (batt_m_codegen_fn_op_needs_wrapper(arena, prog.types, op)) {
                        em->cur_mod_idx = batt_neg_i64(INT64_C(1));
                        em->cur_func_id = batt_neg_i64(INT64_C(1));
                        em->cur_ret_type = op.sig.return_type;
                        batt_m_codegen_Emitter_set_uses(arena, em, prog.source_file.uses);
                        batt_m_codegen_Emitter_setup_param_scope(arena, em, op.decl.sig, op.sig);
                        batt_text recv = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, const "), nt.cname, BATT_TEXT(" *self") }, 3);
                        if (op.mutate) {
                            recv = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, "), nt.cname, BATT_TEXT(" *self") }, 3);
                        }
                        batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, prog.types, op.decl.sig, op.sig, recv, false);
                        batt_text arg_names = batt_m_codegen_fn_format_arg_names(arena, op.decl.sig, BATT_TEXT("arena, self"));
                        batt_text ret_ct = batt_m_codegen_fn_c_resolved_return_type(arena, prog.types, op.sig);
                        batt_text label = batt_text_join(arena, (const batt_text[]){ nt.name, BATT_TEXT("."), op.name }, 3);
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                            BATT_TEXT(
                                "#ifdef BATT_NO_CONTRACTS\n"
                                "static inline "
                            ),
                            ret_ct,
                            BATT_TEXT(" _batt_call_"),
                            nt.slice_key,
                            BATT_TEXT("_"),
                            op.name,
                            BATT_TEXT("("),
                            fp.params_str,
                            BATT_TEXT(", const char *, int) {"),
                        }, 9));
                        if (!op.sig.has_return) {
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), nt.cname, BATT_TEXT("_"), op.name, BATT_TEXT("("), arg_names, BATT_TEXT(");") }, 7));
                        } else {
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    return "), nt.cname, BATT_TEXT("_"), op.name, BATT_TEXT("("), arg_names, BATT_TEXT(");") }, 7));
                        }
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                            BATT_TEXT(
                                "}\n"
                                "#else\n"
                                "static inline "
                            ),
                            ret_ct,
                            BATT_TEXT(" _batt_call_"),
                            nt.slice_key,
                            BATT_TEXT("_"),
                            op.name,
                            BATT_TEXT("("),
                            fp.params_str,
                            BATT_TEXT(", const char *_batt_file, int _batt_line) {"),
                        }, 9));
                        batt_m_codegen_Emitter_emit_param_refinements(arena, em, b, op.decl.sig, op.sig, true, BATT_TEXT("    "));
                        batt_m_codegen_Emitter_emit_contract_list(arena, em, b, op.decl.contracts, false, true, label, BATT_TEXT("    "));
                        if (!op.sig.has_return) {
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), nt.cname, BATT_TEXT("_"), op.name, BATT_TEXT("("), arg_names, BATT_TEXT(");") }, 7));
                            batt_m_codegen_Emitter_emit_contract_list(arena, em, b, op.decl.contracts, true, true, label, BATT_TEXT("    "));
                        } else {
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), batt_m_codegen_fn_fmt_param_decl(arena, ret_ct, BATT_TEXT("_batt_result")), BATT_TEXT(" = "), nt.cname, BATT_TEXT("_"), op.name, BATT_TEXT("("), arg_names, BATT_TEXT(");") }, 9));
                            if (batt_m_codegen_fn_is_refined_type(arena, prog.types, op.sig.return_type)) {
                                batt_text rkey = _batt_slice_get_m_batt_lang__checker_NamedType(prog.types, op.sig.return_type.type_id, __FILE__, __LINE__).slice_key;
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    _BATT_CONTRACT_AT(_batt_pred_"), rkey, BATT_TEXT("(_batt_result), \"refinement failed: "), rkey, BATT_TEXT("\", _batt_file, _batt_line);") }, 5));
                            }
                            batt_m_codegen_Emitter_emit_contract_list(arena, em, b, op.decl.contracts, true, true, label, BATT_TEXT("    "));
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return _batt_result;"));
                        }
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(
                            "}\n"
                            "#endif\n"
                        ));
                    }
                }
            }
        }
    }
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

batt_text batt_m_codegen_emit_module_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text plat_header, int64_t mod_idx, bool emit_lines) {
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(8192), __FILE__, __LINE__);
    batt_m_codegen_Emitter *em = batt_m_codegen_fn_new_emitter(arena, prog, emit_lines);
    batt_m_batt_lang__checker_ModuleInfo m = _batt_slice_get_m_batt_lang__checker_ModuleInfo(prog.modules, mod_idx, __FILE__, __LINE__);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#pragma once"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#include \""), plat_header, BATT_TEXT("\"") }, 3));
    batt_mut_slice_text emitted_inc = _batt_new_slice_fill_text(arena, BATT_TEXT(""), batt_add_i64((int64_t)prog.modules.len, INT64_C(1)), __FILE__, __LINE__);
    int64_t *inc_cnt = _batt_new_i64(arena, INT64_C(0));
    batt_m_codegen_fn_emit_bind_includes(arena, b, m.mod_ast.type_binds, emitted_inc, inc_cnt);
    batt_m_codegen_fn_emit_use_includes(arena, b, em->raw_mods, m.mod_ast.pkg_name, m.mod_ast.type_binds, m.mod_ast.header.uses, emitted_inc, inc_cnt);
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt generated>"));
    batt_m_util__list__T_i64_List non_opaque_pub = _batt_call_fn_batt_m_util__list__T_i64_make(arena, INT64_C(16), INT64_C(0), __FILE__, __LINE__);
    {
        batt_slice_i64 _batt_it_10 = m.pub_type_ids;
        for (size_t _batt_i_10 = 0; _batt_i_10 < _batt_it_10.len; _batt_i_10++) {
            int64_t tid = _batt_it_10.ptr[_batt_i_10];
            batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(prog.types, tid, __FILE__, __LINE__);
            if (nt.is_opaque) {
                if (nt.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("typedef enum "), nt.cname, BATT_TEXT(" : int32_t "), nt.cname, BATT_TEXT(";") }, 5));
                } else {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("typedef struct "), nt.cname, BATT_TEXT(" "), nt.cname, BATT_TEXT(";") }, 5));
                }
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("extern const "), nt.cname, BATT_TEXT(" *batt_keep_ro_"), nt.cname, BATT_TEXT("(batt_arena *arena, batt_keep_map *map, const "), nt.cname, BATT_TEXT(" *val);") }, 7));
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("extern "), nt.cname, BATT_TEXT(" *batt_keep_mut_"), nt.cname, BATT_TEXT("(batt_arena *arena, batt_keep_map *map, "), nt.cname, BATT_TEXT(" *val);") }, 7));
            } else {
                batt_m_util__list__T_i64_List_push(arena, &non_opaque_pub, tid);
            }
        }
    }
    batt_m_codegen_fn_emit_named_type_group(arena, b, prog.types, batt_m_util__list__T_i64_List_slice(arena, &non_opaque_pub));
    {
        batt_slice_i64 _batt_it_11 = m.pub_type_ids;
        for (size_t _batt_i_11 = 0; _batt_i_11 < _batt_it_11.len; _batt_i_11++) {
            int64_t tid = _batt_it_11.ptr[_batt_i_11];
            batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(prog.types, tid, __FILE__, __LINE__);
            if (nt.kind == batt_m_batt_lang__checker_TypeKind_Refined) {
                batt_m_codegen_Emitter_emit_refined_pred(arena, em, b, nt);
            }
        }
    }
    {
        batt_slice_i64 _batt_it_12 = m.pub_type_ids;
        for (size_t _batt_i_12 = 0; _batt_i_12 < _batt_it_12.len; _batt_i_12++) {
            int64_t tid = _batt_it_12.ptr[_batt_i_12];
            batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(prog.types, tid, __FILE__, __LINE__);
            if ((!nt.is_opaque && (nt.kind == batt_m_batt_lang__checker_TypeKind_Struct)) && batt_m_codegen_fn_struct_has_refined_field(arena, prog.types, nt)) {
                batt_m_codegen_Emitter_emit_struct_ctor(arena, em, b, nt);
            }
        }
    }
    batt_slice_i64 pfids = m.pub_func_ids;
    {
        batt_slice_i64 _batt_it_13 = pfids;
        for (size_t _batt_i_13 = 0; _batt_i_13 < _batt_it_13.len; _batt_i_13++) {
            int64_t fid = _batt_it_13.ptr[_batt_i_13];
            batt_m_batt_lang__checker_FuncInfo fi = _batt_slice_get_m_batt_lang__checker_FuncInfo(prog.funcs, fid, __FILE__, __LINE__);
            batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, prog.types, fi.decl.sig, fi.sig, batt_m_codegen_fn_func_leading_param(arena, prog.types, fi), true);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("extern "), batt_m_codegen_fn_c_resolved_return_type(arena, prog.types, fi.sig), BATT_TEXT(" "), fi.cname, BATT_TEXT("("), fp.params_str, BATT_TEXT(");") }, 7));
        }
    }
    if ((int64_t)pfids.len > INT64_C(0)) {
        batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    }
    batt_m_util__strbuf_StrBuf *wrap_buf = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(4096), __FILE__, __LINE__);
    {
        batt_slice_i64 _batt_it_14 = pfids;
        for (size_t _batt_i_14 = 0; _batt_i_14 < _batt_it_14.len; _batt_i_14++) {
            int64_t fid = _batt_it_14.ptr[_batt_i_14];
            if (batt_m_codegen_fn_func_needs_wrapper(arena, prog, _batt_slice_get_m_batt_lang__checker_FuncInfo(prog.funcs, fid, __FILE__, __LINE__))) {
                batt_m_codegen_Emitter_emit_func_wrapper(arena, em, wrap_buf, fid);
            }
        }
    }
    batt_m_codegen_Emitter_emit_slice_op_helpers(arena, em, b);
    batt_m_codegen_Emitter_emit_embed_helpers(arena, em, b);
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, wrap_buf));
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

batt_text batt_m_codegen_emit_module_source(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text plat_header, int64_t mod_idx, bool emit_lines) {
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__);
    batt_m_codegen_Emitter *em = batt_m_codegen_fn_new_emitter(arena, prog, emit_lines);
    em->cur_mod_idx = mod_idx;
    batt_m_batt_lang__checker_ModuleInfo m = _batt_slice_get_m_batt_lang__checker_ModuleInfo(prog.modules, mod_idx, __FILE__, __LINE__);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#include \""), plat_header, BATT_TEXT("\"") }, 3));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#include \"mod_"), m.name, BATT_TEXT(".h\"") }, 3));
    batt_mut_slice_text emitted_inc = _batt_new_slice_fill_text(arena, BATT_TEXT(""), batt_add_i64((int64_t)prog.modules.len, INT64_C(1)), __FILE__, __LINE__);
    _batt_mut_slice_set_text(emitted_inc, INT64_C(0), m.name, __FILE__, __LINE__);
    int64_t *inc_cnt = _batt_new_i64(arena, INT64_C(1));
    batt_m_codegen_fn_emit_bind_includes(arena, b, m.mod_ast.type_binds, emitted_inc, inc_cnt);
    batt_m_codegen_fn_emit_use_includes(arena, b, em->raw_mods, m.mod_ast.pkg_name, m.mod_ast.type_binds, m.mod_ast.header.uses, emitted_inc, inc_cnt);
    {
        batt_slice_m_batt_lang__ast_SourceFile _batt_it_15 = m.mod_ast.files;
        for (size_t _batt_i_15 = 0; _batt_i_15 < _batt_it_15.len; _batt_i_15++) {
            batt_m_batt_lang__ast_SourceFile sf = _batt_it_15.ptr[_batt_i_15];
            batt_m_codegen_fn_emit_use_includes(arena, b, em->raw_mods, m.mod_ast.pkg_name, m.mod_ast.type_binds, sf.uses, emitted_inc, inc_cnt);
        }
    }
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt generated>"));
    batt_slice_i64 priv_tids = batt_m_codegen_fn_private_type_ids(arena, m.all_type_ids, m.pub_type_ids);
    batt_m_util__list__T_i64_List src_tids = _batt_call_fn_batt_m_util__list__T_i64_make(arena, INT64_C(16), INT64_C(0), __FILE__, __LINE__);
    {
        batt_slice_i64 _batt_it_16 = m.pub_type_ids;
        for (size_t _batt_i_16 = 0; _batt_i_16 < _batt_it_16.len; _batt_i_16++) {
            int64_t tid = _batt_it_16.ptr[_batt_i_16];
            if (_batt_slice_get_m_batt_lang__checker_NamedType(prog.types, tid, __FILE__, __LINE__).is_opaque) {
                batt_m_util__list__T_i64_List_push(arena, &src_tids, tid);
            }
        }
    }
    {
        batt_slice_i64 _batt_it_17 = priv_tids;
        for (size_t _batt_i_17 = 0; _batt_i_17 < _batt_it_17.len; _batt_i_17++) {
            int64_t tid = _batt_it_17.ptr[_batt_i_17];
            batt_m_util__list__T_i64_List_push(arena, &src_tids, tid);
        }
    }
    batt_slice_i64 src_tid_slice = batt_m_util__list__T_i64_List_slice(arena, &src_tids);
    batt_m_codegen_fn_emit_named_type_group(arena, b, prog.types, src_tid_slice);
    {
        batt_slice_i64 _batt_it_18 = src_tid_slice;
        for (size_t _batt_i_18 = 0; _batt_i_18 < _batt_it_18.len; _batt_i_18++) {
            int64_t tid = _batt_it_18.ptr[_batt_i_18];
            batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(prog.types, tid, __FILE__, __LINE__);
            if (nt.kind == batt_m_batt_lang__checker_TypeKind_Refined) {
                batt_m_codegen_Emitter_emit_refined_pred(arena, em, b, nt);
            }
        }
    }
    {
        batt_slice_i64 _batt_it_19 = src_tid_slice;
        for (size_t _batt_i_19 = 0; _batt_i_19 < _batt_it_19.len; _batt_i_19++) {
            int64_t tid = _batt_it_19.ptr[_batt_i_19];
            batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(prog.types, tid, __FILE__, __LINE__);
            if ((nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) && batt_m_codegen_fn_struct_has_refined_field(arena, prog.types, nt)) {
                batt_m_codegen_Emitter_emit_struct_ctor(arena, em, b, nt);
            }
        }
    }
    batt_slice_i64 fids = m.all_func_ids;
    {
        batt_slice_i64 _batt_it_20 = fids;
        for (size_t _batt_i_20 = 0; _batt_i_20 < _batt_it_20.len; _batt_i_20++) {
            int64_t fid = _batt_it_20.ptr[_batt_i_20];
            batt_m_batt_lang__checker_FuncInfo fi = _batt_slice_get_m_batt_lang__checker_FuncInfo(prog.funcs, fid, __FILE__, __LINE__);
            if (!fi.is_public) {
                batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, prog.types, fi.decl.sig, fi.sig, batt_m_codegen_fn_func_leading_param(arena, prog.types, fi), true);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static "), batt_m_codegen_fn_c_resolved_return_type(arena, prog.types, fi.sig), BATT_TEXT(" "), fi.cname, BATT_TEXT("("), fp.params_str, BATT_TEXT(");") }, 7));
            }
        }
    }
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    batt_m_util__strbuf_StrBuf *wrap_buf = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(4096), __FILE__, __LINE__);
    batt_m_util__strbuf_StrBuf *func_buf = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__);
    {
        batt_slice_i64 _batt_it_21 = fids;
        for (size_t _batt_i_21 = 0; _batt_i_21 < _batt_it_21.len; _batt_i_21++) {
            int64_t fid = _batt_it_21.ptr[_batt_i_21];
            batt_m_batt_lang__checker_FuncInfo fi = _batt_slice_get_m_batt_lang__checker_FuncInfo(prog.funcs, fid, __FILE__, __LINE__);
            if (!fi.is_public && batt_m_codegen_fn_func_needs_wrapper(arena, prog, fi)) {
                batt_m_codegen_Emitter_emit_func_wrapper(arena, em, wrap_buf, fid);
            }
        }
    }
    {
        batt_slice_i64 _batt_it_22 = fids;
        for (size_t _batt_i_22 = 0; _batt_i_22 < _batt_it_22.len; _batt_i_22++) {
            int64_t f = (int64_t)_batt_i_22;
            int64_t fid = _batt_it_22.ptr[_batt_i_22];
            if (f > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, func_buf, (uint8_t)10);
            }
            batt_m_batt_lang__checker_FuncInfo fi = _batt_slice_get_m_batt_lang__checker_FuncInfo(prog.funcs, fid, __FILE__, __LINE__);
            batt_m_codegen_Emitter_emit_func_def(arena, em, func_buf, fid, fi.is_public);
        }
    }
    {
        batt_slice_i64 _batt_it_23 = m.pub_type_ids;
        for (size_t _batt_i_23 = 0; _batt_i_23 < _batt_it_23.len; _batt_i_23++) {
            int64_t tid = _batt_it_23.ptr[_batt_i_23];
            batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(prog.types, tid, __FILE__, __LINE__);
            if (nt.is_opaque) {
                batt_text vkey = batt_m_codegen_Emitter_register_keep_helper(arena, em, batt_m_codegen_fn_val_t(arena, tid));
                batt_m_util__strbuf_StrBuf_push_line(arena, func_buf, batt_text_join(arena, (const batt_text[]){
                    BATT_TEXT(
                        "\n"
                        "const "
                    ),
                    nt.cname,
                    BATT_TEXT(" *batt_keep_ro_"),
                    nt.cname,
                    BATT_TEXT("(batt_arena *arena, batt_keep_map *map, const "),
                    nt.cname,
                    BATT_TEXT(
                        " *val) {\n"
                        "    if (!batt_arena_in_active_lane(arena, val)) { return val; }\n"
                        "    const void *existing = batt_keep_map_get(map, val, 0);\n"
                        "    if (existing != nullptr) { return (const "
                    ),
                    nt.cname,
                    BATT_TEXT(
                        " *)existing; }\n"
                        "    "
                    ),
                    nt.cname,
                    BATT_TEXT(" *p = BATT_ARENA_KEEP_NEW(arena, "),
                    nt.cname,
                    BATT_TEXT(
                        ");\n"
                        "    batt_keep_map_put(arena, map, val, 0, p);\n"
                        "    *p = "
                    ),
                    vkey,
                    BATT_TEXT(
                        "(arena, map, *val);\n"
                        "    return p;\n"
                        "}\n"
                        "\n"
                    ),
                    nt.cname,
                    BATT_TEXT(" *batt_keep_mut_"),
                    nt.cname,
                    BATT_TEXT("(batt_arena *arena, batt_keep_map *map, "),
                    nt.cname,
                    BATT_TEXT(
                        " *val) {\n"
                        "    if (!batt_arena_in_active_lane(arena, val)) { return val; }\n"
                        "    void *existing = batt_keep_map_get(map, val, 0);\n"
                        "    if (existing != nullptr) { return ("
                    ),
                    nt.cname,
                    BATT_TEXT(
                        " *)existing; }\n"
                        "    "
                    ),
                    nt.cname,
                    BATT_TEXT(" *p = BATT_ARENA_KEEP_NEW(arena, "),
                    nt.cname,
                    BATT_TEXT(
                        ");\n"
                        "    batt_keep_map_put(arena, map, val, 0, p);\n"
                        "    *p = "
                    ),
                    vkey,
                    BATT_TEXT(
                        "(arena, map, *val);\n"
                        "    return p;\n"
                        "}"
                    ),
                }, 29));
            }
        }
    }
    batt_m_codegen_Emitter_emit_slice_op_helpers(arena, em, b);
    batt_m_codegen_Emitter_emit_embed_helpers(arena, em, b);
    batt_m_codegen_Emitter_emit_new_keep_helpers(arena, em, b);
    batt_m_codegen_Emitter_emit_inspect_helpers(arena, em, b);
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, wrap_buf));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, em->anon_fns));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, func_buf));
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

batt_text batt_m_codegen_emit_main_source(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text plat_header, bool emit_lines) {
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__);
    batt_m_codegen_Emitter *em = batt_m_codegen_fn_new_emitter(arena, prog, emit_lines);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#include \""), plat_header, BATT_TEXT("\"") }, 3));
    batt_mut_slice_text emitted_inc = _batt_new_slice_fill_text(arena, BATT_TEXT(""), batt_add_i64((int64_t)prog.modules.len, INT64_C(1)), __FILE__, __LINE__);
    int64_t *inc_cnt = _batt_new_i64(arena, INT64_C(0));
    batt_slice_m_batt_lang__loader_TypeParamBind empty_binds = ((batt_slice_m_batt_lang__loader_TypeParamBind){ .ptr = nullptr, .len = 0 });
    batt_m_codegen_fn_emit_use_includes(arena, b, em->raw_mods, BATT_TEXT(""), empty_binds, prog.source_file.uses, emitted_inc, inc_cnt);
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt generated>"));
    batt_m_codegen_fn_emit_named_type_group(arena, b, prog.types, prog.main_type_ids);
    {
        batt_slice_i64 _batt_it_24 = prog.main_type_ids;
        for (size_t _batt_i_24 = 0; _batt_i_24 < _batt_it_24.len; _batt_i_24++) {
            int64_t tid = _batt_it_24.ptr[_batt_i_24];
            batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(prog.types, tid, __FILE__, __LINE__);
            if (nt.kind == batt_m_batt_lang__checker_TypeKind_Refined) {
                batt_m_codegen_Emitter_emit_refined_pred(arena, em, b, nt);
            }
        }
    }
    {
        batt_slice_i64 _batt_it_25 = prog.main_type_ids;
        for (size_t _batt_i_25 = 0; _batt_i_25 < _batt_it_25.len; _batt_i_25++) {
            int64_t tid = _batt_it_25.ptr[_batt_i_25];
            batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(prog.types, tid, __FILE__, __LINE__);
            if ((nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) && batt_m_codegen_fn_struct_has_refined_field(arena, prog.types, nt)) {
                batt_m_codegen_Emitter_emit_struct_ctor(arena, em, b, nt);
            }
        }
    }
    batt_slice_i64 fids = prog.main_func_ids;
    {
        batt_slice_i64 _batt_it_26 = fids;
        for (size_t _batt_i_26 = 0; _batt_i_26 < _batt_it_26.len; _batt_i_26++) {
            int64_t fid = _batt_it_26.ptr[_batt_i_26];
            batt_m_batt_lang__checker_FuncInfo fi = _batt_slice_get_m_batt_lang__checker_FuncInfo(prog.funcs, fid, __FILE__, __LINE__);
            if (!fi.is_entry) {
                batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, prog.types, fi.decl.sig, fi.sig, batt_m_codegen_fn_func_leading_param(arena, prog.types, fi), true);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static "), batt_m_codegen_fn_c_resolved_return_type(arena, prog.types, fi.sig), BATT_TEXT(" "), fi.cname, BATT_TEXT("("), fp.params_str, BATT_TEXT(");") }, 7));
            }
        }
    }
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    batt_m_util__strbuf_StrBuf *wrap_buf = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(4096), __FILE__, __LINE__);
    batt_m_util__strbuf_StrBuf *func_buf = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__);
    {
        batt_slice_i64 _batt_it_27 = fids;
        for (size_t _batt_i_27 = 0; _batt_i_27 < _batt_it_27.len; _batt_i_27++) {
            int64_t fid = _batt_it_27.ptr[_batt_i_27];
            if (batt_m_codegen_fn_func_needs_wrapper(arena, prog, _batt_slice_get_m_batt_lang__checker_FuncInfo(prog.funcs, fid, __FILE__, __LINE__))) {
                batt_m_codegen_Emitter_emit_func_wrapper(arena, em, wrap_buf, fid);
            }
        }
    }
    {
        batt_slice_i64 _batt_it_28 = fids;
        for (size_t _batt_i_28 = 0; _batt_i_28 < _batt_it_28.len; _batt_i_28++) {
            int64_t f = (int64_t)_batt_i_28;
            int64_t fid = _batt_it_28.ptr[_batt_i_28];
            if (f > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, func_buf, (uint8_t)10);
            }
            batt_m_batt_lang__checker_FuncInfo fi = _batt_slice_get_m_batt_lang__checker_FuncInfo(prog.funcs, fid, __FILE__, __LINE__);
            batt_m_codegen_Emitter_emit_func_def(arena, em, func_buf, fid, fi.is_entry);
        }
    }
    batt_m_codegen_Emitter_emit_slice_op_helpers(arena, em, b);
    batt_m_codegen_Emitter_emit_embed_helpers(arena, em, b);
    batt_m_codegen_Emitter_emit_new_keep_helpers(arena, em, b);
    batt_m_codegen_Emitter_emit_inspect_helpers(arena, em, b);
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, wrap_buf));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, em->anon_fns));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, func_buf));
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

batt_text batt_m_codegen_emit_test_main_source(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text plat_header, bool emit_lines) {
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(8192), __FILE__, __LINE__);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#include <errno.h>"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#include <signal.h>"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#include <stdio.h>"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#include <stdlib.h>"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#include <string.h>"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#include <unistd.h>"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#include <sys/wait.h>"));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("#include "));
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)34);
    batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, plat_header);
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)34);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(""));
    batt_mut_slice_text emitted_inc = _batt_new_slice_fill_text(arena, BATT_TEXT(""), batt_add_i64((int64_t)prog.modules.len, INT64_C(1)), __FILE__, __LINE__);
    int64_t *emitted_cnt = _batt_new_i64(arena, INT64_C(0));
    {
        batt_slice_m_batt_lang__checker_TestInfo _batt_it_29 = prog.tests;
        for (size_t _batt_i_29 = 0; _batt_i_29 < _batt_it_29.len; _batt_i_29++) {
            batt_m_batt_lang__checker_TestInfo ti = _batt_it_29.ptr[_batt_i_29];
            if ((ti.module_idx >= INT64_C(0)) && (ti.module_idx < (int64_t)prog.modules.len)) {
                batt_m_codegen_fn_emit_include_if_new(arena, b, _batt_slice_get_m_batt_lang__checker_ModuleInfo(prog.modules, ti.module_idx, __FILE__, __LINE__).name, emitted_inc, emitted_cnt);
            }
        }
    }
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt test runner>"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("typedef struct {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    int32_t kind;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    const char *name;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    const char *expect_msg;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    const char *file;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    int64_t line;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    void (*fn)(batt_arena *);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("} batt_test_case;"));
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("static const batt_test_case batt_tests[] = {"));
    {
        batt_slice_m_batt_lang__checker_TestInfo _batt_it_30 = prog.tests;
        for (size_t _batt_i_30 = 0; _batt_i_30 < _batt_it_30.len; _batt_i_30++) {
            batt_m_batt_lang__checker_TestInfo ti = _batt_it_30.ptr[_batt_i_30];
            int64_t kind_num = INT64_C(0);
            {
                batt_m_batt_lang__ast_TestKind _batt_m_31 = ti.kind;
                switch (_batt_m_31) {
                case batt_m_batt_lang__ast_TestKind_Test: {
                    kind_num = INT64_C(0);
                    break;
                }
                case batt_m_batt_lang__ast_TestKind_Smoke: {
                    kind_num = INT64_C(1);
                    break;
                }
                case batt_m_batt_lang__ast_TestKind_Trap: {
                    kind_num = INT64_C(2);
                    break;
                }
                }
            }
            batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    { "), batt_i64_to_text(arena, kind_num), BATT_TEXT(", \"") }, 3));
            batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, ti.name);
            batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("\", \""));
            batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, ti.expect_msg);
            batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("\", \""));
            batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, ti.file);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("\", INT64_C("), batt_i64_to_text(arena, ti.line), BATT_TEXT("), "), ti.cname, BATT_TEXT(" },") }, 5));
        }
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("};"));
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("int main() {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t n = sizeof(batt_tests) / sizeof(batt_tests[0]);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t passed = 0;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    size_t failed = 0;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    for (size_t i = 0; i < n; i++) {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        const batt_test_case tc = batt_tests[i];"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        const char *kind = tc.kind == 1 ? \"smoke\" : (tc.kind == 2 ? \"trap\" : \"test\");"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        int pipefd[2] = {-1, -1};"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (tc.kind == 2 && pipe(pipefd) < 0) {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            fprintf(stderr, \"error: pipe failed\\n\");"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            return 1;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        }"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        fflush(stdout);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        fflush(stderr);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        pid_t pid = fork();"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (pid < 0) {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            if (tc.kind == 2) {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                close(pipefd[0]);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                close(pipefd[1]);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            }"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            fprintf(stderr, \"error: fork failed\\n\");"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            return 1;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        }"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (pid == 0) {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            if (tc.kind == 2) {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                close(pipefd[0]);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                if (pipefd[1] != STDERR_FILENO) {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                    if (dup2(pipefd[1], STDERR_FILENO) < 0) { _exit(1); }"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                    close(pipefd[1]);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                }"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            }"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            batt_arena arena = batt_arena_init_growable(65536);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            tc.fn(&arena);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            batt_arena_destroy(&arena);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            fflush(stderr);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            _exit(0);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        }"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        char errbuf[4096];"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        size_t errlen = 0;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (tc.kind == 2) {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            close(pipefd[1]);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            for (;;) {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                char tmp[512];"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                ssize_t r = read(pipefd[0], tmp, sizeof(tmp));"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                if (r < 0) {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                    if (errno == EINTR) { continue; }"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                    break;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                }"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                if (r == 0) { break; }"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                size_t avail = sizeof(errbuf) - 1 - errlen;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                size_t take = (size_t)r < avail ? (size_t)r : avail;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                if (take > 0) {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                    memcpy(errbuf + errlen, tmp, take);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                    errlen += take;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                }"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            }"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            close(pipefd[0]);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        }"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        errbuf[errlen] = '\\0';"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        int status = 0;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        pid_t w = -1;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        do {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            w = waitpid(pid, &status, 0);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        } while (w < 0 && errno == EINTR);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (w < 0) {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            fprintf(stderr, \"error: waitpid failed\\n\");"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            return 1;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        }"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        if (tc.kind == 2) {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            bool is_abrt = WIFSIGNALED(status) && WTERMSIG(status) == SIGABRT;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            if (is_abrt && strstr(errbuf, tc.expect_msg) != nullptr) {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                printf(\"  PASS [%-5s] %s\\n\", kind, tc.name);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                passed++;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            } else {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                if (WIFEXITED(status)) {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                    fprintf(stderr, \"%s:%lld: expected trap (SIGABRT) containing '%s', but exited normally (%d)\\n\", tc.file, (long long)tc.line, tc.expect_msg, WEXITSTATUS(status));"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                } else if (WIFSIGNALED(status) && WTERMSIG(status) != SIGABRT) {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                    fprintf(stderr, \"%s:%lld: expected trap (SIGABRT), but killed by signal %d\\n\", tc.file, (long long)tc.line, WTERMSIG(status));"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                } else {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                    fprintf(stderr, \"%s:%lld: trap message mismatch: expected '%s', got '%s'\\n\", tc.file, (long long)tc.line, tc.expect_msg, errbuf);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                }"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                printf(\"  FAIL [%-5s] %s (%s:%lld)\\n\", kind, tc.name, tc.file, (long long)tc.line);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("                failed++;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            }"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        } else if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            printf(\"  PASS [%-5s] %s\\n\", kind, tc.name);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            passed++;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        } else {"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            printf(\"  FAIL [%-5s] %s (%s:%lld)\\n\", kind, tc.name, tc.file, (long long)tc.line);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("            failed++;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("        }"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    }"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    printf(\"\\nSummary: %zu passed, %zu failed\\n\", passed, failed);"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return failed == 0 ? 0 : 1;"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

static batt_m_batt_lang__checker_Type batt_m_codegen_fn_void_t(batt_arena *) {
    return (batt_m_batt_lang__checker_Type){ .is_ptr = false, .is_slice = false, .is_mut = false, .type_id = batt_neg_i64(INT64_C(1)) };
}

static batt_m_batt_lang__checker_Type batt_m_codegen_fn_val_t(batt_arena *, int64_t tid) {
    return (batt_m_batt_lang__checker_Type){ .is_ptr = false, .is_slice = false, .is_mut = false, .type_id = tid };
}

static int64_t batt_m_codegen_fn_underlying_tid(batt_arena *, batt_slice_m_batt_lang__checker_NamedType types, int64_t tid) {
    int64_t cur = tid;
    while (((cur >= INT64_C(0)) && (_batt_slice_get_m_batt_lang__checker_NamedType(types, cur, __FILE__, __LINE__).kind == batt_m_batt_lang__checker_TypeKind_Refined)) && (_batt_slice_get_m_batt_lang__checker_NamedType(types, cur, __FILE__, __LINE__).base_id >= INT64_C(0))) {
        cur = _batt_slice_get_m_batt_lang__checker_NamedType(types, cur, __FILE__, __LINE__).base_id;
    }
    {
        int64_t _batt_result = cur;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((_batt_result >= batt_neg_i64(INT64_C(1))) && (_batt_result < (int64_t)types.len)), "ensures failed: underlying_tid");
#endif
        return _batt_result;
    }
}

static bool batt_m_codegen_fn_is_refined_type(batt_arena *, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t) {
    return (((!t.is_ptr && !t.is_slice) && (t.type_id >= INT64_C(0))) && (_batt_slice_get_m_batt_lang__checker_NamedType(types, t.type_id, __FILE__, __LINE__).kind == batt_m_batt_lang__checker_TypeKind_Refined));
}

static bool batt_m_codegen_fn_has_any_payload(batt_arena *, batt_m_batt_lang__checker_NamedType nt) {
    {
        batt_slice_m_batt_lang__checker_VariantInfo _batt_it_32 = nt.variants;
        for (size_t _batt_i_32 = 0; _batt_i_32 < _batt_it_32.len; _batt_i_32++) {
            batt_m_batt_lang__checker_VariantInfo v = _batt_it_32.ptr[_batt_i_32];
            if (v.has_payload) {
                return true;
            }
        }
    }
    return false;
}

static int64_t batt_m_codegen_fn_find_field_idx(batt_arena *, batt_m_batt_lang__checker_NamedType nt, batt_text name) {
    {
        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_33 = nt.fields;
        for (size_t _batt_i_33 = 0; _batt_i_33 < _batt_it_33.len; _batt_i_33++) {
            int64_t i = (int64_t)_batt_i_33;
            batt_m_batt_lang__checker_FieldInfo f = _batt_it_33.ptr[_batt_i_33];
            if (batt_text_eq(f.name, name)) {
                {
                    int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
                    _BATT_CONTRACT(((_batt_result >= batt_neg_i64(INT64_C(1))) && (_batt_result < (int64_t)nt.fields.len)), "ensures failed: find_field_idx");
#endif
                    return _batt_result;
                }
            }
        }
    }
    {
        int64_t _batt_result = batt_neg_i64(INT64_C(1));
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((_batt_result >= batt_neg_i64(INT64_C(1))) && (_batt_result < (int64_t)nt.fields.len)), "ensures failed: find_field_idx");
#endif
        return _batt_result;
    }
}

static int64_t batt_m_codegen_fn_find_variant_idx(batt_arena *, batt_m_batt_lang__checker_NamedType nt, batt_text name) {
    {
        batt_slice_m_batt_lang__checker_VariantInfo _batt_it_34 = nt.variants;
        for (size_t _batt_i_34 = 0; _batt_i_34 < _batt_it_34.len; _batt_i_34++) {
            int64_t i = (int64_t)_batt_i_34;
            batt_m_batt_lang__checker_VariantInfo v = _batt_it_34.ptr[_batt_i_34];
            if (batt_text_eq(v.name, name)) {
                {
                    int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
                    _BATT_CONTRACT(((_batt_result >= batt_neg_i64(INT64_C(1))) && (_batt_result < (int64_t)nt.variants.len)), "ensures failed: find_variant_idx");
#endif
                    return _batt_result;
                }
            }
        }
    }
    {
        int64_t _batt_result = batt_neg_i64(INT64_C(1));
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((_batt_result >= batt_neg_i64(INT64_C(1))) && (_batt_result < (int64_t)nt.variants.len)), "ensures failed: find_variant_idx");
#endif
        return _batt_result;
    }
}

static int64_t batt_m_codegen_fn_find_op_idx(batt_arena *, batt_m_batt_lang__checker_NamedType nt, batt_text name) {
    {
        batt_slice_m_batt_lang__checker_OpInfo _batt_it_35 = nt.ops;
        for (size_t _batt_i_35 = 0; _batt_i_35 < _batt_it_35.len; _batt_i_35++) {
            int64_t i = (int64_t)_batt_i_35;
            batt_m_batt_lang__checker_OpInfo op = _batt_it_35.ptr[_batt_i_35];
            if (batt_text_eq(op.name, name)) {
                {
                    int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
                    _BATT_CONTRACT(((_batt_result >= batt_neg_i64(INT64_C(1))) && (_batt_result < (int64_t)nt.ops.len)), "ensures failed: find_op_idx");
#endif
                    return _batt_result;
                }
            }
        }
    }
    {
        int64_t _batt_result = batt_neg_i64(INT64_C(1));
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((_batt_result >= batt_neg_i64(INT64_C(1))) && (_batt_result < (int64_t)nt.ops.len)), "ensures failed: find_op_idx");
#endif
        return _batt_result;
    }
}

static void batt_m_codegen_Emitter_push_scope(batt_arena *, batt_m_codegen_Emitter *self) {
    self->scope_level = batt_add_i64(self->scope_level, INT64_C(1));
#ifndef BATT_NO_CONTRACTS
    _BATT_CONTRACT((self->scope_level > INT64_C(0)), "ensures failed: push_scope");
#endif
}

static void batt_m_codegen_Emitter_pop_scope(batt_arena *, batt_m_codegen_Emitter *self) {
    while ((self->var_cnt > INT64_C(0)) && (_batt_mut_slice_get_m_codegen_ScopeVar(self->vars, batt_sub_i64(self->var_cnt, INT64_C(1)), __FILE__, __LINE__).scope_level == self->scope_level)) {
        self->var_cnt = batt_sub_i64(self->var_cnt, INT64_C(1));
    }
    self->scope_level = batt_sub_i64(self->scope_level, INT64_C(1));
#ifndef BATT_NO_CONTRACTS
    _BATT_CONTRACT((self->scope_level >= INT64_C(0)), "ensures failed: pop_scope");
#endif
}

static void batt_m_codegen_Emitter_add_var(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text name, batt_m_batt_lang__checker_Type typ) {
    if (self->var_cnt == (int64_t)self->vars.len) {
        int64_t nc = batt_mul_i64((int64_t)self->vars.len, INT64_C(2));
        batt_m_codegen_ScopeVar dummy = (batt_m_codegen_ScopeVar){ .name = BATT_TEXT(""), .typ = batt_m_codegen_fn_void_t(arena), .scope_level = INT64_C(0) };
        batt_mut_slice_m_codegen_ScopeVar next = _batt_new_slice_fill_m_codegen_ScopeVar(arena, dummy, nc, __FILE__, __LINE__);
        {
            int64_t _batt_e_36 = self->var_cnt;
            for (int64_t i = INT64_C(0); i < _batt_e_36; i++) {
                _batt_mut_slice_set_m_codegen_ScopeVar(next, i, _batt_mut_slice_get_m_codegen_ScopeVar(self->vars, i, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->vars = next;
    }
    _batt_mut_slice_set_m_codegen_ScopeVar(self->vars, self->var_cnt, (batt_m_codegen_ScopeVar){ .name = name, .typ = typ, .scope_level = self->scope_level }, __FILE__, __LINE__);
    self->var_cnt = batt_add_i64(self->var_cnt, INT64_C(1));
}

static int64_t batt_m_codegen_Emitter_lookup_var(batt_arena *, const batt_m_codegen_Emitter *self, batt_text name) {
    int64_t i = batt_sub_i64(self->var_cnt, INT64_C(1));
    while (i >= INT64_C(0)) {
        if (batt_text_eq(_batt_mut_slice_get_m_codegen_ScopeVar(self->vars, i, __FILE__, __LINE__).name, name)) {
            {
                int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
                _BATT_CONTRACT(((_batt_result >= batt_neg_i64(INT64_C(1))) && (_batt_result < self->var_cnt)), "ensures failed: lookup_var");
#endif
                return _batt_result;
            }
        }
        i = batt_sub_i64(i, INT64_C(1));
    }
    {
        int64_t _batt_result = batt_neg_i64(INT64_C(1));
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((_batt_result >= batt_neg_i64(INT64_C(1))) && (_batt_result < self->var_cnt)), "ensures failed: lookup_var");
#endif
        return _batt_result;
    }
}

static batt_text batt_m_codegen_Emitter_lookup_rename(batt_arena *, const batt_m_codegen_Emitter *self, batt_text name) {
    {
        batt_slice_m_codegen_RenameEntry _batt_it_37 = self->renames;
        for (size_t _batt_i_37 = 0; _batt_i_37 < _batt_it_37.len; _batt_i_37++) {
            batt_m_codegen_RenameEntry r = _batt_it_37.ptr[_batt_i_37];
            if (batt_text_eq(r.from_name, name)) {
                return r.to_name;
            }
        }
    }
    return name;
}

static void batt_m_codegen_Emitter_set_uses(batt_arena *arena, batt_m_codegen_Emitter *self, batt_slice_m_batt_lang__ast_UseDecl uses) {
    if ((int64_t)uses.len == INT64_C(0)) {
        batt_slice_m_codegen_UseMapEntry empty = ((batt_slice_m_codegen_UseMapEntry){ .ptr = nullptr, .len = 0 });
        self->cur_uses = empty;
        return;
    }
    batt_text owner_pkg = BATT_TEXT("");
    batt_slice_m_batt_lang__loader_TypeParamBind owner_binds = ((batt_slice_m_batt_lang__loader_TypeParamBind){ .ptr = nullptr, .len = 0 });
    if (self->cur_mod_idx >= INT64_C(0)) {
        owner_pkg = _batt_slice_get_m_batt_lang__checker_ModuleInfo(self->prog.modules, self->cur_mod_idx, __FILE__, __LINE__).mod_ast.pkg_name;
        owner_binds = _batt_slice_get_m_batt_lang__checker_ModuleInfo(self->prog.modules, self->cur_mod_idx, __FILE__, __LINE__).mod_ast.type_binds;
    }
    batt_m_codegen_UseMapEntry dummy = (batt_m_codegen_UseMapEntry){ .alias = BATT_TEXT(""), .mod_idx = batt_neg_i64(INT64_C(1)) };
    batt_mut_slice_m_codegen_UseMapEntry out = _batt_new_slice_fill_m_codegen_UseMapEntry(arena, dummy, (int64_t)uses.len, __FILE__, __LINE__);
    int64_t cnt = INT64_C(0);
    {
        batt_slice_m_batt_lang__ast_UseDecl _batt_it_38 = uses;
        for (size_t _batt_i_38 = 0; _batt_i_38 < _batt_it_38.len; _batt_i_38++) {
            batt_m_batt_lang__ast_UseDecl u = _batt_it_38.ptr[_batt_i_38];
            batt_text canon = batt_m_batt_lang__loader_resolve_use_canon(arena, self->raw_mods, owner_pkg, uses, owner_binds, u);
            {
                batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_39 = self->prog.modules;
                for (size_t _batt_i_39 = 0; _batt_i_39 < _batt_it_39.len; _batt_i_39++) {
                    int64_t j = (int64_t)_batt_i_39;
                    batt_m_batt_lang__checker_ModuleInfo m = _batt_it_39.ptr[_batt_i_39];
                    if (batt_text_eq(m.name, canon)) {
                        _batt_mut_slice_set_m_codegen_UseMapEntry(out, cnt, (batt_m_codegen_UseMapEntry){ .alias = u.alias, .mod_idx = j }, __FILE__, __LINE__);
                        cnt = batt_add_i64(cnt, INT64_C(1));
                        break;
                    }
                }
            }
        }
    }
    self->cur_uses = _batt_as_ro_slice_m_codegen_UseMapEntry(_batt_mut_slice_sub_m_codegen_UseMapEntry(out, INT64_C(0), true, cnt, __FILE__, __LINE__));
}

static int64_t batt_m_codegen_Emitter_find_use_mod(batt_arena *, const batt_m_codegen_Emitter *self, batt_text alias) {
    {
        batt_slice_m_codegen_UseMapEntry _batt_it_40 = self->cur_uses;
        for (size_t _batt_i_40 = 0; _batt_i_40 < _batt_it_40.len; _batt_i_40++) {
            batt_m_codegen_UseMapEntry u = _batt_it_40.ptr[_batt_i_40];
            if (batt_text_eq(u.alias, alias)) {
                return u.mod_idx;
            }
        }
    }
    return batt_neg_i64(INT64_C(1));
}

static int64_t batt_m_codegen_Emitter_find_type_in_ids(batt_arena *, const batt_m_codegen_Emitter *self, batt_slice_i64 ids, batt_text name) {
    {
        batt_slice_i64 _batt_it_41 = ids;
        for (size_t _batt_i_41 = 0; _batt_i_41 < _batt_it_41.len; _batt_i_41++) {
            int64_t tid = _batt_it_41.ptr[_batt_i_41];
            if (batt_text_eq(_batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, tid, __FILE__, __LINE__).name, name)) {
                return tid;
            }
        }
    }
    return batt_neg_i64(INT64_C(1));
}

static int64_t batt_m_codegen_Emitter_find_effect_idx(batt_arena *, const batt_m_codegen_Emitter *self, batt_text alias) {
    {
        batt_slice_m_batt_lang__checker_EffectInfo _batt_it_42 = self->prog.effects;
        for (size_t _batt_i_42 = 0; _batt_i_42 < _batt_it_42.len; _batt_i_42++) {
            int64_t i = (int64_t)_batt_i_42;
            batt_m_batt_lang__checker_EffectInfo e = _batt_it_42.ptr[_batt_i_42];
            if (batt_text_eq(e.alias, alias)) {
                return i;
            }
        }
    }
    return batt_neg_i64(INT64_C(1));
}

static int64_t batt_m_codegen_Emitter_lookup_type_id(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text mod_alias, batt_text name) {
    if (batt_text_len(mod_alias) > INT64_C(0)) {
        int64_t mi = batt_m_codegen_Emitter_find_use_mod(arena, self, mod_alias);
        if (mi >= INT64_C(0)) {
            return batt_m_codegen_Emitter_find_type_in_ids(arena, self, _batt_slice_get_m_batt_lang__checker_ModuleInfo(self->prog.modules, mi, __FILE__, __LINE__).pub_type_ids, name);
        }
        int64_t ei = batt_m_codegen_Emitter_find_effect_idx(arena, self, mod_alias);
        if (ei >= INT64_C(0)) {
            return batt_m_codegen_Emitter_find_type_in_ids(arena, self, _batt_slice_get_m_batt_lang__checker_EffectInfo(self->prog.effects, ei, __FILE__, __LINE__).type_ids, name);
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
    if (self->cur_mod_idx >= INT64_C(0)) {
        int64_t lt = batt_m_codegen_Emitter_find_type_in_ids(arena, self, _batt_slice_get_m_batt_lang__checker_ModuleInfo(self->prog.modules, self->cur_mod_idx, __FILE__, __LINE__).all_type_ids, name);
        if (lt >= INT64_C(0)) {
            return lt;
        }
        return batt_m_codegen_Emitter_find_type_in_ids(arena, self, self->prog.platform_type_ids, name);
    }
    int64_t mt = batt_m_codegen_Emitter_find_type_in_ids(arena, self, self->prog.main_type_ids, name);
    if (mt >= INT64_C(0)) {
        return mt;
    }
    return batt_m_codegen_Emitter_find_type_in_ids(arena, self, self->prog.platform_type_ids, name);
}

static int64_t batt_m_codegen_Emitter_find_func_in_ids(batt_arena *, const batt_m_codegen_Emitter *self, batt_slice_i64 ids, batt_text name) {
    {
        batt_slice_i64 _batt_it_43 = ids;
        for (size_t _batt_i_43 = 0; _batt_i_43 < _batt_it_43.len; _batt_i_43++) {
            int64_t fid = _batt_it_43.ptr[_batt_i_43];
            batt_m_batt_lang__checker_FuncInfo fi = _batt_slice_get_m_batt_lang__checker_FuncInfo(self->prog.funcs, fid, __FILE__, __LINE__);
            if ((fi.recv_type_id < INT64_C(0)) && batt_text_eq(fi.name, name)) {
                return fid;
            }
        }
    }
    return batt_neg_i64(INT64_C(1));
}

static int64_t batt_m_codegen_Emitter_lookup_type_in_canon(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text canon_mod, batt_text name) {
    if (batt_text_len(canon_mod) > INT64_C(0)) {
        {
            batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_44 = self->prog.modules;
            for (size_t _batt_i_44 = 0; _batt_i_44 < _batt_it_44.len; _batt_i_44++) {
                batt_m_batt_lang__checker_ModuleInfo m = _batt_it_44.ptr[_batt_i_44];
                if (batt_text_eq(m.name, canon_mod)) {
                    return batt_m_codegen_Emitter_find_type_in_ids(arena, self, m.pub_type_ids, name);
                }
            }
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
    return batt_m_codegen_Emitter_find_type_in_ids(arena, self, self->prog.platform_type_ids, name);
}

static batt_m_batt_lang__checker_Type batt_m_codegen_Emitter_resolve_type_expr(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_TypeExpr te) {
    if ((batt_text_len(te.module_name) == INT64_C(0)) && (self->cur_mod_idx >= INT64_C(0))) {
        batt_slice_m_batt_lang__loader_TypeParamBind binds = _batt_slice_get_m_batt_lang__checker_ModuleInfo(self->prog.modules, self->cur_mod_idx, __FILE__, __LINE__).mod_ast.type_binds;
        {
            batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_45 = binds;
            for (size_t _batt_i_45 = 0; _batt_i_45 < _batt_it_45.len; _batt_i_45++) {
                batt_m_batt_lang__loader_TypeParamBind b = _batt_it_45.ptr[_batt_i_45];
                if (batt_text_eq(b.param_name, te.name)) {
                    int64_t tid = batt_m_codegen_Emitter_lookup_type_in_canon(arena, self, b.target_mod, b.target_type.name);
                    return (batt_m_batt_lang__checker_Type){ .is_ptr = (te.is_ptr || b.target_type.is_ptr), .is_slice = (te.is_slice || b.target_type.is_slice), .is_mut = (te.is_mut || b.target_type.is_mut), .type_id = tid };
                }
            }
        }
    }
    int64_t tid = batt_m_codegen_Emitter_lookup_type_id(arena, self, te.module_name, te.name);
    return (batt_m_batt_lang__checker_Type){ .is_ptr = te.is_ptr, .is_slice = te.is_slice, .is_mut = te.is_mut, .type_id = tid };
}

static batt_text batt_m_codegen_fn_type_helper_key(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t) {
    batt_text sk = _batt_slice_get_m_batt_lang__checker_NamedType(types, t.type_id, __FILE__, __LINE__).slice_key;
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

static bool batt_m_codegen_Emitter_is_platform_type_id(batt_arena *, const batt_m_codegen_Emitter *self, int64_t tid) {
    {
        batt_slice_i64 _batt_it_46 = self->prog.platform_type_ids;
        for (size_t _batt_i_46 = 0; _batt_i_46 < _batt_it_46.len; _batt_i_46++) {
            int64_t pid = _batt_it_46.ptr[_batt_i_46];
            if (pid == tid) {
                return true;
            }
        }
    }
    return false;
}

static void batt_m_codegen_Emitter_use_slice_op(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text op, batt_text macro_name, int64_t tid) {
    if ((tid <= INT64_C(3)) || batt_m_codegen_Emitter_is_platform_type_id(arena, self, tid)) {
        return;
    }
    {
        int64_t _batt_e_47 = self->slice_op_cnt;
        for (int64_t i = INT64_C(0); i < _batt_e_47; i++) {
            if ((_batt_mut_slice_get_m_codegen_SliceOpEntry(self->slice_op_helpers, i, __FILE__, __LINE__).type_id == tid) && batt_text_eq(_batt_mut_slice_get_m_codegen_SliceOpEntry(self->slice_op_helpers, i, __FILE__, __LINE__).op, op)) {
                return;
            }
        }
    }
    if (self->slice_op_cnt == (int64_t)self->slice_op_helpers.len) {
        int64_t nc = batt_mul_i64((int64_t)self->slice_op_helpers.len, INT64_C(2));
        batt_m_codegen_SliceOpEntry dummy = (batt_m_codegen_SliceOpEntry){ .op = BATT_TEXT(""), .macro_name = BATT_TEXT(""), .type_id = batt_neg_i64(INT64_C(1)) };
        batt_mut_slice_m_codegen_SliceOpEntry next = _batt_new_slice_fill_m_codegen_SliceOpEntry(arena, dummy, nc, __FILE__, __LINE__);
        {
            int64_t _batt_e_48 = self->slice_op_cnt;
            for (int64_t k = INT64_C(0); k < _batt_e_48; k++) {
                _batt_mut_slice_set_m_codegen_SliceOpEntry(next, k, _batt_mut_slice_get_m_codegen_SliceOpEntry(self->slice_op_helpers, k, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->slice_op_helpers = next;
    }
    _batt_mut_slice_set_m_codegen_SliceOpEntry(self->slice_op_helpers, self->slice_op_cnt, (batt_m_codegen_SliceOpEntry){ .op = op, .macro_name = macro_name, .type_id = tid }, __FILE__, __LINE__);
    self->slice_op_cnt = batt_add_i64(self->slice_op_cnt, INT64_C(1));
}

static batt_text batt_m_codegen_Emitter_register_embed_helper(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t asset_idx) {
    {
        batt_slice_i64 _batt_it_49 = batt_m_util__list__T_i64_List_slice(arena, self->embed_helpers);
        for (size_t _batt_i_49 = 0; _batt_i_49 < _batt_it_49.len; _batt_i_49++) {
            int64_t idx = _batt_it_49.ptr[_batt_i_49];
            if (idx == asset_idx) {
                return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_embed_"), batt_i64_to_text(arena, asset_idx) }, 2);
            }
        }
    }
    batt_m_util__list__T_i64_List_push(arena, self->embed_helpers, asset_idx);
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_embed_"), batt_i64_to_text(arena, asset_idx) }, 2);
}

static void batt_m_codegen_Emitter_emit_embed_helpers(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b) {
    batt_slice_i64 helpers = batt_m_util__list__T_i64_List_slice(arena, self->embed_helpers);
    if ((int64_t)helpers.len == INT64_C(0)) {
        return;
    }
    {
        batt_slice_i64 _batt_it_50 = helpers;
        for (size_t _batt_i_50 = 0; _batt_i_50 < _batt_it_50.len; _batt_i_50++) {
            int64_t idx = _batt_it_50.ptr[_batt_i_50];
            batt_text bundle_name = _batt_slice_get_m_batt_lang__loader_EmbedAsset(self->prog.embeds, idx, __FILE__, __LINE__).bundle_name;
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                BATT_TEXT("static const uint8_t _batt_embed_"),
                batt_i64_to_text(arena, idx),
                BATT_TEXT(
                    "[] = {\n"
                    "#embed \"embeds/"
                ),
                bundle_name,
                BATT_TEXT(
                    "\"\n"
                    "};"
                ),
            }, 5));
        }
    }
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
}

static void batt_m_codegen_Emitter_emit_slice_op_helpers(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b) {
    if (self->slice_op_cnt == INT64_C(0)) {
        return;
    }
    {
        int64_t _batt_e_51 = self->slice_op_cnt;
        for (int64_t i = INT64_C(0); i < _batt_e_51; i++) {
            batt_m_codegen_SliceOpEntry e = _batt_mut_slice_get_m_codegen_SliceOpEntry(self->slice_op_helpers, i, __FILE__, __LINE__);
            batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, e.type_id, __FILE__, __LINE__);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                BATT_TEXT("#ifndef _BATT_OP_"),
                e.op,
                BATT_TEXT("_"),
                nt.slice_key,
                BATT_TEXT(
                    "\n"
                    "#define _BATT_OP_"
                ),
                e.op,
                BATT_TEXT("_"),
                nt.slice_key,
                BATT_TEXT("\n"),
                e.macro_name,
                BATT_TEXT("("),
                nt.slice_key,
                BATT_TEXT(", "),
                nt.cname,
                BATT_TEXT(
                    ")\n"
                    "#endif"
                ),
            }, 15));
        }
    }
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
}

static batt_text batt_m_codegen_Emitter_register_new_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t) {
    batt_text key = batt_m_codegen_fn_type_helper_key(arena, self->prog.types, t);
    {
        int64_t _batt_e_52 = self->new_helper_cnt;
        for (int64_t i = INT64_C(0); i < _batt_e_52; i++) {
            if (batt_text_eq(_batt_mut_slice_get_m_codegen_HelperEntry(self->new_helpers, i, __FILE__, __LINE__).key, key)) {
                return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_"), key }, 2);
            }
        }
    }
    if (self->new_helper_cnt == (int64_t)self->new_helpers.len) {
        int64_t nc = batt_mul_i64((int64_t)self->new_helpers.len, INT64_C(2));
        batt_m_codegen_HelperEntry dummy = (batt_m_codegen_HelperEntry){ .key = BATT_TEXT(""), .typ = batt_m_codegen_fn_void_t(arena) };
        batt_mut_slice_m_codegen_HelperEntry next = _batt_new_slice_fill_m_codegen_HelperEntry(arena, dummy, nc, __FILE__, __LINE__);
        {
            int64_t _batt_e_53 = self->new_helper_cnt;
            for (int64_t k = INT64_C(0); k < _batt_e_53; k++) {
                _batt_mut_slice_set_m_codegen_HelperEntry(next, k, _batt_mut_slice_get_m_codegen_HelperEntry(self->new_helpers, k, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->new_helpers = next;
    }
    _batt_mut_slice_set_m_codegen_HelperEntry(self->new_helpers, self->new_helper_cnt, (batt_m_codegen_HelperEntry){ .key = key, .typ = t }, __FILE__, __LINE__);
    self->new_helper_cnt = batt_add_i64(self->new_helper_cnt, INT64_C(1));
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_"), key }, 2);
}

static bool batt_m_codegen_Emitter_is_external_opaque_ptr(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t) {
    if (!t.is_ptr || (t.type_id < INT64_C(0))) {
        return false;
    }
    int64_t u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, t.type_id, __FILE__, __LINE__);
    batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__);
    if (!nt.is_opaque) {
        return false;
    }
    if (self->cur_mod_idx < INT64_C(0)) {
        return true;
    }
    return !batt_text_eq(_batt_slice_get_m_batt_lang__checker_ModuleInfo(self->prog.modules, self->cur_mod_idx, __FILE__, __LINE__).name, nt.module_name);
}

static void batt_m_codegen_Emitter_ensure_keep_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t) {
    batt_text key = batt_m_codegen_fn_type_helper_key(arena, self->prog.types, t);
    {
        int64_t _batt_e_54 = self->keep_helper_cnt;
        for (int64_t i = INT64_C(0); i < _batt_e_54; i++) {
            if (batt_text_eq(_batt_mut_slice_get_m_codegen_HelperEntry(self->keep_helpers, i, __FILE__, __LINE__).key, key)) {
                return;
            }
        }
    }
    if (self->keep_helper_cnt == (int64_t)self->keep_helpers.len) {
        int64_t nc = batt_mul_i64((int64_t)self->keep_helpers.len, INT64_C(2));
        batt_m_codegen_HelperEntry dummy = (batt_m_codegen_HelperEntry){ .key = BATT_TEXT(""), .typ = batt_m_codegen_fn_void_t(arena) };
        batt_mut_slice_m_codegen_HelperEntry next = _batt_new_slice_fill_m_codegen_HelperEntry(arena, dummy, nc, __FILE__, __LINE__);
        {
            int64_t _batt_e_55 = self->keep_helper_cnt;
            for (int64_t k = INT64_C(0); k < _batt_e_55; k++) {
                _batt_mut_slice_set_m_codegen_HelperEntry(next, k, _batt_mut_slice_get_m_codegen_HelperEntry(self->keep_helpers, k, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->keep_helpers = next;
    }
    _batt_mut_slice_set_m_codegen_HelperEntry(self->keep_helpers, self->keep_helper_cnt, (batt_m_codegen_HelperEntry){ .key = key, .typ = t }, __FILE__, __LINE__);
    self->keep_helper_cnt = batt_add_i64(self->keep_helper_cnt, INT64_C(1));
    if (t.is_ptr || t.is_slice) {
        if (!batt_m_codegen_Emitter_is_external_opaque_ptr(arena, self, t)) {
            batt_m_codegen_Emitter_ensure_keep_helper(arena, self, batt_m_codegen_fn_val_t(arena, t.type_id));
        }
    } else if (t.type_id >= INT64_C(0)) {
        int64_t u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, t.type_id, __FILE__, __LINE__);
        batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__);
        if (nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) {
            {
                batt_slice_m_batt_lang__checker_FieldInfo _batt_it_56 = nt.fields;
                for (size_t _batt_i_56 = 0; _batt_i_56 < _batt_it_56.len; _batt_i_56++) {
                    batt_m_batt_lang__checker_FieldInfo f = _batt_it_56.ptr[_batt_i_56];
                    batt_m_codegen_Emitter_ensure_keep_helper(arena, self, f.typ);
                }
            }
        } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
            {
                batt_slice_m_batt_lang__checker_VariantInfo _batt_it_57 = nt.variants;
                for (size_t _batt_i_57 = 0; _batt_i_57 < _batt_it_57.len; _batt_i_57++) {
                    batt_m_batt_lang__checker_VariantInfo v = _batt_it_57.ptr[_batt_i_57];
                    if (v.has_payload) {
                        batt_m_codegen_Emitter_ensure_keep_helper(arena, self, v.payload);
                    }
                }
            }
        }
    }
}

static batt_text batt_m_codegen_Emitter_register_keep_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t) {
    batt_m_codegen_Emitter_ensure_keep_helper(arena, self, t);
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_keep_"), batt_m_codegen_fn_type_helper_key(arena, self->prog.types, t) }, 2);
}

static void batt_m_codegen_Emitter_emit_new_keep_helpers(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b) {
    {
        int64_t _batt_e_58 = self->new_helper_cnt;
        for (int64_t i = INT64_C(0); i < _batt_e_58; i++) {
            batt_m_codegen_HelperEntry h = _batt_mut_slice_get_m_codegen_HelperEntry(self->new_helpers, i, __FILE__, __LINE__);
            batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, h.typ);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                BATT_TEXT("static inline "),
                ct,
                BATT_TEXT(" *_batt_new_"),
                h.key,
                BATT_TEXT("(batt_arena *arena, "),
                batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                BATT_TEXT(
                    ") {\n"
                    "    "
                ),
                ct,
                BATT_TEXT(" *p = BATT_ARENA_NEW(arena, "),
                ct,
                BATT_TEXT(
                    ");\n"
                    "    *p = val;\n"
                    "    return p;\n"
                    "}"
                ),
            }, 11));
            batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
        }
    }
    {
        int64_t _batt_e_59 = self->keep_helper_cnt;
        for (int64_t f = INT64_C(0); f < _batt_e_59; f++) {
            batt_m_codegen_HelperEntry h = _batt_mut_slice_get_m_codegen_HelperEntry(self->keep_helpers, f, __FILE__, __LINE__);
            batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, h.typ);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static "), ct, BATT_TEXT(" _batt_keep_"), h.key, BATT_TEXT("(batt_arena *arena, batt_keep_map *map, "), batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")), BATT_TEXT(");") }, 7));
        }
    }
    if (self->keep_helper_cnt > INT64_C(0)) {
        batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    }
    {
        int64_t _batt_e_60 = self->keep_helper_cnt;
        for (int64_t k = INT64_C(0); k < _batt_e_60; k++) {
            batt_m_codegen_HelperEntry h = _batt_mut_slice_get_m_codegen_HelperEntry(self->keep_helpers, k, __FILE__, __LINE__);
            batt_m_batt_lang__checker_Type t = h.typ;
            batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, t);
            if (t.is_slice) {
                batt_m_batt_lang__checker_Type elem_t = batt_m_codegen_fn_val_t(arena, t.type_id);
                batt_text elem_ct = batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, elem_t);
                batt_text elem_key = batt_m_codegen_fn_type_helper_key(arena, self->prog.types, elem_t);
                batt_text ex_decl = BATT_TEXT("const void *existing");
                batt_text ex_cast = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("const "), elem_ct, BATT_TEXT(" *") }, 3);
                if (t.is_mut) {
                    ex_decl = BATT_TEXT("void *existing");
                    ex_cast = batt_text_join(arena, (const batt_text[]){ elem_ct, BATT_TEXT(" *") }, 2);
                }
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                    BATT_TEXT("static "),
                    ct,
                    BATT_TEXT(" _batt_keep_"),
                    h.key,
                    BATT_TEXT("(batt_arena *arena, batt_keep_map *map, "),
                    batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                    BATT_TEXT(
                        ") {\n"
                        "    if (val.len == 0 || !batt_arena_in_active_lane(arena, val.ptr)) { return val; }\n"
                        "    const batt_slice_span *sp = batt_arena_find_slice_span(arena, val.ptr);\n"
                        "    const "
                    ),
                    elem_ct,
                    BATT_TEXT(
                        " *base = val.ptr;\n"
                        "    size_t full_len = val.len;\n"
                        "    size_t off = 0;\n"
                        "    if (sp != nullptr) {\n"
                        "        base = (const "
                    ),
                    elem_ct,
                    BATT_TEXT(
                        " *)sp->base;\n"
                        "        full_len = sp->size / sizeof("
                    ),
                    elem_ct,
                    BATT_TEXT(
                        ");\n"
                        "        off = (size_t)(val.ptr - base);\n"
                        "    }\n"
                        "    "
                    ),
                    ex_decl,
                    BATT_TEXT(
                        " = batt_keep_map_get(map, base, full_len);\n"
                        "    if (existing != nullptr) { return ("
                    ),
                    ct,
                    BATT_TEXT("){ .ptr = ("),
                    ex_cast,
                    BATT_TEXT(
                        ")existing + off, .len = val.len }; }\n"
                        "    "
                    ),
                    elem_ct,
                    BATT_TEXT(" *p = ("),
                    elem_ct,
                    BATT_TEXT(" *)batt_arena_keep_alloc(arena, full_len * sizeof("),
                    elem_ct,
                    BATT_TEXT("), alignof("),
                    elem_ct,
                    BATT_TEXT(
                        "));\n"
                        "    batt_arena_record_keep_slice_span(arena, p, full_len * sizeof("
                    ),
                    elem_ct,
                    BATT_TEXT(
                        "));\n"
                        "    batt_keep_map_put(arena, map, base, full_len, p);\n"
                        "    for (size_t i = 0; i < full_len; i++) {\n"
                        "        p[i] = _batt_keep_"
                    ),
                    elem_key,
                    BATT_TEXT(
                        "(arena, map, base[i]);\n"
                        "    }\n"
                        "    return ("
                    ),
                    ct,
                    BATT_TEXT("){ .ptr = p + off, .len = val.len };"),
                }, 33));
            } else if (t.is_ptr) {
                if (batt_m_codegen_Emitter_is_external_opaque_ptr(arena, self, t)) {
                    int64_t u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, t.type_id, __FILE__, __LINE__);
                    batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__);
                    batt_text kfn = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_keep_ro_"), nt.cname }, 2);
                    if (t.is_mut) {
                        kfn = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_keep_mut_"), nt.cname }, 2);
                    }
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("static "),
                        ct,
                        BATT_TEXT(" _batt_keep_"),
                        h.key,
                        BATT_TEXT("(batt_arena *arena, batt_keep_map *map, "),
                        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                        BATT_TEXT(
                            ") {\n"
                            "    return "
                        ),
                        kfn,
                        BATT_TEXT("(arena, map, val);"),
                    }, 9));
                } else {
                    batt_m_batt_lang__checker_Type elem_t = batt_m_codegen_fn_val_t(arena, t.type_id);
                    batt_text elem_ct = batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, elem_t);
                    batt_text elem_key = batt_m_codegen_fn_type_helper_key(arena, self->prog.types, elem_t);
                    batt_text ex_decl = BATT_TEXT("const void *existing");
                    if (t.is_mut) {
                        ex_decl = BATT_TEXT("void *existing");
                    }
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("static "),
                        ct,
                        BATT_TEXT(" _batt_keep_"),
                        h.key,
                        BATT_TEXT("(batt_arena *arena, batt_keep_map *map, "),
                        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                        BATT_TEXT(
                            ") {\n"
                            "    if (!batt_arena_in_active_lane(arena, val)) { return val; }\n"
                            "    "
                        ),
                        ex_decl,
                        BATT_TEXT(
                            " = batt_keep_map_get(map, val, 0);\n"
                            "    if (existing != nullptr) { return ("
                        ),
                        ct,
                        BATT_TEXT(
                            ")existing; }\n"
                            "    "
                        ),
                        elem_ct,
                        BATT_TEXT(" *p = BATT_ARENA_KEEP_NEW(arena, "),
                        elem_ct,
                        BATT_TEXT(
                            ");\n"
                            "    batt_keep_map_put(arena, map, val, 0, p);\n"
                            "    *p = _batt_keep_"
                        ),
                        elem_key,
                        BATT_TEXT(
                            "(arena, map, *val);\n"
                            "    return p;"
                        ),
                    }, 17));
                }
            } else {
                int64_t u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, t.type_id, __FILE__, __LINE__);
                batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__);
                if (nt.kind == batt_m_batt_lang__checker_TypeKind_Text) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("static "),
                        ct,
                        BATT_TEXT(" _batt_keep_"),
                        h.key,
                        BATT_TEXT("(batt_arena *arena, batt_keep_map *map, "),
                        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                        BATT_TEXT(
                            ") {\n"
                            "    return batt_arena_keep_text_mapped(arena, map, val);"
                        ),
                    }, 7));
                } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) {
                    batt_text arena_p = BATT_TEXT("batt_arena *, batt_keep_map *");
                    if ((int64_t)nt.fields.len > INT64_C(0)) {
                        arena_p = BATT_TEXT("batt_arena *arena, batt_keep_map *map");
                    }
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("static "),
                        ct,
                        BATT_TEXT(" _batt_keep_"),
                        h.key,
                        BATT_TEXT("("),
                        arena_p,
                        BATT_TEXT(", "),
                        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                        BATT_TEXT(
                            ") {\n"
                            "    return ("
                        ),
                        ct,
                        BATT_TEXT("){"),
                    }, 11));
                    {
                        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_61 = nt.fields;
                        for (size_t _batt_i_61 = 0; _batt_i_61 < _batt_it_61.len; _batt_i_61++) {
                            batt_m_batt_lang__checker_FieldInfo f = _batt_it_61.ptr[_batt_i_61];
                            batt_text fkey = batt_m_codegen_fn_type_helper_key(arena, self->prog.types, f.typ);
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("        ."), f.name, BATT_TEXT(" = _batt_keep_"), fkey, BATT_TEXT("(arena, map, val."), f.name, BATT_TEXT("),") }, 7));
                        }
                    }
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    };"));
                } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
                    if (!batt_m_codegen_fn_has_any_payload(arena, nt)) {
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                            BATT_TEXT("static "),
                            ct,
                            BATT_TEXT(" _batt_keep_"),
                            h.key,
                            BATT_TEXT("(batt_arena *, batt_keep_map *, "),
                            batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                            BATT_TEXT(
                                ") {\n"
                                "    return val;"
                            ),
                        }, 7));
                    } else {
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                            BATT_TEXT("static "),
                            ct,
                            BATT_TEXT(" _batt_keep_"),
                            h.key,
                            BATT_TEXT("(batt_arena *arena, batt_keep_map *map, "),
                            batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                            BATT_TEXT(
                                ") {\n"
                                "    switch (val.tag) {"
                            ),
                        }, 7));
                        {
                            batt_slice_m_batt_lang__checker_VariantInfo _batt_it_62 = nt.variants;
                            for (size_t _batt_i_62 = 0; _batt_i_62 < _batt_it_62.len; _batt_i_62++) {
                                batt_m_batt_lang__checker_VariantInfo v = _batt_it_62.ptr[_batt_i_62];
                                if (v.has_payload) {
                                    batt_text pkey = batt_m_codegen_fn_type_helper_key(arena, self->prog.types, v.payload);
                                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                                        BATT_TEXT("    case "),
                                        nt.cname,
                                        BATT_TEXT("_tag_"),
                                        v.name,
                                        BATT_TEXT(
                                            ":\n"
                                            "        val.data."
                                        ),
                                        v.name,
                                        BATT_TEXT(" = _batt_keep_"),
                                        pkey,
                                        BATT_TEXT("(arena, map, val.data."),
                                        v.name,
                                        BATT_TEXT(
                                            ");\n"
                                            "        break;"
                                        ),
                                    }, 11));
                                }
                            }
                        }
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(
                            "    default: break;\n"
                            "    }\n"
                            "    return val;"
                        ));
                    }
                } else {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("static "),
                        ct,
                        BATT_TEXT(" _batt_keep_"),
                        h.key,
                        BATT_TEXT("(batt_arena *, batt_keep_map *, "),
                        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                        BATT_TEXT(
                            ") {\n"
                            "    return val;"
                        ),
                    }, 7));
                }
            }
            batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}\n"));
        }
    }
}

static void batt_m_codegen_Emitter_ensure_inspect_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t) {
    batt_text key = batt_m_codegen_fn_type_helper_key(arena, self->prog.types, t);
    {
        int64_t _batt_e_63 = self->inspect_helper_cnt;
        for (int64_t i = INT64_C(0); i < _batt_e_63; i++) {
            if (batt_text_eq(_batt_mut_slice_get_m_codegen_HelperEntry(self->inspect_helpers, i, __FILE__, __LINE__).key, key)) {
                return;
            }
        }
    }
    if (self->inspect_helper_cnt == (int64_t)self->inspect_helpers.len) {
        int64_t nc = batt_mul_i64((int64_t)self->inspect_helpers.len, INT64_C(2));
        batt_m_codegen_HelperEntry dummy = (batt_m_codegen_HelperEntry){ .key = BATT_TEXT(""), .typ = batt_m_codegen_fn_void_t(arena) };
        batt_mut_slice_m_codegen_HelperEntry next = _batt_new_slice_fill_m_codegen_HelperEntry(arena, dummy, nc, __FILE__, __LINE__);
        {
            int64_t _batt_e_64 = self->inspect_helper_cnt;
            for (int64_t k = INT64_C(0); k < _batt_e_64; k++) {
                _batt_mut_slice_set_m_codegen_HelperEntry(next, k, _batt_mut_slice_get_m_codegen_HelperEntry(self->inspect_helpers, k, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->inspect_helpers = next;
    }
    _batt_mut_slice_set_m_codegen_HelperEntry(self->inspect_helpers, self->inspect_helper_cnt, (batt_m_codegen_HelperEntry){ .key = key, .typ = t }, __FILE__, __LINE__);
    self->inspect_helper_cnt = batt_add_i64(self->inspect_helper_cnt, INT64_C(1));
    if (t.is_slice) {
        batt_m_codegen_Emitter_ensure_inspect_helper(arena, self, batt_m_codegen_fn_val_t(arena, t.type_id));
    } else if (t.is_ptr) {
        int64_t u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, t.type_id, __FILE__, __LINE__);
        batt_m_batt_lang__checker_TypeKind knd = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__).kind;
        if ((knd != batt_m_batt_lang__checker_TypeKind_Effect) && !batt_m_codegen_Emitter_is_external_opaque_ptr(arena, self, t)) {
            batt_m_codegen_Emitter_ensure_inspect_helper(arena, self, batt_m_codegen_fn_val_t(arena, t.type_id));
        }
    } else if (t.type_id >= INT64_C(0)) {
        int64_t u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, t.type_id, __FILE__, __LINE__);
        batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__);
        if (nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) {
            {
                batt_slice_m_batt_lang__checker_FieldInfo _batt_it_65 = nt.fields;
                for (size_t _batt_i_65 = 0; _batt_i_65 < _batt_it_65.len; _batt_i_65++) {
                    batt_m_batt_lang__checker_FieldInfo f = _batt_it_65.ptr[_batt_i_65];
                    batt_m_codegen_Emitter_ensure_inspect_helper(arena, self, f.typ);
                }
            }
        } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
            {
                batt_slice_m_batt_lang__checker_VariantInfo _batt_it_66 = nt.variants;
                for (size_t _batt_i_66 = 0; _batt_i_66 < _batt_it_66.len; _batt_i_66++) {
                    batt_m_batt_lang__checker_VariantInfo v = _batt_it_66.ptr[_batt_i_66];
                    if (v.has_payload) {
                        batt_m_codegen_Emitter_ensure_inspect_helper(arena, self, v.payload);
                    }
                }
            }
        }
    }
}

static batt_text batt_m_codegen_Emitter_register_inspect_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t) {
    batt_m_codegen_Emitter_ensure_inspect_helper(arena, self, t);
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_inspect_"), batt_m_codegen_fn_type_helper_key(arena, self->prog.types, t) }, 2);
}

static void batt_m_codegen_Emitter_emit_inspect_helpers(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b) {
    if (self->inspect_helper_cnt == INT64_C(0)) {
        return;
    }
    {
        int64_t _batt_e_67 = self->inspect_helper_cnt;
        for (int64_t f = INT64_C(0); f < _batt_e_67; f++) {
            batt_m_codegen_HelperEntry h = _batt_mut_slice_get_m_codegen_HelperEntry(self->inspect_helpers, f, __FILE__, __LINE__);
            batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, h.typ);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static batt_text _batt_inspect_"), h.key, BATT_TEXT("(batt_arena *arena, "), batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")), BATT_TEXT(");") }, 5));
        }
    }
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    {
        int64_t _batt_e_68 = self->inspect_helper_cnt;
        for (int64_t k = INT64_C(0); k < _batt_e_68; k++) {
            batt_m_codegen_HelperEntry h = _batt_mut_slice_get_m_codegen_HelperEntry(self->inspect_helpers, k, __FILE__, __LINE__);
            batt_m_batt_lang__checker_Type t = h.typ;
            batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, t);
            if (t.is_slice) {
                batt_m_batt_lang__checker_Type elem_t = batt_m_codegen_fn_val_t(arena, t.type_id);
                batt_text elem_key = batt_m_codegen_fn_type_helper_key(arena, self->prog.types, elem_t);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                    BATT_TEXT("static batt_text _batt_inspect_"),
                    h.key,
                    BATT_TEXT("(batt_arena *arena, "),
                    batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                    BATT_TEXT(
                        ") {\n"
                        "    if (val.len == 0) { return BATT_TEXT(\"[]\"); }\n"
                        "    size_t n = val.len * 2 + 1;\n"
                        "    batt_text *items = (batt_text *)batt_arena_alloc(arena, n * sizeof(batt_text), alignof(batt_text));\n"
                        "    size_t pos = 0;\n"
                        "    items[pos++] = BATT_TEXT(\"[\");\n"
                        "    for (size_t i = 0; i < val.len; i++) {\n"
                        "        if (i > 0) { items[pos++] = BATT_TEXT(\", \"); }\n"
                        "        items[pos++] = _batt_inspect_"
                    ),
                    elem_key,
                    BATT_TEXT(
                        "(arena, val.ptr[i]);\n"
                        "    }\n"
                        "    items[pos++] = BATT_TEXT(\"]\");\n"
                        "    return batt_text_join(arena, items, pos);"
                    ),
                }, 7));
            } else if (t.is_ptr) {
                int64_t u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, t.type_id, __FILE__, __LINE__);
                batt_m_batt_lang__checker_TypeKind knd = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__).kind;
                if ((knd == batt_m_batt_lang__checker_TypeKind_Effect) || batt_m_codegen_Emitter_is_external_opaque_ptr(arena, self, t)) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("static batt_text _batt_inspect_"),
                        h.key,
                        BATT_TEXT("(batt_arena *, "),
                        ct,
                        BATT_TEXT(
                            ") {\n"
                            "    return BATT_TEXT(\"<opaque>\");"
                        ),
                    }, 5));
                } else {
                    batt_text elem_key = batt_m_codegen_fn_type_helper_key(arena, self->prog.types, batt_m_codegen_fn_val_t(arena, t.type_id));
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("static batt_text _batt_inspect_"),
                        h.key,
                        BATT_TEXT("(batt_arena *arena, "),
                        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                        BATT_TEXT(
                            ") {\n"
                            "    return _batt_inspect_"
                        ),
                        elem_key,
                        BATT_TEXT("(arena, *val);"),
                    }, 7));
                }
            } else {
                int64_t u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, t.type_id, __FILE__, __LINE__);
                batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__);
                if (nt.kind == batt_m_batt_lang__checker_TypeKind_Bool) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("static batt_text _batt_inspect_"),
                        h.key,
                        BATT_TEXT("(batt_arena *, "),
                        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                        BATT_TEXT(
                            ") {\n"
                            "    return batt_bool_to_text(val);"
                        ),
                    }, 5));
                } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_U8) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("static batt_text _batt_inspect_"),
                        h.key,
                        BATT_TEXT("(batt_arena *arena, "),
                        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                        BATT_TEXT(
                            ") {\n"
                            "    return batt_u8_to_text(arena, val);"
                        ),
                    }, 5));
                } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_I64) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("static batt_text _batt_inspect_"),
                        h.key,
                        BATT_TEXT("(batt_arena *arena, "),
                        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                        BATT_TEXT(
                            ") {\n"
                            "    return batt_i64_to_text(arena, val);"
                        ),
                    }, 5));
                } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_Text) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("static batt_text _batt_inspect_"),
                        h.key,
                        BATT_TEXT("(batt_arena *arena, "),
                        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                        BATT_TEXT(
                            ") {\n"
                            "    return batt_inspect_text(arena, val);"
                        ),
                    }, 5));
                } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("static batt_text _batt_inspect_"),
                        h.key,
                        BATT_TEXT("(batt_arena *, "),
                        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                        BATT_TEXT(
                            ") {\n"
                            "    switch (val) {"
                        ),
                    }, 5));
                    {
                        batt_slice_m_batt_lang__checker_EnumValueInfo _batt_it_69 = nt.enum_values;
                        for (size_t _batt_i_69 = 0; _batt_i_69 < _batt_it_69.len; _batt_i_69++) {
                            batt_m_batt_lang__checker_EnumValueInfo ev = _batt_it_69.ptr[_batt_i_69];
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    case "), nt.cname, BATT_TEXT("_"), ev.name, BATT_TEXT(": return BATT_TEXT(\""), nt.name, BATT_TEXT("."), ev.name, BATT_TEXT("\");") }, 9));
                        }
                    }
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("    default: return BATT_TEXT(\""),
                        nt.name,
                        BATT_TEXT(
                            ".?\");\n"
                            "    }"
                        ),
                    }, 3));
                } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) {
                    if ((int64_t)nt.fields.len == INT64_C(0)) {
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                            BATT_TEXT("static batt_text _batt_inspect_"),
                            h.key,
                            BATT_TEXT("(batt_arena *, "),
                            ct,
                            BATT_TEXT(
                                ") {\n"
                                "    return BATT_TEXT(\""
                            ),
                            nt.name,
                            BATT_TEXT(" {}\");"),
                        }, 7));
                    } else {
                        int64_t part_cnt = batt_add_i64(batt_mul_i64((int64_t)nt.fields.len, INT64_C(2)), INT64_C(1));
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                            BATT_TEXT("static batt_text _batt_inspect_"),
                            h.key,
                            BATT_TEXT("(batt_arena *arena, "),
                            batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                            BATT_TEXT(
                                ") {\n"
                                "    const batt_text parts[] = {"
                            ),
                        }, 5));
                        {
                            batt_slice_m_batt_lang__checker_FieldInfo _batt_it_70 = nt.fields;
                            for (size_t _batt_i_70 = 0; _batt_i_70 < _batt_it_70.len; _batt_i_70++) {
                                int64_t fi = (int64_t)_batt_i_70;
                                batt_m_batt_lang__checker_FieldInfo f = _batt_it_70.ptr[_batt_i_70];
                                batt_text fkey = batt_m_codegen_fn_type_helper_key(arena, self->prog.types, f.typ);
                                batt_text prefix = BATT_TEXT(", ");
                                if (fi == INT64_C(0)) {
                                    prefix = batt_text_join(arena, (const batt_text[]){ nt.name, BATT_TEXT(" { ") }, 2);
                                }
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                                    BATT_TEXT("        BATT_TEXT(\""),
                                    prefix,
                                    f.name,
                                    BATT_TEXT(
                                        ": \"),\n"
                                        "        _batt_inspect_"
                                    ),
                                    fkey,
                                    BATT_TEXT("(arena, val."),
                                    f.name,
                                    BATT_TEXT("),"),
                                }, 8));
                            }
                        }
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                            BATT_TEXT(
                                "        BATT_TEXT(\" }\"),\n"
                                "    };\n"
                                "    return batt_text_join(arena, parts, "
                            ),
                            batt_i64_to_text(arena, part_cnt),
                            BATT_TEXT(");"),
                        }, 3));
                    }
                } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
                    batt_text arena_p = BATT_TEXT("batt_arena *");
                    if (batt_m_codegen_fn_has_any_payload(arena, nt)) {
                        arena_p = BATT_TEXT("batt_arena *arena");
                    }
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("static batt_text _batt_inspect_"),
                        h.key,
                        BATT_TEXT("("),
                        arena_p,
                        BATT_TEXT(", "),
                        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                        BATT_TEXT(
                            ") {\n"
                            "    switch (val.tag) {"
                        ),
                    }, 7));
                    {
                        batt_slice_m_batt_lang__checker_VariantInfo _batt_it_71 = nt.variants;
                        for (size_t _batt_i_71 = 0; _batt_i_71 < _batt_it_71.len; _batt_i_71++) {
                            batt_m_batt_lang__checker_VariantInfo v = _batt_it_71.ptr[_batt_i_71];
                            if (!v.has_payload) {
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    case "), nt.cname, BATT_TEXT("_tag_"), v.name, BATT_TEXT(": return BATT_TEXT(\""), nt.name, BATT_TEXT("."), v.name, BATT_TEXT("\");") }, 9));
                            } else {
                                batt_text pkey = batt_m_codegen_fn_type_helper_key(arena, self->prog.types, v.payload);
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                                    BATT_TEXT("    case "),
                                    nt.cname,
                                    BATT_TEXT("_tag_"),
                                    v.name,
                                    BATT_TEXT(
                                        ": {\n"
                                        "        const batt_text parts[3] = { BATT_TEXT(\""
                                    ),
                                    nt.name,
                                    BATT_TEXT("."),
                                    v.name,
                                    BATT_TEXT("(\"), _batt_inspect_"),
                                    pkey,
                                    BATT_TEXT("(arena, val.data."),
                                    v.name,
                                    BATT_TEXT(
                                        "), BATT_TEXT(\")\") };\n"
                                        "        return batt_text_join(arena, parts, 3);\n"
                                        "    }"
                                    ),
                                }, 13));
                            }
                        }
                    }
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("    default: return BATT_TEXT(\""),
                        nt.name,
                        BATT_TEXT(
                            ".?\");\n"
                            "    }"
                        ),
                    }, 3));
                } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_FnShape) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("static batt_text _batt_inspect_"),
                        h.key,
                        BATT_TEXT("(batt_arena *, "),
                        ct,
                        BATT_TEXT(
                            ") {\n"
                            "    return BATT_TEXT(\"<fn>\");"
                        ),
                    }, 5));
                } else {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("static batt_text _batt_inspect_"),
                        h.key,
                        BATT_TEXT("(batt_arena *, "),
                        ct,
                        BATT_TEXT(
                            ") {\n"
                            "    return BATT_TEXT(\"<opaque>\");"
                        ),
                    }, 5));
                }
            }
            batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}\n"));
        }
    }
}

static void batt_m_codegen_fn_emit_named_type_group(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__checker_NamedType types, batt_slice_i64 ids) {
    if ((int64_t)ids.len == INT64_C(0)) {
        return;
    }
    {
        batt_slice_i64 _batt_it_72 = ids;
        for (size_t _batt_i_72 = 0; _batt_i_72 < _batt_it_72.len; _batt_i_72++) {
            int64_t tid = _batt_it_72.ptr[_batt_i_72];
            batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(types, tid, __FILE__, __LINE__);
            if (nt.kind == batt_m_batt_lang__checker_TypeKind_Refined) {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("typedef "), _batt_slice_get_m_batt_lang__checker_NamedType(types, nt.base_id, __FILE__, __LINE__).cname, BATT_TEXT(" "), nt.cname, BATT_TEXT(";") }, 5));
            } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("typedef enum "), nt.cname, BATT_TEXT(" : int32_t {") }, 3));
                {
                    batt_slice_m_batt_lang__checker_EnumValueInfo _batt_it_73 = nt.enum_values;
                    for (size_t _batt_i_73 = 0; _batt_i_73 < _batt_it_73.len; _batt_i_73++) {
                        batt_m_batt_lang__checker_EnumValueInfo ev = _batt_it_73.ptr[_batt_i_73];
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), nt.cname, BATT_TEXT("_"), ev.name, BATT_TEXT(" = "), batt_i64_to_text(arena, ev.value), BATT_TEXT(",") }, 7));
                    }
                }
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("} "), nt.cname, BATT_TEXT(";") }, 3));
            } else if ((nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) || (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("typedef struct "), nt.cname, BATT_TEXT(" "), nt.cname, BATT_TEXT(";") }, 5));
            }
        }
    }
    {
        batt_slice_i64 _batt_it_74 = ids;
        for (size_t _batt_i_74 = 0; _batt_i_74 < _batt_it_74.len; _batt_i_74++) {
            int64_t tid = _batt_it_74.ptr[_batt_i_74];
            batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(types, tid, __FILE__, __LINE__);
            if ((((nt.kind == batt_m_batt_lang__checker_TypeKind_Refined) || (nt.kind == batt_m_batt_lang__checker_TypeKind_IntEnum)) || (nt.kind == batt_m_batt_lang__checker_TypeKind_Struct)) || (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("BATT_DECLARE_SLICE("), nt.slice_key, BATT_TEXT(", "), nt.cname, BATT_TEXT(")") }, 5));
            }
        }
    }
    batt_mut_slice_bool emitted_fn = _batt_new_slice_fill_bool(arena, false, (int64_t)types.len, __FILE__, __LINE__);
    bool fn_progress = true;
    while (fn_progress) {
        fn_progress = false;
        {
            batt_slice_i64 _batt_it_75 = ids;
            for (size_t _batt_i_75 = 0; _batt_i_75 < _batt_it_75.len; _batt_i_75++) {
                int64_t tid = _batt_it_75.ptr[_batt_i_75];
                if (!_batt_mut_slice_get_bool(emitted_fn, tid, __FILE__, __LINE__) && (_batt_slice_get_m_batt_lang__checker_NamedType(types, tid, __FILE__, __LINE__).kind == batt_m_batt_lang__checker_TypeKind_FnShape)) {
                    batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(types, tid, __FILE__, __LINE__);
                    bool ready = true;
                    {
                        batt_slice_m_batt_lang__checker_Type _batt_it_76 = nt.fn_sig.effect_params;
                        for (size_t _batt_i_76 = 0; _batt_i_76 < _batt_it_76.len; _batt_i_76++) {
                            batt_m_batt_lang__checker_Type ep = _batt_it_76.ptr[_batt_i_76];
                            if (((ep.type_id >= INT64_C(0)) && (_batt_slice_get_m_batt_lang__checker_NamedType(types, ep.type_id, __FILE__, __LINE__).kind == batt_m_batt_lang__checker_TypeKind_FnShape)) && !_batt_mut_slice_get_bool(emitted_fn, ep.type_id, __FILE__, __LINE__)) {
                                {
                                    batt_slice_i64 _batt_it_77 = ids;
                                    for (size_t _batt_i_77 = 0; _batt_i_77 < _batt_it_77.len; _batt_i_77++) {
                                        int64_t gid = _batt_it_77.ptr[_batt_i_77];
                                        if (gid == ep.type_id) {
                                            ready = false;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    {
                        batt_slice_m_batt_lang__checker_Type _batt_it_78 = nt.fn_sig.pure_params;
                        for (size_t _batt_i_78 = 0; _batt_i_78 < _batt_it_78.len; _batt_i_78++) {
                            batt_m_batt_lang__checker_Type pp = _batt_it_78.ptr[_batt_i_78];
                            if (((pp.type_id >= INT64_C(0)) && (_batt_slice_get_m_batt_lang__checker_NamedType(types, pp.type_id, __FILE__, __LINE__).kind == batt_m_batt_lang__checker_TypeKind_FnShape)) && !_batt_mut_slice_get_bool(emitted_fn, pp.type_id, __FILE__, __LINE__)) {
                                {
                                    batt_slice_i64 _batt_it_79 = ids;
                                    for (size_t _batt_i_79 = 0; _batt_i_79 < _batt_it_79.len; _batt_i_79++) {
                                        int64_t gid = _batt_it_79.ptr[_batt_i_79];
                                        if (gid == pp.type_id) {
                                            ready = false;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if (((nt.fn_sig.has_return && (nt.fn_sig.return_type.type_id >= INT64_C(0))) && (_batt_slice_get_m_batt_lang__checker_NamedType(types, nt.fn_sig.return_type.type_id, __FILE__, __LINE__).kind == batt_m_batt_lang__checker_TypeKind_FnShape)) && !_batt_mut_slice_get_bool(emitted_fn, nt.fn_sig.return_type.type_id, __FILE__, __LINE__)) {
                        {
                            batt_slice_i64 _batt_it_80 = ids;
                            for (size_t _batt_i_80 = 0; _batt_i_80 < _batt_it_80.len; _batt_i_80++) {
                                int64_t gid = _batt_it_80.ptr[_batt_i_80];
                                if (gid == nt.fn_sig.return_type.type_id) {
                                    ready = false;
                                    break;
                                }
                            }
                        }
                    }
                    if (ready) {
                        batt_m_util__strbuf_StrBuf *pb = batt_m_util__strbuf_make(arena);
                        batt_m_util__strbuf_StrBuf_push_text(arena, pb, BATT_TEXT("batt_arena *"));
                        {
                            batt_slice_m_batt_lang__checker_Type _batt_it_81 = nt.fn_sig.effect_params;
                            for (size_t _batt_i_81 = 0; _batt_i_81 < _batt_it_81.len; _batt_i_81++) {
                                batt_m_batt_lang__checker_Type ep = _batt_it_81.ptr[_batt_i_81];
                                batt_m_util__strbuf_StrBuf_push_text(arena, pb, BATT_TEXT(", "));
                                batt_m_util__strbuf_StrBuf_push_text(arena, pb, batt_m_codegen_fn_c_resolved_type(arena, types, ep));
                            }
                        }
                        {
                            batt_slice_m_batt_lang__checker_Type _batt_it_82 = nt.fn_sig.pure_params;
                            for (size_t _batt_i_82 = 0; _batt_i_82 < _batt_it_82.len; _batt_i_82++) {
                                batt_m_batt_lang__checker_Type pp = _batt_it_82.ptr[_batt_i_82];
                                batt_m_util__strbuf_StrBuf_push_text(arena, pb, BATT_TEXT(", "));
                                batt_m_util__strbuf_StrBuf_push_text(arena, pb, batt_m_codegen_fn_c_resolved_type(arena, types, pp));
                            }
                        }
                        batt_text ret_c = batt_m_codegen_fn_c_resolved_return_type(arena, types, nt.fn_sig);
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("typedef "), ret_c, BATT_TEXT(" (*"), nt.cname, BATT_TEXT(")("), batt_m_util__strbuf_StrBuf_to_text(arena, pb), BATT_TEXT(");") }, 7));
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("BATT_DECLARE_SLICE("), nt.slice_key, BATT_TEXT(", "), nt.cname, BATT_TEXT(")") }, 5));
                        _batt_mut_slice_set_bool(emitted_fn, tid, true, __FILE__, __LINE__);
                        fn_progress = true;
                    }
                }
            }
        }
    }
    batt_mut_slice_bool emitted = _batt_new_slice_fill_bool(arena, false, (int64_t)types.len, __FILE__, __LINE__);
    bool progress = true;
    while (progress) {
        progress = false;
        {
            batt_slice_i64 _batt_it_83 = ids;
            for (size_t _batt_i_83 = 0; _batt_i_83 < _batt_it_83.len; _batt_i_83++) {
                int64_t tid = _batt_it_83.ptr[_batt_i_83];
                if (!_batt_mut_slice_get_bool(emitted, tid, __FILE__, __LINE__)) {
                    batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(types, tid, __FILE__, __LINE__);
                    if (nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) {
                        bool ready = true;
                        {
                            batt_slice_m_batt_lang__checker_FieldInfo _batt_it_84 = nt.fields;
                            for (size_t _batt_i_84 = 0; _batt_i_84 < _batt_it_84.len; _batt_i_84++) {
                                batt_m_batt_lang__checker_FieldInfo f = _batt_it_84.ptr[_batt_i_84];
                                batt_m_batt_lang__checker_Type ft = f.typ;
                                if ((!ft.is_ptr && !ft.is_slice) && (ft.type_id >= INT64_C(0))) {
                                    int64_t dep = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, types, ft.type_id, __FILE__, __LINE__);
                                    batt_m_batt_lang__checker_TypeKind dk = _batt_slice_get_m_batt_lang__checker_NamedType(types, dep, __FILE__, __LINE__).kind;
                                    if (((dk == batt_m_batt_lang__checker_TypeKind_Struct) || (dk == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) && !_batt_mut_slice_get_bool(emitted, dep, __FILE__, __LINE__)) {
                                        bool in_grp = false;
                                        {
                                            batt_slice_i64 _batt_it_85 = ids;
                                            for (size_t _batt_i_85 = 0; _batt_i_85 < _batt_it_85.len; _batt_i_85++) {
                                                int64_t gid = _batt_it_85.ptr[_batt_i_85];
                                                if (gid == dep) {
                                                    in_grp = true;
                                                    break;
                                                }
                                            }
                                        }
                                        if (in_grp) {
                                            ready = false;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                        if (ready) {
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("struct "), nt.cname, BATT_TEXT(" {") }, 3));
                            {
                                batt_slice_m_batt_lang__checker_FieldInfo _batt_it_86 = nt.fields;
                                for (size_t _batt_i_86 = 0; _batt_i_86 < _batt_it_86.len; _batt_i_86++) {
                                    batt_m_batt_lang__checker_FieldInfo f = _batt_it_86.ptr[_batt_i_86];
                                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), batt_m_codegen_fn_fmt_param_decl(arena, batt_m_codegen_fn_c_resolved_type(arena, types, f.typ), f.name), BATT_TEXT(";") }, 3));
                                }
                            }
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("};"));
                            _batt_mut_slice_set_bool(emitted, tid, true, __FILE__, __LINE__);
                            progress = true;
                        }
                    } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
                        bool ready = true;
                        {
                            batt_slice_m_batt_lang__checker_VariantInfo _batt_it_87 = nt.variants;
                            for (size_t _batt_i_87 = 0; _batt_i_87 < _batt_it_87.len; _batt_i_87++) {
                                batt_m_batt_lang__checker_VariantInfo v = _batt_it_87.ptr[_batt_i_87];
                                if (((v.has_payload && !v.payload.is_ptr) && !v.payload.is_slice) && (v.payload.type_id >= INT64_C(0))) {
                                    int64_t dep = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, types, v.payload.type_id, __FILE__, __LINE__);
                                    batt_m_batt_lang__checker_TypeKind dk = _batt_slice_get_m_batt_lang__checker_NamedType(types, dep, __FILE__, __LINE__).kind;
                                    if (((dk == batt_m_batt_lang__checker_TypeKind_Struct) || (dk == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) && !_batt_mut_slice_get_bool(emitted, dep, __FILE__, __LINE__)) {
                                        bool in_grp = false;
                                        {
                                            batt_slice_i64 _batt_it_88 = ids;
                                            for (size_t _batt_i_88 = 0; _batt_i_88 < _batt_it_88.len; _batt_i_88++) {
                                                int64_t gid = _batt_it_88.ptr[_batt_i_88];
                                                if (gid == dep) {
                                                    in_grp = true;
                                                    break;
                                                }
                                            }
                                        }
                                        if (in_grp) {
                                            ready = false;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                        if (ready) {
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("typedef enum "), nt.cname, BATT_TEXT("_tag : int32_t {") }, 3));
                            {
                                batt_slice_m_batt_lang__checker_VariantInfo _batt_it_89 = nt.variants;
                                for (size_t _batt_i_89 = 0; _batt_i_89 < _batt_it_89.len; _batt_i_89++) {
                                    batt_m_batt_lang__checker_VariantInfo v = _batt_it_89.ptr[_batt_i_89];
                                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), nt.cname, BATT_TEXT("_tag_"), v.name, BATT_TEXT(" = "), batt_i64_to_text(arena, v.tag), BATT_TEXT(",") }, 7));
                                }
                            }
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                                BATT_TEXT("} "),
                                nt.cname,
                                BATT_TEXT(
                                    "_tag;\n"
                                    "struct "
                                ),
                                nt.cname,
                                BATT_TEXT(
                                    " {\n"
                                    "    "
                                ),
                                nt.cname,
                                BATT_TEXT("_tag tag;"),
                            }, 7));
                            if (batt_m_codegen_fn_has_any_payload(arena, nt)) {
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    union {"));
                                {
                                    batt_slice_m_batt_lang__checker_VariantInfo _batt_it_90 = nt.variants;
                                    for (size_t _batt_i_90 = 0; _batt_i_90 < _batt_it_90.len; _batt_i_90++) {
                                        batt_m_batt_lang__checker_VariantInfo v = _batt_it_90.ptr[_batt_i_90];
                                        if (v.has_payload) {
                                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("        "), batt_m_codegen_fn_fmt_param_decl(arena, batt_m_codegen_fn_c_resolved_type(arena, types, v.payload), v.name), BATT_TEXT(";") }, 3));
                                        }
                                    }
                                }
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    } data;"));
                            }
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("};"));
                            _batt_mut_slice_set_bool(emitted, tid, true, __FILE__, __LINE__);
                            progress = true;
                        }
                    } else {
                        _batt_mut_slice_set_bool(emitted, tid, true, __FILE__, __LINE__);
                    }
                }
            }
        }
    }
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
}

static batt_m_codegen_FormattedParams batt_m_codegen_fn_format_resolved_params(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__ast_Signature ast_sig, batt_m_batt_lang__checker_ResolvedSig sig, batt_text leading, bool omit_unused) {
    batt_m_util__strbuf_StrBuf *b = batt_m_util__strbuf_make(arena);
    int64_t count = INT64_C(0);
    if (batt_text_len(leading) > INT64_C(0)) {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, leading);
        count = INT64_C(1);
    }
    int64_t total_p = batt_add_i64((int64_t)ast_sig.effect_params.len, (int64_t)ast_sig.pure_params.len);
    batt_mut_slice_text unused = _batt_new_slice_fill_text(arena, BATT_TEXT(""), total_p, __FILE__, __LINE__);
    int64_t unused_cnt = INT64_C(0);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_91 = ast_sig.effect_params;
        for (size_t _batt_i_91 = 0; _batt_i_91 < _batt_it_91.len; _batt_i_91++) {
            int64_t i = (int64_t)_batt_i_91;
            batt_m_batt_lang__ast_Param p = _batt_it_91.ptr[_batt_i_91];
            if (count > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, types, _batt_slice_get_m_batt_lang__checker_Type(sig.effect_params, i, __FILE__, __LINE__));
            if (batt_text_eq(p.name, BATT_TEXT("_"))) {
                if (omit_unused) {
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, ct);
                } else {
                    batt_text pname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_unused_"), batt_i64_to_text(arena, unused_cnt) }, 2);
                    _batt_mut_slice_set_text(unused, unused_cnt, pname, __FILE__, __LINE__);
                    unused_cnt = batt_add_i64(unused_cnt, INT64_C(1));
                    batt_m_codegen_fn_push_param_decl(arena, b, ct, pname);
                }
            } else {
                batt_m_codegen_fn_push_param_decl(arena, b, ct, p.name);
            }
            count = batt_add_i64(count, INT64_C(1));
        }
    }
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_92 = ast_sig.pure_params;
        for (size_t _batt_i_92 = 0; _batt_i_92 < _batt_it_92.len; _batt_i_92++) {
            int64_t j = (int64_t)_batt_i_92;
            batt_m_batt_lang__ast_Param p = _batt_it_92.ptr[_batt_i_92];
            if (count > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, types, _batt_slice_get_m_batt_lang__checker_Type(sig.pure_params, j, __FILE__, __LINE__));
            if (batt_text_eq(p.name, BATT_TEXT("_"))) {
                if (omit_unused) {
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, ct);
                } else {
                    batt_text pname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_unused_"), batt_i64_to_text(arena, unused_cnt) }, 2);
                    _batt_mut_slice_set_text(unused, unused_cnt, pname, __FILE__, __LINE__);
                    unused_cnt = batt_add_i64(unused_cnt, INT64_C(1));
                    batt_m_codegen_fn_push_param_decl(arena, b, ct, pname);
                }
            } else {
                batt_m_codegen_fn_push_param_decl(arena, b, ct, p.name);
            }
            count = batt_add_i64(count, INT64_C(1));
        }
    }
    if (count == INT64_C(0)) {
        return (batt_m_codegen_FormattedParams){ .params_str = BATT_TEXT("void"), .unused_names = _batt_as_ro_slice_text(_batt_mut_slice_sub_text(unused, INT64_C(0), true, unused_cnt, __FILE__, __LINE__)) };
    }
    return (batt_m_codegen_FormattedParams){ .params_str = batt_m_util__strbuf_StrBuf_to_text(arena, b), .unused_names = _batt_as_ro_slice_text(_batt_mut_slice_sub_text(unused, INT64_C(0), true, unused_cnt, __FILE__, __LINE__)) };
}

static batt_text batt_m_codegen_fn_format_arg_names(batt_arena *arena, batt_m_batt_lang__ast_Signature ast_sig, batt_text leading) {
    batt_m_util__strbuf_StrBuf *b = batt_m_util__strbuf_make(arena);
    int64_t count = INT64_C(0);
    if (batt_text_len(leading) > INT64_C(0)) {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, leading);
        count = INT64_C(1);
    }
    int64_t unused_cnt = INT64_C(0);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_93 = ast_sig.effect_params;
        for (size_t _batt_i_93 = 0; _batt_i_93 < _batt_it_93.len; _batt_i_93++) {
            batt_m_batt_lang__ast_Param p = _batt_it_93.ptr[_batt_i_93];
            if (count > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            if (batt_text_eq(p.name, BATT_TEXT("_"))) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_unused_"), batt_i64_to_text(arena, unused_cnt) }, 2));
                unused_cnt = batt_add_i64(unused_cnt, INT64_C(1));
            } else {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, p.name);
            }
            count = batt_add_i64(count, INT64_C(1));
        }
    }
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_94 = ast_sig.pure_params;
        for (size_t _batt_i_94 = 0; _batt_i_94 < _batt_it_94.len; _batt_i_94++) {
            batt_m_batt_lang__ast_Param p = _batt_it_94.ptr[_batt_i_94];
            if (count > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            if (batt_text_eq(p.name, BATT_TEXT("_"))) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_unused_"), batt_i64_to_text(arena, unused_cnt) }, 2));
                unused_cnt = batt_add_i64(unused_cnt, INT64_C(1));
            } else {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, p.name);
            }
            count = batt_add_i64(count, INT64_C(1));
        }
    }
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

static batt_text batt_m_codegen_fn_func_leading_param_used(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_FuncInfo fi, bool use_arena, bool use_self) {
    batt_text arena_p = BATT_TEXT("batt_arena *");
    if (use_arena) {
        arena_p = BATT_TEXT("batt_arena *arena");
    }
    if (fi.recv_type_id >= INT64_C(0)) {
        batt_text cn = _batt_slice_get_m_batt_lang__checker_NamedType(types, fi.recv_type_id, __FILE__, __LINE__).cname;
        if (fi.recv_mutate) {
            if (use_self) {
                return batt_text_join(arena, (const batt_text[]){ arena_p, BATT_TEXT(", "), cn, BATT_TEXT(" *self") }, 4);
            }
            return batt_text_join(arena, (const batt_text[]){ arena_p, BATT_TEXT(", "), cn, BATT_TEXT(" *") }, 4);
        }
        if (use_self) {
            return batt_text_join(arena, (const batt_text[]){ arena_p, BATT_TEXT(", const "), cn, BATT_TEXT(" *self") }, 4);
        }
        return batt_text_join(arena, (const batt_text[]){ arena_p, BATT_TEXT(", const "), cn, BATT_TEXT(" *") }, 4);
    }
    return arena_p;
}

static batt_text batt_m_codegen_fn_func_leading_param(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_FuncInfo fi) {
    if (fi.recv_type_id >= INT64_C(0)) {
        batt_text cn = _batt_slice_get_m_batt_lang__checker_NamedType(types, fi.recv_type_id, __FILE__, __LINE__).cname;
        if (fi.recv_mutate) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, "), cn, BATT_TEXT(" *self") }, 3);
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, const "), cn, BATT_TEXT(" *self") }, 3);
    }
    return BATT_TEXT("batt_arena *arena");
}

static batt_text batt_m_codegen_fn_func_leading_args(batt_arena *, batt_m_batt_lang__checker_FuncInfo fi) {
    if (fi.recv_type_id >= INT64_C(0)) {
        return BATT_TEXT("arena, self");
    }
    return BATT_TEXT("arena");
}

static bool batt_m_codegen_fn_has_contract_kind(batt_arena *, batt_slice_m_batt_lang__ast_ContractClause contracts, bool want_ensures) {
    {
        batt_slice_m_batt_lang__ast_ContractClause _batt_it_95 = contracts;
        for (size_t _batt_i_95 = 0; _batt_i_95 < _batt_it_95.len; _batt_i_95++) {
            batt_m_batt_lang__ast_ContractClause c = _batt_it_95.ptr[_batt_i_95];
            if (c.is_ensures == want_ensures) {
                return true;
            }
        }
    }
    return false;
}

static bool batt_m_codegen_fn_has_refined_param(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_ResolvedSig sig) {
    {
        batt_slice_m_batt_lang__checker_Type _batt_it_96 = sig.pure_params;
        for (size_t _batt_i_96 = 0; _batt_i_96 < _batt_it_96.len; _batt_i_96++) {
            batt_m_batt_lang__checker_Type p = _batt_it_96.ptr[_batt_i_96];
            if (batt_m_codegen_fn_is_refined_type(arena, types, p)) {
                return true;
            }
        }
    }
    return false;
}

static bool batt_m_codegen_fn_func_has_requires(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_FuncInfo fi) {
    if (batt_m_codegen_fn_has_contract_kind(arena, fi.decl.contracts, false)) {
        return true;
    }
    if (fi.has_header_decl && batt_m_codegen_fn_has_contract_kind(arena, fi.header_decl.contracts, false)) {
        return true;
    }
    if ((fi.entry_idx >= INT64_C(0)) && batt_m_codegen_fn_has_contract_kind(arena, _batt_slice_get_m_batt_lang__checker_EntryInfo(prog.entries, fi.entry_idx, __FILE__, __LINE__).decl.contracts, false)) {
        return true;
    }
    return false;
}

static bool batt_m_codegen_fn_func_has_ensures(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_FuncInfo fi) {
    if (batt_m_codegen_fn_has_contract_kind(arena, fi.decl.contracts, true)) {
        return true;
    }
    if (fi.has_header_decl && batt_m_codegen_fn_has_contract_kind(arena, fi.header_decl.contracts, true)) {
        return true;
    }
    if ((fi.entry_idx >= INT64_C(0)) && batt_m_codegen_fn_has_contract_kind(arena, _batt_slice_get_m_batt_lang__checker_EntryInfo(prog.entries, fi.entry_idx, __FILE__, __LINE__).decl.contracts, true)) {
        return true;
    }
    return false;
}

static bool batt_m_codegen_fn_func_needs_wrapper(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_FuncInfo fi) {
    return (batt_m_codegen_fn_has_refined_param(arena, prog.types, fi.sig) || batt_m_codegen_fn_func_has_requires(arena, prog, fi));
}

static bool batt_m_codegen_fn_op_needs_wrapper(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_OpInfo op) {
    if (!op.has_decl) {
        return false;
    }
    if (batt_m_codegen_fn_has_refined_param(arena, types, op.sig)) {
        return true;
    }
    if (op.sig.has_return && batt_m_codegen_fn_is_refined_type(arena, types, op.sig.return_type)) {
        return true;
    }
    return ((int64_t)op.decl.contracts.len > INT64_C(0));
}

static bool batt_m_codegen_fn_struct_has_refined_field(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_NamedType nt) {
    {
        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_97 = nt.fields;
        for (size_t _batt_i_97 = 0; _batt_i_97 < _batt_it_97.len; _batt_i_97++) {
            batt_m_batt_lang__checker_FieldInfo f = _batt_it_97.ptr[_batt_i_97];
            if (batt_m_codegen_fn_is_refined_type(arena, types, f.typ)) {
                return true;
            }
        }
    }
    return false;
}

static void batt_m_codegen_Emitter_emit_refined_pred(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt) {
    if (!nt.has_refined_decl) {
        return;
    }
    batt_text base_ct = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, nt.base_id, __FILE__, __LINE__).cname;
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
    batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, nt.refined_decl.pos.file, nt.refined_decl.pos.line);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static inline bool _batt_pred_"), nt.slice_key, BATT_TEXT("("), batt_m_codegen_fn_fmt_param_decl(arena, base_ct, BATT_TEXT("self")), BATT_TEXT(") {") }, 5));
    self->in_refined_pred = true;
    self->refined_self_type = batt_m_codegen_fn_val_t(arena, nt.base_id);
    batt_m_codegen_EmittedExpr cond = batt_m_codegen_Emitter_emit_expr(arena, self, nt.refined_decl.cond);
    self->in_refined_pred = false;
    if (_batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, nt.base_id, __FILE__, __LINE__).kind == batt_m_batt_lang__checker_TypeKind_Refined) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    if (!_batt_pred_"), _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, nt.base_id, __FILE__, __LINE__).slice_key, BATT_TEXT("(self)) { return false; }") }, 3));
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT("    return "),
        cond.code,
        BATT_TEXT(
            ";\n"
            "}\n"
            "#endif"
        ),
    }, 3));
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
}

static void batt_m_codegen_Emitter_emit_struct_ctor(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt) {
    batt_m_util__strbuf_StrBuf *pb = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(128), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_98 = nt.fields;
        for (size_t _batt_i_98 = 0; _batt_i_98 < _batt_it_98.len; _batt_i_98++) {
            int64_t i = (int64_t)_batt_i_98;
            batt_m_batt_lang__checker_FieldInfo f = _batt_it_98.ptr[_batt_i_98];
            if (i > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, pb, BATT_TEXT(", "));
            }
            batt_m_codegen_fn_push_param_decl(arena, pb, batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, f.typ), f.name);
        }
    }
    batt_text params_str = batt_m_util__strbuf_StrBuf_to_text(arena, pb);
    batt_m_util__strbuf_StrBuf *ib = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(128), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_99 = nt.fields;
        for (size_t _batt_i_99 = 0; _batt_i_99 < _batt_it_99.len; _batt_i_99++) {
            int64_t k = (int64_t)_batt_i_99;
            batt_m_batt_lang__checker_FieldInfo f = _batt_it_99.ptr[_batt_i_99];
            if (k > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, ib, BATT_TEXT(", "));
            }
            batt_m_util__strbuf_StrBuf_push_text(arena, ib, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("."), f.name, BATT_TEXT(" = "), f.name }, 4));
        }
    }
    batt_text init_str = batt_m_util__strbuf_StrBuf_to_text(arena, ib);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT(
            "#ifdef BATT_NO_CONTRACTS\n"
            "static inline "
        ),
        nt.cname,
        BATT_TEXT(" _batt_ctor_"),
        nt.slice_key,
        BATT_TEXT("("),
        params_str,
        BATT_TEXT(
            ", const char *, int) {\n"
            "    return ("
        ),
        nt.cname,
        BATT_TEXT("){ "),
        init_str,
        BATT_TEXT(
            " };\n"
            "}\n"
            "#else\n"
            "static inline "
        ),
        nt.cname,
        BATT_TEXT(" _batt_ctor_"),
        nt.slice_key,
        BATT_TEXT("("),
        params_str,
        BATT_TEXT(", const char *_batt_file, int _batt_line) {"),
    }, 17));
    {
        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_100 = nt.fields;
        for (size_t _batt_i_100 = 0; _batt_i_100 < _batt_it_100.len; _batt_i_100++) {
            batt_m_batt_lang__checker_FieldInfo f = _batt_it_100.ptr[_batt_i_100];
            if (batt_m_codegen_fn_is_refined_type(arena, self->prog.types, f.typ)) {
                batt_text rkey = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, f.typ.type_id, __FILE__, __LINE__).slice_key;
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    _BATT_CONTRACT_AT(_batt_pred_"), rkey, BATT_TEXT("("), f.name, BATT_TEXT("), \"refinement failed: "), rkey, BATT_TEXT("\", _batt_file, _batt_line);") }, 7));
            }
        }
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT("    return ("),
        nt.cname,
        BATT_TEXT("){ "),
        init_str,
        BATT_TEXT(
            " };\n"
            "}\n"
            "#endif"
        ),
    }, 5));
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
}

static void batt_m_codegen_Emitter_emit_param_refinements(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__ast_Signature ast_sig, batt_m_batt_lang__checker_ResolvedSig sig, bool at_call_site, batt_text indent) {
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_101 = ast_sig.pure_params;
        for (size_t _batt_i_101 = 0; _batt_i_101 < _batt_it_101.len; _batt_i_101++) {
            int64_t i = (int64_t)_batt_i_101;
            batt_m_batt_lang__ast_Param p = _batt_it_101.ptr[_batt_i_101];
            batt_m_batt_lang__checker_Type pt = _batt_slice_get_m_batt_lang__checker_Type(sig.pure_params, i, __FILE__, __LINE__);
            if (!batt_text_eq(p.name, BATT_TEXT("_")) && batt_m_codegen_fn_is_refined_type(arena, self->prog.types, pt)) {
                batt_text rkey = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, pt.type_id, __FILE__, __LINE__).slice_key;
                if (at_call_site) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_BATT_CONTRACT_AT(_batt_pred_"), rkey, BATT_TEXT("("), p.name, BATT_TEXT("), \"refinement failed: "), rkey, BATT_TEXT("\", _batt_file, _batt_line);") }, 8));
                } else {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
                    batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, p.pos.file, p.pos.line);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_BATT_CONTRACT(_batt_pred_"), rkey, BATT_TEXT("("), p.name, BATT_TEXT("), \"refinement failed: "), rkey, BATT_TEXT("\");") }, 8));
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
                }
            }
        }
    }
}

static batt_slice_m_codegen_RenameEntry batt_m_codegen_fn_build_renames(batt_arena *arena, batt_m_batt_lang__ast_Signature from_sig, batt_m_batt_lang__ast_Signature to_sig) {
    int64_t total = batt_add_i64((int64_t)from_sig.effect_params.len, (int64_t)from_sig.pure_params.len);
    if (total == INT64_C(0)) {
        batt_slice_m_codegen_RenameEntry empty = ((batt_slice_m_codegen_RenameEntry){ .ptr = nullptr, .len = 0 });
        return empty;
    }
    batt_m_codegen_RenameEntry dummy = (batt_m_codegen_RenameEntry){ .from_name = BATT_TEXT(""), .to_name = BATT_TEXT("") };
    batt_mut_slice_m_codegen_RenameEntry out = _batt_new_slice_fill_m_codegen_RenameEntry(arena, dummy, total, __FILE__, __LINE__);
    int64_t cnt = INT64_C(0);
    int64_t i = INT64_C(0);
    while ((i < (int64_t)from_sig.effect_params.len) && (i < (int64_t)to_sig.effect_params.len)) {
        batt_text a = _batt_slice_get_m_batt_lang__ast_Param(from_sig.effect_params, i, __FILE__, __LINE__).name;
        batt_text b = _batt_slice_get_m_batt_lang__ast_Param(to_sig.effect_params, i, __FILE__, __LINE__).name;
        if ((!batt_text_eq(a, BATT_TEXT("_")) && !batt_text_eq(b, BATT_TEXT("_"))) && !batt_text_eq(a, b)) {
            _batt_mut_slice_set_m_codegen_RenameEntry(out, cnt, (batt_m_codegen_RenameEntry){ .from_name = a, .to_name = b }, __FILE__, __LINE__);
            cnt = batt_add_i64(cnt, INT64_C(1));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    int64_t j = INT64_C(0);
    while ((j < (int64_t)from_sig.pure_params.len) && (j < (int64_t)to_sig.pure_params.len)) {
        batt_text a = _batt_slice_get_m_batt_lang__ast_Param(from_sig.pure_params, j, __FILE__, __LINE__).name;
        batt_text b = _batt_slice_get_m_batt_lang__ast_Param(to_sig.pure_params, j, __FILE__, __LINE__).name;
        if ((!batt_text_eq(a, BATT_TEXT("_")) && !batt_text_eq(b, BATT_TEXT("_"))) && !batt_text_eq(a, b)) {
            _batt_mut_slice_set_m_codegen_RenameEntry(out, cnt, (batt_m_codegen_RenameEntry){ .from_name = a, .to_name = b }, __FILE__, __LINE__);
            cnt = batt_add_i64(cnt, INT64_C(1));
        }
        j = batt_add_i64(j, INT64_C(1));
    }
    return _batt_as_ro_slice_m_codegen_RenameEntry(_batt_mut_slice_sub_m_codegen_RenameEntry(out, INT64_C(0), true, cnt, __FILE__, __LINE__));
}

static void batt_m_codegen_Emitter_emit_contract_list(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__ast_ContractClause contracts, bool want_ensures, bool at_call_site, batt_text label, batt_text indent) {
    {
        batt_slice_m_batt_lang__ast_ContractClause _batt_it_102 = contracts;
        for (size_t _batt_i_102 = 0; _batt_i_102 < _batt_it_102.len; _batt_i_102++) {
            batt_m_batt_lang__ast_ContractClause cl = _batt_it_102.ptr[_batt_i_102];
            if (cl.is_ensures == want_ensures) {
                batt_m_codegen_EmittedExpr cond = batt_m_codegen_Emitter_emit_expr(arena, self, cl.cond);
                batt_text kind_s = BATT_TEXT("requires");
                if (want_ensures) {
                    kind_s = BATT_TEXT("ensures");
                }
                if (at_call_site) {
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_BATT_CONTRACT_AT("), cond.code, BATT_TEXT(", \""), kind_s, BATT_TEXT(" failed: ") }, 6));
                    batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, label);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("\", _batt_file, _batt_line);"));
                } else {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
                    batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, cl.pos.file, cl.pos.line);
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_BATT_CONTRACT("), cond.code, BATT_TEXT(", \""), kind_s, BATT_TEXT(" failed: ") }, 6));
                    batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, label);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("\");"));
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
                }
            }
        }
    }
}

static void batt_m_codegen_Emitter_emit_func_contracts(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_FuncInfo fi, bool want_ensures, bool at_call_site, batt_text indent) {
    if (fi.entry_idx >= INT64_C(0)) {
        batt_m_batt_lang__ast_EntryDecl ed = _batt_slice_get_m_batt_lang__checker_EntryInfo(self->prog.entries, fi.entry_idx, __FILE__, __LINE__).decl;
        self->renames = batt_m_codegen_fn_build_renames(arena, ed.sig, fi.decl.sig);
        batt_m_codegen_Emitter_emit_contract_list(arena, self, b, ed.contracts, want_ensures, at_call_site, fi.name, indent);
        batt_slice_m_codegen_RenameEntry empty = ((batt_slice_m_codegen_RenameEntry){ .ptr = nullptr, .len = 0 });
        self->renames = empty;
    }
    if (fi.has_header_decl) {
        self->renames = batt_m_codegen_fn_build_renames(arena, fi.header_decl.sig, fi.decl.sig);
        batt_m_codegen_Emitter_emit_contract_list(arena, self, b, fi.header_decl.contracts, want_ensures, at_call_site, fi.name, indent);
        batt_slice_m_codegen_RenameEntry empty = ((batt_slice_m_codegen_RenameEntry){ .ptr = nullptr, .len = 0 });
        self->renames = empty;
    }
    batt_m_codegen_Emitter_emit_contract_list(arena, self, b, fi.decl.contracts, want_ensures, at_call_site, fi.name, indent);
}

static void batt_m_codegen_Emitter_setup_param_scope(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_Signature ast_sig, batt_m_batt_lang__checker_ResolvedSig sig) {
    self->var_cnt = INT64_C(0);
    self->scope_level = INT64_C(0);
    _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_103 = ast_sig.effect_params;
        for (size_t _batt_i_103 = 0; _batt_i_103 < _batt_it_103.len; _batt_i_103++) {
            int64_t i = (int64_t)_batt_i_103;
            batt_m_batt_lang__ast_Param p = _batt_it_103.ptr[_batt_i_103];
            if (!batt_text_eq(p.name, BATT_TEXT("_"))) {
                _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, p.name, _batt_slice_get_m_batt_lang__checker_Type(sig.effect_params, i, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_104 = ast_sig.pure_params;
        for (size_t _batt_i_104 = 0; _batt_i_104 < _batt_it_104.len; _batt_i_104++) {
            int64_t j = (int64_t)_batt_i_104;
            batt_m_batt_lang__ast_Param p = _batt_it_104.ptr[_batt_i_104];
            if (!batt_text_eq(p.name, BATT_TEXT("_"))) {
                _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, p.name, _batt_slice_get_m_batt_lang__checker_Type(sig.pure_params, j, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
    }
}

static void batt_m_codegen_Emitter_set_func_context(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncInfo fi) {
    if (batt_text_len(fi.module_name) == INT64_C(0)) {
        self->cur_mod_idx = batt_neg_i64(INT64_C(1));
        batt_m_codegen_Emitter_set_uses(arena, self, self->prog.source_file.uses);
        return;
    }
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_105 = self->prog.modules;
        for (size_t _batt_i_105 = 0; _batt_i_105 < _batt_it_105.len; _batt_i_105++) {
            int64_t mi = (int64_t)_batt_i_105;
            batt_m_batt_lang__checker_ModuleInfo m = _batt_it_105.ptr[_batt_i_105];
            if (batt_text_eq(m.name, fi.module_name)) {
                self->cur_mod_idx = mi;
                {
                    batt_slice_m_batt_lang__ast_SourceFile _batt_it_106 = m.mod_ast.files;
                    for (size_t _batt_i_106 = 0; _batt_i_106 < _batt_it_106.len; _batt_i_106++) {
                        batt_m_batt_lang__ast_SourceFile sf = _batt_it_106.ptr[_batt_i_106];
                        if (batt_text_eq(sf.filename, fi.decl.pos.file)) {
                            batt_m_codegen_Emitter_set_uses(arena, self, sf.uses);
                            return;
                        }
                    }
                }
                batt_m_codegen_Emitter_set_uses(arena, self, m.mod_ast.header.uses);
                return;
            }
        }
    }
}

static batt_text batt_m_codegen_Emitter_adapt_slice_ro(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text code, batt_m_batt_lang__checker_Type actual, batt_m_batt_lang__checker_Type target) {
    if (((actual.is_slice && actual.is_mut) && target.is_slice) && !target.is_mut) {
        batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("as_ro"), BATT_TEXT("BATT_DEFINE_SLICE_AS_RO"), actual.type_id);
        batt_text sk = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, actual.type_id, __FILE__, __LINE__).slice_key;
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_as_ro_slice_"), sk, BATT_TEXT("("), code, BATT_TEXT(")") }, 5);
    }
    return code;
}

static batt_text batt_m_codegen_Emitter_emit_expr_as(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr, batt_m_batt_lang__checker_Type target) {
    batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, expr, true, target);
    return batt_m_codegen_Emitter_adapt_slice_ro(arena, self, r.code, r.typ, target);
}

static bool batt_m_codegen_fn_has_inner_newline(batt_arena *, batt_text s) {
    {
        int64_t _batt_e_107 = batt_sub_i64(batt_text_len(s), INT64_C(1));
        for (int64_t k = INT64_C(0); k < _batt_e_107; k++) {
            if (batt_text_byte(s, k) == (uint8_t)10) {
                return true;
            }
        }
    }
    return false;
}

static bool batt_m_codegen_fn_contains_newline(batt_arena *, batt_text s) {
    {
        batt_text _batt_it_108 = s;
        for (size_t _batt_i_108 = 0; _batt_i_108 < _batt_it_108.len; _batt_i_108++) {
            uint8_t ch = _batt_it_108.ptr[_batt_i_108];
            if (ch == (uint8_t)10) {
                return true;
            }
        }
    }
    return false;
}

static batt_text batt_m_codegen_fn_emit_c_text_lit(batt_arena *arena, batt_text s, batt_text base_indent) {
    int64_t n = batt_text_len(s);
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, batt_add_i64(n, INT64_C(32)), __FILE__, __LINE__);
    if (!batt_m_codegen_fn_has_inner_newline(arena, s)) {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("BATT_TEXT(\""));
        batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, s);
        batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("\")"));
        return batt_m_util__strbuf_StrBuf_to_text(arena, b);
    }
    batt_text line_ind = batt_text_join(arena, (const batt_text[]){ base_indent, BATT_TEXT("    ") }, 2);
    batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("BATT_TEXT(\n"));
    int64_t start = INT64_C(0);
    while (start < n) {
        int64_t end = start;
        while ((end < n) && (batt_text_byte(s, end) != (uint8_t)10)) {
            end = batt_add_i64(end, INT64_C(1));
        }
        int64_t chunk_end = end;
        if (end < n) {
            chunk_end = batt_add_i64(end, INT64_C(1));
        }
        batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ line_ind, BATT_TEXT("\"") }, 2));
        batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, batt_text_sub(s, start, true, chunk_end));
        batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("\"\n"));
        start = chunk_end;
    }
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ base_indent, BATT_TEXT(")") }, 2));
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

static bool batt_m_codegen_fn_is_c_lvalue_expr(batt_arena *arena, const batt_m_batt_lang__ast_Expr *e) {
    {
        batt_m_batt_lang__ast_Expr _batt_m_109 = *e;
        switch (_batt_m_109.tag) {
        case batt_m_batt_lang__ast_Expr_tag_Ident:
        case batt_m_batt_lang__ast_Expr_tag_SelfExpr:
        case batt_m_batt_lang__ast_Expr_tag_Deref: {
            return true;
        }
        case batt_m_batt_lang__ast_Expr_tag_Selector: {
            batt_m_batt_lang__ast_SelectorExpr s = _batt_m_109.data.Selector;
            if (s.arrow) {
                return true;
            }
            return batt_m_codegen_fn_is_c_lvalue_expr(arena, s.x);
        }
        default: {
            return false;
        }
        }
    }
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_expr(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr) {
    return batt_m_codegen_Emitter_emit_expr_expected(arena, self, expr, false, batt_m_codegen_fn_void_t(arena));
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_expr_expected(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr, bool has_exp, batt_m_batt_lang__checker_Type exp_t) {
    {
        batt_m_batt_lang__ast_Expr _batt_m_110 = *expr;
        switch (_batt_m_110.tag) {
        case batt_m_batt_lang__ast_Expr_tag_Ident: {
            batt_m_batt_lang__ast_IdentExpr e = _batt_m_110.data.Ident;
            batt_text name = batt_m_codegen_Emitter_lookup_rename(arena, self, e.name);
            int64_t vi = batt_m_codegen_Emitter_lookup_var(arena, self, name);
            if (vi >= INT64_C(0)) {
                return (batt_m_codegen_EmittedExpr){ .code = name, .typ = _batt_mut_slice_get_m_codegen_ScopeVar(self->vars, vi, __FILE__, __LINE__).typ };
            }
            int64_t fid = batt_m_codegen_Emitter_find_func_in_ids(arena, self, self->prog.main_func_ids, name);
            if (self->cur_mod_idx >= INT64_C(0)) {
                fid = batt_m_codegen_Emitter_find_func_in_ids(arena, self, _batt_slice_get_m_batt_lang__checker_ModuleInfo(self->prog.modules, self->cur_mod_idx, __FILE__, __LINE__).all_func_ids, name);
            }
            if (fid >= INT64_C(0)) {
                batt_text sym = _batt_call_fn_batt_m_codegen_Emitter_emit_fnval_ref(arena, self, fid, __FILE__, __LINE__);
                int64_t ftid = batt_m_codegen_Emitter_find_fn_type_id(arena, self, _batt_slice_get_m_batt_lang__checker_FuncInfo(self->prog.funcs, fid, __FILE__, __LINE__).sig);
                return (batt_m_codegen_EmittedExpr){ .code = sym, .typ = batt_m_codegen_fn_val_t(arena, ftid) };
            }
            return (batt_m_codegen_EmittedExpr){ .code = name, .typ = batt_m_codegen_fn_void_t(arena) };
        }
        case batt_m_batt_lang__ast_Expr_tag_Result: {
            return (batt_m_codegen_EmittedExpr){ .code = BATT_TEXT("_batt_result"), .typ = self->cur_ret_type };
        }
        case batt_m_batt_lang__ast_Expr_tag_SelfExpr: {
            if (self->in_refined_pred) {
                return (batt_m_codegen_EmittedExpr){ .code = BATT_TEXT("self"), .typ = self->refined_self_type };
            }
            batt_m_batt_lang__checker_FuncInfo fi = _batt_slice_get_m_batt_lang__checker_FuncInfo(self->prog.funcs, self->cur_func_id, __FILE__, __LINE__);
            batt_m_batt_lang__checker_Type st = (batt_m_batt_lang__checker_Type){ .is_ptr = true, .is_slice = false, .is_mut = fi.recv_mutate, .type_id = fi.recv_type_id };
            return (batt_m_codegen_EmittedExpr){ .code = BATT_TEXT("self"), .typ = st };
        }
        case batt_m_batt_lang__ast_Expr_tag_Int: {
            batt_m_batt_lang__ast_IntLit e = _batt_m_110.data.Int;
            if (((has_exp && !exp_t.is_ptr) && !exp_t.is_slice) && (exp_t.type_id >= INT64_C(0))) {
                int64_t u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, exp_t.type_id, __FILE__, __LINE__);
                if (_batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__).kind == batt_m_batt_lang__checker_TypeKind_U8) {
                    return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(uint8_t)"), e.value }, 2), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(1)) };
                }
            }
            return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("INT64_C("), e.value, BATT_TEXT(")") }, 3), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(2)) };
        }
        case batt_m_batt_lang__ast_Expr_tag_Byte: {
            batt_m_batt_lang__ast_ByteLit e = _batt_m_110.data.Byte;
            return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(uint8_t)"), batt_u8_to_text(arena, e.value) }, 2), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(1)) };
        }
        case batt_m_batt_lang__ast_Expr_tag_Bool: {
            batt_m_batt_lang__ast_BoolLit e = _batt_m_110.data.Bool;
            if (e.value) {
                return (batt_m_codegen_EmittedExpr){ .code = BATT_TEXT("true"), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(0)) };
            }
            return (batt_m_codegen_EmittedExpr){ .code = BATT_TEXT("false"), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(0)) };
        }
        case batt_m_batt_lang__ast_Expr_tag_String: {
            batt_m_batt_lang__ast_StringLit e = _batt_m_110.data.String;
            return (batt_m_codegen_EmittedExpr){ .code = batt_m_codegen_fn_emit_c_text_lit(arena, e.value, self->cur_indent), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(3)) };
        }
        case batt_m_batt_lang__ast_Expr_tag_Embed: {
            batt_m_batt_lang__ast_EmbedExpr e = _batt_m_110.data.Embed;
            batt_text owner_pkg = BATT_TEXT("");
            if (self->cur_mod_idx >= INT64_C(0)) {
                owner_pkg = _batt_slice_get_m_batt_lang__checker_ModuleInfo(self->prog.modules, self->cur_mod_idx, __FILE__, __LINE__).mod_ast.pkg_name;
            }
            int64_t found_idx = batt_neg_i64(INT64_C(1));
            {
                batt_slice_m_batt_lang__loader_EmbedAsset _batt_it_111 = self->prog.embeds;
                for (size_t _batt_i_111 = 0; _batt_i_111 < _batt_it_111.len; _batt_i_111++) {
                    int64_t ei = (int64_t)_batt_i_111;
                    batt_m_batt_lang__loader_EmbedAsset emb = _batt_it_111.ptr[_batt_i_111];
                    if (batt_text_eq(emb.pkg_name, owner_pkg) && batt_text_eq(emb.rel_path, e.path)) {
                        found_idx = ei;
                        break;
                    }
                }
            }
            batt_m_batt_lang__checker_Type out_typ = batt_m_codegen_fn_val_t(arena, INT64_C(3));
            if (e.is_bytes) {
                out_typ = (batt_m_batt_lang__checker_Type){ .is_ptr = false, .is_slice = true, .is_mut = false, .type_id = INT64_C(1) };
            }
            if ((found_idx < INT64_C(0)) || _batt_slice_get_m_batt_lang__loader_EmbedAsset(self->prog.embeds, found_idx, __FILE__, __LINE__).is_empty) {
                if (e.is_bytes) {
                    return (batt_m_codegen_EmittedExpr){ .code = BATT_TEXT("(batt_slice_u8){ .ptr = nullptr, .len = 0 }"), .typ = out_typ };
                }
                return (batt_m_codegen_EmittedExpr){ .code = BATT_TEXT("BATT_TEXT(\"\")"), .typ = out_typ };
            }
            batt_text sym = batt_m_codegen_Emitter_register_embed_helper(arena, self, found_idx);
            if (e.is_bytes) {
                return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(batt_slice_u8){ .ptr = "), sym, BATT_TEXT(", .len = sizeof("), sym, BATT_TEXT(") }") }, 5), .typ = out_typ };
            }
            return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_text_from_bytes("), sym, BATT_TEXT(", sizeof("), sym, BATT_TEXT("))") }, 5), .typ = out_typ };
        }
        case batt_m_batt_lang__ast_Expr_tag_Interp: {
            batt_m_batt_lang__ast_InterpExpr e = _batt_m_110.data.Interp;
            bool is_ml = false;
            {
                batt_slice_text _batt_it_112 = e.parts;
                for (size_t _batt_i_112 = 0; _batt_i_112 < _batt_it_112.len; _batt_i_112++) {
                    batt_text part = _batt_it_112.ptr[_batt_i_112];
                    if (batt_m_codegen_fn_has_inner_newline(arena, part)) {
                        is_ml = true;
                        break;
                    }
                }
            }
            batt_text saved_ind = self->cur_indent;
            batt_text item_ind = batt_text_join(arena, (const batt_text[]){ saved_ind, BATT_TEXT("    ") }, 2);
            if (is_ml) {
                self->cur_indent = item_ind;
            }
            int64_t max_parts = batt_add_i64((int64_t)e.parts.len, (int64_t)e.exprs.len);
            batt_mut_slice_text items = _batt_new_slice_fill_text(arena, BATT_TEXT(""), max_parts, __FILE__, __LINE__);
            int64_t cnt = INT64_C(0);
            {
                batt_slice_text _batt_it_113 = e.parts;
                for (size_t _batt_i_113 = 0; _batt_i_113 < _batt_it_113.len; _batt_i_113++) {
                    int64_t i = (int64_t)_batt_i_113;
                    batt_text part = _batt_it_113.ptr[_batt_i_113];
                    if (batt_text_len(part) > INT64_C(0)) {
                        _batt_mut_slice_set_text(items, cnt, batt_m_codegen_fn_emit_c_text_lit(arena, part, self->cur_indent), __FILE__, __LINE__);
                        cnt = batt_add_i64(cnt, INT64_C(1));
                    }
                    if (i < (int64_t)e.exprs.len) {
                        batt_m_codegen_EmittedExpr er = batt_m_codegen_Emitter_emit_expr(arena, self, _batt_new_m_batt_lang__ast_Expr(arena, _batt_slice_get_m_batt_lang__ast_Expr(e.exprs, i, __FILE__, __LINE__)));
                        if (batt_m_codegen_fn_contains_newline(arena, er.code)) {
                            is_ml = true;
                        }
                        if (er.typ.is_slice) {
                            if (er.typ.is_mut) {
                                _batt_mut_slice_set_text(items, cnt, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_mut_u8_slice_to_text(arena, "), er.code, BATT_TEXT(")") }, 3), __FILE__, __LINE__);
                            } else {
                                _batt_mut_slice_set_text(items, cnt, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_u8_slice_to_text(arena, "), er.code, BATT_TEXT(")") }, 3), __FILE__, __LINE__);
                            }
                        } else {
                            int64_t u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, er.typ.type_id, __FILE__, __LINE__);
                            batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__);
                            int64_t oidx = batt_m_codegen_fn_find_op_idx(arena, nt, BATT_TEXT("to_text"));
                            batt_m_batt_lang__checker_OpInfo op = _batt_slice_get_m_batt_lang__checker_OpInfo(nt.ops, oidx, __FILE__, __LINE__);
                            if (op.is_builtin) {
                                if (nt.kind == batt_m_batt_lang__checker_TypeKind_Text) {
                                    _batt_mut_slice_set_text(items, cnt, er.code, __FILE__, __LINE__);
                                } else if (op.needs_arena) {
                                    _batt_mut_slice_set_text(items, cnt, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), nt.name, BATT_TEXT("_to_text(arena, "), er.code, BATT_TEXT(")") }, 5), __FILE__, __LINE__);
                                } else {
                                    _batt_mut_slice_set_text(items, cnt, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), nt.name, BATT_TEXT("_to_text("), er.code, BATT_TEXT(")") }, 5), __FILE__, __LINE__);
                                }
                            } else {
                                batt_m_batt_lang__checker_FuncInfo mfi = _batt_slice_get_m_batt_lang__checker_FuncInfo(self->prog.funcs, op.func_id, __FILE__, __LINE__);
                                batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, batt_m_codegen_fn_val_t(arena, u));
                                if (batt_m_codegen_fn_func_needs_wrapper(arena, self->prog, mfi)) {
                                    _batt_mut_slice_set_text(items, cnt, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_call_fn_"), mfi.cname, BATT_TEXT("(arena, ((const "), ct, BATT_TEXT("[1]){ ("), er.code, BATT_TEXT(") }), __FILE__, __LINE__)") }, 7), __FILE__, __LINE__);
                                } else {
                                    _batt_mut_slice_set_text(items, cnt, batt_text_join(arena, (const batt_text[]){ mfi.cname, BATT_TEXT("(arena, ((const "), ct, BATT_TEXT("[1]){ ("), er.code, BATT_TEXT(") }))") }, 6), __FILE__, __LINE__);
                                }
                            }
                        }
                        cnt = batt_add_i64(cnt, INT64_C(1));
                    }
                }
            }
            self->cur_indent = saved_ind;
            if (cnt == INT64_C(0)) {
                return (batt_m_codegen_EmittedExpr){ .code = BATT_TEXT("BATT_TEXT(\"\")"), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(3)) };
            }
            if (cnt == INT64_C(1)) {
                return (batt_m_codegen_EmittedExpr){ .code = _batt_mut_slice_get_text(items, INT64_C(0), __FILE__, __LINE__), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(3)) };
            }
            batt_m_util__strbuf_StrBuf *jb = batt_m_util__strbuf_make(arena);
            if (is_ml) {
                batt_m_util__strbuf_StrBuf_push_text(arena, jb, BATT_TEXT("batt_text_join(arena, (const batt_text[]){\n"));
                {
                    int64_t _batt_e_114 = cnt;
                    for (int64_t k = INT64_C(0); k < _batt_e_114; k++) {
                        batt_m_util__strbuf_StrBuf_push_text(arena, jb, batt_text_join(arena, (const batt_text[]){ item_ind, _batt_mut_slice_get_text(items, k, __FILE__, __LINE__), BATT_TEXT(",\n") }, 3));
                    }
                }
                batt_m_util__strbuf_StrBuf_push_text(arena, jb, batt_text_join(arena, (const batt_text[]){ saved_ind, BATT_TEXT("}, "), batt_i64_to_text(arena, cnt), BATT_TEXT(")") }, 4));
            } else {
                batt_m_util__strbuf_StrBuf_push_text(arena, jb, BATT_TEXT("batt_text_join(arena, (const batt_text[]){ "));
                {
                    int64_t _batt_e_115 = cnt;
                    for (int64_t k = INT64_C(0); k < _batt_e_115; k++) {
                        if (k > INT64_C(0)) {
                            batt_m_util__strbuf_StrBuf_push_text(arena, jb, BATT_TEXT(", "));
                        }
                        batt_m_util__strbuf_StrBuf_push_text(arena, jb, _batt_mut_slice_get_text(items, k, __FILE__, __LINE__));
                    }
                }
                batt_m_util__strbuf_StrBuf_push_text(arena, jb, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" }, "), batt_i64_to_text(arena, cnt), BATT_TEXT(")") }, 3));
            }
            return (batt_m_codegen_EmittedExpr){ .code = batt_m_util__strbuf_StrBuf_to_text(arena, jb), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(3)) };
        }
        case batt_m_batt_lang__ast_Expr_tag_Paren: {
            batt_m_batt_lang__ast_ParenExpr e = _batt_m_110.data.Paren;
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, e.expr, has_exp, exp_t);
            if (batt_text_len(batt_m_codegen_fn_strip_outer_parens(arena, r.code)) < batt_text_len(r.code)) {
                return r;
            }
            return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), r.code, BATT_TEXT(")") }, 3), .typ = r.typ };
        }
        case batt_m_batt_lang__ast_Expr_tag_Deref: {
            batt_m_batt_lang__ast_DerefExpr e = _batt_m_110.data.Deref;
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr(arena, self, e.expr);
            return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*"), r.code }, 2), .typ = batt_m_codegen_fn_val_t(arena, r.typ.type_id) };
        }
        case batt_m_batt_lang__ast_Expr_tag_Unary: {
            batt_m_batt_lang__ast_UnaryExpr e = _batt_m_110.data.Unary;
            if (e.op == batt_m_batt_lang__token_Kind_Bang) {
                batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, e.expr, true, batt_m_codegen_fn_val_t(arena, INT64_C(0)));
                return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("!"), r.code }, 2), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(0)) };
            }
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, e.expr, true, batt_m_codegen_fn_val_t(arena, INT64_C(2)));
            return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_neg_i64("), r.code, BATT_TEXT(")") }, 3), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(2)) };
        }
        case batt_m_batt_lang__ast_Expr_tag_New: {
            batt_m_batt_lang__ast_NewExpr e = _batt_m_110.data.New;
            bool inner_has_exp = false;
            batt_m_batt_lang__checker_Type inner_exp = batt_m_codegen_fn_void_t(arena);
            if ((has_exp && exp_t.is_ptr) && (exp_t.type_id >= INT64_C(0))) {
                inner_has_exp = true;
                inner_exp = batt_m_codegen_fn_val_t(arena, exp_t.type_id);
            }
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, e.expr, inner_has_exp, inner_exp);
            batt_m_batt_lang__checker_Type elem_t = r.typ;
            batt_text val_code = r.code;
            if (inner_has_exp) {
                elem_t = inner_exp;
                val_code = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, r.code, r.typ, inner_exp);
            }
            batt_text helper = batt_m_codegen_Emitter_register_new_helper(arena, self, elem_t);
            bool is_mut = true;
            if ((has_exp && exp_t.is_ptr) && !exp_t.is_mut) {
                is_mut = false;
            }
            batt_m_batt_lang__checker_Type ptr_t = (batt_m_batt_lang__checker_Type){ .is_ptr = true, .is_slice = false, .is_mut = is_mut, .type_id = elem_t.type_id };
            return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ helper, BATT_TEXT("(arena, "), val_code, BATT_TEXT(")") }, 4), .typ = ptr_t };
        }
        case batt_m_batt_lang__ast_Expr_tag_NewSlice: {
            batt_m_batt_lang__ast_NewSliceExpr e = _batt_m_110.data.NewSlice;
            bool has_elem = false;
            batt_m_batt_lang__checker_Type elem_t = batt_m_codegen_fn_void_t(arena);
            bool is_mut = true;
            if ((has_exp && exp_t.is_slice) && (exp_t.type_id >= INT64_C(0))) {
                has_elem = true;
                elem_t = batt_m_codegen_fn_val_t(arena, exp_t.type_id);
                is_mut = exp_t.is_mut;
            }
            {
                batt_m_batt_lang__ast_OptExpr _batt_m_116 = e.init;
                switch (_batt_m_116.tag) {
                case batt_m_batt_lang__ast_OptExpr_tag_Some: {
                    const batt_m_batt_lang__ast_Expr *init_e = _batt_m_116.data.Some;
                    batt_m_codegen_EmittedExpr ir = batt_m_codegen_Emitter_emit_expr_expected(arena, self, init_e, has_elem, elem_t);
                    batt_m_batt_lang__checker_Type final_et = ir.typ;
                    batt_text init_code = ir.code;
                    if (has_elem) {
                        final_et = elem_t;
                        init_code = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, ir.code, ir.typ, elem_t);
                    }
                    batt_text len_code = BATT_TEXT("0");
                    {
                        batt_m_batt_lang__ast_OptExpr _batt_m_117 = e.len_expr;
                        if (_batt_m_117.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                            const batt_m_batt_lang__ast_Expr *le = _batt_m_117.data.Some;
                            batt_m_codegen_EmittedExpr lr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, le, true, batt_m_codegen_fn_val_t(arena, INT64_C(2)));
                            len_code = lr.code;
                        }
                    }
                    batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("new_fill"), BATT_TEXT("BATT_DEFINE_NEW_SLICE_FILL"), final_et.type_id);
                    batt_text sk = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, final_et.type_id, __FILE__, __LINE__).slice_key;
                    batt_text code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_slice_fill_"), sk, BATT_TEXT("(arena, "), init_code, BATT_TEXT(", "), len_code, BATT_TEXT(", __FILE__, __LINE__)") }, 7);
                    batt_m_batt_lang__checker_Type res_t = (batt_m_batt_lang__checker_Type){ .is_ptr = false, .is_slice = true, .is_mut = is_mut, .type_id = final_et.type_id };
                    if (!is_mut) {
                        batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("as_ro"), BATT_TEXT("BATT_DEFINE_SLICE_AS_RO"), final_et.type_id);
                        code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_as_ro_slice_"), sk, BATT_TEXT("("), code, BATT_TEXT(")") }, 5);
                    }
                    return (batt_m_codegen_EmittedExpr){ .code = code, .typ = res_t };
                }
                case batt_m_batt_lang__ast_OptExpr_tag_None: {
                    if ((int64_t)e.elems.len == INT64_C(0)) {
                        batt_m_batt_lang__checker_Type res_t = (batt_m_batt_lang__checker_Type){ .is_ptr = false, .is_slice = true, .is_mut = is_mut, .type_id = elem_t.type_id };
                        batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, res_t);
                        return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(("), ct, BATT_TEXT("){ .ptr = nullptr, .len = 0 })") }, 3), .typ = res_t };
                    }
                    batt_m_codegen_EmittedExpr first_r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, _batt_new_m_batt_lang__ast_Expr(arena, _batt_slice_get_m_batt_lang__ast_Expr(e.elems, INT64_C(0), __FILE__, __LINE__)), has_elem, elem_t);
                    batt_m_batt_lang__checker_Type final_et = first_r.typ;
                    if (has_elem) {
                        final_et = elem_t;
                    }
                    batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("new_copy"), BATT_TEXT("BATT_DEFINE_NEW_SLICE_COPY"), final_et.type_id);
                    batt_text sk = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, final_et.type_id, __FILE__, __LINE__).slice_key;
                    batt_text elem_ct = batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, final_et);
                    batt_m_util__strbuf_StrBuf *b = batt_m_util__strbuf_make(arena);
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_slice_copy_"), sk, BATT_TEXT("(arena, (const "), elem_ct, BATT_TEXT("[]){ "), batt_m_codegen_Emitter_adapt_slice_ro(arena, self, first_r.code, first_r.typ, final_et) }, 6));
                    {
                        int64_t _batt_e_118 = (int64_t)e.elems.len;
                        for (int64_t i = INT64_C(1); i < _batt_e_118; i++) {
                            batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(", "), batt_m_codegen_Emitter_emit_expr_as(arena, self, _batt_new_m_batt_lang__ast_Expr(arena, _batt_slice_get_m_batt_lang__ast_Expr(e.elems, i, __FILE__, __LINE__)), final_et) }, 2));
                        }
                    }
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" }, "), batt_i64_to_text(arena, (int64_t)e.elems.len), BATT_TEXT(")") }, 3));
                    batt_text code = batt_m_util__strbuf_StrBuf_to_text(arena, b);
                    batt_m_batt_lang__checker_Type res_t = (batt_m_batt_lang__checker_Type){ .is_ptr = false, .is_slice = true, .is_mut = is_mut, .type_id = final_et.type_id };
                    if (!is_mut) {
                        batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("as_ro"), BATT_TEXT("BATT_DEFINE_SLICE_AS_RO"), final_et.type_id);
                        code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_as_ro_slice_"), sk, BATT_TEXT("("), code, BATT_TEXT(")") }, 5);
                    }
                    return (batt_m_codegen_EmittedExpr){ .code = code, .typ = res_t };
                }
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_Keep: {
            batt_m_batt_lang__ast_KeepExpr e = _batt_m_110.data.Keep;
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, e.expr, has_exp, exp_t);
            batt_text helper = batt_m_codegen_Emitter_register_keep_helper(arena, self, r.typ);
            return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ helper, BATT_TEXT("(arena, &(batt_keep_map){0}, "), r.code, BATT_TEXT(")") }, 4), .typ = r.typ };
        }
        case batt_m_batt_lang__ast_Expr_tag_Index: {
            batt_m_batt_lang__ast_IndexExpr e = _batt_m_110.data.Index;
            batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, e.x);
            batt_m_codegen_EmittedExpr ir = batt_m_codegen_Emitter_emit_expr_expected(arena, self, e.index, true, batt_m_codegen_fn_val_t(arena, INT64_C(2)));
            batt_text sk = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, xr.typ.type_id, __FILE__, __LINE__).slice_key;
            batt_text fn_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_slice_get_"), sk }, 2);
            if (xr.typ.is_mut) {
                batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("mut_get"), BATT_TEXT("BATT_DEFINE_MUT_SLICE_GET"), xr.typ.type_id);
                fn_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_mut_slice_get_"), sk }, 2);
            } else {
                batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("get"), BATT_TEXT("BATT_DEFINE_SLICE_GET"), xr.typ.type_id);
            }
            return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ fn_name, BATT_TEXT("("), xr.code, BATT_TEXT(", "), ir.code, BATT_TEXT(", __FILE__, __LINE__)") }, 6), .typ = batt_m_codegen_fn_val_t(arena, xr.typ.type_id) };
        }
        case batt_m_batt_lang__ast_Expr_tag_Slice: {
            batt_m_batt_lang__ast_SliceExpr e = _batt_m_110.data.Slice;
            batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, e.x);
            batt_text lo_code = BATT_TEXT("INT64_C(0)");
            {
                batt_m_batt_lang__ast_OptExpr _batt_m_119 = e.low;
                if (_batt_m_119.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                    const batt_m_batt_lang__ast_Expr *lo = _batt_m_119.data.Some;
                    batt_m_codegen_EmittedExpr lr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, lo, true, batt_m_codegen_fn_val_t(arena, INT64_C(2)));
                    lo_code = lr.code;
                }
            }
            batt_text has_hi = BATT_TEXT("false");
            batt_text hi_code = BATT_TEXT("INT64_C(0)");
            {
                batt_m_batt_lang__ast_OptExpr _batt_m_120 = e.high;
                if (_batt_m_120.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                    const batt_m_batt_lang__ast_Expr *hi = _batt_m_120.data.Some;
                    batt_m_codegen_EmittedExpr hr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, hi, true, batt_m_codegen_fn_val_t(arena, INT64_C(2)));
                    has_hi = BATT_TEXT("true");
                    hi_code = hr.code;
                }
            }
            if (!xr.typ.is_slice) {
                return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_text_sub("), xr.code, BATT_TEXT(", "), lo_code, BATT_TEXT(", "), has_hi, BATT_TEXT(", "), hi_code, BATT_TEXT(")") }, 9), .typ = xr.typ };
            }
            batt_text sk = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, xr.typ.type_id, __FILE__, __LINE__).slice_key;
            if (xr.typ.is_mut) {
                batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("mut_sub"), BATT_TEXT("BATT_DEFINE_MUT_SLICE_SUB"), xr.typ.type_id);
                return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_mut_slice_sub_"), sk, BATT_TEXT("("), xr.code, BATT_TEXT(", "), lo_code, BATT_TEXT(", "), has_hi, BATT_TEXT(", "), hi_code, BATT_TEXT(", __FILE__, __LINE__)") }, 11), .typ = xr.typ };
            }
            batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("sub"), BATT_TEXT("BATT_DEFINE_SLICE_SUB"), xr.typ.type_id);
            return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_slice_sub_"), sk, BATT_TEXT("("), xr.code, BATT_TEXT(", "), lo_code, BATT_TEXT(", "), has_hi, BATT_TEXT(", "), hi_code, BATT_TEXT(", __FILE__, __LINE__)") }, 11), .typ = xr.typ };
        }
        case batt_m_batt_lang__ast_Expr_tag_StructLit: {
            batt_m_batt_lang__ast_StructLit e = _batt_m_110.data.StructLit;
            int64_t tid = batt_m_codegen_Emitter_lookup_type_id(arena, self, e.module_name, e.type_name);
            int64_t u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, tid, __FILE__, __LINE__);
            batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__);
            batt_m_util__strbuf_StrBuf *b = batt_m_util__strbuf_make(arena);
            if (batt_m_codegen_fn_struct_has_refined_field(arena, self->prog.types, nt)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_ctor_"), nt.slice_key, BATT_TEXT("(") }, 3));
                {
                    batt_slice_m_batt_lang__checker_FieldInfo _batt_it_121 = nt.fields;
                    for (size_t _batt_i_121 = 0; _batt_i_121 < _batt_it_121.len; _batt_i_121++) {
                        int64_t fi = (int64_t)_batt_i_121;
                        batt_m_batt_lang__checker_FieldInfo f = _batt_it_121.ptr[_batt_i_121];
                        if (fi > INT64_C(0)) {
                            batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
                        }
                        {
                            batt_slice_m_batt_lang__ast_FieldInit _batt_it_122 = e.fields;
                            for (size_t _batt_i_122 = 0; _batt_i_122 < _batt_it_122.len; _batt_i_122++) {
                                batt_m_batt_lang__ast_FieldInit finit = _batt_it_122.ptr[_batt_i_122];
                                if (batt_text_eq(finit.name, f.name)) {
                                    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_codegen_Emitter_emit_expr_as(arena, self, finit.value, f.typ));
                                    break;
                                }
                            }
                        }
                    }
                }
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", __FILE__, __LINE__)"));
            } else {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), nt.cname, BATT_TEXT("){ ") }, 3));
                {
                    batt_slice_m_batt_lang__ast_FieldInit _batt_it_123 = e.fields;
                    for (size_t _batt_i_123 = 0; _batt_i_123 < _batt_it_123.len; _batt_i_123++) {
                        int64_t i = (int64_t)_batt_i_123;
                        batt_m_batt_lang__ast_FieldInit finit = _batt_it_123.ptr[_batt_i_123];
                        if (i > INT64_C(0)) {
                            batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
                        }
                        int64_t fidx = batt_m_codegen_fn_find_field_idx(arena, nt, finit.name);
                        batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("."), finit.name, BATT_TEXT(" = "), batt_m_codegen_Emitter_emit_expr_as(arena, self, finit.value, _batt_slice_get_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__).typ) }, 4));
                    }
                }
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" }"));
            }
            return (batt_m_codegen_EmittedExpr){ .code = batt_m_util__strbuf_StrBuf_to_text(arena, b), .typ = batt_m_codegen_fn_val_t(arena, tid) };
        }
        case batt_m_batt_lang__ast_Expr_tag_Binary: {
            batt_m_batt_lang__ast_BinaryExpr e = _batt_m_110.data.Binary;
            return batt_m_codegen_Emitter_emit_binary_expr(arena, self, e);
        }
        case batt_m_batt_lang__ast_Expr_tag_Selector: {
            batt_m_batt_lang__ast_SelectorExpr e = _batt_m_110.data.Selector;
            return batt_m_codegen_Emitter_emit_selector_expr(arena, self, e);
        }
        case batt_m_batt_lang__ast_Expr_tag_Call: {
            batt_m_batt_lang__ast_CallExpr e = _batt_m_110.data.Call;
            return batt_m_codegen_Emitter_emit_call_expr(arena, self, e);
        }
        case batt_m_batt_lang__ast_Expr_tag_AnonFn: {
            batt_m_batt_lang__ast_AnonFnExpr e = _batt_m_110.data.AnonFn;
            return batt_m_codegen_Emitter_emit_anon_fn(arena, self, e);
        }
        }
    }
}

static bool batt_m_codegen_fn_c_sig_equal(batt_arena *, batt_m_batt_lang__checker_ResolvedSig a, batt_m_batt_lang__checker_ResolvedSig b) {
    if ((a.has_semi != b.has_semi) || (a.has_return != b.has_return)) {
        return false;
    }
    if (((int64_t)a.effect_params.len != (int64_t)b.effect_params.len) || ((int64_t)a.pure_params.len != (int64_t)b.pure_params.len)) {
        return false;
    }
    {
        batt_slice_m_batt_lang__checker_Type _batt_it_124 = a.effect_params;
        for (size_t _batt_i_124 = 0; _batt_i_124 < _batt_it_124.len; _batt_i_124++) {
            int64_t i = (int64_t)_batt_i_124;
            batt_m_batt_lang__checker_Type ep = _batt_it_124.ptr[_batt_i_124];
            batt_m_batt_lang__checker_Type bp = _batt_slice_get_m_batt_lang__checker_Type(b.effect_params, i, __FILE__, __LINE__);
            if ((((ep.is_ptr != bp.is_ptr) || (ep.is_slice != bp.is_slice)) || (ep.is_mut != bp.is_mut)) || (ep.type_id != bp.type_id)) {
                return false;
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_Type _batt_it_125 = a.pure_params;
        for (size_t _batt_i_125 = 0; _batt_i_125 < _batt_it_125.len; _batt_i_125++) {
            int64_t j = (int64_t)_batt_i_125;
            batt_m_batt_lang__checker_Type pp = _batt_it_125.ptr[_batt_i_125];
            batt_m_batt_lang__checker_Type bp = _batt_slice_get_m_batt_lang__checker_Type(b.pure_params, j, __FILE__, __LINE__);
            if ((((pp.is_ptr != bp.is_ptr) || (pp.is_slice != bp.is_slice)) || (pp.is_mut != bp.is_mut)) || (pp.type_id != bp.type_id)) {
                return false;
            }
        }
    }
    if (a.has_return) {
        batt_m_batt_lang__checker_Type ra = a.return_type;
        batt_m_batt_lang__checker_Type rb = b.return_type;
        if ((((ra.is_ptr != rb.is_ptr) || (ra.is_slice != rb.is_slice)) || (ra.is_mut != rb.is_mut)) || (ra.type_id != rb.type_id)) {
            return false;
        }
    }
    return true;
}

static int64_t batt_m_codegen_Emitter_find_fn_type_id(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ResolvedSig sig) {
    if (self->cur_mod_idx >= INT64_C(0)) {
        {
            batt_slice_i64 _batt_it_126 = _batt_slice_get_m_batt_lang__checker_ModuleInfo(self->prog.modules, self->cur_mod_idx, __FILE__, __LINE__).all_type_ids;
            for (size_t _batt_i_126 = 0; _batt_i_126 < _batt_it_126.len; _batt_i_126++) {
                int64_t tid = _batt_it_126.ptr[_batt_i_126];
                batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, tid, __FILE__, __LINE__);
                if ((nt.kind == batt_m_batt_lang__checker_TypeKind_FnShape) && batt_m_codegen_fn_c_sig_equal(arena, nt.fn_sig, sig)) {
                    return tid;
                }
            }
        }
    } else {
        {
            batt_slice_i64 _batt_it_127 = self->prog.main_type_ids;
            for (size_t _batt_i_127 = 0; _batt_i_127 < _batt_it_127.len; _batt_i_127++) {
                int64_t tid = _batt_it_127.ptr[_batt_i_127];
                batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, tid, __FILE__, __LINE__);
                if ((nt.kind == batt_m_batt_lang__checker_TypeKind_FnShape) && batt_m_codegen_fn_c_sig_equal(arena, nt.fn_sig, sig)) {
                    return tid;
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_NamedType _batt_it_128 = self->prog.types;
        for (size_t _batt_i_128 = 0; _batt_i_128 < _batt_it_128.len; _batt_i_128++) {
            int64_t tid = (int64_t)_batt_i_128;
            batt_m_batt_lang__checker_NamedType nt = _batt_it_128.ptr[_batt_i_128];
            if ((nt.kind == batt_m_batt_lang__checker_TypeKind_FnShape) && batt_m_codegen_fn_c_sig_equal(arena, nt.fn_sig, sig)) {
                return tid;
            }
        }
    }
    return batt_neg_i64(INT64_C(1));
}

static batt_m_batt_lang__checker_ResolvedSig batt_m_codegen_Emitter_resolve_sig_types(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_Signature ast_sig) {
    batt_mut_slice_m_batt_lang__checker_Type eps = _batt_new_slice_fill_m_batt_lang__checker_Type(arena, batt_m_codegen_fn_void_t(arena), (int64_t)ast_sig.effect_params.len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_129 = ast_sig.effect_params;
        for (size_t _batt_i_129 = 0; _batt_i_129 < _batt_it_129.len; _batt_i_129++) {
            int64_t i = (int64_t)_batt_i_129;
            batt_m_batt_lang__ast_Param ep = _batt_it_129.ptr[_batt_i_129];
            _batt_mut_slice_set_m_batt_lang__checker_Type(eps, i, batt_m_codegen_Emitter_resolve_type_expr(arena, self, ep.typ), __FILE__, __LINE__);
        }
    }
    batt_mut_slice_m_batt_lang__checker_Type pps = _batt_new_slice_fill_m_batt_lang__checker_Type(arena, batt_m_codegen_fn_void_t(arena), (int64_t)ast_sig.pure_params.len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_130 = ast_sig.pure_params;
        for (size_t _batt_i_130 = 0; _batt_i_130 < _batt_it_130.len; _batt_i_130++) {
            int64_t j = (int64_t)_batt_i_130;
            batt_m_batt_lang__ast_Param pp = _batt_it_130.ptr[_batt_i_130];
            _batt_mut_slice_set_m_batt_lang__checker_Type(pps, j, batt_m_codegen_Emitter_resolve_type_expr(arena, self, pp.typ), __FILE__, __LINE__);
        }
    }
    bool has_ret = false;
    batt_m_batt_lang__checker_Type ret_t = batt_m_codegen_fn_void_t(arena);
    {
        batt_m_batt_lang__ast_OptTypeExpr _batt_m_131 = ast_sig.return_type;
        if (_batt_m_131.tag == batt_m_batt_lang__ast_OptTypeExpr_tag_Some) {
            batt_m_batt_lang__ast_TypeExpr rt = _batt_m_131.data.Some;
            has_ret = true;
            ret_t = batt_m_codegen_Emitter_resolve_type_expr(arena, self, rt);
        }
    }
    return (batt_m_batt_lang__checker_ResolvedSig){ .has_semi = ast_sig.has_semi, .effect_params = _batt_as_ro_slice_m_batt_lang__checker_Type(_batt_mut_slice_sub_m_batt_lang__checker_Type(eps, INT64_C(0), true, (int64_t)ast_sig.effect_params.len, __FILE__, __LINE__)), .pure_params = _batt_as_ro_slice_m_batt_lang__checker_Type(_batt_mut_slice_sub_m_batt_lang__checker_Type(pps, INT64_C(0), true, (int64_t)ast_sig.pure_params.len, __FILE__, __LINE__)), .has_return = has_ret, .return_type = ret_t };
}

static batt_text batt_m_codegen_Emitter_emit_fnval_ref(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t fid) {
    batt_m_batt_lang__checker_FuncInfo fi = _batt_slice_get_m_batt_lang__checker_FuncInfo(self->prog.funcs, fid, __FILE__, __LINE__);
    if (!batt_m_codegen_fn_func_needs_wrapper(arena, self->prog, fi)) {
        return fi.cname;
    }
    batt_text sym = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_fnval_"), fi.cname }, 2);
    {
        batt_slice_i64 _batt_it_132 = batt_m_util__list__T_i64_List_slice(arena, self->fnval_thunks);
        for (size_t _batt_i_132 = 0; _batt_i_132 < _batt_it_132.len; _batt_i_132++) {
            int64_t existing = _batt_it_132.ptr[_batt_i_132];
            if (existing == fid) {
                return sym;
            }
        }
    }
    batt_m_util__list__T_i64_List_push(arena, self->fnval_thunks, fid);
    batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, self->prog.types, fi.decl.sig, fi.sig, BATT_TEXT("batt_arena *arena"), false);
    batt_text arg_names = batt_m_codegen_fn_format_arg_names(arena, fi.decl.sig, BATT_TEXT("arena"));
    batt_text ret_ct = batt_m_codegen_fn_c_resolved_return_type(arena, self->prog.types, fi.sig);
    batt_m_util__strbuf_StrBuf_push_line(arena, self->anon_fns, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static "), ret_ct, BATT_TEXT(" "), sym, BATT_TEXT("("), fp.params_str, BATT_TEXT(") {") }, 7));
    if (!fi.sig.has_return) {
        batt_m_util__strbuf_StrBuf_push_line(arena, self->anon_fns, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    _batt_call_fn_"), fi.cname, BATT_TEXT("("), arg_names, BATT_TEXT(", __FILE__, __LINE__);") }, 5));
    } else {
        batt_m_util__strbuf_StrBuf_push_line(arena, self->anon_fns, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    return _batt_call_fn_"), fi.cname, BATT_TEXT("("), arg_names, BATT_TEXT(", __FILE__, __LINE__);") }, 5));
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, self->anon_fns, BATT_TEXT("}\n"));
    return sym;
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_anon_fn(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_AnonFnExpr af) {
    batt_m_batt_lang__checker_ResolvedSig rsig = batt_m_codegen_Emitter_resolve_sig_types(arena, self, af.sig);
    int64_t seq = self->anon_fn_seq;
    self->anon_fn_seq = batt_add_i64(seq, INT64_C(1));
    batt_text aname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_anon_"), batt_i64_to_text(arena, seq) }, 2);
    batt_mut_slice_m_codegen_ScopeVar saved_vars = self->vars;
    int64_t saved_var_cnt = self->var_cnt;
    int64_t saved_scope_level = self->scope_level;
    batt_m_batt_lang__checker_Type saved_ret_type = self->cur_ret_type;
    bool saved_in_anon_fn = self->in_anon_fn;
    batt_m_util__list__T_text_List *saved_arena_marks = self->arena_marks;
    batt_m_util__list__T_i64_List *saved_loop_depths = self->loop_arena_depths;
    batt_text saved_indent = self->cur_indent;
    batt_m_codegen_ScopeVar dummy_sv = (batt_m_codegen_ScopeVar){ .name = BATT_TEXT(""), .typ = batt_m_codegen_fn_void_t(arena), .scope_level = INT64_C(0) };
    self->vars = _batt_new_slice_fill_m_codegen_ScopeVar(arena, dummy_sv, INT64_C(32), __FILE__, __LINE__);
    self->var_cnt = INT64_C(0);
    self->scope_level = INT64_C(0);
    self->cur_ret_type = rsig.return_type;
    self->in_anon_fn = true;
    self->arena_marks = _batt_new_m_util__list__T_text_List(arena, _batt_call_fn_batt_m_util__list__T_text_make(arena, INT64_C(16), BATT_TEXT(""), __FILE__, __LINE__));
    self->loop_arena_depths = _batt_new_m_util__list__T_i64_List(arena, _batt_call_fn_batt_m_util__list__T_i64_make(arena, INT64_C(16), INT64_C(0), __FILE__, __LINE__));
    self->cur_indent = BATT_TEXT("    ");
    batt_m_codegen_Emitter_setup_param_scope(arena, self, af.sig, rsig);
    batt_m_util__strbuf_StrBuf *body_b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(256), __FILE__, __LINE__);
    batt_m_codegen_Emitter_emit_param_refinements(arena, self, body_b, af.sig, rsig, false, BATT_TEXT("    "));
    {
        batt_slice_m_batt_lang__ast_Stmt _batt_it_133 = af.body->stmts;
        for (size_t _batt_i_133 = 0; _batt_i_133 < _batt_it_133.len; _batt_i_133++) {
            batt_m_batt_lang__ast_Stmt st = _batt_it_133.ptr[_batt_i_133];
            batt_m_codegen_Emitter_emit_stmt(arena, self, body_b, st, BATT_TEXT("    "));
        }
    }
    batt_text body_str = batt_m_util__strbuf_StrBuf_to_text(arena, body_b);
    self->vars = saved_vars;
    self->var_cnt = saved_var_cnt;
    self->scope_level = saved_scope_level;
    self->cur_ret_type = saved_ret_type;
    self->in_anon_fn = saved_in_anon_fn;
    self->arena_marks = saved_arena_marks;
    self->loop_arena_depths = saved_loop_depths;
    self->cur_indent = saved_indent;
    bool use_arena = batt_m_codegen_fn_uses_c_ident(arena, body_str, BATT_TEXT("arena"));
    batt_text body_nc = batt_m_codegen_fn_strip_contract_lines(arena, body_str);
    bool use_arena_nc = batt_m_codegen_fn_uses_c_ident(arena, body_nc, BATT_TEXT("arena"));
    batt_text lead = BATT_TEXT("batt_arena *");
    if (use_arena) {
        lead = BATT_TEXT("batt_arena *arena");
    }
    batt_text lead_nc = BATT_TEXT("batt_arena *");
    if (use_arena_nc) {
        lead_nc = BATT_TEXT("batt_arena *arena");
    }
    batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, self->prog.types, af.sig, rsig, lead, true);
    batt_text ret_c = batt_m_codegen_fn_c_resolved_return_type(arena, self->prog.types, rsig);
    batt_m_codegen_fn_push_line_directive(arena, self->anon_fns, self->emit_lines, af.pos.file, af.pos.line);
    if (use_arena != use_arena_nc) {
        batt_m_codegen_FormattedParams fp_nc = batt_m_codegen_fn_format_resolved_params(arena, self->prog.types, af.sig, rsig, lead_nc, true);
        batt_m_util__strbuf_StrBuf_push_line(arena, self->anon_fns, batt_text_join(arena, (const batt_text[]){
            BATT_TEXT(
                "#ifdef BATT_NO_CONTRACTS\n"
                "static "
            ),
            ret_c,
            BATT_TEXT(" "),
            aname,
            BATT_TEXT("("),
            fp_nc.params_str,
            BATT_TEXT(
                ") {\n"
                "#else\n"
                "static "
            ),
            ret_c,
            BATT_TEXT(" "),
            aname,
            BATT_TEXT("("),
            fp.params_str,
            BATT_TEXT(
                ") {\n"
                "#endif"
            ),
        }, 13));
    } else {
        batt_m_util__strbuf_StrBuf_push_line(arena, self->anon_fns, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static "), ret_c, BATT_TEXT(" "), aname, BATT_TEXT("("), fp.params_str, BATT_TEXT(") {") }, 7));
    }
    batt_m_util__strbuf_StrBuf_push_text(arena, self->anon_fns, body_str);
    batt_m_util__strbuf_StrBuf_push_line(arena, self->anon_fns, BATT_TEXT("}\n"));
    int64_t ftid = batt_m_codegen_Emitter_find_fn_type_id(arena, self, rsig);
    return (batt_m_codegen_EmittedExpr){ .code = aname, .typ = batt_m_codegen_fn_val_t(arena, ftid) };
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_binary_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_BinaryExpr e) {
    if ((e.op == batt_m_batt_lang__token_Kind_And) || (e.op == batt_m_batt_lang__token_Kind_Or)) {
        batt_m_codegen_EmittedExpr lr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, e.left, true, batt_m_codegen_fn_val_t(arena, INT64_C(0)));
        batt_m_codegen_EmittedExpr rr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, e.right, true, batt_m_codegen_fn_val_t(arena, INT64_C(0)));
        batt_text op_s = BATT_TEXT(" && ");
        if (e.op == batt_m_batt_lang__token_Kind_Or) {
            op_s = BATT_TEXT(" || ");
        }
        return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), lr.code, op_s, rr.code, BATT_TEXT(")") }, 5), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(0)) };
    }
    batt_m_codegen_EmittedExpr lr = batt_m_codegen_Emitter_emit_expr(arena, self, e.left);
    batt_m_codegen_EmittedExpr rr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, e.right, true, lr.typ);
    int64_t lu = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, lr.typ.type_id, __FILE__, __LINE__);
    bool is_u8 = (_batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, lu, __FILE__, __LINE__).kind == batt_m_batt_lang__checker_TypeKind_U8);
    if (((((e.op == batt_m_batt_lang__token_Kind_Plus) || (e.op == batt_m_batt_lang__token_Kind_Minus)) || (e.op == batt_m_batt_lang__token_Kind_Star)) || (e.op == batt_m_batt_lang__token_Kind_Slash)) || (e.op == batt_m_batt_lang__token_Kind_Percent)) {
        batt_text fn_name = BATT_TEXT("");
        if (is_u8) {
            if (e.op == batt_m_batt_lang__token_Kind_Plus) {
                fn_name = BATT_TEXT("batt_add_u8");
            } else if (e.op == batt_m_batt_lang__token_Kind_Minus) {
                fn_name = BATT_TEXT("batt_sub_u8");
            } else if (e.op == batt_m_batt_lang__token_Kind_Star) {
                fn_name = BATT_TEXT("batt_mul_u8");
            } else if (e.op == batt_m_batt_lang__token_Kind_Slash) {
                fn_name = BATT_TEXT("batt_div_u8");
            } else {
                fn_name = BATT_TEXT("batt_mod_u8");
            }
        } else {
            if (e.op == batt_m_batt_lang__token_Kind_Plus) {
                fn_name = BATT_TEXT("batt_add_i64");
            } else if (e.op == batt_m_batt_lang__token_Kind_Minus) {
                fn_name = BATT_TEXT("batt_sub_i64");
            } else if (e.op == batt_m_batt_lang__token_Kind_Star) {
                fn_name = BATT_TEXT("batt_mul_i64");
            } else if (e.op == batt_m_batt_lang__token_Kind_Slash) {
                fn_name = BATT_TEXT("batt_div_i64");
            } else {
                fn_name = BATT_TEXT("batt_mod_i64");
            }
        }
        return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ fn_name, BATT_TEXT("("), lr.code, BATT_TEXT(", "), rr.code, BATT_TEXT(")") }, 6), .typ = batt_m_codegen_fn_val_t(arena, lu) };
    }
    batt_text op_s = BATT_TEXT(" == ");
    if (e.op == batt_m_batt_lang__token_Kind_Neq) {
        op_s = BATT_TEXT(" != ");
    } else if (e.op == batt_m_batt_lang__token_Kind_Lt) {
        op_s = BATT_TEXT(" < ");
    } else if (e.op == batt_m_batt_lang__token_Kind_Le) {
        op_s = BATT_TEXT(" <= ");
    } else if (e.op == batt_m_batt_lang__token_Kind_Gt) {
        op_s = BATT_TEXT(" > ");
    } else if (e.op == batt_m_batt_lang__token_Kind_Ge) {
        op_s = BATT_TEXT(" >= ");
    }
    return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), lr.code, op_s, rr.code, BATT_TEXT(")") }, 5), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(0)) };
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_enum_sel(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t tid, batt_text item_name) {
    batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, tid, __FILE__, __LINE__);
    if (nt.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
        return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ nt.cname, BATT_TEXT("_"), item_name }, 3), .typ = batt_m_codegen_fn_val_t(arena, tid) };
    }
    return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(("), nt.cname, BATT_TEXT("){ .tag = "), nt.cname, BATT_TEXT("_tag_"), item_name, BATT_TEXT(" })") }, 7), .typ = batt_m_codegen_fn_val_t(arena, tid) };
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_selector_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_SelectorExpr e) {
    if (!e.arrow && !e.mutate) {
        {
            batt_m_batt_lang__ast_Expr _batt_m_134 = *e.x;
            switch (_batt_m_134.tag) {
            case batt_m_batt_lang__ast_Expr_tag_Ident: {
                batt_m_batt_lang__ast_IdentExpr id = _batt_m_134.data.Ident;
                if (batt_m_codegen_Emitter_lookup_var(arena, self, id.name) < INT64_C(0)) {
                    int64_t mi = batt_m_codegen_Emitter_find_use_mod(arena, self, id.name);
                    if (mi >= INT64_C(0)) {
                        int64_t fid = batt_m_codegen_Emitter_find_func_in_ids(arena, self, _batt_slice_get_m_batt_lang__checker_ModuleInfo(self->prog.modules, mi, __FILE__, __LINE__).pub_func_ids, e.name);
                        if (fid >= INT64_C(0)) {
                            batt_text sym = _batt_call_fn_batt_m_codegen_Emitter_emit_fnval_ref(arena, self, fid, __FILE__, __LINE__);
                            int64_t ftid = batt_m_codegen_Emitter_find_fn_type_id(arena, self, _batt_slice_get_m_batt_lang__checker_FuncInfo(self->prog.funcs, fid, __FILE__, __LINE__).sig);
                            return (batt_m_codegen_EmittedExpr){ .code = sym, .typ = batt_m_codegen_fn_val_t(arena, ftid) };
                        }
                    }
                    int64_t tid = batt_m_codegen_Emitter_lookup_type_id(arena, self, BATT_TEXT(""), id.name);
                    if (tid >= INT64_C(0)) {
                        batt_m_batt_lang__checker_TypeKind k = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, tid, __FILE__, __LINE__).kind;
                        if ((k == batt_m_batt_lang__checker_TypeKind_IntEnum) || (k == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) {
                            return _batt_call_fn_batt_m_codegen_Emitter_emit_enum_sel(arena, self, tid, e.name, __FILE__, __LINE__);
                        }
                    }
                }
                break;
            }
            case batt_m_batt_lang__ast_Expr_tag_Selector: {
                batt_m_batt_lang__ast_SelectorExpr inner = _batt_m_134.data.Selector;
                if (!inner.arrow && !inner.mutate) {
                    {
                        batt_m_batt_lang__ast_Expr _batt_m_135 = *inner.x;
                        if (_batt_m_135.tag == batt_m_batt_lang__ast_Expr_tag_Ident) {
                            batt_m_batt_lang__ast_IdentExpr mod_id = _batt_m_135.data.Ident;
                            int64_t tid = batt_m_codegen_Emitter_lookup_type_id(arena, self, mod_id.name, inner.name);
                            if (tid >= INT64_C(0)) {
                                batt_m_batt_lang__checker_TypeKind k = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, tid, __FILE__, __LINE__).kind;
                                if ((k == batt_m_batt_lang__checker_TypeKind_IntEnum) || (k == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) {
                                    return _batt_call_fn_batt_m_codegen_Emitter_emit_enum_sel(arena, self, tid, e.name, __FILE__, __LINE__);
                                }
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
    batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, e.x);
    int64_t u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, xr.typ.type_id, __FILE__, __LINE__);
    int64_t fidx = batt_m_codegen_fn_find_field_idx(arena, _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__), e.name);
    batt_m_batt_lang__checker_Type ft = _batt_slice_get_m_batt_lang__checker_FieldInfo(_batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__).fields, fidx, __FILE__, __LINE__).typ;
    batt_text base_code = xr.code;
    if ((batt_text_len(base_code) > INT64_C(0)) && (batt_text_byte(base_code, INT64_C(0)) == (uint8_t)42)) {
        base_code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), base_code, BATT_TEXT(")") }, 3);
    }
    if (e.arrow) {
        return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ base_code, BATT_TEXT("->"), e.name }, 3), .typ = ft };
    }
    return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ base_code, BATT_TEXT("."), e.name }, 3), .typ = ft };
}

static void batt_m_codegen_Emitter_emit_call_args_list(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__ast_CallExpr call, batt_m_batt_lang__checker_ResolvedSig sig, bool has_leading) {
    int64_t cnt = INT64_C(0);
    if (has_leading) {
        cnt = INT64_C(1);
    }
    {
        batt_slice_m_batt_lang__ast_CallArg _batt_it_136 = call.effect_args;
        for (size_t _batt_i_136 = 0; _batt_i_136 < _batt_it_136.len; _batt_i_136++) {
            int64_t i = (int64_t)_batt_i_136;
            batt_m_batt_lang__ast_CallArg ea = _batt_it_136.ptr[_batt_i_136];
            if (cnt > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_codegen_Emitter_emit_expr_as(arena, self, ea.expr, _batt_slice_get_m_batt_lang__checker_Type(sig.effect_params, i, __FILE__, __LINE__)));
            cnt = batt_add_i64(cnt, INT64_C(1));
        }
    }
    {
        batt_slice_m_batt_lang__ast_CallArg _batt_it_137 = call.pure_args;
        for (size_t _batt_i_137 = 0; _batt_i_137 < _batt_it_137.len; _batt_i_137++) {
            int64_t j = (int64_t)_batt_i_137;
            batt_m_batt_lang__ast_CallArg pa = _batt_it_137.ptr[_batt_i_137];
            if (cnt > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_codegen_Emitter_emit_expr_as(arena, self, pa.expr, _batt_slice_get_m_batt_lang__checker_Type(sig.pure_params, j, __FILE__, __LINE__)));
            cnt = batt_add_i64(cnt, INT64_C(1));
        }
    }
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_func_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, int64_t fid) {
    batt_m_batt_lang__checker_FuncInfo fi = _batt_slice_get_m_batt_lang__checker_FuncInfo(self->prog.funcs, fid, __FILE__, __LINE__);
    batt_m_util__strbuf_StrBuf *b = batt_m_util__strbuf_make(arena);
    bool wrapped = batt_m_codegen_fn_func_needs_wrapper(arena, self->prog, fi);
    if (wrapped) {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_call_fn_"), fi.cname, BATT_TEXT("(arena") }, 3));
    } else {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ fi.cname, BATT_TEXT("(arena") }, 2));
    }
    batt_m_codegen_Emitter_emit_call_args_list(arena, self, b, call, fi.sig, true);
    if (wrapped) {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", __FILE__, __LINE__"));
    }
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)41);
    if (!fi.sig.has_return) {
        return (batt_m_codegen_EmittedExpr){ .code = batt_m_util__strbuf_StrBuf_to_text(arena, b), .typ = batt_m_codegen_fn_void_t(arena) };
    }
    return (batt_m_codegen_EmittedExpr){ .code = batt_m_util__strbuf_StrBuf_to_text(arena, b), .typ = fi.sig.return_type };
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_variant_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, int64_t tid, batt_text vname) {
    batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, tid, __FILE__, __LINE__);
    int64_t vidx = batt_m_codegen_fn_find_variant_idx(arena, nt, vname);
    batt_m_batt_lang__checker_Type pt = _batt_slice_get_m_batt_lang__checker_VariantInfo(nt.variants, vidx, __FILE__, __LINE__).payload;
    batt_text arg_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, _batt_slice_get_m_batt_lang__ast_CallArg(call.pure_args, INT64_C(0), __FILE__, __LINE__).expr, pt);
    return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), nt.cname, BATT_TEXT("){ .tag = "), nt.cname, BATT_TEXT("_tag_"), vname, BATT_TEXT(", .data = { ."), vname, BATT_TEXT(" = "), arg_code, BATT_TEXT(" } }") }, 11), .typ = batt_m_codegen_fn_val_t(arena, tid) };
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_fn_value_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, batt_text callee_code, batt_m_batt_lang__checker_Type callee_t) {
    int64_t u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, callee_t.type_id, __FILE__, __LINE__);
    batt_m_batt_lang__checker_ResolvedSig sig = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__).fn_sig;
    batt_m_util__strbuf_StrBuf *b = batt_m_util__strbuf_make(arena);
    if ((batt_text_len(callee_code) > INT64_C(0)) && (batt_text_byte(callee_code, INT64_C(0)) == (uint8_t)42)) {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), callee_code, BATT_TEXT(")(arena") }, 3));
    } else {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ callee_code, BATT_TEXT("(arena") }, 2));
    }
    batt_m_codegen_Emitter_emit_call_args_list(arena, self, b, call, sig, true);
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)41);
    if (!sig.has_return) {
        return (batt_m_codegen_EmittedExpr){ .code = batt_m_util__strbuf_StrBuf_to_text(arena, b), .typ = batt_m_codegen_fn_void_t(arena) };
    }
    return (batt_m_codegen_EmittedExpr){ .code = batt_m_util__strbuf_StrBuf_to_text(arena, b), .typ = sig.return_type };
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_call_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call) {
    {
        batt_m_batt_lang__ast_Expr _batt_m_138 = *call.callee;
        switch (_batt_m_138.tag) {
        case batt_m_batt_lang__ast_Expr_tag_Ident: {
            batt_m_batt_lang__ast_IdentExpr id = _batt_m_138.data.Ident;
            batt_text name = batt_m_codegen_Emitter_lookup_rename(arena, self, id.name);
            int64_t vi = batt_m_codegen_Emitter_lookup_var(arena, self, name);
            if (vi >= INT64_C(0)) {
                return batt_m_codegen_Emitter_emit_fn_value_call(arena, self, call, name, _batt_mut_slice_get_m_codegen_ScopeVar(self->vars, vi, __FILE__, __LINE__).typ);
            }
            int64_t fid = batt_m_codegen_Emitter_find_func_in_ids(arena, self, self->prog.main_func_ids, id.name);
            if (self->cur_mod_idx >= INT64_C(0)) {
                fid = batt_m_codegen_Emitter_find_func_in_ids(arena, self, _batt_slice_get_m_batt_lang__checker_ModuleInfo(self->prog.modules, self->cur_mod_idx, __FILE__, __LINE__).all_func_ids, id.name);
            }
            return _batt_call_fn_batt_m_codegen_Emitter_emit_func_call(arena, self, call, fid, __FILE__, __LINE__);
        }
        case batt_m_batt_lang__ast_Expr_tag_Selector: {
            batt_m_batt_lang__ast_SelectorExpr sel = _batt_m_138.data.Selector;
            if (!sel.arrow && !sel.mutate) {
                {
                    batt_m_batt_lang__ast_Expr _batt_m_139 = *sel.x;
                    switch (_batt_m_139.tag) {
                    case batt_m_batt_lang__ast_Expr_tag_Ident: {
                        batt_m_batt_lang__ast_IdentExpr id = _batt_m_139.data.Ident;
                        if (batt_m_codegen_Emitter_lookup_var(arena, self, id.name) < INT64_C(0)) {
                            int64_t mi = batt_m_codegen_Emitter_find_use_mod(arena, self, id.name);
                            if (mi >= INT64_C(0)) {
                                int64_t fid = batt_m_codegen_Emitter_find_func_in_ids(arena, self, _batt_slice_get_m_batt_lang__checker_ModuleInfo(self->prog.modules, mi, __FILE__, __LINE__).pub_func_ids, sel.name);
                                return _batt_call_fn_batt_m_codegen_Emitter_emit_func_call(arena, self, call, fid, __FILE__, __LINE__);
                            }
                            int64_t tid = batt_m_codegen_Emitter_lookup_type_id(arena, self, BATT_TEXT(""), id.name);
                            if ((tid >= INT64_C(0)) && (_batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, tid, __FILE__, __LINE__).kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) {
                                return _batt_call_fn_batt_m_codegen_Emitter_emit_variant_call(arena, self, call, tid, sel.name, __FILE__, __LINE__);
                            }
                        }
                        break;
                    }
                    case batt_m_batt_lang__ast_Expr_tag_Selector: {
                        batt_m_batt_lang__ast_SelectorExpr inner = _batt_m_139.data.Selector;
                        if (!inner.arrow && !inner.mutate) {
                            {
                                batt_m_batt_lang__ast_Expr _batt_m_140 = *inner.x;
                                if (_batt_m_140.tag == batt_m_batt_lang__ast_Expr_tag_Ident) {
                                    batt_m_batt_lang__ast_IdentExpr mod_id = _batt_m_140.data.Ident;
                                    int64_t tid = batt_m_codegen_Emitter_lookup_type_id(arena, self, mod_id.name, inner.name);
                                    if ((tid >= INT64_C(0)) && (_batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, tid, __FILE__, __LINE__).kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) {
                                        return _batt_call_fn_batt_m_codegen_Emitter_emit_variant_call(arena, self, call, tid, sel.name, __FILE__, __LINE__);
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
            batt_m_codegen_EmittedExpr recv = batt_m_codegen_Emitter_emit_expr(arena, self, sel.x);
            if (recv.typ.is_slice) {
                if (batt_text_eq(sel.name, BATT_TEXT("len"))) {
                    batt_text rcode = recv.code;
                    if ((batt_text_len(rcode) > INT64_C(0)) && (batt_text_byte(rcode, INT64_C(0)) == (uint8_t)42)) {
                        rcode = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), rcode, BATT_TEXT(")") }, 3);
                    }
                    return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(int64_t)"), rcode, BATT_TEXT(".len") }, 3), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(2)) };
                }
                if (batt_text_eq(sel.name, BATT_TEXT("inspect"))) {
                    batt_text helper = batt_m_codegen_Emitter_register_inspect_helper(arena, self, recv.typ);
                    return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ helper, BATT_TEXT("(arena, "), recv.code, BATT_TEXT(")") }, 4), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(3)) };
                }
                if (recv.typ.is_mut) {
                    return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_mut_u8_slice_to_text(arena, "), recv.code, BATT_TEXT(")") }, 3), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(3)) };
                }
                return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_u8_slice_to_text(arena, "), recv.code, BATT_TEXT(")") }, 3), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(3)) };
            }
            int64_t target_tid = recv.typ.type_id;
            if (!sel.arrow) {
                target_tid = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, recv.typ.type_id, __FILE__, __LINE__);
            }
            if (batt_text_eq(sel.name, BATT_TEXT("inspect"))) {
                batt_text helper = batt_m_codegen_Emitter_register_inspect_helper(arena, self, batt_m_codegen_fn_val_t(arena, target_tid));
                batt_text arg_code = recv.code;
                if (sel.arrow) {
                    arg_code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*"), recv.code }, 2);
                }
                return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ helper, BATT_TEXT("(arena, "), arg_code, BATT_TEXT(")") }, 4), .typ = batt_m_codegen_fn_val_t(arena, INT64_C(3)) };
            }
            batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, target_tid, __FILE__, __LINE__);
            int64_t oidx = batt_m_codegen_fn_find_op_idx(arena, nt, sel.name);
            if (oidx < INT64_C(0)) {
                int64_t fidx = batt_m_codegen_fn_find_field_idx(arena, nt, sel.name);
                batt_m_batt_lang__checker_Type ft = _batt_slice_get_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__).typ;
                batt_text base_code = recv.code;
                if ((batt_text_len(base_code) > INT64_C(0)) && (batt_text_byte(base_code, INT64_C(0)) == (uint8_t)42)) {
                    base_code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), base_code, BATT_TEXT(")") }, 3);
                }
                batt_text fcode = batt_text_join(arena, (const batt_text[]){ base_code, BATT_TEXT("."), sel.name }, 3);
                if (sel.arrow) {
                    fcode = batt_text_join(arena, (const batt_text[]){ base_code, BATT_TEXT("->"), sel.name }, 3);
                }
                return batt_m_codegen_Emitter_emit_fn_value_call(arena, self, call, fcode, ft);
            }
            batt_m_batt_lang__checker_OpInfo op = _batt_slice_get_m_batt_lang__checker_OpInfo(nt.ops, oidx, __FILE__, __LINE__);
            if (op.is_builtin) {
                batt_m_util__strbuf_StrBuf *b = batt_m_util__strbuf_make(arena);
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("batt_"));
                batt_m_util__strbuf_StrBuf_push_text(arena, b, nt.name);
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)95);
                batt_m_util__strbuf_StrBuf_push_text(arena, b, op.name);
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)40);
                if (op.needs_arena) {
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("arena, "));
                }
                if (sel.arrow) {
                    {
                        batt_m_batt_lang__ast_Expr _batt_m_141 = *sel.x;
                        switch (_batt_m_141.tag) {
                        case batt_m_batt_lang__ast_Expr_tag_Ident:
                        case batt_m_batt_lang__ast_Expr_tag_SelfExpr:
                        case batt_m_batt_lang__ast_Expr_tag_Selector: {
                            batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*"), recv.code }, 2));
                            break;
                        }
                        default: {
                            batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*("), recv.code, BATT_TEXT(")") }, 3));
                            break;
                        }
                        }
                    }
                } else {
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, recv.code);
                }
                batt_m_codegen_Emitter_emit_call_args_list(arena, self, b, call, op.sig, true);
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)41);
                return (batt_m_codegen_EmittedExpr){ .code = batt_m_util__strbuf_StrBuf_to_text(arena, b), .typ = op.sig.return_type };
            }
            batt_text recv_arg = recv.code;
            if (!sel.arrow) {
                if (batt_m_codegen_fn_is_c_lvalue_expr(arena, sel.x)) {
                    recv_arg = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("&"), recv.code }, 2);
                } else {
                    batt_text rct = batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, batt_m_codegen_fn_val_t(arena, target_tid));
                    recv_arg = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(const "), rct, BATT_TEXT("[1]){ "), recv.code, BATT_TEXT(" }") }, 5);
                }
            }
            if (op.func_id >= INT64_C(0)) {
                batt_m_batt_lang__checker_FuncInfo mfi = _batt_slice_get_m_batt_lang__checker_FuncInfo(self->prog.funcs, op.func_id, __FILE__, __LINE__);
                bool wrapped = batt_m_codegen_fn_func_needs_wrapper(arena, self->prog, mfi);
                batt_m_util__strbuf_StrBuf *b = batt_m_util__strbuf_make(arena);
                if (wrapped) {
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("_batt_call_fn_"));
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, mfi.cname);
                } else {
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, mfi.cname);
                }
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("(arena, "));
                batt_m_util__strbuf_StrBuf_push_text(arena, b, recv_arg);
                batt_m_codegen_Emitter_emit_call_args_list(arena, self, b, call, mfi.sig, true);
                if (wrapped) {
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", __FILE__, __LINE__"));
                }
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)41);
                if (!mfi.sig.has_return) {
                    return (batt_m_codegen_EmittedExpr){ .code = batt_m_util__strbuf_StrBuf_to_text(arena, b), .typ = batt_m_codegen_fn_void_t(arena) };
                }
                return (batt_m_codegen_EmittedExpr){ .code = batt_m_util__strbuf_StrBuf_to_text(arena, b), .typ = mfi.sig.return_type };
            }
            bool wrapped = batt_m_codegen_fn_op_needs_wrapper(arena, self->prog.types, op);
            batt_m_util__strbuf_StrBuf *b = batt_m_util__strbuf_make(arena);
            if (wrapped) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("_batt_call_"));
                batt_m_util__strbuf_StrBuf_push_text(arena, b, nt.slice_key);
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)95);
                batt_m_util__strbuf_StrBuf_push_text(arena, b, op.name);
            } else {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, nt.cname);
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)95);
                batt_m_util__strbuf_StrBuf_push_text(arena, b, op.name);
            }
            batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("(arena, "));
            batt_m_util__strbuf_StrBuf_push_text(arena, b, recv_arg);
            batt_m_codegen_Emitter_emit_call_args_list(arena, self, b, call, op.sig, true);
            if (wrapped) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", __FILE__, __LINE__"));
            }
            batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)41);
            if (!op.sig.has_return) {
                return (batt_m_codegen_EmittedExpr){ .code = batt_m_util__strbuf_StrBuf_to_text(arena, b), .typ = batt_m_codegen_fn_void_t(arena) };
            }
            return (batt_m_codegen_EmittedExpr){ .code = batt_m_util__strbuf_StrBuf_to_text(arena, b), .typ = op.sig.return_type };
        }
        default: {
            batt_m_codegen_EmittedExpr cr = batt_m_codegen_Emitter_emit_expr(arena, self, call.callee);
            return batt_m_codegen_Emitter_emit_fn_value_call(arena, self, call, cr.code, cr.typ);
        }
        }
    }
}

static batt_text batt_m_codegen_fn_c_builtin_type_name(batt_arena *, batt_text name) {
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
    return BATT_TEXT("");
}

static batt_text batt_m_codegen_fn_c_eff_type_name(batt_arena *arena, batt_text pkg_name, batt_text name) {
    batt_text b = batt_m_codegen_fn_c_builtin_type_name(arena, name);
    if (batt_text_len(b) > INT64_C(0)) {
        return b;
    }
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), pkg_name, BATT_TEXT("_"), name }, 4);
}

static batt_text batt_m_codegen_fn_c_eff_slice_key(batt_arena *arena, batt_text pkg_name, batt_text name) {
    batt_text b = batt_m_codegen_fn_c_builtin_type_name(arena, name);
    if (batt_text_len(b) > INT64_C(0)) {
        return name;
    }
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("e_"), pkg_name, BATT_TEXT("_"), name }, 4);
}

static batt_text batt_m_codegen_fn_c_eff_ast_type(batt_arena *arena, batt_text pkg_name, batt_m_batt_lang__ast_TypeExpr te) {
    if (te.is_slice) {
        batt_text sk = batt_m_codegen_fn_c_eff_slice_key(arena, pkg_name, te.name);
        if (te.is_mut) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_mut_slice_"), sk }, 2);
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_slice_"), sk }, 2);
    }
    batt_text base = batt_m_codegen_fn_c_eff_type_name(arena, pkg_name, te.name);
    if (te.is_ptr) {
        if (te.is_mut) {
            return batt_text_join(arena, (const batt_text[]){ base, BATT_TEXT(" *") }, 2);
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("const "), base, BATT_TEXT(" *") }, 3);
    }
    return base;
}

static batt_text batt_m_codegen_fn_c_eff_ast_return_type(batt_arena *arena, batt_text pkg_name, batt_m_batt_lang__ast_OptTypeExpr rt) {
    {
        batt_m_batt_lang__ast_OptTypeExpr _batt_m_142 = rt;
        switch (_batt_m_142.tag) {
        case batt_m_batt_lang__ast_OptTypeExpr_tag_None: {
            return BATT_TEXT("void");
        }
        case batt_m_batt_lang__ast_OptTypeExpr_tag_Some: {
            batt_m_batt_lang__ast_TypeExpr te = _batt_m_142.data.Some;
            return batt_m_codegen_fn_c_eff_ast_type(arena, pkg_name, te);
        }
        }
    }
}

static batt_text batt_m_codegen_fn_find_eff_pkg_by_alias(batt_arena *, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_text alias) {
    {
        batt_slice_m_batt_lang__loader_LoadedEffect _batt_it_143 = effects;
        for (size_t _batt_i_143 = 0; _batt_i_143 < _batt_it_143.len; _batt_i_143++) {
            batt_m_batt_lang__loader_LoadedEffect eff = _batt_it_143.ptr[_batt_i_143];
            if (batt_text_eq(eff.alias, alias)) {
                return eff.pkg_name;
            }
        }
    }
    return alias;
}

static batt_text batt_m_codegen_fn_c_plat_ast_type(batt_arena *arena, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_m_batt_lang__ast_TypeExpr te) {
    batt_text pkg_name = BATT_TEXT("");
    if (batt_text_len(te.module_name) > INT64_C(0)) {
        pkg_name = batt_m_codegen_fn_find_eff_pkg_by_alias(arena, effects, te.module_name);
    }
    return batt_m_codegen_fn_c_eff_ast_type(arena, pkg_name, te);
}

static batt_text batt_m_codegen_fn_c_plat_ast_return_type(batt_arena *arena, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_m_batt_lang__ast_OptTypeExpr rt) {
    {
        batt_m_batt_lang__ast_OptTypeExpr _batt_m_144 = rt;
        switch (_batt_m_144.tag) {
        case batt_m_batt_lang__ast_OptTypeExpr_tag_None: {
            return BATT_TEXT("void");
        }
        case batt_m_batt_lang__ast_OptTypeExpr_tag_Some: {
            batt_m_batt_lang__ast_TypeExpr te = _batt_m_144.data.Some;
            return batt_m_codegen_fn_c_plat_ast_type(arena, effects, te);
        }
        }
    }
}

static batt_text batt_m_codegen_fn_c_resolved_type(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t) {
    if (t.type_id < INT64_C(0)) {
        return BATT_TEXT("void");
    }
    batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(types, t.type_id, __FILE__, __LINE__);
    if (t.is_slice) {
        if (t.is_mut) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_mut_slice_"), nt.slice_key }, 2);
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_slice_"), nt.slice_key }, 2);
    }
    if (t.is_ptr) {
        if (t.is_mut) {
            return batt_text_join(arena, (const batt_text[]){ nt.cname, BATT_TEXT(" *") }, 2);
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("const "), nt.cname, BATT_TEXT(" *") }, 3);
    }
    return nt.cname;
}

static batt_text batt_m_codegen_fn_c_resolved_return_type(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_ResolvedSig sig) {
    if (!sig.has_return) {
        return BATT_TEXT("void");
    }
    return batt_m_codegen_fn_c_resolved_type(arena, types, sig.return_type);
}

static batt_text batt_m_codegen_fn_fmt_param_decl(batt_arena *arena, batt_text ctype, batt_text name) {
    if ((batt_text_len(ctype) == INT64_C(0)) || (batt_text_byte(ctype, batt_sub_i64(batt_text_len(ctype), INT64_C(1))) != (uint8_t)42)) {
        return batt_text_join(arena, (const batt_text[]){ ctype, BATT_TEXT(" "), name }, 3);
    }
    return batt_text_join(arena, (const batt_text[]){ ctype, name }, 2);
}

static void batt_m_codegen_fn_push_param_decl(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_text ctype, batt_text name) {
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_codegen_fn_fmt_param_decl(arena, ctype, name));
}

static batt_text batt_m_codegen_fn_format_eff_ast_params(batt_arena *arena, batt_text pkg_name, batt_m_batt_lang__ast_Signature sig, batt_text leading) {
    batt_m_util__strbuf_StrBuf *b = batt_m_util__strbuf_make(arena);
    int64_t count = INT64_C(0);
    if (batt_text_len(leading) > INT64_C(0)) {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, leading);
        count = INT64_C(1);
    }
    int64_t unused_idx = INT64_C(0);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_145 = sig.effect_params;
        for (size_t _batt_i_145 = 0; _batt_i_145 < _batt_it_145.len; _batt_i_145++) {
            batt_m_batt_lang__ast_Param p = _batt_it_145.ptr[_batt_i_145];
            if (count > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_text pname = p.name;
            if (batt_text_eq(pname, BATT_TEXT("_"))) {
                pname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_unused_"), batt_i64_to_text(arena, unused_idx) }, 2);
                unused_idx = batt_add_i64(unused_idx, INT64_C(1));
            }
            batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_eff_ast_type(arena, pkg_name, p.typ), pname);
            count = batt_add_i64(count, INT64_C(1));
        }
    }
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_146 = sig.pure_params;
        for (size_t _batt_i_146 = 0; _batt_i_146 < _batt_it_146.len; _batt_i_146++) {
            batt_m_batt_lang__ast_Param p = _batt_it_146.ptr[_batt_i_146];
            if (count > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_text pname = p.name;
            if (batt_text_eq(pname, BATT_TEXT("_"))) {
                pname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_unused_"), batt_i64_to_text(arena, unused_idx) }, 2);
                unused_idx = batt_add_i64(unused_idx, INT64_C(1));
            }
            batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_eff_ast_type(arena, pkg_name, p.typ), pname);
            count = batt_add_i64(count, INT64_C(1));
        }
    }
    if (count == INT64_C(0)) {
        return BATT_TEXT("void");
    }
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

static batt_text batt_m_codegen_fn_format_plat_ast_params(batt_arena *arena, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_m_batt_lang__ast_Signature sig, batt_text leading) {
    batt_m_util__strbuf_StrBuf *b = batt_m_util__strbuf_make(arena);
    int64_t count = INT64_C(0);
    if (batt_text_len(leading) > INT64_C(0)) {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, leading);
        count = INT64_C(1);
    }
    int64_t unused_idx = INT64_C(0);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_147 = sig.effect_params;
        for (size_t _batt_i_147 = 0; _batt_i_147 < _batt_it_147.len; _batt_i_147++) {
            batt_m_batt_lang__ast_Param p = _batt_it_147.ptr[_batt_i_147];
            if (count > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_text pname = p.name;
            if (batt_text_eq(pname, BATT_TEXT("_"))) {
                pname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_unused_"), batt_i64_to_text(arena, unused_idx) }, 2);
                unused_idx = batt_add_i64(unused_idx, INT64_C(1));
            }
            batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_plat_ast_type(arena, effects, p.typ), pname);
            count = batt_add_i64(count, INT64_C(1));
        }
    }
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_148 = sig.pure_params;
        for (size_t _batt_i_148 = 0; _batt_i_148 < _batt_it_148.len; _batt_i_148++) {
            batt_m_batt_lang__ast_Param p = _batt_it_148.ptr[_batt_i_148];
            if (count > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_text pname = p.name;
            if (batt_text_eq(pname, BATT_TEXT("_"))) {
                pname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_unused_"), batt_i64_to_text(arena, unused_idx) }, 2);
                unused_idx = batt_add_i64(unused_idx, INT64_C(1));
            }
            batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_plat_ast_type(arena, effects, p.typ), pname);
            count = batt_add_i64(count, INT64_C(1));
        }
    }
    if (count == INT64_C(0)) {
        return BATT_TEXT("void");
    }
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

static void batt_m_codegen_fn_emit_eff_struct(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_text pkg_name, batt_m_batt_lang__ast_StructDecl d) {
    batt_text cn = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), pkg_name, BATT_TEXT("_"), d.name }, 4);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("typedef struct "), cn, BATT_TEXT(" {") }, 3));
    {
        batt_slice_m_batt_lang__ast_FieldDecl _batt_it_149 = d.fields;
        for (size_t _batt_i_149 = 0; _batt_i_149 < _batt_it_149.len; _batt_i_149++) {
            batt_m_batt_lang__ast_FieldDecl f = _batt_it_149.ptr[_batt_i_149];
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), batt_m_codegen_fn_fmt_param_decl(arena, batt_m_codegen_fn_c_eff_ast_type(arena, pkg_name, f.typ), f.name), BATT_TEXT(";") }, 3));
        }
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("} "), cn, BATT_TEXT(";") }, 3));
}

static void batt_m_codegen_fn_emit_eff_enum(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_text pkg_name, batt_m_batt_lang__ast_EnumDecl d) {
    batt_text cn = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), pkg_name, BATT_TEXT("_"), d.name }, 4);
    bool is_int_enum = false;
    {
        batt_slice_m_batt_lang__ast_Enumerator _batt_it_150 = d.items;
        for (size_t _batt_i_150 = 0; _batt_i_150 < _batt_it_150.len; _batt_i_150++) {
            batt_m_batt_lang__ast_Enumerator it = _batt_it_150.ptr[_batt_i_150];
            if (batt_text_len(it.value) > INT64_C(0)) {
                is_int_enum = true;
                break;
            }
        }
    }
    if (is_int_enum) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("typedef enum "), cn, BATT_TEXT(" : int32_t {") }, 3));
        {
            batt_slice_m_batt_lang__ast_Enumerator _batt_it_151 = d.items;
            for (size_t _batt_i_151 = 0; _batt_i_151 < _batt_it_151.len; _batt_i_151++) {
                batt_m_batt_lang__ast_Enumerator it = _batt_it_151.ptr[_batt_i_151];
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), cn, BATT_TEXT("_"), it.name, BATT_TEXT(" = "), it.value, BATT_TEXT(",") }, 7));
            }
        }
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("} "), cn, BATT_TEXT(";") }, 3));
        return;
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("typedef enum "), cn, BATT_TEXT("_tag : int32_t {") }, 3));
    {
        batt_slice_m_batt_lang__ast_Enumerator _batt_it_152 = d.items;
        for (size_t _batt_i_152 = 0; _batt_i_152 < _batt_it_152.len; _batt_i_152++) {
            int64_t j = (int64_t)_batt_i_152;
            batt_m_batt_lang__ast_Enumerator it = _batt_it_152.ptr[_batt_i_152];
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), cn, BATT_TEXT("_tag_"), it.name, BATT_TEXT(" = "), batt_i64_to_text(arena, j), BATT_TEXT(",") }, 7));
        }
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT("} "),
        cn,
        BATT_TEXT(
            "_tag;\n"
            "typedef struct "
        ),
        cn,
        BATT_TEXT(
            " {\n"
            "    "
        ),
        cn,
        BATT_TEXT("_tag tag;"),
    }, 7));
    bool has_payload = false;
    {
        batt_slice_m_batt_lang__ast_Enumerator _batt_it_153 = d.items;
        for (size_t _batt_i_153 = 0; _batt_i_153 < _batt_it_153.len; _batt_i_153++) {
            batt_m_batt_lang__ast_Enumerator it = _batt_it_153.ptr[_batt_i_153];
            {
                batt_m_batt_lang__ast_OptTypeExpr _batt_m_154 = it.payload;
                if (_batt_m_154.tag == batt_m_batt_lang__ast_OptTypeExpr_tag_Some) {
                    has_payload = true;
                    break;
                }
            }
        }
    }
    if (has_payload) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    union {"));
        {
            batt_slice_m_batt_lang__ast_Enumerator _batt_it_155 = d.items;
            for (size_t _batt_i_155 = 0; _batt_i_155 < _batt_it_155.len; _batt_i_155++) {
                batt_m_batt_lang__ast_Enumerator it = _batt_it_155.ptr[_batt_i_155];
                {
                    batt_m_batt_lang__ast_OptTypeExpr _batt_m_156 = it.payload;
                    if (_batt_m_156.tag == batt_m_batt_lang__ast_OptTypeExpr_tag_Some) {
                        batt_m_batt_lang__ast_TypeExpr te = _batt_m_156.data.Some;
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("        "), batt_m_codegen_fn_fmt_param_decl(arena, batt_m_codegen_fn_c_eff_ast_type(arena, pkg_name, te), it.name), BATT_TEXT(";") }, 3));
                    }
                }
            }
        }
        batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    } data;"));
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("} "), cn, BATT_TEXT(";") }, 3));
}

static void batt_m_codegen_fn_push_line_directive(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, bool emit_lines, batt_text file, int64_t line) {
    if ((!emit_lines || (batt_text_len(file) == INT64_C(0))) || (line <= INT64_C(0))) {
        return;
    }
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#line "), batt_i64_to_text(arena, line), BATT_TEXT(" \"") }, 3));
    batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, file);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("\""));
}

static void batt_m_codegen_fn_push_synthetic_line(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, bool emit_lines, batt_text tag) {
    if (!emit_lines) {
        return;
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#line 1 \""), tag, BATT_TEXT("\"") }, 3));
}

static void batt_m_codegen_fn_emit_runtime_header(batt_arena *arena, batt_m_util__strbuf_StrBuf *b) {
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_from_bytes(_batt_embed_0, sizeof(_batt_embed_0)));
}

static batt_slice_m_batt_lang__loader_Module batt_m_codegen_fn_extract_raw_mods(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog) {
    if ((int64_t)prog.modules.len == INT64_C(0)) {
        batt_slice_m_batt_lang__loader_Module empty = ((batt_slice_m_batt_lang__loader_Module){ .ptr = nullptr, .len = 0 });
        return empty;
    }
    batt_mut_slice_m_batt_lang__loader_Module out = _batt_new_slice_fill_m_batt_lang__loader_Module(arena, _batt_slice_get_m_batt_lang__checker_ModuleInfo(prog.modules, INT64_C(0), __FILE__, __LINE__).mod_ast, (int64_t)prog.modules.len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_157 = prog.modules;
        for (size_t _batt_i_157 = 0; _batt_i_157 < _batt_it_157.len; _batt_i_157++) {
            int64_t i = (int64_t)_batt_i_157;
            batt_m_batt_lang__checker_ModuleInfo m = _batt_it_157.ptr[_batt_i_157];
            _batt_mut_slice_set_m_batt_lang__loader_Module(out, i, m.mod_ast, __FILE__, __LINE__);
        }
    }
    return _batt_as_ro_slice_m_batt_lang__loader_Module(_batt_mut_slice_sub_m_batt_lang__loader_Module(out, INT64_C(0), true, (int64_t)prog.modules.len, __FILE__, __LINE__));
}

static batt_m_codegen_Emitter * batt_m_codegen_fn_new_emitter(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, bool emit_lines) {
    batt_slice_m_codegen_UseMapEntry empty_u = ((batt_slice_m_codegen_UseMapEntry){ .ptr = nullptr, .len = 0 });
    batt_slice_m_codegen_RenameEntry empty_r = ((batt_slice_m_codegen_RenameEntry){ .ptr = nullptr, .len = 0 });
    batt_m_codegen_ScopeVar dummy_sv = (batt_m_codegen_ScopeVar){ .name = BATT_TEXT(""), .typ = batt_m_codegen_fn_void_t(arena), .scope_level = INT64_C(0) };
    batt_m_codegen_HelperEntry dummy_he = (batt_m_codegen_HelperEntry){ .key = BATT_TEXT(""), .typ = batt_m_codegen_fn_void_t(arena) };
    batt_m_codegen_SliceOpEntry dummy_so = (batt_m_codegen_SliceOpEntry){ .op = BATT_TEXT(""), .macro_name = BATT_TEXT(""), .type_id = batt_neg_i64(INT64_C(1)) };
    return _batt_new_m_codegen_Emitter(arena, (batt_m_codegen_Emitter){ .prog = prog, .raw_mods = batt_m_codegen_fn_extract_raw_mods(arena, prog), .emit_lines = emit_lines, .cur_mod_idx = batt_neg_i64(INT64_C(1)), .cur_uses = empty_u, .cur_func_id = batt_neg_i64(INT64_C(1)), .cur_ret_type = batt_m_codegen_fn_void_t(arena), .in_refined_pred = false, .refined_self_type = batt_m_codegen_fn_void_t(arena), .vars = _batt_new_slice_fill_m_codegen_ScopeVar(arena, dummy_sv, INT64_C(64), __FILE__, __LINE__), .var_cnt = INT64_C(0), .scope_level = INT64_C(0), .renames = empty_r, .match_seq = INT64_C(0), .arena_seq = INT64_C(0), .arena_marks = _batt_new_m_util__list__T_text_List(arena, _batt_call_fn_batt_m_util__list__T_text_make(arena, INT64_C(16), BATT_TEXT(""), __FILE__, __LINE__)), .loop_arena_depths = _batt_new_m_util__list__T_i64_List(arena, _batt_call_fn_batt_m_util__list__T_i64_make(arena, INT64_C(16), INT64_C(0), __FILE__, __LINE__)), .new_helpers = _batt_new_slice_fill_m_codegen_HelperEntry(arena, dummy_he, INT64_C(32), __FILE__, __LINE__), .new_helper_cnt = INT64_C(0), .keep_helpers = _batt_new_slice_fill_m_codegen_HelperEntry(arena, dummy_he, INT64_C(32), __FILE__, __LINE__), .keep_helper_cnt = INT64_C(0), .inspect_helpers = _batt_new_slice_fill_m_codegen_HelperEntry(arena, dummy_he, INT64_C(32), __FILE__, __LINE__), .inspect_helper_cnt = INT64_C(0), .slice_op_helpers = _batt_new_slice_fill_m_codegen_SliceOpEntry(arena, dummy_so, INT64_C(32), __FILE__, __LINE__), .slice_op_cnt = INT64_C(0), .embed_helpers = _batt_new_m_util__list__T_i64_List(arena, _batt_call_fn_batt_m_util__list__T_i64_make(arena, INT64_C(16), INT64_C(0), __FILE__, __LINE__)), .in_anon_fn = false, .anon_fn_seq = INT64_C(0), .anon_fns = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(256), __FILE__, __LINE__), .fnval_thunks = _batt_new_m_util__list__T_i64_List(arena, _batt_call_fn_batt_m_util__list__T_i64_make(arena, INT64_C(8), INT64_C(0), __FILE__, __LINE__)), .cur_indent = BATT_TEXT("    ") });
}

static bool batt_m_codegen_fn_is_c_ident_char(batt_arena *, uint8_t ch) {
    int64_t v = batt_u8_to_i64(ch);
    return (((((v >= INT64_C(65)) && (v <= INT64_C(90))) || ((v >= INT64_C(97)) && (v <= INT64_C(122)))) || ((v >= INT64_C(48)) && (v <= INT64_C(57)))) || (ch == (uint8_t)95));
}

static bool batt_m_codegen_fn_uses_c_ident(batt_arena *arena, batt_text code, batt_text ident) {
    int64_t n = batt_text_len(code);
    int64_t m = batt_text_len(ident);
    if ((m == INT64_C(0)) || (n < m)) {
        return false;
    }
    bool in_str = false;
    bool in_chr = false;
    bool esc = false;
    {
        int64_t _batt_e_158 = n;
        for (int64_t i = INT64_C(0); i < _batt_e_158; i++) {
            uint8_t ch = batt_text_byte(code, i);
            if (in_str) {
                if (esc) {
                    esc = false;
                } else if (ch == (uint8_t)92) {
                    esc = true;
                } else if (ch == (uint8_t)34) {
                    in_str = false;
                }
                continue;
            }
            if (in_chr) {
                if (esc) {
                    esc = false;
                } else if (ch == (uint8_t)92) {
                    esc = true;
                } else if (ch == (uint8_t)39) {
                    in_chr = false;
                }
                continue;
            }
            if (ch == (uint8_t)34) {
                in_str = true;
                continue;
            }
            if (ch == (uint8_t)39) {
                in_chr = true;
                continue;
            }
            if ((i <= batt_sub_i64(n, m)) && (ch == batt_text_byte(ident, INT64_C(0)))) {
                bool ok = true;
                {
                    int64_t _batt_e_159 = m;
                    for (int64_t k = INT64_C(1); k < _batt_e_159; k++) {
                        if (batt_text_byte(code, batt_add_i64(i, k)) != batt_text_byte(ident, k)) {
                            ok = false;
                            break;
                        }
                    }
                }
                if (ok) {
                    bool before_ok = ((i == INT64_C(0)) || !batt_m_codegen_fn_is_c_ident_char(arena, batt_text_byte(code, batt_sub_i64(i, INT64_C(1)))));
                    bool after_ok = ((batt_add_i64(i, m) == n) || !batt_m_codegen_fn_is_c_ident_char(arena, batt_text_byte(code, batt_add_i64(i, m))));
                    if (before_ok && after_ok) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

static void batt_m_codegen_Emitter_emit_func_wrapper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, int64_t fi_idx) {
    batt_m_batt_lang__checker_FuncInfo fi = _batt_slice_get_m_batt_lang__checker_FuncInfo(self->prog.funcs, fi_idx, __FILE__, __LINE__);
    self->cur_func_id = fi_idx;
    self->cur_ret_type = fi.sig.return_type;
    batt_m_codegen_Emitter_set_func_context(arena, self, fi);
    batt_m_codegen_Emitter_setup_param_scope(arena, self, fi.decl.sig, fi.sig);
    batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, self->prog.types, fi.decl.sig, fi.sig, batt_m_codegen_fn_func_leading_param(arena, self->prog.types, fi), false);
    batt_text arg_names = batt_m_codegen_fn_format_arg_names(arena, fi.decl.sig, batt_m_codegen_fn_func_leading_args(arena, fi));
    batt_text ret_ct = batt_m_codegen_fn_c_resolved_return_type(arena, self->prog.types, fi.sig);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT(
            "#ifdef BATT_NO_CONTRACTS\n"
            "static inline "
        ),
        ret_ct,
        BATT_TEXT(" _batt_call_fn_"),
        fi.cname,
        BATT_TEXT("("),
        fp.params_str,
        BATT_TEXT(", const char *, int) {"),
    }, 7));
    if (!fi.sig.has_return) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), fi.cname, BATT_TEXT("("), arg_names, BATT_TEXT(");") }, 5));
    } else {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    return "), fi.cname, BATT_TEXT("("), arg_names, BATT_TEXT(");") }, 5));
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT(
            "}\n"
            "#else\n"
            "static inline "
        ),
        ret_ct,
        BATT_TEXT(" _batt_call_fn_"),
        fi.cname,
        BATT_TEXT("("),
        fp.params_str,
        BATT_TEXT(", const char *_batt_file, int _batt_line) {"),
    }, 7));
    batt_m_codegen_Emitter_emit_param_refinements(arena, self, b, fi.decl.sig, fi.sig, true, BATT_TEXT("    "));
    batt_m_codegen_Emitter_emit_func_contracts(arena, self, b, fi, false, true, BATT_TEXT("    "));
    if (!fi.sig.has_return) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), fi.cname, BATT_TEXT("("), arg_names, BATT_TEXT(");") }, 5));
    } else {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    return "), fi.cname, BATT_TEXT("("), arg_names, BATT_TEXT(");") }, 5));
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(
        "}\n"
        "#endif\n"
    ));
}

static batt_text batt_m_codegen_fn_strip_contract_lines(batt_arena *arena, batt_text code) {
    batt_m_util__strbuf_StrBuf *out = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, batt_text_len(code), __FILE__, __LINE__);
    int64_t n = batt_text_len(code);
    int64_t start = INT64_C(0);
    while (start < n) {
        int64_t end = start;
        while ((end < n) && (batt_text_byte(code, end) != (uint8_t)10)) {
            end = batt_add_i64(end, INT64_C(1));
        }
        batt_text line = batt_text_sub(code, start, true, end);
        if (!batt_m_codegen_fn_uses_c_ident(arena, line, BATT_TEXT("_BATT_CONTRACT")) && !batt_m_codegen_fn_uses_c_ident(arena, line, BATT_TEXT("_BATT_CONTRACT_AT"))) {
            batt_m_util__strbuf_StrBuf_push_line(arena, out, line);
        }
        start = batt_add_i64(end, INT64_C(1));
    }
    return batt_m_util__strbuf_StrBuf_to_text(arena, out);
}

static void batt_m_codegen_Emitter_emit_func_def(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, int64_t fi_idx, bool is_extern) {
    batt_m_batt_lang__checker_FuncInfo fi = _batt_slice_get_m_batt_lang__checker_FuncInfo(self->prog.funcs, fi_idx, __FILE__, __LINE__);
    self->cur_func_id = fi_idx;
    self->cur_ret_type = fi.sig.return_type;
    self->arena_marks = _batt_new_m_util__list__T_text_List(arena, _batt_call_fn_batt_m_util__list__T_text_make(arena, INT64_C(16), BATT_TEXT(""), __FILE__, __LINE__));
    self->loop_arena_depths = _batt_new_m_util__list__T_i64_List(arena, _batt_call_fn_batt_m_util__list__T_i64_make(arena, INT64_C(16), INT64_C(0), __FILE__, __LINE__));
    batt_m_codegen_Emitter_set_func_context(arena, self, fi);
    batt_m_codegen_Emitter_setup_param_scope(arena, self, fi.decl.sig, fi.sig);
    batt_m_util__strbuf_StrBuf *body_b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(512), __FILE__, __LINE__);
    if (fi.is_entry) {
        batt_m_codegen_Emitter_emit_param_refinements(arena, self, body_b, fi.decl.sig, fi.sig, false, BATT_TEXT("    "));
        batt_m_codegen_Emitter_emit_func_contracts(arena, self, body_b, fi, false, false, BATT_TEXT("    "));
    }
    {
        batt_slice_m_batt_lang__ast_Stmt _batt_it_160 = fi.decl.body->stmts;
        for (size_t _batt_i_160 = 0; _batt_i_160 < _batt_it_160.len; _batt_i_160++) {
            batt_m_batt_lang__ast_Stmt st = _batt_it_160.ptr[_batt_i_160];
            batt_m_codegen_Emitter_emit_stmt(arena, self, body_b, st, BATT_TEXT("    "));
        }
    }
    if (!fi.sig.has_return && batt_m_codegen_fn_func_has_ensures(arena, self->prog, fi)) {
        batt_m_codegen_Emitter_emit_func_contracts(arena, self, body_b, fi, true, false, BATT_TEXT("    "));
    }
    batt_text body_str = batt_m_util__strbuf_StrBuf_to_text(arena, body_b);
    bool use_arena = batt_m_codegen_fn_uses_c_ident(arena, body_str, BATT_TEXT("arena"));
    bool use_self = ((fi.recv_type_id >= INT64_C(0)) && batt_m_codegen_fn_uses_c_ident(arena, body_str, BATT_TEXT("self")));
    batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, self->prog.types, fi.decl.sig, fi.sig, batt_m_codegen_fn_func_leading_param_used(arena, self->prog.types, fi, use_arena, use_self), true);
    batt_text body_nc = batt_m_codegen_fn_strip_contract_lines(arena, body_str);
    bool use_arena_nc = batt_m_codegen_fn_uses_c_ident(arena, body_nc, BATT_TEXT("arena"));
    bool use_self_nc = ((fi.recv_type_id >= INT64_C(0)) && batt_m_codegen_fn_uses_c_ident(arena, body_nc, BATT_TEXT("self")));
    batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, fi.decl.pos.file, fi.decl.pos.line);
    batt_text storage = BATT_TEXT("");
    if (!is_extern) {
        storage = BATT_TEXT("static ");
    }
    batt_text ret_c = batt_m_codegen_fn_c_resolved_return_type(arena, self->prog.types, fi.sig);
    if ((use_arena != use_arena_nc) || (use_self != use_self_nc)) {
        batt_m_codegen_FormattedParams fp_nc = batt_m_codegen_fn_format_resolved_params(arena, self->prog.types, fi.decl.sig, fi.sig, batt_m_codegen_fn_func_leading_param_used(arena, self->prog.types, fi, use_arena_nc, use_self_nc), true);
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
            BATT_TEXT("#ifdef BATT_NO_CONTRACTS\n"),
            storage,
            ret_c,
            BATT_TEXT(" "),
            fi.cname,
            BATT_TEXT("("),
            fp_nc.params_str,
            BATT_TEXT(
                ") {\n"
                "#else\n"
            ),
            storage,
            ret_c,
            BATT_TEXT(" "),
            fi.cname,
            BATT_TEXT("("),
            fp.params_str,
            BATT_TEXT(
                ") {\n"
                "#endif"
            ),
        }, 15));
    } else {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ storage, ret_c, BATT_TEXT(" "), fi.cname, BATT_TEXT("("), fp.params_str, BATT_TEXT(") {") }, 7));
    }
    batt_m_util__strbuf_StrBuf_push_text(arena, b, body_str);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
}

static bool batt_m_codegen_fn_contains_i64(batt_arena *, batt_slice_i64 ids, int64_t target) {
    {
        batt_slice_i64 _batt_it_161 = ids;
        for (size_t _batt_i_161 = 0; _batt_i_161 < _batt_it_161.len; _batt_i_161++) {
            int64_t id = _batt_it_161.ptr[_batt_i_161];
            if (id == target) {
                return true;
            }
        }
    }
    return false;
}

static batt_slice_i64 batt_m_codegen_fn_private_type_ids(batt_arena *arena, batt_slice_i64 all_ids, batt_slice_i64 pub_ids) {
    if ((int64_t)all_ids.len == (int64_t)pub_ids.len) {
        batt_slice_i64 empty = ((batt_slice_i64){ .ptr = nullptr, .len = 0 });
        return empty;
    }
    batt_mut_slice_i64 out = _batt_new_slice_fill_i64(arena, INT64_C(0), (int64_t)all_ids.len, __FILE__, __LINE__);
    int64_t cnt = INT64_C(0);
    {
        batt_slice_i64 _batt_it_162 = all_ids;
        for (size_t _batt_i_162 = 0; _batt_i_162 < _batt_it_162.len; _batt_i_162++) {
            int64_t id = _batt_it_162.ptr[_batt_i_162];
            if (!batt_m_codegen_fn_contains_i64(arena, pub_ids, id)) {
                _batt_mut_slice_set_i64(out, cnt, id, __FILE__, __LINE__);
                cnt = batt_add_i64(cnt, INT64_C(1));
            }
        }
    }
    return _batt_as_ro_slice_i64(_batt_mut_slice_sub_i64(out, INT64_C(0), true, cnt, __FILE__, __LINE__));
}

static void batt_m_codegen_fn_emit_include_if_new(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_text uname, batt_mut_slice_text emitted, int64_t *emitted_cnt) {
    if (batt_text_len(uname) == INT64_C(0)) {
        return;
    }
    int64_t cnt = *emitted_cnt;
    {
        int64_t _batt_e_163 = cnt;
        for (int64_t k = INT64_C(0); k < _batt_e_163; k++) {
            if (batt_text_eq(_batt_mut_slice_get_text(emitted, k, __FILE__, __LINE__), uname)) {
                return;
            }
        }
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#include \"mod_"), uname, BATT_TEXT(".h\"") }, 3));
    _batt_mut_slice_set_text(emitted, cnt, uname, __FILE__, __LINE__);
    *emitted_cnt = batt_add_i64(cnt, INT64_C(1));
}

static void batt_m_codegen_fn_emit_bind_includes(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__loader_TypeParamBind binds, batt_mut_slice_text emitted, int64_t *emitted_cnt) {
    {
        batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_164 = binds;
        for (size_t _batt_i_164 = 0; _batt_i_164 < _batt_it_164.len; _batt_i_164++) {
            batt_m_batt_lang__loader_TypeParamBind tb = _batt_it_164.ptr[_batt_i_164];
            batt_m_codegen_fn_emit_include_if_new(arena, b, tb.target_mod, emitted, emitted_cnt);
        }
    }
}

static void batt_m_codegen_fn_emit_use_includes(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__loader_Module raw_mods, batt_text owner_pkg, batt_slice_m_batt_lang__loader_TypeParamBind owner_binds, batt_slice_m_batt_lang__ast_UseDecl uses, batt_mut_slice_text emitted, int64_t *emitted_cnt) {
    {
        batt_slice_m_batt_lang__ast_UseDecl _batt_it_165 = uses;
        for (size_t _batt_i_165 = 0; _batt_i_165 < _batt_it_165.len; _batt_i_165++) {
            batt_m_batt_lang__ast_UseDecl u = _batt_it_165.ptr[_batt_i_165];
            batt_text uname = batt_m_batt_lang__loader_resolve_use_canon(arena, raw_mods, owner_pkg, uses, owner_binds, u);
            batt_m_codegen_fn_emit_include_if_new(arena, b, uname, emitted, emitted_cnt);
        }
    }
}

static void batt_m_codegen_Emitter_emit_refinement_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_Type t, batt_text expr_code, batt_text indent) {
    if (!batt_m_codegen_fn_is_refined_type(arena, self->prog.types, t)) {
        return;
    }
    batt_text rkey = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, t.type_id, __FILE__, __LINE__).slice_key;
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
    batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, pos.file, pos.line);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_BATT_CONTRACT(_batt_pred_"), rkey, BATT_TEXT("("), expr_code, BATT_TEXT("), \"refinement failed: "), rkey, BATT_TEXT("\");") }, 8));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
}

static void batt_m_codegen_Emitter_emit_unwind_arenas(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, int64_t down_to, batt_text indent) {
    batt_slice_text marks = batt_m_util__list__T_text_List_slice(arena, self->arena_marks);
    int64_t i = batt_sub_i64((int64_t)marks.len, INT64_C(1));
    while (i >= down_to) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("batt_arena_leave(arena, "), _batt_slice_get_text(marks, i, __FILE__, __LINE__), BATT_TEXT(");") }, 4));
        i = batt_sub_i64(i, INT64_C(1));
    }
}

static void batt_m_codegen_Emitter_emit_block_stmts(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__ast_Stmt stmts, batt_text indent) {
    _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_Stmt _batt_it_166 = stmts;
        for (size_t _batt_i_166 = 0; _batt_i_166 < _batt_it_166.len; _batt_i_166++) {
            batt_m_batt_lang__ast_Stmt st = _batt_it_166.ptr[_batt_i_166];
            batt_m_codegen_Emitter_emit_stmt(arena, self, b, st, indent);
        }
    }
    _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
}

static bool batt_m_codegen_fn_stmts_end_with_return_or_continue(batt_arena *, batt_slice_m_batt_lang__ast_Stmt stmts) {
    if ((int64_t)stmts.len == INT64_C(0)) {
        return false;
    }
    {
        batt_m_batt_lang__ast_Stmt _batt_m_167 = _batt_slice_get_m_batt_lang__ast_Stmt(stmts, batt_sub_i64((int64_t)stmts.len, INT64_C(1)), __FILE__, __LINE__);
        switch (_batt_m_167.tag) {
        case batt_m_batt_lang__ast_Stmt_tag_Return:
        case batt_m_batt_lang__ast_Stmt_tag_Continue: {
            return true;
        }
        default: {
            return false;
        }
        }
    }
}

static batt_text batt_m_codegen_fn_strip_outer_parens(batt_arena *, batt_text s) {
    if (((batt_text_len(s) >= INT64_C(2)) && (batt_text_byte(s, INT64_C(0)) == (uint8_t)40)) && (batt_text_byte(s, batt_sub_i64(batt_text_len(s), INT64_C(1))) == (uint8_t)41)) {
        {
            batt_text _batt_result = batt_text_sub(s, INT64_C(1), true, batt_sub_i64(batt_text_len(s), INT64_C(1)));
#ifndef BATT_NO_CONTRACTS
            _BATT_CONTRACT((batt_text_len(_batt_result) <= batt_text_len(s)), "ensures failed: strip_outer_parens");
#endif
            return _batt_result;
        }
    }
    {
        batt_text _batt_result = s;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((batt_text_len(_batt_result) <= batt_text_len(s)), "ensures failed: strip_outer_parens");
#endif
        return _batt_result;
    }
}

static void batt_m_codegen_Emitter_emit_if_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__ast_IfStmt s, batt_text indent, bool is_else_if) {
    self->cur_indent = indent;
    batt_m_codegen_EmittedExpr cond = batt_m_codegen_Emitter_emit_expr(arena, self, s.cond);
    if (!is_else_if) {
        batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, s.pos.file, s.pos.line);
        batt_m_util__strbuf_StrBuf_push_text(arena, b, indent);
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("if ("), batt_m_codegen_fn_strip_outer_parens(arena, cond.code), BATT_TEXT(") {") }, 3));
    batt_m_codegen_Emitter_emit_block_stmts(arena, self, b, s.then_block->stmts, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
    {
        batt_m_batt_lang__ast_ElseBranch _batt_m_168 = s.else_branch;
        switch (_batt_m_168.tag) {
        case batt_m_batt_lang__ast_ElseBranch_tag_None: {
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_batt_lang__ast_ElseBranch_tag_ElseIf: {
            const batt_m_batt_lang__ast_IfStmt *ei = _batt_m_168.data.ElseIf;
            batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("} else ") }, 2));
            batt_m_codegen_Emitter_emit_if_stmt(arena, self, b, *ei, indent, true);
            break;
        }
        case batt_m_batt_lang__ast_ElseBranch_tag_ElseIfLet: {
            const batt_m_batt_lang__ast_IfLetStmt *eil = _batt_m_168.data.ElseIfLet;
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("} else {") }, 2));
            batt_m_codegen_Emitter_emit_if_let_stmt(arena, self, b, *eil, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_batt_lang__ast_ElseBranch_tag_ElseBlock: {
            const batt_m_batt_lang__ast_Block *eb = _batt_m_168.data.ElseBlock;
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("} else {") }, 2));
            batt_m_codegen_Emitter_emit_block_stmts(arena, self, b, eb->stmts, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        }
    }
}

static void batt_m_codegen_Emitter_emit_if_let_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__ast_IfLetStmt s, batt_text indent) {
    self->cur_indent = indent;
    batt_m_codegen_EmittedExpr tr = batt_m_codegen_Emitter_emit_expr(arena, self, s.value);
    int64_t enum_tid = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, tr.typ.type_id, __FILE__, __LINE__);
    batt_m_batt_lang__checker_NamedType et = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, enum_tid, __FILE__, __LINE__);
    batt_text mvar = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_m_"), batt_i64_to_text(arena, self->match_seq) }, 2);
    self->match_seq = batt_add_i64(self->match_seq, INT64_C(1));
    batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, s.pos.file, s.pos.line);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
    batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
    batt_m_util__strbuf_StrBuf_push_text(arena, b, inner);
    batt_m_codegen_fn_push_param_decl(arena, b, et.cname, mvar);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), tr.code, BATT_TEXT(";") }, 3));
    batt_m_batt_lang__ast_MatchPattern pat = s.pattern;
    if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("if ("), mvar, BATT_TEXT(" == "), et.cname, BATT_TEXT("_"), pat.item_name, BATT_TEXT(") {") }, 8));
    } else {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("if ("), mvar, BATT_TEXT(".tag == "), et.cname, BATT_TEXT("_tag_"), pat.item_name, BATT_TEXT(") {") }, 8));
    }
    batt_text body_ind = batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("    ") }, 2);
    _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
    if (((et.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) && (batt_text_len(pat.bind_name) > INT64_C(0))) && !batt_text_eq(pat.bind_name, BATT_TEXT("_"))) {
        int64_t vidx = batt_m_codegen_fn_find_variant_idx(arena, et, pat.item_name);
        batt_m_batt_lang__checker_Type pt = _batt_slice_get_m_batt_lang__checker_VariantInfo(et.variants, vidx, __FILE__, __LINE__).payload;
        batt_m_util__strbuf_StrBuf_push_text(arena, b, body_ind);
        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, pt), pat.bind_name);
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), mvar, BATT_TEXT(".data."), pat.item_name, BATT_TEXT(";") }, 5));
        _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, pat.bind_name, pt, __FILE__, __LINE__);
    }
    {
        batt_slice_m_batt_lang__ast_Stmt _batt_it_169 = s.then_block->stmts;
        for (size_t _batt_i_169 = 0; _batt_i_169 < _batt_it_169.len; _batt_i_169++) {
            batt_m_batt_lang__ast_Stmt st = _batt_it_169.ptr[_batt_i_169];
            batt_m_codegen_Emitter_emit_stmt(arena, self, b, st, body_ind);
        }
    }
    _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
    {
        batt_m_batt_lang__ast_ElseBranch _batt_m_170 = s.else_branch;
        switch (_batt_m_170.tag) {
        case batt_m_batt_lang__ast_ElseBranch_tag_None: {
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_batt_lang__ast_ElseBranch_tag_ElseIf: {
            const batt_m_batt_lang__ast_IfStmt *ei = _batt_m_170.data.ElseIf;
            batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("} else ") }, 2));
            batt_m_codegen_Emitter_emit_if_stmt(arena, self, b, *ei, inner, true);
            break;
        }
        case batt_m_batt_lang__ast_ElseBranch_tag_ElseIfLet: {
            const batt_m_batt_lang__ast_IfLetStmt *eil = _batt_m_170.data.ElseIfLet;
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("} else {") }, 2));
            batt_m_codegen_Emitter_emit_if_let_stmt(arena, self, b, *eil, body_ind);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_batt_lang__ast_ElseBranch_tag_ElseBlock: {
            const batt_m_batt_lang__ast_Block *eb = _batt_m_170.data.ElseBlock;
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("} else {") }, 2));
            batt_m_codegen_Emitter_emit_block_stmts(arena, self, b, eb->stmts, body_ind);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
            break;
        }
        }
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_lvalue_expr(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *e) {
    {
        batt_m_batt_lang__ast_Expr _batt_m_171 = *e;
        switch (_batt_m_171.tag) {
        case batt_m_batt_lang__ast_Expr_tag_Selector: {
            batt_m_batt_lang__ast_SelectorExpr sel = _batt_m_171.data.Selector;
            if (sel.arrow) {
                batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, sel.x);
                int64_t u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, xr.typ.type_id, __FILE__, __LINE__);
                batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__);
                int64_t fidx = batt_m_codegen_fn_find_field_idx(arena, nt, sel.name);
                return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ xr.code, BATT_TEXT("->"), sel.name }, 3), .typ = _batt_slice_get_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__).typ };
            }
            {
                batt_m_batt_lang__ast_Expr _batt_m_172 = *sel.x;
                if (_batt_m_172.tag == batt_m_batt_lang__ast_Expr_tag_Index) {
                    batt_m_batt_lang__ast_IndexExpr ix = _batt_m_172.data.Index;
                    batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, ix.x);
                    batt_m_codegen_EmittedExpr ir = batt_m_codegen_Emitter_emit_expr_expected(arena, self, ix.index, true, batt_m_codegen_fn_val_t(arena, INT64_C(2)));
                    batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("mut_ptr"), BATT_TEXT("BATT_DEFINE_MUT_SLICE_PTR"), xr.typ.type_id);
                    batt_text sk = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, xr.typ.type_id, __FILE__, __LINE__).slice_key;
                    int64_t u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, xr.typ.type_id, __FILE__, __LINE__);
                    batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__);
                    int64_t fidx = batt_m_codegen_fn_find_field_idx(arena, nt, sel.name);
                    return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_mut_slice_ptr_"), sk, BATT_TEXT("("), xr.code, BATT_TEXT(", "), ir.code, BATT_TEXT(", __FILE__, __LINE__)->"), sel.name }, 8), .typ = _batt_slice_get_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__).typ };
                }
            }
            batt_m_codegen_EmittedExpr base = batt_m_codegen_Emitter_emit_lvalue_expr(arena, self, sel.x);
            int64_t u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, base.typ.type_id, __FILE__, __LINE__);
            batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__);
            int64_t fidx = batt_m_codegen_fn_find_field_idx(arena, nt, sel.name);
            return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ base.code, BATT_TEXT("."), sel.name }, 3), .typ = _batt_slice_get_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__).typ };
        }
        case batt_m_batt_lang__ast_Expr_tag_Index: {
            batt_m_batt_lang__ast_IndexExpr ix = _batt_m_171.data.Index;
            batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, ix.x);
            batt_m_codegen_EmittedExpr ir = batt_m_codegen_Emitter_emit_expr_expected(arena, self, ix.index, true, batt_m_codegen_fn_val_t(arena, INT64_C(2)));
            batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("mut_ptr"), BATT_TEXT("BATT_DEFINE_MUT_SLICE_PTR"), xr.typ.type_id);
            batt_text sk = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, xr.typ.type_id, __FILE__, __LINE__).slice_key;
            return (batt_m_codegen_EmittedExpr){ .code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*_batt_mut_slice_ptr_"), sk, BATT_TEXT("("), xr.code, BATT_TEXT(", "), ir.code, BATT_TEXT(", __FILE__, __LINE__)") }, 7), .typ = batt_m_codegen_fn_val_t(arena, xr.typ.type_id) };
        }
        default: {
            return batt_m_codegen_Emitter_emit_expr(arena, self, e);
        }
        }
    }
}

static bool batt_m_codegen_fn_else_branch_contains_loop_break(batt_arena *arena, batt_m_batt_lang__ast_ElseBranch eb) {
    {
        batt_m_batt_lang__ast_ElseBranch _batt_m_173 = eb;
        switch (_batt_m_173.tag) {
        case batt_m_batt_lang__ast_ElseBranch_tag_None: {
            return false;
        }
        case batt_m_batt_lang__ast_ElseBranch_tag_ElseBlock: {
            const batt_m_batt_lang__ast_Block *b = _batt_m_173.data.ElseBlock;
            return batt_m_codegen_fn_stmts_contain_loop_break(arena, b->stmts);
        }
        case batt_m_batt_lang__ast_ElseBranch_tag_ElseIf: {
            const batt_m_batt_lang__ast_IfStmt *s = _batt_m_173.data.ElseIf;
            if (batt_m_codegen_fn_stmts_contain_loop_break(arena, s->then_block->stmts)) {
                return true;
            }
            return batt_m_codegen_fn_else_branch_contains_loop_break(arena, s->else_branch);
        }
        case batt_m_batt_lang__ast_ElseBranch_tag_ElseIfLet: {
            const batt_m_batt_lang__ast_IfLetStmt *s = _batt_m_173.data.ElseIfLet;
            if (batt_m_codegen_fn_stmts_contain_loop_break(arena, s->then_block->stmts)) {
                return true;
            }
            return batt_m_codegen_fn_else_branch_contains_loop_break(arena, s->else_branch);
        }
        }
    }
}

static bool batt_m_codegen_fn_arms_contain_loop_break(batt_arena *arena, batt_slice_m_batt_lang__ast_MatchArm arms) {
    {
        batt_slice_m_batt_lang__ast_MatchArm _batt_it_174 = arms;
        for (size_t _batt_i_174 = 0; _batt_i_174 < _batt_it_174.len; _batt_i_174++) {
            batt_m_batt_lang__ast_MatchArm arm = _batt_it_174.ptr[_batt_i_174];
            if (batt_m_codegen_fn_stmts_contain_loop_break(arena, arm.body->stmts)) {
                return true;
            }
        }
    }
    return false;
}

static bool batt_m_codegen_fn_stmts_contain_loop_break(batt_arena *arena, batt_slice_m_batt_lang__ast_Stmt stmts) {
    {
        batt_slice_m_batt_lang__ast_Stmt _batt_it_175 = stmts;
        for (size_t _batt_i_175 = 0; _batt_i_175 < _batt_it_175.len; _batt_i_175++) {
            batt_m_batt_lang__ast_Stmt st = _batt_it_175.ptr[_batt_i_175];
            {
                batt_m_batt_lang__ast_Stmt _batt_m_176 = st;
                switch (_batt_m_176.tag) {
                case batt_m_batt_lang__ast_Stmt_tag_Break: {
                    return true;
                }
                case batt_m_batt_lang__ast_Stmt_tag_If: {
                    batt_m_batt_lang__ast_IfStmt s = _batt_m_176.data.If;
                    if (batt_m_codegen_fn_stmts_contain_loop_break(arena, s.then_block->stmts)) {
                        return true;
                    }
                    if (batt_m_codegen_fn_else_branch_contains_loop_break(arena, s.else_branch)) {
                        return true;
                    }
                    break;
                }
                case batt_m_batt_lang__ast_Stmt_tag_IfLet: {
                    batt_m_batt_lang__ast_IfLetStmt s = _batt_m_176.data.IfLet;
                    if (batt_m_codegen_fn_stmts_contain_loop_break(arena, s.then_block->stmts)) {
                        return true;
                    }
                    if (batt_m_codegen_fn_else_branch_contains_loop_break(arena, s.else_branch)) {
                        return true;
                    }
                    break;
                }
                case batt_m_batt_lang__ast_Stmt_tag_LetElse: {
                    batt_m_batt_lang__ast_LetElseStmt s = _batt_m_176.data.LetElse;
                    if (s.has_arms) {
                        if (batt_m_codegen_fn_arms_contain_loop_break(arena, s.else_arms)) {
                            return true;
                        }
                    } else {
                        if (batt_m_codegen_fn_stmts_contain_loop_break(arena, s.else_block->stmts)) {
                            return true;
                        }
                    }
                    break;
                }
                case batt_m_batt_lang__ast_Stmt_tag_Match: {
                    batt_m_batt_lang__ast_MatchStmt s = _batt_m_176.data.Match;
                    if (batt_m_codegen_fn_arms_contain_loop_break(arena, s.arms)) {
                        return true;
                    }
                    break;
                }
                case batt_m_batt_lang__ast_Stmt_tag_Arena: {
                    batt_m_batt_lang__ast_ArenaStmt s = _batt_m_176.data.Arena;
                    if (batt_m_codegen_fn_stmts_contain_loop_break(arena, s.body->stmts)) {
                        return true;
                    }
                    break;
                }
                default: {
                    break;
                }
                }
            }
        }
    }
    return false;
}

static int64_t batt_m_codegen_fn_find_enum_val_idx(batt_arena *, batt_m_batt_lang__checker_NamedType nt, batt_text name) {
    {
        batt_slice_m_batt_lang__checker_EnumValueInfo _batt_it_177 = nt.enum_values;
        for (size_t _batt_i_177 = 0; _batt_i_177 < _batt_it_177.len; _batt_i_177++) {
            int64_t i = (int64_t)_batt_i_177;
            batt_m_batt_lang__checker_EnumValueInfo ev = _batt_it_177.ptr[_batt_i_177];
            if (batt_text_eq(ev.name, name)) {
                return i;
            }
        }
    }
    return batt_neg_i64(INT64_C(1));
}

static void batt_m_codegen_Emitter_emit_return_val(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__diag_Pos pos, batt_text val_code, batt_text indent) {
    bool has_ens = false;
    batt_m_batt_lang__checker_Type ret_t = self->cur_ret_type;
    if (!self->in_anon_fn && (self->cur_func_id >= INT64_C(0))) {
        batt_m_batt_lang__checker_FuncInfo fi = _batt_slice_get_m_batt_lang__checker_FuncInfo(self->prog.funcs, self->cur_func_id, __FILE__, __LINE__);
        has_ens = batt_m_codegen_fn_func_has_ensures(arena, self->prog, fi);
        ret_t = fi.sig.return_type;
    }
    bool needs_tmp = (((batt_m_util__list__T_text_List_len(arena, self->arena_marks) > INT64_C(0)) || batt_m_codegen_fn_is_refined_type(arena, self->prog.types, ret_t)) || has_ens);
    if (needs_tmp) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
        batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
        batt_m_util__strbuf_StrBuf_push_text(arena, b, inner);
        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, ret_t), BATT_TEXT("_batt_result"));
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 3));
        batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, pos, ret_t, BATT_TEXT("_batt_result"), inner);
        if (has_ens) {
            batt_m_codegen_Emitter_emit_func_contracts(arena, self, b, _batt_slice_get_m_batt_lang__checker_FuncInfo(self->prog.funcs, self->cur_func_id, __FILE__, __LINE__), true, false, inner);
        }
        _batt_call_fn_batt_m_codegen_Emitter_emit_unwind_arenas(arena, self, b, INT64_C(0), inner, __FILE__, __LINE__);
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("return _batt_result;") }, 2));
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
    } else {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("return "), val_code, BATT_TEXT(";") }, 4));
    }
}

static void batt_m_codegen_Emitter_emit_propagate_variant(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__diag_Pos pos, batt_text mvar, int64_t enum_tid, batt_m_batt_lang__checker_NamedType et, int64_t ret_enum_tid, batt_m_batt_lang__checker_NamedType ret_et, int64_t idx, batt_text indent) {
    if (enum_tid == ret_enum_tid) {
        batt_m_codegen_Emitter_emit_return_val(arena, self, b, pos, mvar, indent);
        return;
    }
    if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
        batt_text ev_name = _batt_slice_get_m_batt_lang__checker_EnumValueInfo(et.enum_values, idx, __FILE__, __LINE__).name;
        batt_m_codegen_Emitter_emit_return_val(arena, self, b, pos, batt_text_join(arena, (const batt_text[]){ ret_et.cname, BATT_TEXT("_"), ev_name }, 3), indent);
        return;
    }
    batt_m_batt_lang__checker_VariantInfo vi = _batt_slice_get_m_batt_lang__checker_VariantInfo(et.variants, idx, __FILE__, __LINE__);
    if (vi.has_payload) {
        int64_t rvidx = batt_m_codegen_fn_find_variant_idx(arena, ret_et, vi.name);
        batt_m_batt_lang__checker_VariantInfo rvi = _batt_slice_get_m_batt_lang__checker_VariantInfo(ret_et.variants, rvidx, __FILE__, __LINE__);
        batt_text raw_payload = batt_text_join(arena, (const batt_text[]){ mvar, BATT_TEXT(".data."), vi.name }, 3);
        if (batt_m_codegen_fn_is_refined_type(arena, self->prog.types, rvi.payload) && (vi.payload.type_id != rvi.payload.type_id)) {
            batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, pos, rvi.payload, raw_payload, indent);
        }
        batt_text payload_code = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, raw_payload, vi.payload, rvi.payload);
        batt_text val_code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), ret_et.cname, BATT_TEXT("){ .tag = "), ret_et.cname, BATT_TEXT("_tag_"), vi.name, BATT_TEXT(", .data = { ."), vi.name, BATT_TEXT(" = "), payload_code, BATT_TEXT(" } }") }, 11);
        batt_m_codegen_Emitter_emit_return_val(arena, self, b, pos, val_code, indent);
    } else {
        batt_text val_code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), ret_et.cname, BATT_TEXT("){ .tag = "), ret_et.cname, BATT_TEXT("_tag_"), vi.name, BATT_TEXT(" }") }, 7);
        batt_m_codegen_Emitter_emit_return_val(arena, self, b, pos, val_code, indent);
    }
}

static void batt_m_codegen_Emitter_emit_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__ast_Stmt stmt, batt_text indent) {
    self->cur_indent = indent;
    {
        batt_m_batt_lang__ast_Stmt _batt_m_178 = stmt;
        switch (_batt_m_178.tag) {
        case batt_m_batt_lang__ast_Stmt_tag_Let: {
            batt_m_batt_lang__ast_LetStmt s = _batt_m_178.data.Let;
            bool has_exp = false;
            batt_m_batt_lang__checker_Type target_t = batt_m_codegen_fn_void_t(arena);
            {
                batt_m_batt_lang__ast_OptTypeExpr _batt_m_179 = s.typ;
                if (_batt_m_179.tag == batt_m_batt_lang__ast_OptTypeExpr_tag_Some) {
                    batt_m_batt_lang__ast_TypeExpr te = _batt_m_179.data.Some;
                    target_t = batt_m_codegen_Emitter_resolve_type_expr(arena, self, te);
                    has_exp = true;
                }
            }
            batt_m_codegen_EmittedExpr val = batt_m_codegen_Emitter_emit_expr_expected(arena, self, s.value, has_exp, target_t);
            batt_m_batt_lang__checker_Type final_t = val.typ;
            batt_text code = val.code;
            if (has_exp) {
                final_t = target_t;
                code = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, val.code, val.typ, target_t);
            }
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, s.pos.file, s.pos.line);
            if (batt_text_eq(s.name, BATT_TEXT("_"))) {
                if (batt_m_codegen_fn_is_refined_type(arena, self->prog.types, final_t)) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
                    batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, inner);
                    batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, final_t), BATT_TEXT("_batt_discard"));
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), code, BATT_TEXT(";") }, 3));
                    batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, s.pos, final_t, BATT_TEXT("_batt_discard"), inner);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
                } else {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, code, BATT_TEXT(";") }, 3));
                }
            } else {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, indent);
                batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, final_t), s.name);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), code, BATT_TEXT(";") }, 3));
                batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, s.pos, final_t, s.name, indent);
                _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, s.name, final_t, __FILE__, __LINE__);
            }
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Assign: {
            batt_m_batt_lang__ast_AssignStmt s = _batt_m_178.data.Assign;
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, s.pos.file, s.pos.line);
            {
                batt_m_batt_lang__ast_AssignTarget _batt_m_180 = s.target;
                switch (_batt_m_180.tag) {
                case batt_m_batt_lang__ast_AssignTarget_tag_PtrField: {
                    batt_m_batt_lang__ast_PtrFieldTarget pf = _batt_m_180.data.PtrField;
                    batt_m_batt_lang__checker_FuncInfo fi = _batt_slice_get_m_batt_lang__checker_FuncInfo(self->prog.funcs, self->cur_func_id, __FILE__, __LINE__);
                    batt_m_batt_lang__checker_Type pt = (batt_m_batt_lang__checker_Type){ .is_ptr = true, .is_slice = false, .is_mut = fi.recv_mutate, .type_id = fi.recv_type_id };
                    if (!batt_text_eq(pf.ptr_name, BATT_TEXT("self"))) {
                        int64_t vi = batt_m_codegen_Emitter_lookup_var(arena, self, pf.ptr_name);
                        pt = _batt_mut_slice_get_m_codegen_ScopeVar(self->vars, vi, __FILE__, __LINE__).typ;
                    }
                    int64_t u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, pt.type_id, __FILE__, __LINE__);
                    int64_t fidx = batt_m_codegen_fn_find_field_idx(arena, _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__), pf.field_name);
                    batt_m_batt_lang__checker_Type ft = _batt_slice_get_m_batt_lang__checker_FieldInfo(_batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__).fields, fidx, __FILE__, __LINE__).typ;
                    {
                        batt_m_batt_lang__ast_OptExpr _batt_m_181 = pf.index;
                        switch (_batt_m_181.tag) {
                        case batt_m_batt_lang__ast_OptExpr_tag_Some: {
                            const batt_m_batt_lang__ast_Expr *idx_e = _batt_m_181.data.Some;
                            batt_m_codegen_EmittedExpr idx_r = batt_m_codegen_Emitter_emit_expr(arena, self, idx_e);
                            batt_m_batt_lang__checker_Type elem_t = batt_m_codegen_fn_val_t(arena, ft.type_id);
                            batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, s.value, elem_t);
                            batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("mut_set"), BATT_TEXT("BATT_DEFINE_MUT_SLICE_SET"), ft.type_id);
                            batt_text sk = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, ft.type_id, __FILE__, __LINE__).slice_key;
                            if (batt_m_codegen_fn_is_refined_type(arena, self->prog.types, elem_t)) {
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
                                batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
                                batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, elem_t), BATT_TEXT("_batt_v"));
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 3));
                                batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, s.pos, elem_t, BATT_TEXT("_batt_v"), batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    _batt_mut_slice_set_"), sk, BATT_TEXT("("), pf.ptr_name, BATT_TEXT("->"), pf.field_name, BATT_TEXT(", "), idx_r.code, BATT_TEXT(", _batt_v, __FILE__, __LINE__);") }, 10));
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
                            } else {
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_batt_mut_slice_set_"), sk, BATT_TEXT("("), pf.ptr_name, BATT_TEXT("->"), pf.field_name, BATT_TEXT(", "), idx_r.code, BATT_TEXT(", "), val_code, BATT_TEXT(", __FILE__, __LINE__);") }, 12));
                            }
                            break;
                        }
                        case batt_m_batt_lang__ast_OptExpr_tag_None: {
                            batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, s.value, ft);
                            batt_text lhs = batt_text_join(arena, (const batt_text[]){ pf.ptr_name, BATT_TEXT("->"), pf.field_name }, 3);
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, lhs, BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 5));
                            batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, s.pos, ft, lhs, indent);
                            break;
                        }
                        }
                    }
                    break;
                }
                case batt_m_batt_lang__ast_AssignTarget_tag_Index: {
                    batt_m_batt_lang__ast_IndexTarget ix = _batt_m_180.data.Index;
                    int64_t vi = batt_m_codegen_Emitter_lookup_var(arena, self, ix.name);
                    batt_m_batt_lang__checker_Type st = _batt_mut_slice_get_m_codegen_ScopeVar(self->vars, vi, __FILE__, __LINE__).typ;
                    batt_m_batt_lang__checker_Type elem_t = batt_m_codegen_fn_val_t(arena, st.type_id);
                    batt_m_codegen_EmittedExpr idx_r = batt_m_codegen_Emitter_emit_expr(arena, self, ix.index);
                    batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, s.value, elem_t);
                    batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("mut_set"), BATT_TEXT("BATT_DEFINE_MUT_SLICE_SET"), st.type_id);
                    batt_text sk = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, st.type_id, __FILE__, __LINE__).slice_key;
                    if (batt_m_codegen_fn_is_refined_type(arena, self->prog.types, elem_t)) {
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
                        batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
                        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, elem_t), BATT_TEXT("_batt_v"));
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 3));
                        batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, s.pos, elem_t, BATT_TEXT("_batt_v"), batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    _batt_mut_slice_set_"), sk, BATT_TEXT("("), ix.name, BATT_TEXT(", "), idx_r.code, BATT_TEXT(", _batt_v, __FILE__, __LINE__);") }, 8));
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
                    } else {
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_batt_mut_slice_set_"), sk, BATT_TEXT("("), ix.name, BATT_TEXT(", "), idx_r.code, BATT_TEXT(", "), val_code, BATT_TEXT(", __FILE__, __LINE__);") }, 10));
                    }
                    break;
                }
                case batt_m_batt_lang__ast_AssignTarget_tag_Deref: {
                    const batt_m_batt_lang__ast_Expr *de = _batt_m_180.data.Deref;
                    batt_m_codegen_EmittedExpr dr = batt_m_codegen_Emitter_emit_expr(arena, self, de);
                    batt_m_batt_lang__checker_Type target_t = batt_m_codegen_fn_val_t(arena, dr.typ.type_id);
                    batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, s.value, target_t);
                    batt_text lhs = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*("), dr.code, BATT_TEXT(")") }, 3);
                    {
                        batt_m_batt_lang__ast_Expr _batt_m_182 = *de;
                        switch (_batt_m_182.tag) {
                        case batt_m_batt_lang__ast_Expr_tag_Ident:
                        case batt_m_batt_lang__ast_Expr_tag_SelfExpr:
                        case batt_m_batt_lang__ast_Expr_tag_Selector: {
                            lhs = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*"), dr.code }, 2);
                            break;
                        }
                        default: {
                            break;
                        }
                        }
                    }
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, lhs, BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 5));
                    batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, s.pos, target_t, lhs, indent);
                    break;
                }
                case batt_m_batt_lang__ast_AssignTarget_tag_Var: {
                    batt_slice_text parts = _batt_m_180.data.Var;
                    int64_t vi = batt_m_codegen_Emitter_lookup_var(arena, self, _batt_slice_get_text(parts, INT64_C(0), __FILE__, __LINE__));
                    batt_m_batt_lang__checker_Type cur_t = _batt_mut_slice_get_m_codegen_ScopeVar(self->vars, vi, __FILE__, __LINE__).typ;
                    batt_m_util__strbuf_StrBuf *lhs_b = batt_m_util__strbuf_make(arena);
                    batt_m_util__strbuf_StrBuf_push_text(arena, lhs_b, _batt_slice_get_text(parts, INT64_C(0), __FILE__, __LINE__));
                    {
                        int64_t _batt_e_183 = (int64_t)parts.len;
                        for (int64_t pi = INT64_C(1); pi < _batt_e_183; pi++) {
                            int64_t u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, cur_t.type_id, __FILE__, __LINE__);
                            int64_t fidx = batt_m_codegen_fn_find_field_idx(arena, _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__), _batt_slice_get_text(parts, pi, __FILE__, __LINE__));
                            cur_t = _batt_slice_get_m_batt_lang__checker_FieldInfo(_batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, u, __FILE__, __LINE__).fields, fidx, __FILE__, __LINE__).typ;
                            batt_m_util__strbuf_StrBuf_push_text(arena, lhs_b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("."), _batt_slice_get_text(parts, pi, __FILE__, __LINE__) }, 2));
                        }
                    }
                    batt_text lhs = batt_m_util__strbuf_StrBuf_to_text(arena, lhs_b);
                    batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, s.value, cur_t);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, lhs, BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 5));
                    batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, s.pos, cur_t, lhs, indent);
                    break;
                }
                case batt_m_batt_lang__ast_AssignTarget_tag_Chain: {
                    const batt_m_batt_lang__ast_Expr *lhs_expr = _batt_m_180.data.Chain;
                    {
                        batt_m_batt_lang__ast_Expr _batt_m_184 = *lhs_expr;
                        if (_batt_m_184.tag == batt_m_batt_lang__ast_Expr_tag_Index) {
                            batt_m_batt_lang__ast_IndexExpr ix = _batt_m_184.data.Index;
                            batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, ix.x);
                            batt_m_batt_lang__checker_Type elem_t = batt_m_codegen_fn_val_t(arena, xr.typ.type_id);
                            batt_m_codegen_EmittedExpr ir = batt_m_codegen_Emitter_emit_expr_expected(arena, self, ix.index, true, batt_m_codegen_fn_val_t(arena, INT64_C(2)));
                            batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, s.value, elem_t);
                            batt_m_codegen_Emitter_use_slice_op(arena, self, BATT_TEXT("mut_set"), BATT_TEXT("BATT_DEFINE_MUT_SLICE_SET"), xr.typ.type_id);
                            batt_text sk = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, xr.typ.type_id, __FILE__, __LINE__).slice_key;
                            if (batt_m_codegen_fn_is_refined_type(arena, self->prog.types, elem_t)) {
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
                                batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
                                batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, elem_t), BATT_TEXT("_batt_v"));
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 3));
                                batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, s.pos, elem_t, BATT_TEXT("_batt_v"), batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    _batt_mut_slice_set_"), sk, BATT_TEXT("("), xr.code, BATT_TEXT(", "), ir.code, BATT_TEXT(", _batt_v, __FILE__, __LINE__);") }, 8));
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
                            } else {
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_batt_mut_slice_set_"), sk, BATT_TEXT("("), xr.code, BATT_TEXT(", "), ir.code, BATT_TEXT(", "), val_code, BATT_TEXT(", __FILE__, __LINE__);") }, 10));
                            }
                        } else {
                            batt_m_codegen_EmittedExpr lr = batt_m_codegen_Emitter_emit_lvalue_expr(arena, self, lhs_expr);
                            batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, s.value, lr.typ);
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, lr.code, BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 5));
                            batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, s.pos, lr.typ, lr.code, indent);
                        }
                    }
                    break;
                }
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_LetElse: {
            batt_m_batt_lang__ast_LetElseStmt s = _batt_m_178.data.LetElse;
            batt_m_codegen_EmittedExpr tr = batt_m_codegen_Emitter_emit_expr(arena, self, s.value);
            int64_t enum_tid = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, tr.typ.type_id, __FILE__, __LINE__);
            batt_m_batt_lang__checker_NamedType et = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, enum_tid, __FILE__, __LINE__);
            batt_text mvar = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_m_"), batt_i64_to_text(arena, self->match_seq) }, 2);
            self->match_seq = batt_add_i64(self->match_seq, INT64_C(1));
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, s.pos.file, s.pos.line);
            batt_m_util__strbuf_StrBuf_push_text(arena, b, indent);
            batt_m_codegen_fn_push_param_decl(arena, b, et.cname, mvar);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), tr.code, BATT_TEXT(";") }, 3));
            batt_text sep = BATT_TEXT("_tag_");
            batt_text tag_expr = batt_text_join(arena, (const batt_text[]){ mvar, BATT_TEXT(".tag") }, 2);
            if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                sep = BATT_TEXT("_");
                tag_expr = mvar;
            }
            batt_m_batt_lang__ast_MatchPattern pat = s.pattern;
            batt_text arm_ind = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
            if (s.propagate) {
                batt_m_batt_lang__checker_Type ret_t = self->cur_ret_type;
                if (!self->in_anon_fn && (self->cur_func_id >= INT64_C(0))) {
                    ret_t = _batt_slice_get_m_batt_lang__checker_FuncInfo(self->prog.funcs, self->cur_func_id, __FILE__, __LINE__).sig.return_type;
                }
                int64_t ret_enum_tid = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, ret_t.type_id, __FILE__, __LINE__);
                batt_m_batt_lang__checker_NamedType ret_et = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, ret_enum_tid, __FILE__, __LINE__);
                int64_t total = (int64_t)et.variants.len;
                if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                    total = (int64_t)et.enum_values.len;
                }
                batt_mut_slice_bool handled = _batt_new_slice_fill_bool(arena, false, total, __FILE__, __LINE__);
                int64_t pat_idx = INT64_C(0);
                if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                    pat_idx = batt_m_codegen_fn_find_enum_val_idx(arena, et, pat.item_name);
                } else {
                    pat_idx = batt_m_codegen_fn_find_variant_idx(arena, et, pat.item_name);
                }
                _batt_mut_slice_set_bool(handled, pat_idx, true, __FILE__, __LINE__);
                {
                    batt_slice_m_batt_lang__ast_MatchArm _batt_it_185 = s.else_arms;
                    for (size_t _batt_i_185 = 0; _batt_i_185 < _batt_it_185.len; _batt_i_185++) {
                        batt_m_batt_lang__ast_MatchArm arm = _batt_it_185.ptr[_batt_i_185];
                        {
                            batt_slice_m_batt_lang__ast_MatchPattern _batt_it_186 = arm.patterns;
                            for (size_t _batt_i_186 = 0; _batt_i_186 < _batt_it_186.len; _batt_i_186++) {
                                batt_m_batt_lang__ast_MatchPattern ep = _batt_it_186.ptr[_batt_i_186];
                                if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                                    _batt_mut_slice_set_bool(handled, batt_m_codegen_fn_find_enum_val_idx(arena, et, ep.item_name), true, __FILE__, __LINE__);
                                } else {
                                    _batt_mut_slice_set_bool(handled, batt_m_codegen_fn_find_variant_idx(arena, et, ep.item_name), true, __FILE__, __LINE__);
                                }
                            }
                        }
                    }
                }
                int64_t rem_cnt = INT64_C(0);
                int64_t only_rem = batt_neg_i64(INT64_C(1));
                {
                    int64_t _batt_e_187 = total;
                    for (int64_t idx = INT64_C(0); idx < _batt_e_187; idx++) {
                        if (!_batt_mut_slice_get_bool(handled, idx, __FILE__, __LINE__)) {
                            rem_cnt = batt_add_i64(rem_cnt, INT64_C(1));
                            only_rem = idx;
                        }
                    }
                }
                if (((int64_t)s.else_arms.len == INT64_C(0)) && ((enum_tid == ret_enum_tid) || (rem_cnt == INT64_C(1)))) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("if ("), tag_expr, BATT_TEXT(" != "), et.cname, sep, pat.item_name, BATT_TEXT(") {") }, 8));
                    batt_m_codegen_Emitter_emit_propagate_variant(arena, self, b, s.pos, mvar, enum_tid, et, ret_enum_tid, ret_et, only_rem, arm_ind);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
                } else {
                    batt_text sub_ind = batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("    ") }, 2);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("if ("), tag_expr, BATT_TEXT(" != "), et.cname, sep, pat.item_name, BATT_TEXT(") {") }, 8));
                    {
                        batt_slice_m_batt_lang__ast_MatchArm _batt_it_188 = s.else_arms;
                        for (size_t _batt_i_188 = 0; _batt_i_188 < _batt_it_188.len; _batt_i_188++) {
                            batt_m_batt_lang__ast_MatchArm arm = _batt_it_188.ptr[_batt_i_188];
                            batt_m_util__strbuf_StrBuf *cond_buf = batt_m_util__strbuf_make(arena);
                            {
                                batt_slice_m_batt_lang__ast_MatchPattern _batt_it_189 = arm.patterns;
                                for (size_t _batt_i_189 = 0; _batt_i_189 < _batt_it_189.len; _batt_i_189++) {
                                    int64_t pi = (int64_t)_batt_i_189;
                                    batt_m_batt_lang__ast_MatchPattern ep = _batt_it_189.ptr[_batt_i_189];
                                    if (pi > INT64_C(0)) {
                                        batt_m_util__strbuf_StrBuf_push_text(arena, cond_buf, BATT_TEXT(" || "));
                                    }
                                    batt_m_util__strbuf_StrBuf_push_text(arena, cond_buf, batt_text_join(arena, (const batt_text[]){ tag_expr, BATT_TEXT(" == "), et.cname, sep, ep.item_name }, 5));
                                }
                            }
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("if ("), batt_m_util__strbuf_StrBuf_to_text(arena, cond_buf), BATT_TEXT(") {") }, 4));
                            _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
                            if ((et.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) && ((int64_t)arm.patterns.len == INT64_C(1))) {
                                batt_m_batt_lang__ast_MatchPattern ep0 = _batt_slice_get_m_batt_lang__ast_MatchPattern(arm.patterns, INT64_C(0), __FILE__, __LINE__);
                                if ((batt_text_len(ep0.bind_name) > INT64_C(0)) && !batt_text_eq(ep0.bind_name, BATT_TEXT("_"))) {
                                    int64_t vidx = batt_m_codegen_fn_find_variant_idx(arena, et, ep0.item_name);
                                    batt_m_batt_lang__checker_Type pt = _batt_slice_get_m_batt_lang__checker_VariantInfo(et.variants, vidx, __FILE__, __LINE__).payload;
                                    batt_m_util__strbuf_StrBuf_push_text(arena, b, sub_ind);
                                    batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, pt), ep0.bind_name);
                                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), mvar, BATT_TEXT(".data."), ep0.item_name, BATT_TEXT(";") }, 5));
                                    _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, ep0.bind_name, pt, __FILE__, __LINE__);
                                }
                            }
                            {
                                batt_slice_m_batt_lang__ast_Stmt _batt_it_190 = arm.body->stmts;
                                for (size_t _batt_i_190 = 0; _batt_i_190 < _batt_it_190.len; _batt_i_190++) {
                                    batt_m_batt_lang__ast_Stmt st = _batt_it_190.ptr[_batt_i_190];
                                    batt_m_codegen_Emitter_emit_stmt(arena, self, b, st, sub_ind);
                                }
                            }
                            _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("}") }, 2));
                        }
                    }
                    if ((enum_tid == ret_enum_tid) || (rem_cnt == INT64_C(1))) {
                        batt_m_codegen_Emitter_emit_propagate_variant(arena, self, b, s.pos, mvar, enum_tid, et, ret_enum_tid, ret_et, only_rem, arm_ind);
                    } else {
                        int64_t rem_seen = INT64_C(0);
                        {
                            int64_t _batt_e_191 = total;
                            for (int64_t idx = INT64_C(0); idx < _batt_e_191; idx++) {
                                if (_batt_mut_slice_get_bool(handled, idx, __FILE__, __LINE__)) {
                                    continue;
                                }
                                rem_seen = batt_add_i64(rem_seen, INT64_C(1));
                                batt_text vname = BATT_TEXT("");
                                if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                                    vname = _batt_slice_get_m_batt_lang__checker_EnumValueInfo(et.enum_values, idx, __FILE__, __LINE__).name;
                                } else {
                                    vname = _batt_slice_get_m_batt_lang__checker_VariantInfo(et.variants, idx, __FILE__, __LINE__).name;
                                }
                                if (rem_seen == rem_cnt) {
                                    batt_m_codegen_Emitter_emit_propagate_variant(arena, self, b, s.pos, mvar, enum_tid, et, ret_enum_tid, ret_et, idx, arm_ind);
                                } else {
                                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("if ("), tag_expr, BATT_TEXT(" == "), et.cname, sep, vname, BATT_TEXT(") {") }, 8));
                                    batt_m_codegen_Emitter_emit_propagate_variant(arena, self, b, s.pos, mvar, enum_tid, et, ret_enum_tid, ret_et, idx, sub_ind);
                                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("}") }, 2));
                                }
                            }
                        }
                    }
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
                }
            } else if (!s.has_arms) {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("if ("), tag_expr, BATT_TEXT(" != "), et.cname, sep, pat.item_name, BATT_TEXT(") {") }, 8));
                batt_m_codegen_Emitter_emit_block_stmts(arena, self, b, s.else_block->stmts, arm_ind);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            } else if ((int64_t)s.else_arms.len == INT64_C(1)) {
                batt_m_batt_lang__ast_MatchArm arm = _batt_slice_get_m_batt_lang__ast_MatchArm(s.else_arms, INT64_C(0), __FILE__, __LINE__);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("if ("), tag_expr, BATT_TEXT(" != "), et.cname, sep, pat.item_name, BATT_TEXT(") {") }, 8));
                _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
                if ((!arm.is_wildcard && (et.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) && ((int64_t)arm.patterns.len == INT64_C(1))) {
                    batt_m_batt_lang__ast_MatchPattern ep0 = _batt_slice_get_m_batt_lang__ast_MatchPattern(arm.patterns, INT64_C(0), __FILE__, __LINE__);
                    if ((batt_text_len(ep0.bind_name) > INT64_C(0)) && !batt_text_eq(ep0.bind_name, BATT_TEXT("_"))) {
                        int64_t vidx = batt_m_codegen_fn_find_variant_idx(arena, et, ep0.item_name);
                        batt_m_batt_lang__checker_Type pt = _batt_slice_get_m_batt_lang__checker_VariantInfo(et.variants, vidx, __FILE__, __LINE__).payload;
                        batt_m_util__strbuf_StrBuf_push_text(arena, b, arm_ind);
                        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, pt), ep0.bind_name);
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), mvar, BATT_TEXT(".data."), ep0.item_name, BATT_TEXT(";") }, 5));
                        _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, ep0.bind_name, pt, __FILE__, __LINE__);
                    }
                }
                {
                    batt_slice_m_batt_lang__ast_Stmt _batt_it_192 = arm.body->stmts;
                    for (size_t _batt_i_192 = 0; _batt_i_192 < _batt_it_192.len; _batt_i_192++) {
                        batt_m_batt_lang__ast_Stmt st = _batt_it_192.ptr[_batt_i_192];
                        batt_m_codegen_Emitter_emit_stmt(arena, self, b, st, arm_ind);
                    }
                }
                _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            } else {
                batt_text sub_ind = batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("    ") }, 2);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("if ("), tag_expr, BATT_TEXT(" != "), et.cname, sep, pat.item_name, BATT_TEXT(") {") }, 8));
                {
                    batt_slice_m_batt_lang__ast_MatchArm _batt_it_193 = s.else_arms;
                    for (size_t _batt_i_193 = 0; _batt_i_193 < _batt_it_193.len; _batt_i_193++) {
                        int64_t ai = (int64_t)_batt_i_193;
                        batt_m_batt_lang__ast_MatchArm arm = _batt_it_193.ptr[_batt_i_193];
                        bool is_last = (arm.is_wildcard || (ai == batt_sub_i64((int64_t)s.else_arms.len, INT64_C(1))));
                        batt_text body_ind = sub_ind;
                        if (is_last) {
                            body_ind = arm_ind;
                        } else {
                            batt_m_util__strbuf_StrBuf *cond_buf = batt_m_util__strbuf_make(arena);
                            {
                                batt_slice_m_batt_lang__ast_MatchPattern _batt_it_194 = arm.patterns;
                                for (size_t _batt_i_194 = 0; _batt_i_194 < _batt_it_194.len; _batt_i_194++) {
                                    int64_t pi = (int64_t)_batt_i_194;
                                    batt_m_batt_lang__ast_MatchPattern ep = _batt_it_194.ptr[_batt_i_194];
                                    if (pi > INT64_C(0)) {
                                        batt_m_util__strbuf_StrBuf_push_text(arena, cond_buf, BATT_TEXT(" || "));
                                    }
                                    batt_m_util__strbuf_StrBuf_push_text(arena, cond_buf, batt_text_join(arena, (const batt_text[]){ tag_expr, BATT_TEXT(" == "), et.cname, sep, ep.item_name }, 5));
                                }
                            }
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("if ("), batt_m_util__strbuf_StrBuf_to_text(arena, cond_buf), BATT_TEXT(") {") }, 4));
                        }
                        _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
                        if ((!arm.is_wildcard && (et.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) && ((int64_t)arm.patterns.len == INT64_C(1))) {
                            batt_m_batt_lang__ast_MatchPattern ep0 = _batt_slice_get_m_batt_lang__ast_MatchPattern(arm.patterns, INT64_C(0), __FILE__, __LINE__);
                            if ((batt_text_len(ep0.bind_name) > INT64_C(0)) && !batt_text_eq(ep0.bind_name, BATT_TEXT("_"))) {
                                int64_t vidx = batt_m_codegen_fn_find_variant_idx(arena, et, ep0.item_name);
                                batt_m_batt_lang__checker_Type pt = _batt_slice_get_m_batt_lang__checker_VariantInfo(et.variants, vidx, __FILE__, __LINE__).payload;
                                batt_m_util__strbuf_StrBuf_push_text(arena, b, body_ind);
                                batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, pt), ep0.bind_name);
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), mvar, BATT_TEXT(".data."), ep0.item_name, BATT_TEXT(";") }, 5));
                                _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, ep0.bind_name, pt, __FILE__, __LINE__);
                            }
                        }
                        {
                            batt_slice_m_batt_lang__ast_Stmt _batt_it_195 = arm.body->stmts;
                            for (size_t _batt_i_195 = 0; _batt_i_195 < _batt_it_195.len; _batt_i_195++) {
                                batt_m_batt_lang__ast_Stmt st = _batt_it_195.ptr[_batt_i_195];
                                batt_m_codegen_Emitter_emit_stmt(arena, self, b, st, body_ind);
                            }
                        }
                        _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
                        if (!is_last) {
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("}") }, 2));
                        }
                    }
                }
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            }
            if (((et.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) && (batt_text_len(pat.bind_name) > INT64_C(0))) && !batt_text_eq(pat.bind_name, BATT_TEXT("_"))) {
                int64_t vidx = batt_m_codegen_fn_find_variant_idx(arena, et, pat.item_name);
                batt_m_batt_lang__checker_Type pt = _batt_slice_get_m_batt_lang__checker_VariantInfo(et.variants, vidx, __FILE__, __LINE__).payload;
                batt_m_util__strbuf_StrBuf_push_text(arena, b, indent);
                batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, pt), pat.bind_name);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), mvar, BATT_TEXT(".data."), pat.item_name, BATT_TEXT(";") }, 5));
                _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, pat.bind_name, pt, __FILE__, __LINE__);
            }
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_If: {
            batt_m_batt_lang__ast_IfStmt s = _batt_m_178.data.If;
            batt_m_codegen_Emitter_emit_if_stmt(arena, self, b, s, indent, false);
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_IfLet: {
            batt_m_batt_lang__ast_IfLetStmt s = _batt_m_178.data.IfLet;
            batt_m_codegen_Emitter_emit_if_let_stmt(arena, self, b, s, indent);
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_While: {
            batt_m_batt_lang__ast_WhileStmt s = _batt_m_178.data.While;
            batt_m_codegen_EmittedExpr cond = batt_m_codegen_Emitter_emit_expr(arena, self, s.cond);
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, s.pos.file, s.pos.line);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("while ("), batt_m_codegen_fn_strip_outer_parens(arena, cond.code), BATT_TEXT(") {") }, 4));
            batt_m_util__list__T_i64_List_push(arena, self->loop_arena_depths, batt_m_util__list__T_text_List_len(arena, self->arena_marks));
            batt_m_codegen_Emitter_emit_block_stmts(arena, self, b, s.body->stmts, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
            _batt_call_fn_batt_m_util__list__T_i64_List_drop(arena, self->loop_arena_depths, __FILE__, __LINE__);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_For: {
            batt_m_batt_lang__ast_ForStmt s = _batt_m_178.data.For;
            int64_t seq = self->match_seq;
            self->match_seq = batt_add_i64(self->match_seq, INT64_C(1));
            batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
            batt_text body_ind = batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("    ") }, 2);
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, s.pos.file, s.pos.line);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
            _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
            if (s.is_range) {
                batt_m_codegen_EmittedExpr sr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, s.iter_expr, true, batt_m_codegen_fn_val_t(arena, INT64_C(2)));
                batt_m_codegen_EmittedExpr er = batt_m_codegen_Emitter_emit_expr_expected(arena, self, s.end_expr, true, batt_m_codegen_fn_val_t(arena, INT64_C(2)));
                batt_text vname = s.val_var;
                if (batt_text_eq(vname, BATT_TEXT("_"))) {
                    vname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_i_"), batt_i64_to_text(arena, seq) }, 2);
                } else {
                    _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, vname, batt_m_codegen_fn_val_t(arena, INT64_C(2)), __FILE__, __LINE__);
                }
                if (s.is_inclusive) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("int64_t _batt_s_"), batt_i64_to_text(arena, seq), BATT_TEXT(" = "), sr.code, BATT_TEXT(";") }, 6));
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("int64_t _batt_e_"), batt_i64_to_text(arena, seq), BATT_TEXT(" = "), er.code, BATT_TEXT(";") }, 6));
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("bool _batt_go_"), batt_i64_to_text(arena, seq), BATT_TEXT(" = (_batt_s_"), batt_i64_to_text(arena, seq), BATT_TEXT(" <= _batt_e_"), batt_i64_to_text(arena, seq), BATT_TEXT(");") }, 8));
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("for (int64_t "), vname, BATT_TEXT(" = _batt_s_"), batt_i64_to_text(arena, seq), BATT_TEXT("; _batt_go_"), batt_i64_to_text(arena, seq), BATT_TEXT("; _batt_go_"), batt_i64_to_text(arena, seq), BATT_TEXT(" = ("), vname, BATT_TEXT(" < _batt_e_"), batt_i64_to_text(arena, seq), BATT_TEXT("), "), vname, BATT_TEXT(" = _batt_go_"), batt_i64_to_text(arena, seq), BATT_TEXT(" ? ("), vname, BATT_TEXT(" + 1) : "), vname, BATT_TEXT(") {") }, 22));
                } else {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("int64_t _batt_e_"), batt_i64_to_text(arena, seq), BATT_TEXT(" = "), er.code, BATT_TEXT(";") }, 6));
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("for (int64_t "), vname, BATT_TEXT(" = "), sr.code, BATT_TEXT("; "), vname, BATT_TEXT(" < _batt_e_"), batt_i64_to_text(arena, seq), BATT_TEXT("; "), vname, BATT_TEXT("++) {") }, 12));
                }
            } else {
                batt_m_codegen_EmittedExpr ir = batt_m_codegen_Emitter_emit_expr(arena, self, s.iter_expr);
                batt_text iter_ct = batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, ir.typ);
                batt_text it_var = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_it_"), batt_i64_to_text(arena, seq) }, 2);
                batt_text idx_c = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_i_"), batt_i64_to_text(arena, seq) }, 2);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, batt_m_codegen_fn_fmt_param_decl(arena, iter_ct, it_var), BATT_TEXT(" = "), ir.code, BATT_TEXT(";") }, 5));
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("for (size_t "), idx_c, BATT_TEXT(" = 0; "), idx_c, BATT_TEXT(" < "), it_var, BATT_TEXT(".len; "), idx_c, BATT_TEXT("++) {") }, 10));
                if (s.has_idx && !batt_text_eq(s.idx_var, BATT_TEXT("_"))) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ body_ind, BATT_TEXT("int64_t "), s.idx_var, BATT_TEXT(" = (int64_t)"), idx_c, BATT_TEXT(";") }, 6));
                    _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, s.idx_var, batt_m_codegen_fn_val_t(arena, INT64_C(2)), __FILE__, __LINE__);
                }
                if (!batt_text_eq(s.val_var, BATT_TEXT("_"))) {
                    batt_m_batt_lang__checker_Type elem_t = batt_m_codegen_fn_val_t(arena, INT64_C(1));
                    if (ir.typ.is_slice) {
                        elem_t = batt_m_codegen_fn_val_t(arena, ir.typ.type_id);
                    }
                    batt_text elem_ct = batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, elem_t);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ body_ind, batt_m_codegen_fn_fmt_param_decl(arena, elem_ct, s.val_var), BATT_TEXT(" = "), it_var, BATT_TEXT(".ptr["), idx_c, BATT_TEXT("];") }, 7));
                    _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, s.val_var, elem_t, __FILE__, __LINE__);
                }
            }
            batt_m_util__list__T_i64_List_push(arena, self->loop_arena_depths, batt_m_util__list__T_text_List_len(arena, self->arena_marks));
            batt_m_codegen_Emitter_emit_block_stmts(arena, self, b, s.body->stmts, body_ind);
            _batt_call_fn_batt_m_util__list__T_i64_List_drop(arena, self->loop_arena_depths, __FILE__, __LINE__);
            _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Arena: {
            batt_m_batt_lang__ast_ArenaStmt s = _batt_m_178.data.Arena;
            batt_text mark_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_am_"), batt_i64_to_text(arena, self->arena_seq) }, 2);
            self->arena_seq = batt_add_i64(self->arena_seq, INT64_C(1));
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, s.pos.file, s.pos.line);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
            batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("batt_arena_mark "), mark_name, BATT_TEXT(" = batt_arena_enter(arena);") }, 4));
            batt_m_util__list__T_text_List_push(arena, self->arena_marks, mark_name);
            batt_m_codegen_Emitter_emit_block_stmts(arena, self, b, s.body->stmts, inner);
            _batt_call_fn_batt_m_util__list__T_text_List_drop(arena, self->arena_marks, __FILE__, __LINE__);
            if (!batt_m_codegen_fn_stmts_end_with_return_or_continue(arena, s.body->stmts)) {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("batt_arena_leave(arena, "), mark_name, BATT_TEXT(");") }, 4));
            }
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Break: {
            batt_m_util__diag_Pos pos = _batt_m_178.data.Break;
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, pos.file, pos.line);
            batt_slice_i64 depths = batt_m_util__list__T_i64_List_slice(arena, self->loop_arena_depths);
            int64_t base_d = _batt_slice_get_i64(depths, batt_sub_i64((int64_t)depths.len, INT64_C(1)), __FILE__, __LINE__);
            _batt_call_fn_batt_m_codegen_Emitter_emit_unwind_arenas(arena, self, b, base_d, indent, __FILE__, __LINE__);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("break;") }, 2));
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Continue: {
            batt_m_util__diag_Pos pos = _batt_m_178.data.Continue;
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, pos.file, pos.line);
            batt_slice_i64 depths = batt_m_util__list__T_i64_List_slice(arena, self->loop_arena_depths);
            int64_t base_d = _batt_slice_get_i64(depths, batt_sub_i64((int64_t)depths.len, INT64_C(1)), __FILE__, __LINE__);
            _batt_call_fn_batt_m_codegen_Emitter_emit_unwind_arenas(arena, self, b, base_d, indent, __FILE__, __LINE__);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("continue;") }, 2));
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Match: {
            batt_m_batt_lang__ast_MatchStmt s = _batt_m_178.data.Match;
            batt_m_codegen_EmittedExpr tr = batt_m_codegen_Emitter_emit_expr(arena, self, s.target);
            int64_t enum_tid = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, self->prog.types, tr.typ.type_id, __FILE__, __LINE__);
            batt_m_batt_lang__checker_NamedType et = _batt_slice_get_m_batt_lang__checker_NamedType(self->prog.types, enum_tid, __FILE__, __LINE__);
            batt_text mvar = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_m_"), batt_i64_to_text(arena, self->match_seq) }, 2);
            self->match_seq = batt_add_i64(self->match_seq, INT64_C(1));
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, s.pos.file, s.pos.line);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
            batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
            batt_m_util__strbuf_StrBuf_push_text(arena, b, inner);
            batt_m_codegen_fn_push_param_decl(arena, b, et.cname, mvar);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), tr.code, BATT_TEXT(";") }, 3));
            batt_text tag_expr = batt_text_join(arena, (const batt_text[]){ mvar, BATT_TEXT(".tag") }, 2);
            batt_text sep = BATT_TEXT("_tag_");
            if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                tag_expr = mvar;
                sep = BATT_TEXT("_");
            }
            if (((((int64_t)s.arms.len == INT64_C(2)) && !_batt_slice_get_m_batt_lang__ast_MatchArm(s.arms, INT64_C(0), __FILE__, __LINE__).is_wildcard) && ((int64_t)_batt_slice_get_m_batt_lang__ast_MatchArm(s.arms, INT64_C(0), __FILE__, __LINE__).patterns.len == INT64_C(1))) && _batt_slice_get_m_batt_lang__ast_MatchArm(s.arms, INT64_C(1), __FILE__, __LINE__).is_wildcard) {
                batt_m_batt_lang__ast_MatchArm a0 = _batt_slice_get_m_batt_lang__ast_MatchArm(s.arms, INT64_C(0), __FILE__, __LINE__);
                batt_m_batt_lang__ast_MatchArm a1 = _batt_slice_get_m_batt_lang__ast_MatchArm(s.arms, INT64_C(1), __FILE__, __LINE__);
                batt_m_batt_lang__ast_MatchPattern pat0 = _batt_slice_get_m_batt_lang__ast_MatchPattern(a0.patterns, INT64_C(0), __FILE__, __LINE__);
                batt_text body_ind = batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("    ") }, 2);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("if ("), tag_expr, BATT_TEXT(" == "), et.cname, sep, pat0.item_name, BATT_TEXT(") {") }, 8));
                _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
                if (((et.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) && (batt_text_len(pat0.bind_name) > INT64_C(0))) && !batt_text_eq(pat0.bind_name, BATT_TEXT("_"))) {
                    int64_t vidx = batt_m_codegen_fn_find_variant_idx(arena, et, pat0.item_name);
                    batt_m_batt_lang__checker_Type pt = _batt_slice_get_m_batt_lang__checker_VariantInfo(et.variants, vidx, __FILE__, __LINE__).payload;
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, body_ind);
                    batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, pt), pat0.bind_name);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), mvar, BATT_TEXT(".data."), pat0.item_name, BATT_TEXT(";") }, 5));
                    _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, pat0.bind_name, pt, __FILE__, __LINE__);
                }
                {
                    batt_slice_m_batt_lang__ast_Stmt _batt_it_196 = a0.body->stmts;
                    for (size_t _batt_i_196 = 0; _batt_i_196 < _batt_it_196.len; _batt_i_196++) {
                        batt_m_batt_lang__ast_Stmt st = _batt_it_196.ptr[_batt_i_196];
                        batt_m_codegen_Emitter_emit_stmt(arena, self, b, st, body_ind);
                    }
                }
                _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
                if ((int64_t)a1.body->stmts.len > INT64_C(0)) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("} else {") }, 2));
                    _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
                    {
                        batt_slice_m_batt_lang__ast_Stmt _batt_it_197 = a1.body->stmts;
                        for (size_t _batt_i_197 = 0; _batt_i_197 < _batt_it_197.len; _batt_i_197++) {
                            batt_m_batt_lang__ast_Stmt st = _batt_it_197.ptr[_batt_i_197];
                            batt_m_codegen_Emitter_emit_stmt(arena, self, b, st, body_ind);
                        }
                    }
                    _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
                }
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
            } else if (batt_m_codegen_fn_arms_contain_loop_break(arena, s.arms)) {
                batt_text body_ind = batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("    ") }, 2);
                {
                    batt_slice_m_batt_lang__ast_MatchArm _batt_it_198 = s.arms;
                    for (size_t _batt_i_198 = 0; _batt_i_198 < _batt_it_198.len; _batt_i_198++) {
                        batt_m_batt_lang__ast_MatchArm arm = _batt_it_198.ptr[_batt_i_198];
                        batt_m_util__strbuf_StrBuf *cond_buf = batt_m_util__strbuf_make(arena);
                        if (arm.is_wildcard) {
                            bool first_neg = true;
                            {
                                batt_slice_m_batt_lang__ast_MatchArm _batt_it_199 = s.arms;
                                for (size_t _batt_i_199 = 0; _batt_i_199 < _batt_it_199.len; _batt_i_199++) {
                                    batt_m_batt_lang__ast_MatchArm prev_arm = _batt_it_199.ptr[_batt_i_199];
                                    if (prev_arm.is_wildcard) {
                                        continue;
                                    }
                                    {
                                        batt_slice_m_batt_lang__ast_MatchPattern _batt_it_200 = prev_arm.patterns;
                                        for (size_t _batt_i_200 = 0; _batt_i_200 < _batt_it_200.len; _batt_i_200++) {
                                            batt_m_batt_lang__ast_MatchPattern ep = _batt_it_200.ptr[_batt_i_200];
                                            if (!first_neg) {
                                                batt_m_util__strbuf_StrBuf_push_text(arena, cond_buf, BATT_TEXT(" && "));
                                            }
                                            batt_m_util__strbuf_StrBuf_push_text(arena, cond_buf, batt_text_join(arena, (const batt_text[]){ tag_expr, BATT_TEXT(" != "), et.cname, sep, ep.item_name }, 5));
                                            first_neg = false;
                                        }
                                    }
                                }
                            }
                        } else {
                            {
                                batt_slice_m_batt_lang__ast_MatchPattern _batt_it_201 = arm.patterns;
                                for (size_t _batt_i_201 = 0; _batt_i_201 < _batt_it_201.len; _batt_i_201++) {
                                    int64_t pi = (int64_t)_batt_i_201;
                                    batt_m_batt_lang__ast_MatchPattern pat = _batt_it_201.ptr[_batt_i_201];
                                    if (pi > INT64_C(0)) {
                                        batt_m_util__strbuf_StrBuf_push_text(arena, cond_buf, BATT_TEXT(" || "));
                                    }
                                    batt_m_util__strbuf_StrBuf_push_text(arena, cond_buf, batt_text_join(arena, (const batt_text[]){ tag_expr, BATT_TEXT(" == "), et.cname, sep, pat.item_name }, 5));
                                }
                            }
                        }
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("if ("), batt_m_util__strbuf_StrBuf_to_text(arena, cond_buf), BATT_TEXT(") {") }, 4));
                        _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
                        if ((!arm.is_wildcard && (et.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) && ((int64_t)arm.patterns.len == INT64_C(1))) {
                            batt_m_batt_lang__ast_MatchPattern pat0 = _batt_slice_get_m_batt_lang__ast_MatchPattern(arm.patterns, INT64_C(0), __FILE__, __LINE__);
                            if ((batt_text_len(pat0.bind_name) > INT64_C(0)) && !batt_text_eq(pat0.bind_name, BATT_TEXT("_"))) {
                                int64_t vidx = batt_m_codegen_fn_find_variant_idx(arena, et, pat0.item_name);
                                batt_m_batt_lang__checker_Type pt = _batt_slice_get_m_batt_lang__checker_VariantInfo(et.variants, vidx, __FILE__, __LINE__).payload;
                                batt_m_util__strbuf_StrBuf_push_text(arena, b, body_ind);
                                batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, pt), pat0.bind_name);
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), mvar, BATT_TEXT(".data."), pat0.item_name, BATT_TEXT(";") }, 5));
                                _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, pat0.bind_name, pt, __FILE__, __LINE__);
                            }
                        }
                        {
                            batt_slice_m_batt_lang__ast_Stmt _batt_it_202 = arm.body->stmts;
                            for (size_t _batt_i_202 = 0; _batt_i_202 < _batt_it_202.len; _batt_i_202++) {
                                batt_m_batt_lang__ast_Stmt st = _batt_it_202.ptr[_batt_i_202];
                                batt_m_codegen_Emitter_emit_stmt(arena, self, b, st, body_ind);
                            }
                        }
                        _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
                    }
                }
            } else {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("switch ("), tag_expr, BATT_TEXT(") {") }, 4));
                {
                    batt_slice_m_batt_lang__ast_MatchArm _batt_it_203 = s.arms;
                    for (size_t _batt_i_203 = 0; _batt_i_203 < _batt_it_203.len; _batt_i_203++) {
                        batt_m_batt_lang__ast_MatchArm arm = _batt_it_203.ptr[_batt_i_203];
                        if (arm.is_wildcard) {
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("default: {") }, 2));
                        } else {
                            {
                                batt_slice_m_batt_lang__ast_MatchPattern _batt_it_204 = arm.patterns;
                                for (size_t _batt_i_204 = 0; _batt_i_204 < _batt_it_204.len; _batt_i_204++) {
                                    int64_t pi = (int64_t)_batt_i_204;
                                    batt_m_batt_lang__ast_MatchPattern pat = _batt_it_204.ptr[_batt_i_204];
                                    if (pi == batt_sub_i64((int64_t)arm.patterns.len, INT64_C(1))) {
                                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("case "), et.cname, sep, pat.item_name, BATT_TEXT(": {") }, 6));
                                    } else {
                                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("case "), et.cname, sep, pat.item_name, BATT_TEXT(":") }, 6));
                                    }
                                }
                            }
                        }
                        batt_text body_ind = batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("    ") }, 2);
                        _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
                        if ((!arm.is_wildcard && (et.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) && ((int64_t)arm.patterns.len == INT64_C(1))) {
                            batt_m_batt_lang__ast_MatchPattern pat0 = _batt_slice_get_m_batt_lang__ast_MatchPattern(arm.patterns, INT64_C(0), __FILE__, __LINE__);
                            if ((batt_text_len(pat0.bind_name) > INT64_C(0)) && !batt_text_eq(pat0.bind_name, BATT_TEXT("_"))) {
                                int64_t vidx = batt_m_codegen_fn_find_variant_idx(arena, et, pat0.item_name);
                                batt_m_batt_lang__checker_Type pt = _batt_slice_get_m_batt_lang__checker_VariantInfo(et.variants, vidx, __FILE__, __LINE__).payload;
                                batt_m_util__strbuf_StrBuf_push_text(arena, b, body_ind);
                                batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, self->prog.types, pt), pat0.bind_name);
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), mvar, BATT_TEXT(".data."), pat0.item_name, BATT_TEXT(";") }, 5));
                                _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, pat0.bind_name, pt, __FILE__, __LINE__);
                            }
                        }
                        {
                            batt_slice_m_batt_lang__ast_Stmt _batt_it_205 = arm.body->stmts;
                            for (size_t _batt_i_205 = 0; _batt_i_205 < _batt_it_205.len; _batt_i_205++) {
                                batt_m_batt_lang__ast_Stmt st = _batt_it_205.ptr[_batt_i_205];
                                batt_m_codegen_Emitter_emit_stmt(arena, self, b, st, body_ind);
                            }
                        }
                        _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
                        if (!batt_m_codegen_fn_stmts_end_with_return_or_continue(arena, arm.body->stmts)) {
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ body_ind, BATT_TEXT("break;") }, 2));
                        }
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
                    }
                }
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
            }
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Call: {
            batt_m_batt_lang__ast_CallStmt s = _batt_m_178.data.Call;
            batt_m_codegen_EmittedExpr er = batt_m_codegen_Emitter_emit_expr(arena, self, s.expr);
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, s.pos.file, s.pos.line);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, er.code, BATT_TEXT(";") }, 3));
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Assert: {
            batt_m_batt_lang__ast_AssertStmt s = _batt_m_178.data.Assert;
            batt_m_codegen_EmittedExpr cond = batt_m_codegen_Emitter_emit_expr(arena, self, s.cond);
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, s.pos.file, s.pos.line);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("if (!("), batt_m_codegen_fn_strip_outer_parens(arena, cond.code), BATT_TEXT(")) {") }, 4));
            batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
            if (s.has_msg) {
                batt_m_codegen_EmittedExpr mr = batt_m_codegen_Emitter_emit_expr(arena, self, s.msg);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("batt_text _batt_amsg = "), mr.code, BATT_TEXT(";") }, 4));
                batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("batt_assert_fail(\"") }, 2));
                batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, s.pos.file);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("\", "), batt_i64_to_text(arena, s.pos.line), BATT_TEXT(", (const char *)_batt_amsg.ptr, _batt_amsg.len);") }, 3));
            } else {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("batt_assert_fail(\"") }, 2));
                batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, s.pos.file);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("\", "), batt_i64_to_text(arena, s.pos.line), BATT_TEXT(", \"\", 0);") }, 3));
            }
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Return: {
            batt_m_batt_lang__ast_ReturnStmt s = _batt_m_178.data.Return;
            bool has_ens = false;
            batt_m_batt_lang__checker_Type ret_t = self->cur_ret_type;
            if (!self->in_anon_fn && (self->cur_func_id >= INT64_C(0))) {
                batt_m_batt_lang__checker_FuncInfo fi = _batt_slice_get_m_batt_lang__checker_FuncInfo(self->prog.funcs, self->cur_func_id, __FILE__, __LINE__);
                has_ens = batt_m_codegen_fn_func_has_ensures(arena, self->prog, fi);
                ret_t = fi.sig.return_type;
            }
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, s.pos.file, s.pos.line);
            {
                batt_m_batt_lang__ast_OptExpr _batt_m_206 = s.value;
                switch (_batt_m_206.tag) {
                case batt_m_batt_lang__ast_OptExpr_tag_None: {
                    if (has_ens) {
                        batt_m_codegen_Emitter_emit_func_contracts(arena, self, b, _batt_slice_get_m_batt_lang__checker_FuncInfo(self->prog.funcs, self->cur_func_id, __FILE__, __LINE__), true, false, indent);
                    }
                    _batt_call_fn_batt_m_codegen_Emitter_emit_unwind_arenas(arena, self, b, INT64_C(0), indent, __FILE__, __LINE__);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("return;") }, 2));
                    break;
                }
                case batt_m_batt_lang__ast_OptExpr_tag_Some: {
                    const batt_m_batt_lang__ast_Expr *val_expr = _batt_m_206.data.Some;
                    batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, val_expr, ret_t);
                    batt_m_codegen_Emitter_emit_return_val(arena, self, b, s.pos, val_code, indent);
                    break;
                }
                }
            }
            break;
        }
        }
    }
}
