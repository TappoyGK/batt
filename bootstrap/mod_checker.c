#include "_batt_plat.h"
#include "mod_checker.h"
#include "mod_ast.h"
#include "mod_diag.h"
#include "mod_loader.h"
#include "mod_strbuf.h"
#include "mod_token.h"

typedef struct batt_m_checker_UseBinding batt_m_checker_UseBinding;
typedef struct batt_m_checker_VarInfo batt_m_checker_VarInfo;
typedef struct batt_m_checker_EffParamInfo batt_m_checker_EffParamInfo;
typedef struct batt_m_checker_Checker batt_m_checker_Checker;
typedef struct batt_m_checker_ExprRes batt_m_checker_ExprRes;
BATT_DECLARE_SLICE(m_checker_UseBinding, batt_m_checker_UseBinding)
BATT_DECLARE_SLICE(m_checker_VarInfo, batt_m_checker_VarInfo)
BATT_DECLARE_SLICE(m_checker_EffParamInfo, batt_m_checker_EffParamInfo)
BATT_DECLARE_SLICE(m_checker_Checker, batt_m_checker_Checker)
BATT_DECLARE_SLICE(m_checker_ExprRes, batt_m_checker_ExprRes)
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
    batt_slice_m_loader_Module raw_mods;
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
static int64_t batt_m_checker_Checker_lookup_type_in_canon(batt_arena *arena, batt_m_checker_Checker *self, batt_m_diag_Pos pos, batt_text canon_mod, batt_text name);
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

#ifndef _BATT_OP_get_m_loader_Module
#define _BATT_OP_get_m_loader_Module
BATT_DEFINE_SLICE_GET(m_loader_Module, batt_m_loader_Module)
#endif
#ifndef _BATT_OP_mut_sub_m_checker_NamedType
#define _BATT_OP_mut_sub_m_checker_NamedType
BATT_DEFINE_MUT_SLICE_SUB(m_checker_NamedType, batt_m_checker_NamedType)
#endif
#ifndef _BATT_OP_as_ro_m_checker_NamedType
#define _BATT_OP_as_ro_m_checker_NamedType
BATT_DEFINE_SLICE_AS_RO(m_checker_NamedType, batt_m_checker_NamedType)
#endif
#ifndef _BATT_OP_mut_sub_m_checker_ModuleInfo
#define _BATT_OP_mut_sub_m_checker_ModuleInfo
BATT_DEFINE_MUT_SLICE_SUB(m_checker_ModuleInfo, batt_m_checker_ModuleInfo)
#endif
#ifndef _BATT_OP_as_ro_m_checker_ModuleInfo
#define _BATT_OP_as_ro_m_checker_ModuleInfo
BATT_DEFINE_SLICE_AS_RO(m_checker_ModuleInfo, batt_m_checker_ModuleInfo)
#endif
#ifndef _BATT_OP_mut_sub_m_checker_EntryInfo
#define _BATT_OP_mut_sub_m_checker_EntryInfo
BATT_DEFINE_MUT_SLICE_SUB(m_checker_EntryInfo, batt_m_checker_EntryInfo)
#endif
#ifndef _BATT_OP_as_ro_m_checker_EntryInfo
#define _BATT_OP_as_ro_m_checker_EntryInfo
BATT_DEFINE_SLICE_AS_RO(m_checker_EntryInfo, batt_m_checker_EntryInfo)
#endif
#ifndef _BATT_OP_mut_sub_m_checker_FuncInfo
#define _BATT_OP_mut_sub_m_checker_FuncInfo
BATT_DEFINE_MUT_SLICE_SUB(m_checker_FuncInfo, batt_m_checker_FuncInfo)
#endif
#ifndef _BATT_OP_as_ro_m_checker_FuncInfo
#define _BATT_OP_as_ro_m_checker_FuncInfo
BATT_DEFINE_SLICE_AS_RO(m_checker_FuncInfo, batt_m_checker_FuncInfo)
#endif
#ifndef _BATT_OP_mut_get_m_checker_ModuleInfo
#define _BATT_OP_mut_get_m_checker_ModuleInfo
BATT_DEFINE_MUT_SLICE_GET(m_checker_ModuleInfo, batt_m_checker_ModuleInfo)
#endif
#ifndef _BATT_OP_mut_set_m_checker_ModuleInfo
#define _BATT_OP_mut_set_m_checker_ModuleInfo
BATT_DEFINE_MUT_SLICE_SET(m_checker_ModuleInfo, batt_m_checker_ModuleInfo)
#endif
#ifndef _BATT_OP_get_m_ast_Enumerator
#define _BATT_OP_get_m_ast_Enumerator
BATT_DEFINE_SLICE_GET(m_ast_Enumerator, batt_m_ast_Enumerator)
#endif
#ifndef _BATT_OP_mut_get_m_checker_NamedType
#define _BATT_OP_mut_get_m_checker_NamedType
BATT_DEFINE_MUT_SLICE_GET(m_checker_NamedType, batt_m_checker_NamedType)
#endif
#ifndef _BATT_OP_new_fill_m_checker_Type
#define _BATT_OP_new_fill_m_checker_Type
BATT_DEFINE_NEW_SLICE_FILL(m_checker_Type, batt_m_checker_Type)
#endif
#ifndef _BATT_OP_get_m_ast_Param
#define _BATT_OP_get_m_ast_Param
BATT_DEFINE_SLICE_GET(m_ast_Param, batt_m_ast_Param)
#endif
#ifndef _BATT_OP_mut_set_m_checker_Type
#define _BATT_OP_mut_set_m_checker_Type
BATT_DEFINE_MUT_SLICE_SET(m_checker_Type, batt_m_checker_Type)
#endif
#ifndef _BATT_OP_mut_sub_m_checker_Type
#define _BATT_OP_mut_sub_m_checker_Type
BATT_DEFINE_MUT_SLICE_SUB(m_checker_Type, batt_m_checker_Type)
#endif
#ifndef _BATT_OP_as_ro_m_checker_Type
#define _BATT_OP_as_ro_m_checker_Type
BATT_DEFINE_SLICE_AS_RO(m_checker_Type, batt_m_checker_Type)
#endif
#ifndef _BATT_OP_get_m_ast_RefinedTypeDecl
#define _BATT_OP_get_m_ast_RefinedTypeDecl
BATT_DEFINE_SLICE_GET(m_ast_RefinedTypeDecl, batt_m_ast_RefinedTypeDecl)
#endif
#ifndef _BATT_OP_mut_set_m_checker_NamedType
#define _BATT_OP_mut_set_m_checker_NamedType
BATT_DEFINE_MUT_SLICE_SET(m_checker_NamedType, batt_m_checker_NamedType)
#endif
#ifndef _BATT_OP_get_m_ast_StructDecl
#define _BATT_OP_get_m_ast_StructDecl
BATT_DEFINE_SLICE_GET(m_ast_StructDecl, batt_m_ast_StructDecl)
#endif
#ifndef _BATT_OP_new_fill_m_checker_FieldInfo
#define _BATT_OP_new_fill_m_checker_FieldInfo
BATT_DEFINE_NEW_SLICE_FILL(m_checker_FieldInfo, batt_m_checker_FieldInfo)
#endif
#ifndef _BATT_OP_get_m_ast_FieldDecl
#define _BATT_OP_get_m_ast_FieldDecl
BATT_DEFINE_SLICE_GET(m_ast_FieldDecl, batt_m_ast_FieldDecl)
#endif
#ifndef _BATT_OP_mut_get_m_checker_FieldInfo
#define _BATT_OP_mut_get_m_checker_FieldInfo
BATT_DEFINE_MUT_SLICE_GET(m_checker_FieldInfo, batt_m_checker_FieldInfo)
#endif
#ifndef _BATT_OP_mut_set_m_checker_FieldInfo
#define _BATT_OP_mut_set_m_checker_FieldInfo
BATT_DEFINE_MUT_SLICE_SET(m_checker_FieldInfo, batt_m_checker_FieldInfo)
#endif
#ifndef _BATT_OP_mut_sub_m_checker_FieldInfo
#define _BATT_OP_mut_sub_m_checker_FieldInfo
BATT_DEFINE_MUT_SLICE_SUB(m_checker_FieldInfo, batt_m_checker_FieldInfo)
#endif
#ifndef _BATT_OP_as_ro_m_checker_FieldInfo
#define _BATT_OP_as_ro_m_checker_FieldInfo
BATT_DEFINE_SLICE_AS_RO(m_checker_FieldInfo, batt_m_checker_FieldInfo)
#endif
#ifndef _BATT_OP_get_m_ast_EnumDecl
#define _BATT_OP_get_m_ast_EnumDecl
BATT_DEFINE_SLICE_GET(m_ast_EnumDecl, batt_m_ast_EnumDecl)
#endif
#ifndef _BATT_OP_new_fill_m_checker_EnumValueInfo
#define _BATT_OP_new_fill_m_checker_EnumValueInfo
BATT_DEFINE_NEW_SLICE_FILL(m_checker_EnumValueInfo, batt_m_checker_EnumValueInfo)
#endif
#ifndef _BATT_OP_mut_get_m_checker_EnumValueInfo
#define _BATT_OP_mut_get_m_checker_EnumValueInfo
BATT_DEFINE_MUT_SLICE_GET(m_checker_EnumValueInfo, batt_m_checker_EnumValueInfo)
#endif
#ifndef _BATT_OP_mut_set_m_checker_EnumValueInfo
#define _BATT_OP_mut_set_m_checker_EnumValueInfo
BATT_DEFINE_MUT_SLICE_SET(m_checker_EnumValueInfo, batt_m_checker_EnumValueInfo)
#endif
#ifndef _BATT_OP_mut_sub_m_checker_EnumValueInfo
#define _BATT_OP_mut_sub_m_checker_EnumValueInfo
BATT_DEFINE_MUT_SLICE_SUB(m_checker_EnumValueInfo, batt_m_checker_EnumValueInfo)
#endif
#ifndef _BATT_OP_as_ro_m_checker_EnumValueInfo
#define _BATT_OP_as_ro_m_checker_EnumValueInfo
BATT_DEFINE_SLICE_AS_RO(m_checker_EnumValueInfo, batt_m_checker_EnumValueInfo)
#endif
#ifndef _BATT_OP_new_fill_m_checker_VariantInfo
#define _BATT_OP_new_fill_m_checker_VariantInfo
BATT_DEFINE_NEW_SLICE_FILL(m_checker_VariantInfo, batt_m_checker_VariantInfo)
#endif
#ifndef _BATT_OP_mut_get_m_checker_VariantInfo
#define _BATT_OP_mut_get_m_checker_VariantInfo
BATT_DEFINE_MUT_SLICE_GET(m_checker_VariantInfo, batt_m_checker_VariantInfo)
#endif
#ifndef _BATT_OP_mut_set_m_checker_VariantInfo
#define _BATT_OP_mut_set_m_checker_VariantInfo
BATT_DEFINE_MUT_SLICE_SET(m_checker_VariantInfo, batt_m_checker_VariantInfo)
#endif
#ifndef _BATT_OP_mut_sub_m_checker_VariantInfo
#define _BATT_OP_mut_sub_m_checker_VariantInfo
BATT_DEFINE_MUT_SLICE_SUB(m_checker_VariantInfo, batt_m_checker_VariantInfo)
#endif
#ifndef _BATT_OP_as_ro_m_checker_VariantInfo
#define _BATT_OP_as_ro_m_checker_VariantInfo
BATT_DEFINE_SLICE_AS_RO(m_checker_VariantInfo, batt_m_checker_VariantInfo)
#endif
#ifndef _BATT_OP_get_m_checker_FieldInfo
#define _BATT_OP_get_m_checker_FieldInfo
BATT_DEFINE_SLICE_GET(m_checker_FieldInfo, batt_m_checker_FieldInfo)
#endif
#ifndef _BATT_OP_get_m_checker_VariantInfo
#define _BATT_OP_get_m_checker_VariantInfo
BATT_DEFINE_SLICE_GET(m_checker_VariantInfo, batt_m_checker_VariantInfo)
#endif
#ifndef _BATT_OP_get_m_checker_Type
#define _BATT_OP_get_m_checker_Type
BATT_DEFINE_SLICE_GET(m_checker_Type, batt_m_checker_Type)
#endif
#ifndef _BATT_OP_get_m_ast_ContractClause
#define _BATT_OP_get_m_ast_ContractClause
BATT_DEFINE_SLICE_GET(m_ast_ContractClause, batt_m_ast_ContractClause)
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
#ifndef _BATT_OP_get_m_ast_PlatformDecl
#define _BATT_OP_get_m_ast_PlatformDecl
BATT_DEFINE_SLICE_GET(m_ast_PlatformDecl, batt_m_ast_PlatformDecl)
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
#ifndef _BATT_OP_mut_get_m_checker_EntryInfo
#define _BATT_OP_mut_get_m_checker_EntryInfo
BATT_DEFINE_MUT_SLICE_GET(m_checker_EntryInfo, batt_m_checker_EntryInfo)
#endif
#ifndef _BATT_OP_get_m_checker_OpInfo
#define _BATT_OP_get_m_checker_OpInfo
BATT_DEFINE_SLICE_GET(m_checker_OpInfo, batt_m_checker_OpInfo)
#endif
#ifndef _BATT_OP_get_m_ast_SourceFile
#define _BATT_OP_get_m_ast_SourceFile
BATT_DEFINE_SLICE_GET(m_ast_SourceFile, batt_m_ast_SourceFile)
#endif
#ifndef _BATT_OP_get_m_ast_FuncSigDecl
#define _BATT_OP_get_m_ast_FuncSigDecl
BATT_DEFINE_SLICE_GET(m_ast_FuncSigDecl, batt_m_ast_FuncSigDecl)
#endif
#ifndef _BATT_OP_get_m_ast_FuncDecl
#define _BATT_OP_get_m_ast_FuncDecl
BATT_DEFINE_SLICE_GET(m_ast_FuncDecl, batt_m_ast_FuncDecl)
#endif
#ifndef _BATT_OP_mut_get_m_checker_FuncInfo
#define _BATT_OP_mut_get_m_checker_FuncInfo
BATT_DEFINE_MUT_SLICE_GET(m_checker_FuncInfo, batt_m_checker_FuncInfo)
#endif
#ifndef _BATT_OP_mut_set_m_checker_FuncInfo
#define _BATT_OP_mut_set_m_checker_FuncInfo
BATT_DEFINE_MUT_SLICE_SET(m_checker_FuncInfo, batt_m_checker_FuncInfo)
#endif
#ifndef _BATT_OP_new_fill_m_checker_OpInfo
#define _BATT_OP_new_fill_m_checker_OpInfo
BATT_DEFINE_NEW_SLICE_FILL(m_checker_OpInfo, batt_m_checker_OpInfo)
#endif
#ifndef _BATT_OP_mut_set_m_checker_OpInfo
#define _BATT_OP_mut_set_m_checker_OpInfo
BATT_DEFINE_MUT_SLICE_SET(m_checker_OpInfo, batt_m_checker_OpInfo)
#endif
#ifndef _BATT_OP_mut_sub_m_checker_OpInfo
#define _BATT_OP_mut_sub_m_checker_OpInfo
BATT_DEFINE_MUT_SLICE_SUB(m_checker_OpInfo, batt_m_checker_OpInfo)
#endif
#ifndef _BATT_OP_as_ro_m_checker_OpInfo
#define _BATT_OP_as_ro_m_checker_OpInfo
BATT_DEFINE_SLICE_AS_RO(m_checker_OpInfo, batt_m_checker_OpInfo)
#endif
#ifndef _BATT_OP_new_fill_m_checker_NamedType
#define _BATT_OP_new_fill_m_checker_NamedType
BATT_DEFINE_NEW_SLICE_FILL(m_checker_NamedType, batt_m_checker_NamedType)
#endif
#ifndef _BATT_OP_new_fill_m_checker_EntryInfo
#define _BATT_OP_new_fill_m_checker_EntryInfo
BATT_DEFINE_NEW_SLICE_FILL(m_checker_EntryInfo, batt_m_checker_EntryInfo)
#endif
#ifndef _BATT_OP_mut_set_m_checker_EntryInfo
#define _BATT_OP_mut_set_m_checker_EntryInfo
BATT_DEFINE_MUT_SLICE_SET(m_checker_EntryInfo, batt_m_checker_EntryInfo)
#endif
#ifndef _BATT_OP_new_fill_m_checker_FuncInfo
#define _BATT_OP_new_fill_m_checker_FuncInfo
BATT_DEFINE_NEW_SLICE_FILL(m_checker_FuncInfo, batt_m_checker_FuncInfo)
#endif
#ifndef _BATT_OP_new_fill_m_checker_ModuleInfo
#define _BATT_OP_new_fill_m_checker_ModuleInfo
BATT_DEFINE_NEW_SLICE_FILL(m_checker_ModuleInfo, batt_m_checker_ModuleInfo)
#endif
#ifndef _BATT_OP_get_m_checker_UseBinding
#define _BATT_OP_get_m_checker_UseBinding
BATT_DEFINE_SLICE_GET(m_checker_UseBinding, batt_m_checker_UseBinding)
#endif
#ifndef _BATT_OP_new_fill_m_checker_UseBinding
#define _BATT_OP_new_fill_m_checker_UseBinding
BATT_DEFINE_NEW_SLICE_FILL(m_checker_UseBinding, batt_m_checker_UseBinding)
#endif
#ifndef _BATT_OP_mut_get_m_checker_UseBinding
#define _BATT_OP_mut_get_m_checker_UseBinding
BATT_DEFINE_MUT_SLICE_GET(m_checker_UseBinding, batt_m_checker_UseBinding)
#endif
#ifndef _BATT_OP_mut_set_m_checker_UseBinding
#define _BATT_OP_mut_set_m_checker_UseBinding
BATT_DEFINE_MUT_SLICE_SET(m_checker_UseBinding, batt_m_checker_UseBinding)
#endif
#ifndef _BATT_OP_mut_sub_m_checker_UseBinding
#define _BATT_OP_mut_sub_m_checker_UseBinding
BATT_DEFINE_MUT_SLICE_SUB(m_checker_UseBinding, batt_m_checker_UseBinding)
#endif
#ifndef _BATT_OP_as_ro_m_checker_UseBinding
#define _BATT_OP_as_ro_m_checker_UseBinding
BATT_DEFINE_SLICE_AS_RO(m_checker_UseBinding, batt_m_checker_UseBinding)
#endif
#ifndef _BATT_OP_mut_get_m_checker_VarInfo
#define _BATT_OP_mut_get_m_checker_VarInfo
BATT_DEFINE_MUT_SLICE_GET(m_checker_VarInfo, batt_m_checker_VarInfo)
#endif
#ifndef _BATT_OP_new_fill_m_checker_VarInfo
#define _BATT_OP_new_fill_m_checker_VarInfo
BATT_DEFINE_NEW_SLICE_FILL(m_checker_VarInfo, batt_m_checker_VarInfo)
#endif
#ifndef _BATT_OP_mut_set_m_checker_VarInfo
#define _BATT_OP_mut_set_m_checker_VarInfo
BATT_DEFINE_MUT_SLICE_SET(m_checker_VarInfo, batt_m_checker_VarInfo)
#endif
#ifndef _BATT_OP_new_fill_m_checker_EffParamInfo
#define _BATT_OP_new_fill_m_checker_EffParamInfo
BATT_DEFINE_NEW_SLICE_FILL(m_checker_EffParamInfo, batt_m_checker_EffParamInfo)
#endif
#ifndef _BATT_OP_mut_get_m_checker_EffParamInfo
#define _BATT_OP_mut_get_m_checker_EffParamInfo
BATT_DEFINE_MUT_SLICE_GET(m_checker_EffParamInfo, batt_m_checker_EffParamInfo)
#endif
#ifndef _BATT_OP_mut_set_m_checker_EffParamInfo
#define _BATT_OP_mut_set_m_checker_EffParamInfo
BATT_DEFINE_MUT_SLICE_SET(m_checker_EffParamInfo, batt_m_checker_EffParamInfo)
#endif
#ifndef _BATT_OP_new_copy_m_checker_Type
#define _BATT_OP_new_copy_m_checker_Type
BATT_DEFINE_NEW_SLICE_COPY(m_checker_Type, batt_m_checker_Type)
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
#ifndef _BATT_OP_get_m_ast_Stmt
#define _BATT_OP_get_m_ast_Stmt
BATT_DEFINE_SLICE_GET(m_ast_Stmt, batt_m_ast_Stmt)
#endif
#ifndef _BATT_OP_new_copy_m_ast_Stmt
#define _BATT_OP_new_copy_m_ast_Stmt
BATT_DEFINE_NEW_SLICE_COPY(m_ast_Stmt, batt_m_ast_Stmt)
#endif
#ifndef _BATT_OP_as_ro_m_ast_Stmt
#define _BATT_OP_as_ro_m_ast_Stmt
BATT_DEFINE_SLICE_AS_RO(m_ast_Stmt, batt_m_ast_Stmt)
#endif
#ifndef _BATT_OP_get_m_ast_MatchArm
#define _BATT_OP_get_m_ast_MatchArm
BATT_DEFINE_SLICE_GET(m_ast_MatchArm, batt_m_ast_MatchArm)
#endif
#ifndef _BATT_OP_get_m_ast_MatchPattern
#define _BATT_OP_get_m_ast_MatchPattern
BATT_DEFINE_SLICE_GET(m_ast_MatchPattern, batt_m_ast_MatchPattern)
#endif
#ifndef _BATT_OP_get_m_checker_NamedType
#define _BATT_OP_get_m_checker_NamedType
BATT_DEFINE_SLICE_GET(m_checker_NamedType, batt_m_checker_NamedType)
#endif
#ifndef _BATT_OP_get_m_checker_EnumValueInfo
#define _BATT_OP_get_m_checker_EnumValueInfo
BATT_DEFINE_SLICE_GET(m_checker_EnumValueInfo, batt_m_checker_EnumValueInfo)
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

static inline batt_m_checker_Checker *_batt_new_m_checker_Checker(batt_arena *arena, batt_m_checker_Checker val) {
    batt_m_checker_Checker *p = BATT_ARENA_NEW(arena, batt_m_checker_Checker);
    *p = val;
    return p;
}

batt_m_checker_CheckResult batt_m_checker_check_program(batt_arena *arena, batt_m_ast_PlatformFile pf, batt_slice_m_loader_Module mods, batt_m_ast_SourceFile sf, batt_slice_m_loader_EmbedAsset embeds) {
    (void)arena;
    batt_m_checker_Checker *c = batt_m_checker_fn_make_checker(arena);
    c->raw_mods = mods;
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
    return ((batt_m_checker_CheckResult){ .tag = batt_m_checker_CheckResult_tag_Ok, .data = { .Ok = ((batt_m_checker_CheckedProgram){ .platform_file = pf, .source_file = sf, .types = _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((c->types), INT64_C(0), true, (c->type_cnt), __FILE__, __LINE__)), .platform_type_ids = _batt_as_ro_slice_i64(_batt_mut_slice_sub_i64((c->platform_type_ids), INT64_C(0), true, (c->platform_type_cnt), __FILE__, __LINE__)), .main_type_ids = _batt_as_ro_slice_i64(_batt_mut_slice_sub_i64((c->main_type_ids), INT64_C(0), true, (c->main_type_cnt), __FILE__, __LINE__)), .modules = _batt_as_ro_slice_m_checker_ModuleInfo(_batt_mut_slice_sub_m_checker_ModuleInfo((c->modules), INT64_C(0), true, (c->mod_cnt), __FILE__, __LINE__)), .entries = _batt_as_ro_slice_m_checker_EntryInfo(_batt_mut_slice_sub_m_checker_EntryInfo((c->entries), INT64_C(0), true, (c->entry_cnt), __FILE__, __LINE__)), .funcs = _batt_as_ro_slice_m_checker_FuncInfo(_batt_mut_slice_sub_m_checker_FuncInfo((c->funcs), INT64_C(0), true, (c->func_cnt), __FILE__, __LINE__)), .main_func_ids = _batt_as_ro_slice_i64(_batt_mut_slice_sub_i64((c->main_func_ids), INT64_C(0), true, (c->main_func_cnt), __FILE__, __LINE__)), .embeds = embeds }) } });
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
            batt_m_ast_OptTypeExpr _batt_m_0 = (it.payload);
            switch (_batt_m_0.tag) {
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
    if ((batt_text_len((te.module_name)) == INT64_C(0)) && ((self->cur_mod_idx) >= INT64_C(0))) {
        batt_slice_m_loader_TypeParamBind binds = ((_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), (self->cur_mod_idx), __FILE__, __LINE__).mod_ast).type_binds);
        {
            batt_slice_m_loader_TypeParamBind _batt_it_1 = binds;
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1.len; _batt_i_1++) {
                batt_m_loader_TypeParamBind b = _batt_it_1.ptr[_batt_i_1];
                if (batt_text_eq((b.param_name), (te.name))) {
                    int64_t tid = batt_m_checker_Checker_lookup_type_in_canon(arena, self, (te.pos), (b.target_mod), ((b.target_type).name));
                    if ((self->has_err) || (tid < INT64_C(0))) {
                        return batt_m_checker_fn_void_type(arena);
                    }
                    if (((((b.target_type).is_ptr) || ((b.target_type).is_slice))) && (((te.is_ptr) || (te.is_slice)))) {
                        batt_m_checker_Checker_fail(arena, self, (te.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("nested pointer or slice type is not supported for type parameter '"), (te.name), BATT_TEXT("'") }, 3));
                        return batt_m_checker_fn_void_type(arena);
                    }
                    bool res_slice = ((te.is_slice) || ((b.target_type).is_slice));
                    bool res_ptr = ((te.is_ptr) || ((b.target_type).is_ptr));
                    bool res_mut = ((te.is_mut) || ((b.target_type).is_mut));
                    int64_t u = batt_m_checker_fn_underlying_id(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), tid);
                    if (res_slice && ((_batt_mut_slice_get_m_checker_NamedType((self->types), u, __FILE__, __LINE__).kind) == batt_m_checker_TypeKind_Effect)) {
                        batt_m_checker_Checker_fail(arena, self, (te.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot create slice of effect type '"), ((b.target_type).name), BATT_TEXT("'") }, 3));
                        return batt_m_checker_fn_void_type(arena);
                    }
                    return ((batt_m_checker_Type){ .is_ptr = res_ptr, .is_slice = res_slice, .is_mut = res_mut, .type_id = tid });
                }
            }
        }
    }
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
        batt_m_ast_OptTypeExpr _batt_m_2 = (sig.return_type);
        switch (_batt_m_2.tag) {
        case batt_m_ast_OptTypeExpr_tag_Some: {
            batt_m_ast_TypeExpr rt_ast = _batt_m_2.data.Some;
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
                    batt_m_ast_OptTypeExpr _batt_m_3 = (it.payload);
                    switch (_batt_m_3.tag) {
                    case batt_m_ast_OptTypeExpr_tag_Some: {
                        batt_m_ast_TypeExpr te = _batt_m_3.data.Some;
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
            batt_m_ast_PlatformDecl _batt_m_4 = _batt_slice_get_m_ast_PlatformDecl((pf.decls), i, __FILE__, __LINE__);
            switch (_batt_m_4.tag) {
            case batt_m_ast_PlatformDecl_tag_OpaqueType: {
                batt_m_ast_OpaqueTypeDecl d = _batt_m_4.data.OpaqueType;
                batt_m_checker_Checker_declare_type(arena, self, (d.pos), (d.name), batt_m_checker_TypeKind_Opaque, true, false);
                break;
            }
            case batt_m_ast_PlatformDecl_tag_Effect: {
                batt_m_ast_EffectDecl d = _batt_m_4.data.Effect;
                batt_m_checker_Checker_declare_type(arena, self, (d.pos), (d.name), batt_m_checker_TypeKind_Effect, true, false);
                break;
            }
            case batt_m_ast_PlatformDecl_tag_RefinedType: {
                batt_m_ast_RefinedTypeDecl d = _batt_m_4.data.RefinedType;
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
                batt_m_ast_StructDecl d = _batt_m_4.data.Struct;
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
                batt_m_ast_EnumDecl d = _batt_m_4.data.Enum;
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
            batt_m_ast_PlatformDecl _batt_m_5 = _batt_slice_get_m_ast_PlatformDecl((pf.decls), j, __FILE__, __LINE__);
            switch (_batt_m_5.tag) {
            case batt_m_ast_PlatformDecl_tag_Entry: {
                batt_m_ast_EntryDecl d = _batt_m_5.data.Entry;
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
                batt_m_ast_OperationDecl d = _batt_m_5.data.Operation;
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
    batt_slice_m_ast_TypeParamDecl etp = ((batt_slice_m_ast_TypeParamDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_loader_TypeParamBind etb = ((batt_slice_m_loader_TypeParamBind){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_UseDecl eu = ((batt_slice_m_ast_UseDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_RefinedTypeDecl et = ((batt_slice_m_ast_RefinedTypeDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_StructDecl es = ((batt_slice_m_ast_StructDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_EnumDecl ee = ((batt_slice_m_ast_EnumDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_FuncSigDecl ef = ((batt_slice_m_ast_FuncSigDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_SourceFile esf = ((batt_slice_m_ast_SourceFile){ .ptr = NULL, .len = 0 });
    batt_slice_i64 ei = ((batt_slice_i64){ .ptr = NULL, .len = 0 });
    return ((batt_m_checker_ModuleInfo){ .name = BATT_TEXT(""), .mod_ast = ((batt_m_loader_Module){ .name = BATT_TEXT(""), .pkg_name = BATT_TEXT(""), .mod_name = BATT_TEXT(""), .pkg_dir = BATT_TEXT(""), .type_binds = etb, .header = ((batt_m_ast_HeaderFile){ .filename = BATT_TEXT(""), .platform_pos = zpos, .platform_name = BATT_TEXT(""), .type_params = etp, .uses = eu, .types = et, .structs = es, .enums = ee, .func_sigs = ef }), .files = esf }), .pub_type_ids = ei, .all_type_ids = ei, .pub_func_ids = ei, .all_func_ids = ei });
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
    batt_text owner_pkg = BATT_TEXT("");
    batt_slice_m_loader_TypeParamBind owner_binds = ((batt_slice_m_loader_TypeParamBind){ .ptr = NULL, .len = 0 });
    if ((self->cur_mod_idx) >= INT64_C(0)) {
        owner_pkg = ((_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), (self->cur_mod_idx), __FILE__, __LINE__).mod_ast).pkg_name);
        owner_binds = ((_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), (self->cur_mod_idx), __FILE__, __LINE__).mod_ast).type_binds);
    }
    batt_mut_slice_m_checker_UseBinding out = _batt_new_slice_fill_m_checker_UseBinding(arena, dummy, ((int64_t)(uses).len), __FILE__, __LINE__);
    int64_t cnt = INT64_C(0);
    {
        batt_slice_m_ast_UseDecl _batt_it_6 = uses;
        for (size_t _batt_i_6 = 0; _batt_i_6 < _batt_it_6.len; _batt_i_6++) {
            batt_m_ast_UseDecl u = _batt_it_6.ptr[_batt_i_6];
            batt_text canon = batt_m_loader_resolve_use_canon(arena, (self->raw_mods), owner_pkg, uses, owner_binds, u);
            int64_t mi = batt_m_checker_Checker_find_module_by_name(arena, self, canon);
            if (mi < INT64_C(0)) {
                batt_m_checker_Checker_fail(arena, self, (u.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined module '"), (u.name), BATT_TEXT("'") }, 3));
                return;
            }
            {
                int64_t _batt_e_7 = cnt;
                for (int64_t j = INT64_C(0); j < _batt_e_7; j++) {
                    if (batt_text_eq((_batt_mut_slice_get_m_checker_UseBinding(out, j, __FILE__, __LINE__).alias), (u.alias))) {
                        batt_m_checker_Checker_fail(arena, self, (u.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate use alias '"), (u.alias), BATT_TEXT("'") }, 3));
                        return;
                    }
                }
            }
            _batt_mut_slice_set_m_checker_UseBinding(out, cnt, ((batt_m_checker_UseBinding){ .alias = (u.alias), .mod_idx = mi }), __FILE__, __LINE__);
            cnt = batt_add_i64(cnt, INT64_C(1));
        }
    }
    self->cur_uses = _batt_as_ro_slice_m_checker_UseBinding(_batt_mut_slice_sub_m_checker_UseBinding(out, INT64_C(0), true, cnt, __FILE__, __LINE__));
}

static int64_t batt_m_checker_Checker_lookup_type_in_canon(batt_arena *arena, batt_m_checker_Checker *self, batt_m_diag_Pos pos, batt_text canon_mod, batt_text name) {
    (void)arena;
    (void)self;
    if (batt_text_len(canon_mod) > INT64_C(0)) {
        int64_t mi = batt_m_checker_Checker_find_module_by_name(arena, self, canon_mod);
        if (mi < INT64_C(0)) {
            batt_m_checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined module '"), canon_mod, BATT_TEXT("'") }, 3));
            return batt_neg_i64(INT64_C(1));
        }
        int64_t tid = batt_m_checker_Checker_find_type_in_list(arena, self, (_batt_mut_slice_get_m_checker_ModuleInfo((self->modules), mi, __FILE__, __LINE__).pub_type_ids), name);
        if (tid < INT64_C(0)) {
            batt_m_checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined type '"), name, BATT_TEXT("' in module '"), canon_mod, BATT_TEXT("'") }, 5));
            return batt_neg_i64(INT64_C(1));
        }
        return tid;
    }
    int64_t bi = batt_m_checker_Checker_find_builtin_type(arena, self, name);
    if (bi >= INT64_C(0)) {
        return bi;
    }
    int64_t pi = batt_m_checker_Checker_find_platform_type(arena, self, name);
    if (pi >= INT64_C(0)) {
        return pi;
    }
    batt_m_checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined type '"), name, BATT_TEXT("' in type argument") }, 3));
    return batt_neg_i64(INT64_C(1));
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
        batt_m_ast_Expr _batt_m_8 = (*(expr));
        switch (_batt_m_8.tag) {
        case batt_m_ast_Expr_tag_Ident: {
            batt_m_ast_IdentExpr x = _batt_m_8.data.Ident;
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
            batt_m_ast_ParenExpr x = _batt_m_8.data.Paren;
            batt_m_checker_Checker_mark_eff_used(arena, self, (x.expr));
            break;
        }
        case batt_m_ast_Expr_tag_Deref: {
            batt_m_ast_DerefExpr x = _batt_m_8.data.Deref;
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
    batt_m_checker_Checker *c = _batt_new_m_checker_Checker(arena, ((batt_m_checker_Checker){ .types = _batt_new_slice_fill_m_checker_NamedType(arena, batt_m_checker_fn_dummy_named_type(arena), INT64_C(64), __FILE__, __LINE__), .type_cnt = INT64_C(0), .platform_type_ids = _batt_new_slice_fill_i64(arena, INT64_C(0), INT64_C(32), __FILE__, __LINE__), .platform_type_cnt = INT64_C(0), .main_type_ids = _batt_new_slice_fill_i64(arena, INT64_C(0), INT64_C(32), __FILE__, __LINE__), .main_type_cnt = INT64_C(0), .modules = _batt_new_slice_fill_m_checker_ModuleInfo(arena, batt_m_checker_fn_dummy_module_info(arena), INT64_C(16), __FILE__, __LINE__), .mod_cnt = INT64_C(0), .raw_mods = ((batt_slice_m_loader_Module){ .ptr = NULL, .len = 0 }), .entries = _batt_new_slice_fill_m_checker_EntryInfo(arena, batt_m_checker_fn_dummy_entry_info(arena), INT64_C(8), __FILE__, __LINE__), .entry_cnt = INT64_C(0), .funcs = _batt_new_slice_fill_m_checker_FuncInfo(arena, batt_m_checker_fn_dummy_func_info(arena), INT64_C(64), __FILE__, __LINE__), .func_cnt = INT64_C(0), .main_func_ids = _batt_new_slice_fill_i64(arena, INT64_C(0), INT64_C(32), __FILE__, __LINE__), .main_func_cnt = INT64_C(0), .bool_id = batt_neg_i64(INT64_C(1)), .u8_id = batt_neg_i64(INT64_C(1)), .i64_id = batt_neg_i64(INT64_C(1)), .text_id = batt_neg_i64(INT64_C(1)), .cur_mod_idx = batt_neg_i64(INT64_C(1)), .cur_uses = empty_u, .cur_allow_platform = true, .cur_func_id = batt_neg_i64(INT64_C(1)), .has_method_self = false, .cur_method_self = batt_m_checker_fn_void_type(arena), .vars = _batt_new_slice_fill_m_checker_VarInfo(arena, batt_m_checker_fn_dummy_var(arena), INT64_C(64), __FILE__, __LINE__), .var_cnt = INT64_C(0), .scope_level = INT64_C(0), .eff_params = _batt_new_slice_fill_m_checker_EffParamInfo(arena, batt_m_checker_fn_dummy_eff(arena), INT64_C(8), __FILE__, __LINE__), .eff_cnt = INT64_C(0), .loop_depth = INT64_C(0), .arena_depth = INT64_C(0), .in_contract = false, .allow_result = false, .allow_self = false, .has_contract_ret = false, .contract_ret = batt_m_checker_fn_void_type(arena), .self_type = batt_m_checker_fn_void_type(arena), .has_err = false, .err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), BATT_TEXT("")) }));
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
        batt_m_ast_Expr _batt_m_9 = (*(expr));
        switch (_batt_m_9.tag) {
        case batt_m_ast_Expr_tag_Ident: {
            batt_m_ast_IdentExpr e = _batt_m_9.data.Ident;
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
        }
        case batt_m_ast_Expr_tag_Result: {
            batt_m_diag_Pos pos = _batt_m_9.data.Result;
            if (!((self->allow_result))) {
                batt_m_checker_Checker_fail(arena, self, pos, BATT_TEXT("'result' is only allowed inside 'ensures'"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            if (!((self->has_contract_ret))) {
                batt_m_checker_Checker_fail(arena, self, pos, BATT_TEXT("'result' cannot be used in a void function"));
                return batt_m_checker_fn_empty_expr_res(arena);
            }
            return ((batt_m_checker_ExprRes){ .typ = (self->contract_ret), .is_mut = false, .depth = INT64_C(0) });
        }
        case batt_m_ast_Expr_tag_SelfExpr: {
            batt_m_diag_Pos pos = _batt_m_9.data.SelfExpr;
            if (self->allow_self) {
                return ((batt_m_checker_ExprRes){ .typ = (self->self_type), .is_mut = false, .depth = INT64_C(0) });
            }
            if (self->has_method_self) {
                return ((batt_m_checker_ExprRes){ .typ = (self->cur_method_self), .is_mut = false, .depth = INT64_C(0) });
            }
            batt_m_checker_Checker_fail(arena, self, pos, BATT_TEXT("'self' is only allowed inside a 'where' predicate or method"));
            return batt_m_checker_fn_empty_expr_res(arena);
        }
        case batt_m_ast_Expr_tag_Int: {
            batt_m_ast_IntLit e = _batt_m_9.data.Int;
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
        }
        case batt_m_ast_Expr_tag_Byte: {
            return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_value_type(arena, (self->u8_id)), .is_mut = false, .depth = INT64_C(0) });
        }
        case batt_m_ast_Expr_tag_Bool: {
            return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_value_type(arena, (self->bool_id)), .is_mut = false, .depth = INT64_C(0) });
        }
        case batt_m_ast_Expr_tag_String: {
            return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_value_type(arena, (self->text_id)), .is_mut = false, .depth = INT64_C(0) });
        }
        case batt_m_ast_Expr_tag_Embed: {
            batt_m_ast_EmbedExpr e = _batt_m_9.data.Embed;
            if (e.is_bytes) {
                return ((batt_m_checker_ExprRes){ .typ = ((batt_m_checker_Type){ .is_ptr = false, .is_slice = true, .is_mut = false, .type_id = (self->u8_id) }), .is_mut = false, .depth = INT64_C(0) });
            }
            return ((batt_m_checker_ExprRes){ .typ = batt_m_checker_fn_value_type(arena, (self->text_id)), .is_mut = false, .depth = INT64_C(0) });
        }
        case batt_m_ast_Expr_tag_Interp: {
            batt_m_ast_InterpExpr e = _batt_m_9.data.Interp;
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
        }
        case batt_m_ast_Expr_tag_Paren: {
            batt_m_ast_ParenExpr e = _batt_m_9.data.Paren;
            return batt_m_checker_Checker_check_expr_expected(arena, self, (e.expr), has_exp, exp_t);
        }
        case batt_m_ast_Expr_tag_Deref: {
            batt_m_ast_DerefExpr e = _batt_m_9.data.Deref;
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
        }
        case batt_m_ast_Expr_tag_Unary: {
            batt_m_ast_UnaryExpr e = _batt_m_9.data.Unary;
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
        }
        case batt_m_ast_Expr_tag_New: {
            batt_m_ast_NewExpr e = _batt_m_9.data.New;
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
        }
        case batt_m_ast_Expr_tag_NewSlice: {
            batt_m_ast_NewSliceExpr e = _batt_m_9.data.NewSlice;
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
                batt_m_ast_OptExpr _batt_m_10 = (e.init);
                switch (_batt_m_10.tag) {
                case batt_m_ast_OptExpr_tag_Some: {
                    const batt_m_ast_Expr *init_expr = _batt_m_10.data.Some;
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
                        batt_m_ast_OptExpr _batt_m_11 = (e.len_expr);
                        switch (_batt_m_11.tag) {
                        case batt_m_ast_OptExpr_tag_Some: {
                            const batt_m_ast_Expr *le = _batt_m_11.data.Some;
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
                }
                }
            }
            break;
        }
        case batt_m_ast_Expr_tag_Keep: {
            batt_m_ast_KeepExpr e = _batt_m_9.data.Keep;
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
        }
        case batt_m_ast_Expr_tag_Index: {
            batt_m_ast_IndexExpr e = _batt_m_9.data.Index;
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
        }
        case batt_m_ast_Expr_tag_Slice: {
            batt_m_ast_SliceExpr e = _batt_m_9.data.Slice;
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
                batt_m_ast_OptExpr _batt_m_12 = (e.low);
                switch (_batt_m_12.tag) {
                case batt_m_ast_OptExpr_tag_Some: {
                    const batt_m_ast_Expr *lo = _batt_m_12.data.Some;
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
                batt_m_ast_OptExpr _batt_m_13 = (e.high);
                switch (_batt_m_13.tag) {
                case batt_m_ast_OptExpr_tag_Some: {
                    const batt_m_ast_Expr *hi = _batt_m_13.data.Some;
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
        }
        case batt_m_ast_Expr_tag_StructLit: {
            batt_m_ast_StructLit e = _batt_m_9.data.StructLit;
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
        }
        case batt_m_ast_Expr_tag_Binary: {
            batt_m_ast_BinaryExpr e = _batt_m_9.data.Binary;
            return batt_m_checker_Checker_check_binary_expr(arena, self, e);
        }
        case batt_m_ast_Expr_tag_Selector: {
            batt_m_ast_SelectorExpr e = _batt_m_9.data.Selector;
            return batt_m_checker_Checker_check_selector_expr(arena, self, e);
        }
        case batt_m_ast_Expr_tag_Call: {
            batt_m_ast_CallExpr e = _batt_m_9.data.Call;
            return batt_m_checker_Checker_check_call(arena, self, e);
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
            batt_m_ast_Expr _batt_m_14 = (*((e.x)));
            switch (_batt_m_14.tag) {
            case batt_m_ast_Expr_tag_Ident: {
                batt_m_ast_IdentExpr id = _batt_m_14.data.Ident;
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
                batt_m_ast_SelectorExpr inner = _batt_m_14.data.Selector;
                if ((!((inner.arrow))) && (!((inner.mutate)))) {
                    {
                        batt_m_ast_Expr _batt_m_15 = (*((inner.x)));
                        switch (_batt_m_15.tag) {
                        case batt_m_ast_Expr_tag_Ident: {
                            batt_m_ast_IdentExpr mod_id = _batt_m_15.data.Ident;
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
        batt_m_ast_Expr _batt_m_16 = (*((call.callee)));
        switch (_batt_m_16.tag) {
        case batt_m_ast_Expr_tag_Ident: {
            batt_m_ast_IdentExpr id = _batt_m_16.data.Ident;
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
        }
        case batt_m_ast_Expr_tag_Selector: {
            batt_m_ast_SelectorExpr sel = _batt_m_16.data.Selector;
            if ((!((sel.arrow))) && (!((sel.mutate)))) {
                {
                    batt_m_ast_Expr _batt_m_17 = (*((sel.x)));
                    switch (_batt_m_17.tag) {
                    case batt_m_ast_Expr_tag_Ident: {
                        batt_m_ast_IdentExpr id = _batt_m_17.data.Ident;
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
                        batt_m_ast_SelectorExpr inner = _batt_m_17.data.Selector;
                        if ((!((inner.arrow))) && (!((inner.mutate)))) {
                            {
                                batt_m_ast_Expr _batt_m_18 = (*((inner.x)));
                                switch (_batt_m_18.tag) {
                                case batt_m_ast_Expr_tag_Ident: {
                                    batt_m_ast_IdentExpr mod_id = _batt_m_18.data.Ident;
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
        }
        default: {
            batt_m_checker_Checker_fail(arena, self, (call.pos), BATT_TEXT("expression is not callable"));
            return batt_m_checker_fn_empty_expr_res(arena);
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
        batt_m_ast_Stmt _batt_m_19 = last;
        switch (_batt_m_19.tag) {
        case batt_m_ast_Stmt_tag_Return: {
            return true;
        }
        case batt_m_ast_Stmt_tag_If: {
            batt_m_ast_IfStmt x = _batt_m_19.data.If;
            if (!(batt_m_checker_fn_ends_with_terminating(arena, ((x.then_block)->stmts)))) {
                return false;
            }
            {
                batt_m_ast_ElseBranch _batt_m_20 = (x.else_branch);
                switch (_batt_m_20.tag) {
                case batt_m_ast_ElseBranch_tag_None: {
                    return false;
                }
                case batt_m_ast_ElseBranch_tag_ElseBlock: {
                    const batt_m_ast_Block *eb = _batt_m_20.data.ElseBlock;
                    return batt_m_checker_fn_ends_with_terminating(arena, (eb->stmts));
                }
                case batt_m_ast_ElseBranch_tag_ElseIf: {
                    const batt_m_ast_IfStmt *ei = _batt_m_20.data.ElseIf;
                    batt_slice_m_ast_Stmt s = _batt_as_ro_slice_m_ast_Stmt(_batt_new_slice_copy_m_ast_Stmt(arena, (const batt_m_ast_Stmt[]){ ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_If, .data = { .If = (*(ei)) } }) }, 1));
                    return batt_m_checker_fn_ends_with_terminating(arena, s);
                }
                case batt_m_ast_ElseBranch_tag_ElseIfLet: {
                    const batt_m_ast_IfLetStmt *eil = _batt_m_20.data.ElseIfLet;
                    batt_slice_m_ast_Stmt s = _batt_as_ro_slice_m_ast_Stmt(_batt_new_slice_copy_m_ast_Stmt(arena, (const batt_m_ast_Stmt[]){ ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_IfLet, .data = { .IfLet = (*(eil)) } }) }, 1));
                    return batt_m_checker_fn_ends_with_terminating(arena, s);
                }
                }
            }
            break;
        }
        case batt_m_ast_Stmt_tag_IfLet: {
            batt_m_ast_IfLetStmt x = _batt_m_19.data.IfLet;
            if (!(batt_m_checker_fn_ends_with_terminating(arena, ((x.then_block)->stmts)))) {
                return false;
            }
            {
                batt_m_ast_ElseBranch _batt_m_21 = (x.else_branch);
                switch (_batt_m_21.tag) {
                case batt_m_ast_ElseBranch_tag_None: {
                    return false;
                }
                case batt_m_ast_ElseBranch_tag_ElseBlock: {
                    const batt_m_ast_Block *eb = _batt_m_21.data.ElseBlock;
                    return batt_m_checker_fn_ends_with_terminating(arena, (eb->stmts));
                }
                case batt_m_ast_ElseBranch_tag_ElseIf: {
                    const batt_m_ast_IfStmt *ei = _batt_m_21.data.ElseIf;
                    batt_slice_m_ast_Stmt s = _batt_as_ro_slice_m_ast_Stmt(_batt_new_slice_copy_m_ast_Stmt(arena, (const batt_m_ast_Stmt[]){ ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_If, .data = { .If = (*(ei)) } }) }, 1));
                    return batt_m_checker_fn_ends_with_terminating(arena, s);
                }
                case batt_m_ast_ElseBranch_tag_ElseIfLet: {
                    const batt_m_ast_IfLetStmt *eil = _batt_m_21.data.ElseIfLet;
                    batt_slice_m_ast_Stmt s = _batt_as_ro_slice_m_ast_Stmt(_batt_new_slice_copy_m_ast_Stmt(arena, (const batt_m_ast_Stmt[]){ ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_IfLet, .data = { .IfLet = (*(eil)) } }) }, 1));
                    return batt_m_checker_fn_ends_with_terminating(arena, s);
                }
                }
            }
            break;
        }
        case batt_m_ast_Stmt_tag_Match: {
            batt_m_ast_MatchStmt x = _batt_m_19.data.Match;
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
        }
        case batt_m_ast_Stmt_tag_Arena: {
            batt_m_ast_ArenaStmt x = _batt_m_19.data.Arena;
            return batt_m_checker_fn_ends_with_terminating(arena, ((x.body)->stmts));
        }
        default: {
            return false;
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
        batt_m_ast_Stmt _batt_m_22 = last;
        switch (_batt_m_22.tag) {
        case batt_m_ast_Stmt_tag_Return:
        case batt_m_ast_Stmt_tag_Break:
        case batt_m_ast_Stmt_tag_Continue: {
            return true;
        }
        case batt_m_ast_Stmt_tag_If: {
            batt_m_ast_IfStmt x = _batt_m_22.data.If;
            if (!(batt_m_checker_fn_ends_with_diverging(arena, ((x.then_block)->stmts)))) {
                return false;
            }
            {
                batt_m_ast_ElseBranch _batt_m_23 = (x.else_branch);
                switch (_batt_m_23.tag) {
                case batt_m_ast_ElseBranch_tag_None: {
                    return false;
                }
                case batt_m_ast_ElseBranch_tag_ElseBlock: {
                    const batt_m_ast_Block *eb = _batt_m_23.data.ElseBlock;
                    return batt_m_checker_fn_ends_with_diverging(arena, (eb->stmts));
                }
                case batt_m_ast_ElseBranch_tag_ElseIf: {
                    const batt_m_ast_IfStmt *ei = _batt_m_23.data.ElseIf;
                    batt_slice_m_ast_Stmt s = _batt_as_ro_slice_m_ast_Stmt(_batt_new_slice_copy_m_ast_Stmt(arena, (const batt_m_ast_Stmt[]){ ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_If, .data = { .If = (*(ei)) } }) }, 1));
                    return batt_m_checker_fn_ends_with_diverging(arena, s);
                }
                case batt_m_ast_ElseBranch_tag_ElseIfLet: {
                    const batt_m_ast_IfLetStmt *eil = _batt_m_23.data.ElseIfLet;
                    batt_slice_m_ast_Stmt s = _batt_as_ro_slice_m_ast_Stmt(_batt_new_slice_copy_m_ast_Stmt(arena, (const batt_m_ast_Stmt[]){ ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_IfLet, .data = { .IfLet = (*(eil)) } }) }, 1));
                    return batt_m_checker_fn_ends_with_diverging(arena, s);
                }
                }
            }
            break;
        }
        case batt_m_ast_Stmt_tag_IfLet: {
            batt_m_ast_IfLetStmt x = _batt_m_22.data.IfLet;
            if (!(batt_m_checker_fn_ends_with_diverging(arena, ((x.then_block)->stmts)))) {
                return false;
            }
            {
                batt_m_ast_ElseBranch _batt_m_24 = (x.else_branch);
                switch (_batt_m_24.tag) {
                case batt_m_ast_ElseBranch_tag_None: {
                    return false;
                }
                case batt_m_ast_ElseBranch_tag_ElseBlock: {
                    const batt_m_ast_Block *eb = _batt_m_24.data.ElseBlock;
                    return batt_m_checker_fn_ends_with_diverging(arena, (eb->stmts));
                }
                case batt_m_ast_ElseBranch_tag_ElseIf: {
                    const batt_m_ast_IfStmt *ei = _batt_m_24.data.ElseIf;
                    batt_slice_m_ast_Stmt s = _batt_as_ro_slice_m_ast_Stmt(_batt_new_slice_copy_m_ast_Stmt(arena, (const batt_m_ast_Stmt[]){ ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_If, .data = { .If = (*(ei)) } }) }, 1));
                    return batt_m_checker_fn_ends_with_diverging(arena, s);
                }
                case batt_m_ast_ElseBranch_tag_ElseIfLet: {
                    const batt_m_ast_IfLetStmt *eil = _batt_m_24.data.ElseIfLet;
                    batt_slice_m_ast_Stmt s = _batt_as_ro_slice_m_ast_Stmt(_batt_new_slice_copy_m_ast_Stmt(arena, (const batt_m_ast_Stmt[]){ ((batt_m_ast_Stmt){ .tag = batt_m_ast_Stmt_tag_IfLet, .data = { .IfLet = (*(eil)) } }) }, 1));
                    return batt_m_checker_fn_ends_with_diverging(arena, s);
                }
                }
            }
            break;
        }
        case batt_m_ast_Stmt_tag_Match: {
            batt_m_ast_MatchStmt x = _batt_m_22.data.Match;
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
        }
        case batt_m_ast_Stmt_tag_Arena: {
            batt_m_ast_ArenaStmt x = _batt_m_22.data.Arena;
            return batt_m_checker_fn_ends_with_diverging(arena, ((x.body)->stmts));
        }
        default: {
            return false;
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
        batt_m_ast_ElseBranch _batt_m_25 = (s.else_branch);
        switch (_batt_m_25.tag) {
        case batt_m_ast_ElseBranch_tag_None: {
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIf: {
            const batt_m_ast_IfStmt *ei = _batt_m_25.data.ElseIf;
            batt_m_checker_Checker_check_if_stmt(arena, self, (*(ei)));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIfLet: {
            const batt_m_ast_IfLetStmt *eil = _batt_m_25.data.ElseIfLet;
            batt_m_checker_Checker_check_if_let_stmt(arena, self, (*(eil)));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseBlock: {
            const batt_m_ast_Block *eb = _batt_m_25.data.ElseBlock;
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
        batt_m_ast_ElseBranch _batt_m_26 = (s.else_branch);
        switch (_batt_m_26.tag) {
        case batt_m_ast_ElseBranch_tag_None: {
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIf: {
            const batt_m_ast_IfStmt *ei = _batt_m_26.data.ElseIf;
            batt_m_checker_Checker_check_if_stmt(arena, self, (*(ei)));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIfLet: {
            const batt_m_ast_IfLetStmt *eil = _batt_m_26.data.ElseIfLet;
            batt_m_checker_Checker_check_if_let_stmt(arena, self, (*(eil)));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseBlock: {
            const batt_m_ast_Block *eb = _batt_m_26.data.ElseBlock;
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
        batt_m_ast_Stmt _batt_m_27 = stmt;
        switch (_batt_m_27.tag) {
        case batt_m_ast_Stmt_tag_Let: {
            batt_m_ast_LetStmt s = _batt_m_27.data.Let;
            if (batt_text_eq((s.name), BATT_TEXT("_"))) {
                batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("variable name cannot be '_'"));
                return;
            }
            bool has_exp = false;
            batt_m_checker_Type exp_t = batt_m_checker_fn_void_type(arena);
            {
                batt_m_ast_OptTypeExpr _batt_m_28 = (s.typ);
                switch (_batt_m_28.tag) {
                case batt_m_ast_OptTypeExpr_tag_Some: {
                    batt_m_ast_TypeExpr te = _batt_m_28.data.Some;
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
            batt_m_ast_AssignStmt s = _batt_m_27.data.Assign;
            {
                batt_m_ast_AssignTarget _batt_m_29 = (s.target);
                switch (_batt_m_29.tag) {
                case batt_m_ast_AssignTarget_tag_PtrField: {
                    batt_m_ast_PtrFieldTarget pf = _batt_m_29.data.PtrField;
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
                        batt_m_ast_OptExpr _batt_m_30 = (pf.index);
                        switch (_batt_m_30.tag) {
                        case batt_m_ast_OptExpr_tag_Some: {
                            const batt_m_ast_Expr *idx_expr = _batt_m_30.data.Some;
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
                    batt_m_ast_IndexTarget ix = _batt_m_29.data.Index;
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
                    const batt_m_ast_Expr *de = _batt_m_29.data.Deref;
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
                    batt_slice_text parts = _batt_m_29.data.Var;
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
            batt_m_ast_LetElseStmt s = _batt_m_27.data.LetElse;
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
            batt_m_ast_IfStmt s = _batt_m_27.data.If;
            batt_m_checker_Checker_check_if_stmt(arena, self, s);
            break;
        }
        case batt_m_ast_Stmt_tag_IfLet: {
            batt_m_ast_IfLetStmt s = _batt_m_27.data.IfLet;
            batt_m_checker_Checker_check_if_let_stmt(arena, self, s);
            break;
        }
        case batt_m_ast_Stmt_tag_While: {
            batt_m_ast_WhileStmt s = _batt_m_27.data.While;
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
        case batt_m_ast_Stmt_tag_For: {
            batt_m_ast_ForStmt s = _batt_m_27.data.For;
            batt_m_checker_Type i64_t = batt_m_checker_fn_value_type(arena, (self->i64_id));
            batt_m_checker_Type val_t_res = i64_t;
            int64_t val_depth = INT64_C(0);
            if (s.is_range) {
                if (s.has_idx) {
                    batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("for range loop takes only one loop variable"));
                    return;
                }
                batt_m_checker_ExprRes sr = batt_m_checker_Checker_check_expr_expected(arena, self, (s.iter_expr), true, i64_t);
                if (self->has_err) {
                    return;
                }
                if (!(batt_m_checker_fn_type_equal(arena, batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (sr.typ)), i64_t))) {
                    batt_m_checker_Checker_fail(arena, self, batt_m_ast_expr_pos(arena, (*((s.iter_expr)))), BATT_TEXT("for range start must be i64"));
                    return;
                }
                batt_m_checker_ExprRes er = batt_m_checker_Checker_check_expr_expected(arena, self, (s.end_expr), true, i64_t);
                if (self->has_err) {
                    return;
                }
                if (!(batt_m_checker_fn_type_equal(arena, batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (er.typ)), i64_t))) {
                    batt_m_checker_Checker_fail(arena, self, batt_m_ast_expr_pos(arena, (*((s.end_expr)))), BATT_TEXT("for range end must be i64"));
                    return;
                }
                val_t_res = i64_t;
                val_depth = INT64_C(0);
            } else {
                batt_m_checker_ExprRes ir = batt_m_checker_Checker_check_expr(arena, self, (s.iter_expr));
                if (self->has_err) {
                    return;
                }
                if ((ir.typ).is_slice) {
                    batt_m_checker_Type elem_t = batt_m_checker_fn_value_type(arena, ((ir.typ).type_id));
                    if (!(((ir.typ).is_mut))) {
                        val_t_res = batt_m_checker_Checker_read_only_view(arena, self, (s.pos), elem_t);
                        if (self->has_err) {
                            return;
                        }
                    } else {
                        val_t_res = elem_t;
                    }
                    if (batt_m_checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), val_t_res)) {
                        val_depth = (ir.depth);
                    }
                } else if ((!(((ir.typ).is_ptr))) && batt_m_checker_fn_type_equal(arena, batt_m_checker_fn_type_underlying(arena, _batt_as_ro_slice_m_checker_NamedType(_batt_mut_slice_sub_m_checker_NamedType((self->types), INT64_C(0), true, (self->type_cnt), __FILE__, __LINE__)), (ir.typ)), batt_m_checker_fn_value_type(arena, (self->text_id)))) {
                    val_t_res = batt_m_checker_fn_value_type(arena, (self->u8_id));
                    val_depth = INT64_C(0);
                } else {
                    batt_m_checker_Checker_fail(arena, self, batt_m_ast_expr_pos(arena, (*((s.iter_expr)))), BATT_TEXT("for-in target must be a slice, text, or range"));
                    return;
                }
                if (((s.has_idx) && (!(batt_text_eq((s.idx_var), BATT_TEXT("_"))))) && batt_text_eq((s.idx_var), (s.val_var))) {
                    batt_m_checker_Checker_fail(arena, self, (s.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate loop variable '"), (s.idx_var), BATT_TEXT("'") }, 3));
                    return;
                }
            }
            batt_m_checker_Checker_push_scope(arena, self);
            if ((s.has_idx) && (!(batt_text_eq((s.idx_var), BATT_TEXT("_"))))) {
                batt_m_checker_Checker_declare_var(arena, self, (s.pos), ((batt_m_checker_VarInfo){ .name = (s.idx_var), .typ = i64_t, .is_mut = false, .is_param = false, .decl_depth = (self->arena_depth), .val_depth = INT64_C(0), .scope_level = (self->scope_level) }));
            }
            if (!(batt_text_eq((s.val_var), BATT_TEXT("_")))) {
                batt_m_checker_Checker_declare_var(arena, self, (s.pos), ((batt_m_checker_VarInfo){ .name = (s.val_var), .typ = val_t_res, .is_mut = false, .is_param = false, .decl_depth = (self->arena_depth), .val_depth = val_depth, .scope_level = (self->scope_level) }));
            }
            self->loop_depth = batt_add_i64((self->loop_depth), INT64_C(1));
            batt_m_checker_Checker_check_block(arena, self, (s.body));
            self->loop_depth = batt_sub_i64((self->loop_depth), INT64_C(1));
            batt_m_checker_Checker_pop_scope(arena, self);
            break;
        }
        case batt_m_ast_Stmt_tag_Arena: {
            batt_m_ast_ArenaStmt s = _batt_m_27.data.Arena;
            self->arena_depth = batt_add_i64((self->arena_depth), INT64_C(1));
            batt_m_checker_Checker_check_block(arena, self, (s.body));
            self->arena_depth = batt_sub_i64((self->arena_depth), INT64_C(1));
            break;
        }
        case batt_m_ast_Stmt_tag_Break: {
            batt_m_diag_Pos pos = _batt_m_27.data.Break;
            if ((self->loop_depth) == INT64_C(0)) {
                batt_m_checker_Checker_fail(arena, self, pos, BATT_TEXT("'break' is only allowed inside a while loop"));
            }
            break;
        }
        case batt_m_ast_Stmt_tag_Continue: {
            batt_m_diag_Pos pos = _batt_m_27.data.Continue;
            if ((self->loop_depth) == INT64_C(0)) {
                batt_m_checker_Checker_fail(arena, self, pos, BATT_TEXT("'continue' is only allowed inside a while loop"));
            }
            break;
        }
        case batt_m_ast_Stmt_tag_Match: {
            batt_m_ast_MatchStmt s = _batt_m_27.data.Match;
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
            batt_m_ast_CallStmt s = _batt_m_27.data.Call;
            {
                batt_m_ast_Expr _batt_m_31 = (*((s.expr)));
                switch (_batt_m_31.tag) {
                case batt_m_ast_Expr_tag_Call: {
                    batt_m_ast_CallExpr ce = _batt_m_31.data.Call;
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
            batt_m_ast_ReturnStmt s = _batt_m_27.data.Return;
            batt_m_checker_FuncInfo fi = _batt_mut_slice_get_m_checker_FuncInfo((self->funcs), (self->cur_func_id), __FILE__, __LINE__);
            if (!(((fi.sig).has_return))) {
                {
                    batt_m_ast_OptExpr _batt_m_32 = (s.value);
                    switch (_batt_m_32.tag) {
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
                batt_m_ast_OptExpr _batt_m_33 = (s.value);
                switch (_batt_m_33.tag) {
                case batt_m_ast_OptExpr_tag_None: {
                    batt_m_checker_Checker_fail(arena, self, (s.pos), BATT_TEXT("missing return value"));
                    break;
                }
                case batt_m_ast_OptExpr_tag_Some: {
                    const batt_m_ast_Expr *val_expr = _batt_m_33.data.Some;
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
