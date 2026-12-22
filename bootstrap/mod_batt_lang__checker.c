#include "_batt_plat.h"
#include "mod_batt_lang__checker.h"
#include "mod_batt_lang__ast.h"
#include "mod_util__diag.h"
#include "mod_batt_lang__loader.h"
#include "mod_util__list__T_i64.h"
#include "mod_util__list__T_batt_lang__ast_RefinedTypeDecl.h"
#include "mod_util__list__T_batt_lang__ast_FnShapeDecl.h"
#include "mod_util__list__T_batt_lang__ast_StructDecl.h"
#include "mod_util__list__T_batt_lang__ast_EnumDecl.h"
#include "mod_util__strbuf.h"
#include "mod_batt_lang__token.h"

typedef struct batt_m_batt_lang__checker_UseBinding batt_m_batt_lang__checker_UseBinding;
typedef struct batt_m_batt_lang__checker_VarInfo batt_m_batt_lang__checker_VarInfo;
typedef struct batt_m_batt_lang__checker_EffParamInfo batt_m_batt_lang__checker_EffParamInfo;
typedef struct batt_m_batt_lang__checker_TestCallEdge batt_m_batt_lang__checker_TestCallEdge;
typedef struct batt_m_batt_lang__checker_Checker batt_m_batt_lang__checker_Checker;
typedef struct batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_ExprRes;
typedef struct batt_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_AEntry;
typedef struct batt_m_batt_lang__checker_AProv batt_m_batt_lang__checker_AProv;
typedef struct batt_m_batt_lang__checker_AVal batt_m_batt_lang__checker_AVal;
typedef struct batt_m_batt_lang__checker_AState batt_m_batt_lang__checker_AState;
typedef struct batt_m_batt_lang__checker_ASite batt_m_batt_lang__checker_ASite;
typedef struct batt_m_batt_lang__checker_AHash batt_m_batt_lang__checker_AHash;
typedef struct batt_m_batt_lang__checker_ACase batt_m_batt_lang__checker_ACase;
typedef struct batt_m_batt_lang__checker_ALoop batt_m_batt_lang__checker_ALoop;
typedef struct batt_m_batt_lang__checker_ShortWalk batt_m_batt_lang__checker_ShortWalk;
typedef struct batt_m_batt_lang__checker_ShortVisit batt_m_batt_lang__checker_ShortVisit;
BATT_DECLARE_SLICE(m_batt_lang__checker_UseBinding, batt_m_batt_lang__checker_UseBinding)
BATT_DECLARE_SLICE(m_batt_lang__checker_VarInfo, batt_m_batt_lang__checker_VarInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_EffParamInfo, batt_m_batt_lang__checker_EffParamInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_TestCallEdge, batt_m_batt_lang__checker_TestCallEdge)
BATT_DECLARE_SLICE(m_batt_lang__checker_Checker, batt_m_batt_lang__checker_Checker)
BATT_DECLARE_SLICE(m_batt_lang__checker_ExprRes, batt_m_batt_lang__checker_ExprRes)
BATT_DECLARE_SLICE(m_batt_lang__checker_AEntry, batt_m_batt_lang__checker_AEntry)
BATT_DECLARE_SLICE(m_batt_lang__checker_AProv, batt_m_batt_lang__checker_AProv)
BATT_DECLARE_SLICE(m_batt_lang__checker_AVal, batt_m_batt_lang__checker_AVal)
BATT_DECLARE_SLICE(m_batt_lang__checker_AState, batt_m_batt_lang__checker_AState)
BATT_DECLARE_SLICE(m_batt_lang__checker_ASite, batt_m_batt_lang__checker_ASite)
BATT_DECLARE_SLICE(m_batt_lang__checker_AHash, batt_m_batt_lang__checker_AHash)
BATT_DECLARE_SLICE(m_batt_lang__checker_ACase, batt_m_batt_lang__checker_ACase)
BATT_DECLARE_SLICE(m_batt_lang__checker_ALoop, batt_m_batt_lang__checker_ALoop)
BATT_DECLARE_SLICE(m_batt_lang__checker_ShortWalk, batt_m_batt_lang__checker_ShortWalk)
BATT_DECLARE_SLICE(m_batt_lang__checker_ShortVisit, batt_m_batt_lang__checker_ShortVisit)
struct batt_m_batt_lang__checker_UseBinding {
    batt_text alias;
    int64_t mod_idx;
};
struct batt_m_batt_lang__checker_VarInfo {
    batt_text name;
    batt_m_batt_lang__checker_Type typ;
    bool is_mut;
    bool is_param;
    bool ro_view;
    int64_t decl_depth;
    int64_t val_depth;
    int64_t write_depth;
    int64_t scope_level;
    batt_slice_m_batt_lang__checker_AEntry av;
};
struct batt_m_batt_lang__checker_EffParamInfo {
    batt_text name;
    batt_m_util__diag_Pos pos;
    bool used;
};
struct batt_m_batt_lang__checker_TestCallEdge {
    int64_t caller;
    int64_t callee;
};
struct batt_m_batt_lang__checker_Checker {
    batt_mut_slice_m_batt_lang__checker_NamedType types;
    int64_t type_cnt;
    batt_m_util__list__T_i64_List *platform_type_ids;
    batt_m_util__list__T_i64_List *main_type_ids;
    batt_mut_slice_m_batt_lang__checker_EffectInfo effects;
    int64_t eff_info_cnt;
    batt_mut_slice_m_batt_lang__checker_ModuleInfo modules;
    int64_t mod_cnt;
    batt_slice_m_batt_lang__loader_Module raw_mods;
    batt_mut_slice_m_batt_lang__checker_EntryInfo entries;
    int64_t entry_cnt;
    batt_mut_slice_m_batt_lang__checker_FuncInfo funcs;
    int64_t func_cnt;
    batt_m_util__list__T_i64_List *main_func_ids;
    batt_mut_slice_m_batt_lang__checker_TestInfo tests;
    int64_t test_cnt;
    batt_mut_slice_bool func_has_assert;
    batt_mut_slice_m_batt_lang__checker_TestCallEdge test_call_edges;
    int64_t test_edge_cnt;
    int64_t bool_id;
    int64_t u8_id;
    int64_t i64_id;
    int64_t text_id;
    int64_t cur_eff_idx;
    int64_t cur_mod_idx;
    batt_slice_m_batt_lang__checker_UseBinding cur_uses;
    batt_slice_m_batt_lang__ast_UseDecl cur_use_decls;
    int64_t an_origin_cnt;
    int64_t an_self_origin;
    batt_mut_slice_bool an_used;
    batt_mut_slice_m_batt_lang__checker_AProv an_contents;
    batt_mut_slice_m_batt_lang__checker_ASite an_sites;
    batt_slice_i64 an_param_origin;
    batt_mut_slice_m_batt_lang__checker_AProv an_self_pass;
    batt_mut_slice_m_batt_lang__checker_AHash an_generic;
    batt_mut_slice_m_batt_lang__checker_ALoop an_loops;
    int64_t an_loop_cnt;
    bool an_on;
    bool an_reach;
    bool defer_sig_hash;
    bool cur_in_header;
    bool cur_allow_platform;
    bool cur_in_test_file;
    bool has_method_self;
    bool in_anon_fn;
    int64_t cur_func_id;
    batt_m_batt_lang__checker_Type cur_method_self;
    batt_m_batt_lang__checker_ResolvedSig anon_sig;
    int64_t anon_type_seq;
    batt_mut_slice_m_batt_lang__checker_VarInfo vars;
    int64_t var_cnt;
    int64_t scope_level;
    batt_mut_slice_m_batt_lang__checker_EffParamInfo eff_params;
    int64_t eff_cnt;
    int64_t loop_depth;
    int64_t arena_depth;
    bool in_contract;
    bool allow_result;
    bool allow_self;
    bool has_contract_ret;
    batt_m_batt_lang__checker_Type contract_ret;
    batt_m_batt_lang__checker_Type self_type;
    bool has_err;
    batt_m_util__diag_Diag err;
};
struct batt_m_batt_lang__checker_ExprRes {
    batt_m_batt_lang__checker_Type typ;
    bool is_mut;
    int64_t depth;
    int64_t write_depth;
    bool is_opt;
    batt_slice_m_batt_lang__checker_AEntry av;
};
struct batt_m_batt_lang__checker_AEntry {
    batt_slice_text path;
    batt_slice_i64 prov;
};
struct batt_m_batt_lang__checker_AProv {
    batt_slice_i64 ids;
};
struct batt_m_batt_lang__checker_AVal {
    batt_slice_m_batt_lang__checker_AEntry es;
};
struct batt_m_batt_lang__checker_AState {
    bool reach;
    batt_slice_m_batt_lang__checker_AVal vars;
    batt_slice_m_batt_lang__checker_AProv contents;
};
struct batt_m_batt_lang__checker_ASite {
    batt_text key;
    batt_m_batt_lang__checker_Type typ;
};
struct batt_m_batt_lang__checker_AHash {
    batt_m_util__diag_Pos pos;
    bool is_self;
    batt_text name;
    batt_text msg;
    batt_text recur;
    batt_slice_m_batt_lang__checker_ACase cases;
};
struct batt_m_batt_lang__checker_ACase {
    batt_slice_m_batt_lang__loader_TypeParamBind binds;
    bool used;
};
struct batt_m_batt_lang__checker_ALoop {
    bool has_brk;
    batt_m_batt_lang__checker_AState brk;
    bool has_cont;
    batt_m_batt_lang__checker_AState cont;
};
typedef enum batt_m_batt_lang__checker_ShortWalk_tag : int32_t {
    batt_m_batt_lang__checker_ShortWalk_tag_No = 0,
    batt_m_batt_lang__checker_ShortWalk_tag_Yes = 1,
    batt_m_batt_lang__checker_ShortWalk_tag_Full = 2,
} batt_m_batt_lang__checker_ShortWalk_tag;
struct batt_m_batt_lang__checker_ShortWalk {
    batt_m_batt_lang__checker_ShortWalk_tag tag;
};
typedef enum batt_m_batt_lang__checker_ShortVisit_tag : int32_t {
    batt_m_batt_lang__checker_ShortVisit_tag_Seen = 0,
    batt_m_batt_lang__checker_ShortVisit_tag_Added = 1,
    batt_m_batt_lang__checker_ShortVisit_tag_Full = 2,
} batt_m_batt_lang__checker_ShortVisit_tag;
struct batt_m_batt_lang__checker_ShortVisit {
    batt_m_batt_lang__checker_ShortVisit_tag tag;
};
BATT_DEFINE_OPT(m_batt_lang__checker_UseBinding, batt_m_batt_lang__checker_UseBinding)
BATT_DEFINE_OPT(m_batt_lang__checker_VarInfo, batt_m_batt_lang__checker_VarInfo)
BATT_DEFINE_OPT(m_batt_lang__checker_EffParamInfo, batt_m_batt_lang__checker_EffParamInfo)
BATT_DEFINE_OPT(m_batt_lang__checker_TestCallEdge, batt_m_batt_lang__checker_TestCallEdge)
BATT_DEFINE_OPT(m_batt_lang__checker_Checker, batt_m_batt_lang__checker_Checker)
BATT_DEFINE_OPT(m_batt_lang__checker_ExprRes, batt_m_batt_lang__checker_ExprRes)
BATT_DEFINE_OPT(m_batt_lang__checker_AEntry, batt_m_batt_lang__checker_AEntry)
BATT_DEFINE_OPT(m_batt_lang__checker_AProv, batt_m_batt_lang__checker_AProv)
BATT_DEFINE_OPT(m_batt_lang__checker_AVal, batt_m_batt_lang__checker_AVal)
BATT_DEFINE_OPT(m_batt_lang__checker_AState, batt_m_batt_lang__checker_AState)
BATT_DEFINE_OPT(m_batt_lang__checker_ASite, batt_m_batt_lang__checker_ASite)
BATT_DEFINE_OPT(m_batt_lang__checker_AHash, batt_m_batt_lang__checker_AHash)
BATT_DEFINE_OPT(m_batt_lang__checker_ACase, batt_m_batt_lang__checker_ACase)
BATT_DEFINE_OPT(m_batt_lang__checker_ALoop, batt_m_batt_lang__checker_ALoop)
BATT_DEFINE_OPT(m_batt_lang__checker_ShortWalk, batt_m_batt_lang__checker_ShortWalk)
BATT_DEFINE_OPT(m_batt_lang__checker_ShortVisit, batt_m_batt_lang__checker_ShortVisit)

#ifndef _BATT_OPT_ptr_m_util__list__T_i64_Chunk
#define _BATT_OPT_ptr_m_util__list__T_i64_Chunk
typedef struct batt_opt_ptr_m_util__list__T_i64_Chunk { bool ok; const batt_m_util__list__T_i64_Chunk *value; } batt_opt_ptr_m_util__list__T_i64_Chunk;
#endif

BATT_DEFINE_NEW_SLICE_FILL(m_batt_lang__checker_TestCallEdge, batt_m_batt_lang__checker_TestCallEdge)
BATT_DEFINE_MUT_SLICE_GET(m_batt_lang__checker_TestCallEdge, batt_m_batt_lang__checker_TestCallEdge)
BATT_DEFINE_MUT_SLICE_SET(m_batt_lang__checker_TestCallEdge, batt_m_batt_lang__checker_TestCallEdge)
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__checker_UseBinding, batt_m_batt_lang__checker_UseBinding)
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__checker_UseBinding, batt_m_batt_lang__checker_UseBinding)
BATT_DEFINE_NEW_SLICE_CAP(m_batt_lang__checker_UseBinding, batt_m_batt_lang__checker_UseBinding)
BATT_DEFINE_MUT_SLICE_PUSH(m_batt_lang__checker_UseBinding, batt_m_batt_lang__checker_UseBinding)
BATT_DEFINE_MUT_SLICE_PTR(m_batt_lang__checker_VarInfo, batt_m_batt_lang__checker_VarInfo)
BATT_DEFINE_SLICE_PTR(m_batt_lang__checker_VarInfo, batt_m_batt_lang__checker_VarInfo)
BATT_DEFINE_NEW_SLICE_FILL(m_batt_lang__checker_VarInfo, batt_m_batt_lang__checker_VarInfo)
BATT_DEFINE_MUT_SLICE_GET(m_batt_lang__checker_VarInfo, batt_m_batt_lang__checker_VarInfo)
BATT_DEFINE_MUT_SLICE_SET(m_batt_lang__checker_VarInfo, batt_m_batt_lang__checker_VarInfo)
BATT_DEFINE_NEW_SLICE_FILL(m_batt_lang__checker_EffParamInfo, batt_m_batt_lang__checker_EffParamInfo)
BATT_DEFINE_MUT_SLICE_GET(m_batt_lang__checker_EffParamInfo, batt_m_batt_lang__checker_EffParamInfo)
BATT_DEFINE_MUT_SLICE_SET(m_batt_lang__checker_EffParamInfo, batt_m_batt_lang__checker_EffParamInfo)
BATT_DEFINE_MUT_SLICE_PTR(m_batt_lang__checker_EffParamInfo, batt_m_batt_lang__checker_EffParamInfo)
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__checker_AProv, batt_m_batt_lang__checker_AProv)
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__checker_ASite, batt_m_batt_lang__checker_ASite)
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__checker_AHash, batt_m_batt_lang__checker_AHash)
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__checker_ALoop, batt_m_batt_lang__checker_ALoop)
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__checker_AEntry, batt_m_batt_lang__checker_AEntry)
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__checker_AEntry, batt_m_batt_lang__checker_AEntry)
BATT_DEFINE_NEW_SLICE_CAP(m_batt_lang__checker_AEntry, batt_m_batt_lang__checker_AEntry)
BATT_DEFINE_MUT_SLICE_PUSH(m_batt_lang__checker_AEntry, batt_m_batt_lang__checker_AEntry)
BATT_DEFINE_NEW_SLICE_COPY(m_batt_lang__checker_AEntry, batt_m_batt_lang__checker_AEntry)
BATT_DEFINE_SLICE_PTR(m_batt_lang__checker_AProv, batt_m_batt_lang__checker_AProv)
BATT_DEFINE_MUT_SLICE_PTR(m_batt_lang__checker_AProv, batt_m_batt_lang__checker_AProv)
BATT_DEFINE_MUT_SLICE_SET(m_batt_lang__checker_AProv, batt_m_batt_lang__checker_AProv)
BATT_DEFINE_NEW_SLICE_CAP(m_batt_lang__checker_ASite, batt_m_batt_lang__checker_ASite)
BATT_DEFINE_MUT_SLICE_PUSH(m_batt_lang__checker_ASite, batt_m_batt_lang__checker_ASite)
BATT_DEFINE_NEW_SLICE_CAP(m_batt_lang__checker_AProv, batt_m_batt_lang__checker_AProv)
BATT_DEFINE_MUT_SLICE_PUSH(m_batt_lang__checker_AProv, batt_m_batt_lang__checker_AProv)
BATT_DEFINE_MUT_SLICE_PTR(m_batt_lang__checker_ASite, batt_m_batt_lang__checker_ASite)
BATT_DEFINE_MUT_SLICE_SET(m_batt_lang__checker_ASite, batt_m_batt_lang__checker_ASite)
BATT_DEFINE_NEW_SLICE_CAP(m_batt_lang__checker_AVal, batt_m_batt_lang__checker_AVal)
BATT_DEFINE_MUT_SLICE_PUSH(m_batt_lang__checker_AVal, batt_m_batt_lang__checker_AVal)
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__checker_AVal, batt_m_batt_lang__checker_AVal)
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__checker_AProv, batt_m_batt_lang__checker_AProv)
BATT_DEFINE_SLICE_PTR(m_batt_lang__checker_AVal, batt_m_batt_lang__checker_AVal)
BATT_DEFINE_SLICE_GET(m_batt_lang__checker_AProv, batt_m_batt_lang__checker_AProv)
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__checker_AVal, batt_m_batt_lang__checker_AVal)
BATT_DEFINE_NEW_SLICE_COPY(m_batt_lang__checker_ACase, batt_m_batt_lang__checker_ACase)
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__checker_ACase, batt_m_batt_lang__checker_ACase)
BATT_DEFINE_NEW_SLICE_CAP(m_batt_lang__checker_ACase, batt_m_batt_lang__checker_ACase)
BATT_DEFINE_MUT_SLICE_PUSH(m_batt_lang__checker_ACase, batt_m_batt_lang__checker_ACase)
BATT_DEFINE_MUT_SLICE_SET(m_batt_lang__checker_AHash, batt_m_batt_lang__checker_AHash)
BATT_DEFINE_NEW_SLICE_CAP(m_batt_lang__checker_AHash, batt_m_batt_lang__checker_AHash)
BATT_DEFINE_MUT_SLICE_PUSH(m_batt_lang__checker_AHash, batt_m_batt_lang__checker_AHash)
BATT_DEFINE_MUT_SLICE_PTR(m_batt_lang__checker_ACase, batt_m_batt_lang__checker_ACase)
BATT_DEFINE_MUT_SLICE_GET(m_batt_lang__checker_ALoop, batt_m_batt_lang__checker_ALoop)
BATT_DEFINE_MUT_SLICE_SET(m_batt_lang__checker_ALoop, batt_m_batt_lang__checker_ALoop)
BATT_DEFINE_NEW_SLICE_CAP(m_batt_lang__checker_ALoop, batt_m_batt_lang__checker_ALoop)
BATT_DEFINE_MUT_SLICE_PUSH(m_batt_lang__checker_ALoop, batt_m_batt_lang__checker_ALoop)
BATT_DEFINE_NEW_SLICE_FILL(m_batt_lang__checker_AProv, batt_m_batt_lang__checker_AProv)

static int64_t batt_m_batt_lang__checker_fn_parse_i64_lit(batt_arena *arena, batt_text s);
static bool batt_m_batt_lang__checker_fn_is_valid_i64_decimal(batt_arena *arena, batt_text s);
static bool batt_m_batt_lang__checker_fn_is_valid_i32_decimal(batt_arena *arena, batt_text s);
static batt_opt_i64 batt_m_batt_lang__checker_Checker_declare_type(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_text name, batt_m_batt_lang__checker_TypeKind kind, bool is_platform, bool is_mod_pub);
static void batt_m_batt_lang__checker_Checker_set_type_visibility(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid, bool is_opaque, bool is_sealed);
static void batt_m_batt_lang__checker_Checker_set_type_kind(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid, batt_m_batt_lang__checker_TypeKind kind);
static batt_m_batt_lang__checker_TypeKind batt_m_batt_lang__checker_Checker_classify_enum_kind(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_EnumDecl d);
static batt_opt_i64 batt_m_batt_lang__checker_Checker_register_enum_header(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_EnumDecl d, bool is_platform, bool is_mod_pub);
static batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_Checker_resolve_type(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_TypeExpr te);
static batt_m_batt_lang__checker_ResolvedSig batt_m_batt_lang__checker_Checker_resolve_signature(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_Signature sig);
static void batt_m_batt_lang__checker_Checker_resolve_refined_bases(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__ast_RefinedTypeDecl decls);
static void batt_m_batt_lang__checker_Checker_resolve_fn_shapes(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__ast_FnShapeDecl decls, bool defer);
static void batt_m_batt_lang__checker_Checker_resolve_struct_fields(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__ast_StructDecl decls);
static void batt_m_batt_lang__checker_Checker_resolve_enum_bodies(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__ast_EnumDecl decls);
static void batt_m_batt_lang__checker_Checker_check_value_cycles_dfs(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid, batt_mut_slice_i64 state);
static void batt_m_batt_lang__checker_Checker_check_value_cycles(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_i64 type_ids);
static void batt_m_batt_lang__checker_Checker_check_fnshape_cycles_dfs(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid, batt_mut_slice_i64 state);
static void batt_m_batt_lang__checker_Checker_check_fnshape_cycles(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_i64 type_ids);
static void batt_m_batt_lang__checker_Checker_check_refined_predicates(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__ast_RefinedTypeDecl decls);
static void batt_m_batt_lang__checker_Checker_check_contracts_with_self(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_Signature ast_sig, batt_m_batt_lang__checker_ResolvedSig sig, batt_slice_m_batt_lang__ast_ContractClause contracts, bool has_mself, batt_m_batt_lang__checker_Type mself);
static void batt_m_batt_lang__checker_Checker_declare_operation(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_OperationDecl d);
static int64_t batt_m_batt_lang__checker_Checker_add_effect_info(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_EffectInfo ei);
static void batt_m_batt_lang__checker_Checker_check_effect(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__loader_LoadedEffect eff);
static void batt_m_batt_lang__checker_Checker_check_platform(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_PlatformFile pf, batt_slice_m_batt_lang__loader_LoadedEffect effects);
static void batt_m_batt_lang__checker_Checker_register_method_op(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, int64_t recv_tid, bool recv_mutate, batt_text name, batt_m_batt_lang__checker_ResolvedSig sig, int64_t fid);
static void batt_m_batt_lang__checker_Checker_check_module(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__loader_Module mod_ast);
static void batt_m_batt_lang__checker_Checker_check_source(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_SourceFile sf);
static bool batt_m_batt_lang__checker_Checker_te_depends_on_type_param(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_TypeExpr te, int64_t depth);
static bool batt_m_batt_lang__checker_Checker_local_decl_depends(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__ast_StructDecl structs, batt_slice_m_batt_lang__ast_EnumDecl enums, batt_text name, int64_t depth);
static bool batt_m_batt_lang__checker_fn_when_names_equal(batt_arena *arena, batt_slice_m_batt_lang__ast_WhenUnmut a, batt_slice_m_batt_lang__ast_WhenUnmut b);
static batt_opt_i64 batt_m_batt_lang__checker_Checker_bind_type_id(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__loader_TypeParamBind b);
static bool batt_m_batt_lang__checker_Checker_in_most_mut_instance(batt_arena *arena, batt_m_batt_lang__checker_Checker *self);
static void batt_m_batt_lang__checker_Checker_check_when_hash(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_Signature sig, batt_m_batt_lang__checker_ResolvedSig rsig, batt_slice_m_batt_lang__ast_WhenUnmut ws);
static void batt_m_batt_lang__checker_Checker_set_type_assume(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid, batt_m_batt_lang__checker_TypeAssume assume);
static batt_opt_m_batt_lang__checker_Type batt_m_batt_lang__checker_Checker_bind_type(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__loader_TypeParamBind b);
static bool batt_m_batt_lang__checker_Checker_bind_holds_mut(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_text name);
static batt_text batt_m_batt_lang__checker_Checker_when_blocked(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__ast_WhenUnmut ws);
static void batt_m_batt_lang__checker_Checker_check_unmut_binds(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__loader_Module m);
static void batt_m_batt_lang__checker_Checker_check_func_usable(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, int64_t fid);
static batt_m_batt_lang__checker_ResolvedSig batt_m_batt_lang__checker_fn_dummy_sig(batt_arena *arena);
static batt_m_batt_lang__ast_Signature batt_m_batt_lang__checker_fn_dummy_ast_sig(batt_arena *arena);
static batt_m_batt_lang__ast_OperationDecl batt_m_batt_lang__checker_fn_dummy_op_decl(batt_arena *arena);
static batt_m_batt_lang__ast_RefinedTypeDecl batt_m_batt_lang__checker_fn_dummy_refined_decl(batt_arena *arena);
static batt_m_batt_lang__checker_NamedType batt_m_batt_lang__checker_fn_dummy_named_type(batt_arena *arena);
static batt_m_batt_lang__checker_EntryInfo batt_m_batt_lang__checker_fn_dummy_entry_info(batt_arena *arena);
static batt_m_batt_lang__checker_FuncInfo batt_m_batt_lang__checker_fn_dummy_func_info(batt_arena *arena);
static batt_m_batt_lang__checker_TestInfo batt_m_batt_lang__checker_fn_dummy_test_info(batt_arena *arena);
static int64_t batt_m_batt_lang__checker_Checker_add_test(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_TestInfo ti);
static void batt_m_batt_lang__checker_Checker_mark_func_has_assert(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t fid);
static void batt_m_batt_lang__checker_Checker_record_test_call_edge(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t callee_fid);
static void batt_m_batt_lang__checker_Checker_verify_test_asserts(batt_arena *arena, batt_m_batt_lang__checker_Checker *self);
static batt_m_batt_lang__checker_EffectInfo batt_m_batt_lang__checker_fn_dummy_effect_info(batt_arena *arena);
static batt_m_batt_lang__checker_ModuleInfo batt_m_batt_lang__checker_fn_dummy_module_info(batt_arena *arena);
static batt_m_batt_lang__checker_VarInfo batt_m_batt_lang__checker_fn_dummy_var(batt_arena *arena);
static batt_m_batt_lang__checker_EffParamInfo batt_m_batt_lang__checker_fn_dummy_eff(batt_arena *arena);
static batt_slice_i64 batt_m_batt_lang__checker_fn_append_i64(batt_arena *arena, batt_slice_i64 arr, int64_t v);
static batt_slice_m_batt_lang__checker_OpInfo batt_m_batt_lang__checker_fn_append_op(batt_arena *arena, batt_slice_m_batt_lang__checker_OpInfo arr, batt_m_batt_lang__checker_OpInfo op);
static void batt_m_batt_lang__checker_Checker_fail(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_text msg);
static int64_t batt_m_batt_lang__checker_Checker_add_type(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_NamedType nt);
static void batt_m_batt_lang__checker_Checker_add_platform_type_id(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid);
static void batt_m_batt_lang__checker_Checker_add_main_type_id(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid);
static void batt_m_batt_lang__checker_Checker_add_entry(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_EntryInfo ei);
static int64_t batt_m_batt_lang__checker_Checker_add_func(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_FuncInfo fi);
static void batt_m_batt_lang__checker_Checker_add_main_func_id(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t fid);
static int64_t batt_m_batt_lang__checker_Checker_add_module(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_ModuleInfo mi);
static void batt_m_batt_lang__checker_Checker_add_op(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t owner_id, batt_m_batt_lang__checker_OpInfo op);
static int64_t batt_m_batt_lang__checker_Checker_intern_fn_type(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_ResolvedSig sig);
static bool batt_m_batt_lang__checker_Checker_is_internal_type(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_NamedType nt);
static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_module_by_name(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_text name);
static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_use_alias(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_text alias);
static void batt_m_batt_lang__checker_Checker_set_uses(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__ast_UseDecl uses);
static batt_opt_i64 batt_m_batt_lang__checker_Checker_lookup_type_in_canon(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_text canon_mod, batt_text name);
static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_type_in_list(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_slice_i64 ids, batt_text name);
static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_builtin_type(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_text name);
static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_effect_alias(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_text alias);
static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_type_in_chunks(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, const batt_m_util__list__T_i64_List *ids, batt_text name);
static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_platform_type(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_text name);
static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_main_type(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_text name);
static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_local_declared_type(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_text name);
static batt_opt_i64 batt_m_batt_lang__checker_Checker_lookup_type(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_text mod_alias, batt_text name);
static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_func_in_list(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_slice_i64 ids, batt_text name);
static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_func_in_chunks(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, const batt_m_util__list__T_i64_List *ids, batt_text name);
static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_cur_func(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_text name);
static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_entry(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_text name);
static void batt_m_batt_lang__checker_Checker_push_scope(batt_arena *arena, batt_m_batt_lang__checker_Checker *self);
static void batt_m_batt_lang__checker_Checker_pop_scope(batt_arena *arena, batt_m_batt_lang__checker_Checker *self);
static batt_opt_i64 batt_m_batt_lang__checker_Checker_lookup_var(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_text name);
static void batt_m_batt_lang__checker_Checker_declare_var(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_VarInfo info);
static void batt_m_batt_lang__checker_Checker_add_eff_param(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_text name, batt_m_util__diag_Pos pos);
static void batt_m_batt_lang__checker_Checker_mark_eff_used(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *expr);
static batt_m_batt_lang__checker_Checker * batt_m_batt_lang__checker_fn_make_checker(batt_arena *arena);
static batt_text batt_m_batt_lang__checker_fn_check_case_text(batt_arena *arena, batt_m_batt_lang__loader_Module m);
static bool batt_m_batt_lang__checker_Checker_param_ro_view(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_ResolvedSig sig, int64_t j);
static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_fn_empty_expr_res(batt_arena *arena);
static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_fn_expr_res(batt_arena *arena, batt_m_batt_lang__checker_Type typ, bool is_mut, int64_t depth);
static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_fn_expr_res_wd(batt_arena *arena, batt_m_batt_lang__checker_Type typ, bool is_mut, int64_t depth, int64_t write_depth);
static bool batt_m_batt_lang__checker_Checker_is_place_expr(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *expr);
static bool batt_m_batt_lang__checker_Checker_in_generic_module(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self);
static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_expr_or_arena_place(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *expr, bool is_arena);
static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_arena_place(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *expr);
static batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_Checker_read_only_view(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_Type t);
static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_operand(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *expr, bool has_exp, batt_m_batt_lang__checker_Type exp_t);
static bool batt_m_batt_lang__checker_Checker_judges_arena(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self);
static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_expr(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *expr);
static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_expr_expected(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *expr, bool has_exp, batt_m_batt_lang__checker_Type exp_t);
static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_expr_expected_opt(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *expr, bool has_exp, batt_m_batt_lang__checker_Type exp_t, bool allow_opt);
static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_anon_fn(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_AnonFnExpr af);
static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_selector_expr(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_SelectorExpr e);
static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_binary_expr(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_BinaryExpr e);
static void batt_m_batt_lang__checker_Checker_check_call_args(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_CallExpr call, batt_m_batt_lang__checker_ResolvedSig sig, int64_t fid);
static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_variant_call(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_CallExpr call, int64_t tid, batt_text vname);
static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_fn_value_call(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_CallExpr call, batt_m_util__diag_Pos callee_pos, batt_m_batt_lang__checker_Type callee_t);
static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_call(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_CallExpr call);
static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_fn_no_av(batt_arena *arena);
static batt_slice_i64 batt_m_batt_lang__checker_fn_prov_union(batt_arena *arena, batt_slice_i64 a, batt_slice_i64 b);
static batt_slice_i64 batt_m_batt_lang__checker_fn_prov_one(batt_arena *arena, int64_t id);
static bool batt_m_batt_lang__checker_fn_prov_eq(batt_arena *arena, batt_slice_i64 a, batt_slice_i64 b);
static bool batt_m_batt_lang__checker_fn_path_eq(batt_arena *arena, batt_slice_text a, batt_slice_text b);
static bool batt_m_batt_lang__checker_fn_path_has_prefix(batt_arena *arena, batt_slice_text p, batt_slice_text pre);
static batt_slice_text batt_m_batt_lang__checker_fn_path_cons(batt_arena *arena, batt_text name, batt_slice_text rest);
static batt_slice_text batt_m_batt_lang__checker_fn_path_concat(batt_arena *arena, batt_slice_text a, batt_slice_text b);
static batt_slice_text batt_m_batt_lang__checker_fn_wild_path(batt_arena *arena);
static bool batt_m_batt_lang__checker_fn_is_wild(batt_arena *arena, batt_slice_text p);
static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_fn_av_add(batt_arena *arena, batt_slice_m_batt_lang__checker_AEntry av, batt_slice_text path, batt_slice_i64 prov);
static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_fn_av_join(batt_arena *arena, batt_slice_m_batt_lang__checker_AEntry a, batt_slice_m_batt_lang__checker_AEntry b);
static bool batt_m_batt_lang__checker_fn_av_eq(batt_arena *arena, batt_slice_m_batt_lang__checker_AEntry a, batt_slice_m_batt_lang__checker_AEntry b);
static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_fn_av_select(batt_arena *arena, batt_slice_m_batt_lang__checker_AEntry av, batt_text name);
static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_fn_av_prefix(batt_arena *arena, batt_text name, batt_slice_m_batt_lang__checker_AEntry av);
static batt_slice_i64 batt_m_batt_lang__checker_fn_av_all(batt_arena *arena, batt_slice_m_batt_lang__checker_AEntry av);
static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_fn_av_set_path(batt_arena *arena, batt_slice_m_batt_lang__checker_AEntry av, batt_slice_text path, batt_slice_m_batt_lang__checker_AEntry nv);
static batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_Checker_type_at_path(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_Type t, batt_slice_text path);
static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_Checker_av_strip(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__checker_AEntry av, batt_m_batt_lang__checker_Type t);
static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_Checker_av_expand(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_Type t, batt_slice_i64 prov, batt_slice_text prefix);
static batt_slice_i64 batt_m_batt_lang__checker_Checker_an_contents_of(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_slice_i64 prov);
static batt_slice_i64 batt_m_batt_lang__checker_fn_av_ref(batt_arena *arena, batt_slice_m_batt_lang__checker_AEntry av);
static void batt_m_batt_lang__checker_Checker_an_mark(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t id);
static void batt_m_batt_lang__checker_Checker_an_write_through(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_i64 prov);
static void batt_m_batt_lang__checker_Checker_an_escape(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_i64 prov);
static batt_slice_i64 batt_m_batt_lang__checker_Checker_an_reachable(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_slice_i64 prov);
static void batt_m_batt_lang__checker_Checker_an_pass(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_i64 prov, bool self_call, int64_t target);
static bool batt_m_batt_lang__checker_Checker_an_is_self_call(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, int64_t fid);
static void batt_m_batt_lang__checker_Checker_an_settle_self_pass(batt_arena *arena, batt_m_batt_lang__checker_Checker *self);
static void batt_m_batt_lang__checker_Checker_an_store(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_i64 base, batt_slice_i64 val);
static int64_t batt_m_batt_lang__checker_Checker_an_region(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos);
static void batt_m_batt_lang__checker_Checker_an_note_alloc(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_Type t);
static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_Checker_an_alloc(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_slice_m_batt_lang__checker_AEntry inner);
static batt_mut_slice_m_batt_lang__checker_AProv batt_m_batt_lang__checker_fn_copy_contents(batt_arena *arena, batt_slice_m_batt_lang__checker_AProv c);
static batt_m_batt_lang__checker_AState batt_m_batt_lang__checker_Checker_an_snapshot(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self);
static void batt_m_batt_lang__checker_Checker_an_restore(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_AState st);
static batt_slice_m_batt_lang__checker_AProv batt_m_batt_lang__checker_fn_join_contents(batt_arena *arena, batt_slice_m_batt_lang__checker_AProv a, batt_slice_m_batt_lang__checker_AProv b);
static batt_m_batt_lang__checker_AState batt_m_batt_lang__checker_fn_an_join(batt_arena *arena, batt_m_batt_lang__checker_AState a, batt_m_batt_lang__checker_AState b);
static bool batt_m_batt_lang__checker_fn_an_state_eq(batt_arena *arena, batt_m_batt_lang__checker_AState a, batt_m_batt_lang__checker_AState b);
static batt_m_batt_lang__checker_AState batt_m_batt_lang__checker_fn_unreachable_state(batt_arena *arena);
static void batt_m_batt_lang__checker_Checker_an_set_var(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t vi, batt_slice_m_batt_lang__checker_AEntry av);
static void batt_m_batt_lang__checker_Checker_an_bind(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_text name, batt_slice_m_batt_lang__checker_AEntry av);
static void batt_m_batt_lang__checker_Checker_an_return(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__checker_AEntry av, batt_m_batt_lang__checker_Type t);
static bool batt_m_batt_lang__checker_fn_is_upper_name(batt_arena *arena, batt_text name);
static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_Checker_an_eval(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *e);
static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_Checker_an_read(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_slice_i64 prov);
static batt_slice_i64 batt_m_batt_lang__checker_Checker_an_place_ref(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *e);
static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_Checker_an_pat_av(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *target, batt_text variant, bool is_ptr);
static batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_Checker_an_ret_type(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self);
static void batt_m_batt_lang__checker_Checker_an_assign(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_AssignStmt s, batt_m_batt_lang__checker_Type t);
static void batt_m_batt_lang__checker_Checker_an_report(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_text names, batt_slice_m_util__diag_Pos poss, batt_slice_bool is_value, batt_text self_name, batt_m_util__diag_Pos self_pos);
static void batt_m_batt_lang__checker_Checker_an_note_generic(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_AHash h);
static bool batt_m_batt_lang__checker_fn_always_unmut(batt_arena *arena, batt_slice_m_batt_lang__checker_ACase cases, bool used, int64_t pi);
static void batt_m_batt_lang__checker_Checker_an_report_generic(batt_arena *arena, batt_m_batt_lang__checker_Checker *self);
static void batt_m_batt_lang__checker_Checker_an_jump(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, bool is_cont);
static void batt_m_batt_lang__checker_Checker_an_push_loop(batt_arena *arena, batt_m_batt_lang__checker_Checker *self);
static batt_m_batt_lang__checker_ALoop batt_m_batt_lang__checker_Checker_an_pop_loop(batt_arena *arena, batt_m_batt_lang__checker_Checker *self);
static void batt_m_batt_lang__checker_Checker_an_loop(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_Stmt stmt);
static void batt_m_batt_lang__checker_Checker_an_body(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__ast_Param eps, batt_m_batt_lang__checker_ResolvedSig sig, batt_slice_m_batt_lang__ast_Param pps, bool self_mut, batt_text self_name, batt_m_util__diag_Pos self_pos, batt_slice_m_batt_lang__ast_Stmt stmts);
static bool batt_m_batt_lang__checker_fn_ends_with_terminating(batt_arena *arena, batt_slice_m_batt_lang__ast_Stmt stmts);
static bool batt_m_batt_lang__checker_fn_ends_with_diverging(batt_arena *arena, batt_slice_m_batt_lang__ast_Stmt stmts);
static void batt_m_batt_lang__checker_Checker_check_func_body(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t fid);
static void batt_m_batt_lang__checker_Checker_check_block(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Block *b);
static void batt_m_batt_lang__checker_Checker_check_if_stmt(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_IfStmt s);
static void batt_m_batt_lang__checker_Checker_check_if_let_stmt(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_IfLetStmt s);
static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_lvalue_expr(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *e);
static void batt_m_batt_lang__checker_Checker_check_let_else_stmt(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_LetElseStmt s);
static void batt_m_batt_lang__checker_Checker_check_stmt(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_Stmt stmt);
static void batt_m_batt_lang__checker_Checker_check_return_stmt(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_ReturnStmt s, batt_m_batt_lang__checker_ResolvedSig cur_sig);
static void batt_m_batt_lang__checker_Checker_check_loop_once(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_Stmt stmt);
static batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_Checker_check_assign_stmt(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_AssignStmt s);
static batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_fn_void_type(batt_arena *arena);
static batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_fn_value_type(batt_arena *arena, int64_t tid);
static int64_t batt_m_batt_lang__checker_fn_underlying_id(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, int64_t tid);
static batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_fn_type_underlying(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t);
static bool batt_m_batt_lang__checker_fn_type_equal(batt_arena *arena, batt_m_batt_lang__checker_Type a, batt_m_batt_lang__checker_Type b);
static bool batt_m_batt_lang__checker_fn_type_compatible(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type actual, batt_m_batt_lang__checker_Type target);
static bool batt_m_batt_lang__checker_fn_type_is_effect(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t);
static bool batt_m_batt_lang__checker_fn_type_is_int(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t);
static batt_text batt_m_batt_lang__checker_fn_type_str(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t);
static batt_opt_bool batt_m_batt_lang__checker_fn_assumed_mut_ref(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t);
static int64_t batt_m_batt_lang__checker_fn_short_walk_max(batt_arena *arena);
static batt_m_batt_lang__checker_ShortVisit batt_m_batt_lang__checker_fn_short_walk_visit(batt_arena *arena, batt_mut_slice_i64 seen, int64_t u);
static batt_m_batt_lang__checker_ShortWalk batt_m_batt_lang__checker_fn_contains_mut_ref_short(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t, batt_mut_slice_i64 seen);
static bool batt_m_batt_lang__checker_fn_contains_mut_ref_dfs(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t, batt_mut_slice_bool seen);
static bool batt_m_batt_lang__checker_fn_type_contains_mut_ref(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t);
static batt_m_batt_lang__checker_ShortWalk batt_m_batt_lang__checker_fn_contains_arena_ref_short(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t, batt_mut_slice_i64 seen);
static bool batt_m_batt_lang__checker_fn_contains_arena_ref_dfs(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t, batt_mut_slice_bool seen);
static bool batt_m_batt_lang__checker_fn_type_contains_arena_ref(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t);
static bool batt_m_batt_lang__checker_fn_sig_equal(batt_arena *arena, batt_m_batt_lang__checker_ResolvedSig a, batt_m_batt_lang__checker_ResolvedSig b);
static batt_opt_i64 batt_m_batt_lang__checker_fn_find_field(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, batt_text name);
static batt_opt_i64 batt_m_batt_lang__checker_fn_find_enum_value(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, batt_text name);
static batt_opt_i64 batt_m_batt_lang__checker_fn_find_variant(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, batt_text name);
static batt_opt_i64 batt_m_batt_lang__checker_fn_find_op(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, batt_text name);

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

static inline batt_m_util__list__T_i64_List *_batt_new_m_util__list__T_i64_List(batt_arena *arena, batt_m_util__list__T_i64_List val) {
    batt_m_util__list__T_i64_List *p = BATT_ARENA_NEW(arena, batt_m_util__list__T_i64_List);
    *p = val;
    return p;
}

static inline batt_m_batt_lang__checker_Checker *_batt_new_m_batt_lang__checker_Checker(batt_arena *arena, batt_m_batt_lang__checker_Checker val) {
    batt_m_batt_lang__checker_Checker *p = BATT_ARENA_NEW(arena, batt_m_batt_lang__checker_Checker);
    *p = val;
    return p;
}

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_set_type_visibility(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid, bool is_opaque, bool is_sealed, const char *, int) {
    batt_m_batt_lang__checker_Checker_set_type_visibility(arena, self, tid, is_opaque, is_sealed);
}
#else
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_set_type_visibility(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid, bool is_opaque, bool is_sealed, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((tid >= INT64_C(0)) && (tid < self->type_cnt)), "requires failed: set_type_visibility", _batt_file, _batt_line);
    _BATT_CONTRACT_AT(!(is_opaque && is_sealed), "requires failed: set_type_visibility", _batt_file, _batt_line);
    batt_m_batt_lang__checker_Checker_set_type_visibility(arena, self, tid, is_opaque, is_sealed);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_set_type_kind(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid, batt_m_batt_lang__checker_TypeKind kind, const char *, int) {
    batt_m_batt_lang__checker_Checker_set_type_kind(arena, self, tid, kind);
}
#else
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_set_type_kind(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid, batt_m_batt_lang__checker_TypeKind kind, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((tid >= INT64_C(0)) && (tid < self->type_cnt)), "requires failed: set_type_kind", _batt_file, _batt_line);
    batt_m_batt_lang__checker_Checker_set_type_kind(arena, self, tid, kind);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_check_value_cycles_dfs(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid, batt_mut_slice_i64 state, const char *, int) {
    batt_m_batt_lang__checker_Checker_check_value_cycles_dfs(arena, self, tid, state);
}
#else
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_check_value_cycles_dfs(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid, batt_mut_slice_i64 state, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((tid >= INT64_C(0)) && (tid < self->type_cnt)), "requires failed: check_value_cycles_dfs", _batt_file, _batt_line);
    _BATT_CONTRACT_AT(((int64_t)state->len == self->type_cnt), "requires failed: check_value_cycles_dfs", _batt_file, _batt_line);
    batt_m_batt_lang__checker_Checker_check_value_cycles_dfs(arena, self, tid, state);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_check_fnshape_cycles_dfs(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid, batt_mut_slice_i64 state, const char *, int) {
    batt_m_batt_lang__checker_Checker_check_fnshape_cycles_dfs(arena, self, tid, state);
}
#else
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_check_fnshape_cycles_dfs(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid, batt_mut_slice_i64 state, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((tid >= INT64_C(0)) && (tid < self->type_cnt)), "requires failed: check_fnshape_cycles_dfs", _batt_file, _batt_line);
    _BATT_CONTRACT_AT(((int64_t)state->len == self->type_cnt), "requires failed: check_fnshape_cycles_dfs", _batt_file, _batt_line);
    batt_m_batt_lang__checker_Checker_check_fnshape_cycles_dfs(arena, self, tid, state);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_batt_lang__checker_Checker_add_effect_info(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_EffectInfo ei, const char *, int) {
    return batt_m_batt_lang__checker_Checker_add_effect_info(arena, self, ei);
}
#else
static inline int64_t _batt_call_fn_batt_m_batt_lang__checker_Checker_add_effect_info(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_EffectInfo ei, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(!((*(&self->effects))->len == 0), "requires failed: add_effect_info", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_Checker_add_effect_info(arena, self, ei);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_register_method_op(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, int64_t recv_tid, bool recv_mutate, batt_text name, batt_m_batt_lang__checker_ResolvedSig sig, int64_t fid, const char *, int) {
    batt_m_batt_lang__checker_Checker_register_method_op(arena, self, pos, recv_tid, recv_mutate, name, sig, fid);
}
#else
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_register_method_op(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, int64_t recv_tid, bool recv_mutate, batt_text name, batt_m_batt_lang__checker_ResolvedSig sig, int64_t fid, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((recv_tid >= INT64_C(0)) && (recv_tid < self->type_cnt)), "requires failed: register_method_op", _batt_file, _batt_line);
    _BATT_CONTRACT_AT(((fid >= INT64_C(0)) && (fid < self->func_cnt)), "requires failed: register_method_op", _batt_file, _batt_line);
    batt_m_batt_lang__checker_Checker_register_method_op(arena, self, pos, recv_tid, recv_mutate, name, sig, fid);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_set_type_assume(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid, batt_m_batt_lang__checker_TypeAssume assume, const char *, int) {
    batt_m_batt_lang__checker_Checker_set_type_assume(arena, self, tid, assume);
}
#else
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_set_type_assume(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid, batt_m_batt_lang__checker_TypeAssume assume, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((tid >= INT64_C(0)) && (tid < self->type_cnt)), "requires failed: set_type_assume", _batt_file, _batt_line);
    batt_m_batt_lang__checker_Checker_set_type_assume(arena, self, tid, assume);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_batt_lang__checker_Checker_add_type(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_NamedType nt, const char *, int) {
    return batt_m_batt_lang__checker_Checker_add_type(arena, self, nt);
}
#else
static inline int64_t _batt_call_fn_batt_m_batt_lang__checker_Checker_add_type(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_NamedType nt, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(!((*(&self->types))->len == 0), "requires failed: add_type", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_Checker_add_type(arena, self, nt);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_add_entry(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_EntryInfo ei, const char *, int) {
    batt_m_batt_lang__checker_Checker_add_entry(arena, self, ei);
}
#else
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_add_entry(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_EntryInfo ei, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(!((*(&self->entries))->len == 0), "requires failed: add_entry", _batt_file, _batt_line);
    batt_m_batt_lang__checker_Checker_add_entry(arena, self, ei);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_batt_lang__checker_Checker_add_func(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_FuncInfo fi, const char *, int) {
    return batt_m_batt_lang__checker_Checker_add_func(arena, self, fi);
}
#else
static inline int64_t _batt_call_fn_batt_m_batt_lang__checker_Checker_add_func(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_FuncInfo fi, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(!((*(&self->funcs))->len == 0), "requires failed: add_func", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_Checker_add_func(arena, self, fi);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_batt_lang__checker_Checker_add_module(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_ModuleInfo mi, const char *, int) {
    return batt_m_batt_lang__checker_Checker_add_module(arena, self, mi);
}
#else
static inline int64_t _batt_call_fn_batt_m_batt_lang__checker_Checker_add_module(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_ModuleInfo mi, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(!((*(&self->modules))->len == 0), "requires failed: add_module", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_Checker_add_module(arena, self, mi);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t owner_id, batt_m_batt_lang__checker_OpInfo op, const char *, int) {
    batt_m_batt_lang__checker_Checker_add_op(arena, self, owner_id, op);
}
#else
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t owner_id, batt_m_batt_lang__checker_OpInfo op, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((owner_id >= INT64_C(0)) && (owner_id < self->type_cnt)), "requires failed: add_op", _batt_file, _batt_line);
    batt_m_batt_lang__checker_Checker_add_op(arena, self, owner_id, op);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_push_scope(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const char *, int) {
    batt_m_batt_lang__checker_Checker_push_scope(arena, self);
}
#else
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_push_scope(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((self->scope_level >= INT64_C(0)), "requires failed: push_scope", _batt_file, _batt_line);
    batt_m_batt_lang__checker_Checker_push_scope(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const char *, int) {
    batt_m_batt_lang__checker_Checker_pop_scope(arena, self);
}
#else
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((self->scope_level > INT64_C(0)), "requires failed: pop_scope", _batt_file, _batt_line);
    batt_m_batt_lang__checker_Checker_pop_scope(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_declare_var(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_VarInfo info, const char *, int) {
    batt_m_batt_lang__checker_Checker_declare_var(arena, self, pos, info);
}
#else
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_declare_var(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_VarInfo info, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(!((*(&self->vars))->len == 0), "requires failed: declare_var", _batt_file, _batt_line);
    batt_m_batt_lang__checker_Checker_declare_var(arena, self, pos, info);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_add_eff_param(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_text name, batt_m_util__diag_Pos pos, const char *, int) {
    batt_m_batt_lang__checker_Checker_add_eff_param(arena, self, name, pos);
}
#else
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_add_eff_param(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_text name, batt_m_util__diag_Pos pos, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(!((*(&self->eff_params))->len == 0), "requires failed: add_eff_param", _batt_file, _batt_line);
    batt_m_batt_lang__checker_Checker_add_eff_param(arena, self, name, pos);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline bool _batt_call_fn_batt_m_batt_lang__checker_Checker_param_ro_view(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_ResolvedSig sig, int64_t j, const char *, int) {
    return batt_m_batt_lang__checker_Checker_param_ro_view(arena, self, sig, j);
}
#else
static inline bool _batt_call_fn_batt_m_batt_lang__checker_Checker_param_ro_view(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_ResolvedSig sig, int64_t j, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((j >= INT64_C(0)) && (j < (int64_t)sig.pure_params->len)), "requires failed: param_ro_view", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_Checker_param_ro_view(arena, self, sig, j);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__checker_ExprRes _batt_call_fn_batt_m_batt_lang__checker_Checker_check_variant_call(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_CallExpr call, int64_t tid, batt_text vname, const char *, int) {
    return batt_m_batt_lang__checker_Checker_check_variant_call(arena, self, call, tid, vname);
}
#else
static inline batt_m_batt_lang__checker_ExprRes _batt_call_fn_batt_m_batt_lang__checker_Checker_check_variant_call(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_CallExpr call, int64_t tid, batt_text vname, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((tid >= INT64_C(0)) && (tid < self->type_cnt)), "requires failed: check_variant_call", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_Checker_check_variant_call(arena, self, call, tid, vname);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__checker_ALoop _batt_call_fn_batt_m_batt_lang__checker_Checker_an_pop_loop(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const char *, int) {
    return batt_m_batt_lang__checker_Checker_an_pop_loop(arena, self);
}
#else
static inline batt_m_batt_lang__checker_ALoop _batt_call_fn_batt_m_batt_lang__checker_Checker_an_pop_loop(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((self->an_loop_cnt > INT64_C(0)), "requires failed: an_pop_loop", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_Checker_an_pop_loop(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_check_func_body(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t fid, const char *, int) {
    batt_m_batt_lang__checker_Checker_check_func_body(arena, self, fid);
}
#else
static inline void _batt_call_fn_batt_m_batt_lang__checker_Checker_check_func_body(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t fid, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((fid >= INT64_C(0)) && (fid < self->func_cnt)), "requires failed: check_func_body", _batt_file, _batt_line);
    batt_m_batt_lang__checker_Checker_check_func_body(arena, self, fid);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, int64_t tid, const char *, int) {
    return batt_m_batt_lang__checker_fn_underlying_id(arena, types, tid);
}
#else
static inline int64_t _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, int64_t tid, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((tid >= batt_neg_i64(INT64_C(1))) && (tid < (int64_t)types->len)), "requires failed: underlying_id", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_fn_underlying_id(arena, types, tid);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline bool _batt_call_fn_batt_m_batt_lang__checker_fn_contains_mut_ref_dfs(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t, batt_mut_slice_bool seen, const char *, int) {
    return batt_m_batt_lang__checker_fn_contains_mut_ref_dfs(arena, types, t, seen);
}
#else
static inline bool _batt_call_fn_batt_m_batt_lang__checker_fn_contains_mut_ref_dfs(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t, batt_mut_slice_bool seen, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)seen->len == (int64_t)types->len), "requires failed: contains_mut_ref_dfs", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_fn_contains_mut_ref_dfs(arena, types, t, seen);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline bool _batt_call_fn_batt_m_batt_lang__checker_fn_contains_arena_ref_dfs(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t, batt_mut_slice_bool seen, const char *, int) {
    return batt_m_batt_lang__checker_fn_contains_arena_ref_dfs(arena, types, t, seen);
}
#else
static inline bool _batt_call_fn_batt_m_batt_lang__checker_fn_contains_arena_ref_dfs(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t, batt_mut_slice_bool seen, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)seen->len == (int64_t)types->len), "requires failed: contains_arena_ref_dfs", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_fn_contains_arena_ref_dfs(arena, types, t, seen);
}
#endif

batt_m_batt_lang__checker_CheckResult batt_m_batt_lang__checker_check_program(batt_arena *arena, batt_m_batt_lang__ast_PlatformFile pf, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_slice_m_batt_lang__loader_Module mods, batt_m_batt_lang__ast_SourceFile sf, batt_slice_m_batt_lang__loader_EmbedAsset embeds) {
    batt_m_batt_lang__checker_Checker *c = batt_m_batt_lang__checker_fn_make_checker(arena);
    c->raw_mods = mods;
    batt_m_batt_lang__checker_Checker_check_platform(arena, c, pf, effects);
    if (c->has_err) {
        return (batt_m_batt_lang__checker_CheckResult){ .tag = batt_m_batt_lang__checker_CheckResult_tag_Err, .data = { .Err = c->err } };
    }
    int64_t real_mod_cnt = batt_neg_i64(INT64_C(1));
    {
        batt_slice_m_batt_lang__loader_Module _batt_it_0 = mods;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__loader_Module m = _batt_it_0->ptr[_batt_i_0];
            if (m.check_only && (real_mod_cnt < INT64_C(0))) {
                real_mod_cnt = c->mod_cnt;
            }
            batt_m_batt_lang__checker_Checker_check_module(arena, c, m);
            if (c->has_err) {
                if (m.check_only && !(m.type_binds->len == 0)) {
                    return (batt_m_batt_lang__checker_CheckResult){ .tag = batt_m_batt_lang__checker_CheckResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, (&c->err)->pos, batt_text_join(arena, (const batt_text[]){ (&c->err)->message, BATT_TEXT(" [generic check of '"), m.mod_name, BATT_TEXT("' with "), batt_m_batt_lang__checker_fn_check_case_text(arena, m), BATT_TEXT("]") }, 6)) } };
                }
                return (batt_m_batt_lang__checker_CheckResult){ .tag = batt_m_batt_lang__checker_CheckResult_tag_Err, .data = { .Err = c->err } };
            }
        }
    }
    if (real_mod_cnt < INT64_C(0)) {
        real_mod_cnt = c->mod_cnt;
    }
    batt_m_batt_lang__checker_Checker_an_report_generic(arena, c);
    if (c->has_err) {
        return (batt_m_batt_lang__checker_CheckResult){ .tag = batt_m_batt_lang__checker_CheckResult_tag_Err, .data = { .Err = c->err } };
    }
    batt_m_batt_lang__checker_Checker_check_source(arena, c, sf);
    if (c->has_err) {
        return (batt_m_batt_lang__checker_CheckResult){ .tag = batt_m_batt_lang__checker_CheckResult_tag_Err, .data = { .Err = c->err } };
    }
    batt_m_batt_lang__checker_Checker_verify_test_asserts(arena, c);
    if (c->has_err) {
        return (batt_m_batt_lang__checker_CheckResult){ .tag = batt_m_batt_lang__checker_CheckResult_tag_Err, .data = { .Err = c->err } };
    }
    return (batt_m_batt_lang__checker_CheckResult){
        .tag = batt_m_batt_lang__checker_CheckResult_tag_Ok,
        .data = {
            .Ok = (batt_m_batt_lang__checker_CheckedProgram){
                .platform_file = pf,
                .effects = _batt_as_ro_slice_m_batt_lang__checker_EffectInfo(_batt_mut_slice_sub_m_batt_lang__checker_EffectInfo(arena, c->effects, INT64_C(0), true, c->eff_info_cnt, __FILE__, __LINE__)),
                .source_file = sf,
                .types = _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, c->types, INT64_C(0), true, c->type_cnt, __FILE__, __LINE__)),
                .platform_type_ids = batt_m_util__list__T_i64_List_slice(arena, c->platform_type_ids),
                .main_type_ids = batt_m_util__list__T_i64_List_slice(arena, c->main_type_ids),
                .modules = _batt_as_ro_slice_m_batt_lang__checker_ModuleInfo(_batt_mut_slice_sub_m_batt_lang__checker_ModuleInfo(arena, c->modules, INT64_C(0), true, real_mod_cnt, __FILE__, __LINE__)),
                .entries = _batt_as_ro_slice_m_batt_lang__checker_EntryInfo(_batt_mut_slice_sub_m_batt_lang__checker_EntryInfo(arena, c->entries, INT64_C(0), true, c->entry_cnt, __FILE__, __LINE__)),
                .funcs = _batt_as_ro_slice_m_batt_lang__checker_FuncInfo(_batt_mut_slice_sub_m_batt_lang__checker_FuncInfo(arena, c->funcs, INT64_C(0), true, c->func_cnt, __FILE__, __LINE__)),
                .main_func_ids = batt_m_util__list__T_i64_List_slice(arena, c->main_func_ids),
                .embeds = embeds,
                .tests = _batt_as_ro_slice_m_batt_lang__checker_TestInfo(_batt_mut_slice_sub_m_batt_lang__checker_TestInfo(arena, c->tests, INT64_C(0), true, c->test_cnt, __FILE__, __LINE__)),
            },
        },
    };
}

static int64_t batt_m_batt_lang__checker_fn_parse_i64_lit(batt_arena *, batt_text s) {
    int64_t acc = INT64_C(0);
    {
        batt_text _batt_it_0 = s;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0.len; _batt_i_0++) {
            uint8_t ch = _batt_it_0.ptr[_batt_i_0];
            int64_t d = batt_sub_i64(batt_u8_to_i64(ch), INT64_C(48));
            acc = batt_add_i64(batt_mul_i64(acc, INT64_C(10)), d);
        }
    }
    return acc;
}

static bool batt_m_batt_lang__checker_fn_is_valid_i64_decimal(batt_arena *, batt_text s) {
    if (batt_text_is_empty(s) || (batt_text_len(s) > INT64_C(19))) {
        return false;
    }
    if (batt_text_len(s) == INT64_C(19)) {
        batt_text max_s = BATT_TEXT("9223372036854775807");
        {
            int64_t _batt_e_0 = INT64_C(19);
            for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
                int64_t a = batt_u8_to_i64(batt_text_byte(s, i));
                int64_t b = batt_u8_to_i64(batt_text_byte(max_s, i));
                if (a < b) {
                    return true;
                }
                if (a > b) {
                    return false;
                }
            }
        }
    }
    return true;
}

static bool batt_m_batt_lang__checker_fn_is_valid_i32_decimal(batt_arena *, batt_text s) {
    if (batt_text_is_empty(s) || (batt_text_len(s) > INT64_C(10))) {
        return false;
    }
    if (batt_text_len(s) == INT64_C(10)) {
        batt_text max_s = BATT_TEXT("2147483647");
        {
            int64_t _batt_e_0 = INT64_C(10);
            for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
                int64_t a = batt_u8_to_i64(batt_text_byte(s, i));
                int64_t b = batt_u8_to_i64(batt_text_byte(max_s, i));
                if (a < b) {
                    return true;
                }
                if (a > b) {
                    return false;
                }
            }
        }
    }
    return true;
}

static batt_opt_i64 batt_m_batt_lang__checker_Checker_declare_type(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_text name, batt_m_batt_lang__checker_TypeKind kind, bool is_platform, bool is_mod_pub) {
    if (batt_text_eq(name, BATT_TEXT("_"))) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, pos, BATT_TEXT("type name cannot be '_'"));
        return (batt_opt_i64){ .ok = false };
    }
    {
        batt_opt_i64 _batt_m_0 = batt_m_batt_lang__checker_Checker_find_builtin_type(arena, self, name);
        if (_batt_m_0.ok) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot redeclare built-in type '"), name, BATT_TEXT("'") }, 3));
            return (batt_opt_i64){ .ok = false };
        }
    }
    batt_m_batt_lang__checker_NamedType nt_empty = batt_m_batt_lang__checker_fn_dummy_named_type(arena);
    if (self->cur_mod_idx >= INT64_C(0)) {
        batt_m_batt_lang__checker_ModuleInfo mi = _batt_mut_slice_get_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, __FILE__, __LINE__);
        {
            batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_find_type_in_list(arena, self, mi.all_type_ids, name);
            if (_batt_m_1.ok) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate type declaration '"), name, BATT_TEXT("' in module '"), mi.name, BATT_TEXT("'") }, 5));
                return (batt_opt_i64){ .ok = false };
            }
        }
        int64_t tid = _batt_call_fn_batt_m_batt_lang__checker_Checker_add_type(arena, self, (batt_m_batt_lang__checker_NamedType){
            .id = batt_neg_i64(INT64_C(1)),
            .name = name,
            .module_name = mi.name,
            .cname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_m_"), mi.name, BATT_TEXT("_"), name }, 4),
            .slice_key = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("m_"), mi.name, BATT_TEXT("_"), name }, 4),
            .kind = kind,
            .is_opaque = false,
            .is_sealed = false,
            .base_id = batt_neg_i64(INT64_C(1)),
            .assume = batt_m_batt_lang__checker_TypeAssume_None,
            .has_refined_decl = false,
            .refined_decl = nt_empty.refined_decl,
            .fields = nt_empty.fields,
            .enum_values = nt_empty.enum_values,
            .variants = nt_empty.variants,
            .ops = nt_empty.ops,
            .fn_sig = nt_empty.fn_sig,
        }, __FILE__, __LINE__);
        batt_slice_i64 next_all = batt_m_batt_lang__checker_fn_append_i64(arena, mi.all_type_ids, tid);
        batt_slice_i64 next_pub = mi.pub_type_ids;
        if (is_mod_pub) {
            next_pub = batt_m_batt_lang__checker_fn_append_i64(arena, mi.pub_type_ids, tid);
        }
        _batt_mut_slice_set_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, (batt_m_batt_lang__checker_ModuleInfo){
            .name = mi.name,
            .mod_ast = mi.mod_ast,
            .pub_type_ids = next_pub,
            .all_type_ids = next_all,
            .pub_func_ids = mi.pub_func_ids,
            .all_func_ids = mi.all_func_ids,
        }, __FILE__, __LINE__);
        return (batt_opt_i64){ .ok = true, .value = tid };
    }
    if (self->cur_eff_idx >= INT64_C(0)) {
        batt_m_batt_lang__checker_EffectInfo ei = _batt_mut_slice_get_m_batt_lang__checker_EffectInfo(self->effects, self->cur_eff_idx, __FILE__, __LINE__);
        {
            batt_opt_i64 _batt_m_2 = batt_m_batt_lang__checker_Checker_find_type_in_list(arena, self, ei.type_ids, name);
            if (_batt_m_2.ok) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate type declaration '"), name, BATT_TEXT("' in effect '"), ei.alias, BATT_TEXT("'") }, 5));
                return (batt_opt_i64){ .ok = false };
            }
        }
        int64_t tid = _batt_call_fn_batt_m_batt_lang__checker_Checker_add_type(arena, self, (batt_m_batt_lang__checker_NamedType){
            .id = batt_neg_i64(INT64_C(1)),
            .name = name,
            .module_name = ei.alias,
            .cname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), ei.pkg_name, BATT_TEXT("_"), name }, 4),
            .slice_key = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("e_"), ei.pkg_name, BATT_TEXT("_"), name }, 4),
            .kind = kind,
            .is_opaque = false,
            .is_sealed = false,
            .base_id = batt_neg_i64(INT64_C(1)),
            .assume = batt_m_batt_lang__checker_TypeAssume_None,
            .has_refined_decl = false,
            .refined_decl = nt_empty.refined_decl,
            .fields = nt_empty.fields,
            .enum_values = nt_empty.enum_values,
            .variants = nt_empty.variants,
            .ops = nt_empty.ops,
            .fn_sig = nt_empty.fn_sig,
        }, __FILE__, __LINE__);
        batt_m_batt_lang__checker_Checker_add_platform_type_id(arena, self, tid);
        _batt_mut_slice_set_m_batt_lang__checker_EffectInfo(self->effects, self->cur_eff_idx, (batt_m_batt_lang__checker_EffectInfo){
            .pkg_name = ei.pkg_name,
            .alias = ei.alias,
            .eff_ast = ei.eff_ast,
            .type_ids = batt_m_batt_lang__checker_fn_append_i64(arena, ei.type_ids, tid),
        }, __FILE__, __LINE__);
        return (batt_opt_i64){ .ok = true, .value = tid };
    }
    {
        batt_opt_i64 _batt_or_3 = batt_m_batt_lang__checker_Checker_find_platform_type(arena, self, name);
        batt_opt_i64 _batt_orv_3;
        if (_batt_or_3.ok) {
            _batt_orv_3 = _batt_or_3;
        } else {
            _batt_orv_3 = batt_m_batt_lang__checker_Checker_find_main_type(arena, self, name);
        }
        batt_opt_i64 _batt_m_4 = _batt_orv_3;
        if (_batt_m_4.ok) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate type declaration '"), name, BATT_TEXT("'") }, 3));
            return (batt_opt_i64){ .ok = false };
        }
    }
    int64_t tid = _batt_call_fn_batt_m_batt_lang__checker_Checker_add_type(arena, self, (batt_m_batt_lang__checker_NamedType){
        .id = batt_neg_i64(INT64_C(1)),
        .name = name,
        .module_name = BATT_TEXT(""),
        .cname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), name }, 2),
        .slice_key = name,
        .kind = kind,
        .is_opaque = false,
        .is_sealed = false,
        .base_id = batt_neg_i64(INT64_C(1)),
        .assume = batt_m_batt_lang__checker_TypeAssume_None,
        .has_refined_decl = false,
        .refined_decl = nt_empty.refined_decl,
        .fields = nt_empty.fields,
        .enum_values = nt_empty.enum_values,
        .variants = nt_empty.variants,
        .ops = nt_empty.ops,
        .fn_sig = nt_empty.fn_sig,
    }, __FILE__, __LINE__);
    if (is_platform) {
        batt_m_batt_lang__checker_Checker_add_platform_type_id(arena, self, tid);
    } else {
        batt_m_batt_lang__checker_Checker_add_main_type_id(arena, self, tid);
    }
    return (batt_opt_i64){ .ok = true, .value = tid };
}

static void batt_m_batt_lang__checker_Checker_set_type_visibility(batt_arena *, batt_m_batt_lang__checker_Checker *self, int64_t tid, bool is_opaque, bool is_sealed) {
    batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__);
    _batt_mut_slice_set_m_batt_lang__checker_NamedType(self->types, tid, (batt_m_batt_lang__checker_NamedType){
        .id = nt.id,
        .name = nt.name,
        .module_name = nt.module_name,
        .cname = nt.cname,
        .slice_key = nt.slice_key,
        .kind = nt.kind,
        .is_opaque = is_opaque,
        .is_sealed = is_sealed,
        .base_id = nt.base_id,
        .assume = nt.assume,
        .has_refined_decl = nt.has_refined_decl,
        .refined_decl = nt.refined_decl,
        .fields = nt.fields,
        .enum_values = nt.enum_values,
        .variants = nt.variants,
        .ops = nt.ops,
        .fn_sig = nt.fn_sig,
    }, __FILE__, __LINE__);
}

static void batt_m_batt_lang__checker_Checker_set_type_kind(batt_arena *, batt_m_batt_lang__checker_Checker *self, int64_t tid, batt_m_batt_lang__checker_TypeKind kind) {
    batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__);
    _batt_mut_slice_set_m_batt_lang__checker_NamedType(self->types, tid, (batt_m_batt_lang__checker_NamedType){
        .id = nt.id,
        .name = nt.name,
        .module_name = nt.module_name,
        .cname = nt.cname,
        .slice_key = nt.slice_key,
        .kind = kind,
        .is_opaque = nt.is_opaque,
        .is_sealed = nt.is_sealed,
        .base_id = nt.base_id,
        .assume = nt.assume,
        .has_refined_decl = nt.has_refined_decl,
        .refined_decl = nt.refined_decl,
        .fields = nt.fields,
        .enum_values = nt.enum_values,
        .variants = nt.variants,
        .ops = nt.ops,
        .fn_sig = nt.fn_sig,
    }, __FILE__, __LINE__);
}

static batt_m_batt_lang__checker_TypeKind batt_m_batt_lang__checker_Checker_classify_enum_kind(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_EnumDecl d) {
    bool has_int_val = false;
    bool has_payload = false;
    {
        batt_slice_m_batt_lang__ast_Enumerator _batt_it_0 = d.items;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_Enumerator it = _batt_it_0->ptr[_batt_i_0];
            if (!batt_text_is_empty(it.value)) {
                has_int_val = true;
            }
            {
                batt_m_batt_lang__ast_OptTypeExpr _batt_m_1 = it.payload;
                if (_batt_m_1.tag == batt_m_batt_lang__ast_OptTypeExpr_tag_Some) {
                    has_payload = true;
                }
            }
        }
    }
    if (has_int_val && has_payload) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, d.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("enum '"), d.name, BATT_TEXT("' cannot mix integer values and tagged payloads") }, 3));
        return batt_m_batt_lang__checker_TypeKind_TaggedEnum;
    }
    if (has_int_val) {
        return batt_m_batt_lang__checker_TypeKind_IntEnum;
    }
    return batt_m_batt_lang__checker_TypeKind_TaggedEnum;
}

static batt_opt_i64 batt_m_batt_lang__checker_Checker_register_enum_header(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_EnumDecl d, bool is_platform, bool is_mod_pub) {
    batt_m_batt_lang__checker_TypeKind kind = batt_m_batt_lang__checker_Checker_classify_enum_kind(arena, self, d);
    if (self->has_err) {
        return (batt_opt_i64){ .ok = false };
    }
    return batt_m_batt_lang__checker_Checker_declare_type(arena, self, d.pos, d.name, kind, is_platform, is_mod_pub);
}

static batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_Checker_resolve_type(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_TypeExpr te) {
    if (batt_text_is_empty(te.module_name) && (self->cur_mod_idx >= INT64_C(0))) {
        batt_slice_m_batt_lang__loader_TypeParamBind binds = (&_batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, __FILE__, __LINE__)->mod_ast)->type_binds;
        {
            batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_0 = binds;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_batt_lang__loader_TypeParamBind b = _batt_it_0->ptr[_batt_i_0];
                if (batt_text_eq(b.param_name, te.name)) {
                    batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_bind_type_id(arena, self, te.pos, b);
                    if (!_batt_m_1.ok) {
                        return batt_m_batt_lang__checker_fn_void_type(arena);
                    }
                    int64_t tid = _batt_m_1.value;
                    if ((b.target_type.is_ptr || b.target_type.is_slice) && (te.is_ptr || te.is_slice)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, te.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("nested pointer or slice type is not supported for type parameter '"), te.name, BATT_TEXT("'") }, 3));
                        return batt_m_batt_lang__checker_fn_void_type(arena);
                    }
                    bool res_slice = (te.is_slice || b.target_type.is_slice);
                    bool res_ptr = (te.is_ptr || b.target_type.is_ptr);
                    bool res_mut = (te.is_mut || b.target_type.is_mut);
                    int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), tid, __FILE__, __LINE__);
                    if (res_slice && (_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_Effect)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, te.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot create slice of effect type '"), b.target_type.name, BATT_TEXT("'") }, 3));
                        return batt_m_batt_lang__checker_fn_void_type(arena);
                    }
                    if ((_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->is_opaque && !res_ptr) && (self->cur_in_header || !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)))) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, te.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("opaque type '"), _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->name, BATT_TEXT("' can only be used behind a pointer ('*' or 'mut *')") }, 3));
                        return batt_m_batt_lang__checker_fn_void_type(arena);
                    }
                    return (batt_m_batt_lang__checker_Type){ .is_ptr = res_ptr, .is_slice = res_slice, .is_mut = res_mut, .type_id = tid };
                }
            }
        }
    }
    batt_opt_i64 _batt_m_2 = batt_m_batt_lang__checker_Checker_lookup_type(arena, self, te.pos, te.module_name, te.name);
    if (!_batt_m_2.ok) {
        return batt_m_batt_lang__checker_fn_void_type(arena);
    }
    int64_t tid = _batt_m_2.value;
    int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), tid, __FILE__, __LINE__);
    if (te.is_slice && (_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_Effect)) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, te.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot create slice of effect type '"), te.name, BATT_TEXT("'") }, 3));
        return batt_m_batt_lang__checker_fn_void_type(arena);
    }
    if ((_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->is_opaque && !te.is_ptr) && (self->cur_in_header || !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)))) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, te.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("opaque type '"), _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->name, BATT_TEXT("' can only be used behind a pointer ('*' or 'mut *')") }, 3));
        return batt_m_batt_lang__checker_fn_void_type(arena);
    }
    return (batt_m_batt_lang__checker_Type){
        .is_ptr = te.is_ptr,
        .is_slice = te.is_slice,
        .is_mut = te.is_mut,
        .type_id = tid,
    };
}

static batt_m_batt_lang__checker_ResolvedSig batt_m_batt_lang__checker_Checker_resolve_signature(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_Signature sig) {
    batt_mut_slice_m_batt_lang__checker_Type ep = _batt_new_slice_fill_m_batt_lang__checker_Type(arena, batt_m_batt_lang__checker_fn_void_type(arena), (int64_t)sig.effect_params->len, __FILE__, __LINE__);
    batt_mut_slice_m_batt_lang__checker_Type pp = _batt_new_slice_fill_m_batt_lang__checker_Type(arena, batt_m_batt_lang__checker_fn_void_type(arena), (int64_t)sig.pure_params->len, __FILE__, __LINE__);
    int64_t total_p = batt_add_i64((int64_t)sig.effect_params->len, (int64_t)sig.pure_params->len);
    batt_mut_slice_text seen = _batt_new_slice_fill_text(arena, BATT_TEXT(""), total_p, __FILE__, __LINE__);
    int64_t seen_cnt = INT64_C(0);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_0 = sig.effect_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__ast_Param p = _batt_it_0->ptr[_batt_i_0];
            if (!batt_text_eq(p.name, BATT_TEXT("_"))) {
                {
                    int64_t _batt_e_1 = seen_cnt;
                    for (int64_t k = INT64_C(0); k < _batt_e_1; k++) {
                        if (batt_text_eq(*_batt_mut_slice_ptr_text(seen, k, __FILE__, __LINE__), p.name)) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, p.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate parameter '"), p.name, BATT_TEXT("'") }, 3));
                            return batt_m_batt_lang__checker_fn_dummy_sig(arena);
                        }
                    }
                }
                _batt_mut_slice_set_text(seen, seen_cnt, p.name, __FILE__, __LINE__);
                seen_cnt = batt_add_i64(seen_cnt, INT64_C(1));
            }
            batt_m_batt_lang__checker_Type t = batt_m_batt_lang__checker_Checker_resolve_type(arena, self, p.typ);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_dummy_sig(arena);
            }
            if (!batt_m_batt_lang__checker_fn_type_is_effect(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), t)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, p.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("only effect types are allowed before ';' ("), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), batt_m_batt_lang__checker_fn_value_type(arena, t.type_id)), BATT_TEXT(" is not an effect type)") }, 3));
                return batt_m_batt_lang__checker_fn_dummy_sig(arena);
            }
            _batt_mut_slice_set_m_batt_lang__checker_Type(ep, i, t, __FILE__, __LINE__);
        }
    }
    batt_mut_slice_bool ph = _batt_new_slice_fill_bool(arena, false, (int64_t)sig.pure_params->len, __FILE__, __LINE__);
    batt_mut_slice_bool hd = _batt_new_slice_fill_bool(arena, false, (int64_t)sig.pure_params->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_2 = sig.pure_params;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            int64_t j = (int64_t)_batt_i_2;
            batt_m_batt_lang__ast_Param p = _batt_it_2->ptr[_batt_i_2];
            if (!batt_text_eq(p.name, BATT_TEXT("_"))) {
                {
                    int64_t _batt_e_3 = seen_cnt;
                    for (int64_t k = INT64_C(0); k < _batt_e_3; k++) {
                        if (batt_text_eq(*_batt_mut_slice_ptr_text(seen, k, __FILE__, __LINE__), p.name)) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, p.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate parameter '"), p.name, BATT_TEXT("'") }, 3));
                            return batt_m_batt_lang__checker_fn_dummy_sig(arena);
                        }
                    }
                }
                _batt_mut_slice_set_text(seen, seen_cnt, p.name, __FILE__, __LINE__);
                seen_cnt = batt_add_i64(seen_cnt, INT64_C(1));
            }
            batt_m_batt_lang__checker_Type t = batt_m_batt_lang__checker_Checker_resolve_type(arena, self, p.typ);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_dummy_sig(arena);
            }
            if (batt_m_batt_lang__checker_fn_type_is_effect(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), t)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, p.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("effect type "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), t), BATT_TEXT(" must be declared before ';'") }, 3));
                return batt_m_batt_lang__checker_fn_dummy_sig(arena);
            }
            batt_m_batt_lang__checker_Type pt = t;
            bool hash = p.hash;
            if (!self->defer_sig_hash) {
                bool dep = batt_m_batt_lang__checker_Checker_te_depends_on_type_param(arena, self, p.typ, INT64_C(0));
                if ((!hash && (pt.is_ptr || pt.is_slice)) && batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), pt)) {
                    if ((dep && !p.typ.is_ptr) && !p.typ.is_slice) {
                        pt = (batt_m_batt_lang__checker_Type){
                            .is_ptr = pt.is_ptr,
                            .is_slice = pt.is_slice,
                            .is_mut = false,
                            .type_id = pt.type_id,
                        };
                    } else {
                        batt_m_batt_lang__checker_Type ro = (batt_m_batt_lang__checker_Type){
                            .is_ptr = pt.is_ptr,
                            .is_slice = pt.is_slice,
                            .is_mut = false,
                            .type_id = pt.type_id,
                        };
                        batt_m_batt_lang__checker_Checker_fail(arena, self, p.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("parameter '"), p.name, BATT_TEXT("' of type "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), pt), BATT_TEXT(" must be declared '#"), p.name, BATT_TEXT("' (take "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), ro), BATT_TEXT(" to only read)") }, 9));
                        return batt_m_batt_lang__checker_fn_dummy_sig(arena);
                    }
                }
                if (hash && !batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), pt)) {
                    if (dep) {
                        if (batt_m_batt_lang__checker_Checker_in_most_mut_instance(arena, self)) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, p.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'#' cannot be declared on parameter '"), p.name, BATT_TEXT("': type "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), pt), BATT_TEXT(" holds no mutable reference in any instance of this module") }, 5));
                            return batt_m_batt_lang__checker_fn_dummy_sig(arena);
                        }
                        hash = false;
                        _batt_mut_slice_set_bool(hd, j, true, __FILE__, __LINE__);
                    } else {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, p.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'#' cannot be declared on parameter '"), p.name, BATT_TEXT("': type "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), pt), BATT_TEXT(" holds no mutable reference") }, 5));
                        return batt_m_batt_lang__checker_fn_dummy_sig(arena);
                    }
                }
            }
            _batt_mut_slice_set_m_batt_lang__checker_Type(pp, j, pt, __FILE__, __LINE__);
            _batt_mut_slice_set_bool(ph, j, hash, __FILE__, __LINE__);
        }
    }
    bool has_ret = false;
    batt_m_batt_lang__checker_Type ret_t = batt_m_batt_lang__checker_fn_void_type(arena);
    {
        batt_m_batt_lang__ast_OptTypeExpr _batt_m_4 = sig.return_type;
        if (_batt_m_4.tag == batt_m_batt_lang__ast_OptTypeExpr_tag_Some) {
            batt_m_batt_lang__ast_TypeExpr rt_ast = _batt_m_4.data.Some;
            ret_t = batt_m_batt_lang__checker_Checker_resolve_type(arena, self, rt_ast);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_dummy_sig(arena);
            }
            if (batt_m_batt_lang__checker_fn_type_is_effect(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), ret_t)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, rt_ast.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("effect type "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), ret_t), BATT_TEXT(" cannot be returned (effects are passed only before ';')") }, 3));
                return batt_m_batt_lang__checker_fn_dummy_sig(arena);
            }
            has_ret = true;
        }
    }
    return (batt_m_batt_lang__checker_ResolvedSig){
        .has_semi = sig.has_semi,
        .effect_params = _batt_as_ro_slice_m_batt_lang__checker_Type(_batt_mut_slice_sub_m_batt_lang__checker_Type(arena, ep, INT64_C(0), true, (int64_t)sig.effect_params->len, __FILE__, __LINE__)),
        .pure_params = _batt_as_ro_slice_m_batt_lang__checker_Type(_batt_mut_slice_sub_m_batt_lang__checker_Type(arena, pp, INT64_C(0), true, (int64_t)sig.pure_params->len, __FILE__, __LINE__)),
        .pure_hash = _batt_as_ro_slice_bool(_batt_mut_slice_sub_bool(arena, ph, INT64_C(0), true, (int64_t)sig.pure_params->len, __FILE__, __LINE__)),
        .hash_dropped = _batt_as_ro_slice_bool(_batt_mut_slice_sub_bool(arena, hd, INT64_C(0), true, (int64_t)sig.pure_params->len, __FILE__, __LINE__)),
        .has_return = has_ret,
        .can_be_none = sig.can_be_none,
        .return_type = ret_t,
    };
}

static void batt_m_batt_lang__checker_Checker_resolve_refined_bases(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__ast_RefinedTypeDecl decls) {
    {
        batt_slice_m_batt_lang__ast_RefinedTypeDecl _batt_it_0 = decls;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_RefinedTypeDecl d = _batt_it_0->ptr[_batt_i_0];
            batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_find_local_declared_type(arena, self, d.name);
            if (!_batt_m_1.ok) {
                continue;
            }
            int64_t tid = _batt_m_1.value;
            batt_opt_i64 _batt_m_2 = batt_m_batt_lang__checker_Checker_lookup_type(arena, self, d.pos, d.base_module, d.base_name);
            if (!_batt_m_2.ok) {
                return;
            }
            int64_t base_id = _batt_m_2.value;
            int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), base_id, __FILE__, __LINE__);
            batt_m_batt_lang__checker_TypeKind uk = _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->kind;
            if (((uk == batt_m_batt_lang__checker_TypeKind_Effect) || (uk == batt_m_batt_lang__checker_TypeKind_FnShape)) || _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->is_opaque) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, d.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot refine fnshape, opaque, or effect type '"), d.base_name, BATT_TEXT("'") }, 3));
                return;
            }
            batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__);
            _batt_mut_slice_set_m_batt_lang__checker_NamedType(self->types, tid, (batt_m_batt_lang__checker_NamedType){
                .id = nt.id,
                .name = nt.name,
                .module_name = nt.module_name,
                .cname = nt.cname,
                .slice_key = nt.slice_key,
                .kind = nt.kind,
                .is_opaque = nt.is_opaque,
                .is_sealed = nt.is_sealed,
                .base_id = base_id,
                .assume = nt.assume,
                .has_refined_decl = true,
                .refined_decl = d,
                .fields = nt.fields,
                .enum_values = nt.enum_values,
                .variants = nt.variants,
                .ops = nt.ops,
                .fn_sig = nt.fn_sig,
            }, __FILE__, __LINE__);
        }
    }
}

static void batt_m_batt_lang__checker_Checker_resolve_fn_shapes(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__ast_FnShapeDecl decls, bool defer) {
    {
        batt_slice_m_batt_lang__ast_FnShapeDecl _batt_it_0 = decls;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_FnShapeDecl d = _batt_it_0->ptr[_batt_i_0];
            batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_find_local_declared_type(arena, self, d.name);
            if (!_batt_m_1.ok) {
                continue;
            }
            int64_t tid = _batt_m_1.value;
            self->defer_sig_hash = defer;
            batt_m_batt_lang__checker_ResolvedSig sig = batt_m_batt_lang__checker_Checker_resolve_signature(arena, self, d.sig);
            self->defer_sig_hash = false;
            if (self->has_err) {
                return;
            }
            batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__);
            _batt_mut_slice_set_m_batt_lang__checker_NamedType(self->types, tid, (batt_m_batt_lang__checker_NamedType){
                .id = nt.id,
                .name = nt.name,
                .module_name = nt.module_name,
                .cname = nt.cname,
                .slice_key = nt.slice_key,
                .kind = nt.kind,
                .is_opaque = nt.is_opaque,
                .is_sealed = nt.is_sealed,
                .base_id = nt.base_id,
                .assume = nt.assume,
                .has_refined_decl = nt.has_refined_decl,
                .refined_decl = nt.refined_decl,
                .fields = nt.fields,
                .enum_values = nt.enum_values,
                .variants = nt.variants,
                .ops = nt.ops,
                .fn_sig = sig,
            }, __FILE__, __LINE__);
        }
    }
}

static void batt_m_batt_lang__checker_Checker_resolve_struct_fields(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__ast_StructDecl decls) {
    {
        batt_slice_m_batt_lang__ast_StructDecl _batt_it_0 = decls;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_StructDecl d = _batt_it_0->ptr[_batt_i_0];
            if (d.is_opaque) {
                continue;
            }
            batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_find_local_declared_type(arena, self, d.name);
            if (!_batt_m_1.ok) {
                continue;
            }
            int64_t tid = _batt_m_1.value;
            batt_m_batt_lang__checker_FieldInfo dummy_f = (batt_m_batt_lang__checker_FieldInfo){ .name = BATT_TEXT(""), .typ = batt_m_batt_lang__checker_fn_void_type(arena) };
            batt_mut_slice_m_batt_lang__checker_FieldInfo flist = _batt_new_slice_fill_m_batt_lang__checker_FieldInfo(arena, dummy_f, (int64_t)d.fields->len, __FILE__, __LINE__);
            {
                batt_slice_m_batt_lang__ast_FieldDecl _batt_it_2 = d.fields;
                for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                    int64_t j = (int64_t)_batt_i_2;
                    batt_m_batt_lang__ast_FieldDecl f = _batt_it_2->ptr[_batt_i_2];
                    if (batt_text_eq(f.name, BATT_TEXT("_"))) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, f.pos, BATT_TEXT("field name cannot be '_'"));
                        return;
                    }
                    {
                        int64_t _batt_e_3 = j;
                        for (int64_t k = INT64_C(0); k < _batt_e_3; k++) {
                            if (batt_text_eq(*(&_batt_mut_slice_ptr_m_batt_lang__checker_FieldInfo(flist, k, __FILE__, __LINE__)->name), f.name)) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, f.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate field '"), f.name, BATT_TEXT("' in struct '"), d.name, BATT_TEXT("'") }, 5));
                                return;
                            }
                        }
                    }
                    batt_m_batt_lang__checker_Type ft = batt_m_batt_lang__checker_Checker_resolve_type(arena, self, f.typ);
                    if (self->has_err) {
                        return;
                    }
                    if (batt_m_batt_lang__checker_fn_type_is_effect(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), ft)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, f.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("struct field '"), f.name, BATT_TEXT("' cannot have effect type") }, 3));
                        return;
                    }
                    _batt_mut_slice_set_m_batt_lang__checker_FieldInfo(flist, j, (batt_m_batt_lang__checker_FieldInfo){ .name = f.name, .typ = ft }, __FILE__, __LINE__);
                }
            }
            batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__);
            _batt_mut_slice_set_m_batt_lang__checker_NamedType(self->types, tid, (batt_m_batt_lang__checker_NamedType){
                .id = nt.id,
                .name = nt.name,
                .module_name = nt.module_name,
                .cname = nt.cname,
                .slice_key = nt.slice_key,
                .kind = nt.kind,
                .is_opaque = nt.is_opaque,
                .is_sealed = nt.is_sealed,
                .base_id = nt.base_id,
                .assume = nt.assume,
                .has_refined_decl = nt.has_refined_decl,
                .refined_decl = nt.refined_decl,
                .fields = _batt_as_ro_slice_m_batt_lang__checker_FieldInfo(_batt_mut_slice_sub_m_batt_lang__checker_FieldInfo(arena, flist, INT64_C(0), true, (int64_t)d.fields->len, __FILE__, __LINE__)),
                .enum_values = nt.enum_values,
                .variants = nt.variants,
                .ops = nt.ops,
                .fn_sig = nt.fn_sig,
            }, __FILE__, __LINE__);
        }
    }
}

static void batt_m_batt_lang__checker_Checker_resolve_enum_bodies(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__ast_EnumDecl decls) {
    {
        batt_slice_m_batt_lang__ast_EnumDecl _batt_it_0 = decls;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_EnumDecl d = _batt_it_0->ptr[_batt_i_0];
            if (d.is_opaque) {
                continue;
            }
            batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_find_local_declared_type(arena, self, d.name);
            if (!_batt_m_1.ok) {
                continue;
            }
            int64_t tid = _batt_m_1.value;
            batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__);
            if (nt.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                batt_m_batt_lang__checker_EnumValueInfo dummy_ev = (batt_m_batt_lang__checker_EnumValueInfo){ .name = BATT_TEXT(""), .value = INT64_C(0) };
                batt_mut_slice_m_batt_lang__checker_EnumValueInfo evs = _batt_new_slice_fill_m_batt_lang__checker_EnumValueInfo(arena, dummy_ev, (int64_t)d.items->len, __FILE__, __LINE__);
                {
                    batt_slice_m_batt_lang__ast_Enumerator _batt_it_2 = d.items;
                    for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                        int64_t j = (int64_t)_batt_i_2;
                        batt_m_batt_lang__ast_Enumerator it = _batt_it_2->ptr[_batt_i_2];
                        if (batt_text_is_empty(it.value)) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, it.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("enumerator '"), it.name, BATT_TEXT("' in integer enum '"), d.name, BATT_TEXT("' requires an explicit integer value") }, 5));
                            return;
                        }
                        if (!batt_m_batt_lang__checker_fn_is_valid_i32_decimal(arena, it.value)) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, it.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("enum value out of int32 range: "), it.value }, 2));
                            return;
                        }
                        int64_t val = batt_m_batt_lang__checker_fn_parse_i64_lit(arena, it.value);
                        {
                            int64_t _batt_e_3 = j;
                            for (int64_t k = INT64_C(0); k < _batt_e_3; k++) {
                                if (batt_text_eq(*(&_batt_mut_slice_ptr_m_batt_lang__checker_EnumValueInfo(evs, k, __FILE__, __LINE__)->name), it.name)) {
                                    batt_m_batt_lang__checker_Checker_fail(arena, self, it.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate enumerator '"), it.name, BATT_TEXT("' in enum '"), d.name, BATT_TEXT("'") }, 5));
                                    return;
                                }
                                if (_batt_mut_slice_ptr_m_batt_lang__checker_EnumValueInfo(evs, k, __FILE__, __LINE__)->value == val) {
                                    batt_m_batt_lang__checker_Checker_fail(arena, self, it.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate enum value "), batt_i64_to_text(arena, val), BATT_TEXT(" in enum '"), d.name, BATT_TEXT("'") }, 5));
                                    return;
                                }
                            }
                        }
                        _batt_mut_slice_set_m_batt_lang__checker_EnumValueInfo(evs, j, (batt_m_batt_lang__checker_EnumValueInfo){ .name = it.name, .value = val }, __FILE__, __LINE__);
                    }
                }
                _batt_mut_slice_set_m_batt_lang__checker_NamedType(self->types, tid, (batt_m_batt_lang__checker_NamedType){
                    .id = nt.id,
                    .name = nt.name,
                    .module_name = nt.module_name,
                    .cname = nt.cname,
                    .slice_key = nt.slice_key,
                    .kind = nt.kind,
                    .is_opaque = nt.is_opaque,
                    .is_sealed = nt.is_sealed,
                    .base_id = nt.base_id,
                    .assume = nt.assume,
                    .has_refined_decl = nt.has_refined_decl,
                    .refined_decl = nt.refined_decl,
                    .fields = nt.fields,
                    .enum_values = _batt_as_ro_slice_m_batt_lang__checker_EnumValueInfo(_batt_mut_slice_sub_m_batt_lang__checker_EnumValueInfo(arena, evs, INT64_C(0), true, (int64_t)d.items->len, __FILE__, __LINE__)),
                    .variants = nt.variants,
                    .ops = nt.ops,
                    .fn_sig = nt.fn_sig,
                }, __FILE__, __LINE__);
            } else {
                batt_m_batt_lang__checker_VariantInfo dummy_v = (batt_m_batt_lang__checker_VariantInfo){
                    .name = BATT_TEXT(""),
                    .tag = INT64_C(0),
                    .has_payload = false,
                    .payload = batt_m_batt_lang__checker_fn_void_type(arena),
                };
                batt_mut_slice_m_batt_lang__checker_VariantInfo vs = _batt_new_slice_fill_m_batt_lang__checker_VariantInfo(arena, dummy_v, (int64_t)d.items->len, __FILE__, __LINE__);
                {
                    batt_slice_m_batt_lang__ast_Enumerator _batt_it_4 = d.items;
                    for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                        int64_t j = (int64_t)_batt_i_4;
                        batt_m_batt_lang__ast_Enumerator it = _batt_it_4->ptr[_batt_i_4];
                        {
                            int64_t _batt_e_5 = j;
                            for (int64_t k = INT64_C(0); k < _batt_e_5; k++) {
                                if (batt_text_eq(*(&_batt_mut_slice_ptr_m_batt_lang__checker_VariantInfo(vs, k, __FILE__, __LINE__)->name), it.name)) {
                                    batt_m_batt_lang__checker_Checker_fail(arena, self, it.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate variant '"), it.name, BATT_TEXT("' in enum '"), d.name, BATT_TEXT("'") }, 5));
                                    return;
                                }
                            }
                        }
                        bool has_p = false;
                        batt_m_batt_lang__checker_Type pt = batt_m_batt_lang__checker_fn_void_type(arena);
                        {
                            batt_m_batt_lang__ast_OptTypeExpr _batt_m_6 = it.payload;
                            if (_batt_m_6.tag == batt_m_batt_lang__ast_OptTypeExpr_tag_Some) {
                                batt_m_batt_lang__ast_TypeExpr te = _batt_m_6.data.Some;
                                pt = batt_m_batt_lang__checker_Checker_resolve_type(arena, self, te);
                                if (self->has_err) {
                                    return;
                                }
                                if (batt_m_batt_lang__checker_fn_type_is_effect(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), pt)) {
                                    batt_m_batt_lang__checker_Checker_fail(arena, self, it.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("enum variant '"), it.name, BATT_TEXT("' cannot have effect payload") }, 3));
                                    return;
                                }
                                has_p = true;
                            }
                        }
                        _batt_mut_slice_set_m_batt_lang__checker_VariantInfo(vs, j, (batt_m_batt_lang__checker_VariantInfo){ .name = it.name, .tag = j, .has_payload = has_p, .payload = pt }, __FILE__, __LINE__);
                    }
                }
                _batt_mut_slice_set_m_batt_lang__checker_NamedType(self->types, tid, (batt_m_batt_lang__checker_NamedType){
                    .id = nt.id,
                    .name = nt.name,
                    .module_name = nt.module_name,
                    .cname = nt.cname,
                    .slice_key = nt.slice_key,
                    .kind = nt.kind,
                    .is_opaque = nt.is_opaque,
                    .is_sealed = nt.is_sealed,
                    .base_id = nt.base_id,
                    .assume = nt.assume,
                    .has_refined_decl = nt.has_refined_decl,
                    .refined_decl = nt.refined_decl,
                    .fields = nt.fields,
                    .enum_values = nt.enum_values,
                    .variants = _batt_as_ro_slice_m_batt_lang__checker_VariantInfo(_batt_mut_slice_sub_m_batt_lang__checker_VariantInfo(arena, vs, INT64_C(0), true, (int64_t)d.items->len, __FILE__, __LINE__)),
                    .ops = nt.ops,
                    .fn_sig = nt.fn_sig,
                }, __FILE__, __LINE__);
            }
        }
    }
}

static void batt_m_batt_lang__checker_Checker_check_value_cycles_dfs(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid, batt_mut_slice_i64 state) {
    if (self->has_err) {
        return;
    }
    int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), tid, __FILE__, __LINE__);
    if (_batt_mut_slice_get_i64(state, u, __FILE__, __LINE__) == INT64_C(2)) {
        return;
    }
    if (_batt_mut_slice_get_i64(state, u, __FILE__, __LINE__) == INT64_C(1)) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cyclic value type definition involving '"), _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->name, BATT_TEXT("' (use a pointer or slice to break the cycle)") }, 3));
        return;
    }
    _batt_mut_slice_set_i64(state, u, INT64_C(1), __FILE__, __LINE__);
    batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__);
    if (nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) {
        {
            batt_slice_m_batt_lang__checker_FieldInfo _batt_it_0 = nt.fields;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_batt_lang__checker_FieldInfo f = _batt_it_0->ptr[_batt_i_0];
                batt_m_batt_lang__checker_Type ft = f.typ;
                if ((!ft.is_ptr && !ft.is_slice) && (ft.type_id >= INT64_C(0))) {
                    _batt_call_fn_batt_m_batt_lang__checker_Checker_check_value_cycles_dfs(arena, self, ft.type_id, state, __FILE__, __LINE__);
                    if (self->has_err) {
                        return;
                    }
                }
            }
        }
    } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
        {
            batt_slice_m_batt_lang__checker_VariantInfo _batt_it_1 = nt.variants;
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                batt_m_batt_lang__checker_VariantInfo v = _batt_it_1->ptr[_batt_i_1];
                if (((v.has_payload && !v.payload.is_ptr) && !v.payload.is_slice) && (v.payload.type_id >= INT64_C(0))) {
                    _batt_call_fn_batt_m_batt_lang__checker_Checker_check_value_cycles_dfs(arena, self, v.payload.type_id, state, __FILE__, __LINE__);
                    if (self->has_err) {
                        return;
                    }
                }
            }
        }
    }
    _batt_mut_slice_set_i64(state, u, INT64_C(2), __FILE__, __LINE__);
}

static void batt_m_batt_lang__checker_Checker_check_value_cycles(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_i64 type_ids) {
    batt_mut_slice_i64 state = _batt_new_slice_fill_i64(arena, INT64_C(0), self->type_cnt, __FILE__, __LINE__);
    {
        batt_slice_i64 _batt_it_0 = type_ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t tid = _batt_it_0->ptr[_batt_i_0];
            _batt_call_fn_batt_m_batt_lang__checker_Checker_check_value_cycles_dfs(arena, self, tid, state, __FILE__, __LINE__);
            if (self->has_err) {
                return;
            }
        }
    }
}

static void batt_m_batt_lang__checker_Checker_check_fnshape_cycles_dfs(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid, batt_mut_slice_i64 state) {
    if (self->has_err) {
        return;
    }
    int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), tid, __FILE__, __LINE__);
    if (_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->kind != batt_m_batt_lang__checker_TypeKind_FnShape) {
        return;
    }
    if (_batt_mut_slice_get_i64(state, u, __FILE__, __LINE__) == INT64_C(2)) {
        return;
    }
    if (_batt_mut_slice_get_i64(state, u, __FILE__, __LINE__) == INT64_C(1)) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cyclic fnshape definition involving '"), _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->name, BATT_TEXT("'") }, 3));
        return;
    }
    _batt_mut_slice_set_i64(state, u, INT64_C(1), __FILE__, __LINE__);
    batt_m_batt_lang__checker_ResolvedSig sig = _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->fn_sig;
    {
        batt_slice_m_batt_lang__checker_Type _batt_it_0 = sig.effect_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_Type ep = _batt_it_0->ptr[_batt_i_0];
            if (ep.type_id >= INT64_C(0)) {
                _batt_call_fn_batt_m_batt_lang__checker_Checker_check_fnshape_cycles_dfs(arena, self, ep.type_id, state, __FILE__, __LINE__);
                if (self->has_err) {
                    return;
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_Type _batt_it_1 = sig.pure_params;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_Type pp = _batt_it_1->ptr[_batt_i_1];
            if (pp.type_id >= INT64_C(0)) {
                _batt_call_fn_batt_m_batt_lang__checker_Checker_check_fnshape_cycles_dfs(arena, self, pp.type_id, state, __FILE__, __LINE__);
                if (self->has_err) {
                    return;
                }
            }
        }
    }
    if (sig.has_return && (sig.return_type.type_id >= INT64_C(0))) {
        _batt_call_fn_batt_m_batt_lang__checker_Checker_check_fnshape_cycles_dfs(arena, self, sig.return_type.type_id, state, __FILE__, __LINE__);
        if (self->has_err) {
            return;
        }
    }
    _batt_mut_slice_set_i64(state, u, INT64_C(2), __FILE__, __LINE__);
}

static void batt_m_batt_lang__checker_Checker_check_fnshape_cycles(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_i64 type_ids) {
    batt_mut_slice_i64 state = _batt_new_slice_fill_i64(arena, INT64_C(0), self->type_cnt, __FILE__, __LINE__);
    {
        batt_slice_i64 _batt_it_0 = type_ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t tid = _batt_it_0->ptr[_batt_i_0];
            if (_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_FnShape) {
                _batt_call_fn_batt_m_batt_lang__checker_Checker_check_fnshape_cycles_dfs(arena, self, tid, state, __FILE__, __LINE__);
                if (self->has_err) {
                    return;
                }
            }
        }
    }
}

static void batt_m_batt_lang__checker_Checker_check_refined_predicates(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__ast_RefinedTypeDecl decls) {
    batt_m_batt_lang__checker_Type bool_t = batt_m_batt_lang__checker_fn_value_type(arena, self->bool_id);
    {
        batt_slice_m_batt_lang__ast_RefinedTypeDecl _batt_it_0 = decls;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_RefinedTypeDecl d = _batt_it_0->ptr[_batt_i_0];
            batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_find_local_declared_type(arena, self, d.name);
            if (!_batt_m_1.ok) {
                continue;
            }
            int64_t tid = _batt_m_1.value;
            int64_t prev_vc = self->var_cnt;
            int64_t prev_sl = self->scope_level;
            self->var_cnt = INT64_C(0);
            self->scope_level = INT64_C(0);
            self->in_contract = true;
            self->allow_self = true;
            self->allow_result = false;
            self->self_type = batt_m_batt_lang__checker_fn_value_type(arena, _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__)->base_id);
            batt_m_batt_lang__checker_ExprRes er = batt_m_batt_lang__checker_Checker_check_operand(arena, self, d.cond, true, bool_t);
            self->in_contract = false;
            self->allow_self = false;
            self->var_cnt = prev_vc;
            self->scope_level = prev_sl;
            if (self->has_err) {
                return;
            }
            if (!batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), er.typ), bool_t)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, d.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("where predicate for '"), d.name, BATT_TEXT("' must be bool, got "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), er.typ) }, 4));
                return;
            }
        }
    }
}

static void batt_m_batt_lang__checker_Checker_check_contracts_with_self(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_Signature ast_sig, batt_m_batt_lang__checker_ResolvedSig sig, batt_slice_m_batt_lang__ast_ContractClause contracts, bool has_mself, batt_m_batt_lang__checker_Type mself) {
    if (contracts->len == 0) {
        return;
    }
    int64_t prev_vc = self->var_cnt;
    int64_t prev_sl = self->scope_level;
    bool prev_hms = self->has_method_self;
    batt_m_batt_lang__checker_Type prev_ms = self->cur_method_self;
    self->var_cnt = INT64_C(0);
    self->scope_level = INT64_C(0);
    self->has_method_self = has_mself;
    self->cur_method_self = mself;
    _batt_call_fn_batt_m_batt_lang__checker_Checker_push_scope(arena, self, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_0 = ast_sig.effect_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__ast_Param p = _batt_it_0->ptr[_batt_i_0];
            if (!batt_text_eq(p.name, BATT_TEXT("_"))) {
                _batt_call_fn_batt_m_batt_lang__checker_Checker_declare_var(arena, self, p.pos, (batt_m_batt_lang__checker_VarInfo){
                    .name = p.name,
                    .typ = _batt_slice_get_m_batt_lang__checker_Type(sig.effect_params, i, __FILE__, __LINE__),
                    .is_mut = false,
                    .is_param = true,
                    .ro_view = false,
                    .decl_depth = INT64_C(0),
                    .val_depth = INT64_C(0),
                    .write_depth = INT64_C(0),
                    .scope_level = INT64_C(1),
                    .av = batt_m_batt_lang__checker_fn_no_av(arena),
                }, __FILE__, __LINE__);
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_1 = ast_sig.pure_params;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t j = (int64_t)_batt_i_1;
            batt_m_batt_lang__ast_Param p = _batt_it_1->ptr[_batt_i_1];
            if (!batt_text_eq(p.name, BATT_TEXT("_"))) {
                _batt_call_fn_batt_m_batt_lang__checker_Checker_declare_var(arena, self, p.pos, (batt_m_batt_lang__checker_VarInfo){
                    .name = p.name,
                    .typ = _batt_slice_get_m_batt_lang__checker_Type(sig.pure_params, j, __FILE__, __LINE__),
                    .is_mut = false,
                    .is_param = true,
                    .ro_view = _batt_call_fn_batt_m_batt_lang__checker_Checker_param_ro_view(arena, self, sig, j, __FILE__, __LINE__),
                    .decl_depth = INT64_C(0),
                    .val_depth = INT64_C(0),
                    .write_depth = INT64_C(0),
                    .scope_level = INT64_C(1),
                    .av = batt_m_batt_lang__checker_fn_no_av(arena),
                }, __FILE__, __LINE__);
            }
        }
    }
    self->in_contract = true;
    self->allow_self = false;
    self->has_contract_ret = sig.has_return;
    self->contract_ret = sig.return_type;
    batt_m_batt_lang__checker_Type bool_t = batt_m_batt_lang__checker_fn_value_type(arena, self->bool_id);
    {
        batt_slice_m_batt_lang__ast_ContractClause _batt_it_2 = contracts;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__ast_ContractClause cl = _batt_it_2->ptr[_batt_i_2];
            self->allow_result = cl.is_ensures;
            batt_m_batt_lang__checker_ExprRes er = batt_m_batt_lang__checker_Checker_check_operand(arena, self, cl.cond, true, bool_t);
            if (self->has_err) {
                break;
            }
            if (!batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), er.typ), bool_t)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, cl.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("contract condition must be bool, got "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), er.typ) }, 2));
                break;
            }
        }
    }
    self->in_contract = false;
    self->allow_result = false;
    self->has_contract_ret = false;
    self->has_method_self = prev_hms;
    self->cur_method_self = prev_ms;
    self->var_cnt = prev_vc;
    self->scope_level = prev_sl;
}

static void batt_m_batt_lang__checker_Checker_declare_operation(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_OperationDecl d) {
    if (batt_text_eq(d.name, BATT_TEXT("_"))) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, d.pos, BATT_TEXT("operation name cannot be '_'"));
        return;
    }
    batt_opt_i64 _batt_m_0 = batt_m_batt_lang__checker_Checker_find_platform_type(arena, self, d.type_name);
    if (!_batt_m_0.ok) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, d.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("operation declared on undefined type '"), d.type_name, BATT_TEXT("'") }, 3));
        return;
    }
    int64_t tid = _batt_m_0.value;
    batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__);
    if (nt.kind != batt_m_batt_lang__checker_TypeKind_Effect) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, d.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("platform operations can only be declared on effect types (got '"), d.type_name, BATT_TEXT("')") }, 3));
        return;
    }
    {
        batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_fn_find_op(arena, nt, d.name);
        if (_batt_m_1.ok) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, d.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate operation '"), d.name, BATT_TEXT("' on type '"), d.type_name, BATT_TEXT("'") }, 5));
            return;
        }
    }
    batt_m_batt_lang__checker_ResolvedSig sig = batt_m_batt_lang__checker_Checker_resolve_signature(arena, self, d.sig);
    if (self->has_err) {
        return;
    }
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, self, tid, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = false,
        .needs_arena = true,
        .has_decl = true,
        .decl = d,
        .func_id = batt_neg_i64(INT64_C(1)),
        .owner_id = tid,
        .mutate = d.mutate,
        .name = d.name,
        .sig = sig,
    }, __FILE__, __LINE__);
}

static int64_t batt_m_batt_lang__checker_Checker_add_effect_info(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_EffectInfo ei) {
    if (self->eff_info_cnt == (int64_t)(*(&self->effects))->len) {
        int64_t nc = batt_mul_i64((int64_t)(*(&self->effects))->len, INT64_C(2));
        batt_mut_slice_m_batt_lang__checker_EffectInfo next = _batt_new_slice_fill_m_batt_lang__checker_EffectInfo(arena, batt_m_batt_lang__checker_fn_dummy_effect_info(arena), nc, __FILE__, __LINE__);
        {
            int64_t _batt_e_0 = self->eff_info_cnt;
            for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
                _batt_mut_slice_set_m_batt_lang__checker_EffectInfo(next, i, _batt_mut_slice_get_m_batt_lang__checker_EffectInfo(self->effects, i, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->effects = next;
    }
    int64_t idx = self->eff_info_cnt;
    _batt_mut_slice_set_m_batt_lang__checker_EffectInfo(self->effects, idx, ei, __FILE__, __LINE__);
    self->eff_info_cnt = batt_add_i64(idx, INT64_C(1));
    {
        int64_t _batt_result = idx;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result < self->eff_info_cnt)), "ensures failed: add_effect_info");
#endif
        return _batt_result;
    }
}

static void batt_m_batt_lang__checker_Checker_check_effect(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__loader_LoadedEffect eff) {
    batt_slice_i64 empty_ids = _batt_as_ro_slice_i64(_batt_new_slice_empty_i64(arena));
    int64_t eidx = _batt_call_fn_batt_m_batt_lang__checker_Checker_add_effect_info(arena, self, (batt_m_batt_lang__checker_EffectInfo){
        .pkg_name = eff.pkg_name,
        .alias = eff.alias,
        .eff_ast = eff,
        .type_ids = empty_ids,
    }, __FILE__, __LINE__);
    self->cur_eff_idx = eidx;
    self->cur_mod_idx = batt_neg_i64(INT64_C(1));
    self->cur_allow_platform = true;
    batt_m_util__list__T_batt_lang__ast_RefinedTypeDecl_List rts = batt_m_util__list__T_batt_lang__ast_RefinedTypeDecl_make(arena);
    batt_m_util__list__T_batt_lang__ast_FnShapeDecl_List fshs = batt_m_util__list__T_batt_lang__ast_FnShapeDecl_make(arena);
    batt_m_util__list__T_batt_lang__ast_StructDecl_List sts = batt_m_util__list__T_batt_lang__ast_StructDecl_make(arena);
    batt_m_util__list__T_batt_lang__ast_EnumDecl_List ens = batt_m_util__list__T_batt_lang__ast_EnumDecl_make(arena);
    batt_m_util__list__T_i64_List cyc_ids = batt_m_util__list__T_i64_make(arena);
    {
        batt_slice_m_batt_lang__ast_EffectItem _batt_it_0 = eff.file.decls;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_EffectItem decl = _batt_it_0->ptr[_batt_i_0];
            {
                batt_m_batt_lang__ast_EffectItem _batt_m_1 = decl;
                switch (_batt_m_1.tag) {
                case batt_m_batt_lang__ast_EffectItem_tag_Effect: {
                    batt_m_batt_lang__ast_EffectDecl d = _batt_m_1.data.Effect;
                    batt_opt_i64 _batt_m_2 = batt_m_batt_lang__checker_Checker_declare_type(arena, self, d.pos, d.name, batt_m_batt_lang__checker_TypeKind_Effect, true, false);
                    if (!_batt_m_2.ok) {
                        return;
                    }
                    break;
                }
                case batt_m_batt_lang__ast_EffectItem_tag_RefinedType: {
                    batt_m_batt_lang__ast_RefinedTypeDecl d = _batt_m_1.data.RefinedType;
                    batt_opt_i64 _batt_m_3 = batt_m_batt_lang__checker_Checker_declare_type(arena, self, d.pos, d.name, batt_m_batt_lang__checker_TypeKind_Refined, true, false);
                    if (!_batt_m_3.ok) {
                        return;
                    }
                    batt_m_util__list__T_batt_lang__ast_RefinedTypeDecl_List_push(arena, &rts, d);
                    break;
                }
                case batt_m_batt_lang__ast_EffectItem_tag_FnShape: {
                    batt_m_batt_lang__ast_FnShapeDecl d = _batt_m_1.data.FnShape;
                    batt_opt_i64 _batt_m_4 = batt_m_batt_lang__checker_Checker_declare_type(arena, self, d.pos, d.name, batt_m_batt_lang__checker_TypeKind_FnShape, true, false);
                    if (!_batt_m_4.ok) {
                        return;
                    }
                    batt_m_util__list__T_batt_lang__ast_FnShapeDecl_List_push(arena, &fshs, d);
                    break;
                }
                case batt_m_batt_lang__ast_EffectItem_tag_Struct: {
                    batt_m_batt_lang__ast_StructDecl d = _batt_m_1.data.Struct;
                    batt_opt_i64 _batt_m_5 = batt_m_batt_lang__checker_Checker_declare_type(arena, self, d.pos, d.name, batt_m_batt_lang__checker_TypeKind_Struct, true, false);
                    if (!_batt_m_5.ok) {
                        return;
                    }
                    int64_t tid = _batt_m_5.value;
                    batt_m_util__list__T_i64_List_push(arena, &cyc_ids, tid);
                    batt_m_util__list__T_batt_lang__ast_StructDecl_List_push(arena, &sts, d);
                    break;
                }
                case batt_m_batt_lang__ast_EffectItem_tag_Enum: {
                    batt_m_batt_lang__ast_EnumDecl d = _batt_m_1.data.Enum;
                    batt_opt_i64 _batt_m_6 = batt_m_batt_lang__checker_Checker_register_enum_header(arena, self, d, true, false);
                    if (!_batt_m_6.ok) {
                        return;
                    }
                    int64_t tid = _batt_m_6.value;
                    batt_m_util__list__T_i64_List_push(arena, &cyc_ids, tid);
                    batt_m_util__list__T_batt_lang__ast_EnumDecl_List_push(arena, &ens, d);
                    break;
                }
                default: {
                    break;
                }
                }
            }
            if (self->has_err) {
                return;
            }
        }
    }
    batt_slice_m_batt_lang__ast_RefinedTypeDecl rt_slice = batt_m_util__list__T_batt_lang__ast_RefinedTypeDecl_List_slice(arena, &rts);
    batt_m_batt_lang__checker_Checker_resolve_refined_bases(arena, self, rt_slice);
    if (self->has_err) {
        return;
    }
    batt_m_batt_lang__checker_Checker_resolve_fn_shapes(arena, self, batt_m_util__list__T_batt_lang__ast_FnShapeDecl_List_slice(arena, &fshs), true);
    if (self->has_err) {
        return;
    }
    batt_m_batt_lang__checker_Checker_resolve_struct_fields(arena, self, batt_m_util__list__T_batt_lang__ast_StructDecl_List_slice(arena, &sts));
    if (self->has_err) {
        return;
    }
    batt_m_batt_lang__checker_Checker_resolve_enum_bodies(arena, self, batt_m_util__list__T_batt_lang__ast_EnumDecl_List_slice(arena, &ens));
    if (self->has_err) {
        return;
    }
    batt_m_batt_lang__checker_Checker_check_value_cycles(arena, self, batt_m_util__list__T_i64_List_slice(arena, &cyc_ids));
    if (self->has_err) {
        return;
    }
    batt_m_batt_lang__checker_Checker_resolve_fn_shapes(arena, self, batt_m_util__list__T_batt_lang__ast_FnShapeDecl_List_slice(arena, &fshs), false);
    if (self->has_err) {
        return;
    }
    batt_m_batt_lang__checker_Checker_check_fnshape_cycles(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_EffectInfo(self->effects, eidx, __FILE__, __LINE__)->type_ids);
    if (self->has_err) {
        return;
    }
    batt_m_batt_lang__checker_Checker_check_refined_predicates(arena, self, rt_slice);
    if (self->has_err) {
        return;
    }
    {
        batt_slice_m_batt_lang__ast_EffectItem _batt_it_7 = eff.file.decls;
        for (size_t _batt_i_7 = 0; _batt_i_7 < _batt_it_7->len; _batt_i_7++) {
            batt_m_batt_lang__ast_EffectItem decl = _batt_it_7->ptr[_batt_i_7];
            {
                batt_m_batt_lang__ast_EffectItem _batt_m_8 = decl;
                if (_batt_m_8.tag == batt_m_batt_lang__ast_EffectItem_tag_Operation) {
                    batt_m_batt_lang__ast_OperationDecl d = _batt_m_8.data.Operation;
                    batt_m_batt_lang__checker_Checker_declare_operation(arena, self, d);
                    if (self->has_err) {
                        return;
                    }
                }
            }
        }
    }
    {
        batt_slice_i64 _batt_it_9 = _batt_mut_slice_ptr_m_batt_lang__checker_EffectInfo(self->effects, eidx, __FILE__, __LINE__)->type_ids;
        for (size_t _batt_i_9 = 0; _batt_i_9 < _batt_it_9->len; _batt_i_9++) {
            int64_t tid = _batt_it_9->ptr[_batt_i_9];
            batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__);
            {
                batt_slice_m_batt_lang__checker_OpInfo _batt_it_10 = nt.ops;
                for (size_t _batt_i_10 = 0; _batt_i_10 < _batt_it_10->len; _batt_i_10++) {
                    batt_m_batt_lang__checker_OpInfo op = _batt_it_10->ptr[_batt_i_10];
                    if (op.has_decl) {
                        batt_m_batt_lang__checker_Checker_check_contracts_with_self(arena, self, op.decl.sig, op.sig, op.decl.contracts, false, batt_m_batt_lang__checker_fn_void_type(arena));
                        if (self->has_err) {
                            return;
                        }
                    }
                }
            }
        }
    }
    self->cur_eff_idx = batt_neg_i64(INT64_C(1));
}

static void batt_m_batt_lang__checker_Checker_check_platform(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_PlatformFile pf, batt_slice_m_batt_lang__loader_LoadedEffect effects) {
    {
        batt_slice_m_batt_lang__loader_LoadedEffect _batt_it_0 = effects;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__loader_LoadedEffect eff = _batt_it_0->ptr[_batt_i_0];
            batt_m_batt_lang__checker_Checker_check_effect(arena, self, eff);
            if (self->has_err) {
                return;
            }
        }
    }
    self->cur_eff_idx = batt_neg_i64(INT64_C(1));
    self->cur_mod_idx = batt_neg_i64(INT64_C(1));
    self->cur_allow_platform = true;
    {
        batt_slice_m_batt_lang__ast_EntryDecl _batt_it_1 = pf.entries;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__ast_EntryDecl d = _batt_it_1->ptr[_batt_i_1];
            {
                batt_opt_i64 _batt_m_2 = batt_m_batt_lang__checker_Checker_find_entry(arena, self, d.name);
                if (_batt_m_2.ok) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, d.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate entry '"), d.name, BATT_TEXT("'") }, 3));
                    return;
                }
            }
            batt_m_batt_lang__checker_ResolvedSig sig = batt_m_batt_lang__checker_Checker_resolve_signature(arena, self, d.sig);
            if (self->has_err) {
                return;
            }
            _batt_call_fn_batt_m_batt_lang__checker_Checker_add_entry(arena, self, (batt_m_batt_lang__checker_EntryInfo){ .decl = d, .sig = sig }, __FILE__, __LINE__);
        }
    }
    {
        int64_t _batt_e_3 = self->entry_cnt;
        for (int64_t e_i = INT64_C(0); e_i < _batt_e_3; e_i++) {
            batt_m_batt_lang__checker_EntryInfo ei = _batt_mut_slice_get_m_batt_lang__checker_EntryInfo(self->entries, e_i, __FILE__, __LINE__);
            batt_m_batt_lang__checker_Checker_check_contracts_with_self(arena, self, ei.decl.sig, ei.sig, ei.decl.contracts, false, batt_m_batt_lang__checker_fn_void_type(arena));
            if (self->has_err) {
                return;
            }
        }
    }
}

static void batt_m_batt_lang__checker_Checker_register_method_op(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, int64_t recv_tid, bool recv_mutate, batt_text name, batt_m_batt_lang__checker_ResolvedSig sig, int64_t fid) {
    if (batt_text_eq(name, BATT_TEXT("inspect"))) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, pos, BATT_TEXT("'inspect' is a reserved built-in method and cannot be overridden"));
        return;
    }
    batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, recv_tid, __FILE__, __LINE__);
    if (((nt.kind != batt_m_batt_lang__checker_TypeKind_Struct) && (nt.kind != batt_m_batt_lang__checker_TypeKind_IntEnum)) && (nt.kind != batt_m_batt_lang__checker_TypeKind_TaggedEnum)) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot define method on type '"), nt.name, BATT_TEXT("'") }, 3));
        return;
    }
    if (nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) {
        {
            batt_opt_i64 _batt_m_0 = batt_m_batt_lang__checker_fn_find_field(arena, nt, name);
            if (_batt_m_0.ok) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("method '"), name, BATT_TEXT("' conflicts with field of struct '"), nt.name, BATT_TEXT("'") }, 5));
                return;
            }
        }
    }
    {
        batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_fn_find_op(arena, nt, name);
        if (_batt_m_1.ok) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate method '"), name, BATT_TEXT("' on type '"), nt.name, BATT_TEXT("'") }, 5));
            return;
        }
    }
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, self, recv_tid, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = false,
        .needs_arena = true,
        .has_decl = false,
        .decl = batt_m_batt_lang__checker_fn_dummy_op_decl(arena),
        .func_id = fid,
        .owner_id = recv_tid,
        .mutate = recv_mutate,
        .name = name,
        .sig = sig,
    }, __FILE__, __LINE__);
}

static void batt_m_batt_lang__checker_Checker_check_module(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__loader_Module mod_ast) {
    batt_slice_i64 ei = _batt_as_ro_slice_i64(_batt_new_slice_empty_i64(arena));
    int64_t mi_idx = _batt_call_fn_batt_m_batt_lang__checker_Checker_add_module(arena, self, (batt_m_batt_lang__checker_ModuleInfo){
        .name = mod_ast.name,
        .mod_ast = mod_ast,
        .pub_type_ids = ei,
        .all_type_ids = ei,
        .pub_func_ids = ei,
        .all_func_ids = ei,
    }, __FILE__, __LINE__);
    self->cur_mod_idx = mi_idx;
    self->cur_allow_platform = !batt_text_is_empty(mod_ast.header.platform_name);
    batt_m_batt_lang__ast_HeaderFile hf = mod_ast.header;
    batt_m_batt_lang__checker_Checker_set_uses(arena, self, hf.uses);
    if (self->has_err) {
        return;
    }
    batt_m_batt_lang__checker_Checker_check_unmut_binds(arena, self, mod_ast);
    if (self->has_err) {
        return;
    }
    batt_m_util__list__T_i64_List cyc_ids = batt_m_util__list__T_i64_make(arena);
    {
        batt_slice_m_batt_lang__ast_RefinedTypeDecl _batt_it_0 = hf.types;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_RefinedTypeDecl ht = _batt_it_0->ptr[_batt_i_0];
            batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_declare_type(arena, self, ht.pos, ht.name, batt_m_batt_lang__checker_TypeKind_Refined, false, true);
            if (!_batt_m_1.ok) {
                return;
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_FnShapeDecl _batt_it_2 = hf.fn_shapes;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__ast_FnShapeDecl hfs = _batt_it_2->ptr[_batt_i_2];
            batt_opt_i64 _batt_m_3 = batt_m_batt_lang__checker_Checker_declare_type(arena, self, hfs.pos, hfs.name, batt_m_batt_lang__checker_TypeKind_FnShape, false, true);
            if (!_batt_m_3.ok) {
                return;
            }
        }
    }
    batt_mut_slice_i64 opaque_st_tids = _batt_new_slice_fill_i64(arena, batt_neg_i64(INT64_C(1)), (int64_t)hf.structs->len, __FILE__, __LINE__);
    batt_mut_slice_bool opaque_st_impl = _batt_new_slice_fill_bool(arena, false, (int64_t)hf.structs->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_StructDecl _batt_it_4 = hf.structs;
        for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
            int64_t hsi = (int64_t)_batt_i_4;
            batt_m_batt_lang__ast_StructDecl hs = _batt_it_4->ptr[_batt_i_4];
            batt_opt_i64 _batt_m_5 = batt_m_batt_lang__checker_Checker_declare_type(arena, self, hs.pos, hs.name, batt_m_batt_lang__checker_TypeKind_Struct, false, true);
            if (!_batt_m_5.ok) {
                return;
            }
            int64_t tid = _batt_m_5.value;
            _batt_call_fn_batt_m_batt_lang__checker_Checker_set_type_visibility(arena, self, tid, hs.is_opaque, hs.is_sealed, __FILE__, __LINE__);
            if (hs.is_opaque) {
                _batt_mut_slice_set_i64(opaque_st_tids, hsi, tid, __FILE__, __LINE__);
            }
            batt_m_util__list__T_i64_List_push(arena, &cyc_ids, tid);
        }
    }
    batt_mut_slice_i64 opaque_en_tids = _batt_new_slice_fill_i64(arena, batt_neg_i64(INT64_C(1)), (int64_t)hf.enums->len, __FILE__, __LINE__);
    batt_mut_slice_bool opaque_en_impl = _batt_new_slice_fill_bool(arena, false, (int64_t)hf.enums->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_EnumDecl _batt_it_6 = hf.enums;
        for (size_t _batt_i_6 = 0; _batt_i_6 < _batt_it_6->len; _batt_i_6++) {
            int64_t hei = (int64_t)_batt_i_6;
            batt_m_batt_lang__ast_EnumDecl he = _batt_it_6->ptr[_batt_i_6];
            if (he.is_opaque) {
                batt_opt_i64 _batt_m_7 = batt_m_batt_lang__checker_Checker_declare_type(arena, self, he.pos, he.name, batt_m_batt_lang__checker_TypeKind_IntEnum, false, true);
                if (!_batt_m_7.ok) {
                    return;
                }
                int64_t tid = _batt_m_7.value;
                _batt_call_fn_batt_m_batt_lang__checker_Checker_set_type_visibility(arena, self, tid, true, false, __FILE__, __LINE__);
                _batt_mut_slice_set_i64(opaque_en_tids, hei, tid, __FILE__, __LINE__);
                batt_m_util__list__T_i64_List_push(arena, &cyc_ids, tid);
            } else {
                batt_opt_i64 _batt_m_8 = batt_m_batt_lang__checker_Checker_register_enum_header(arena, self, he, false, true);
                if (!_batt_m_8.ok) {
                    return;
                }
                int64_t tid = _batt_m_8.value;
                _batt_call_fn_batt_m_batt_lang__checker_Checker_set_type_visibility(arena, self, tid, false, he.is_sealed, __FILE__, __LINE__);
                batt_m_util__list__T_i64_List_push(arena, &cyc_ids, tid);
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_SourceFile _batt_it_9 = mod_ast.files;
        for (size_t _batt_i_9 = 0; _batt_i_9 < _batt_it_9->len; _batt_i_9++) {
            batt_m_batt_lang__ast_SourceFile sf = _batt_it_9->ptr[_batt_i_9];
            {
                batt_slice_m_batt_lang__ast_RefinedTypeDecl _batt_it_10 = sf.types;
                for (size_t _batt_i_10 = 0; _batt_i_10 < _batt_it_10->len; _batt_i_10++) {
                    batt_m_batt_lang__ast_RefinedTypeDecl st = _batt_it_10->ptr[_batt_i_10];
                    batt_opt_i64 _batt_m_11 = batt_m_batt_lang__checker_Checker_declare_type(arena, self, st.pos, st.name, batt_m_batt_lang__checker_TypeKind_Refined, false, false);
                    if (!_batt_m_11.ok) {
                        return;
                    }
                }
            }
            {
                batt_slice_m_batt_lang__ast_FnShapeDecl _batt_it_12 = sf.fn_shapes;
                for (size_t _batt_i_12 = 0; _batt_i_12 < _batt_it_12->len; _batt_i_12++) {
                    batt_m_batt_lang__ast_FnShapeDecl sfs = _batt_it_12->ptr[_batt_i_12];
                    batt_opt_i64 _batt_m_13 = batt_m_batt_lang__checker_Checker_declare_type(arena, self, sfs.pos, sfs.name, batt_m_batt_lang__checker_TypeKind_FnShape, false, false);
                    if (!_batt_m_13.ok) {
                        return;
                    }
                }
            }
            {
                batt_slice_m_batt_lang__ast_StructDecl _batt_it_14 = sf.structs;
                for (size_t _batt_i_14 = 0; _batt_i_14 < _batt_it_14->len; _batt_i_14++) {
                    batt_m_batt_lang__ast_StructDecl ss = _batt_it_14->ptr[_batt_i_14];
                    int64_t matched_hs = batt_neg_i64(INT64_C(1));
                    {
                        batt_slice_m_batt_lang__ast_StructDecl _batt_it_15 = hf.structs;
                        for (size_t _batt_i_15 = 0; _batt_i_15 < _batt_it_15->len; _batt_i_15++) {
                            int64_t hsi = (int64_t)_batt_i_15;
                            batt_m_batt_lang__ast_StructDecl hs = _batt_it_15->ptr[_batt_i_15];
                            if (batt_text_eq(hs.name, ss.name)) {
                                matched_hs = hsi;
                                break;
                            }
                        }
                    }
                    if (ss.is_impl) {
                        if (matched_hs < INT64_C(0)) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, ss.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("private struct '"), ss.name, BATT_TEXT("' cannot be marked with 'impl' (not declared 'opaque' in header)") }, 3));
                            return;
                        }
                        if (!_batt_slice_ptr_m_batt_lang__ast_StructDecl(hf.structs, matched_hs, __FILE__, __LINE__)->is_opaque) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, ss.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("struct '"), ss.name, BATT_TEXT("' is already defined in header and cannot be marked with 'impl'") }, 3));
                            return;
                        }
                        if (_batt_mut_slice_get_bool(opaque_st_impl, matched_hs, __FILE__, __LINE__)) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, ss.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate implementation of opaque struct '"), ss.name, BATT_TEXT("'") }, 3));
                            return;
                        }
                        _batt_mut_slice_set_bool(opaque_st_impl, matched_hs, true, __FILE__, __LINE__);
                    } else {
                        if ((matched_hs >= INT64_C(0)) && _batt_slice_ptr_m_batt_lang__ast_StructDecl(hf.structs, matched_hs, __FILE__, __LINE__)->is_opaque) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, ss.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("opaque struct '"), ss.name, BATT_TEXT("' declared in header must be marked with 'impl'") }, 3));
                            return;
                        }
                        batt_opt_i64 _batt_m_16 = batt_m_batt_lang__checker_Checker_declare_type(arena, self, ss.pos, ss.name, batt_m_batt_lang__checker_TypeKind_Struct, false, false);
                        if (!_batt_m_16.ok) {
                            return;
                        }
                        int64_t tid = _batt_m_16.value;
                        batt_m_util__list__T_i64_List_push(arena, &cyc_ids, tid);
                    }
                }
            }
            {
                batt_slice_m_batt_lang__ast_EnumDecl _batt_it_17 = sf.enums;
                for (size_t _batt_i_17 = 0; _batt_i_17 < _batt_it_17->len; _batt_i_17++) {
                    batt_m_batt_lang__ast_EnumDecl se = _batt_it_17->ptr[_batt_i_17];
                    int64_t matched_he = batt_neg_i64(INT64_C(1));
                    {
                        batt_slice_m_batt_lang__ast_EnumDecl _batt_it_18 = hf.enums;
                        for (size_t _batt_i_18 = 0; _batt_i_18 < _batt_it_18->len; _batt_i_18++) {
                            int64_t hei = (int64_t)_batt_i_18;
                            batt_m_batt_lang__ast_EnumDecl he = _batt_it_18->ptr[_batt_i_18];
                            if (batt_text_eq(he.name, se.name)) {
                                matched_he = hei;
                                break;
                            }
                        }
                    }
                    if (se.is_impl) {
                        if (matched_he < INT64_C(0)) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, se.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("private enum '"), se.name, BATT_TEXT("' cannot be marked with 'impl' (not declared 'opaque' in header)") }, 3));
                            return;
                        }
                        if (!_batt_slice_ptr_m_batt_lang__ast_EnumDecl(hf.enums, matched_he, __FILE__, __LINE__)->is_opaque) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, se.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("enum '"), se.name, BATT_TEXT("' is already defined in header and cannot be marked with 'impl'") }, 3));
                            return;
                        }
                        if (_batt_mut_slice_get_bool(opaque_en_impl, matched_he, __FILE__, __LINE__)) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, se.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate implementation of opaque enum '"), se.name, BATT_TEXT("'") }, 3));
                            return;
                        }
                        _batt_mut_slice_set_bool(opaque_en_impl, matched_he, true, __FILE__, __LINE__);
                        batt_m_batt_lang__checker_TypeKind ek = batt_m_batt_lang__checker_Checker_classify_enum_kind(arena, self, se);
                        if (self->has_err) {
                            return;
                        }
                        _batt_call_fn_batt_m_batt_lang__checker_Checker_set_type_kind(arena, self, _batt_mut_slice_get_i64(opaque_en_tids, matched_he, __FILE__, __LINE__), ek, __FILE__, __LINE__);
                    } else {
                        if ((matched_he >= INT64_C(0)) && _batt_slice_ptr_m_batt_lang__ast_EnumDecl(hf.enums, matched_he, __FILE__, __LINE__)->is_opaque) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, se.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("opaque enum '"), se.name, BATT_TEXT("' declared in header must be marked with 'impl'") }, 3));
                            return;
                        }
                        batt_opt_i64 _batt_m_19 = batt_m_batt_lang__checker_Checker_register_enum_header(arena, self, se, false, false);
                        if (!_batt_m_19.ok) {
                            return;
                        }
                        int64_t tid = _batt_m_19.value;
                        batt_m_util__list__T_i64_List_push(arena, &cyc_ids, tid);
                    }
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_StructDecl _batt_it_20 = hf.structs;
        for (size_t _batt_i_20 = 0; _batt_i_20 < _batt_it_20->len; _batt_i_20++) {
            int64_t hsi = (int64_t)_batt_i_20;
            batt_m_batt_lang__ast_StructDecl hs = _batt_it_20->ptr[_batt_i_20];
            if (hs.is_opaque && !_batt_mut_slice_get_bool(opaque_st_impl, hsi, __FILE__, __LINE__)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, hs.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("missing implementation for opaque struct '"), hs.name, BATT_TEXT("' in module '"), mod_ast.name, BATT_TEXT("'") }, 5));
                return;
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_EnumDecl _batt_it_21 = hf.enums;
        for (size_t _batt_i_21 = 0; _batt_i_21 < _batt_it_21->len; _batt_i_21++) {
            int64_t hei = (int64_t)_batt_i_21;
            batt_m_batt_lang__ast_EnumDecl he = _batt_it_21->ptr[_batt_i_21];
            if (he.is_opaque && !_batt_mut_slice_get_bool(opaque_en_impl, hei, __FILE__, __LINE__)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, he.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("missing implementation for opaque enum '"), he.name, BATT_TEXT("' in module '"), mod_ast.name, BATT_TEXT("'") }, 5));
                return;
            }
        }
    }
    batt_m_batt_lang__checker_Checker_set_uses(arena, self, hf.uses);
    self->cur_allow_platform = !batt_text_is_empty(hf.platform_name);
    self->cur_in_header = true;
    batt_m_batt_lang__checker_Checker_resolve_refined_bases(arena, self, hf.types);
    if (self->has_err) {
        self->cur_in_header = false;
        return;
    }
    batt_m_batt_lang__checker_Checker_resolve_fn_shapes(arena, self, hf.fn_shapes, true);
    if (self->has_err) {
        self->cur_in_header = false;
        return;
    }
    batt_m_batt_lang__checker_Checker_resolve_struct_fields(arena, self, hf.structs);
    if (self->has_err) {
        self->cur_in_header = false;
        return;
    }
    batt_m_batt_lang__checker_Checker_resolve_enum_bodies(arena, self, hf.enums);
    self->cur_in_header = false;
    if (self->has_err) {
        return;
    }
    {
        batt_slice_m_batt_lang__ast_SourceFile _batt_it_22 = mod_ast.files;
        for (size_t _batt_i_22 = 0; _batt_i_22 < _batt_it_22->len; _batt_i_22++) {
            batt_m_batt_lang__ast_SourceFile sf = _batt_it_22->ptr[_batt_i_22];
            batt_m_batt_lang__checker_Checker_set_uses(arena, self, sf.uses);
            if (self->has_err) {
                return;
            }
            self->cur_allow_platform = !batt_text_is_empty(sf.platform_name);
            batt_m_batt_lang__checker_Checker_resolve_refined_bases(arena, self, sf.types);
            if (self->has_err) {
                return;
            }
            batt_m_batt_lang__checker_Checker_resolve_fn_shapes(arena, self, sf.fn_shapes, true);
            if (self->has_err) {
                return;
            }
            batt_m_batt_lang__checker_Checker_resolve_struct_fields(arena, self, sf.structs);
            if (self->has_err) {
                return;
            }
            batt_m_batt_lang__checker_Checker_resolve_enum_bodies(arena, self, sf.enums);
            if (self->has_err) {
                return;
            }
        }
    }
    batt_m_batt_lang__checker_Checker_check_value_cycles(arena, self, batt_m_util__list__T_i64_List_slice(arena, &cyc_ids));
    if (self->has_err) {
        return;
    }
    batt_m_batt_lang__checker_Checker_set_uses(arena, self, hf.uses);
    if (self->has_err) {
        return;
    }
    self->cur_in_header = true;
    batt_m_batt_lang__checker_Checker_resolve_fn_shapes(arena, self, hf.fn_shapes, false);
    self->cur_in_header = false;
    if (self->has_err) {
        return;
    }
    {
        batt_slice_m_batt_lang__ast_SourceFile _batt_it_23 = mod_ast.files;
        for (size_t _batt_i_23 = 0; _batt_i_23 < _batt_it_23->len; _batt_i_23++) {
            batt_m_batt_lang__ast_SourceFile sf = _batt_it_23->ptr[_batt_i_23];
            batt_m_batt_lang__checker_Checker_set_uses(arena, self, sf.uses);
            if (self->has_err) {
                return;
            }
            self->cur_allow_platform = !batt_text_is_empty(sf.platform_name);
            batt_m_batt_lang__checker_Checker_resolve_fn_shapes(arena, self, sf.fn_shapes, false);
            if (self->has_err) {
                return;
            }
        }
    }
    batt_m_batt_lang__checker_Checker_check_fnshape_cycles(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, mi_idx, __FILE__, __LINE__)->all_type_ids);
    if (self->has_err) {
        return;
    }
    batt_m_batt_lang__checker_Checker_set_uses(arena, self, hf.uses);
    self->cur_allow_platform = !batt_text_is_empty(hf.platform_name);
    batt_m_batt_lang__checker_Checker_check_refined_predicates(arena, self, hf.types);
    if (self->has_err) {
        return;
    }
    {
        batt_slice_m_batt_lang__ast_SourceFile _batt_it_24 = mod_ast.files;
        for (size_t _batt_i_24 = 0; _batt_i_24 < _batt_it_24->len; _batt_i_24++) {
            batt_m_batt_lang__ast_SourceFile sf = _batt_it_24->ptr[_batt_i_24];
            batt_m_batt_lang__checker_Checker_set_uses(arena, self, sf.uses);
            self->cur_allow_platform = !batt_text_is_empty(sf.platform_name);
            batt_m_batt_lang__checker_Checker_check_refined_predicates(arena, self, sf.types);
            if (self->has_err) {
                return;
            }
        }
    }
    batt_m_batt_lang__checker_Checker_set_uses(arena, self, hf.uses);
    self->cur_allow_platform = !batt_text_is_empty(hf.platform_name);
    self->cur_in_header = true;
    {
        batt_slice_m_batt_lang__ast_FuncSigDecl _batt_it_25 = hf.func_sigs;
        for (size_t _batt_i_25 = 0; _batt_i_25 < _batt_it_25->len; _batt_i_25++) {
            batt_m_batt_lang__ast_FuncSigDecl fsd = _batt_it_25->ptr[_batt_i_25];
            batt_m_batt_lang__checker_ResolvedSig sig = batt_m_batt_lang__checker_Checker_resolve_signature(arena, self, fsd.sig);
            if (self->has_err) {
                self->cur_in_header = false;
                return;
            }
            int64_t recv_tid = batt_neg_i64(INT64_C(1));
            batt_text cname = BATT_TEXT("");
            if (!batt_text_is_empty(fsd.recv_type)) {
                batt_opt_i64 _batt_m_26 = batt_m_batt_lang__checker_Checker_find_type_in_list(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, mi_idx, __FILE__, __LINE__)->pub_type_ids, fsd.recv_type);
                if (!_batt_m_26.ok) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, fsd.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("method receiver type '"), fsd.recv_type, BATT_TEXT("' must be a public type of module '"), mod_ast.name, BATT_TEXT("'") }, 5));
                    return;
                }
                int64_t rtid = _batt_m_26.value;
                recv_tid = rtid;
                cname = batt_text_join(arena, (const batt_text[]){ _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, recv_tid, __FILE__, __LINE__)->cname, BATT_TEXT("_"), fsd.name }, 3);
            } else {
                {
                    batt_opt_i64 _batt_m_27 = batt_m_batt_lang__checker_Checker_find_func_in_list(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, mi_idx, __FILE__, __LINE__)->pub_func_ids, fsd.name);
                    if (_batt_m_27.ok) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, fsd.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate function '"), fsd.name, BATT_TEXT("' in header of module '"), mod_ast.name, BATT_TEXT("'") }, 5));
                        return;
                    }
                }
                cname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_m_"), mod_ast.name, BATT_TEXT("_"), fsd.name }, 4);
            }
            batt_text fsd_blocked = batt_m_batt_lang__checker_Checker_when_blocked(arena, self, fsd.when_unmut);
            if (self->has_err) {
                return;
            }
            batt_m_batt_lang__checker_Checker_check_when_hash(arena, self, fsd.sig, sig, fsd.when_unmut);
            if (self->has_err) {
                return;
            }
            batt_m_batt_lang__checker_FuncInfo dummy_f = batt_m_batt_lang__checker_fn_dummy_func_info(arena);
            int64_t fid = _batt_call_fn_batt_m_batt_lang__checker_Checker_add_func(arena, self, (batt_m_batt_lang__checker_FuncInfo){
                .id = batt_neg_i64(INT64_C(1)),
                .module_name = mod_ast.name,
                .recv_type_id = recv_tid,
                .recv_mutate = fsd.recv_mutate,
                .name = fsd.name,
                .cname = cname,
                .decl = dummy_f.decl,
                .has_header_decl = true,
                .header_decl = fsd,
                .sig = sig,
                .is_entry = false,
                .is_public = true,
                .entry_idx = batt_neg_i64(INT64_C(1)),
                .blocked_by = fsd_blocked,
            }, __FILE__, __LINE__);
            if (recv_tid >= INT64_C(0)) {
                _batt_call_fn_batt_m_batt_lang__checker_Checker_register_method_op(arena, self, fsd.pos, recv_tid, fsd.recv_mutate, fsd.name, sig, fid, __FILE__, __LINE__);
                if (self->has_err) {
                    return;
                }
                batt_m_batt_lang__checker_Type mself = (batt_m_batt_lang__checker_Type){
                    .is_ptr = true,
                    .is_slice = false,
                    .is_mut = fsd.recv_mutate,
                    .type_id = recv_tid,
                };
                batt_m_batt_lang__checker_Checker_check_contracts_with_self(arena, self, fsd.sig, sig, fsd.contracts, true, mself);
            } else {
                batt_m_batt_lang__checker_Checker_check_contracts_with_self(arena, self, fsd.sig, sig, fsd.contracts, false, batt_m_batt_lang__checker_fn_void_type(arena));
            }
            if (self->has_err) {
                return;
            }
            batt_m_batt_lang__checker_ModuleInfo cur_m = _batt_mut_slice_get_m_batt_lang__checker_ModuleInfo(self->modules, mi_idx, __FILE__, __LINE__);
            _batt_mut_slice_set_m_batt_lang__checker_ModuleInfo(self->modules, mi_idx, (batt_m_batt_lang__checker_ModuleInfo){
                .name = cur_m.name,
                .mod_ast = cur_m.mod_ast,
                .pub_type_ids = cur_m.pub_type_ids,
                .all_type_ids = cur_m.all_type_ids,
                .pub_func_ids = batt_m_batt_lang__checker_fn_append_i64(arena, cur_m.pub_func_ids, fid),
                .all_func_ids = batt_m_batt_lang__checker_fn_append_i64(arena, cur_m.all_func_ids, fid),
            }, __FILE__, __LINE__);
        }
    }
    self->cur_in_header = false;
    batt_mut_slice_bool pub_implemented = _batt_new_slice_fill_bool(arena, false, (int64_t)hf.func_sigs->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_SourceFile _batt_it_28 = mod_ast.files;
        for (size_t _batt_i_28 = 0; _batt_i_28 < _batt_it_28->len; _batt_i_28++) {
            batt_m_batt_lang__ast_SourceFile sf = _batt_it_28->ptr[_batt_i_28];
            batt_m_batt_lang__checker_Checker_set_uses(arena, self, sf.uses);
            self->cur_allow_platform = !batt_text_is_empty(sf.platform_name);
            {
                batt_slice_m_batt_lang__ast_FuncDecl _batt_it_29 = sf.funcs;
                for (size_t _batt_i_29 = 0; _batt_i_29 < _batt_it_29->len; _batt_i_29++) {
                    batt_m_batt_lang__ast_FuncDecl fd = _batt_it_29->ptr[_batt_i_29];
                    batt_m_batt_lang__checker_ResolvedSig sig = batt_m_batt_lang__checker_Checker_resolve_signature(arena, self, fd.sig);
                    if (self->has_err) {
                        return;
                    }
                    int64_t matched_pub = batt_neg_i64(INT64_C(1));
                    batt_slice_i64 cur_pub_ids = _batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, mi_idx, __FILE__, __LINE__)->pub_func_ids;
                    {
                        batt_slice_i64 _batt_it_30 = cur_pub_ids;
                        for (size_t _batt_i_30 = 0; _batt_i_30 < _batt_it_30->len; _batt_i_30++) {
                            int64_t pub_idx = (int64_t)_batt_i_30;
                            int64_t pfid = _batt_it_30->ptr[_batt_i_30];
                            batt_m_batt_lang__checker_FuncInfo pfi = _batt_mut_slice_get_m_batt_lang__checker_FuncInfo(self->funcs, pfid, __FILE__, __LINE__);
                            if (!batt_text_is_empty(fd.recv_type)) {
                                if (((pfi.recv_type_id >= INT64_C(0)) && batt_text_eq(*(&_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, pfi.recv_type_id, __FILE__, __LINE__)->name), fd.recv_type)) && batt_text_eq(pfi.name, fd.name)) {
                                    matched_pub = pub_idx;
                                    break;
                                }
                            } else {
                                if ((pfi.recv_type_id < INT64_C(0)) && batt_text_eq(pfi.name, fd.name)) {
                                    matched_pub = pub_idx;
                                    break;
                                }
                            }
                        }
                    }
                    if (matched_pub >= INT64_C(0)) {
                        int64_t pfid = _batt_slice_get_i64(cur_pub_ids, matched_pub, __FILE__, __LINE__);
                        batt_m_batt_lang__checker_FuncInfo pfi = _batt_mut_slice_get_m_batt_lang__checker_FuncInfo(self->funcs, pfid, __FILE__, __LINE__);
                        if (!fd.is_impl) {
                            if (!batt_text_is_empty(fd.recv_type)) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, fd.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("public method '"), fd.recv_type, BATT_TEXT("."), fd.name, BATT_TEXT("' declared in header must be marked with 'impl'") }, 5));
                            } else {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, fd.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("public function '"), fd.name, BATT_TEXT("' declared in header must be marked with 'impl'") }, 3));
                            }
                            return;
                        }
                        if (_batt_mut_slice_get_bool(pub_implemented, matched_pub, __FILE__, __LINE__)) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, fd.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate implementation of '"), fd.name, BATT_TEXT("'") }, 3));
                            return;
                        }
                        if ((fd.recv_mutate != pfi.recv_mutate) || !batt_m_batt_lang__checker_fn_sig_equal(arena, sig, pfi.sig)) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, fd.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("implementation of '"), fd.name, BATT_TEXT("' does not match header signature") }, 3));
                            return;
                        }
                        if (!(fd.when_unmut->len == 0) && !batt_m_batt_lang__checker_fn_when_names_equal(arena, fd.when_unmut, pfi.header_decl.when_unmut)) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, _batt_slice_ptr_m_batt_lang__ast_WhenUnmut(fd.when_unmut, INT64_C(0), __FILE__, __LINE__)->pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'when unmut' of '"), fd.name, BATT_TEXT("' does not match the header declaration") }, 3));
                            return;
                        }
                        _batt_mut_slice_set_bool(pub_implemented, matched_pub, true, __FILE__, __LINE__);
                        _batt_mut_slice_set_m_batt_lang__checker_FuncInfo(self->funcs, pfid, (batt_m_batt_lang__checker_FuncInfo){
                            .id = pfi.id,
                            .module_name = pfi.module_name,
                            .recv_type_id = pfi.recv_type_id,
                            .recv_mutate = pfi.recv_mutate,
                            .name = pfi.name,
                            .cname = pfi.cname,
                            .decl = fd,
                            .has_header_decl = pfi.has_header_decl,
                            .header_decl = pfi.header_decl,
                            .sig = sig,
                            .is_entry = false,
                            .is_public = true,
                            .entry_idx = batt_neg_i64(INT64_C(1)),
                            .blocked_by = pfi.blocked_by,
                        }, __FILE__, __LINE__);
                        if (pfi.recv_type_id >= INT64_C(0)) {
                            batt_m_batt_lang__checker_Type mself = (batt_m_batt_lang__checker_Type){
                                .is_ptr = true,
                                .is_slice = false,
                                .is_mut = fd.recv_mutate,
                                .type_id = pfi.recv_type_id,
                            };
                            batt_m_batt_lang__checker_Checker_check_contracts_with_self(arena, self, fd.sig, sig, fd.contracts, true, mself);
                        } else {
                            batt_m_batt_lang__checker_Checker_check_contracts_with_self(arena, self, fd.sig, sig, fd.contracts, false, batt_m_batt_lang__checker_fn_void_type(arena));
                        }
                        if (self->has_err) {
                            return;
                        }
                    } else {
                        if (fd.is_impl) {
                            if (!batt_text_is_empty(fd.recv_type)) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, fd.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("private method '"), fd.recv_type, BATT_TEXT("."), fd.name, BATT_TEXT("' cannot be marked with 'impl' (not declared in header)") }, 5));
                            } else {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, fd.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("private function '"), fd.name, BATT_TEXT("' cannot be marked with 'impl' (not declared in header)") }, 3));
                            }
                            return;
                        }
                        int64_t recv_tid = batt_neg_i64(INT64_C(1));
                        batt_text cname = BATT_TEXT("");
                        if (!batt_text_is_empty(fd.recv_type)) {
                            batt_opt_i64 _batt_m_31 = batt_m_batt_lang__checker_Checker_find_type_in_list(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, mi_idx, __FILE__, __LINE__)->all_type_ids, fd.recv_type);
                            if (!_batt_m_31.ok) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, fd.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("method receiver type '"), fd.recv_type, BATT_TEXT("' not defined in module '"), mod_ast.name, BATT_TEXT("'") }, 5));
                                return;
                            }
                            int64_t rtid = _batt_m_31.value;
                            recv_tid = rtid;
                            cname = batt_text_join(arena, (const batt_text[]){ _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, recv_tid, __FILE__, __LINE__)->cname, BATT_TEXT("_"), fd.name }, 3);
                        } else {
                            {
                                batt_opt_i64 _batt_m_32 = batt_m_batt_lang__checker_Checker_find_func_in_list(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, mi_idx, __FILE__, __LINE__)->all_func_ids, fd.name);
                                if (_batt_m_32.ok) {
                                    batt_m_batt_lang__checker_Checker_fail(arena, self, fd.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate function '"), fd.name, BATT_TEXT("' in module '"), mod_ast.name, BATT_TEXT("'") }, 5));
                                    return;
                                }
                            }
                            cname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_m_"), mod_ast.name, BATT_TEXT("_fn_"), fd.name }, 4);
                        }
                        batt_text fd_blocked = batt_m_batt_lang__checker_Checker_when_blocked(arena, self, fd.when_unmut);
                        if (self->has_err) {
                            return;
                        }
                        batt_m_batt_lang__checker_Checker_check_when_hash(arena, self, fd.sig, sig, fd.when_unmut);
                        if (self->has_err) {
                            return;
                        }
                        batt_m_batt_lang__checker_FuncInfo dummy_f = batt_m_batt_lang__checker_fn_dummy_func_info(arena);
                        int64_t fid = _batt_call_fn_batt_m_batt_lang__checker_Checker_add_func(arena, self, (batt_m_batt_lang__checker_FuncInfo){
                            .id = batt_neg_i64(INT64_C(1)),
                            .module_name = mod_ast.name,
                            .recv_type_id = recv_tid,
                            .recv_mutate = fd.recv_mutate,
                            .name = fd.name,
                            .cname = cname,
                            .decl = fd,
                            .has_header_decl = false,
                            .header_decl = dummy_f.header_decl,
                            .sig = sig,
                            .is_entry = false,
                            .is_public = false,
                            .entry_idx = batt_neg_i64(INT64_C(1)),
                            .blocked_by = fd_blocked,
                        }, __FILE__, __LINE__);
                        if (recv_tid >= INT64_C(0)) {
                            _batt_call_fn_batt_m_batt_lang__checker_Checker_register_method_op(arena, self, fd.pos, recv_tid, fd.recv_mutate, fd.name, sig, fid, __FILE__, __LINE__);
                            if (self->has_err) {
                                return;
                            }
                            batt_m_batt_lang__checker_Type mself = (batt_m_batt_lang__checker_Type){
                                .is_ptr = true,
                                .is_slice = false,
                                .is_mut = fd.recv_mutate,
                                .type_id = recv_tid,
                            };
                            batt_m_batt_lang__checker_Checker_check_contracts_with_self(arena, self, fd.sig, sig, fd.contracts, true, mself);
                        } else {
                            batt_m_batt_lang__checker_Checker_check_contracts_with_self(arena, self, fd.sig, sig, fd.contracts, false, batt_m_batt_lang__checker_fn_void_type(arena));
                        }
                        if (self->has_err) {
                            return;
                        }
                        batt_m_batt_lang__checker_ModuleInfo cur_m = _batt_mut_slice_get_m_batt_lang__checker_ModuleInfo(self->modules, mi_idx, __FILE__, __LINE__);
                        _batt_mut_slice_set_m_batt_lang__checker_ModuleInfo(self->modules, mi_idx, (batt_m_batt_lang__checker_ModuleInfo){
                            .name = cur_m.name,
                            .mod_ast = cur_m.mod_ast,
                            .pub_type_ids = cur_m.pub_type_ids,
                            .all_type_ids = cur_m.all_type_ids,
                            .pub_func_ids = cur_m.pub_func_ids,
                            .all_func_ids = batt_m_batt_lang__checker_fn_append_i64(arena, cur_m.all_func_ids, fid),
                        }, __FILE__, __LINE__);
                    }
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_FuncSigDecl _batt_it_33 = hf.func_sigs;
        for (size_t _batt_i_33 = 0; _batt_i_33 < _batt_it_33->len; _batt_i_33++) {
            int64_t pi = (int64_t)_batt_i_33;
            batt_m_batt_lang__ast_FuncSigDecl fsd = _batt_it_33->ptr[_batt_i_33];
            if (!_batt_mut_slice_get_bool(pub_implemented, pi, __FILE__, __LINE__)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, fsd.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("missing implementation for public function '"), fsd.name, BATT_TEXT("' in module '"), mod_ast.name, BATT_TEXT("'") }, 5));
                return;
            }
        }
    }
    batt_slice_m_batt_lang__ast_ContractClause empty_contracts = _batt_as_ro_slice_m_batt_lang__ast_ContractClause(_batt_new_slice_empty_m_batt_lang__ast_ContractClause(arena));
    {
        batt_slice_m_batt_lang__ast_SourceFile _batt_it_34 = mod_ast.files;
        for (size_t _batt_i_34 = 0; _batt_i_34 < _batt_it_34->len; _batt_i_34++) {
            batt_m_batt_lang__ast_SourceFile sf = _batt_it_34->ptr[_batt_i_34];
            if (mod_ast.check_only) {
                break;
            }
            {
                batt_slice_m_batt_lang__ast_TestDecl _batt_it_35 = sf.tests;
                for (size_t _batt_i_35 = 0; _batt_i_35 < _batt_it_35->len; _batt_i_35++) {
                    batt_m_batt_lang__ast_TestDecl td = _batt_it_35->ptr[_batt_i_35];
                    int64_t tid_seq = self->test_cnt;
                    batt_text t_cname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_test_"), batt_i64_to_text(arena, tid_seq) }, 2);
                    batt_text t_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("__test_"), batt_i64_to_text(arena, tid_seq) }, 2);
                    batt_m_batt_lang__checker_FuncInfo dummy_f = batt_m_batt_lang__checker_fn_dummy_func_info(arena);
                    batt_m_batt_lang__ast_FuncDecl t_decl = (batt_m_batt_lang__ast_FuncDecl){
                        .pos = td.pos,
                        .is_impl = false,
                        .recv_type = BATT_TEXT(""),
                        .recv_mutate = false,
                        .name = t_name,
                        .sig = batt_m_batt_lang__checker_fn_dummy_ast_sig(arena),
                        .contracts = empty_contracts,
                        .when_unmut = _batt_as_ro_slice_m_batt_lang__ast_WhenUnmut(_batt_new_slice_empty_m_batt_lang__ast_WhenUnmut(arena)),
                        .body = td.body,
                    };
                    int64_t fid = _batt_call_fn_batt_m_batt_lang__checker_Checker_add_func(arena, self, (batt_m_batt_lang__checker_FuncInfo){
                        .id = batt_neg_i64(INT64_C(1)),
                        .module_name = mod_ast.name,
                        .recv_type_id = batt_neg_i64(INT64_C(1)),
                        .recv_mutate = false,
                        .name = t_name,
                        .cname = t_cname,
                        .decl = t_decl,
                        .has_header_decl = false,
                        .header_decl = dummy_f.header_decl,
                        .sig = batt_m_batt_lang__checker_fn_dummy_sig(arena),
                        .is_entry = false,
                        .is_public = true,
                        .entry_idx = batt_neg_i64(INT64_C(1)),
                        .blocked_by = BATT_TEXT(""),
                    }, __FILE__, __LINE__);
                    batt_m_batt_lang__checker_Checker_add_test(arena, self, (batt_m_batt_lang__checker_TestInfo){
                        .id = batt_neg_i64(INT64_C(1)),
                        .func_id = fid,
                        .module_idx = mi_idx,
                        .kind = td.kind,
                        .name = td.name,
                        .expect_msg = td.expect_msg,
                        .file = td.pos.file,
                        .line = td.pos.line,
                        .cname = t_cname,
                    });
                    batt_m_batt_lang__checker_ModuleInfo cur_m = _batt_mut_slice_get_m_batt_lang__checker_ModuleInfo(self->modules, mi_idx, __FILE__, __LINE__);
                    _batt_mut_slice_set_m_batt_lang__checker_ModuleInfo(self->modules, mi_idx, (batt_m_batt_lang__checker_ModuleInfo){
                        .name = cur_m.name,
                        .mod_ast = cur_m.mod_ast,
                        .pub_type_ids = cur_m.pub_type_ids,
                        .all_type_ids = cur_m.all_type_ids,
                        .pub_func_ids = batt_m_batt_lang__checker_fn_append_i64(arena, cur_m.pub_func_ids, fid),
                        .all_func_ids = batt_m_batt_lang__checker_fn_append_i64(arena, cur_m.all_func_ids, fid),
                    }, __FILE__, __LINE__);
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_SourceFile _batt_it_36 = mod_ast.files;
        for (size_t _batt_i_36 = 0; _batt_i_36 < _batt_it_36->len; _batt_i_36++) {
            batt_m_batt_lang__ast_SourceFile sf = _batt_it_36->ptr[_batt_i_36];
            batt_m_batt_lang__checker_Checker_set_uses(arena, self, sf.uses);
            self->cur_allow_platform = !batt_text_is_empty(sf.platform_name);
            self->cur_in_test_file = batt_text_ends_with(sf.filename, BATT_TEXT(".test.bt"));
            batt_slice_i64 all_ids = _batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, mi_idx, __FILE__, __LINE__)->all_func_ids;
            {
                batt_slice_m_batt_lang__ast_FuncDecl _batt_it_37 = sf.funcs;
                for (size_t _batt_i_37 = 0; _batt_i_37 < _batt_it_37->len; _batt_i_37++) {
                    batt_m_batt_lang__ast_FuncDecl fd = _batt_it_37->ptr[_batt_i_37];
                    {
                        batt_slice_i64 _batt_it_38 = all_ids;
                        for (size_t _batt_i_38 = 0; _batt_i_38 < _batt_it_38->len; _batt_i_38++) {
                            int64_t fid = _batt_it_38->ptr[_batt_i_38];
                            batt_m_batt_lang__checker_FuncInfo f = _batt_mut_slice_get_m_batt_lang__checker_FuncInfo(self->funcs, fid, __FILE__, __LINE__);
                            bool pos_match = (((f.decl.pos.line == fd.pos.line) && (f.decl.pos.col == fd.pos.col)) && batt_text_eq(f.decl.pos.file, fd.pos.file));
                            if (pos_match && batt_text_eq(f.name, fd.name)) {
                                if (!batt_text_is_empty(f.blocked_by)) {
                                    break;
                                }
                                _batt_call_fn_batt_m_batt_lang__checker_Checker_check_func_body(arena, self, fid, __FILE__, __LINE__);
                                if (self->has_err) {
                                    return;
                                }
                                break;
                            }
                        }
                    }
                }
            }
            {
                batt_slice_m_batt_lang__ast_TestDecl _batt_it_39 = sf.tests;
                for (size_t _batt_i_39 = 0; _batt_i_39 < _batt_it_39->len; _batt_i_39++) {
                    batt_m_batt_lang__ast_TestDecl td = _batt_it_39->ptr[_batt_i_39];
                    {
                        int64_t _batt_e_40 = self->test_cnt;
                        for (int64_t ti_i = INT64_C(0); ti_i < _batt_e_40; ti_i++) {
                            batt_m_batt_lang__checker_TestInfo ti = _batt_mut_slice_get_m_batt_lang__checker_TestInfo(self->tests, ti_i, __FILE__, __LINE__);
                            if ((((ti.module_idx == mi_idx) && (ti.line == td.pos.line)) && batt_text_eq(ti.file, td.pos.file)) && batt_text_eq(ti.name, td.name)) {
                                _batt_call_fn_batt_m_batt_lang__checker_Checker_check_func_body(arena, self, ti.func_id, __FILE__, __LINE__);
                                if (self->has_err) {
                                    return;
                                }
                                break;
                            }
                        }
                    }
                }
            }
            self->cur_in_test_file = false;
        }
    }
}

static void batt_m_batt_lang__checker_Checker_check_source(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_SourceFile sf) {
    self->cur_mod_idx = batt_neg_i64(INT64_C(1));
    self->cur_allow_platform = true;
    batt_m_batt_lang__checker_Checker_set_uses(arena, self, sf.uses);
    if (self->has_err) {
        return;
    }
    batt_m_util__list__T_i64_List cyc_ids = batt_m_util__list__T_i64_make(arena);
    {
        batt_slice_m_batt_lang__ast_RefinedTypeDecl _batt_it_0 = sf.types;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_RefinedTypeDecl st = _batt_it_0->ptr[_batt_i_0];
            batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_declare_type(arena, self, st.pos, st.name, batt_m_batt_lang__checker_TypeKind_Refined, false, false);
            if (!_batt_m_1.ok) {
                return;
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_FnShapeDecl _batt_it_2 = sf.fn_shapes;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__ast_FnShapeDecl sfs = _batt_it_2->ptr[_batt_i_2];
            batt_opt_i64 _batt_m_3 = batt_m_batt_lang__checker_Checker_declare_type(arena, self, sfs.pos, sfs.name, batt_m_batt_lang__checker_TypeKind_FnShape, false, false);
            if (!_batt_m_3.ok) {
                return;
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_StructDecl _batt_it_4 = sf.structs;
        for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
            batt_m_batt_lang__ast_StructDecl ss = _batt_it_4->ptr[_batt_i_4];
            if (ss.is_impl) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, ss.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("private struct '"), ss.name, BATT_TEXT("' cannot be marked with 'impl'") }, 3));
                return;
            }
            batt_opt_i64 _batt_m_5 = batt_m_batt_lang__checker_Checker_declare_type(arena, self, ss.pos, ss.name, batt_m_batt_lang__checker_TypeKind_Struct, false, false);
            if (!_batt_m_5.ok) {
                return;
            }
            int64_t tid = _batt_m_5.value;
            batt_m_util__list__T_i64_List_push(arena, &cyc_ids, tid);
        }
    }
    {
        batt_slice_m_batt_lang__ast_EnumDecl _batt_it_6 = sf.enums;
        for (size_t _batt_i_6 = 0; _batt_i_6 < _batt_it_6->len; _batt_i_6++) {
            batt_m_batt_lang__ast_EnumDecl se = _batt_it_6->ptr[_batt_i_6];
            if (se.is_impl) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, se.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("private enum '"), se.name, BATT_TEXT("' cannot be marked with 'impl'") }, 3));
                return;
            }
            batt_opt_i64 _batt_m_7 = batt_m_batt_lang__checker_Checker_register_enum_header(arena, self, se, false, false);
            if (!_batt_m_7.ok) {
                return;
            }
            int64_t tid = _batt_m_7.value;
            batt_m_util__list__T_i64_List_push(arena, &cyc_ids, tid);
        }
    }
    batt_m_batt_lang__checker_Checker_resolve_refined_bases(arena, self, sf.types);
    if (self->has_err) {
        return;
    }
    batt_m_batt_lang__checker_Checker_resolve_fn_shapes(arena, self, sf.fn_shapes, true);
    if (self->has_err) {
        return;
    }
    batt_m_batt_lang__checker_Checker_resolve_struct_fields(arena, self, sf.structs);
    if (self->has_err) {
        return;
    }
    batt_m_batt_lang__checker_Checker_resolve_enum_bodies(arena, self, sf.enums);
    if (self->has_err) {
        return;
    }
    batt_m_batt_lang__checker_Checker_check_value_cycles(arena, self, batt_m_util__list__T_i64_List_slice(arena, &cyc_ids));
    if (self->has_err) {
        return;
    }
    batt_m_batt_lang__checker_Checker_resolve_fn_shapes(arena, self, sf.fn_shapes, false);
    if (self->has_err) {
        return;
    }
    batt_m_batt_lang__checker_Checker_check_fnshape_cycles(arena, self, batt_m_util__list__T_i64_List_slice(arena, self->main_type_ids));
    if (self->has_err) {
        return;
    }
    batt_m_batt_lang__checker_Checker_check_refined_predicates(arena, self, sf.types);
    if (self->has_err) {
        return;
    }
    {
        batt_slice_m_batt_lang__ast_FuncDecl _batt_it_8 = sf.funcs;
        for (size_t _batt_i_8 = 0; _batt_i_8 < _batt_it_8->len; _batt_i_8++) {
            batt_m_batt_lang__ast_FuncDecl fd = _batt_it_8->ptr[_batt_i_8];
            batt_m_batt_lang__checker_ResolvedSig sig = batt_m_batt_lang__checker_Checker_resolve_signature(arena, self, fd.sig);
            if (self->has_err) {
                return;
            }
            int64_t recv_tid = batt_neg_i64(INT64_C(1));
            bool is_entry = false;
            int64_t entry_idx = batt_neg_i64(INT64_C(1));
            batt_text cname = BATT_TEXT("");
            if (!batt_text_is_empty(fd.recv_type)) {
                if (fd.is_impl) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, fd.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("private method '"), fd.recv_type, BATT_TEXT("."), fd.name, BATT_TEXT("' cannot be marked with 'impl' (not a platform entry)") }, 5));
                    return;
                }
                batt_opt_i64 _batt_m_9 = batt_m_batt_lang__checker_Checker_find_main_type(arena, self, fd.recv_type);
                if (!_batt_m_9.ok) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, fd.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("method receiver type '"), fd.recv_type, BATT_TEXT("' must be defined in the current file") }, 3));
                    return;
                }
                int64_t rtid = _batt_m_9.value;
                recv_tid = rtid;
                cname = batt_text_join(arena, (const batt_text[]){ _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, recv_tid, __FILE__, __LINE__)->cname, BATT_TEXT("_"), fd.name }, 3);
            } else {
                {
                    batt_opt_i64 _batt_m_10 = batt_m_batt_lang__checker_Checker_find_func_in_chunks(arena, self, self->main_func_ids, fd.name);
                    if (_batt_m_10.ok) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, fd.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate function '"), fd.name, BATT_TEXT("'") }, 3));
                        return;
                    }
                }
                {
                    batt_opt_i64 _batt_m_11 = batt_m_batt_lang__checker_Checker_find_entry(arena, self, fd.name);
                    if (_batt_m_11.ok) {
                        int64_t eidx = _batt_m_11.value;
                        entry_idx = eidx;
                        is_entry = true;
                        if (!fd.is_impl) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, fd.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("entry function '"), fd.name, BATT_TEXT("' declared in platform must be marked with 'impl'") }, 3));
                            return;
                        }
                        if (!batt_m_batt_lang__checker_fn_sig_equal(arena, sig, _batt_mut_slice_ptr_m_batt_lang__checker_EntryInfo(self->entries, entry_idx, __FILE__, __LINE__)->sig)) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, fd.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("entry function '"), fd.name, BATT_TEXT("' signature does not match platform declaration") }, 3));
                            return;
                        }
                        cname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), fd.name }, 2);
                    } else {
                        if (fd.is_impl) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, fd.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("private function '"), fd.name, BATT_TEXT("' cannot be marked with 'impl' (not a platform entry)") }, 3));
                            return;
                        }
                        cname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_fn_"), fd.name }, 2);
                    }
                }
            }
            {
                batt_opt_m_batt_lang__ast_WhenUnmut _batt_m_12 = _batt_slice_first_m_batt_lang__ast_WhenUnmut(fd.when_unmut);
                if (_batt_m_12.ok) {
                    batt_m_batt_lang__ast_WhenUnmut w = _batt_m_12.value;
                    batt_m_batt_lang__checker_Checker_fail(arena, self, w.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'when unmut "), w.name, BATT_TEXT("' is only allowed in a module with type parameters") }, 3));
                    return;
                }
            }
            batt_m_batt_lang__checker_FuncInfo dummy_f = batt_m_batt_lang__checker_fn_dummy_func_info(arena);
            int64_t fid = _batt_call_fn_batt_m_batt_lang__checker_Checker_add_func(arena, self, (batt_m_batt_lang__checker_FuncInfo){
                .id = batt_neg_i64(INT64_C(1)),
                .module_name = BATT_TEXT(""),
                .recv_type_id = recv_tid,
                .recv_mutate = fd.recv_mutate,
                .name = fd.name,
                .cname = cname,
                .decl = fd,
                .has_header_decl = false,
                .header_decl = dummy_f.header_decl,
                .sig = sig,
                .is_entry = is_entry,
                .is_public = is_entry,
                .entry_idx = entry_idx,
                .blocked_by = BATT_TEXT(""),
            }, __FILE__, __LINE__);
            batt_m_batt_lang__checker_Checker_add_main_func_id(arena, self, fid);
            if (recv_tid >= INT64_C(0)) {
                _batt_call_fn_batt_m_batt_lang__checker_Checker_register_method_op(arena, self, fd.pos, recv_tid, fd.recv_mutate, fd.name, sig, fid, __FILE__, __LINE__);
                if (self->has_err) {
                    return;
                }
                batt_m_batt_lang__checker_Type mself = (batt_m_batt_lang__checker_Type){
                    .is_ptr = true,
                    .is_slice = false,
                    .is_mut = fd.recv_mutate,
                    .type_id = recv_tid,
                };
                batt_m_batt_lang__checker_Checker_check_contracts_with_self(arena, self, fd.sig, sig, fd.contracts, true, mself);
            } else {
                batt_m_batt_lang__checker_Checker_check_contracts_with_self(arena, self, fd.sig, sig, fd.contracts, false, batt_m_batt_lang__checker_fn_void_type(arena));
            }
            if (self->has_err) {
                return;
            }
        }
    }
    {
        int64_t _batt_e_13 = self->entry_cnt;
        for (int64_t ei = INT64_C(0); ei < _batt_e_13; ei++) {
            batt_text ename = (&_batt_mut_slice_ptr_m_batt_lang__checker_EntryInfo(self->entries, ei, __FILE__, __LINE__)->decl)->name;
            batt_opt_i64 _batt_m_14 = batt_m_batt_lang__checker_Checker_find_func_in_chunks(arena, self, self->main_func_ids, ename);
            if (!_batt_m_14.ok) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, _batt_call_fn_batt_m_util__diag_make_pos(arena, sf.filename, INT64_C(1), INT64_C(1), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("missing implementation for platform entry '"), ename, BATT_TEXT("'") }, 3));
                return;
            }
        }
    }
    self->cur_in_test_file = batt_text_ends_with(sf.filename, BATT_TEXT(".test.bt"));
    {
        batt_slice_i64 _batt_it_15 = batt_m_util__list__T_i64_List_slice(arena, self->main_func_ids);
        for (size_t _batt_i_15 = 0; _batt_i_15 < _batt_it_15->len; _batt_i_15++) {
            int64_t fid = _batt_it_15->ptr[_batt_i_15];
            _batt_call_fn_batt_m_batt_lang__checker_Checker_check_func_body(arena, self, fid, __FILE__, __LINE__);
            if (self->has_err) {
                return;
            }
        }
    }
    self->cur_in_test_file = false;
}

static bool batt_m_batt_lang__checker_Checker_te_depends_on_type_param(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_TypeExpr te, int64_t depth) {
    if ((depth > INT64_C(32)) || (self->cur_mod_idx < INT64_C(0))) {
        return false;
    }
    batt_m_batt_lang__loader_Module m = _batt_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, __FILE__, __LINE__)->mod_ast;
    if (m.type_binds->len == 0) {
        return false;
    }
    if (!batt_text_is_empty(te.module_name)) {
        {
            batt_slice_m_batt_lang__ast_UseDecl _batt_it_0 = self->cur_use_decls;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_batt_lang__ast_UseDecl u = _batt_it_0->ptr[_batt_i_0];
                batt_text alias = u.alias;
                if (batt_text_is_empty(alias)) {
                    alias = u.name;
                }
                if (batt_text_eq(alias, te.module_name)) {
                    {
                        batt_slice_m_batt_lang__ast_UseTypeArg _batt_it_1 = u.args;
                        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                            batt_m_batt_lang__ast_UseTypeArg a = _batt_it_1->ptr[_batt_i_1];
                            if (batt_m_batt_lang__checker_Checker_te_depends_on_type_param(arena, self, a.typ, batt_add_i64(depth, INT64_C(1)))) {
                                return true;
                            }
                        }
                    }
                    return false;
                }
            }
        }
        return false;
    }
    {
        batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_2 = m.type_binds;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__loader_TypeParamBind b = _batt_it_2->ptr[_batt_i_2];
            if (batt_text_eq(b.param_name, te.name)) {
                return true;
            }
        }
    }
    if (batt_m_batt_lang__checker_Checker_local_decl_depends(arena, self, m.header.structs, m.header.enums, te.name, depth)) {
        return true;
    }
    {
        batt_slice_m_batt_lang__ast_SourceFile _batt_it_3 = m.files;
        for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
            batt_m_batt_lang__ast_SourceFile f = _batt_it_3->ptr[_batt_i_3];
            if (batt_m_batt_lang__checker_Checker_local_decl_depends(arena, self, f.structs, f.enums, te.name, depth)) {
                return true;
            }
        }
    }
    return false;
}

static bool batt_m_batt_lang__checker_Checker_local_decl_depends(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__ast_StructDecl structs, batt_slice_m_batt_lang__ast_EnumDecl enums, batt_text name, int64_t depth) {
    {
        batt_slice_m_batt_lang__ast_StructDecl _batt_it_0 = structs;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_StructDecl sd = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(sd.name, name)) {
                {
                    batt_slice_m_batt_lang__ast_FieldDecl _batt_it_1 = sd.fields;
                    for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                        batt_m_batt_lang__ast_FieldDecl fd = _batt_it_1->ptr[_batt_i_1];
                        if (batt_m_batt_lang__checker_Checker_te_depends_on_type_param(arena, self, fd.typ, batt_add_i64(depth, INT64_C(1)))) {
                            return true;
                        }
                    }
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_EnumDecl _batt_it_2 = enums;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__ast_EnumDecl ed = _batt_it_2->ptr[_batt_i_2];
            if (batt_text_eq(ed.name, name)) {
                {
                    batt_slice_m_batt_lang__ast_Enumerator _batt_it_3 = ed.items;
                    for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                        batt_m_batt_lang__ast_Enumerator it = _batt_it_3->ptr[_batt_i_3];
                        {
                            batt_m_batt_lang__ast_OptTypeExpr _batt_m_4 = it.payload;
                            if (_batt_m_4.tag == batt_m_batt_lang__ast_OptTypeExpr_tag_Some) {
                                batt_m_batt_lang__ast_TypeExpr pt = _batt_m_4.data.Some;
                                if (batt_m_batt_lang__checker_Checker_te_depends_on_type_param(arena, self, pt, batt_add_i64(depth, INT64_C(1)))) {
                                    return true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

static bool batt_m_batt_lang__checker_fn_when_names_equal(batt_arena *, batt_slice_m_batt_lang__ast_WhenUnmut a, batt_slice_m_batt_lang__ast_WhenUnmut b) {
    {
        batt_slice_m_batt_lang__ast_WhenUnmut _batt_it_0 = a;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_WhenUnmut x = _batt_it_0->ptr[_batt_i_0];
            bool found = false;
            {
                batt_slice_m_batt_lang__ast_WhenUnmut _batt_it_1 = b;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_batt_lang__ast_WhenUnmut y = _batt_it_1->ptr[_batt_i_1];
                    if (batt_text_eq(x.name, y.name)) {
                        found = true;
                    }
                }
            }
            if (!found) {
                return false;
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_WhenUnmut _batt_it_2 = b;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__ast_WhenUnmut y = _batt_it_2->ptr[_batt_i_2];
            bool found = false;
            {
                batt_slice_m_batt_lang__ast_WhenUnmut _batt_it_3 = a;
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                    batt_m_batt_lang__ast_WhenUnmut x = _batt_it_3->ptr[_batt_i_3];
                    if (batt_text_eq(x.name, y.name)) {
                        found = true;
                    }
                }
            }
            if (!found) {
                return false;
            }
        }
    }
    return true;
}

static batt_opt_i64 batt_m_batt_lang__checker_Checker_bind_type_id(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__loader_TypeParamBind b) {
    batt_opt_i64 _batt_m_0 = batt_m_batt_lang__checker_Checker_lookup_type_in_canon(arena, self, pos, b.target_mod, b.target_type.name);
    if (!_batt_m_0.ok) {
        return (batt_opt_i64){ .ok = false };
    }
    int64_t base = _batt_m_0.value;
    if (b.assume == batt_m_batt_lang__loader_Assume_None) {
        return (batt_opt_i64){ .ok = true, .value = base };
    }
    batt_m_batt_lang__checker_TypeAssume assume = batt_m_batt_lang__checker_TypeAssume_Unmut;
    if (b.assume == batt_m_batt_lang__loader_Assume_Mut) {
        assume = batt_m_batt_lang__checker_TypeAssume_Mut;
    }
    if (b.assume_ref) {
        assume = batt_m_batt_lang__checker_TypeAssume_UnmutRef;
        if (b.assume == batt_m_batt_lang__loader_Assume_Mut) {
            assume = batt_m_batt_lang__checker_TypeAssume_MutRef;
        }
    }
    {
        batt_mut_slice_m_batt_lang__checker_NamedType _batt_it_1 = _batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__);
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_NamedType nt = _batt_it_1->ptr[_batt_i_1];
            if (((nt.assume == assume) && (nt.base_id == base)) && batt_text_eq(nt.name, b.assume_param)) {
                return (batt_opt_i64){ .ok = true, .value = nt.id };
            }
        }
    }
    batt_m_batt_lang__checker_NamedType e = batt_m_batt_lang__checker_fn_dummy_named_type(arena);
    return (batt_opt_i64){
        .ok = true,
        .value = _batt_call_fn_batt_m_batt_lang__checker_Checker_add_type(arena, self, (batt_m_batt_lang__checker_NamedType){
            .id = batt_neg_i64(INT64_C(1)),
            .name = b.assume_param,
            .module_name = BATT_TEXT(""),
            .cname = BATT_TEXT(""),
            .slice_key = BATT_TEXT(""),
            .kind = batt_m_batt_lang__checker_TypeKind_Refined,
            .is_opaque = false,
            .is_sealed = false,
            .base_id = base,
            .assume = assume,
            .has_refined_decl = false,
            .refined_decl = e.refined_decl,
            .fields = e.fields,
            .enum_values = e.enum_values,
            .variants = e.variants,
            .ops = e.ops,
            .fn_sig = e.fn_sig,
        }, __FILE__, __LINE__),
    };
}

static bool batt_m_batt_lang__checker_Checker_in_most_mut_instance(batt_arena *arena, batt_m_batt_lang__checker_Checker *self) {
    if (self->cur_mod_idx < INT64_C(0)) {
        return false;
    }
    batt_m_batt_lang__loader_Module m = _batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, __FILE__, __LINE__)->mod_ast;
    if (m.type_binds->len == 0) {
        return false;
    }
    {
        batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_0 = m.type_binds;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__loader_TypeParamBind b = _batt_it_0->ptr[_batt_i_0];
            if (b.assume == batt_m_batt_lang__loader_Assume_None) {
                return false;
            }
            batt_opt_m_batt_lang__checker_Type _batt_m_1 = batt_m_batt_lang__checker_Checker_bind_type(arena, self, b);
            if (!_batt_m_1.ok) {
                return false;
            }
            batt_m_batt_lang__checker_Type t = _batt_m_1.value;
            if (batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), t)) {
                continue;
            }
            {
                batt_slice_m_batt_lang__ast_TypeParamDecl _batt_it_2 = m.header.type_params;
                for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                    batt_m_batt_lang__ast_TypeParamDecl tp = _batt_it_2->ptr[_batt_i_2];
                    if (batt_text_eq(tp.name, b.param_name) && !tp.unmut) {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

static void batt_m_batt_lang__checker_Checker_check_when_hash(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_Signature sig, batt_m_batt_lang__checker_ResolvedSig rsig, batt_slice_m_batt_lang__ast_WhenUnmut ws) {
    if ((ws->len == 0) || !batt_m_batt_lang__checker_Checker_in_most_mut_instance(arena, self)) {
        return;
    }
    batt_mut_slice_i64 ids = _batt_new_slice_cap_i64(arena, (int64_t)ws->len, __FILE__, __LINE__);
    batt_mut_slice_m_batt_lang__checker_TypeAssume olds = _batt_new_slice_cap_m_batt_lang__checker_TypeAssume(arena, (int64_t)ws->len, __FILE__, __LINE__);
    batt_text names = BATT_TEXT("");
    {
        batt_slice_m_batt_lang__ast_WhenUnmut _batt_it_0 = ws;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__ast_WhenUnmut w = _batt_it_0->ptr[_batt_i_0];
            if (i > INT64_C(0)) {
                names = batt_text_join(arena, (const batt_text[]){ names, BATT_TEXT(", ") }, 2);
            }
            names = batt_text_join(arena, (const batt_text[]){ names, w.name }, 2);
            {
                batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_1 = (&_batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, __FILE__, __LINE__)->mod_ast)->type_binds;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_batt_lang__loader_TypeParamBind b = _batt_it_1->ptr[_batt_i_1];
                    if ((batt_text_eq(b.param_name, w.name) && (b.assume == batt_m_batt_lang__loader_Assume_Mut)) && ((int64_t)ids->len < (int64_t)ws->len)) {
                        batt_opt_i64 _batt_m_2 = batt_m_batt_lang__checker_Checker_bind_type_id(arena, self, b.pos, b);
                        if (!_batt_m_2.ok) {
                            return;
                        }
                        int64_t tid = _batt_m_2.value;
                        _batt_mut_slice_push_i64(ids, tid, __FILE__, __LINE__);
                        _batt_mut_slice_push_m_batt_lang__checker_TypeAssume(olds, _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__)->assume, __FILE__, __LINE__);
                    }
                }
            }
        }
    }
    {
        batt_mut_slice_i64 _batt_it_3 = ids;
        for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
            int64_t tid = _batt_it_3->ptr[_batt_i_3];
            batt_m_batt_lang__checker_TypeAssume unmut = batt_m_batt_lang__checker_TypeAssume_Unmut;
            if ((_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__)->assume == batt_m_batt_lang__checker_TypeAssume_MutRef) || (_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__)->assume == batt_m_batt_lang__checker_TypeAssume_UnmutRef)) {
                unmut = batt_m_batt_lang__checker_TypeAssume_UnmutRef;
            }
            _batt_call_fn_batt_m_batt_lang__checker_Checker_set_type_assume(arena, self, tid, unmut, __FILE__, __LINE__);
        }
    }
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_4 = sig.pure_params;
        for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
            int64_t j = (int64_t)_batt_i_4;
            batt_m_batt_lang__ast_Param p = _batt_it_4->ptr[_batt_i_4];
            if (_batt_slice_get_bool(rsig.pure_hash, j, __FILE__, __LINE__) && !batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), _batt_slice_get_m_batt_lang__checker_Type(rsig.pure_params, j, __FILE__, __LINE__))) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, p.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'#' cannot be declared on parameter '"), p.name, BATT_TEXT("': type "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), _batt_slice_get_m_batt_lang__checker_Type(rsig.pure_params, j, __FILE__, __LINE__)), BATT_TEXT(" holds no mutable reference under 'when unmut "), names, BATT_TEXT("'") }, 7));
                break;
            }
        }
    }
    {
        batt_mut_slice_i64 _batt_it_5 = ids;
        for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5->len; _batt_i_5++) {
            int64_t i = (int64_t)_batt_i_5;
            int64_t tid = _batt_it_5->ptr[_batt_i_5];
            _batt_call_fn_batt_m_batt_lang__checker_Checker_set_type_assume(arena, self, tid, _batt_mut_slice_get_m_batt_lang__checker_TypeAssume(olds, i, __FILE__, __LINE__), __FILE__, __LINE__);
        }
    }
}

static void batt_m_batt_lang__checker_Checker_set_type_assume(batt_arena *, batt_m_batt_lang__checker_Checker *self, int64_t tid, batt_m_batt_lang__checker_TypeAssume assume) {
    batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__);
    _batt_mut_slice_set_m_batt_lang__checker_NamedType(self->types, tid, (batt_m_batt_lang__checker_NamedType){
        .id = nt.id,
        .name = nt.name,
        .module_name = nt.module_name,
        .cname = nt.cname,
        .slice_key = nt.slice_key,
        .kind = nt.kind,
        .is_opaque = nt.is_opaque,
        .is_sealed = nt.is_sealed,
        .base_id = nt.base_id,
        .assume = assume,
        .has_refined_decl = nt.has_refined_decl,
        .refined_decl = nt.refined_decl,
        .fields = nt.fields,
        .enum_values = nt.enum_values,
        .variants = nt.variants,
        .ops = nt.ops,
        .fn_sig = nt.fn_sig,
    }, __FILE__, __LINE__);
}

static batt_opt_m_batt_lang__checker_Type batt_m_batt_lang__checker_Checker_bind_type(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__loader_TypeParamBind b) {
    batt_opt_i64 _batt_m_0 = batt_m_batt_lang__checker_Checker_bind_type_id(arena, self, b.pos, b);
    if (!_batt_m_0.ok) {
        return (batt_opt_m_batt_lang__checker_Type){ .ok = false };
    }
    int64_t tid = _batt_m_0.value;
    return (batt_opt_m_batt_lang__checker_Type){
        .ok = true,
        .value = (batt_m_batt_lang__checker_Type){
            .is_ptr = b.target_type.is_ptr,
            .is_slice = b.target_type.is_slice,
            .is_mut = b.target_type.is_mut,
            .type_id = tid,
        },
    };
}

static bool batt_m_batt_lang__checker_Checker_bind_holds_mut(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_text name) {
    if (self->cur_mod_idx < INT64_C(0)) {
        return false;
    }
    {
        batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_0 = (&_batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, __FILE__, __LINE__)->mod_ast)->type_binds;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__loader_TypeParamBind b = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(b.param_name, name)) {
                batt_opt_m_batt_lang__checker_Type _batt_m_1 = batt_m_batt_lang__checker_Checker_bind_type(arena, self, b);
                if (!_batt_m_1.ok) {
                    return false;
                }
                batt_m_batt_lang__checker_Type t = _batt_m_1.value;
                return batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), t);
            }
        }
    }
    return false;
}

static batt_text batt_m_batt_lang__checker_Checker_when_blocked(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__ast_WhenUnmut ws) {
    if (ws->len == 0) {
        return BATT_TEXT("");
    }
    batt_slice_m_batt_lang__ast_TypeParamDecl tps = _batt_as_ro_slice_m_batt_lang__ast_TypeParamDecl(_batt_new_slice_empty_m_batt_lang__ast_TypeParamDecl(arena));
    if (self->cur_mod_idx >= INT64_C(0)) {
        tps = (&(&_batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, __FILE__, __LINE__)->mod_ast)->header)->type_params;
    }
    {
        batt_slice_m_batt_lang__ast_WhenUnmut _batt_it_0 = ws;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_WhenUnmut w = _batt_it_0->ptr[_batt_i_0];
            bool found = false;
            {
                batt_slice_m_batt_lang__ast_TypeParamDecl _batt_it_1 = tps;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_batt_lang__ast_TypeParamDecl tp = _batt_it_1->ptr[_batt_i_1];
                    if (batt_text_eq(tp.name, w.name)) {
                        found = true;
                    }
                }
            }
            if (!found) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, w.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'when unmut "), w.name, BATT_TEXT("': '"), w.name, BATT_TEXT("' is not a type parameter of this module") }, 5));
                return BATT_TEXT("");
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_WhenUnmut _batt_it_2 = ws;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__ast_WhenUnmut w = _batt_it_2->ptr[_batt_i_2];
            if (batt_m_batt_lang__checker_Checker_bind_holds_mut(arena, self, w.name)) {
                return w.name;
            }
        }
    }
    return BATT_TEXT("");
}

static void batt_m_batt_lang__checker_Checker_check_unmut_binds(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__loader_Module m) {
    {
        batt_slice_m_batt_lang__ast_TypeParamDecl _batt_it_0 = m.header.type_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_TypeParamDecl tp = _batt_it_0->ptr[_batt_i_0];
            if (!tp.unmut) {
                continue;
            }
            {
                batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_1 = m.type_binds;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_batt_lang__loader_TypeParamBind b = _batt_it_1->ptr[_batt_i_1];
                    if (batt_text_eq(b.param_name, tp.name)) {
                        batt_opt_m_batt_lang__checker_Type _batt_m_2 = batt_m_batt_lang__checker_Checker_bind_type(arena, self, b);
                        if (!_batt_m_2.ok) {
                            return;
                        }
                        batt_m_batt_lang__checker_Type t = _batt_m_2.value;
                        if (batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), t)) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, b.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("type argument '"), tp.name, BATT_TEXT(" = "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), t), BATT_TEXT("' holds mutable references, but module '"), m.mod_name, BATT_TEXT("' declares 'param unmut "), tp.name, BATT_TEXT("' ("), tp.pos.file, BATT_TEXT(":"), batt_i64_to_text(arena, tp.pos.line), BATT_TEXT(":"), batt_i64_to_text(arena, tp.pos.col), BATT_TEXT(")") }, 15));
                            return;
                        }
                    }
                }
            }
        }
    }
}

static void batt_m_batt_lang__checker_Checker_check_func_usable(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, int64_t fid) {
    if ((fid < INT64_C(0)) || (fid >= self->func_cnt)) {
        return;
    }
    batt_m_batt_lang__checker_FuncInfo fi = _batt_mut_slice_get_m_batt_lang__checker_FuncInfo(self->funcs, fid, __FILE__, __LINE__);
    if (batt_text_is_empty(fi.blocked_by)) {
        return;
    }
    batt_text targ = fi.blocked_by;
    {
        batt_mut_slice_m_batt_lang__checker_ModuleInfo _batt_it_0 = _batt_mut_slice_sub_m_batt_lang__checker_ModuleInfo(arena, self->modules, INT64_C(0), true, self->mod_cnt, __FILE__, __LINE__);
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ModuleInfo m = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(m.name, fi.module_name)) {
                {
                    batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_1 = m.mod_ast.type_binds;
                    for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                        batt_m_batt_lang__loader_TypeParamBind b = _batt_it_1->ptr[_batt_i_1];
                        if (batt_text_eq(b.param_name, fi.blocked_by) && (b.assume == batt_m_batt_lang__loader_Assume_None)) {
                            targ = batt_text_join(arena, (const batt_text[]){ fi.blocked_by, BATT_TEXT(" = "), batt_m_batt_lang__loader_mangle_type_name(arena, b) }, 3);
                        }
                    }
                }
            }
        }
    }
    batt_m_util__diag_Pos dpos = fi.decl.pos;
    if (fi.has_header_decl) {
        dpos = fi.header_decl.pos;
    }
    batt_m_batt_lang__checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'"), fi.name, BATT_TEXT("' requires 'when unmut "), fi.blocked_by, BATT_TEXT("', but "), targ, BATT_TEXT(" holds mutable references (declared at "), dpos.file, BATT_TEXT(":"), batt_i64_to_text(arena, dpos.line), BATT_TEXT(":"), batt_i64_to_text(arena, dpos.col), BATT_TEXT(")") }, 13));
}

static batt_m_batt_lang__checker_ResolvedSig batt_m_batt_lang__checker_fn_dummy_sig(batt_arena *arena) {
    batt_slice_m_batt_lang__checker_Type empty = _batt_as_ro_slice_m_batt_lang__checker_Type(_batt_new_slice_empty_m_batt_lang__checker_Type(arena));
    batt_slice_bool nob = _batt_as_ro_slice_bool(_batt_new_slice_empty_bool(arena));
    return (batt_m_batt_lang__checker_ResolvedSig){
        .has_semi = false,
        .effect_params = empty,
        .pure_params = empty,
        .pure_hash = nob,
        .hash_dropped = nob,
        .has_return = false,
        .can_be_none = false,
        .return_type = batt_m_batt_lang__checker_fn_void_type(arena),
    };
}

static batt_m_batt_lang__ast_Signature batt_m_batt_lang__checker_fn_dummy_ast_sig(batt_arena *arena) {
    batt_m_util__diag_Pos zpos = _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__);
    batt_slice_m_batt_lang__ast_Param ep = _batt_as_ro_slice_m_batt_lang__ast_Param(_batt_new_slice_empty_m_batt_lang__ast_Param(arena));
    return (batt_m_batt_lang__ast_Signature){
        .pos = zpos,
        .has_semi = false,
        .effect_params = ep,
        .pure_params = ep,
        .return_type = ((batt_m_batt_lang__ast_OptTypeExpr){ .tag = batt_m_batt_lang__ast_OptTypeExpr_tag_None }),
        .can_be_none = false,
    };
}

static batt_m_batt_lang__ast_OperationDecl batt_m_batt_lang__checker_fn_dummy_op_decl(batt_arena *arena) {
    batt_m_util__diag_Pos zpos = _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__);
    batt_slice_m_batt_lang__ast_ContractClause ec = _batt_as_ro_slice_m_batt_lang__ast_ContractClause(_batt_new_slice_empty_m_batt_lang__ast_ContractClause(arena));
    return (batt_m_batt_lang__ast_OperationDecl){
        .pos = zpos,
        .type_name = BATT_TEXT(""),
        .mutate = false,
        .name = BATT_TEXT(""),
        .sig = batt_m_batt_lang__checker_fn_dummy_ast_sig(arena),
        .contracts = ec,
    };
}

static batt_m_batt_lang__ast_RefinedTypeDecl batt_m_batt_lang__checker_fn_dummy_refined_decl(batt_arena *arena) {
    batt_m_util__diag_Pos zpos = _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__);
    return (batt_m_batt_lang__ast_RefinedTypeDecl){
        .pos = zpos,
        .name = BATT_TEXT(""),
        .base_module = BATT_TEXT(""),
        .base_name = BATT_TEXT(""),
        .cond = _batt_new_m_batt_lang__ast_Expr(arena, (batt_m_batt_lang__ast_Expr){ .tag = batt_m_batt_lang__ast_Expr_tag_Bool, .data = { .Bool = (batt_m_batt_lang__ast_BoolLit){ .pos = zpos, .value = false } } }),
    };
}

static batt_m_batt_lang__checker_NamedType batt_m_batt_lang__checker_fn_dummy_named_type(batt_arena *arena) {
    batt_slice_m_batt_lang__checker_FieldInfo ef = _batt_as_ro_slice_m_batt_lang__checker_FieldInfo(_batt_new_slice_empty_m_batt_lang__checker_FieldInfo(arena));
    batt_slice_m_batt_lang__checker_EnumValueInfo ee = _batt_as_ro_slice_m_batt_lang__checker_EnumValueInfo(_batt_new_slice_empty_m_batt_lang__checker_EnumValueInfo(arena));
    batt_slice_m_batt_lang__checker_VariantInfo ev = _batt_as_ro_slice_m_batt_lang__checker_VariantInfo(_batt_new_slice_empty_m_batt_lang__checker_VariantInfo(arena));
    batt_slice_m_batt_lang__checker_OpInfo eo = _batt_as_ro_slice_m_batt_lang__checker_OpInfo(_batt_new_slice_empty_m_batt_lang__checker_OpInfo(arena));
    return (batt_m_batt_lang__checker_NamedType){
        .id = batt_neg_i64(INT64_C(1)),
        .name = BATT_TEXT(""),
        .module_name = BATT_TEXT(""),
        .cname = BATT_TEXT(""),
        .slice_key = BATT_TEXT(""),
        .kind = batt_m_batt_lang__checker_TypeKind_Bool,
        .is_opaque = false,
        .is_sealed = false,
        .base_id = batt_neg_i64(INT64_C(1)),
        .assume = batt_m_batt_lang__checker_TypeAssume_None,
        .has_refined_decl = false,
        .refined_decl = batt_m_batt_lang__checker_fn_dummy_refined_decl(arena),
        .fields = ef,
        .enum_values = ee,
        .variants = ev,
        .ops = eo,
        .fn_sig = batt_m_batt_lang__checker_fn_dummy_sig(arena),
    };
}

static batt_m_batt_lang__checker_EntryInfo batt_m_batt_lang__checker_fn_dummy_entry_info(batt_arena *arena) {
    batt_m_util__diag_Pos zpos = _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__);
    batt_slice_m_batt_lang__ast_ContractClause ec = _batt_as_ro_slice_m_batt_lang__ast_ContractClause(_batt_new_slice_empty_m_batt_lang__ast_ContractClause(arena));
    return (batt_m_batt_lang__checker_EntryInfo){
        .decl = (batt_m_batt_lang__ast_EntryDecl){
            .pos = zpos,
            .name = BATT_TEXT(""),
            .sig = batt_m_batt_lang__checker_fn_dummy_ast_sig(arena),
            .contracts = ec,
        },
        .sig = batt_m_batt_lang__checker_fn_dummy_sig(arena),
    };
}

static batt_m_batt_lang__checker_FuncInfo batt_m_batt_lang__checker_fn_dummy_func_info(batt_arena *arena) {
    batt_m_util__diag_Pos zpos = _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__);
    batt_slice_m_batt_lang__ast_ContractClause ec = _batt_as_ro_slice_m_batt_lang__ast_ContractClause(_batt_new_slice_empty_m_batt_lang__ast_ContractClause(arena));
    batt_slice_m_batt_lang__ast_Stmt es = _batt_as_ro_slice_m_batt_lang__ast_Stmt(_batt_new_slice_empty_m_batt_lang__ast_Stmt(arena));
    batt_m_batt_lang__ast_FuncDecl fd = (batt_m_batt_lang__ast_FuncDecl){
        .pos = zpos,
        .is_impl = false,
        .recv_type = BATT_TEXT(""),
        .recv_mutate = false,
        .name = BATT_TEXT(""),
        .sig = batt_m_batt_lang__checker_fn_dummy_ast_sig(arena),
        .contracts = ec,
        .when_unmut = _batt_as_ro_slice_m_batt_lang__ast_WhenUnmut(_batt_new_slice_empty_m_batt_lang__ast_WhenUnmut(arena)),
        .body = _batt_new_m_batt_lang__ast_Block(arena, (batt_m_batt_lang__ast_Block){ .pos = zpos, .stmts = es }),
    };
    batt_m_batt_lang__ast_FuncSigDecl fsd = (batt_m_batt_lang__ast_FuncSigDecl){
        .pos = zpos,
        .recv_type = BATT_TEXT(""),
        .recv_mutate = false,
        .name = BATT_TEXT(""),
        .sig = batt_m_batt_lang__checker_fn_dummy_ast_sig(arena),
        .contracts = ec,
        .when_unmut = _batt_as_ro_slice_m_batt_lang__ast_WhenUnmut(_batt_new_slice_empty_m_batt_lang__ast_WhenUnmut(arena)),
    };
    return (batt_m_batt_lang__checker_FuncInfo){
        .id = batt_neg_i64(INT64_C(1)),
        .module_name = BATT_TEXT(""),
        .recv_type_id = batt_neg_i64(INT64_C(1)),
        .recv_mutate = false,
        .name = BATT_TEXT(""),
        .cname = BATT_TEXT(""),
        .decl = fd,
        .has_header_decl = false,
        .header_decl = fsd,
        .sig = batt_m_batt_lang__checker_fn_dummy_sig(arena),
        .is_entry = false,
        .is_public = false,
        .entry_idx = batt_neg_i64(INT64_C(1)),
        .blocked_by = BATT_TEXT(""),
    };
}

static batt_m_batt_lang__checker_TestInfo batt_m_batt_lang__checker_fn_dummy_test_info(batt_arena *) {
    return (batt_m_batt_lang__checker_TestInfo){
        .id = batt_neg_i64(INT64_C(1)),
        .func_id = batt_neg_i64(INT64_C(1)),
        .module_idx = batt_neg_i64(INT64_C(1)),
        .kind = batt_m_batt_lang__ast_TestKind_Test,
        .name = BATT_TEXT(""),
        .expect_msg = BATT_TEXT(""),
        .file = BATT_TEXT(""),
        .line = INT64_C(0),
        .cname = BATT_TEXT(""),
    };
}

static int64_t batt_m_batt_lang__checker_Checker_add_test(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_TestInfo ti) {
    if (self->test_cnt == (int64_t)(*(&self->tests))->len) {
        int64_t nc = batt_mul_i64((int64_t)(*(&self->tests))->len, INT64_C(2));
        batt_mut_slice_m_batt_lang__checker_TestInfo next = _batt_new_slice_fill_m_batt_lang__checker_TestInfo(arena, batt_m_batt_lang__checker_fn_dummy_test_info(arena), nc, __FILE__, __LINE__);
        {
            int64_t _batt_e_0 = self->test_cnt;
            for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
                _batt_mut_slice_set_m_batt_lang__checker_TestInfo(next, i, _batt_mut_slice_get_m_batt_lang__checker_TestInfo(self->tests, i, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->tests = next;
    }
    int64_t id = self->test_cnt;
    _batt_mut_slice_set_m_batt_lang__checker_TestInfo(self->tests, id, (batt_m_batt_lang__checker_TestInfo){
        .id = id,
        .func_id = ti.func_id,
        .module_idx = ti.module_idx,
        .kind = ti.kind,
        .name = ti.name,
        .expect_msg = ti.expect_msg,
        .file = ti.file,
        .line = ti.line,
        .cname = ti.cname,
    }, __FILE__, __LINE__);
    self->test_cnt = batt_add_i64(self->test_cnt, INT64_C(1));
    return id;
}

static void batt_m_batt_lang__checker_Checker_mark_func_has_assert(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t fid) {
    if (fid < INT64_C(0)) {
        return;
    }
    if (fid >= (int64_t)(*(&self->func_has_assert))->len) {
        int64_t nc = batt_mul_i64((int64_t)(*(&self->func_has_assert))->len, INT64_C(2));
        while (nc <= fid) {
            nc = batt_mul_i64(nc, INT64_C(2));
        }
        batt_mut_slice_bool next = _batt_new_slice_fill_bool(arena, false, nc, __FILE__, __LINE__);
        {
            int64_t _batt_e_0 = (int64_t)(*(&self->func_has_assert))->len;
            for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
                _batt_mut_slice_set_bool(next, i, _batt_mut_slice_get_bool(self->func_has_assert, i, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->func_has_assert = next;
    }
    _batt_mut_slice_set_bool(self->func_has_assert, fid, true, __FILE__, __LINE__);
}

static void batt_m_batt_lang__checker_Checker_record_test_call_edge(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t callee_fid) {
    if (((self->an_on || !self->cur_in_test_file) || (self->cur_func_id < INT64_C(0))) || (callee_fid < INT64_C(0))) {
        return;
    }
    if (self->test_edge_cnt == (int64_t)(*(&self->test_call_edges))->len) {
        int64_t nc = batt_mul_i64((int64_t)(*(&self->test_call_edges))->len, INT64_C(2));
        batt_mut_slice_m_batt_lang__checker_TestCallEdge next = _batt_new_slice_fill_m_batt_lang__checker_TestCallEdge(arena, (batt_m_batt_lang__checker_TestCallEdge){ .caller = INT64_C(0), .callee = INT64_C(0) }, nc, __FILE__, __LINE__);
        {
            int64_t _batt_e_0 = self->test_edge_cnt;
            for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
                _batt_mut_slice_set_m_batt_lang__checker_TestCallEdge(next, i, _batt_mut_slice_get_m_batt_lang__checker_TestCallEdge(self->test_call_edges, i, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->test_call_edges = next;
    }
    _batt_mut_slice_set_m_batt_lang__checker_TestCallEdge(self->test_call_edges, self->test_edge_cnt, (batt_m_batt_lang__checker_TestCallEdge){ .caller = self->cur_func_id, .callee = callee_fid }, __FILE__, __LINE__);
    self->test_edge_cnt = batt_add_i64(self->test_edge_cnt, INT64_C(1));
}

static void batt_m_batt_lang__checker_Checker_verify_test_asserts(batt_arena *arena, batt_m_batt_lang__checker_Checker *self) {
    if (self->test_cnt == INT64_C(0)) {
        return;
    }
    if (self->func_cnt > (int64_t)(*(&self->func_has_assert))->len) {
        batt_mut_slice_bool next = _batt_new_slice_fill_bool(arena, false, self->func_cnt, __FILE__, __LINE__);
        {
            int64_t _batt_e_0 = (int64_t)(*(&self->func_has_assert))->len;
            for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
                _batt_mut_slice_set_bool(next, i, _batt_mut_slice_get_bool(self->func_has_assert, i, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->func_has_assert = next;
    }
    bool changed = true;
    while (changed) {
        changed = false;
        {
            int64_t _batt_e_1 = self->test_edge_cnt;
            for (int64_t ei = INT64_C(0); ei < _batt_e_1; ei++) {
                batt_m_batt_lang__checker_TestCallEdge e = _batt_mut_slice_get_m_batt_lang__checker_TestCallEdge(self->test_call_edges, ei, __FILE__, __LINE__);
                bool in_bounds = ((((e.caller >= INT64_C(0)) && (e.caller < (int64_t)(*(&self->func_has_assert))->len)) && (e.callee >= INT64_C(0))) && (e.callee < (int64_t)(*(&self->func_has_assert))->len));
                if ((in_bounds && _batt_mut_slice_get_bool(self->func_has_assert, e.callee, __FILE__, __LINE__)) && !_batt_mut_slice_get_bool(self->func_has_assert, e.caller, __FILE__, __LINE__)) {
                    _batt_mut_slice_set_bool(self->func_has_assert, e.caller, true, __FILE__, __LINE__);
                    changed = true;
                }
            }
        }
    }
    {
        int64_t _batt_e_2 = self->test_cnt;
        for (int64_t i = INT64_C(0); i < _batt_e_2; i++) {
            batt_m_batt_lang__checker_TestInfo ti = _batt_mut_slice_get_m_batt_lang__checker_TestInfo(self->tests, i, __FILE__, __LINE__);
            bool has_a = (((ti.func_id >= INT64_C(0)) && (ti.func_id < (int64_t)(*(&self->func_has_assert))->len)) && _batt_mut_slice_get_bool(self->func_has_assert, ti.func_id, __FILE__, __LINE__));
            {
                batt_m_batt_lang__ast_TestKind _batt_m_3 = ti.kind;
                switch (_batt_m_3) {
                case batt_m_batt_lang__ast_TestKind_Test: {
                    if (!has_a) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, _batt_call_fn_batt_m_util__diag_make_pos(arena, ti.file, ti.line, INT64_C(1), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("test '"), ti.name, BATT_TEXT("' must contain at least one assert (use 'smoke' for tests without assertions)") }, 3));
                        return;
                    }
                    break;
                }
                case batt_m_batt_lang__ast_TestKind_Smoke: {
                    if (has_a) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, _batt_call_fn_batt_m_util__diag_make_pos(arena, ti.file, ti.line, INT64_C(1), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("smoke '"), ti.name, BATT_TEXT("' cannot contain assert (use 'test' for tests with assertions)") }, 3));
                        return;
                    }
                    break;
                }
                case batt_m_batt_lang__ast_TestKind_Trap: {
                    if (has_a) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, _batt_call_fn_batt_m_util__diag_make_pos(arena, ti.file, ti.line, INT64_C(1), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("trap '"), ti.name, BATT_TEXT("' cannot contain assert") }, 3));
                        return;
                    }
                    break;
                }
                }
            }
        }
    }
}

static batt_m_batt_lang__checker_EffectInfo batt_m_batt_lang__checker_fn_dummy_effect_info(batt_arena *arena) {
    batt_slice_m_batt_lang__ast_EffectItem empty_d = _batt_as_ro_slice_m_batt_lang__ast_EffectItem(_batt_new_slice_empty_m_batt_lang__ast_EffectItem(arena));
    batt_slice_i64 ei = _batt_as_ro_slice_i64(_batt_new_slice_empty_i64(arena));
    return (batt_m_batt_lang__checker_EffectInfo){
        .pkg_name = BATT_TEXT(""),
        .alias = BATT_TEXT(""),
        .eff_ast = (batt_m_batt_lang__loader_LoadedEffect){
            .pkg_name = BATT_TEXT(""),
            .alias = BATT_TEXT(""),
            .file = (batt_m_batt_lang__ast_EffectFile){ .filename = BATT_TEXT(""), .decls = empty_d },
        },
        .type_ids = ei,
    };
}

static batt_m_batt_lang__checker_ModuleInfo batt_m_batt_lang__checker_fn_dummy_module_info(batt_arena *arena) {
    batt_m_util__diag_Pos zpos = _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__);
    batt_slice_m_batt_lang__ast_TypeParamDecl etp = _batt_as_ro_slice_m_batt_lang__ast_TypeParamDecl(_batt_new_slice_empty_m_batt_lang__ast_TypeParamDecl(arena));
    batt_slice_m_batt_lang__loader_TypeParamBind etb = _batt_as_ro_slice_m_batt_lang__loader_TypeParamBind(_batt_new_slice_empty_m_batt_lang__loader_TypeParamBind(arena));
    batt_slice_m_batt_lang__ast_UseDecl eu = _batt_as_ro_slice_m_batt_lang__ast_UseDecl(_batt_new_slice_empty_m_batt_lang__ast_UseDecl(arena));
    batt_slice_m_batt_lang__ast_RefinedTypeDecl et = _batt_as_ro_slice_m_batt_lang__ast_RefinedTypeDecl(_batt_new_slice_empty_m_batt_lang__ast_RefinedTypeDecl(arena));
    batt_slice_m_batt_lang__ast_FnShapeDecl efsh = _batt_as_ro_slice_m_batt_lang__ast_FnShapeDecl(_batt_new_slice_empty_m_batt_lang__ast_FnShapeDecl(arena));
    batt_slice_m_batt_lang__ast_StructDecl es = _batt_as_ro_slice_m_batt_lang__ast_StructDecl(_batt_new_slice_empty_m_batt_lang__ast_StructDecl(arena));
    batt_slice_m_batt_lang__ast_EnumDecl ee = _batt_as_ro_slice_m_batt_lang__ast_EnumDecl(_batt_new_slice_empty_m_batt_lang__ast_EnumDecl(arena));
    batt_slice_m_batt_lang__ast_FuncSigDecl ef = _batt_as_ro_slice_m_batt_lang__ast_FuncSigDecl(_batt_new_slice_empty_m_batt_lang__ast_FuncSigDecl(arena));
    batt_slice_m_batt_lang__ast_SourceFile esf = _batt_as_ro_slice_m_batt_lang__ast_SourceFile(_batt_new_slice_empty_m_batt_lang__ast_SourceFile(arena));
    batt_slice_i64 ei = _batt_as_ro_slice_i64(_batt_new_slice_empty_i64(arena));
    return (batt_m_batt_lang__checker_ModuleInfo){
        .name = BATT_TEXT(""),
        .mod_ast = (batt_m_batt_lang__loader_Module){
            .name = BATT_TEXT(""),
            .pkg_name = BATT_TEXT(""),
            .mod_name = BATT_TEXT(""),
            .pkg_dir = BATT_TEXT(""),
            .type_binds = etb,
            .header = (batt_m_batt_lang__ast_HeaderFile){
                .filename = BATT_TEXT(""),
                .platform_pos = zpos,
                .platform_name = BATT_TEXT(""),
                .type_params = etp,
                .uses = eu,
                .types = et,
                .fn_shapes = efsh,
                .structs = es,
                .enums = ee,
                .func_sigs = ef,
            },
            .files = esf,
            .check_only = false,
        },
        .pub_type_ids = ei,
        .all_type_ids = ei,
        .pub_func_ids = ei,
        .all_func_ids = ei,
    };
}

static batt_m_batt_lang__checker_VarInfo batt_m_batt_lang__checker_fn_dummy_var(batt_arena *arena) {
    return (batt_m_batt_lang__checker_VarInfo){
        .name = BATT_TEXT(""),
        .typ = batt_m_batt_lang__checker_fn_void_type(arena),
        .is_mut = false,
        .is_param = false,
        .ro_view = false,
        .decl_depth = INT64_C(0),
        .val_depth = INT64_C(0),
        .write_depth = INT64_C(0),
        .scope_level = INT64_C(0),
        .av = batt_m_batt_lang__checker_fn_no_av(arena),
    };
}

static batt_m_batt_lang__checker_EffParamInfo batt_m_batt_lang__checker_fn_dummy_eff(batt_arena *arena) {
    return (batt_m_batt_lang__checker_EffParamInfo){
        .name = BATT_TEXT(""),
        .pos = _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__),
        .used = false,
    };
}

static batt_slice_i64 batt_m_batt_lang__checker_fn_append_i64(batt_arena *arena, batt_slice_i64 arr, int64_t v) {
    int64_t n = (int64_t)arr->len;
    batt_mut_slice_i64 out = _batt_new_slice_fill_i64(arena, INT64_C(0), batt_add_i64(n, INT64_C(1)), __FILE__, __LINE__);
    {
        batt_slice_i64 _batt_it_0 = arr;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            int64_t x = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_set_i64(out, i, x, __FILE__, __LINE__);
        }
    }
    _batt_mut_slice_set_i64(out, n, v, __FILE__, __LINE__);
    {
        batt_slice_i64 _batt_result = _batt_as_ro_slice_i64(_batt_mut_slice_sub_i64(arena, out, INT64_C(0), true, batt_add_i64(n, INT64_C(1)), __FILE__, __LINE__));
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((int64_t)_batt_result->len == batt_add_i64((int64_t)arr->len, INT64_C(1))), "ensures failed: append_i64");
#endif
        return _batt_result;
    }
}

static batt_slice_m_batt_lang__checker_OpInfo batt_m_batt_lang__checker_fn_append_op(batt_arena *arena, batt_slice_m_batt_lang__checker_OpInfo arr, batt_m_batt_lang__checker_OpInfo op) {
    int64_t n = (int64_t)arr->len;
    batt_mut_slice_m_batt_lang__checker_OpInfo out = _batt_new_slice_fill_m_batt_lang__checker_OpInfo(arena, op, batt_add_i64(n, INT64_C(1)), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_OpInfo _batt_it_0 = arr;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_OpInfo x = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_set_m_batt_lang__checker_OpInfo(out, i, x, __FILE__, __LINE__);
        }
    }
    _batt_mut_slice_set_m_batt_lang__checker_OpInfo(out, n, op, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_OpInfo _batt_result = _batt_as_ro_slice_m_batt_lang__checker_OpInfo(_batt_mut_slice_sub_m_batt_lang__checker_OpInfo(arena, out, INT64_C(0), true, batt_add_i64(n, INT64_C(1)), __FILE__, __LINE__));
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((int64_t)_batt_result->len == batt_add_i64((int64_t)arr->len, INT64_C(1))), "ensures failed: append_op");
#endif
        return _batt_result;
    }
}

static void batt_m_batt_lang__checker_Checker_fail(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_text msg) {
    if (!self->has_err) {
        self->has_err = true;
        self->err = batt_m_util__diag_make(arena, pos, msg);
    }
}

static int64_t batt_m_batt_lang__checker_Checker_add_type(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_NamedType nt) {
    int64_t id = self->type_cnt;
    if (id == (int64_t)(*(&self->types))->len) {
        int64_t nc = batt_mul_i64((int64_t)(*(&self->types))->len, INT64_C(2));
        batt_mut_slice_m_batt_lang__checker_NamedType next = _batt_new_slice_fill_m_batt_lang__checker_NamedType(arena, batt_m_batt_lang__checker_fn_dummy_named_type(arena), nc, __FILE__, __LINE__);
        {
            int64_t _batt_e_0 = id;
            for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
                _batt_mut_slice_set_m_batt_lang__checker_NamedType(next, i, _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, i, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->types = next;
    }
    _batt_mut_slice_set_m_batt_lang__checker_NamedType(self->types, id, (batt_m_batt_lang__checker_NamedType){
        .id = id,
        .name = nt.name,
        .module_name = nt.module_name,
        .cname = nt.cname,
        .slice_key = nt.slice_key,
        .kind = nt.kind,
        .is_opaque = nt.is_opaque,
        .is_sealed = nt.is_sealed,
        .base_id = nt.base_id,
        .assume = nt.assume,
        .has_refined_decl = nt.has_refined_decl,
        .refined_decl = nt.refined_decl,
        .fields = nt.fields,
        .enum_values = nt.enum_values,
        .variants = nt.variants,
        .ops = nt.ops,
        .fn_sig = nt.fn_sig,
    }, __FILE__, __LINE__);
    self->type_cnt = batt_add_i64(id, INT64_C(1));
    {
        int64_t _batt_result = id;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result < self->type_cnt)), "ensures failed: add_type");
#endif
        return _batt_result;
    }
}

static void batt_m_batt_lang__checker_Checker_add_platform_type_id(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid) {
    batt_m_util__list__T_i64_List_push(arena, self->platform_type_ids, tid);
}

static void batt_m_batt_lang__checker_Checker_add_main_type_id(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t tid) {
    batt_m_util__list__T_i64_List_push(arena, self->main_type_ids, tid);
}

static void batt_m_batt_lang__checker_Checker_add_entry(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_EntryInfo ei) {
    int64_t id = self->entry_cnt;
    if (id == (int64_t)(*(&self->entries))->len) {
        int64_t nc = batt_mul_i64((int64_t)(*(&self->entries))->len, INT64_C(2));
        batt_mut_slice_m_batt_lang__checker_EntryInfo next = _batt_new_slice_fill_m_batt_lang__checker_EntryInfo(arena, batt_m_batt_lang__checker_fn_dummy_entry_info(arena), nc, __FILE__, __LINE__);
        {
            int64_t _batt_e_0 = id;
            for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
                _batt_mut_slice_set_m_batt_lang__checker_EntryInfo(next, i, _batt_mut_slice_get_m_batt_lang__checker_EntryInfo(self->entries, i, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->entries = next;
    }
    _batt_mut_slice_set_m_batt_lang__checker_EntryInfo(self->entries, id, ei, __FILE__, __LINE__);
    self->entry_cnt = batt_add_i64(id, INT64_C(1));
}

static int64_t batt_m_batt_lang__checker_Checker_add_func(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_FuncInfo fi) {
    int64_t id = self->func_cnt;
    if (id == (int64_t)(*(&self->funcs))->len) {
        int64_t nc = batt_mul_i64((int64_t)(*(&self->funcs))->len, INT64_C(2));
        batt_mut_slice_m_batt_lang__checker_FuncInfo next = _batt_new_slice_fill_m_batt_lang__checker_FuncInfo(arena, batt_m_batt_lang__checker_fn_dummy_func_info(arena), nc, __FILE__, __LINE__);
        {
            int64_t _batt_e_0 = id;
            for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
                _batt_mut_slice_set_m_batt_lang__checker_FuncInfo(next, i, _batt_mut_slice_get_m_batt_lang__checker_FuncInfo(self->funcs, i, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->funcs = next;
    }
    _batt_mut_slice_set_m_batt_lang__checker_FuncInfo(self->funcs, id, (batt_m_batt_lang__checker_FuncInfo){
        .id = id,
        .module_name = fi.module_name,
        .recv_type_id = fi.recv_type_id,
        .recv_mutate = fi.recv_mutate,
        .name = fi.name,
        .cname = fi.cname,
        .decl = fi.decl,
        .has_header_decl = fi.has_header_decl,
        .header_decl = fi.header_decl,
        .sig = fi.sig,
        .is_entry = fi.is_entry,
        .is_public = fi.is_public,
        .entry_idx = fi.entry_idx,
        .blocked_by = fi.blocked_by,
    }, __FILE__, __LINE__);
    self->func_cnt = batt_add_i64(id, INT64_C(1));
    {
        int64_t _batt_result = id;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result < self->func_cnt)), "ensures failed: add_func");
#endif
        return _batt_result;
    }
}

static void batt_m_batt_lang__checker_Checker_add_main_func_id(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t fid) {
    batt_m_util__list__T_i64_List_push(arena, self->main_func_ids, fid);
}

static int64_t batt_m_batt_lang__checker_Checker_add_module(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_ModuleInfo mi) {
    int64_t id = self->mod_cnt;
    if (id == (int64_t)(*(&self->modules))->len) {
        int64_t nc = batt_mul_i64((int64_t)(*(&self->modules))->len, INT64_C(2));
        batt_mut_slice_m_batt_lang__checker_ModuleInfo next = _batt_new_slice_fill_m_batt_lang__checker_ModuleInfo(arena, batt_m_batt_lang__checker_fn_dummy_module_info(arena), nc, __FILE__, __LINE__);
        {
            int64_t _batt_e_0 = id;
            for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
                _batt_mut_slice_set_m_batt_lang__checker_ModuleInfo(next, i, _batt_mut_slice_get_m_batt_lang__checker_ModuleInfo(self->modules, i, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->modules = next;
    }
    _batt_mut_slice_set_m_batt_lang__checker_ModuleInfo(self->modules, id, mi, __FILE__, __LINE__);
    self->mod_cnt = batt_add_i64(id, INT64_C(1));
    {
        int64_t _batt_result = id;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result < self->mod_cnt)), "ensures failed: add_module");
#endif
        return _batt_result;
    }
}

static void batt_m_batt_lang__checker_Checker_add_op(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t owner_id, batt_m_batt_lang__checker_OpInfo op) {
    batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, owner_id, __FILE__, __LINE__);
    batt_slice_m_batt_lang__checker_OpInfo next_ops = batt_m_batt_lang__checker_fn_append_op(arena, nt.ops, op);
    _batt_mut_slice_set_m_batt_lang__checker_NamedType(self->types, owner_id, (batt_m_batt_lang__checker_NamedType){
        .id = nt.id,
        .name = nt.name,
        .module_name = nt.module_name,
        .cname = nt.cname,
        .slice_key = nt.slice_key,
        .kind = nt.kind,
        .is_opaque = nt.is_opaque,
        .is_sealed = nt.is_sealed,
        .base_id = nt.base_id,
        .assume = nt.assume,
        .has_refined_decl = nt.has_refined_decl,
        .refined_decl = nt.refined_decl,
        .fields = nt.fields,
        .enum_values = nt.enum_values,
        .variants = nt.variants,
        .ops = next_ops,
        .fn_sig = nt.fn_sig,
    }, __FILE__, __LINE__);
}

static int64_t batt_m_batt_lang__checker_Checker_intern_fn_type(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_ResolvedSig sig) {
    if (self->cur_mod_idx >= INT64_C(0)) {
        batt_m_batt_lang__checker_ModuleInfo mi = _batt_mut_slice_get_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, __FILE__, __LINE__);
        {
            batt_slice_i64 _batt_it_0 = mi.all_type_ids;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                int64_t tid = _batt_it_0->ptr[_batt_i_0];
                batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__);
                if ((nt.kind == batt_m_batt_lang__checker_TypeKind_FnShape) && batt_m_batt_lang__checker_fn_sig_equal(arena, nt.fn_sig, sig)) {
                    return tid;
                }
            }
        }
        int64_t seq = self->anon_type_seq;
        self->anon_type_seq = batt_add_i64(seq, INT64_C(1));
        batt_m_batt_lang__checker_NamedType nt_empty = batt_m_batt_lang__checker_fn_dummy_named_type(arena);
        batt_text cname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_m_"), mi.name, BATT_TEXT("_fn_"), batt_i64_to_text(arena, seq) }, 4);
        batt_text skey = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("m_"), mi.name, BATT_TEXT("_fn_"), batt_i64_to_text(arena, seq) }, 4);
        int64_t tid = _batt_call_fn_batt_m_batt_lang__checker_Checker_add_type(arena, self, (batt_m_batt_lang__checker_NamedType){
            .id = batt_neg_i64(INT64_C(1)),
            .name = BATT_TEXT("<fn>"),
            .module_name = mi.name,
            .cname = cname,
            .slice_key = skey,
            .kind = batt_m_batt_lang__checker_TypeKind_FnShape,
            .is_opaque = false,
            .is_sealed = false,
            .base_id = batt_neg_i64(INT64_C(1)),
            .assume = batt_m_batt_lang__checker_TypeAssume_None,
            .has_refined_decl = false,
            .refined_decl = nt_empty.refined_decl,
            .fields = nt_empty.fields,
            .enum_values = nt_empty.enum_values,
            .variants = nt_empty.variants,
            .ops = nt_empty.ops,
            .fn_sig = sig,
        }, __FILE__, __LINE__);
        _batt_mut_slice_set_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, (batt_m_batt_lang__checker_ModuleInfo){
            .name = mi.name,
            .mod_ast = mi.mod_ast,
            .pub_type_ids = mi.pub_type_ids,
            .all_type_ids = batt_m_batt_lang__checker_fn_append_i64(arena, mi.all_type_ids, tid),
            .pub_func_ids = mi.pub_func_ids,
            .all_func_ids = mi.all_func_ids,
        }, __FILE__, __LINE__);
        return tid;
    }
    {
        batt_opt_ptr_m_util__list__T_i64_Chunk _batt_m_1 = batt_m_util__list__T_i64_List_first_chunk(arena, self->main_type_ids);
        if (_batt_m_1.ok) {
            const batt_m_util__list__T_i64_Chunk *first = _batt_m_1.value;
            const batt_m_util__list__T_i64_Chunk *cur = first;
            while (true) {
                {
                    batt_slice_i64 _batt_it_2 = batt_m_util__list__T_i64_Chunk_items(arena, cur);
                    for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                        int64_t tid = _batt_it_2->ptr[_batt_i_2];
                        batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__);
                        if ((nt.kind == batt_m_batt_lang__checker_TypeKind_FnShape) && batt_m_batt_lang__checker_fn_sig_equal(arena, nt.fn_sig, sig)) {
                            return tid;
                        }
                    }
                }
                batt_opt_ptr_m_util__list__T_i64_Chunk _batt_m_3 = batt_m_util__list__T_i64_Chunk_next(arena, cur);
                if (!_batt_m_3.ok) {
                    break;
                }
                const batt_m_util__list__T_i64_Chunk *nxt = _batt_m_3.value;
                cur = nxt;
            }
        }
    }
    int64_t seq = self->anon_type_seq;
    self->anon_type_seq = batt_add_i64(seq, INT64_C(1));
    batt_m_batt_lang__checker_NamedType nt_empty = batt_m_batt_lang__checker_fn_dummy_named_type(arena);
    batt_text cname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_fn_"), batt_i64_to_text(arena, seq) }, 2);
    batt_text skey = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("fn_"), batt_i64_to_text(arena, seq) }, 2);
    int64_t tid = _batt_call_fn_batt_m_batt_lang__checker_Checker_add_type(arena, self, (batt_m_batt_lang__checker_NamedType){
        .id = batt_neg_i64(INT64_C(1)),
        .name = BATT_TEXT("<fn>"),
        .module_name = BATT_TEXT(""),
        .cname = cname,
        .slice_key = skey,
        .kind = batt_m_batt_lang__checker_TypeKind_FnShape,
        .is_opaque = false,
        .is_sealed = false,
        .base_id = batt_neg_i64(INT64_C(1)),
        .assume = batt_m_batt_lang__checker_TypeAssume_None,
        .has_refined_decl = false,
        .refined_decl = nt_empty.refined_decl,
        .fields = nt_empty.fields,
        .enum_values = nt_empty.enum_values,
        .variants = nt_empty.variants,
        .ops = nt_empty.ops,
        .fn_sig = sig,
    }, __FILE__, __LINE__);
    batt_m_batt_lang__checker_Checker_add_main_type_id(arena, self, tid);
    return tid;
}

static bool batt_m_batt_lang__checker_Checker_is_internal_type(batt_arena *, const batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_NamedType nt) {
    if ((self->cur_mod_idx < INT64_C(0)) || batt_text_is_empty(nt.module_name)) {
        return false;
    }
    return batt_text_eq(*(&_batt_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, __FILE__, __LINE__)->name), nt.module_name);
}

static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_module_by_name(batt_arena *, const batt_m_batt_lang__checker_Checker *self, batt_text name) {
    {
        int64_t _batt_e_0 = self->mod_cnt;
        for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
            if (batt_text_eq(*(&_batt_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, i, __FILE__, __LINE__)->name), name)) {
                return (batt_opt_i64){ .ok = true, .value = i };
            }
        }
    }
    return (batt_opt_i64){ .ok = false };
}

static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_use_alias(batt_arena *, const batt_m_batt_lang__checker_Checker *self, batt_text alias) {
    {
        batt_slice_m_batt_lang__checker_UseBinding _batt_it_0 = self->cur_uses;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_UseBinding u = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(u.alias, alias)) {
                return (batt_opt_i64){ .ok = true, .value = u.mod_idx };
            }
        }
    }
    return (batt_opt_i64){ .ok = false };
}

static void batt_m_batt_lang__checker_Checker_set_uses(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__ast_UseDecl uses) {
    self->cur_use_decls = uses;
    if (uses->len == 0) {
        batt_slice_m_batt_lang__checker_UseBinding empty = _batt_as_ro_slice_m_batt_lang__checker_UseBinding(_batt_new_slice_empty_m_batt_lang__checker_UseBinding(arena));
        self->cur_uses = empty;
        return;
    }
    batt_text owner_pkg = BATT_TEXT("");
    batt_slice_m_batt_lang__loader_TypeParamBind owner_binds = _batt_as_ro_slice_m_batt_lang__loader_TypeParamBind(_batt_new_slice_empty_m_batt_lang__loader_TypeParamBind(arena));
    if (self->cur_mod_idx >= INT64_C(0)) {
        owner_pkg = (&_batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, __FILE__, __LINE__)->mod_ast)->pkg_name;
        owner_binds = (&_batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, __FILE__, __LINE__)->mod_ast)->type_binds;
    }
    batt_mut_slice_m_batt_lang__checker_UseBinding out = _batt_new_slice_cap_m_batt_lang__checker_UseBinding(arena, (int64_t)uses->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_UseDecl _batt_it_0 = uses;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_UseDecl u = _batt_it_0->ptr[_batt_i_0];
            batt_opt_text _batt_m_1 = batt_m_batt_lang__loader_resolve_use_canon(arena, self->raw_mods, owner_pkg, uses, owner_binds, u);
            if (!_batt_m_1.ok) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined module '"), u.name, BATT_TEXT("'") }, 3));
                return;
            }
            batt_text canon = _batt_m_1.value;
            batt_opt_i64 _batt_m_2 = batt_m_batt_lang__checker_Checker_find_module_by_name(arena, self, canon);
            if (!_batt_m_2.ok) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined module '"), u.name, BATT_TEXT("'") }, 3));
                return;
            }
            int64_t mi = _batt_m_2.value;
            {
                batt_mut_slice_m_batt_lang__checker_UseBinding _batt_it_3 = out;
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                    batt_m_batt_lang__checker_UseBinding existing = _batt_it_3->ptr[_batt_i_3];
                    if (batt_text_eq(existing.alias, u.alias)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate use alias '"), u.alias, BATT_TEXT("'") }, 3));
                        return;
                    }
                }
            }
            _batt_mut_slice_push_m_batt_lang__checker_UseBinding(out, (batt_m_batt_lang__checker_UseBinding){ .alias = u.alias, .mod_idx = mi }, __FILE__, __LINE__);
        }
    }
    self->cur_uses = _batt_as_ro_slice_m_batt_lang__checker_UseBinding(out);
}

static batt_opt_i64 batt_m_batt_lang__checker_Checker_lookup_type_in_canon(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_text canon_mod, batt_text name) {
    if (!batt_text_is_empty(canon_mod)) {
        batt_opt_i64 _batt_m_0 = batt_m_batt_lang__checker_Checker_find_module_by_name(arena, self, canon_mod);
        if (!_batt_m_0.ok) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined module '"), canon_mod, BATT_TEXT("'") }, 3));
            return (batt_opt_i64){ .ok = false };
        }
        int64_t mi = _batt_m_0.value;
        batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_find_type_in_list(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, mi, __FILE__, __LINE__)->pub_type_ids, name);
        if (!_batt_m_1.ok) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined type '"), name, BATT_TEXT("' in module '"), canon_mod, BATT_TEXT("'") }, 5));
            return (batt_opt_i64){ .ok = false };
        }
        int64_t tid = _batt_m_1.value;
        return (batt_opt_i64){ .ok = true, .value = tid };
    }
    {
        batt_opt_i64 _batt_m_2 = batt_m_batt_lang__checker_Checker_find_builtin_type(arena, self, name);
        if (_batt_m_2.ok) {
            int64_t bi = _batt_m_2.value;
            return (batt_opt_i64){ .ok = true, .value = bi };
        }
    }
    {
        batt_opt_i64 _batt_m_3 = batt_m_batt_lang__checker_Checker_find_platform_type(arena, self, name);
        if (_batt_m_3.ok) {
            int64_t pi = _batt_m_3.value;
            return (batt_opt_i64){ .ok = true, .value = pi };
        }
    }
    batt_m_batt_lang__checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined type '"), name, BATT_TEXT("' in type argument") }, 3));
    return (batt_opt_i64){ .ok = false };
}

static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_type_in_list(batt_arena *, const batt_m_batt_lang__checker_Checker *self, batt_slice_i64 ids, batt_text name) {
    {
        batt_slice_i64 _batt_it_0 = ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t tid = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(*(&_batt_slice_ptr_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__)->name), name)) {
                return (batt_opt_i64){ .ok = true, .value = tid };
            }
        }
    }
    return (batt_opt_i64){ .ok = false };
}

static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_builtin_type(batt_arena *, const batt_m_batt_lang__checker_Checker *self, batt_text name) {
    if (batt_text_eq(name, BATT_TEXT("bool"))) {
        return (batt_opt_i64){ .ok = true, .value = self->bool_id };
    }
    if (batt_text_eq(name, BATT_TEXT("u8"))) {
        return (batt_opt_i64){ .ok = true, .value = self->u8_id };
    }
    if (batt_text_eq(name, BATT_TEXT("i64"))) {
        return (batt_opt_i64){ .ok = true, .value = self->i64_id };
    }
    if (batt_text_eq(name, BATT_TEXT("text"))) {
        return (batt_opt_i64){ .ok = true, .value = self->text_id };
    }
    return (batt_opt_i64){ .ok = false };
}

static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_effect_alias(batt_arena *, const batt_m_batt_lang__checker_Checker *self, batt_text alias) {
    {
        int64_t _batt_e_0 = self->eff_info_cnt;
        for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
            if (batt_text_eq(*(&_batt_slice_ptr_m_batt_lang__checker_EffectInfo(self->effects, i, __FILE__, __LINE__)->alias), alias)) {
                return (batt_opt_i64){ .ok = true, .value = i };
            }
        }
    }
    return (batt_opt_i64){ .ok = false };
}

static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_type_in_chunks(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, const batt_m_util__list__T_i64_List *ids, batt_text name) {
    batt_opt_ptr_m_util__list__T_i64_Chunk _batt_m_0 = batt_m_util__list__T_i64_List_first_chunk(arena, ids);
    if (!_batt_m_0.ok) {
        return (batt_opt_i64){ .ok = false };
    }
    const batt_m_util__list__T_i64_Chunk *cur = _batt_m_0.value;
    while (true) {
        {
            batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_find_type_in_list(arena, self, batt_m_util__list__T_i64_Chunk_items(arena, cur), name);
            if (_batt_m_1.ok) {
                int64_t tid = _batt_m_1.value;
                return (batt_opt_i64){ .ok = true, .value = tid };
            }
        }
        batt_opt_ptr_m_util__list__T_i64_Chunk _batt_m_2 = batt_m_util__list__T_i64_Chunk_next(arena, cur);
        if (!_batt_m_2.ok) {
            return (batt_opt_i64){ .ok = false };
        }
        const batt_m_util__list__T_i64_Chunk *nxt = _batt_m_2.value;
        cur = nxt;
    }
    return (batt_opt_i64){ .ok = false };
}

static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_platform_type(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_text name) {
    if (self->cur_eff_idx >= INT64_C(0)) {
        return batt_m_batt_lang__checker_Checker_find_type_in_list(arena, self, _batt_slice_ptr_m_batt_lang__checker_EffectInfo(self->effects, self->cur_eff_idx, __FILE__, __LINE__)->type_ids, name);
    }
    return batt_m_batt_lang__checker_Checker_find_type_in_chunks(arena, self, self->platform_type_ids, name);
}

static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_main_type(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_text name) {
    return batt_m_batt_lang__checker_Checker_find_type_in_chunks(arena, self, self->main_type_ids, name);
}

static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_local_declared_type(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_text name) {
    if (self->cur_mod_idx >= INT64_C(0)) {
        return batt_m_batt_lang__checker_Checker_find_type_in_list(arena, self, _batt_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, __FILE__, __LINE__)->all_type_ids, name);
    }
    batt_opt_i64 _batt_or_0 = batt_m_batt_lang__checker_Checker_find_main_type(arena, self, name);
    batt_opt_i64 _batt_orv_0;
    if (_batt_or_0.ok) {
        _batt_orv_0 = _batt_or_0;
    } else {
        _batt_orv_0 = batt_m_batt_lang__checker_Checker_find_platform_type(arena, self, name);
    }
    return _batt_orv_0;
}

static batt_opt_i64 batt_m_batt_lang__checker_Checker_lookup_type(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_text mod_alias, batt_text name) {
    if (!batt_text_is_empty(mod_alias)) {
        {
            batt_opt_i64 _batt_m_0 = batt_m_batt_lang__checker_Checker_find_use_alias(arena, self, mod_alias);
            if (_batt_m_0.ok) {
                int64_t mi = _batt_m_0.value;
                batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_find_type_in_list(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, mi, __FILE__, __LINE__)->pub_type_ids, name);
                if (!_batt_m_1.ok) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), _batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, mi, __FILE__, __LINE__)->name, BATT_TEXT("' has no public type '"), name, BATT_TEXT("'") }, 5));
                    return (batt_opt_i64){ .ok = false };
                }
                int64_t tid = _batt_m_1.value;
                return (batt_opt_i64){ .ok = true, .value = tid };
            }
        }
        if (self->cur_allow_platform) {
            {
                batt_opt_i64 _batt_m_2 = batt_m_batt_lang__checker_Checker_find_effect_alias(arena, self, mod_alias);
                if (_batt_m_2.ok) {
                    int64_t ei = _batt_m_2.value;
                    batt_opt_i64 _batt_m_3 = batt_m_batt_lang__checker_Checker_find_type_in_list(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_EffectInfo(self->effects, ei, __FILE__, __LINE__)->type_ids, name);
                    if (!_batt_m_3.ok) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("effect '"), mod_alias, BATT_TEXT("' has no type '"), name, BATT_TEXT("'") }, 5));
                        return (batt_opt_i64){ .ok = false };
                    }
                    int64_t tid = _batt_m_3.value;
                    return (batt_opt_i64){ .ok = true, .value = tid };
                }
            }
        }
        batt_m_batt_lang__checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined module or effect alias '"), mod_alias, BATT_TEXT("'") }, 3));
        return (batt_opt_i64){ .ok = false };
    }
    {
        batt_opt_i64 _batt_m_4 = batt_m_batt_lang__checker_Checker_find_builtin_type(arena, self, name);
        if (_batt_m_4.ok) {
            int64_t bt = _batt_m_4.value;
            return (batt_opt_i64){ .ok = true, .value = bt };
        }
    }
    if (self->cur_eff_idx >= INT64_C(0)) {
        batt_opt_i64 _batt_m_5 = batt_m_batt_lang__checker_Checker_find_type_in_list(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_EffectInfo(self->effects, self->cur_eff_idx, __FILE__, __LINE__)->type_ids, name);
        if (!_batt_m_5.ok) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined type '"), name, BATT_TEXT("'") }, 3));
            return (batt_opt_i64){ .ok = false };
        }
        int64_t et = _batt_m_5.value;
        return (batt_opt_i64){ .ok = true, .value = et };
    }
    if (self->cur_mod_idx >= INT64_C(0)) {
        {
            batt_opt_i64 _batt_m_6 = batt_m_batt_lang__checker_Checker_find_type_in_list(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, __FILE__, __LINE__)->all_type_ids, name);
            if (_batt_m_6.ok) {
                int64_t lt = _batt_m_6.value;
                return (batt_opt_i64){ .ok = true, .value = lt };
            }
        }
    } else {
        {
            batt_opt_i64 _batt_m_7 = batt_m_batt_lang__checker_Checker_find_main_type(arena, self, name);
            if (_batt_m_7.ok) {
                int64_t mt = _batt_m_7.value;
                return (batt_opt_i64){ .ok = true, .value = mt };
            }
        }
    }
    batt_m_batt_lang__checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined type '"), name, BATT_TEXT("'") }, 3));
    return (batt_opt_i64){ .ok = false };
}

static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_func_in_list(batt_arena *, const batt_m_batt_lang__checker_Checker *self, batt_slice_i64 ids, batt_text name) {
    {
        batt_slice_i64 _batt_it_0 = ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t fid = _batt_it_0->ptr[_batt_i_0];
            batt_m_batt_lang__checker_FuncInfo fi = _batt_slice_get_m_batt_lang__checker_FuncInfo(self->funcs, fid, __FILE__, __LINE__);
            if ((fi.recv_type_id < INT64_C(0)) && batt_text_eq(fi.name, name)) {
                return (batt_opt_i64){ .ok = true, .value = fid };
            }
        }
    }
    return (batt_opt_i64){ .ok = false };
}

static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_func_in_chunks(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, const batt_m_util__list__T_i64_List *ids, batt_text name) {
    batt_opt_ptr_m_util__list__T_i64_Chunk _batt_m_0 = batt_m_util__list__T_i64_List_first_chunk(arena, ids);
    if (!_batt_m_0.ok) {
        return (batt_opt_i64){ .ok = false };
    }
    const batt_m_util__list__T_i64_Chunk *cur = _batt_m_0.value;
    while (true) {
        {
            batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_find_func_in_list(arena, self, batt_m_util__list__T_i64_Chunk_items(arena, cur), name);
            if (_batt_m_1.ok) {
                int64_t fid = _batt_m_1.value;
                return (batt_opt_i64){ .ok = true, .value = fid };
            }
        }
        batt_opt_ptr_m_util__list__T_i64_Chunk _batt_m_2 = batt_m_util__list__T_i64_Chunk_next(arena, cur);
        if (!_batt_m_2.ok) {
            return (batt_opt_i64){ .ok = false };
        }
        const batt_m_util__list__T_i64_Chunk *nxt = _batt_m_2.value;
        cur = nxt;
    }
    return (batt_opt_i64){ .ok = false };
}

static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_cur_func(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_text name) {
    if (self->cur_mod_idx >= INT64_C(0)) {
        return batt_m_batt_lang__checker_Checker_find_func_in_list(arena, self, _batt_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, __FILE__, __LINE__)->all_func_ids, name);
    }
    return batt_m_batt_lang__checker_Checker_find_func_in_chunks(arena, self, self->main_func_ids, name);
}

static batt_opt_i64 batt_m_batt_lang__checker_Checker_find_entry(batt_arena *, const batt_m_batt_lang__checker_Checker *self, batt_text name) {
    {
        int64_t _batt_e_0 = self->entry_cnt;
        for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
            if (batt_text_eq(*(&(&_batt_slice_ptr_m_batt_lang__checker_EntryInfo(self->entries, i, __FILE__, __LINE__)->decl)->name), name)) {
                return (batt_opt_i64){ .ok = true, .value = i };
            }
        }
    }
    return (batt_opt_i64){ .ok = false };
}

static void batt_m_batt_lang__checker_Checker_push_scope(batt_arena *, batt_m_batt_lang__checker_Checker *self) {
    self->scope_level = batt_add_i64(self->scope_level, INT64_C(1));
#ifndef BATT_NO_CONTRACTS
    _BATT_CONTRACT((self->scope_level > INT64_C(0)), "ensures failed: push_scope");
#endif
}

static void batt_m_batt_lang__checker_Checker_pop_scope(batt_arena *, batt_m_batt_lang__checker_Checker *self) {
    while ((self->var_cnt > INT64_C(0)) && (_batt_mut_slice_ptr_m_batt_lang__checker_VarInfo(self->vars, batt_sub_i64(self->var_cnt, INT64_C(1)), __FILE__, __LINE__)->scope_level == self->scope_level)) {
        self->var_cnt = batt_sub_i64(self->var_cnt, INT64_C(1));
    }
    self->scope_level = batt_sub_i64(self->scope_level, INT64_C(1));
#ifndef BATT_NO_CONTRACTS
    _BATT_CONTRACT((self->scope_level >= INT64_C(0)), "ensures failed: pop_scope");
#endif
}

static batt_opt_i64 batt_m_batt_lang__checker_Checker_lookup_var(batt_arena *, const batt_m_batt_lang__checker_Checker *self, batt_text name) {
    int64_t i = batt_sub_i64(self->var_cnt, INT64_C(1));
    while (i >= INT64_C(0)) {
        if (batt_text_eq(*(&_batt_slice_ptr_m_batt_lang__checker_VarInfo(self->vars, i, __FILE__, __LINE__)->name), name)) {
            {
                int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
                _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result < self->var_cnt)), "ensures failed: lookup_var");
#endif
                return (batt_opt_i64){ .ok = true, .value = _batt_result };
            }
        }
        i = batt_sub_i64(i, INT64_C(1));
    }
    return (batt_opt_i64){ .ok = false };
}

static void batt_m_batt_lang__checker_Checker_declare_var(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_VarInfo info) {
    int64_t i = batt_sub_i64(self->var_cnt, INT64_C(1));
    while ((i >= INT64_C(0)) && (_batt_mut_slice_ptr_m_batt_lang__checker_VarInfo(self->vars, i, __FILE__, __LINE__)->scope_level == self->scope_level)) {
        if (batt_text_eq(*(&_batt_mut_slice_ptr_m_batt_lang__checker_VarInfo(self->vars, i, __FILE__, __LINE__)->name), info.name)) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("redeclaration of variable '"), info.name, BATT_TEXT("'") }, 3));
            return;
        }
        i = batt_sub_i64(i, INT64_C(1));
    }
    if (self->var_cnt == (int64_t)(*(&self->vars))->len) {
        int64_t nc = batt_mul_i64((int64_t)(*(&self->vars))->len, INT64_C(2));
        batt_mut_slice_m_batt_lang__checker_VarInfo next = _batt_new_slice_fill_m_batt_lang__checker_VarInfo(arena, batt_m_batt_lang__checker_fn_dummy_var(arena), nc, __FILE__, __LINE__);
        {
            int64_t _batt_e_0 = self->var_cnt;
            for (int64_t k = INT64_C(0); k < _batt_e_0; k++) {
                _batt_mut_slice_set_m_batt_lang__checker_VarInfo(next, k, _batt_mut_slice_get_m_batt_lang__checker_VarInfo(self->vars, k, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->vars = next;
    }
    _batt_mut_slice_set_m_batt_lang__checker_VarInfo(self->vars, self->var_cnt, (batt_m_batt_lang__checker_VarInfo){
        .name = info.name,
        .typ = info.typ,
        .is_mut = info.is_mut,
        .is_param = info.is_param,
        .ro_view = info.ro_view,
        .decl_depth = info.decl_depth,
        .val_depth = info.val_depth,
        .write_depth = info.write_depth,
        .scope_level = self->scope_level,
        .av = info.av,
    }, __FILE__, __LINE__);
    self->var_cnt = batt_add_i64(self->var_cnt, INT64_C(1));
}

static void batt_m_batt_lang__checker_Checker_add_eff_param(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_text name, batt_m_util__diag_Pos pos) {
    if (self->eff_cnt == (int64_t)(*(&self->eff_params))->len) {
        int64_t nc = batt_mul_i64((int64_t)(*(&self->eff_params))->len, INT64_C(2));
        batt_mut_slice_m_batt_lang__checker_EffParamInfo next = _batt_new_slice_fill_m_batt_lang__checker_EffParamInfo(arena, batt_m_batt_lang__checker_fn_dummy_eff(arena), nc, __FILE__, __LINE__);
        {
            int64_t _batt_e_0 = self->eff_cnt;
            for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
                _batt_mut_slice_set_m_batt_lang__checker_EffParamInfo(next, i, _batt_mut_slice_get_m_batt_lang__checker_EffParamInfo(self->eff_params, i, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->eff_params = next;
    }
    _batt_mut_slice_set_m_batt_lang__checker_EffParamInfo(self->eff_params, self->eff_cnt, (batt_m_batt_lang__checker_EffParamInfo){ .name = name, .pos = pos, .used = false }, __FILE__, __LINE__);
    self->eff_cnt = batt_add_i64(self->eff_cnt, INT64_C(1));
}

static void batt_m_batt_lang__checker_Checker_mark_eff_used(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *expr) {
    {
        const batt_m_batt_lang__ast_Expr *_batt_m_0 = expr;
        switch (_batt_m_0->tag) {
        case batt_m_batt_lang__ast_Expr_tag_Ident: {
            batt_m_batt_lang__ast_IdentExpr x = _batt_m_0->data.Ident;
            {
                int64_t _batt_e_1 = self->eff_cnt;
                for (int64_t i = INT64_C(0); i < _batt_e_1; i++) {
                    if (batt_text_eq(*(&_batt_mut_slice_ptr_m_batt_lang__checker_EffParamInfo(self->eff_params, i, __FILE__, __LINE__)->name), x.name)) {
                        batt_m_batt_lang__checker_EffParamInfo e = _batt_mut_slice_get_m_batt_lang__checker_EffParamInfo(self->eff_params, i, __FILE__, __LINE__);
                        _batt_mut_slice_set_m_batt_lang__checker_EffParamInfo(self->eff_params, i, (batt_m_batt_lang__checker_EffParamInfo){ .name = e.name, .pos = e.pos, .used = true }, __FILE__, __LINE__);
                        return;
                    }
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_Paren: {
            batt_m_batt_lang__ast_ParenExpr x = _batt_m_0->data.Paren;
            batt_m_batt_lang__checker_Checker_mark_eff_used(arena, self, x.expr);
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_Deref: {
            batt_m_batt_lang__ast_DerefExpr x = _batt_m_0->data.Deref;
            batt_m_batt_lang__checker_Checker_mark_eff_used(arena, self, x.expr);
            break;
        }
        default: {
            break;
        }
        }
    }
}

static batt_m_batt_lang__checker_Checker * batt_m_batt_lang__checker_fn_make_checker(batt_arena *arena) {
    batt_slice_m_batt_lang__checker_UseBinding empty_u = _batt_as_ro_slice_m_batt_lang__checker_UseBinding(_batt_new_slice_empty_m_batt_lang__checker_UseBinding(arena));
    batt_m_batt_lang__checker_Checker *c = _batt_new_m_batt_lang__checker_Checker(arena, (batt_m_batt_lang__checker_Checker){
        .types = _batt_new_slice_fill_m_batt_lang__checker_NamedType(arena, batt_m_batt_lang__checker_fn_dummy_named_type(arena), INT64_C(64), __FILE__, __LINE__),
        .type_cnt = INT64_C(0),
        .platform_type_ids = _batt_new_m_util__list__T_i64_List(arena, batt_m_util__list__T_i64_make(arena)),
        .main_type_ids = _batt_new_m_util__list__T_i64_List(arena, batt_m_util__list__T_i64_make(arena)),
        .effects = _batt_new_slice_fill_m_batt_lang__checker_EffectInfo(arena, batt_m_batt_lang__checker_fn_dummy_effect_info(arena), INT64_C(16), __FILE__, __LINE__),
        .eff_info_cnt = INT64_C(0),
        .modules = _batt_new_slice_fill_m_batt_lang__checker_ModuleInfo(arena, batt_m_batt_lang__checker_fn_dummy_module_info(arena), INT64_C(16), __FILE__, __LINE__),
        .mod_cnt = INT64_C(0),
        .raw_mods = _batt_as_ro_slice_m_batt_lang__loader_Module(_batt_new_slice_empty_m_batt_lang__loader_Module(arena)),
        .entries = _batt_new_slice_fill_m_batt_lang__checker_EntryInfo(arena, batt_m_batt_lang__checker_fn_dummy_entry_info(arena), INT64_C(8), __FILE__, __LINE__),
        .entry_cnt = INT64_C(0),
        .funcs = _batt_new_slice_fill_m_batt_lang__checker_FuncInfo(arena, batt_m_batt_lang__checker_fn_dummy_func_info(arena), INT64_C(64), __FILE__, __LINE__),
        .func_cnt = INT64_C(0),
        .main_func_ids = _batt_new_m_util__list__T_i64_List(arena, batt_m_util__list__T_i64_make(arena)),
        .tests = _batt_new_slice_fill_m_batt_lang__checker_TestInfo(arena, batt_m_batt_lang__checker_fn_dummy_test_info(arena), INT64_C(16), __FILE__, __LINE__),
        .test_cnt = INT64_C(0),
        .cur_in_test_file = false,
        .func_has_assert = _batt_new_slice_fill_bool(arena, false, INT64_C(64), __FILE__, __LINE__),
        .test_call_edges = _batt_new_slice_fill_m_batt_lang__checker_TestCallEdge(arena, (batt_m_batt_lang__checker_TestCallEdge){ .caller = INT64_C(0), .callee = INT64_C(0) }, INT64_C(32), __FILE__, __LINE__),
        .test_edge_cnt = INT64_C(0),
        .bool_id = batt_neg_i64(INT64_C(1)),
        .u8_id = batt_neg_i64(INT64_C(1)),
        .i64_id = batt_neg_i64(INT64_C(1)),
        .text_id = batt_neg_i64(INT64_C(1)),
        .cur_eff_idx = batt_neg_i64(INT64_C(1)),
        .cur_mod_idx = batt_neg_i64(INT64_C(1)),
        .cur_in_header = false,
        .cur_uses = empty_u,
        .cur_use_decls = _batt_as_ro_slice_m_batt_lang__ast_UseDecl(_batt_new_slice_empty_m_batt_lang__ast_UseDecl(arena)),
        .an_on = false,
        .an_reach = true,
        .an_origin_cnt = INT64_C(0),
        .an_self_origin = batt_neg_i64(INT64_C(1)),
        .an_used = _batt_new_slice_empty_bool(arena),
        .an_contents = _batt_new_slice_empty_m_batt_lang__checker_AProv(arena),
        .an_sites = _batt_new_slice_empty_m_batt_lang__checker_ASite(arena),
        .an_param_origin = _batt_as_ro_slice_i64(_batt_new_slice_empty_i64(arena)),
        .an_self_pass = _batt_new_slice_empty_m_batt_lang__checker_AProv(arena),
        .an_generic = _batt_new_slice_empty_m_batt_lang__checker_AHash(arena),
        .an_loops = _batt_new_slice_empty_m_batt_lang__checker_ALoop(arena),
        .an_loop_cnt = INT64_C(0),
        .defer_sig_hash = false,
        .cur_allow_platform = true,
        .cur_func_id = batt_neg_i64(INT64_C(1)),
        .has_method_self = false,
        .cur_method_self = batt_m_batt_lang__checker_fn_void_type(arena),
        .in_anon_fn = false,
        .anon_sig = batt_m_batt_lang__checker_fn_dummy_sig(arena),
        .anon_type_seq = INT64_C(0),
        .vars = _batt_new_slice_fill_m_batt_lang__checker_VarInfo(arena, batt_m_batt_lang__checker_fn_dummy_var(arena), INT64_C(64), __FILE__, __LINE__),
        .var_cnt = INT64_C(0),
        .scope_level = INT64_C(0),
        .eff_params = _batt_new_slice_fill_m_batt_lang__checker_EffParamInfo(arena, batt_m_batt_lang__checker_fn_dummy_eff(arena), INT64_C(8), __FILE__, __LINE__),
        .eff_cnt = INT64_C(0),
        .loop_depth = INT64_C(0),
        .arena_depth = INT64_C(0),
        .in_contract = false,
        .allow_result = false,
        .allow_self = false,
        .has_contract_ret = false,
        .contract_ret = batt_m_batt_lang__checker_fn_void_type(arena),
        .self_type = batt_m_batt_lang__checker_fn_void_type(arena),
        .has_err = false,
        .err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("")),
    });
    batt_m_batt_lang__checker_NamedType nt_empty = batt_m_batt_lang__checker_fn_dummy_named_type(arena);
    int64_t bid = _batt_call_fn_batt_m_batt_lang__checker_Checker_add_type(arena, c, (batt_m_batt_lang__checker_NamedType){
        .id = batt_neg_i64(INT64_C(1)),
        .name = BATT_TEXT("bool"),
        .module_name = BATT_TEXT(""),
        .cname = BATT_TEXT("bool"),
        .slice_key = BATT_TEXT("bool"),
        .kind = batt_m_batt_lang__checker_TypeKind_Bool,
        .is_opaque = false,
        .is_sealed = false,
        .base_id = batt_neg_i64(INT64_C(1)),
        .assume = batt_m_batt_lang__checker_TypeAssume_None,
        .has_refined_decl = false,
        .refined_decl = nt_empty.refined_decl,
        .fields = nt_empty.fields,
        .enum_values = nt_empty.enum_values,
        .variants = nt_empty.variants,
        .ops = nt_empty.ops,
        .fn_sig = nt_empty.fn_sig,
    }, __FILE__, __LINE__);
    int64_t u8id = _batt_call_fn_batt_m_batt_lang__checker_Checker_add_type(arena, c, (batt_m_batt_lang__checker_NamedType){
        .id = batt_neg_i64(INT64_C(1)),
        .name = BATT_TEXT("u8"),
        .module_name = BATT_TEXT(""),
        .cname = BATT_TEXT("uint8_t"),
        .slice_key = BATT_TEXT("u8"),
        .kind = batt_m_batt_lang__checker_TypeKind_U8,
        .is_opaque = false,
        .is_sealed = false,
        .base_id = batt_neg_i64(INT64_C(1)),
        .assume = batt_m_batt_lang__checker_TypeAssume_None,
        .has_refined_decl = false,
        .refined_decl = nt_empty.refined_decl,
        .fields = nt_empty.fields,
        .enum_values = nt_empty.enum_values,
        .variants = nt_empty.variants,
        .ops = nt_empty.ops,
        .fn_sig = nt_empty.fn_sig,
    }, __FILE__, __LINE__);
    int64_t i64id = _batt_call_fn_batt_m_batt_lang__checker_Checker_add_type(arena, c, (batt_m_batt_lang__checker_NamedType){
        .id = batt_neg_i64(INT64_C(1)),
        .name = BATT_TEXT("i64"),
        .module_name = BATT_TEXT(""),
        .cname = BATT_TEXT("int64_t"),
        .slice_key = BATT_TEXT("i64"),
        .kind = batt_m_batt_lang__checker_TypeKind_I64,
        .is_opaque = false,
        .is_sealed = false,
        .base_id = batt_neg_i64(INT64_C(1)),
        .assume = batt_m_batt_lang__checker_TypeAssume_None,
        .has_refined_decl = false,
        .refined_decl = nt_empty.refined_decl,
        .fields = nt_empty.fields,
        .enum_values = nt_empty.enum_values,
        .variants = nt_empty.variants,
        .ops = nt_empty.ops,
        .fn_sig = nt_empty.fn_sig,
    }, __FILE__, __LINE__);
    int64_t tid = _batt_call_fn_batt_m_batt_lang__checker_Checker_add_type(arena, c, (batt_m_batt_lang__checker_NamedType){
        .id = batt_neg_i64(INT64_C(1)),
        .name = BATT_TEXT("text"),
        .module_name = BATT_TEXT(""),
        .cname = BATT_TEXT("batt_text"),
        .slice_key = BATT_TEXT("text"),
        .kind = batt_m_batt_lang__checker_TypeKind_Text,
        .is_opaque = false,
        .is_sealed = false,
        .base_id = batt_neg_i64(INT64_C(1)),
        .assume = batt_m_batt_lang__checker_TypeAssume_None,
        .has_refined_decl = false,
        .refined_decl = nt_empty.refined_decl,
        .fields = nt_empty.fields,
        .enum_values = nt_empty.enum_values,
        .variants = nt_empty.variants,
        .ops = nt_empty.ops,
        .fn_sig = nt_empty.fn_sig,
    }, __FILE__, __LINE__);
    c->bool_id = bid;
    c->u8_id = u8id;
    c->i64_id = i64id;
    c->text_id = tid;
    batt_slice_m_batt_lang__checker_Type empty_p = _batt_as_ro_slice_m_batt_lang__checker_Type(_batt_new_slice_empty_m_batt_lang__checker_Type(arena));
    batt_slice_m_batt_lang__checker_Type text_p = _batt_as_ro_slice_m_batt_lang__checker_Type(_batt_new_slice_copy_m_batt_lang__checker_Type(arena, (const batt_m_batt_lang__checker_Type[]){ batt_m_batt_lang__checker_fn_value_type(arena, tid) }, 1));
    batt_slice_m_batt_lang__checker_Type i64_p = _batt_as_ro_slice_m_batt_lang__checker_Type(_batt_new_slice_copy_m_batt_lang__checker_Type(arena, (const batt_m_batt_lang__checker_Type[]){ batt_m_batt_lang__checker_fn_value_type(arena, i64id) }, 1));
    batt_slice_m_batt_lang__checker_Type u8_p = _batt_as_ro_slice_m_batt_lang__checker_Type(_batt_new_slice_copy_m_batt_lang__checker_Type(arena, (const batt_m_batt_lang__checker_Type[]){ batt_m_batt_lang__checker_fn_value_type(arena, u8id) }, 1));
    batt_slice_bool no_hash = _batt_as_ro_slice_bool(_batt_new_slice_empty_bool(arena));
    batt_slice_bool one_hash = _batt_as_ro_slice_bool(_batt_new_slice_copy_bool(arena, (const bool[]){ false }, 1));
    batt_m_batt_lang__ast_OperationDecl dop = batt_m_batt_lang__checker_fn_dummy_op_decl(arena);
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, c, bid, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = true,
        .needs_arena = false,
        .has_decl = false,
        .decl = dop,
        .func_id = batt_neg_i64(INT64_C(1)),
        .owner_id = bid,
        .mutate = false,
        .name = BATT_TEXT("to_text"),
        .sig = (batt_m_batt_lang__checker_ResolvedSig){
            .has_semi = false,
            .effect_params = empty_p,
            .pure_params = empty_p,
            .pure_hash = no_hash,
            .hash_dropped = no_hash,
            .has_return = true,
            .can_be_none = false,
            .return_type = batt_m_batt_lang__checker_fn_value_type(arena, tid),
        },
    }, __FILE__, __LINE__);
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, c, u8id, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = true,
        .needs_arena = false,
        .has_decl = false,
        .decl = dop,
        .func_id = batt_neg_i64(INT64_C(1)),
        .owner_id = u8id,
        .mutate = false,
        .name = BATT_TEXT("to_i64"),
        .sig = (batt_m_batt_lang__checker_ResolvedSig){
            .has_semi = false,
            .effect_params = empty_p,
            .pure_params = empty_p,
            .pure_hash = no_hash,
            .hash_dropped = no_hash,
            .has_return = true,
            .can_be_none = false,
            .return_type = batt_m_batt_lang__checker_fn_value_type(arena, i64id),
        },
    }, __FILE__, __LINE__);
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, c, u8id, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = true,
        .needs_arena = true,
        .has_decl = false,
        .decl = dop,
        .func_id = batt_neg_i64(INT64_C(1)),
        .owner_id = u8id,
        .mutate = false,
        .name = BATT_TEXT("to_text"),
        .sig = (batt_m_batt_lang__checker_ResolvedSig){
            .has_semi = false,
            .effect_params = empty_p,
            .pure_params = empty_p,
            .pure_hash = no_hash,
            .hash_dropped = no_hash,
            .has_return = true,
            .can_be_none = false,
            .return_type = batt_m_batt_lang__checker_fn_value_type(arena, tid),
        },
    }, __FILE__, __LINE__);
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, c, i64id, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = true,
        .needs_arena = false,
        .has_decl = false,
        .decl = dop,
        .func_id = batt_neg_i64(INT64_C(1)),
        .owner_id = i64id,
        .mutate = false,
        .name = BATT_TEXT("to_u8"),
        .sig = (batt_m_batt_lang__checker_ResolvedSig){
            .has_semi = false,
            .effect_params = empty_p,
            .pure_params = empty_p,
            .pure_hash = no_hash,
            .hash_dropped = no_hash,
            .has_return = true,
            .can_be_none = false,
            .return_type = batt_m_batt_lang__checker_fn_value_type(arena, u8id),
        },
    }, __FILE__, __LINE__);
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, c, i64id, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = true,
        .needs_arena = true,
        .has_decl = false,
        .decl = dop,
        .func_id = batt_neg_i64(INT64_C(1)),
        .owner_id = i64id,
        .mutate = false,
        .name = BATT_TEXT("to_text"),
        .sig = (batt_m_batt_lang__checker_ResolvedSig){
            .has_semi = false,
            .effect_params = empty_p,
            .pure_params = empty_p,
            .pure_hash = no_hash,
            .hash_dropped = no_hash,
            .has_return = true,
            .can_be_none = false,
            .return_type = batt_m_batt_lang__checker_fn_value_type(arena, tid),
        },
    }, __FILE__, __LINE__);
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, c, tid, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = true,
        .needs_arena = false,
        .has_decl = false,
        .decl = dop,
        .func_id = batt_neg_i64(INT64_C(1)),
        .owner_id = tid,
        .mutate = false,
        .name = BATT_TEXT("to_text"),
        .sig = (batt_m_batt_lang__checker_ResolvedSig){
            .has_semi = false,
            .effect_params = empty_p,
            .pure_params = empty_p,
            .pure_hash = no_hash,
            .hash_dropped = no_hash,
            .has_return = true,
            .can_be_none = false,
            .return_type = batt_m_batt_lang__checker_fn_value_type(arena, tid),
        },
    }, __FILE__, __LINE__);
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, c, tid, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = true,
        .needs_arena = false,
        .has_decl = false,
        .decl = dop,
        .func_id = batt_neg_i64(INT64_C(1)),
        .owner_id = tid,
        .mutate = false,
        .name = BATT_TEXT("len"),
        .sig = (batt_m_batt_lang__checker_ResolvedSig){
            .has_semi = false,
            .effect_params = empty_p,
            .pure_params = empty_p,
            .pure_hash = no_hash,
            .hash_dropped = no_hash,
            .has_return = true,
            .can_be_none = false,
            .return_type = batt_m_batt_lang__checker_fn_value_type(arena, i64id),
        },
    }, __FILE__, __LINE__);
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, c, tid, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = true,
        .needs_arena = false,
        .has_decl = false,
        .decl = dop,
        .func_id = batt_neg_i64(INT64_C(1)),
        .owner_id = tid,
        .mutate = false,
        .name = BATT_TEXT("is_empty"),
        .sig = (batt_m_batt_lang__checker_ResolvedSig){
            .has_semi = false,
            .effect_params = empty_p,
            .pure_params = empty_p,
            .pure_hash = no_hash,
            .hash_dropped = no_hash,
            .has_return = true,
            .can_be_none = false,
            .return_type = batt_m_batt_lang__checker_fn_value_type(arena, bid),
        },
    }, __FILE__, __LINE__);
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, c, tid, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = true,
        .needs_arena = false,
        .has_decl = false,
        .decl = dop,
        .func_id = batt_neg_i64(INT64_C(1)),
        .owner_id = tid,
        .mutate = false,
        .name = BATT_TEXT("byte"),
        .sig = (batt_m_batt_lang__checker_ResolvedSig){
            .has_semi = false,
            .effect_params = empty_p,
            .pure_params = i64_p,
            .pure_hash = one_hash,
            .hash_dropped = one_hash,
            .has_return = true,
            .can_be_none = false,
            .return_type = batt_m_batt_lang__checker_fn_value_type(arena, u8id),
        },
    }, __FILE__, __LINE__);
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, c, tid, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = true,
        .needs_arena = false,
        .has_decl = false,
        .decl = dop,
        .func_id = batt_neg_i64(INT64_C(1)),
        .owner_id = tid,
        .mutate = false,
        .name = BATT_TEXT("eq"),
        .sig = (batt_m_batt_lang__checker_ResolvedSig){
            .has_semi = false,
            .effect_params = empty_p,
            .pure_params = text_p,
            .pure_hash = one_hash,
            .hash_dropped = one_hash,
            .has_return = true,
            .can_be_none = false,
            .return_type = batt_m_batt_lang__checker_fn_value_type(arena, bid),
        },
    }, __FILE__, __LINE__);
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, c, tid, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = true,
        .needs_arena = false,
        .has_decl = false,
        .decl = dop,
        .func_id = batt_neg_i64(INT64_C(1)),
        .owner_id = tid,
        .mutate = false,
        .name = BATT_TEXT("starts_with"),
        .sig = (batt_m_batt_lang__checker_ResolvedSig){
            .has_semi = false,
            .effect_params = empty_p,
            .pure_params = text_p,
            .pure_hash = one_hash,
            .hash_dropped = one_hash,
            .has_return = true,
            .can_be_none = false,
            .return_type = batt_m_batt_lang__checker_fn_value_type(arena, bid),
        },
    }, __FILE__, __LINE__);
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, c, tid, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = true,
        .needs_arena = false,
        .has_decl = false,
        .decl = dop,
        .func_id = batt_neg_i64(INT64_C(1)),
        .owner_id = tid,
        .mutate = false,
        .name = BATT_TEXT("ends_with"),
        .sig = (batt_m_batt_lang__checker_ResolvedSig){
            .has_semi = false,
            .effect_params = empty_p,
            .pure_params = text_p,
            .pure_hash = one_hash,
            .hash_dropped = one_hash,
            .has_return = true,
            .can_be_none = false,
            .return_type = batt_m_batt_lang__checker_fn_value_type(arena, bid),
        },
    }, __FILE__, __LINE__);
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, c, tid, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = true,
        .needs_arena = false,
        .has_decl = false,
        .decl = dop,
        .func_id = batt_neg_i64(INT64_C(1)),
        .owner_id = tid,
        .mutate = false,
        .name = BATT_TEXT("contains"),
        .sig = (batt_m_batt_lang__checker_ResolvedSig){
            .has_semi = false,
            .effect_params = empty_p,
            .pure_params = text_p,
            .pure_hash = one_hash,
            .hash_dropped = one_hash,
            .has_return = true,
            .can_be_none = false,
            .return_type = batt_m_batt_lang__checker_fn_value_type(arena, bid),
        },
    }, __FILE__, __LINE__);
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, c, tid, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = true,
        .needs_arena = false,
        .has_decl = false,
        .decl = dop,
        .func_id = batt_neg_i64(INT64_C(1)),
        .owner_id = tid,
        .mutate = false,
        .name = BATT_TEXT("index_of"),
        .sig = (batt_m_batt_lang__checker_ResolvedSig){
            .has_semi = false,
            .effect_params = empty_p,
            .pure_params = text_p,
            .pure_hash = one_hash,
            .hash_dropped = one_hash,
            .has_return = true,
            .can_be_none = true,
            .return_type = batt_m_batt_lang__checker_fn_value_type(arena, i64id),
        },
    }, __FILE__, __LINE__);
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, c, tid, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = true,
        .needs_arena = false,
        .has_decl = false,
        .decl = dop,
        .func_id = batt_neg_i64(INT64_C(1)),
        .owner_id = tid,
        .mutate = false,
        .name = BATT_TEXT("last_index_of"),
        .sig = (batt_m_batt_lang__checker_ResolvedSig){
            .has_semi = false,
            .effect_params = empty_p,
            .pure_params = text_p,
            .pure_hash = one_hash,
            .hash_dropped = one_hash,
            .has_return = true,
            .can_be_none = true,
            .return_type = batt_m_batt_lang__checker_fn_value_type(arena, i64id),
        },
    }, __FILE__, __LINE__);
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, c, tid, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = true,
        .needs_arena = false,
        .has_decl = false,
        .decl = dop,
        .func_id = batt_neg_i64(INT64_C(1)),
        .owner_id = tid,
        .mutate = false,
        .name = BATT_TEXT("index_byte"),
        .sig = (batt_m_batt_lang__checker_ResolvedSig){
            .has_semi = false,
            .effect_params = empty_p,
            .pure_params = u8_p,
            .pure_hash = one_hash,
            .hash_dropped = one_hash,
            .has_return = true,
            .can_be_none = true,
            .return_type = batt_m_batt_lang__checker_fn_value_type(arena, i64id),
        },
    }, __FILE__, __LINE__);
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, c, tid, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = true,
        .needs_arena = false,
        .has_decl = false,
        .decl = dop,
        .func_id = batt_neg_i64(INT64_C(1)),
        .owner_id = tid,
        .mutate = false,
        .name = BATT_TEXT("last_index_byte"),
        .sig = (batt_m_batt_lang__checker_ResolvedSig){
            .has_semi = false,
            .effect_params = empty_p,
            .pure_params = u8_p,
            .pure_hash = one_hash,
            .hash_dropped = one_hash,
            .has_return = true,
            .can_be_none = true,
            .return_type = batt_m_batt_lang__checker_fn_value_type(arena, i64id),
        },
    }, __FILE__, __LINE__);
    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_op(arena, c, tid, (batt_m_batt_lang__checker_OpInfo){
        .is_builtin = true,
        .needs_arena = true,
        .has_decl = false,
        .decl = dop,
        .func_id = batt_neg_i64(INT64_C(1)),
        .owner_id = tid,
        .mutate = false,
        .name = BATT_TEXT("concat"),
        .sig = (batt_m_batt_lang__checker_ResolvedSig){
            .has_semi = false,
            .effect_params = empty_p,
            .pure_params = text_p,
            .pure_hash = one_hash,
            .hash_dropped = one_hash,
            .has_return = true,
            .can_be_none = false,
            .return_type = batt_m_batt_lang__checker_fn_value_type(arena, tid),
        },
    }, __FILE__, __LINE__);
    {
        batt_m_batt_lang__checker_Checker *_batt_result = c;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((((_batt_result->bool_id == INT64_C(0)) && (_batt_result->u8_id == INT64_C(1))) && (_batt_result->i64_id == INT64_C(2))) && (_batt_result->text_id == INT64_C(3))), "ensures failed: make_checker");
#endif
        return _batt_result;
    }
}

static batt_text batt_m_batt_lang__checker_fn_check_case_text(batt_arena *arena, batt_m_batt_lang__loader_Module m) {
    batt_text out = BATT_TEXT("");
    {
        batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_0 = m.type_binds;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__loader_TypeParamBind b = _batt_it_0->ptr[_batt_i_0];
            batt_text kind = BATT_TEXT("unmut");
            if (b.assume == batt_m_batt_lang__loader_Assume_Mut) {
                kind = BATT_TEXT("holding mutable references");
            }
            if (i > INT64_C(0)) {
                out = batt_text_join(arena, (const batt_text[]){ out, BATT_TEXT(", ") }, 2);
            }
            out = batt_text_join(arena, (const batt_text[]){ out, b.param_name, BATT_TEXT(" "), kind }, 4);
        }
    }
    return out;
}

static bool batt_m_batt_lang__checker_Checker_param_ro_view(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_ResolvedSig sig, int64_t j) {
    if ((j >= (int64_t)sig.pure_hash->len) || _batt_slice_get_bool(sig.pure_hash, j, __FILE__, __LINE__)) {
        return false;
    }
    batt_m_batt_lang__checker_Type t = _batt_slice_get_m_batt_lang__checker_Type(sig.pure_params, j, __FILE__, __LINE__);
    if (t.is_ptr || t.is_slice) {
        return false;
    }
    return batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__), t);
}

static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_fn_empty_expr_res(batt_arena *arena) {
    return (batt_m_batt_lang__checker_ExprRes){
        .typ = batt_m_batt_lang__checker_fn_void_type(arena),
        .is_mut = false,
        .depth = INT64_C(0),
        .write_depth = INT64_C(0),
        .is_opt = false,
        .av = batt_m_batt_lang__checker_fn_no_av(arena),
    };
}

static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_fn_expr_res(batt_arena *arena, batt_m_batt_lang__checker_Type typ, bool is_mut, int64_t depth) {
    return (batt_m_batt_lang__checker_ExprRes){
        .typ = typ,
        .is_mut = is_mut,
        .depth = depth,
        .write_depth = depth,
        .is_opt = false,
        .av = batt_m_batt_lang__checker_fn_no_av(arena),
    };
}

static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_fn_expr_res_wd(batt_arena *arena, batt_m_batt_lang__checker_Type typ, bool is_mut, int64_t depth, int64_t write_depth) {
    return (batt_m_batt_lang__checker_ExprRes){
        .typ = typ,
        .is_mut = is_mut,
        .depth = depth,
        .write_depth = write_depth,
        .is_opt = false,
        .av = batt_m_batt_lang__checker_fn_no_av(arena),
    };
}

static bool batt_m_batt_lang__checker_Checker_is_place_expr(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *expr) {
    {
        const batt_m_batt_lang__ast_Expr *_batt_m_0 = expr;
        switch (_batt_m_0->tag) {
        case batt_m_batt_lang__ast_Expr_tag_Ident: {
            batt_m_batt_lang__ast_IdentExpr id = _batt_m_0->data.Ident;
            {
                batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_lookup_var(arena, self, id.name);
                if (_batt_m_1.ok) {
                    int64_t vi = _batt_m_1.value;
                    return _batt_slice_ptr_m_batt_lang__checker_VarInfo(self->vars, vi, __FILE__, __LINE__)->ro_view;
                }
            }
            return false;
        }
        case batt_m_batt_lang__ast_Expr_tag_Deref:
        case batt_m_batt_lang__ast_Expr_tag_Index: {
            return true;
        }
        case batt_m_batt_lang__ast_Expr_tag_Selector: {
            batt_m_batt_lang__ast_SelectorExpr s = _batt_m_0->data.Selector;
            if (s.arrow) {
                return true;
            }
            return batt_m_batt_lang__checker_Checker_is_place_expr(arena, self, s.x);
        }
        case batt_m_batt_lang__ast_Expr_tag_Paren: {
            batt_m_batt_lang__ast_ParenExpr p = _batt_m_0->data.Paren;
            return batt_m_batt_lang__checker_Checker_is_place_expr(arena, self, p.expr);
        }
        default: {
            return false;
        }
        }
    }
}

static bool batt_m_batt_lang__checker_Checker_in_generic_module(batt_arena *, const batt_m_batt_lang__checker_Checker *self) {
    if (self->cur_mod_idx < INT64_C(0)) {
        return false;
    }
    return !((*(&(&_batt_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, __FILE__, __LINE__)->mod_ast)->type_binds))->len == 0);
}

static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_expr_or_arena_place(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *expr, bool is_arena) {
    if (is_arena) {
        return batt_m_batt_lang__checker_Checker_check_arena_place(arena, self, expr);
    }
    return batt_m_batt_lang__checker_Checker_check_expr(arena, self, expr);
}

static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_arena_place(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *expr) {
    {
        const batt_m_batt_lang__ast_Expr *_batt_m_0 = expr;
        switch (_batt_m_0->tag) {
        case batt_m_batt_lang__ast_Expr_tag_Ident: {
            batt_m_batt_lang__ast_IdentExpr id = _batt_m_0->data.Ident;
            batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_lookup_var(arena, self, id.name);
            if (!_batt_m_1.ok) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, id.pos, BATT_TEXT("expected arena-backed place"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            int64_t vi = _batt_m_1.value;
            batt_m_batt_lang__checker_VarInfo v = _batt_mut_slice_get_m_batt_lang__checker_VarInfo(self->vars, vi, __FILE__, __LINE__);
            return batt_m_batt_lang__checker_fn_expr_res_wd(arena, v.typ, false, v.val_depth, v.write_depth);
        }
        case batt_m_batt_lang__ast_Expr_tag_Paren: {
            batt_m_batt_lang__ast_ParenExpr e = _batt_m_0->data.Paren;
            return batt_m_batt_lang__checker_Checker_check_arena_place(arena, self, e.expr);
        }
        case batt_m_batt_lang__ast_Expr_tag_Deref: {
            batt_m_batt_lang__ast_DerefExpr e = _batt_m_0->data.Deref;
            batt_m_batt_lang__checker_ExprRes r = batt_m_batt_lang__checker_Checker_check_expr(arena, self, e.expr);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (!r.typ.is_ptr) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("cannot dereference non-pointer type"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            int64_t du = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), r.typ.type_id, __FILE__, __LINE__);
            if (_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, du, __FILE__, __LINE__)->is_opaque && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, du, __FILE__, __LINE__))) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot dereference pointer to opaque type '"), _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, du, __FILE__, __LINE__)->name, BATT_TEXT("' outside module '"), _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, du, __FILE__, __LINE__)->module_name, BATT_TEXT("'") }, 5));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            return batt_m_batt_lang__checker_fn_expr_res_wd(arena, batt_m_batt_lang__checker_fn_value_type(arena, r.typ.type_id), r.typ.is_mut, r.depth, r.write_depth);
        }
        case batt_m_batt_lang__ast_Expr_tag_Index: {
            batt_m_batt_lang__ast_IndexExpr e = _batt_m_0->data.Index;
            batt_m_batt_lang__checker_ExprRes xr = batt_m_batt_lang__checker_Checker_check_expr(arena, self, e.x);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (!xr.typ.is_slice) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("cannot index non-slice type"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            batt_m_batt_lang__checker_Type i64_t = batt_m_batt_lang__checker_fn_value_type(arena, self->i64_id);
            batt_m_batt_lang__checker_ExprRes ir = batt_m_batt_lang__checker_Checker_check_operand(arena, self, e.index, true, i64_t);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (!batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), ir.typ), i64_t)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *e.index), BATT_TEXT("slice index must be i64"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            return batt_m_batt_lang__checker_fn_expr_res_wd(arena, batt_m_batt_lang__checker_fn_value_type(arena, xr.typ.type_id), xr.typ.is_mut, xr.depth, xr.write_depth);
        }
        case batt_m_batt_lang__ast_Expr_tag_Selector: {
            batt_m_batt_lang__ast_SelectorExpr e = _batt_m_0->data.Selector;
            if (e.mutate) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("'#' can only be used in an operation or method call"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (e.arrow) {
                batt_m_batt_lang__checker_ExprRes xr = batt_m_batt_lang__checker_Checker_check_expr(arena, self, e.x);
                if (self->has_err) {
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                if (!xr.typ.is_ptr) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("cannot use '->' on non-pointer type"));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), xr.typ.type_id, __FILE__, __LINE__);
                batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__);
                if (nt.kind != batt_m_batt_lang__checker_TypeKind_Struct) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("pointer target is not a struct"));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                if ((nt.is_opaque || nt.is_sealed) && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, nt)) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot access field '"), e.name, BATT_TEXT("' of opaque or sealed struct '"), nt.name, BATT_TEXT("' outside module '"), nt.module_name, BATT_TEXT("'") }, 7));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                batt_opt_i64 _batt_m_2 = batt_m_batt_lang__checker_fn_find_field(arena, nt, e.name);
                if (!_batt_m_2.ok) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("struct '"), nt.name, BATT_TEXT("' has no field '"), e.name, BATT_TEXT("'") }, 5));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                int64_t fidx = _batt_m_2.value;
                return batt_m_batt_lang__checker_fn_expr_res_wd(arena, _batt_slice_ptr_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__)->typ, xr.typ.is_mut, xr.depth, xr.write_depth);
            }
            batt_m_batt_lang__checker_ExprRes xr = batt_m_batt_lang__checker_Checker_check_arena_place(arena, self, e.x);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if ((xr.typ.is_ptr || xr.typ.is_slice) || (xr.typ.type_id < INT64_C(0))) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("field access requires struct value or '->'"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), xr.typ.type_id, __FILE__, __LINE__);
            batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__);
            if (nt.kind != batt_m_batt_lang__checker_TypeKind_Struct) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("type has no fields"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if ((nt.is_opaque || nt.is_sealed) && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, nt)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot access field '"), e.name, BATT_TEXT("' of opaque or sealed struct '"), nt.name, BATT_TEXT("' outside module '"), nt.module_name, BATT_TEXT("'") }, 7));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            batt_opt_i64 _batt_m_3 = batt_m_batt_lang__checker_fn_find_field(arena, nt, e.name);
            if (!_batt_m_3.ok) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("struct '"), nt.name, BATT_TEXT("' has no field '"), e.name, BATT_TEXT("'") }, 5));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            int64_t fidx = _batt_m_3.value;
            return batt_m_batt_lang__checker_fn_expr_res_wd(arena, _batt_slice_ptr_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__)->typ, xr.is_mut, xr.depth, xr.write_depth);
        }
        default: {
            batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *expr), BATT_TEXT("expected arena-backed place"));
            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
        }
        }
    }
}

static batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_Checker_read_only_view(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_Type t) {
    if ((t.is_ptr || t.is_slice) && batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), t)) {
        return (batt_m_batt_lang__checker_Type){
            .is_ptr = t.is_ptr,
            .is_slice = t.is_slice,
            .is_mut = false,
            .type_id = t.type_id,
        };
    }
    if (batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), t)) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot read value of type "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), t), BATT_TEXT(" containing mutable references through read-only reference") }, 3));
        return batt_m_batt_lang__checker_fn_void_type(arena);
    }
    return t;
}

static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_operand(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *expr, bool has_exp, batt_m_batt_lang__checker_Type exp_t) {
    if (batt_m_batt_lang__checker_Checker_is_place_expr(arena, self, expr)) {
        return batt_m_batt_lang__checker_Checker_check_arena_place(arena, self, expr);
    }
    return batt_m_batt_lang__checker_Checker_check_expr_expected(arena, self, expr, has_exp, exp_t);
}

static bool batt_m_batt_lang__checker_Checker_judges_arena(batt_arena *, const batt_m_batt_lang__checker_Checker *self) {
    if (self->cur_mod_idx < INT64_C(0)) {
        return true;
    }
    return !(&_batt_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, __FILE__, __LINE__)->mod_ast)->check_only;
}

static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_expr(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *expr) {
    return batt_m_batt_lang__checker_Checker_check_expr_expected_opt(arena, self, expr, false, batt_m_batt_lang__checker_fn_void_type(arena), false);
}

static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_expr_expected(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *expr, bool has_exp, batt_m_batt_lang__checker_Type exp_t) {
    return batt_m_batt_lang__checker_Checker_check_expr_expected_opt(arena, self, expr, has_exp, exp_t, false);
}

static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_expr_expected_opt(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *expr, bool has_exp, batt_m_batt_lang__checker_Type exp_t, bool allow_opt) {
    {
        const batt_m_batt_lang__ast_Expr *_batt_m_0 = expr;
        switch (_batt_m_0->tag) {
        case batt_m_batt_lang__ast_Expr_tag_Ident: {
            batt_m_batt_lang__ast_IdentExpr e = _batt_m_0->data.Ident;
            if (batt_text_eq(e.name, BATT_TEXT("_"))) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("'_' cannot be used as a value"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            {
                batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_lookup_var(arena, self, e.name);
                if (_batt_m_1.ok) {
                    int64_t vi = _batt_m_1.value;
                    batt_m_batt_lang__checker_VarInfo v = _batt_mut_slice_get_m_batt_lang__checker_VarInfo(self->vars, vi, __FILE__, __LINE__);
                    if (v.ro_view && batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), v.typ)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'"), e.name, BATT_TEXT("' is declared without '#', so its value of type "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), v.typ), BATT_TEXT(", which holds mutable references, cannot be copied or passed with '#' (declare it '#"), e.name, BATT_TEXT("', or read only the fields you need)") }, 7));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    return batt_m_batt_lang__checker_fn_expr_res_wd(arena, v.typ, v.is_mut, v.val_depth, v.write_depth);
                }
            }
            {
                batt_opt_i64 _batt_m_2 = batt_m_batt_lang__checker_Checker_find_cur_func(arena, self, e.name);
                if (_batt_m_2.ok) {
                    int64_t fid = _batt_m_2.value;
                    batt_m_batt_lang__checker_Checker_check_func_usable(arena, self, e.pos, fid);
                    if (self->has_err) {
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    batt_m_batt_lang__checker_Checker_record_test_call_edge(arena, self, fid);
                    int64_t ftid = batt_m_batt_lang__checker_Checker_intern_fn_type(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_FuncInfo(self->funcs, fid, __FILE__, __LINE__)->sig);
                    return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_value_type(arena, ftid), false, INT64_C(0));
                }
            }
            batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined variable '"), e.name, BATT_TEXT("'") }, 3));
            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
        }
        case batt_m_batt_lang__ast_Expr_tag_Result: {
            batt_m_util__diag_Pos pos = _batt_m_0->data.Result;
            if (!self->allow_result) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, pos, BATT_TEXT("'result' is only allowed inside 'ensures'"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (!self->has_contract_ret) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, pos, BATT_TEXT("'result' cannot be used in a void function"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            return batt_m_batt_lang__checker_fn_expr_res(arena, self->contract_ret, false, INT64_C(0));
        }
        case batt_m_batt_lang__ast_Expr_tag_SelfExpr: {
            batt_m_util__diag_Pos pos = _batt_m_0->data.SelfExpr;
            if (self->allow_self) {
                return batt_m_batt_lang__checker_fn_expr_res(arena, self->self_type, false, INT64_C(0));
            }
            if (self->has_method_self) {
                return batt_m_batt_lang__checker_fn_expr_res(arena, self->cur_method_self, false, INT64_C(0));
            }
            batt_m_batt_lang__checker_Checker_fail(arena, self, pos, BATT_TEXT("'self' is only allowed inside a 'where' predicate or method"));
            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
        }
        case batt_m_batt_lang__ast_Expr_tag_Int: {
            batt_m_batt_lang__ast_IntLit e = _batt_m_0->data.Int;
            if (!batt_m_batt_lang__checker_fn_is_valid_i64_decimal(arena, e.value)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("integer literal out of i64 range"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (((has_exp && !exp_t.is_ptr) && !exp_t.is_slice) && (exp_t.type_id >= INT64_C(0))) {
                int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), exp_t.type_id, __FILE__, __LINE__);
                if (_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_U8) {
                    int64_t v = batt_m_batt_lang__checker_fn_parse_i64_lit(arena, e.value);
                    if (v > INT64_C(255)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("integer literal out of u8 range"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_value_type(arena, self->u8_id), false, INT64_C(0));
                }
            }
            return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_value_type(arena, self->i64_id), false, INT64_C(0));
        }
        case batt_m_batt_lang__ast_Expr_tag_Byte: {
            return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_value_type(arena, self->u8_id), false, INT64_C(0));
        }
        case batt_m_batt_lang__ast_Expr_tag_Bool: {
            return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_value_type(arena, self->bool_id), false, INT64_C(0));
        }
        case batt_m_batt_lang__ast_Expr_tag_String: {
            return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_value_type(arena, self->text_id), false, INT64_C(0));
        }
        case batt_m_batt_lang__ast_Expr_tag_NoneLit: {
            batt_m_util__diag_Pos pos = _batt_m_0->data.NoneLit;
            batt_m_batt_lang__checker_Checker_fail(arena, self, pos, BATT_TEXT("'none' can only be used in 'return none'"));
            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
        }
        case batt_m_batt_lang__ast_Expr_tag_Embed: {
            batt_m_batt_lang__ast_EmbedExpr e = _batt_m_0->data.Embed;
            if (e.is_bytes) {
                return batt_m_batt_lang__checker_fn_expr_res(arena, (batt_m_batt_lang__checker_Type){ .is_ptr = false, .is_slice = true, .is_mut = false, .type_id = self->u8_id }, false, INT64_C(0));
            }
            return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_value_type(arena, self->text_id), false, INT64_C(0));
        }
        case batt_m_batt_lang__ast_Expr_tag_Interp: {
            batt_m_batt_lang__ast_InterpExpr e = _batt_m_0->data.Interp;
            if (self->in_contract) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("string interpolation is not allowed inside a contract"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            {
                batt_slice_m_batt_lang__ast_Expr _batt_it_3 = e.exprs;
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                    batt_m_batt_lang__ast_Expr ex = _batt_it_3->ptr[_batt_i_3];
                    batt_m_batt_lang__checker_ExprRes er = batt_m_batt_lang__checker_Checker_check_operand(arena, self, _batt_new_m_batt_lang__ast_Expr(arena, ex), false, batt_m_batt_lang__checker_fn_void_type(arena));
                    if (self->has_err) {
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    batt_m_util__diag_Pos ep = batt_m_batt_lang__ast_expr_pos(arena, ex);
                    if (er.typ.is_ptr) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, ep, BATT_TEXT("cannot interpolate pointer type directly; dereference with '*p' or call 'p->to_text()'"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    if (er.typ.is_slice) {
                        if (_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), er.typ.type_id, __FILE__, __LINE__), __FILE__, __LINE__)->kind != batt_m_batt_lang__checker_TypeKind_U8) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, ep, BATT_TEXT("slice type cannot be interpolated; call '.inspect()' or convert to text"));
                            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                        }
                    } else {
                        if (er.typ.type_id < INT64_C(0)) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, ep, BATT_TEXT("void expression cannot be interpolated"));
                            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                        }
                        int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), er.typ.type_id, __FILE__, __LINE__);
                        batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__);
                        batt_opt_i64 _batt_m_4 = batt_m_batt_lang__checker_fn_find_op(arena, nt, BATT_TEXT("to_text"));
                        if (!_batt_m_4.ok) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, ep, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("type '"), nt.name, BATT_TEXT("' cannot be interpolated: define 'fn "), nt.name, BATT_TEXT(".to_text() -> text'") }, 5));
                            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                        }
                        int64_t op_idx = _batt_m_4.value;
                        batt_m_batt_lang__checker_OpInfo op = _batt_slice_get_m_batt_lang__checker_OpInfo(nt.ops, op_idx, __FILE__, __LINE__);
                        if (op.func_id >= INT64_C(0)) {
                            batt_m_batt_lang__checker_FuncInfo mfi = _batt_mut_slice_get_m_batt_lang__checker_FuncInfo(self->funcs, op.func_id, __FILE__, __LINE__);
                            bool same_mod = false;
                            if ((self->cur_mod_idx >= INT64_C(0)) && batt_text_eq(*(&_batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, __FILE__, __LINE__)->name), mfi.module_name)) {
                                same_mod = true;
                            }
                            if ((!batt_text_is_empty(mfi.module_name) && !same_mod) && !mfi.is_public) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, ep, BATT_TEXT("method 'to_text' is not public"));
                                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                            }
                        }
                        if (op.mutate) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, ep, BATT_TEXT("'to_text' used in string interpolation must not mutate receiver"));
                            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                        }
                        if ((op.sig.has_semi || !(op.sig.effect_params->len == 0)) || !(op.sig.pure_params->len == 0)) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, ep, BATT_TEXT("'to_text' used in string interpolation must be pure and take no arguments"));
                            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                        }
                        if ((!op.sig.has_return || op.sig.can_be_none) || !batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), op.sig.return_type), batt_m_batt_lang__checker_fn_value_type(arena, self->text_id))) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, ep, BATT_TEXT("'to_text' used in string interpolation must return 'text'"));
                            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                        }
                    }
                }
            }
            return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_value_type(arena, self->text_id), false, self->arena_depth);
        }
        case batt_m_batt_lang__ast_Expr_tag_Paren: {
            batt_m_batt_lang__ast_ParenExpr e = _batt_m_0->data.Paren;
            return batt_m_batt_lang__checker_Checker_check_expr_expected_opt(arena, self, e.expr, has_exp, exp_t, allow_opt);
        }
        case batt_m_batt_lang__ast_Expr_tag_OrElse: {
            batt_m_batt_lang__ast_OrElseExpr e = _batt_m_0->data.OrElse;
            batt_m_batt_lang__checker_ExprRes lr = batt_m_batt_lang__checker_Checker_check_expr_expected_opt(arena, self, e.expr, has_exp, exp_t, true);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (!lr.is_opt) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("'or' requires an optional ('... or none') expression on the left"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            batt_m_batt_lang__checker_Type rhs_exp = lr.typ;
            if (has_exp && batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), lr.typ, exp_t)) {
                rhs_exp = exp_t;
            }
            batt_m_batt_lang__checker_ExprRes rr = batt_m_batt_lang__checker_Checker_check_expr_expected_opt(arena, self, e.fallback, true, rhs_exp, allow_opt);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            batt_m_batt_lang__checker_Type res_t = lr.typ;
            if (!batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), rr.typ, lr.typ)) {
                if (batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), lr.typ, rr.typ)) {
                    res_t = rr.typ;
                } else {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("type mismatch in 'or' expression: got "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), rr.typ), BATT_TEXT(", want "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), lr.typ) }, 4));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
            }
            if (lr.typ.type_id != rr.typ.type_id) {
                res_t = batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), res_t);
            }
            int64_t d = INT64_C(0);
            int64_t wd = INT64_C(0);
            if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), res_t)) {
                d = lr.depth;
                if (rr.depth > d) {
                    d = rr.depth;
                }
                wd = lr.write_depth;
                if (rr.write_depth < wd) {
                    wd = rr.write_depth;
                }
            }
            return (batt_m_batt_lang__checker_ExprRes){
                .typ = res_t,
                .is_mut = false,
                .depth = d,
                .write_depth = wd,
                .is_opt = rr.is_opt,
                .av = batt_m_batt_lang__checker_fn_no_av(arena),
            };
        }
        case batt_m_batt_lang__ast_Expr_tag_Deref: {
            batt_m_batt_lang__ast_DerefExpr e = _batt_m_0->data.Deref;
            batt_m_batt_lang__checker_ExprRes r = batt_m_batt_lang__checker_Checker_check_expr(arena, self, e.expr);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (!r.typ.is_ptr) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("cannot dereference non-pointer type"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            int64_t du = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), r.typ.type_id, __FILE__, __LINE__);
            if (_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, du, __FILE__, __LINE__)->is_opaque && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, du, __FILE__, __LINE__))) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot dereference pointer to opaque type '"), _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, du, __FILE__, __LINE__)->name, BATT_TEXT("' outside module '"), _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, du, __FILE__, __LINE__)->module_name, BATT_TEXT("'") }, 5));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            batt_m_batt_lang__checker_Type inner = batt_m_batt_lang__checker_fn_value_type(arena, r.typ.type_id);
            if (!r.typ.is_mut) {
                inner = batt_m_batt_lang__checker_Checker_read_only_view(arena, self, e.pos, inner);
                if (self->has_err) {
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
            }
            int64_t d = INT64_C(0);
            int64_t wd = INT64_C(0);
            if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), inner)) {
                d = r.depth;
                wd = r.write_depth;
            }
            return batt_m_batt_lang__checker_fn_expr_res_wd(arena, inner, r.typ.is_mut, d, wd);
        }
        case batt_m_batt_lang__ast_Expr_tag_Unary: {
            batt_m_batt_lang__ast_UnaryExpr e = _batt_m_0->data.Unary;
            if (e.op == batt_m_batt_lang__token_Kind_Bang) {
                batt_m_batt_lang__checker_Type bool_t = batt_m_batt_lang__checker_fn_value_type(arena, self->bool_id);
                batt_m_batt_lang__checker_ExprRes r = batt_m_batt_lang__checker_Checker_check_operand(arena, self, e.expr, true, bool_t);
                if (self->has_err) {
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                if (!batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), r.typ), bool_t)) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("operator '!' requires bool operand"));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                return batt_m_batt_lang__checker_fn_expr_res(arena, bool_t, false, INT64_C(0));
            }
            if (e.op == batt_m_batt_lang__token_Kind_Minus) {
                batt_m_batt_lang__checker_Type i64_t = batt_m_batt_lang__checker_fn_value_type(arena, self->i64_id);
                batt_m_batt_lang__checker_ExprRes r = batt_m_batt_lang__checker_Checker_check_operand(arena, self, e.expr, true, i64_t);
                if (self->has_err) {
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                if (!batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), r.typ), i64_t)) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("unary '-' requires i64 operand"));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                return batt_m_batt_lang__checker_fn_expr_res(arena, i64_t, false, INT64_C(0));
            }
            if (e.op == batt_m_batt_lang__token_Kind_Amp) {
                if (!batt_m_batt_lang__checker_Checker_is_place_expr(arena, self, e.expr)) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("cannot take address of local or temporary value; use 'new' to allocate on arena"));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                batt_m_batt_lang__checker_ExprRes pr = batt_m_batt_lang__checker_Checker_check_arena_place(arena, self, e.expr);
                if (self->has_err) {
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                if ((pr.typ.is_ptr || pr.typ.is_slice) || (pr.typ.type_id < INT64_C(0))) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("cannot take address of pointer or slice type"));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                if (batt_m_batt_lang__checker_fn_type_is_effect(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), pr.typ)) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("cannot take address of effect type"));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                batt_m_batt_lang__checker_Type ptr_t = (batt_m_batt_lang__checker_Type){
                    .is_ptr = true,
                    .is_slice = false,
                    .is_mut = pr.is_mut,
                    .type_id = pr.typ.type_id,
                };
                return batt_m_batt_lang__checker_fn_expr_res_wd(arena, ptr_t, false, pr.depth, pr.write_depth);
            }
            batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("unsupported unary operator"));
            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
        }
        case batt_m_batt_lang__ast_Expr_tag_New: {
            batt_m_batt_lang__ast_NewExpr e = _batt_m_0->data.New;
            if (self->in_contract) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("'new' is not allowed inside a contract"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            bool inner_has_exp = false;
            batt_m_batt_lang__checker_Type inner_exp = batt_m_batt_lang__checker_fn_void_type(arena);
            if ((has_exp && exp_t.is_ptr) && (exp_t.type_id >= INT64_C(0))) {
                inner_has_exp = true;
                inner_exp = batt_m_batt_lang__checker_fn_value_type(arena, exp_t.type_id);
            }
            batt_m_batt_lang__checker_ExprRes r = batt_m_batt_lang__checker_Checker_check_expr_expected(arena, self, e.expr, inner_has_exp, inner_exp);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if ((r.typ.is_ptr || r.typ.is_slice) || (r.typ.type_id < INT64_C(0))) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("'new' requires a value expression"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (batt_m_batt_lang__checker_fn_type_is_effect(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), r.typ)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("cannot allocate effect type with 'new'"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            int64_t res_tid = r.typ.type_id;
            if (inner_has_exp && batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), r.typ, inner_exp)) {
                res_tid = inner_exp.type_id;
            }
            bool is_mut = true;
            if ((has_exp && exp_t.is_ptr) && !exp_t.is_mut) {
                is_mut = false;
            }
            int64_t wd = self->arena_depth;
            if (batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), r.typ) && (r.write_depth < wd)) {
                wd = r.write_depth;
            }
            batt_m_batt_lang__checker_Checker_an_note_alloc(arena, self, e.pos, batt_m_batt_lang__checker_fn_value_type(arena, res_tid));
            return batt_m_batt_lang__checker_fn_expr_res_wd(arena, (batt_m_batt_lang__checker_Type){ .is_ptr = true, .is_slice = false, .is_mut = is_mut, .type_id = res_tid }, false, self->arena_depth, wd);
        }
        case batt_m_batt_lang__ast_Expr_tag_NewSlice: {
            batt_m_batt_lang__ast_NewSliceExpr e = _batt_m_0->data.NewSlice;
            if (self->in_contract) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("'new' is not allowed inside a contract"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            bool has_elem_exp = false;
            batt_m_batt_lang__checker_Type elem_exp = batt_m_batt_lang__checker_fn_void_type(arena);
            bool is_mut = true;
            if ((has_exp && exp_t.is_slice) && (exp_t.type_id >= INT64_C(0))) {
                has_elem_exp = true;
                elem_exp = batt_m_batt_lang__checker_fn_value_type(arena, exp_t.type_id);
                is_mut = exp_t.is_mut;
            }
            {
                batt_m_batt_lang__ast_OptExpr _batt_m_5 = e.init;
                switch (_batt_m_5.tag) {
                case batt_m_batt_lang__ast_OptExpr_tag_Some: {
                    const batt_m_batt_lang__ast_Expr *init_expr = _batt_m_5.data.Some;
                    batt_m_batt_lang__checker_ExprRes ir = batt_m_batt_lang__checker_Checker_check_expr_expected(arena, self, init_expr, has_elem_exp, elem_exp);
                    if (self->has_err) {
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    if ((ir.typ.is_ptr || ir.typ.is_slice) || (ir.typ.type_id < INT64_C(0))) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("slice element must be a value type"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    if (batt_m_batt_lang__checker_fn_type_is_effect(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), ir.typ)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("cannot create slice of effect type"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    {
                        batt_m_batt_lang__ast_OptExpr _batt_m_6 = e.len_expr;
                        if (_batt_m_6.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                            const batt_m_batt_lang__ast_Expr *le = _batt_m_6.data.Some;
                            batt_m_batt_lang__checker_Type i64_t = batt_m_batt_lang__checker_fn_value_type(arena, self->i64_id);
                            batt_m_batt_lang__checker_ExprRes lr = batt_m_batt_lang__checker_Checker_check_operand(arena, self, le, true, i64_t);
                            if (self->has_err) {
                                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                            }
                            if (!batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), lr.typ), i64_t)) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *le), BATT_TEXT("slice length must be i64"));
                                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                            }
                        }
                    }
                    int64_t elem_tid = ir.typ.type_id;
                    if (has_elem_exp && batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), ir.typ, elem_exp)) {
                        elem_tid = elem_exp.type_id;
                    }
                    int64_t wd = self->arena_depth;
                    if (batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), ir.typ) && (ir.write_depth < wd)) {
                        wd = ir.write_depth;
                    }
                    batt_m_batt_lang__checker_Checker_an_note_alloc(arena, self, e.pos, batt_m_batt_lang__checker_fn_value_type(arena, elem_tid));
                    return batt_m_batt_lang__checker_fn_expr_res_wd(arena, (batt_m_batt_lang__checker_Type){ .is_ptr = false, .is_slice = true, .is_mut = is_mut, .type_id = elem_tid }, false, self->arena_depth, wd);
                }
                case batt_m_batt_lang__ast_OptExpr_tag_None: {
                    {
                        batt_m_batt_lang__ast_OptExpr _batt_m_7 = e.len_expr;
                        if (_batt_m_7.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                            const batt_m_batt_lang__ast_Expr *cap_e = _batt_m_7.data.Some;
                            if (!has_elem_exp) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("fixed-capacity 'new [; cap]' requires an explicit mut slice type"));
                                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                            }
                            if (!is_mut) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("fixed-capacity 'new [; cap]' requires a mut slice type"));
                                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                            }
                            batt_m_batt_lang__checker_Type i64_t = batt_m_batt_lang__checker_fn_value_type(arena, self->i64_id);
                            batt_m_batt_lang__checker_ExprRes cr = batt_m_batt_lang__checker_Checker_check_operand(arena, self, cap_e, true, i64_t);
                            if (self->has_err) {
                                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                            }
                            if (!batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), cr.typ), i64_t)) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *cap_e), BATT_TEXT("slice capacity must be i64"));
                                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                            }
                            return batt_m_batt_lang__checker_fn_expr_res(arena, (batt_m_batt_lang__checker_Type){ .is_ptr = false, .is_slice = true, .is_mut = true, .type_id = elem_exp.type_id }, false, self->arena_depth);
                        }
                    }
                    batt_opt_m_batt_lang__ast_Expr _batt_m_8 = _batt_slice_first_m_batt_lang__ast_Expr(e.elems);
                    if (!_batt_m_8.ok) {
                        if (!has_elem_exp) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("empty 'new []' requires an explicit slice type"));
                            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                        }
                        return batt_m_batt_lang__checker_fn_expr_res(arena, (batt_m_batt_lang__checker_Type){
                            .is_ptr = false,
                            .is_slice = true,
                            .is_mut = is_mut,
                            .type_id = elem_exp.type_id,
                        }, false, self->arena_depth);
                    }
                    batt_m_batt_lang__ast_Expr first_elem = _batt_m_8.value;
                    batt_m_batt_lang__checker_ExprRes first_r = batt_m_batt_lang__checker_Checker_check_expr_expected(arena, self, _batt_new_m_batt_lang__ast_Expr(arena, first_elem), has_elem_exp, elem_exp);
                    if (self->has_err) {
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    if ((first_r.typ.is_ptr || first_r.typ.is_slice) || (first_r.typ.type_id < INT64_C(0))) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("slice element must be a value type"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    batt_m_batt_lang__checker_Type elem_t = first_r.typ;
                    if (has_elem_exp && batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), first_r.typ, elem_exp)) {
                        elem_t = elem_exp;
                    }
                    int64_t wd = self->arena_depth;
                    if (batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), elem_t) && (first_r.write_depth < wd)) {
                        wd = first_r.write_depth;
                    }
                    {
                        int64_t _batt_e_9 = (int64_t)e.elems->len;
                        for (int64_t i = INT64_C(1); i < _batt_e_9; i++) {
                            batt_m_batt_lang__checker_ExprRes er = batt_m_batt_lang__checker_Checker_check_expr_expected(arena, self, _batt_new_m_batt_lang__ast_Expr(arena, _batt_slice_get_m_batt_lang__ast_Expr(e.elems, i, __FILE__, __LINE__)), true, elem_t);
                            if (self->has_err) {
                                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                            }
                            if (!batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), er.typ, elem_t)) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("slice literal element type mismatch"));
                                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                            }
                            if (batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), elem_t) && (er.write_depth < wd)) {
                                wd = er.write_depth;
                            }
                        }
                    }
                    batt_m_batt_lang__checker_Checker_an_note_alloc(arena, self, e.pos, batt_m_batt_lang__checker_fn_value_type(arena, elem_t.type_id));
                    return batt_m_batt_lang__checker_fn_expr_res_wd(arena, (batt_m_batt_lang__checker_Type){ .is_ptr = false, .is_slice = true, .is_mut = is_mut, .type_id = elem_t.type_id }, false, self->arena_depth, wd);
                }
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_Keep: {
            batt_m_batt_lang__ast_KeepExpr e = _batt_m_0->data.Keep;
            if (self->in_contract) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("'keep' is not allowed inside a contract"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (self->arena_depth == INT64_C(0)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("'keep' is only allowed inside an 'arena' block"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            batt_m_batt_lang__checker_ExprRes r = batt_m_batt_lang__checker_Checker_check_expr_expected(arena, self, e.expr, has_exp, exp_t);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            int64_t nd = r.depth;
            if (nd > batt_sub_i64(self->arena_depth, INT64_C(1))) {
                nd = batt_sub_i64(self->arena_depth, INT64_C(1));
            }
            int64_t nwd = r.write_depth;
            if (nwd > batt_sub_i64(self->arena_depth, INT64_C(1))) {
                nwd = batt_sub_i64(self->arena_depth, INT64_C(1));
            }
            return batt_m_batt_lang__checker_fn_expr_res_wd(arena, r.typ, false, nd, nwd);
        }
        case batt_m_batt_lang__ast_Expr_tag_Index: {
            batt_m_batt_lang__ast_IndexExpr e = _batt_m_0->data.Index;
            batt_m_batt_lang__checker_ExprRes xr = batt_m_batt_lang__checker_Checker_check_expr(arena, self, e.x);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (!xr.typ.is_slice) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("indexing requires a slice type"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            batt_m_batt_lang__checker_Type i64_t = batt_m_batt_lang__checker_fn_value_type(arena, self->i64_id);
            batt_m_batt_lang__checker_ExprRes ir = batt_m_batt_lang__checker_Checker_check_operand(arena, self, e.index, true, i64_t);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (!batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), ir.typ), i64_t)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *e.index), BATT_TEXT("slice index must be i64"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            batt_m_batt_lang__checker_Type elem_t = batt_m_batt_lang__checker_fn_value_type(arena, xr.typ.type_id);
            if (!xr.typ.is_mut) {
                elem_t = batt_m_batt_lang__checker_Checker_read_only_view(arena, self, e.pos, elem_t);
                if (self->has_err) {
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
            }
            int64_t d = INT64_C(0);
            int64_t wd = INT64_C(0);
            if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), elem_t)) {
                d = xr.depth;
                wd = xr.write_depth;
            }
            return batt_m_batt_lang__checker_fn_expr_res_wd(arena, elem_t, xr.typ.is_mut, d, wd);
        }
        case batt_m_batt_lang__ast_Expr_tag_Slice: {
            batt_m_batt_lang__ast_SliceExpr e = _batt_m_0->data.Slice;
            batt_m_batt_lang__checker_ExprRes xr = batt_m_batt_lang__checker_Checker_check_expr(arena, self, e.x);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            bool is_text = (((!xr.typ.is_ptr && !xr.typ.is_slice) && (xr.typ.type_id >= INT64_C(0))) && (_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), xr.typ.type_id, __FILE__, __LINE__), __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_Text));
            if (!xr.typ.is_slice && !is_text) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("slicing requires a slice or text type"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            batt_m_batt_lang__checker_Type i64_t = batt_m_batt_lang__checker_fn_value_type(arena, self->i64_id);
            {
                batt_m_batt_lang__ast_OptExpr _batt_m_10 = e.low;
                if (_batt_m_10.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                    const batt_m_batt_lang__ast_Expr *lo = _batt_m_10.data.Some;
                    batt_m_batt_lang__checker_ExprRes lr = batt_m_batt_lang__checker_Checker_check_operand(arena, self, lo, true, i64_t);
                    if (self->has_err) {
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    if (!batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), lr.typ), i64_t)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *lo), BATT_TEXT("slice low bound must be i64"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                }
            }
            {
                batt_m_batt_lang__ast_OptExpr _batt_m_11 = e.high;
                if (_batt_m_11.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                    const batt_m_batt_lang__ast_Expr *hi = _batt_m_11.data.Some;
                    batt_m_batt_lang__checker_ExprRes hr = batt_m_batt_lang__checker_Checker_check_operand(arena, self, hi, true, i64_t);
                    if (self->has_err) {
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    if (!batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), hr.typ), i64_t)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *hi), BATT_TEXT("slice high bound must be i64"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                }
            }
            if (xr.typ.is_slice) {
                if (self->in_contract) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("slice sub-slicing is not allowed inside a contract"));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                return batt_m_batt_lang__checker_fn_expr_res_wd(arena, xr.typ, false, self->arena_depth, xr.write_depth);
            }
            return batt_m_batt_lang__checker_fn_expr_res(arena, xr.typ, false, xr.depth);
        }
        case batt_m_batt_lang__ast_Expr_tag_StructLit: {
            batt_m_batt_lang__ast_StructLit e = _batt_m_0->data.StructLit;
            batt_opt_i64 _batt_m_12 = batt_m_batt_lang__checker_Checker_lookup_type(arena, self, e.pos, e.module_name, e.type_name);
            if (!_batt_m_12.ok) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            int64_t tid = _batt_m_12.value;
            int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), tid, __FILE__, __LINE__);
            batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__);
            if (nt.kind != batt_m_batt_lang__checker_TypeKind_Struct) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("type is not a struct"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if ((nt.is_opaque || nt.is_sealed) && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, nt)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot construct opaque or sealed struct '"), nt.name, BATT_TEXT("' outside module '"), nt.module_name, BATT_TEXT("'") }, 5));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            batt_mut_slice_bool seen = _batt_new_slice_fill_bool(arena, false, (int64_t)nt.fields->len, __FILE__, __LINE__);
            int64_t max_d = INT64_C(0);
            bool has_mut_f = false;
            int64_t min_wd = self->arena_depth;
            {
                batt_slice_m_batt_lang__ast_FieldInit _batt_it_13 = e.fields;
                for (size_t _batt_i_13 = 0; _batt_i_13 < _batt_it_13->len; _batt_i_13++) {
                    batt_m_batt_lang__ast_FieldInit fi = _batt_it_13->ptr[_batt_i_13];
                    batt_opt_i64 _batt_m_14 = batt_m_batt_lang__checker_fn_find_field(arena, nt, fi.name);
                    if (!_batt_m_14.ok) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, fi.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("struct '"), nt.name, BATT_TEXT("' has no field '"), fi.name, BATT_TEXT("'") }, 5));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    int64_t fidx = _batt_m_14.value;
                    if (_batt_mut_slice_get_bool(seen, fidx, __FILE__, __LINE__)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, fi.pos, BATT_TEXT("duplicate field initializer"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    _batt_mut_slice_set_bool(seen, fidx, true, __FILE__, __LINE__);
                    batt_m_batt_lang__checker_Type ft = _batt_slice_ptr_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__)->typ;
                    batt_m_batt_lang__checker_ExprRes vr = batt_m_batt_lang__checker_Checker_check_expr_expected(arena, self, fi.value, true, ft);
                    if (self->has_err) {
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    if (!batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), vr.typ, ft)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, fi.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("field '"), fi.name, BATT_TEXT("' type mismatch: got "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), vr.typ), BATT_TEXT(", want "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), ft) }, 6));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), ft) && (vr.depth > max_d)) {
                        max_d = vr.depth;
                    }
                    if (batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), ft) && (!has_mut_f || (vr.write_depth < min_wd))) {
                        min_wd = vr.write_depth;
                        has_mut_f = true;
                    }
                }
            }
            {
                batt_slice_m_batt_lang__checker_FieldInfo _batt_it_15 = nt.fields;
                for (size_t _batt_i_15 = 0; _batt_i_15 < _batt_it_15->len; _batt_i_15++) {
                    int64_t k = (int64_t)_batt_i_15;
                    batt_m_batt_lang__checker_FieldInfo f = _batt_it_15->ptr[_batt_i_15];
                    if (!_batt_mut_slice_get_bool(seen, k, __FILE__, __LINE__)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("missing field '"), f.name, BATT_TEXT("' in struct literal '"), nt.name, BATT_TEXT("'") }, 5));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                }
            }
            int64_t wd = max_d;
            if (has_mut_f) {
                wd = min_wd;
            }
            return batt_m_batt_lang__checker_fn_expr_res_wd(arena, batt_m_batt_lang__checker_fn_value_type(arena, tid), false, max_d, wd);
        }
        case batt_m_batt_lang__ast_Expr_tag_Binary: {
            batt_m_batt_lang__ast_BinaryExpr e = _batt_m_0->data.Binary;
            return batt_m_batt_lang__checker_Checker_check_binary_expr(arena, self, e);
        }
        case batt_m_batt_lang__ast_Expr_tag_Selector: {
            batt_m_batt_lang__ast_SelectorExpr e = _batt_m_0->data.Selector;
            if (e.effect_op) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'~>' must be followed by a call ('x~>"), e.name, BATT_TEXT("(...)')") }, 3));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            return batt_m_batt_lang__checker_Checker_check_selector_expr(arena, self, e);
        }
        case batt_m_batt_lang__ast_Expr_tag_Call: {
            batt_m_batt_lang__ast_CallExpr e = _batt_m_0->data.Call;
            batt_m_batt_lang__checker_ExprRes cr = batt_m_batt_lang__checker_Checker_check_call(arena, self, e);
            if ((!self->has_err && cr.is_opt) && !allow_opt) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("optional return value ('... or none') must be handled with 'else', '?', 'if let', or 'or'"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            return cr;
        }
        case batt_m_batt_lang__ast_Expr_tag_AnonFn: {
            batt_m_batt_lang__ast_AnonFnExpr e = _batt_m_0->data.AnonFn;
            return batt_m_batt_lang__checker_Checker_check_anon_fn(arena, self, e);
        }
        }
    }
}

static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_anon_fn(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_AnonFnExpr af) {
    if (self->in_contract) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, af.pos, BATT_TEXT("anonymous function is not allowed inside a contract"));
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    batt_m_batt_lang__checker_ResolvedSig rsig = batt_m_batt_lang__checker_Checker_resolve_signature(arena, self, af.sig);
    if (self->has_err) {
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    if (self->an_on) {
        int64_t aftid = batt_m_batt_lang__checker_Checker_intern_fn_type(arena, self, rsig);
        return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_value_type(arena, aftid), false, INT64_C(0));
    }
    batt_mut_slice_m_batt_lang__checker_VarInfo saved_vars = self->vars;
    int64_t saved_var_cnt = self->var_cnt;
    int64_t saved_scope_level = self->scope_level;
    batt_mut_slice_m_batt_lang__checker_EffParamInfo saved_eff_params = self->eff_params;
    int64_t saved_eff_cnt = self->eff_cnt;
    int64_t saved_loop_depth = self->loop_depth;
    int64_t saved_arena_depth = self->arena_depth;
    bool saved_has_method_self = self->has_method_self;
    bool saved_in_anon_fn = self->in_anon_fn;
    batt_m_batt_lang__checker_ResolvedSig saved_anon_sig = self->anon_sig;
    self->vars = _batt_new_slice_fill_m_batt_lang__checker_VarInfo(arena, batt_m_batt_lang__checker_fn_dummy_var(arena), INT64_C(32), __FILE__, __LINE__);
    self->var_cnt = INT64_C(0);
    self->scope_level = INT64_C(0);
    self->eff_params = _batt_new_slice_fill_m_batt_lang__checker_EffParamInfo(arena, batt_m_batt_lang__checker_fn_dummy_eff(arena), INT64_C(8), __FILE__, __LINE__);
    self->eff_cnt = INT64_C(0);
    self->loop_depth = INT64_C(0);
    self->arena_depth = INT64_C(0);
    self->has_method_self = false;
    self->in_anon_fn = true;
    self->anon_sig = rsig;
    _batt_call_fn_batt_m_batt_lang__checker_Checker_push_scope(arena, self, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_0 = af.sig.effect_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__ast_Param ep = _batt_it_0->ptr[_batt_i_0];
            if (!batt_text_eq(ep.name, BATT_TEXT("_"))) {
                batt_m_batt_lang__checker_Type et = _batt_slice_get_m_batt_lang__checker_Type(rsig.effect_params, i, __FILE__, __LINE__);
                _batt_call_fn_batt_m_batt_lang__checker_Checker_declare_var(arena, self, ep.pos, (batt_m_batt_lang__checker_VarInfo){
                    .name = ep.name,
                    .typ = et,
                    .is_mut = false,
                    .is_param = true,
                    .ro_view = false,
                    .decl_depth = INT64_C(0),
                    .val_depth = INT64_C(0),
                    .write_depth = INT64_C(0),
                    .scope_level = self->scope_level,
                    .av = batt_m_batt_lang__checker_fn_no_av(arena),
                }, __FILE__, __LINE__);
                if (!self->has_err) {
                    _batt_call_fn_batt_m_batt_lang__checker_Checker_add_eff_param(arena, self, ep.name, ep.pos, __FILE__, __LINE__);
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_1 = af.sig.pure_params;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t j = (int64_t)_batt_i_1;
            batt_m_batt_lang__ast_Param pp = _batt_it_1->ptr[_batt_i_1];
            if (!batt_text_eq(pp.name, BATT_TEXT("_")) && !self->has_err) {
                batt_m_batt_lang__checker_Type pt = _batt_slice_get_m_batt_lang__checker_Type(rsig.pure_params, j, __FILE__, __LINE__);
                _batt_call_fn_batt_m_batt_lang__checker_Checker_declare_var(arena, self, pp.pos, (batt_m_batt_lang__checker_VarInfo){
                    .name = pp.name,
                    .typ = pt,
                    .is_mut = false,
                    .is_param = true,
                    .ro_view = _batt_call_fn_batt_m_batt_lang__checker_Checker_param_ro_view(arena, self, rsig, j, __FILE__, __LINE__),
                    .decl_depth = INT64_C(0),
                    .val_depth = INT64_C(0),
                    .write_depth = INT64_C(0),
                    .scope_level = self->scope_level,
                    .av = batt_m_batt_lang__checker_fn_no_av(arena),
                }, __FILE__, __LINE__);
            }
        }
    }
    if (!self->has_err) {
        batt_m_batt_lang__checker_Checker_check_block(arena, self, af.body);
    }
    if ((!self->has_err && rsig.has_return) && !batt_m_batt_lang__checker_fn_ends_with_terminating(arena, af.body->stmts)) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, af.pos, BATT_TEXT("missing return statement in anonymous function"));
    }
    if (!self->has_err) {
        {
            int64_t _batt_e_2 = self->eff_cnt;
            for (int64_t ei = INT64_C(0); ei < _batt_e_2; ei++) {
                if (!_batt_mut_slice_ptr_m_batt_lang__checker_EffParamInfo(self->eff_params, ei, __FILE__, __LINE__)->used) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_EffParamInfo(self->eff_params, ei, __FILE__, __LINE__)->pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unused effect parameter '"), _batt_mut_slice_ptr_m_batt_lang__checker_EffParamInfo(self->eff_params, ei, __FILE__, __LINE__)->name, BATT_TEXT("'") }, 3));
                    break;
                }
            }
        }
    }
    _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
    if (!self->has_err) {
        batt_m_batt_lang__checker_Checker_an_body(arena, self, af.sig.effect_params, rsig, af.sig.pure_params, false, BATT_TEXT(""), af.pos, af.body->stmts);
    }
    self->vars = saved_vars;
    self->var_cnt = saved_var_cnt;
    self->scope_level = saved_scope_level;
    self->eff_params = saved_eff_params;
    self->eff_cnt = saved_eff_cnt;
    self->loop_depth = saved_loop_depth;
    self->arena_depth = saved_arena_depth;
    self->has_method_self = saved_has_method_self;
    self->in_anon_fn = saved_in_anon_fn;
    self->anon_sig = saved_anon_sig;
    if (self->has_err) {
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    int64_t ftid = batt_m_batt_lang__checker_Checker_intern_fn_type(arena, self, rsig);
    return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_value_type(arena, ftid), false, INT64_C(0));
}

static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_selector_expr(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_SelectorExpr e) {
    if (e.mutate) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("'#' can only be used in an operation or method call"));
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    if (!e.arrow) {
        {
            const batt_m_batt_lang__ast_Expr *_batt_m_0 = e.x;
            switch (_batt_m_0->tag) {
            case batt_m_batt_lang__ast_Expr_tag_Ident: {
                batt_m_batt_lang__ast_IdentExpr id = _batt_m_0->data.Ident;
                bool is_var = false;
                {
                    batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_lookup_var(arena, self, id.name);
                    if (_batt_m_1.ok) {
                        is_var = true;
                    }
                }
                if (!is_var) {
                    {
                        batt_opt_i64 _batt_m_2 = batt_m_batt_lang__checker_Checker_find_use_alias(arena, self, id.name);
                        if (_batt_m_2.ok) {
                            int64_t mi = _batt_m_2.value;
                            {
                                batt_opt_i64 _batt_m_3 = batt_m_batt_lang__checker_Checker_find_func_in_list(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, mi, __FILE__, __LINE__)->pub_func_ids, e.name);
                                if (_batt_m_3.ok) {
                                    int64_t fid = _batt_m_3.value;
                                    batt_m_batt_lang__checker_Checker_check_func_usable(arena, self, e.pos, fid);
                                    if (self->has_err) {
                                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                                    }
                                    batt_m_batt_lang__checker_Checker_record_test_call_edge(arena, self, fid);
                                    int64_t ftid = batt_m_batt_lang__checker_Checker_intern_fn_type(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_FuncInfo(self->funcs, fid, __FILE__, __LINE__)->sig);
                                    return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_value_type(arena, ftid), false, INT64_C(0));
                                }
                            }
                        }
                    }
                    batt_opt_i64 _batt_or_4 = batt_m_batt_lang__checker_Checker_find_local_declared_type(arena, self, id.name);
                    int64_t _batt_orv_4 = _batt_or_4.ok ? _batt_or_4.value : batt_neg_i64(INT64_C(1));
                    int64_t resolved_tid = _batt_orv_4;
                    if ((resolved_tid < INT64_C(0)) && self->cur_allow_platform) {
                        batt_opt_i64 _batt_or_5 = batt_m_batt_lang__checker_Checker_find_platform_type(arena, self, id.name);
                        int64_t _batt_orv_5 = _batt_or_5.ok ? _batt_or_5.value : batt_neg_i64(INT64_C(1));
                        resolved_tid = _batt_orv_5;
                    }
                    if (resolved_tid >= INT64_C(0)) {
                        batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, resolved_tid, __FILE__, __LINE__);
                        if (nt.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                            batt_opt_i64 _batt_m_6 = batt_m_batt_lang__checker_fn_find_enum_value(arena, nt, e.name);
                            if (!_batt_m_6.ok) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("unknown enum value"));
                                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                            }
                            return batt_m_batt_lang__checker_fn_expr_res_wd(arena, batt_m_batt_lang__checker_fn_value_type(arena, resolved_tid), false, INT64_C(0), self->arena_depth);
                        }
                        if (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
                            batt_opt_i64 _batt_m_7 = batt_m_batt_lang__checker_fn_find_variant(arena, nt, e.name);
                            if (!_batt_m_7.ok) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("unknown enum variant"));
                                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                            }
                            int64_t vidx = _batt_m_7.value;
                            if (_batt_slice_ptr_m_batt_lang__checker_VariantInfo(nt.variants, vidx, __FILE__, __LINE__)->has_payload) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("variant requires payload argument"));
                                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                            }
                            return batt_m_batt_lang__checker_fn_expr_res_wd(arena, batt_m_batt_lang__checker_fn_value_type(arena, resolved_tid), false, INT64_C(0), self->arena_depth);
                        }
                    }
                }
                break;
            }
            case batt_m_batt_lang__ast_Expr_tag_Selector: {
                batt_m_batt_lang__ast_SelectorExpr inner = _batt_m_0->data.Selector;
                if (!inner.arrow && !inner.mutate) {
                    {
                        const batt_m_batt_lang__ast_Expr *_batt_m_8 = inner.x;
                        if (_batt_m_8->tag == batt_m_batt_lang__ast_Expr_tag_Ident) {
                            batt_m_batt_lang__ast_IdentExpr mod_id = _batt_m_8->data.Ident;
                            int64_t tid = batt_neg_i64(INT64_C(1));
                            {
                                batt_opt_i64 _batt_m_9 = batt_m_batt_lang__checker_Checker_find_use_alias(arena, self, mod_id.name);
                                if (_batt_m_9.ok) {
                                    int64_t mi = _batt_m_9.value;
                                    batt_opt_i64 _batt_or_10 = batt_m_batt_lang__checker_Checker_find_type_in_list(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, mi, __FILE__, __LINE__)->pub_type_ids, inner.name);
                                    int64_t _batt_orv_10 = _batt_or_10.ok ? _batt_or_10.value : batt_neg_i64(INT64_C(1));
                                    tid = _batt_orv_10;
                                } else if (self->cur_allow_platform) {
                                    {
                                        batt_opt_i64 _batt_m_11 = batt_m_batt_lang__checker_Checker_find_effect_alias(arena, self, mod_id.name);
                                        if (_batt_m_11.ok) {
                                            int64_t ei = _batt_m_11.value;
                                            batt_opt_i64 _batt_or_12 = batt_m_batt_lang__checker_Checker_find_type_in_list(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_EffectInfo(self->effects, ei, __FILE__, __LINE__)->type_ids, inner.name);
                                            int64_t _batt_orv_12 = _batt_or_12.ok ? _batt_or_12.value : batt_neg_i64(INT64_C(1));
                                            tid = _batt_orv_12;
                                        }
                                    }
                                }
                            }
                            if (tid >= INT64_C(0)) {
                                batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__);
                                if ((((nt.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) || (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) && (nt.is_opaque || nt.is_sealed)) && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, nt)) {
                                    batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot access variant of opaque or sealed enum '"), nt.name, BATT_TEXT("' outside module '"), nt.module_name, BATT_TEXT("'") }, 5));
                                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                                }
                                if (nt.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                                    batt_opt_i64 _batt_m_13 = batt_m_batt_lang__checker_fn_find_enum_value(arena, nt, e.name);
                                    if (!_batt_m_13.ok) {
                                        batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("unknown enum value"));
                                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                                    }
                                    return batt_m_batt_lang__checker_fn_expr_res_wd(arena, batt_m_batt_lang__checker_fn_value_type(arena, tid), false, INT64_C(0), self->arena_depth);
                                }
                                if (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
                                    batt_opt_i64 _batt_m_14 = batt_m_batt_lang__checker_fn_find_variant(arena, nt, e.name);
                                    if (!_batt_m_14.ok) {
                                        batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("unknown enum variant"));
                                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                                    }
                                    int64_t vidx = _batt_m_14.value;
                                    if (_batt_slice_ptr_m_batt_lang__checker_VariantInfo(nt.variants, vidx, __FILE__, __LINE__)->has_payload) {
                                        batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("variant requires payload argument"));
                                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                                    }
                                    return batt_m_batt_lang__checker_fn_expr_res_wd(arena, batt_m_batt_lang__checker_fn_value_type(arena, tid), false, INT64_C(0), self->arena_depth);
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
    bool is_ro_place = (!e.arrow && batt_m_batt_lang__checker_Checker_is_place_expr(arena, self, e.x));
    batt_m_batt_lang__checker_ExprRes xr = batt_m_batt_lang__checker_Checker_check_expr_or_arena_place(arena, self, e.x, is_ro_place);
    bool from_ro_arena = (is_ro_place && !xr.is_mut);
    if (self->has_err) {
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    if (e.arrow) {
        if (!xr.typ.is_ptr) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("cannot use '->' on non-pointer type"));
            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
        }
        int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), xr.typ.type_id, __FILE__, __LINE__);
        batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__);
        if (nt.kind != batt_m_batt_lang__checker_TypeKind_Struct) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("pointer target is not a struct"));
            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
        }
        if ((nt.is_opaque || nt.is_sealed) && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, nt)) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot access field '"), e.name, BATT_TEXT("' of opaque or sealed struct '"), nt.name, BATT_TEXT("' outside module '"), nt.module_name, BATT_TEXT("'") }, 7));
            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
        }
        batt_opt_i64 _batt_m_15 = batt_m_batt_lang__checker_fn_find_field(arena, nt, e.name);
        if (!_batt_m_15.ok) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("struct '"), nt.name, BATT_TEXT("' has no field '"), e.name, BATT_TEXT("'") }, 5));
            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
        }
        int64_t fidx = _batt_m_15.value;
        batt_m_batt_lang__checker_Type ft = _batt_slice_ptr_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__)->typ;
        if (!xr.typ.is_mut) {
            ft = batt_m_batt_lang__checker_Checker_read_only_view(arena, self, e.pos, ft);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
        }
        int64_t d = INT64_C(0);
        int64_t wd = INT64_C(0);
        if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), ft)) {
            d = xr.depth;
            wd = xr.write_depth;
        }
        return batt_m_batt_lang__checker_fn_expr_res_wd(arena, ft, xr.typ.is_mut, d, wd);
    }
    if ((xr.typ.is_ptr || xr.typ.is_slice) || (xr.typ.type_id < INT64_C(0))) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("field access requires struct value or '->'"));
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), xr.typ.type_id, __FILE__, __LINE__);
    batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__);
    if (nt.kind != batt_m_batt_lang__checker_TypeKind_Struct) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("type has no fields"));
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    if ((nt.is_opaque || nt.is_sealed) && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, nt)) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot access field '"), e.name, BATT_TEXT("' of opaque or sealed struct '"), nt.name, BATT_TEXT("' outside module '"), nt.module_name, BATT_TEXT("'") }, 7));
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    batt_opt_i64 _batt_m_16 = batt_m_batt_lang__checker_fn_find_field(arena, nt, e.name);
    if (!_batt_m_16.ok) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("struct '"), nt.name, BATT_TEXT("' has no field '"), e.name, BATT_TEXT("'") }, 5));
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    int64_t fidx = _batt_m_16.value;
    batt_m_batt_lang__checker_Type ft = _batt_slice_ptr_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__)->typ;
    if (from_ro_arena) {
        ft = batt_m_batt_lang__checker_Checker_read_only_view(arena, self, e.pos, ft);
        if (self->has_err) {
            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
        }
    }
    int64_t d = INT64_C(0);
    int64_t wd = INT64_C(0);
    if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), ft)) {
        d = xr.depth;
        wd = xr.write_depth;
    }
    return batt_m_batt_lang__checker_fn_expr_res_wd(arena, ft, xr.is_mut, d, wd);
}

static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_binary_expr(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_BinaryExpr e) {
    batt_m_batt_lang__checker_Type bool_t = batt_m_batt_lang__checker_fn_value_type(arena, self->bool_id);
    if ((e.op == batt_m_batt_lang__token_Kind_And) || (e.op == batt_m_batt_lang__token_Kind_Or)) {
        batt_m_batt_lang__checker_ExprRes lr = batt_m_batt_lang__checker_Checker_check_operand(arena, self, e.left, true, bool_t);
        if (self->has_err) {
            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
        }
        batt_m_batt_lang__checker_ExprRes rr = batt_m_batt_lang__checker_Checker_check_operand(arena, self, e.right, true, bool_t);
        if (self->has_err) {
            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
        }
        if (!batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), lr.typ), bool_t) || !batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), rr.typ), bool_t)) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("logical operator requires bool operands"));
            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
        }
        return batt_m_batt_lang__checker_fn_expr_res(arena, bool_t, false, INT64_C(0));
    }
    batt_m_batt_lang__checker_ExprRes lr = batt_m_batt_lang__checker_Checker_check_operand(arena, self, e.left, false, batt_m_batt_lang__checker_fn_void_type(arena));
    if (self->has_err) {
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    batt_m_batt_lang__checker_ExprRes rr = batt_m_batt_lang__checker_Checker_check_operand(arena, self, e.right, true, lr.typ);
    if (self->has_err) {
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    batt_m_batt_lang__checker_Type lu = batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), lr.typ);
    batt_m_batt_lang__checker_Type ru = batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), rr.typ);
    if (!batt_m_batt_lang__checker_fn_type_equal(arena, lu, ru)) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("binary operator operand type mismatch: "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), lr.typ), BATT_TEXT(" vs "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), rr.typ) }, 4));
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    if (((((e.op == batt_m_batt_lang__token_Kind_Plus) || (e.op == batt_m_batt_lang__token_Kind_Minus)) || (e.op == batt_m_batt_lang__token_Kind_Star)) || (e.op == batt_m_batt_lang__token_Kind_Slash)) || (e.op == batt_m_batt_lang__token_Kind_Percent)) {
        if (!batt_m_batt_lang__checker_fn_type_is_int(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), lu)) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("arithmetic operator requires integer operands"));
            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
        }
        return batt_m_batt_lang__checker_fn_expr_res(arena, lu, false, INT64_C(0));
    }
    if ((((e.op == batt_m_batt_lang__token_Kind_Lt) || (e.op == batt_m_batt_lang__token_Kind_Le)) || (e.op == batt_m_batt_lang__token_Kind_Gt)) || (e.op == batt_m_batt_lang__token_Kind_Ge)) {
        if (!batt_m_batt_lang__checker_fn_type_is_int(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), lu)) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("ordering operator requires integer operands"));
            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
        }
        return batt_m_batt_lang__checker_fn_expr_res(arena, bool_t, false, INT64_C(0));
    }
    if ((e.op == batt_m_batt_lang__token_Kind_Eq) || (e.op == batt_m_batt_lang__token_Kind_Neq)) {
        if ((lu.is_ptr || lu.is_slice) || (lu.type_id < INT64_C(0))) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("operator == / != not supported for this type"));
            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
        }
        batt_m_batt_lang__checker_TypeKind k = _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, lu.type_id, __FILE__, __LINE__)->kind;
        if ((((k != batt_m_batt_lang__checker_TypeKind_Bool) && (k != batt_m_batt_lang__checker_TypeKind_U8)) && (k != batt_m_batt_lang__checker_TypeKind_I64)) && (k != batt_m_batt_lang__checker_TypeKind_IntEnum)) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("operator == is not supported for type "), _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, lu.type_id, __FILE__, __LINE__)->name }, 2));
            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
        }
        return batt_m_batt_lang__checker_fn_expr_res(arena, bool_t, false, INT64_C(0));
    }
    batt_m_batt_lang__checker_Checker_fail(arena, self, e.pos, BATT_TEXT("unsupported binary operator"));
    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
}

static void batt_m_batt_lang__checker_Checker_check_call_args(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_CallExpr call, batt_m_batt_lang__checker_ResolvedSig sig, int64_t fid) {
    bool self_call = batt_m_batt_lang__checker_Checker_an_is_self_call(arena, self, fid);
    if (call.has_semi != sig.has_semi) {
        if (sig.has_semi) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, call.pos, BATT_TEXT("call requires ';' to separate effect arguments"));
        } else {
            batt_m_batt_lang__checker_Checker_fail(arena, self, call.pos, BATT_TEXT("unexpected ';' in pure call"));
        }
        return;
    }
    if ((int64_t)call.effect_args->len != (int64_t)sig.effect_params->len) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, call.pos, BATT_TEXT("wrong number of effect arguments"));
        return;
    }
    if ((int64_t)call.pure_args->len != (int64_t)sig.pure_params->len) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, call.pos, BATT_TEXT("wrong number of arguments"));
        return;
    }
    {
        batt_slice_m_batt_lang__ast_CallArg _batt_it_0 = call.effect_args;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__ast_CallArg arg = _batt_it_0->ptr[_batt_i_0];
            batt_m_batt_lang__checker_Type pt = _batt_slice_get_m_batt_lang__checker_Type(sig.effect_params, i, __FILE__, __LINE__);
            bool needs_hash = batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), pt);
            if (needs_hash && !arg.mutate) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, arg.pos, BATT_TEXT("mutable effect argument requires '#' at call site"));
                return;
            }
            if (!needs_hash && arg.mutate) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, arg.pos, BATT_TEXT("effect argument cannot use '#' for non-mutable parameter"));
                return;
            }
            batt_m_batt_lang__checker_ExprRes r = batt_m_batt_lang__checker_Checker_check_expr_expected(arena, self, arg.expr, true, pt);
            if (self->has_err) {
                return;
            }
            if (!batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), r.typ, pt)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, arg.pos, BATT_TEXT("effect argument type mismatch"));
                return;
            }
            batt_m_batt_lang__checker_Checker_mark_eff_used(arena, self, arg.expr);
        }
    }
    {
        batt_slice_m_batt_lang__ast_CallArg _batt_it_1 = call.pure_args;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t j = (int64_t)_batt_i_1;
            batt_m_batt_lang__ast_CallArg arg = _batt_it_1->ptr[_batt_i_1];
            batt_m_batt_lang__checker_Type pt = _batt_slice_get_m_batt_lang__checker_Type(sig.pure_params, j, __FILE__, __LINE__);
            bool needs_hash = _batt_slice_get_bool(sig.pure_hash, j, __FILE__, __LINE__);
            if (self->in_contract && arg.mutate) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, arg.pos, BATT_TEXT("a call passing '#' is not allowed inside a contract"));
                return;
            }
            if (needs_hash && !arg.mutate) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, arg.pos, BATT_TEXT("argument for a parameter declared with '#' requires '#' at call site"));
                return;
            }
            if (((!needs_hash && arg.mutate) && _batt_slice_get_bool(sig.hash_dropped, j, __FILE__, __LINE__)) && !batt_m_batt_lang__checker_Checker_in_generic_module(arena, self)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, arg.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("argument cannot use '#': the parameter is declared with '#', but '#' is dropped here because its type "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), _batt_slice_get_m_batt_lang__checker_Type(sig.pure_params, j, __FILE__, __LINE__)), BATT_TEXT(" holds no mutable reference (write it without '#')") }, 3));
                return;
            }
            if ((!needs_hash && arg.mutate) && !_batt_slice_get_bool(sig.hash_dropped, j, __FILE__, __LINE__)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, arg.pos, BATT_TEXT("argument cannot use '#': the parameter is not declared with '#'"));
                return;
            }
            if ((((!needs_hash && !arg.mutate) && batt_m_batt_lang__checker_Checker_is_place_expr(arena, self, arg.expr)) && !pt.is_ptr) && !pt.is_slice) {
                batt_m_batt_lang__checker_ExprRes pr = batt_m_batt_lang__checker_Checker_check_arena_place(arena, self, arg.expr);
                if (self->has_err) {
                    return;
                }
                if (!batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), pr.typ, pt)) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, arg.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("argument type mismatch: got "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), pr.typ), BATT_TEXT(", want "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), pt) }, 4));
                    return;
                }
                continue;
            }
            batt_m_batt_lang__checker_ExprRes r = batt_m_batt_lang__checker_Checker_check_expr_expected(arena, self, arg.expr, true, pt);
            if (self->has_err) {
                return;
            }
            if (!batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), r.typ, pt)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, arg.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("argument type mismatch: got "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), r.typ), BATT_TEXT(", want "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), pt) }, 4));
                return;
            }
            if (self->an_on && arg.mutate) {
                batt_slice_m_batt_lang__checker_AEntry av = batt_m_batt_lang__checker_Checker_av_strip(arena, self, batt_m_batt_lang__checker_Checker_an_eval(arena, self, arg.expr), pt);
                int64_t target = batt_neg_i64(INT64_C(1));
                if (self_call) {
                    target = _batt_slice_get_i64(self->an_param_origin, j, __FILE__, __LINE__);
                }
                batt_m_batt_lang__checker_Checker_an_pass(arena, self, batt_m_batt_lang__checker_fn_av_all(arena, av), self_call, target);
            }
            if ((((batt_m_batt_lang__checker_Checker_judges_arena(arena, self) && (self->arena_depth > INT64_C(0))) && needs_hash) && (r.write_depth < self->arena_depth)) && batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), batt_m_batt_lang__checker_fn_value_type(arena, pt.type_id))) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, arg.pos, BATT_TEXT("cannot pass outer mutable argument containing references into a call inside an 'arena' block"));
                return;
            }
        }
    }
}

static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_variant_call(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_CallExpr call, int64_t tid, batt_text vname) {
    batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__);
    if ((nt.is_opaque || nt.is_sealed) && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, nt)) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, call.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot construct variant of opaque or sealed enum '"), nt.name, BATT_TEXT("' outside module '"), nt.module_name, BATT_TEXT("'") }, 5));
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    batt_opt_i64 _batt_m_0 = batt_m_batt_lang__checker_fn_find_variant(arena, nt, vname);
    if (!_batt_m_0.ok) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, call.pos, BATT_TEXT("unknown enum variant"));
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    int64_t vidx = _batt_m_0.value;
    batt_m_batt_lang__checker_VariantInfo vi = _batt_slice_get_m_batt_lang__checker_VariantInfo(nt.variants, vidx, __FILE__, __LINE__);
    if (!vi.has_payload) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, call.pos, BATT_TEXT("variant takes no payload"));
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    if ((call.has_semi || !(call.effect_args->len == 0)) || ((int64_t)call.pure_args->len != INT64_C(1))) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, call.pos, BATT_TEXT("variant constructor requires exactly 1 argument"));
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    batt_m_batt_lang__ast_CallArg arg = _batt_slice_get_m_batt_lang__ast_CallArg(call.pure_args, INT64_C(0), __FILE__, __LINE__);
    if (arg.mutate) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, arg.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'#' is not written on a variant payload (write '"), nt.name, BATT_TEXT("."), vname, BATT_TEXT("(x)')") }, 5));
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    batt_m_batt_lang__checker_ExprRes r = batt_m_batt_lang__checker_Checker_check_expr_expected(arena, self, arg.expr, true, vi.payload);
    if (self->has_err) {
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    if (!batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), r.typ, vi.payload)) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, arg.pos, BATT_TEXT("variant payload type mismatch"));
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    batt_m_batt_lang__checker_Type res_t = batt_m_batt_lang__checker_fn_value_type(arena, tid);
    int64_t d = r.depth;
    int64_t wd = r.write_depth;
    if (!batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), res_t)) {
        d = INT64_C(0);
        wd = INT64_C(0);
    }
    return batt_m_batt_lang__checker_fn_expr_res_wd(arena, res_t, false, d, wd);
}

static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_fn_value_call(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_CallExpr call, batt_m_util__diag_Pos callee_pos, batt_m_batt_lang__checker_Type callee_t) {
    if ((callee_t.is_ptr || callee_t.is_slice) || (callee_t.type_id < INT64_C(0))) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, callee_pos, BATT_TEXT("expression is not callable"));
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), callee_t.type_id, __FILE__, __LINE__);
    if (_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->kind != batt_m_batt_lang__checker_TypeKind_FnShape) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, callee_pos, BATT_TEXT("expression is not callable"));
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    batt_m_batt_lang__checker_ResolvedSig sig = _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->fn_sig;
    if (self->in_contract && sig.has_semi) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, callee_pos, BATT_TEXT("effectful function cannot be called inside a contract"));
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    batt_m_batt_lang__checker_Checker_check_call_args(arena, self, call, sig, batt_neg_i64(INT64_C(1)));
    if (self->has_err) {
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    if (!sig.has_return) {
        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
    }
    int64_t d = INT64_C(0);
    if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), sig.return_type)) {
        d = self->arena_depth;
    }
    return (batt_m_batt_lang__checker_ExprRes){
        .typ = sig.return_type,
        .is_mut = false,
        .depth = d,
        .write_depth = d,
        .is_opt = sig.can_be_none,
        .av = batt_m_batt_lang__checker_fn_no_av(arena),
    };
}

static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_call(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_CallExpr call) {
    {
        const batt_m_batt_lang__ast_Expr *_batt_m_0 = call.callee;
        switch (_batt_m_0->tag) {
        case batt_m_batt_lang__ast_Expr_tag_Ident: {
            batt_m_batt_lang__ast_IdentExpr id = _batt_m_0->data.Ident;
            {
                batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_lookup_var(arena, self, id.name);
                if (_batt_m_1.ok) {
                    int64_t vi = _batt_m_1.value;
                    return batt_m_batt_lang__checker_Checker_check_fn_value_call(arena, self, call, id.pos, _batt_mut_slice_ptr_m_batt_lang__checker_VarInfo(self->vars, vi, __FILE__, __LINE__)->typ);
                }
            }
            batt_opt_i64 _batt_m_2 = batt_m_batt_lang__checker_Checker_find_cur_func(arena, self, id.name);
            if (!_batt_m_2.ok) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, id.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined function '"), id.name, BATT_TEXT("'") }, 3));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            int64_t fid = _batt_m_2.value;
            batt_m_batt_lang__checker_FuncInfo fi = _batt_mut_slice_get_m_batt_lang__checker_FuncInfo(self->funcs, fid, __FILE__, __LINE__);
            if (self->in_contract && fi.sig.has_semi) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, id.pos, BATT_TEXT("effectful function cannot be called inside a contract"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            batt_m_batt_lang__checker_Checker_check_call_args(arena, self, call, fi.sig, fid);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            batt_m_batt_lang__checker_Checker_check_func_usable(arena, self, id.pos, fid);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            batt_m_batt_lang__checker_Checker_record_test_call_edge(arena, self, fid);
            if (!fi.sig.has_return) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            int64_t d = INT64_C(0);
            if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), fi.sig.return_type)) {
                d = self->arena_depth;
            }
            return (batt_m_batt_lang__checker_ExprRes){
                .typ = fi.sig.return_type,
                .is_mut = false,
                .depth = d,
                .write_depth = d,
                .is_opt = fi.sig.can_be_none,
                .av = batt_m_batt_lang__checker_fn_no_av(arena),
            };
        }
        case batt_m_batt_lang__ast_Expr_tag_Selector: {
            batt_m_batt_lang__ast_SelectorExpr sel = _batt_m_0->data.Selector;
            if (!sel.arrow && !sel.mutate) {
                {
                    const batt_m_batt_lang__ast_Expr *_batt_m_3 = sel.x;
                    switch (_batt_m_3->tag) {
                    case batt_m_batt_lang__ast_Expr_tag_Ident: {
                        batt_m_batt_lang__ast_IdentExpr id = _batt_m_3->data.Ident;
                        bool is_var = false;
                        {
                            batt_opt_i64 _batt_m_4 = batt_m_batt_lang__checker_Checker_lookup_var(arena, self, id.name);
                            if (_batt_m_4.ok) {
                                is_var = true;
                            }
                        }
                        if (!is_var) {
                            {
                                batt_opt_i64 _batt_m_5 = batt_m_batt_lang__checker_Checker_find_use_alias(arena, self, id.name);
                                if (_batt_m_5.ok) {
                                    int64_t mi = _batt_m_5.value;
                                    batt_opt_i64 _batt_m_6 = batt_m_batt_lang__checker_Checker_find_func_in_list(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, mi, __FILE__, __LINE__)->pub_func_ids, sel.name);
                                    if (!_batt_m_6.ok) {
                                        batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), _batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, mi, __FILE__, __LINE__)->name, BATT_TEXT("' has no public function '"), sel.name, BATT_TEXT("'") }, 5));
                                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                                    }
                                    int64_t fid = _batt_m_6.value;
                                    batt_m_batt_lang__checker_FuncInfo fi = _batt_mut_slice_get_m_batt_lang__checker_FuncInfo(self->funcs, fid, __FILE__, __LINE__);
                                    if (self->in_contract && fi.sig.has_semi) {
                                        batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("effectful function cannot be called inside a contract"));
                                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                                    }
                                    batt_m_batt_lang__checker_Checker_check_call_args(arena, self, call, fi.sig, fid);
                                    if (self->has_err) {
                                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                                    }
                                    batt_m_batt_lang__checker_Checker_check_func_usable(arena, self, sel.pos, fid);
                                    if (self->has_err) {
                                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                                    }
                                    batt_m_batt_lang__checker_Checker_record_test_call_edge(arena, self, fid);
                                    if (!fi.sig.has_return) {
                                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                                    }
                                    int64_t d = INT64_C(0);
                                    if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), fi.sig.return_type)) {
                                        d = self->arena_depth;
                                    }
                                    return (batt_m_batt_lang__checker_ExprRes){
                                        .typ = fi.sig.return_type,
                                        .is_mut = false,
                                        .depth = d,
                                        .write_depth = d,
                                        .is_opt = fi.sig.can_be_none,
                                        .av = batt_m_batt_lang__checker_fn_no_av(arena),
                                    };
                                }
                            }
                            batt_opt_i64 _batt_or_7 = batt_m_batt_lang__checker_Checker_find_local_declared_type(arena, self, id.name);
                            int64_t _batt_orv_7 = _batt_or_7.ok ? _batt_or_7.value : batt_neg_i64(INT64_C(1));
                            int64_t tid = _batt_orv_7;
                            if ((tid < INT64_C(0)) && self->cur_allow_platform) {
                                batt_opt_i64 _batt_or_8 = batt_m_batt_lang__checker_Checker_find_platform_type(arena, self, id.name);
                                int64_t _batt_orv_8 = _batt_or_8.ok ? _batt_or_8.value : batt_neg_i64(INT64_C(1));
                                tid = _batt_orv_8;
                            }
                            if ((tid >= INT64_C(0)) && (_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) {
                                return _batt_call_fn_batt_m_batt_lang__checker_Checker_check_variant_call(arena, self, call, tid, sel.name, __FILE__, __LINE__);
                            }
                        }
                        break;
                    }
                    case batt_m_batt_lang__ast_Expr_tag_Selector: {
                        batt_m_batt_lang__ast_SelectorExpr inner = _batt_m_3->data.Selector;
                        if (!inner.arrow && !inner.mutate) {
                            {
                                const batt_m_batt_lang__ast_Expr *_batt_m_9 = inner.x;
                                if (_batt_m_9->tag == batt_m_batt_lang__ast_Expr_tag_Ident) {
                                    batt_m_batt_lang__ast_IdentExpr mod_id = _batt_m_9->data.Ident;
                                    int64_t tid = batt_neg_i64(INT64_C(1));
                                    {
                                        batt_opt_i64 _batt_m_10 = batt_m_batt_lang__checker_Checker_find_use_alias(arena, self, mod_id.name);
                                        if (_batt_m_10.ok) {
                                            int64_t mi = _batt_m_10.value;
                                            batt_opt_i64 _batt_or_11 = batt_m_batt_lang__checker_Checker_find_type_in_list(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, mi, __FILE__, __LINE__)->pub_type_ids, inner.name);
                                            int64_t _batt_orv_11 = _batt_or_11.ok ? _batt_or_11.value : batt_neg_i64(INT64_C(1));
                                            tid = _batt_orv_11;
                                        } else if (self->cur_allow_platform) {
                                            {
                                                batt_opt_i64 _batt_m_12 = batt_m_batt_lang__checker_Checker_find_effect_alias(arena, self, mod_id.name);
                                                if (_batt_m_12.ok) {
                                                    int64_t ei = _batt_m_12.value;
                                                    batt_opt_i64 _batt_or_13 = batt_m_batt_lang__checker_Checker_find_type_in_list(arena, self, _batt_mut_slice_ptr_m_batt_lang__checker_EffectInfo(self->effects, ei, __FILE__, __LINE__)->type_ids, inner.name);
                                                    int64_t _batt_orv_13 = _batt_or_13.ok ? _batt_or_13.value : batt_neg_i64(INT64_C(1));
                                                    tid = _batt_orv_13;
                                                }
                                            }
                                        }
                                    }
                                    if ((tid >= INT64_C(0)) && (_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, tid, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) {
                                        return _batt_call_fn_batt_m_batt_lang__checker_Checker_check_variant_call(arena, self, call, tid, sel.name, __FILE__, __LINE__);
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
            bool is_place_recv = (!sel.arrow && batt_m_batt_lang__checker_Checker_is_place_expr(arena, self, sel.x));
            batt_m_batt_lang__checker_ExprRes recv = batt_m_batt_lang__checker_Checker_check_expr_or_arena_place(arena, self, sel.x, is_place_recv);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if ((is_place_recv && !recv.is_mut) && (recv.typ.is_ptr || recv.typ.is_slice)) {
                recv.typ = batt_m_batt_lang__checker_Checker_read_only_view(arena, self, sel.pos, recv.typ);
                if (self->has_err) {
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
            }
            if (sel.effect_op && (recv.typ.is_slice || !recv.typ.is_ptr)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'~>' is only for effect operations ('"), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), recv.typ), BATT_TEXT("' is not an effect type)") }, 3));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (recv.typ.is_slice) {
                if (self->an_on && sel.mutate) {
                    batt_m_batt_lang__checker_Checker_an_escape(arena, self, batt_m_batt_lang__checker_fn_av_all(arena, batt_m_batt_lang__checker_Checker_an_eval(arena, self, sel.x)));
                }
                if (sel.arrow) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("cannot use '->' on slice type"));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                if (batt_text_eq(sel.name, BATT_TEXT("len")) && !sel.mutate) {
                    if ((call.has_semi || !(call.effect_args->len == 0)) || !(call.pure_args->len == 0)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, call.pos, BATT_TEXT("slice .len() takes no arguments"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_value_type(arena, self->i64_id), false, INT64_C(0));
                }
                if (batt_text_eq(sel.name, BATT_TEXT("cap")) && !sel.mutate) {
                    if ((call.has_semi || !(call.effect_args->len == 0)) || !(call.pure_args->len == 0)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, call.pos, BATT_TEXT("slice .cap() takes no arguments"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_value_type(arena, self->i64_id), false, INT64_C(0));
                }
                if (batt_text_eq(sel.name, BATT_TEXT("push"))) {
                    if (!sel.mutate) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("mutating slice method '#push' must be called with '#'"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    if (self->in_contract) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("mutating slice method '#push' is not allowed inside a contract"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    if (!recv.typ.is_mut) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("cannot call '#push' on read-only slice"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    if ((call.has_semi || !(call.effect_args->len == 0)) || ((int64_t)call.pure_args->len != INT64_C(1))) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, call.pos, BATT_TEXT("slice .#push() takes 1 argument"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    batt_m_batt_lang__checker_Type elem_t = batt_m_batt_lang__checker_fn_value_type(arena, recv.typ.type_id);
                    bool push_hash = batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), elem_t);
                    if (push_hash && !_batt_slice_ptr_m_batt_lang__ast_CallArg(call.pure_args, INT64_C(0), __FILE__, __LINE__)->mutate) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, _batt_slice_ptr_m_batt_lang__ast_CallArg(call.pure_args, INT64_C(0), __FILE__, __LINE__)->pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("pushing a value of type "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), elem_t), BATT_TEXT(" holding mutable references requires '#' (write 'xs.#push(#v)')") }, 3));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    if ((!push_hash && _batt_slice_ptr_m_batt_lang__ast_CallArg(call.pure_args, INT64_C(0), __FILE__, __LINE__)->mutate) && !batt_m_batt_lang__checker_Checker_in_generic_module(arena, self)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, _batt_slice_ptr_m_batt_lang__ast_CallArg(call.pure_args, INT64_C(0), __FILE__, __LINE__)->pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("argument cannot use '#': elements of type "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), elem_t), BATT_TEXT(" hold no mutable reference") }, 3));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    batt_m_batt_lang__checker_ExprRes vr = batt_m_batt_lang__checker_Checker_check_expr_expected(arena, self, _batt_slice_ptr_m_batt_lang__ast_CallArg(call.pure_args, INT64_C(0), __FILE__, __LINE__)->expr, true, elem_t);
                    if (self->has_err) {
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    if (!batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), vr.typ, elem_t)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, _batt_slice_ptr_m_batt_lang__ast_CallArg(call.pure_args, INT64_C(0), __FILE__, __LINE__)->pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("slice .#push() argument type mismatch: got "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), vr.typ), BATT_TEXT(", want "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), elem_t) }, 4));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    if (self->an_on && _batt_slice_ptr_m_batt_lang__ast_CallArg(call.pure_args, INT64_C(0), __FILE__, __LINE__)->mutate) {
                        batt_m_batt_lang__checker_Checker_an_escape(arena, self, batt_m_batt_lang__checker_fn_av_all(arena, batt_m_batt_lang__checker_Checker_av_strip(arena, self, batt_m_batt_lang__checker_Checker_an_eval(arena, self, _batt_slice_ptr_m_batt_lang__ast_CallArg(call.pure_args, INT64_C(0), __FILE__, __LINE__)->expr), elem_t)));
                    }
                    if ((batt_m_batt_lang__checker_Checker_judges_arena(arena, self) && batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), elem_t)) && (vr.depth > recv.write_depth)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, _batt_slice_ptr_m_batt_lang__ast_CallArg(call.pure_args, INT64_C(0), __FILE__, __LINE__)->pos, BATT_TEXT("cannot store arena-local value into outer slice without 'keep'"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_void_type(arena), false, INT64_C(0));
                }
                if (batt_text_eq(sel.name, BATT_TEXT("pop"))) {
                    if (!sel.mutate) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("mutating slice method '#pop' must be called with '#'"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    if (self->in_contract) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("mutating slice method '#pop' is not allowed inside a contract"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    if (!recv.typ.is_mut) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("cannot call '#pop' on read-only slice"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    if ((call.has_semi || !(call.effect_args->len == 0)) || !(call.pure_args->len == 0)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, call.pos, BATT_TEXT("slice .#pop() takes no arguments"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    batt_m_batt_lang__checker_Type elem_t = batt_m_batt_lang__checker_fn_value_type(arena, recv.typ.type_id);
                    int64_t d = INT64_C(0);
                    int64_t wd = INT64_C(0);
                    if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), elem_t)) {
                        d = recv.depth;
                        wd = recv.write_depth;
                    }
                    return (batt_m_batt_lang__checker_ExprRes){
                        .typ = elem_t,
                        .is_mut = false,
                        .depth = d,
                        .write_depth = wd,
                        .is_opt = true,
                        .av = batt_m_batt_lang__checker_fn_no_av(arena),
                    };
                }
                if (batt_text_eq(sel.name, BATT_TEXT("is_empty")) && !sel.mutate) {
                    if ((call.has_semi || !(call.effect_args->len == 0)) || !(call.pure_args->len == 0)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, call.pos, BATT_TEXT("slice .is_empty() takes no arguments"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_value_type(arena, self->bool_id), false, INT64_C(0));
                }
                if ((batt_text_eq(sel.name, BATT_TEXT("first")) || batt_text_eq(sel.name, BATT_TEXT("last"))) && !sel.mutate) {
                    if ((call.has_semi || !(call.effect_args->len == 0)) || !(call.pure_args->len == 0)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, call.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("slice ."), sel.name, BATT_TEXT("() takes no arguments") }, 3));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    batt_m_batt_lang__checker_Type elem_t = batt_m_batt_lang__checker_fn_value_type(arena, recv.typ.type_id);
                    if (!recv.typ.is_mut) {
                        elem_t = batt_m_batt_lang__checker_Checker_read_only_view(arena, self, sel.pos, elem_t);
                        if (self->has_err) {
                            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                        }
                    }
                    int64_t d = INT64_C(0);
                    int64_t wd = INT64_C(0);
                    if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), elem_t)) {
                        d = recv.depth;
                        wd = recv.write_depth;
                    }
                    return (batt_m_batt_lang__checker_ExprRes){
                        .typ = elem_t,
                        .is_mut = false,
                        .depth = d,
                        .write_depth = wd,
                        .is_opt = true,
                        .av = batt_m_batt_lang__checker_fn_no_av(arena),
                    };
                }
                if ((batt_text_eq(sel.name, BATT_TEXT("to_text")) && !sel.mutate) && (_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), recv.typ.type_id, __FILE__, __LINE__), __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_U8)) {
                    if ((call.has_semi || !(call.effect_args->len == 0)) || !(call.pure_args->len == 0)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, call.pos, BATT_TEXT("u8[].to_text() takes no arguments"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_value_type(arena, self->text_id), false, self->arena_depth);
                }
                if (batt_text_eq(sel.name, BATT_TEXT("inspect"))) {
                    if (sel.mutate) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("non-mutating operation cannot be called with '#'"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    if (self->in_contract) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("'.inspect()' is not allowed inside a contract"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    if ((call.has_semi || !(call.effect_args->len == 0)) || !(call.pure_args->len == 0)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, call.pos, BATT_TEXT("'.inspect()' takes no arguments"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    int64_t su = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), recv.typ.type_id, __FILE__, __LINE__);
                    batt_m_batt_lang__checker_NamedType snt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, su, __FILE__, __LINE__);
                    if ((snt.is_opaque || snt.is_sealed) && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, snt)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("'.inspect()' is not supported for slices of opaque or sealed types"));
                        return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                    }
                    return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_value_type(arena, self->text_id), false, self->arena_depth);
                }
                batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("unknown slice operation"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            int64_t target_tid = recv.typ.type_id;
            bool can_mutate = recv.typ.is_mut;
            if (sel.arrow) {
                if (!recv.typ.is_ptr) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("cannot use '->' on non-pointer type"));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
            } else {
                if (recv.typ.is_ptr && batt_m_batt_lang__checker_fn_type_is_effect(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), recv.typ)) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("effect operations are called with '~>' (write 'x~>"), sel.name, BATT_TEXT("(...)')") }, 3));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                if (recv.typ.is_ptr) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("direct selection on pointer type requires '->'"));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                target_tid = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), recv.typ.type_id, __FILE__, __LINE__);
                can_mutate = recv.is_mut;
            }
            if (_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, target_tid, __FILE__, __LINE__)->assume != batt_m_batt_lang__checker_TypeAssume_None) {
                target_tid = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), target_tid, __FILE__, __LINE__);
            }
            batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, target_tid, __FILE__, __LINE__);
            if (batt_text_eq(sel.name, BATT_TEXT("inspect"))) {
                if (sel.mutate) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("non-mutating operation cannot be called with '#'"));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                if (self->in_contract) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("'.inspect()' is not allowed inside a contract"));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                if ((nt.kind == batt_m_batt_lang__checker_TypeKind_Effect) || ((nt.is_opaque || nt.is_sealed) && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, nt))) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("'.inspect()' is not supported for opaque, sealed, or effect types"));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                if ((call.has_semi || !(call.effect_args->len == 0)) || !(call.pure_args->len == 0)) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, call.pos, BATT_TEXT("'.inspect()' takes no arguments"));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_value_type(arena, self->text_id), false, self->arena_depth);
            }
            if (self->in_contract && (nt.kind == batt_m_batt_lang__checker_TypeKind_Effect)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("effect operation cannot be called inside a contract"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if ((nt.kind == batt_m_batt_lang__checker_TypeKind_Effect) && !sel.effect_op) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("effect operations are called with '~>' (write 'x~>"), sel.name, BATT_TEXT("(...)')") }, 3));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if ((nt.kind != batt_m_batt_lang__checker_TypeKind_Effect) && sel.effect_op) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'~>' is only for effect operations ('"), nt.name, BATT_TEXT("' is not an effect type)") }, 3));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            batt_opt_i64 _batt_m_14 = batt_m_batt_lang__checker_fn_find_op(arena, nt, sel.name);
            if (!_batt_m_14.ok) {
                if (!sel.mutate && (nt.kind == batt_m_batt_lang__checker_TypeKind_Struct)) {
                    {
                        batt_opt_i64 _batt_m_15 = batt_m_batt_lang__checker_fn_find_field(arena, nt, sel.name);
                        if (_batt_m_15.ok) {
                            int64_t fidx = _batt_m_15.value;
                            if ((nt.is_opaque || nt.is_sealed) && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, nt)) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot access field '"), sel.name, BATT_TEXT("' of opaque or sealed struct '"), nt.name, BATT_TEXT("' outside module '"), nt.module_name, BATT_TEXT("'") }, 7));
                                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                            }
                            return batt_m_batt_lang__checker_Checker_check_fn_value_call(arena, self, call, sel.pos, _batt_slice_ptr_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__)->typ);
                        }
                    }
                }
                batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("type '"), nt.name, BATT_TEXT("' has no operation '"), sel.name, BATT_TEXT("'") }, 5));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            int64_t op_idx = _batt_m_14.value;
            batt_m_batt_lang__checker_OpInfo op = _batt_slice_get_m_batt_lang__checker_OpInfo(nt.ops, op_idx, __FILE__, __LINE__);
            if (op.func_id >= INT64_C(0)) {
                batt_m_batt_lang__checker_FuncInfo mfi = _batt_mut_slice_get_m_batt_lang__checker_FuncInfo(self->funcs, op.func_id, __FILE__, __LINE__);
                bool same_mod = false;
                if ((self->cur_mod_idx >= INT64_C(0)) && batt_text_eq(*(&_batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, __FILE__, __LINE__)->name), mfi.module_name)) {
                    same_mod = true;
                }
                if ((!batt_text_is_empty(mfi.module_name) && !same_mod) && !mfi.is_public) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("method is not public"));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                if (self->in_contract && op.sig.has_semi) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("effectful method cannot be called inside a contract"));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
            }
            if ((self->in_contract && sel.mutate) && (nt.kind != batt_m_batt_lang__checker_TypeKind_Effect)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mutating method '"), sel.name, BATT_TEXT("' cannot be called inside a contract") }, 3));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (op.mutate && !sel.mutate) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("mutating operation requires '#' at call site"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (!op.mutate && sel.mutate) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("non-mutating operation cannot be called with '#'"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (op.mutate && !can_mutate) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("receiver is not mutable"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (((((batt_m_batt_lang__checker_Checker_judges_arena(arena, self) && (self->arena_depth > INT64_C(0))) && op.mutate) && (nt.kind != batt_m_batt_lang__checker_TypeKind_Effect)) && (recv.write_depth < self->arena_depth)) && batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), batt_m_batt_lang__checker_fn_value_type(arena, target_tid))) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("cannot call mutating method on outer receiver containing references inside an 'arena' block"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if ((self->an_on && sel.mutate) && !sel.effect_op) {
                batt_m_batt_lang__checker_Checker_an_pass(arena, self, batt_m_batt_lang__checker_fn_av_all(arena, batt_m_batt_lang__checker_Checker_an_eval(arena, self, sel.x)), batt_m_batt_lang__checker_Checker_an_is_self_call(arena, self, op.func_id), self->an_self_origin);
            }
            batt_m_batt_lang__checker_Checker_check_call_args(arena, self, call, op.sig, op.func_id);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (op.func_id >= INT64_C(0)) {
                batt_m_batt_lang__checker_Checker_check_func_usable(arena, self, sel.pos, op.func_id);
                if (self->has_err) {
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                batt_m_batt_lang__checker_Checker_record_test_call_edge(arena, self, op.func_id);
            }
            if (nt.kind == batt_m_batt_lang__checker_TypeKind_Effect) {
                batt_m_batt_lang__checker_Checker_mark_eff_used(arena, self, sel.x);
            }
            if (!op.sig.has_return) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            int64_t d = INT64_C(0);
            if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), op.sig.return_type)) {
                d = self->arena_depth;
            }
            return (batt_m_batt_lang__checker_ExprRes){
                .typ = op.sig.return_type,
                .is_mut = false,
                .depth = d,
                .write_depth = d,
                .is_opt = op.sig.can_be_none,
                .av = batt_m_batt_lang__checker_fn_no_av(arena),
            };
        }
        default: {
            batt_m_batt_lang__checker_ExprRes cr = batt_m_batt_lang__checker_Checker_check_expr(arena, self, call.callee);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            return batt_m_batt_lang__checker_Checker_check_fn_value_call(arena, self, call, call.pos, cr.typ);
        }
        }
    }
}

static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_fn_no_av(batt_arena *arena) {
    return _batt_as_ro_slice_m_batt_lang__checker_AEntry(_batt_new_slice_empty_m_batt_lang__checker_AEntry(arena));
}

static batt_slice_i64 batt_m_batt_lang__checker_fn_prov_union(batt_arena *arena, batt_slice_i64 a, batt_slice_i64 b) {
    if (a->len == 0) {
        return b;
    }
    if (b->len == 0) {
        return a;
    }
    batt_mut_slice_i64 out = _batt_new_slice_cap_i64(arena, batt_add_i64((int64_t)a->len, (int64_t)b->len), __FILE__, __LINE__);
    int64_t i = INT64_C(0);
    int64_t j = INT64_C(0);
    while ((i < (int64_t)a->len) || (j < (int64_t)b->len)) {
        if ((j >= (int64_t)b->len) || ((i < (int64_t)a->len) && (_batt_slice_get_i64(a, i, __FILE__, __LINE__) < _batt_slice_get_i64(b, j, __FILE__, __LINE__)))) {
            _batt_mut_slice_push_i64(out, _batt_slice_get_i64(a, i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        } else if ((i >= (int64_t)a->len) || (_batt_slice_get_i64(b, j, __FILE__, __LINE__) < _batt_slice_get_i64(a, i, __FILE__, __LINE__))) {
            _batt_mut_slice_push_i64(out, _batt_slice_get_i64(b, j, __FILE__, __LINE__), __FILE__, __LINE__);
            j = batt_add_i64(j, INT64_C(1));
        } else {
            _batt_mut_slice_push_i64(out, _batt_slice_get_i64(a, i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
            j = batt_add_i64(j, INT64_C(1));
        }
    }
    return _batt_as_ro_slice_i64(out);
}

static batt_slice_i64 batt_m_batt_lang__checker_fn_prov_one(batt_arena *arena, int64_t id) {
    return _batt_as_ro_slice_i64(_batt_new_slice_copy_i64(arena, (const int64_t[]){ id }, 1));
}

static bool batt_m_batt_lang__checker_fn_prov_eq(batt_arena *, batt_slice_i64 a, batt_slice_i64 b) {
    if ((int64_t)a->len != (int64_t)b->len) {
        return false;
    }
    {
        batt_slice_i64 _batt_it_0 = a;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            int64_t x = _batt_it_0->ptr[_batt_i_0];
            if (x != _batt_slice_get_i64(b, i, __FILE__, __LINE__)) {
                return false;
            }
        }
    }
    return true;
}

static bool batt_m_batt_lang__checker_fn_path_eq(batt_arena *, batt_slice_text a, batt_slice_text b) {
    if ((int64_t)a->len != (int64_t)b->len) {
        return false;
    }
    {
        batt_slice_text _batt_it_0 = a;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_text x = _batt_it_0->ptr[_batt_i_0];
            if (!batt_text_eq(x, _batt_slice_get_text(b, i, __FILE__, __LINE__))) {
                return false;
            }
        }
    }
    return true;
}

static bool batt_m_batt_lang__checker_fn_path_has_prefix(batt_arena *, batt_slice_text p, batt_slice_text pre) {
    if ((int64_t)p->len < (int64_t)pre->len) {
        return false;
    }
    {
        batt_slice_text _batt_it_0 = pre;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_text x = _batt_it_0->ptr[_batt_i_0];
            if (!batt_text_eq(x, _batt_slice_get_text(p, i, __FILE__, __LINE__))) {
                return false;
            }
        }
    }
    return true;
}

static batt_slice_text batt_m_batt_lang__checker_fn_path_cons(batt_arena *arena, batt_text name, batt_slice_text rest) {
    batt_mut_slice_text out = _batt_new_slice_cap_text(arena, batt_add_i64((int64_t)rest->len, INT64_C(1)), __FILE__, __LINE__);
    _batt_mut_slice_push_text(out, name, __FILE__, __LINE__);
    {
        batt_slice_text _batt_it_0 = rest;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_text x = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_text(out, x, __FILE__, __LINE__);
        }
    }
    return _batt_as_ro_slice_text(out);
}

static batt_slice_text batt_m_batt_lang__checker_fn_path_concat(batt_arena *arena, batt_slice_text a, batt_slice_text b) {
    batt_mut_slice_text out = _batt_new_slice_cap_text(arena, batt_add_i64((int64_t)a->len, (int64_t)b->len), __FILE__, __LINE__);
    {
        batt_slice_text _batt_it_0 = a;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_text x = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_text(out, x, __FILE__, __LINE__);
        }
    }
    {
        batt_slice_text _batt_it_1 = b;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_text x = _batt_it_1->ptr[_batt_i_1];
            _batt_mut_slice_push_text(out, x, __FILE__, __LINE__);
        }
    }
    return _batt_as_ro_slice_text(out);
}

static batt_slice_text batt_m_batt_lang__checker_fn_wild_path(batt_arena *arena) {
    return _batt_as_ro_slice_text(_batt_new_slice_copy_text(arena, (const batt_text[]){ BATT_TEXT("*") }, 1));
}

static bool batt_m_batt_lang__checker_fn_is_wild(batt_arena *, batt_slice_text p) {
    return (((int64_t)p->len == INT64_C(1)) && batt_text_eq(*_batt_slice_ptr_text(p, INT64_C(0), __FILE__, __LINE__), BATT_TEXT("*")));
}

static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_fn_av_add(batt_arena *arena, batt_slice_m_batt_lang__checker_AEntry av, batt_slice_text path, batt_slice_i64 prov) {
    if (prov->len == 0) {
        return av;
    }
    batt_mut_slice_m_batt_lang__checker_AEntry out = _batt_new_slice_cap_m_batt_lang__checker_AEntry(arena, batt_add_i64((int64_t)av->len, INT64_C(1)), __FILE__, __LINE__);
    bool merged = false;
    {
        batt_slice_m_batt_lang__checker_AEntry _batt_it_0 = av;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_AEntry e = _batt_it_0->ptr[_batt_i_0];
            if (!merged && batt_m_batt_lang__checker_fn_path_eq(arena, e.path, path)) {
                _batt_mut_slice_push_m_batt_lang__checker_AEntry(out, (batt_m_batt_lang__checker_AEntry){
                    .path = e.path,
                    .prov = batt_m_batt_lang__checker_fn_prov_union(arena, e.prov, prov),
                }, __FILE__, __LINE__);
                merged = true;
            } else {
                _batt_mut_slice_push_m_batt_lang__checker_AEntry(out, e, __FILE__, __LINE__);
            }
        }
    }
    if (!merged) {
        _batt_mut_slice_push_m_batt_lang__checker_AEntry(out, (batt_m_batt_lang__checker_AEntry){ .path = path, .prov = prov }, __FILE__, __LINE__);
    }
    return _batt_as_ro_slice_m_batt_lang__checker_AEntry(out);
}

static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_fn_av_join(batt_arena *arena, batt_slice_m_batt_lang__checker_AEntry a, batt_slice_m_batt_lang__checker_AEntry b) {
    batt_slice_m_batt_lang__checker_AEntry out = a;
    {
        batt_slice_m_batt_lang__checker_AEntry _batt_it_0 = b;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_AEntry e = _batt_it_0->ptr[_batt_i_0];
            out = batt_m_batt_lang__checker_fn_av_add(arena, out, e.path, e.prov);
        }
    }
    return out;
}

static bool batt_m_batt_lang__checker_fn_av_eq(batt_arena *arena, batt_slice_m_batt_lang__checker_AEntry a, batt_slice_m_batt_lang__checker_AEntry b) {
    if ((int64_t)a->len != (int64_t)b->len) {
        return false;
    }
    {
        batt_slice_m_batt_lang__checker_AEntry _batt_it_0 = a;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_AEntry e = _batt_it_0->ptr[_batt_i_0];
            bool found = false;
            {
                batt_slice_m_batt_lang__checker_AEntry _batt_it_1 = b;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_batt_lang__checker_AEntry f = _batt_it_1->ptr[_batt_i_1];
                    if (batt_m_batt_lang__checker_fn_path_eq(arena, e.path, f.path)) {
                        if (!batt_m_batt_lang__checker_fn_prov_eq(arena, e.prov, f.prov)) {
                            return false;
                        }
                        found = true;
                        break;
                    }
                }
            }
            if (!found) {
                return false;
            }
        }
    }
    return true;
}

static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_fn_av_select(batt_arena *arena, batt_slice_m_batt_lang__checker_AEntry av, batt_text name) {
    batt_slice_m_batt_lang__checker_AEntry out = _batt_as_ro_slice_m_batt_lang__checker_AEntry(_batt_new_slice_empty_m_batt_lang__checker_AEntry(arena));
    {
        batt_slice_m_batt_lang__checker_AEntry _batt_it_0 = av;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_AEntry e = _batt_it_0->ptr[_batt_i_0];
            if (batt_m_batt_lang__checker_fn_is_wild(arena, e.path)) {
                out = batt_m_batt_lang__checker_fn_av_add(arena, out, e.path, e.prov);
            } else if (((int64_t)e.path->len >= INT64_C(1)) && batt_text_eq(*_batt_slice_ptr_text(e.path, INT64_C(0), __FILE__, __LINE__), name)) {
                out = batt_m_batt_lang__checker_fn_av_add(arena, out, _batt_slice_sub_text(arena, e.path, INT64_C(1), false, INT64_C(0), __FILE__, __LINE__), e.prov);
            }
        }
    }
    return out;
}

static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_fn_av_prefix(batt_arena *arena, batt_text name, batt_slice_m_batt_lang__checker_AEntry av) {
    batt_slice_m_batt_lang__checker_AEntry out = _batt_as_ro_slice_m_batt_lang__checker_AEntry(_batt_new_slice_empty_m_batt_lang__checker_AEntry(arena));
    {
        batt_slice_m_batt_lang__checker_AEntry _batt_it_0 = av;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_AEntry e = _batt_it_0->ptr[_batt_i_0];
            out = batt_m_batt_lang__checker_fn_av_add(arena, out, batt_m_batt_lang__checker_fn_path_cons(arena, name, e.path), e.prov);
        }
    }
    return out;
}

static batt_slice_i64 batt_m_batt_lang__checker_fn_av_all(batt_arena *arena, batt_slice_m_batt_lang__checker_AEntry av) {
    batt_slice_i64 out = _batt_as_ro_slice_i64(_batt_new_slice_empty_i64(arena));
    {
        batt_slice_m_batt_lang__checker_AEntry _batt_it_0 = av;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_AEntry e = _batt_it_0->ptr[_batt_i_0];
            out = batt_m_batt_lang__checker_fn_prov_union(arena, out, e.prov);
        }
    }
    return out;
}

static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_fn_av_set_path(batt_arena *arena, batt_slice_m_batt_lang__checker_AEntry av, batt_slice_text path, batt_slice_m_batt_lang__checker_AEntry nv) {
    batt_slice_m_batt_lang__checker_AEntry out = _batt_as_ro_slice_m_batt_lang__checker_AEntry(_batt_new_slice_empty_m_batt_lang__checker_AEntry(arena));
    {
        batt_slice_m_batt_lang__checker_AEntry _batt_it_0 = av;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_AEntry e = _batt_it_0->ptr[_batt_i_0];
            if (batt_m_batt_lang__checker_fn_is_wild(arena, e.path) || !batt_m_batt_lang__checker_fn_path_has_prefix(arena, e.path, path)) {
                out = batt_m_batt_lang__checker_fn_av_add(arena, out, e.path, e.prov);
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_AEntry _batt_it_1 = nv;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_AEntry e = _batt_it_1->ptr[_batt_i_1];
            out = batt_m_batt_lang__checker_fn_av_add(arena, out, batt_m_batt_lang__checker_fn_path_concat(arena, path, e.path), e.prov);
        }
    }
    return out;
}

static batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_Checker_type_at_path(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_Type t, batt_slice_text path) {
    batt_m_batt_lang__checker_Type cur = t;
    {
        batt_slice_text _batt_it_0 = path;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_text seg = _batt_it_0->ptr[_batt_i_0];
            if (((batt_text_eq(seg, BATT_TEXT("*")) || cur.is_ptr) || cur.is_slice) || (cur.type_id < INT64_C(0))) {
                return cur;
            }
            int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__), cur.type_id, __FILE__, __LINE__);
            batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__);
            if (nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) {
                batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_fn_find_field(arena, nt, seg);
                if (!_batt_m_1.ok) {
                    return cur;
                }
                int64_t fidx = _batt_m_1.value;
                cur = _batt_slice_ptr_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__)->typ;
            } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
                batt_opt_i64 _batt_m_2 = batt_m_batt_lang__checker_fn_find_variant(arena, nt, seg);
                if (!_batt_m_2.ok) {
                    return cur;
                }
                int64_t vidx = _batt_m_2.value;
                cur = _batt_slice_ptr_m_batt_lang__checker_VariantInfo(nt.variants, vidx, __FILE__, __LINE__)->payload;
            } else {
                return cur;
            }
        }
    }
    return cur;
}

static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_Checker_av_strip(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__checker_AEntry av, batt_m_batt_lang__checker_Type t) {
    batt_slice_m_batt_lang__checker_AEntry out = _batt_as_ro_slice_m_batt_lang__checker_AEntry(_batt_new_slice_empty_m_batt_lang__checker_AEntry(arena));
    {
        batt_slice_m_batt_lang__checker_AEntry _batt_it_0 = av;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_AEntry e = _batt_it_0->ptr[_batt_i_0];
            if (batt_m_batt_lang__checker_fn_is_wild(arena, e.path)) {
                out = batt_m_batt_lang__checker_fn_av_join(arena, out, batt_m_batt_lang__checker_Checker_av_expand(arena, self, t, e.prov, _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena))));
                continue;
            }
            batt_m_batt_lang__checker_Type pt = batt_m_batt_lang__checker_Checker_type_at_path(arena, self, t, e.path);
            if (batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__), pt)) {
                out = batt_m_batt_lang__checker_fn_av_add(arena, out, e.path, e.prov);
            }
        }
    }
    return out;
}

static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_Checker_av_expand(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_Type t, batt_slice_i64 prov, batt_slice_text prefix) {
    if (!batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__), t)) {
        return batt_m_batt_lang__checker_fn_no_av(arena);
    }
    if ((t.is_ptr || t.is_slice) || (t.type_id < INT64_C(0))) {
        return _batt_as_ro_slice_m_batt_lang__checker_AEntry(_batt_new_slice_copy_m_batt_lang__checker_AEntry(arena, (const batt_m_batt_lang__checker_AEntry[]){ (batt_m_batt_lang__checker_AEntry){ .path = prefix, .prov = prov } }, 1));
    }
    int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__), t.type_id, __FILE__, __LINE__);
    batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__);
    batt_slice_m_batt_lang__checker_AEntry out = _batt_as_ro_slice_m_batt_lang__checker_AEntry(_batt_new_slice_empty_m_batt_lang__checker_AEntry(arena));
    if (nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) {
        {
            batt_slice_m_batt_lang__checker_FieldInfo _batt_it_0 = nt.fields;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_batt_lang__checker_FieldInfo f = _batt_it_0->ptr[_batt_i_0];
                out = batt_m_batt_lang__checker_fn_av_join(arena, out, batt_m_batt_lang__checker_Checker_av_expand(arena, self, f.typ, prov, batt_m_batt_lang__checker_fn_path_concat(arena, prefix, _batt_as_ro_slice_text(_batt_new_slice_copy_text(arena, (const batt_text[]){ f.name }, 1)))));
            }
        }
    }
    if (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
        {
            batt_slice_m_batt_lang__checker_VariantInfo _batt_it_1 = nt.variants;
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                batt_m_batt_lang__checker_VariantInfo v = _batt_it_1->ptr[_batt_i_1];
                if (v.has_payload) {
                    out = batt_m_batt_lang__checker_fn_av_join(arena, out, batt_m_batt_lang__checker_Checker_av_expand(arena, self, v.payload, prov, batt_m_batt_lang__checker_fn_path_concat(arena, prefix, _batt_as_ro_slice_text(_batt_new_slice_copy_text(arena, (const batt_text[]){ v.name }, 1)))));
                }
            }
        }
    }
    if (out->len == 0) {
        return _batt_as_ro_slice_m_batt_lang__checker_AEntry(_batt_new_slice_copy_m_batt_lang__checker_AEntry(arena, (const batt_m_batt_lang__checker_AEntry[]){ (batt_m_batt_lang__checker_AEntry){ .path = prefix, .prov = prov } }, 1));
    }
    return out;
}

static batt_slice_i64 batt_m_batt_lang__checker_Checker_an_contents_of(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_slice_i64 prov) {
    batt_slice_i64 out = _batt_as_ro_slice_i64(_batt_new_slice_empty_i64(arena));
    {
        batt_slice_i64 _batt_it_0 = prov;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t id = _batt_it_0->ptr[_batt_i_0];
            if ((id >= INT64_C(0)) && (id < (int64_t)(*(&self->an_contents))->len)) {
                out = batt_m_batt_lang__checker_fn_prov_union(arena, out, _batt_slice_ptr_m_batt_lang__checker_AProv(self->an_contents, id, __FILE__, __LINE__)->ids);
            }
        }
    }
    return out;
}

static batt_slice_i64 batt_m_batt_lang__checker_fn_av_ref(batt_arena *arena, batt_slice_m_batt_lang__checker_AEntry av) {
    batt_slice_i64 out = _batt_as_ro_slice_i64(_batt_new_slice_empty_i64(arena));
    {
        batt_slice_m_batt_lang__checker_AEntry _batt_it_0 = av;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_AEntry e = _batt_it_0->ptr[_batt_i_0];
            if ((e.path->len == 0) || batt_m_batt_lang__checker_fn_is_wild(arena, e.path)) {
                out = batt_m_batt_lang__checker_fn_prov_union(arena, out, e.prov);
            }
        }
    }
    return out;
}

static void batt_m_batt_lang__checker_Checker_an_mark(batt_arena *, batt_m_batt_lang__checker_Checker *self, int64_t id) {
    if ((id >= INT64_C(0)) && (id < self->an_origin_cnt)) {
        _batt_mut_slice_set_bool(self->an_used, id, true, __FILE__, __LINE__);
    }
}

static void batt_m_batt_lang__checker_Checker_an_write_through(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_i64 prov) {
    {
        batt_slice_i64 _batt_it_0 = prov;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t id = _batt_it_0->ptr[_batt_i_0];
            batt_m_batt_lang__checker_Checker_an_mark(arena, self, id);
        }
    }
}

static void batt_m_batt_lang__checker_Checker_an_escape(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_i64 prov) {
    batt_m_batt_lang__checker_Checker_an_write_through(arena, self, batt_m_batt_lang__checker_Checker_an_reachable(arena, self, prov));
}

static batt_slice_i64 batt_m_batt_lang__checker_Checker_an_reachable(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_slice_i64 prov) {
    batt_mut_slice_bool seen = _batt_new_slice_fill_bool(arena, false, (int64_t)(*(&self->an_contents))->len, __FILE__, __LINE__);
    batt_slice_i64 out = _batt_as_ro_slice_i64(_batt_new_slice_empty_i64(arena));
    batt_slice_i64 work = prov;
    while (!(work->len == 0)) {
        batt_slice_i64 next = _batt_as_ro_slice_i64(_batt_new_slice_empty_i64(arena));
        {
            batt_slice_i64 _batt_it_0 = work;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                int64_t id = _batt_it_0->ptr[_batt_i_0];
                if (((id < INT64_C(0)) || (id >= (int64_t)seen->len)) || _batt_mut_slice_get_bool(seen, id, __FILE__, __LINE__)) {
                    continue;
                }
                _batt_mut_slice_set_bool(seen, id, true, __FILE__, __LINE__);
                out = batt_m_batt_lang__checker_fn_prov_union(arena, out, batt_m_batt_lang__checker_fn_prov_one(arena, id));
                next = batt_m_batt_lang__checker_fn_prov_union(arena, next, _batt_slice_ptr_m_batt_lang__checker_AProv(self->an_contents, id, __FILE__, __LINE__)->ids);
            }
        }
        work = next;
    }
    return out;
}

static void batt_m_batt_lang__checker_Checker_an_pass(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_i64 prov, bool self_call, int64_t target) {
    if (!self_call) {
        batt_m_batt_lang__checker_Checker_an_escape(arena, self, prov);
        return;
    }
    if ((target >= INT64_C(0)) && (target < (int64_t)(*(&self->an_self_pass))->len)) {
        batt_slice_i64 ids = batt_m_batt_lang__checker_fn_prov_union(arena, _batt_mut_slice_ptr_m_batt_lang__checker_AProv(self->an_self_pass, target, __FILE__, __LINE__)->ids, batt_m_batt_lang__checker_Checker_an_reachable(arena, self, prov));
        _batt_mut_slice_set_m_batt_lang__checker_AProv(self->an_self_pass, target, (batt_m_batt_lang__checker_AProv){ .ids = ids }, __FILE__, __LINE__);
    }
}

static bool batt_m_batt_lang__checker_Checker_an_is_self_call(batt_arena *, const batt_m_batt_lang__checker_Checker *self, int64_t fid) {
    return (((self->an_on && !self->in_anon_fn) && (fid >= INT64_C(0))) && (fid == self->cur_func_id));
}

static void batt_m_batt_lang__checker_Checker_an_settle_self_pass(batt_arena *arena, batt_m_batt_lang__checker_Checker *self) {
    bool changed = true;
    while (changed) {
        changed = false;
        {
            int64_t _batt_e_0 = self->an_origin_cnt;
            for (int64_t t = INT64_C(0); t < _batt_e_0; t++) {
                if (!_batt_mut_slice_get_bool(self->an_used, t, __FILE__, __LINE__)) {
                    continue;
                }
                {
                    batt_slice_i64 _batt_it_1 = _batt_mut_slice_ptr_m_batt_lang__checker_AProv(self->an_self_pass, t, __FILE__, __LINE__)->ids;
                    for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                        int64_t id = _batt_it_1->ptr[_batt_i_1];
                        if ((id < self->an_origin_cnt) && !_batt_mut_slice_get_bool(self->an_used, id, __FILE__, __LINE__)) {
                            batt_m_batt_lang__checker_Checker_an_mark(arena, self, id);
                            changed = true;
                        }
                    }
                }
            }
        }
    }
}

static void batt_m_batt_lang__checker_Checker_an_store(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_i64 base, batt_slice_i64 val) {
    batt_m_batt_lang__checker_Checker_an_write_through(arena, self, base);
    if (val->len == 0) {
        return;
    }
    {
        batt_slice_i64 _batt_it_0 = base;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t id = _batt_it_0->ptr[_batt_i_0];
            if ((id >= INT64_C(0)) && (id < (int64_t)(*(&self->an_contents))->len)) {
                _batt_mut_slice_set_m_batt_lang__checker_AProv(self->an_contents, id, (batt_m_batt_lang__checker_AProv){
                    .ids = batt_m_batt_lang__checker_fn_prov_union(arena, _batt_mut_slice_ptr_m_batt_lang__checker_AProv(self->an_contents, id, __FILE__, __LINE__)->ids, val),
                }, __FILE__, __LINE__);
                if (id < self->an_origin_cnt) {
                    batt_m_batt_lang__checker_Checker_an_escape(arena, self, val);
                }
            }
        }
    }
}

static int64_t batt_m_batt_lang__checker_Checker_an_region(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos) {
    batt_text key = batt_text_join(arena, (const batt_text[]){ pos.file, BATT_TEXT(":"), batt_i64_to_text(arena, pos.line), BATT_TEXT(":"), batt_i64_to_text(arena, pos.col) }, 5);
    {
        batt_mut_slice_m_batt_lang__checker_ASite _batt_it_0 = self->an_sites;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_ASite *st = &_batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(*(&st->key), key)) {
                return batt_add_i64(self->an_origin_cnt, i);
            }
        }
    }
    int64_t id = (int64_t)(*(&self->an_contents))->len;
    batt_mut_slice_m_batt_lang__checker_ASite sites = _batt_new_slice_cap_m_batt_lang__checker_ASite(arena, batt_add_i64((int64_t)(*(&self->an_sites))->len, INT64_C(1)), __FILE__, __LINE__);
    {
        batt_mut_slice_m_batt_lang__checker_ASite _batt_it_1 = self->an_sites;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_ASite st = _batt_it_1->ptr[_batt_i_1];
            _batt_mut_slice_push_m_batt_lang__checker_ASite(sites, st, __FILE__, __LINE__);
        }
    }
    _batt_mut_slice_push_m_batt_lang__checker_ASite(sites, (batt_m_batt_lang__checker_ASite){ .key = key, .typ = batt_m_batt_lang__checker_fn_void_type(arena) }, __FILE__, __LINE__);
    self->an_sites = sites;
    batt_mut_slice_m_batt_lang__checker_AProv cs = _batt_new_slice_cap_m_batt_lang__checker_AProv(arena, batt_add_i64(id, INT64_C(1)), __FILE__, __LINE__);
    {
        batt_mut_slice_m_batt_lang__checker_AProv _batt_it_2 = self->an_contents;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__checker_AProv c = _batt_it_2->ptr[_batt_i_2];
            _batt_mut_slice_push_m_batt_lang__checker_AProv(cs, c, __FILE__, __LINE__);
        }
    }
    _batt_mut_slice_push_m_batt_lang__checker_AProv(cs, (batt_m_batt_lang__checker_AProv){ .ids = _batt_as_ro_slice_i64(_batt_new_slice_empty_i64(arena)) }, __FILE__, __LINE__);
    self->an_contents = cs;
    return id;
}

static void batt_m_batt_lang__checker_Checker_an_note_alloc(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_Type t) {
    if (!self->an_on) {
        return;
    }
    int64_t i = batt_sub_i64(batt_m_batt_lang__checker_Checker_an_region(arena, self, pos), self->an_origin_cnt);
    _batt_mut_slice_set_m_batt_lang__checker_ASite(self->an_sites, i, (batt_m_batt_lang__checker_ASite){
        .key = _batt_mut_slice_ptr_m_batt_lang__checker_ASite(self->an_sites, i, __FILE__, __LINE__)->key,
        .typ = t,
    }, __FILE__, __LINE__);
}

static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_Checker_an_alloc(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_util__diag_Pos pos, batt_slice_m_batt_lang__checker_AEntry inner) {
    int64_t id = batt_m_batt_lang__checker_Checker_an_region(arena, self, pos);
    batt_m_batt_lang__checker_Type t = _batt_mut_slice_ptr_m_batt_lang__checker_ASite(self->an_sites, batt_sub_i64(id, self->an_origin_cnt), __FILE__, __LINE__)->typ;
    batt_slice_i64 kept = batt_m_batt_lang__checker_fn_av_all(arena, inner);
    if (t.type_id >= INT64_C(0)) {
        kept = batt_m_batt_lang__checker_fn_av_all(arena, batt_m_batt_lang__checker_Checker_av_strip(arena, self, inner, t));
    }
    if (!(kept->len == 0)) {
        _batt_mut_slice_set_m_batt_lang__checker_AProv(self->an_contents, id, (batt_m_batt_lang__checker_AProv){
            .ids = batt_m_batt_lang__checker_fn_prov_union(arena, _batt_mut_slice_ptr_m_batt_lang__checker_AProv(self->an_contents, id, __FILE__, __LINE__)->ids, kept),
        }, __FILE__, __LINE__);
    }
    return _batt_as_ro_slice_m_batt_lang__checker_AEntry(_batt_new_slice_copy_m_batt_lang__checker_AEntry(arena, (const batt_m_batt_lang__checker_AEntry[]){
        (batt_m_batt_lang__checker_AEntry){
            .path = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)),
            .prov = batt_m_batt_lang__checker_fn_prov_one(arena, id),
        },
    }, 1));
}

static batt_mut_slice_m_batt_lang__checker_AProv batt_m_batt_lang__checker_fn_copy_contents(batt_arena *arena, batt_slice_m_batt_lang__checker_AProv c) {
    batt_mut_slice_m_batt_lang__checker_AProv out = _batt_new_slice_cap_m_batt_lang__checker_AProv(arena, (int64_t)c->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_AProv _batt_it_0 = c;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_AProv x = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_m_batt_lang__checker_AProv(out, x, __FILE__, __LINE__);
        }
    }
    return out;
}

static batt_m_batt_lang__checker_AState batt_m_batt_lang__checker_Checker_an_snapshot(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self) {
    batt_mut_slice_m_batt_lang__checker_AVal vs = _batt_new_slice_cap_m_batt_lang__checker_AVal(arena, self->var_cnt, __FILE__, __LINE__);
    {
        int64_t _batt_e_0 = self->var_cnt;
        for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
            _batt_mut_slice_push_m_batt_lang__checker_AVal(vs, (batt_m_batt_lang__checker_AVal){
                .es = _batt_slice_ptr_m_batt_lang__checker_VarInfo(self->vars, i, __FILE__, __LINE__)->av,
            }, __FILE__, __LINE__);
        }
    }
    return (batt_m_batt_lang__checker_AState){
        .reach = self->an_reach,
        .vars = _batt_as_ro_slice_m_batt_lang__checker_AVal(vs),
        .contents = _batt_as_ro_slice_m_batt_lang__checker_AProv(batt_m_batt_lang__checker_fn_copy_contents(arena, self->an_contents)),
    };
}

static void batt_m_batt_lang__checker_Checker_an_restore(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_AState st) {
    self->an_reach = st.reach;
    int64_t n = (int64_t)st.vars->len;
    {
        int64_t _batt_e_0 = self->var_cnt;
        for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
            if (i < n) {
                batt_m_batt_lang__checker_VarInfo v = _batt_mut_slice_get_m_batt_lang__checker_VarInfo(self->vars, i, __FILE__, __LINE__);
                _batt_mut_slice_set_m_batt_lang__checker_VarInfo(self->vars, i, (batt_m_batt_lang__checker_VarInfo){
                    .name = v.name,
                    .typ = v.typ,
                    .is_mut = v.is_mut,
                    .is_param = v.is_param,
                    .ro_view = v.ro_view,
                    .decl_depth = v.decl_depth,
                    .val_depth = v.val_depth,
                    .write_depth = v.write_depth,
                    .scope_level = v.scope_level,
                    .av = _batt_slice_ptr_m_batt_lang__checker_AVal(st.vars, i, __FILE__, __LINE__)->es,
                }, __FILE__, __LINE__);
            }
        }
    }
    if (!st.reach) {
        return;
    }
    int64_t cn = (int64_t)(*(&self->an_contents))->len;
    if ((int64_t)st.contents->len > cn) {
        cn = (int64_t)st.contents->len;
    }
    batt_mut_slice_m_batt_lang__checker_AProv cs = _batt_new_slice_cap_m_batt_lang__checker_AProv(arena, cn, __FILE__, __LINE__);
    {
        int64_t _batt_e_1 = cn;
        for (int64_t i = INT64_C(0); i < _batt_e_1; i++) {
            if (i < (int64_t)st.contents->len) {
                _batt_mut_slice_push_m_batt_lang__checker_AProv(cs, _batt_slice_get_m_batt_lang__checker_AProv(st.contents, i, __FILE__, __LINE__), __FILE__, __LINE__);
            } else {
                _batt_mut_slice_push_m_batt_lang__checker_AProv(cs, (batt_m_batt_lang__checker_AProv){ .ids = _batt_as_ro_slice_i64(_batt_new_slice_empty_i64(arena)) }, __FILE__, __LINE__);
            }
        }
    }
    self->an_contents = cs;
}

static batt_slice_m_batt_lang__checker_AProv batt_m_batt_lang__checker_fn_join_contents(batt_arena *arena, batt_slice_m_batt_lang__checker_AProv a, batt_slice_m_batt_lang__checker_AProv b) {
    int64_t n = (int64_t)a->len;
    if ((int64_t)b->len > n) {
        n = (int64_t)b->len;
    }
    batt_mut_slice_m_batt_lang__checker_AProv out = _batt_new_slice_cap_m_batt_lang__checker_AProv(arena, n, __FILE__, __LINE__);
    {
        int64_t _batt_e_0 = n;
        for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
            batt_slice_i64 ids = _batt_as_ro_slice_i64(_batt_new_slice_empty_i64(arena));
            if (i < (int64_t)a->len) {
                ids = _batt_slice_ptr_m_batt_lang__checker_AProv(a, i, __FILE__, __LINE__)->ids;
            }
            if (i < (int64_t)b->len) {
                ids = batt_m_batt_lang__checker_fn_prov_union(arena, ids, _batt_slice_ptr_m_batt_lang__checker_AProv(b, i, __FILE__, __LINE__)->ids);
            }
            _batt_mut_slice_push_m_batt_lang__checker_AProv(out, (batt_m_batt_lang__checker_AProv){ .ids = ids }, __FILE__, __LINE__);
        }
    }
    return _batt_as_ro_slice_m_batt_lang__checker_AProv(out);
}

static batt_m_batt_lang__checker_AState batt_m_batt_lang__checker_fn_an_join(batt_arena *arena, batt_m_batt_lang__checker_AState a, batt_m_batt_lang__checker_AState b) {
    if (!a.reach) {
        return b;
    }
    if (!b.reach) {
        return a;
    }
    int64_t n = (int64_t)a.vars->len;
    if ((int64_t)b.vars->len < n) {
        n = (int64_t)b.vars->len;
    }
    batt_mut_slice_m_batt_lang__checker_AVal vs = _batt_new_slice_cap_m_batt_lang__checker_AVal(arena, n, __FILE__, __LINE__);
    {
        int64_t _batt_e_0 = n;
        for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
            _batt_mut_slice_push_m_batt_lang__checker_AVal(vs, (batt_m_batt_lang__checker_AVal){
                .es = batt_m_batt_lang__checker_fn_av_join(arena, _batt_slice_ptr_m_batt_lang__checker_AVal(a.vars, i, __FILE__, __LINE__)->es, _batt_slice_ptr_m_batt_lang__checker_AVal(b.vars, i, __FILE__, __LINE__)->es),
            }, __FILE__, __LINE__);
        }
    }
    return (batt_m_batt_lang__checker_AState){
        .reach = true,
        .vars = _batt_as_ro_slice_m_batt_lang__checker_AVal(vs),
        .contents = batt_m_batt_lang__checker_fn_join_contents(arena, a.contents, b.contents),
    };
}

static bool batt_m_batt_lang__checker_fn_an_state_eq(batt_arena *arena, batt_m_batt_lang__checker_AState a, batt_m_batt_lang__checker_AState b) {
    if (((a.reach != b.reach) || ((int64_t)a.vars->len != (int64_t)b.vars->len)) || ((int64_t)a.contents->len != (int64_t)b.contents->len)) {
        return false;
    }
    {
        batt_slice_m_batt_lang__checker_AVal _batt_it_0 = a.vars;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_AVal v = _batt_it_0->ptr[_batt_i_0];
            if (!batt_m_batt_lang__checker_fn_av_eq(arena, v.es, _batt_slice_ptr_m_batt_lang__checker_AVal(b.vars, i, __FILE__, __LINE__)->es)) {
                return false;
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_AProv _batt_it_1 = a.contents;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t i = (int64_t)_batt_i_1;
            batt_m_batt_lang__checker_AProv c = _batt_it_1->ptr[_batt_i_1];
            if (!batt_m_batt_lang__checker_fn_prov_eq(arena, c.ids, _batt_slice_ptr_m_batt_lang__checker_AProv(b.contents, i, __FILE__, __LINE__)->ids)) {
                return false;
            }
        }
    }
    return true;
}

static batt_m_batt_lang__checker_AState batt_m_batt_lang__checker_fn_unreachable_state(batt_arena *arena) {
    return (batt_m_batt_lang__checker_AState){
        .reach = false,
        .vars = _batt_as_ro_slice_m_batt_lang__checker_AVal(_batt_new_slice_empty_m_batt_lang__checker_AVal(arena)),
        .contents = _batt_as_ro_slice_m_batt_lang__checker_AProv(_batt_new_slice_empty_m_batt_lang__checker_AProv(arena)),
    };
}

static void batt_m_batt_lang__checker_Checker_an_set_var(batt_arena *, batt_m_batt_lang__checker_Checker *self, int64_t vi, batt_slice_m_batt_lang__checker_AEntry av) {
    batt_m_batt_lang__checker_VarInfo v = _batt_mut_slice_get_m_batt_lang__checker_VarInfo(self->vars, vi, __FILE__, __LINE__);
    _batt_mut_slice_set_m_batt_lang__checker_VarInfo(self->vars, vi, (batt_m_batt_lang__checker_VarInfo){
        .name = v.name,
        .typ = v.typ,
        .is_mut = v.is_mut,
        .is_param = v.is_param,
        .ro_view = v.ro_view,
        .decl_depth = v.decl_depth,
        .val_depth = v.val_depth,
        .write_depth = v.write_depth,
        .scope_level = v.scope_level,
        .av = av,
    }, __FILE__, __LINE__);
}

static void batt_m_batt_lang__checker_Checker_an_bind(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_text name, batt_slice_m_batt_lang__checker_AEntry av) {
    if (!self->an_on || batt_text_eq(name, BATT_TEXT("_"))) {
        return;
    }
    {
        batt_opt_i64 _batt_m_0 = batt_m_batt_lang__checker_Checker_lookup_var(arena, self, name);
        if (_batt_m_0.ok) {
            int64_t vi = _batt_m_0.value;
            batt_m_batt_lang__checker_Checker_an_set_var(arena, self, vi, batt_m_batt_lang__checker_Checker_av_strip(arena, self, av, _batt_mut_slice_ptr_m_batt_lang__checker_VarInfo(self->vars, vi, __FILE__, __LINE__)->typ));
        }
    }
}

static void batt_m_batt_lang__checker_Checker_an_return(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__checker_AEntry av, batt_m_batt_lang__checker_Type t) {
    if (!self->an_on) {
        return;
    }
    batt_m_batt_lang__checker_Checker_an_escape(arena, self, batt_m_batt_lang__checker_fn_av_all(arena, batt_m_batt_lang__checker_Checker_av_strip(arena, self, av, t)));
}

static bool batt_m_batt_lang__checker_fn_is_upper_name(batt_arena *, batt_text name) {
    if (batt_text_is_empty(name)) {
        return false;
    }
    uint8_t c = batt_text_byte(name, INT64_C(0));
    return ((c >= (uint8_t)65) && (c <= (uint8_t)90));
}

static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_Checker_an_eval(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *e) {
    {
        const batt_m_batt_lang__ast_Expr *_batt_m_0 = e;
        switch (_batt_m_0->tag) {
        case batt_m_batt_lang__ast_Expr_tag_Ident: {
            batt_m_batt_lang__ast_IdentExpr id = _batt_m_0->data.Ident;
            {
                batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_lookup_var(arena, self, id.name);
                if (_batt_m_1.ok) {
                    int64_t vi = _batt_m_1.value;
                    return _batt_mut_slice_ptr_m_batt_lang__checker_VarInfo(self->vars, vi, __FILE__, __LINE__)->av;
                }
            }
            return batt_m_batt_lang__checker_fn_no_av(arena);
        }
        case batt_m_batt_lang__ast_Expr_tag_SelfExpr: {
            if (self->an_self_origin >= INT64_C(0)) {
                return _batt_as_ro_slice_m_batt_lang__checker_AEntry(_batt_new_slice_copy_m_batt_lang__checker_AEntry(arena, (const batt_m_batt_lang__checker_AEntry[]){
                    (batt_m_batt_lang__checker_AEntry){
                        .path = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)),
                        .prov = batt_m_batt_lang__checker_fn_prov_one(arena, self->an_self_origin),
                    },
                }, 1));
            }
            return batt_m_batt_lang__checker_fn_no_av(arena);
        }
        case batt_m_batt_lang__ast_Expr_tag_Paren: {
            batt_m_batt_lang__ast_ParenExpr x = _batt_m_0->data.Paren;
            return batt_m_batt_lang__checker_Checker_an_eval(arena, self, x.expr);
        }
        case batt_m_batt_lang__ast_Expr_tag_Keep: {
            batt_m_batt_lang__ast_KeepExpr x = _batt_m_0->data.Keep;
            return batt_m_batt_lang__checker_Checker_an_eval(arena, self, x.expr);
        }
        case batt_m_batt_lang__ast_Expr_tag_OrElse: {
            batt_m_batt_lang__ast_OrElseExpr x = _batt_m_0->data.OrElse;
            return batt_m_batt_lang__checker_fn_av_join(arena, batt_m_batt_lang__checker_Checker_an_eval(arena, self, x.expr), batt_m_batt_lang__checker_Checker_an_eval(arena, self, x.fallback));
        }
        case batt_m_batt_lang__ast_Expr_tag_Deref: {
            batt_m_batt_lang__ast_DerefExpr x = _batt_m_0->data.Deref;
            return batt_m_batt_lang__checker_Checker_an_read(arena, self, batt_m_batt_lang__checker_fn_av_ref(arena, batt_m_batt_lang__checker_Checker_an_eval(arena, self, x.expr)));
        }
        case batt_m_batt_lang__ast_Expr_tag_Index: {
            batt_m_batt_lang__ast_IndexExpr x = _batt_m_0->data.Index;
            return batt_m_batt_lang__checker_Checker_an_read(arena, self, batt_m_batt_lang__checker_fn_av_ref(arena, batt_m_batt_lang__checker_Checker_an_eval(arena, self, x.x)));
        }
        case batt_m_batt_lang__ast_Expr_tag_Slice: {
            batt_m_batt_lang__ast_SliceExpr x = _batt_m_0->data.Slice;
            return batt_m_batt_lang__checker_Checker_an_eval(arena, self, x.x);
        }
        case batt_m_batt_lang__ast_Expr_tag_Unary: {
            batt_m_batt_lang__ast_UnaryExpr x = _batt_m_0->data.Unary;
            if (x.op == batt_m_batt_lang__token_Kind_Amp) {
                batt_slice_i64 r = batt_m_batt_lang__checker_Checker_an_place_ref(arena, self, x.expr);
                if (r->len == 0) {
                    return batt_m_batt_lang__checker_fn_no_av(arena);
                }
                return _batt_as_ro_slice_m_batt_lang__checker_AEntry(_batt_new_slice_copy_m_batt_lang__checker_AEntry(arena, (const batt_m_batt_lang__checker_AEntry[]){ (batt_m_batt_lang__checker_AEntry){ .path = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)), .prov = r } }, 1));
            }
            return batt_m_batt_lang__checker_fn_no_av(arena);
        }
        case batt_m_batt_lang__ast_Expr_tag_Selector: {
            batt_m_batt_lang__ast_SelectorExpr s = _batt_m_0->data.Selector;
            if (s.arrow) {
                return batt_m_batt_lang__checker_Checker_an_read(arena, self, batt_m_batt_lang__checker_fn_av_ref(arena, batt_m_batt_lang__checker_Checker_an_eval(arena, self, s.x)));
            }
            return batt_m_batt_lang__checker_fn_av_select(arena, batt_m_batt_lang__checker_Checker_an_eval(arena, self, s.x), s.name);
        }
        case batt_m_batt_lang__ast_Expr_tag_StructLit: {
            batt_m_batt_lang__ast_StructLit sl = _batt_m_0->data.StructLit;
            batt_slice_m_batt_lang__checker_AEntry out = _batt_as_ro_slice_m_batt_lang__checker_AEntry(_batt_new_slice_empty_m_batt_lang__checker_AEntry(arena));
            {
                batt_slice_m_batt_lang__ast_FieldInit _batt_it_2 = sl.fields;
                for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                    batt_m_batt_lang__ast_FieldInit fi = _batt_it_2->ptr[_batt_i_2];
                    out = batt_m_batt_lang__checker_fn_av_join(arena, out, batt_m_batt_lang__checker_fn_av_prefix(arena, fi.name, batt_m_batt_lang__checker_Checker_an_eval(arena, self, fi.value)));
                }
            }
            return out;
        }
        case batt_m_batt_lang__ast_Expr_tag_New: {
            batt_m_batt_lang__ast_NewExpr x = _batt_m_0->data.New;
            return batt_m_batt_lang__checker_Checker_an_alloc(arena, self, x.pos, batt_m_batt_lang__checker_Checker_an_eval(arena, self, x.expr));
        }
        case batt_m_batt_lang__ast_Expr_tag_NewSlice: {
            batt_m_batt_lang__ast_NewSliceExpr x = _batt_m_0->data.NewSlice;
            batt_slice_m_batt_lang__checker_AEntry inner = _batt_as_ro_slice_m_batt_lang__checker_AEntry(_batt_new_slice_empty_m_batt_lang__checker_AEntry(arena));
            {
                batt_slice_m_batt_lang__ast_Expr _batt_it_3 = x.elems;
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                    const batt_m_batt_lang__ast_Expr *el = &_batt_it_3->ptr[_batt_i_3];
                    inner = batt_m_batt_lang__checker_fn_av_join(arena, inner, batt_m_batt_lang__checker_Checker_an_eval(arena, self, el));
                }
            }
            {
                batt_m_batt_lang__ast_OptExpr _batt_m_4 = x.init;
                if (_batt_m_4.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                    const batt_m_batt_lang__ast_Expr *iv = _batt_m_4.data.Some;
                    inner = batt_m_batt_lang__checker_fn_av_join(arena, inner, batt_m_batt_lang__checker_Checker_an_eval(arena, self, iv));
                }
            }
            return batt_m_batt_lang__checker_Checker_an_alloc(arena, self, x.pos, inner);
        }
        case batt_m_batt_lang__ast_Expr_tag_Call: {
            batt_m_batt_lang__ast_CallExpr c = _batt_m_0->data.Call;
            {
                const batt_m_batt_lang__ast_Expr *_batt_m_5 = c.callee;
                if (_batt_m_5->tag == batt_m_batt_lang__ast_Expr_tag_Selector) {
                    batt_m_batt_lang__ast_SelectorExpr cs = _batt_m_5->data.Selector;
                    if ((!cs.arrow && !cs.mutate) && (batt_text_eq(cs.name, BATT_TEXT("first")) || batt_text_eq(cs.name, BATT_TEXT("last")))) {
                        return batt_m_batt_lang__checker_Checker_an_read(arena, self, batt_m_batt_lang__checker_fn_av_ref(arena, batt_m_batt_lang__checker_Checker_an_eval(arena, self, cs.x)));
                    }
                    if ((((!cs.arrow && !cs.mutate) && batt_m_batt_lang__checker_fn_is_upper_name(arena, cs.name)) && ((int64_t)c.pure_args->len == INT64_C(1))) && !c.has_semi) {
                        bool is_var_recv = false;
                        {
                            const batt_m_batt_lang__ast_Expr *_batt_m_6 = cs.x;
                            if (_batt_m_6->tag == batt_m_batt_lang__ast_Expr_tag_Ident) {
                                batt_m_batt_lang__ast_IdentExpr rid = _batt_m_6->data.Ident;
                                {
                                    batt_opt_i64 _batt_m_7 = batt_m_batt_lang__checker_Checker_lookup_var(arena, self, rid.name);
                                    if (_batt_m_7.ok) {
                                        is_var_recv = true;
                                    }
                                }
                            }
                        }
                        if (!is_var_recv) {
                            return batt_m_batt_lang__checker_fn_av_prefix(arena, cs.name, batt_m_batt_lang__checker_Checker_an_eval(arena, self, _batt_slice_ptr_m_batt_lang__ast_CallArg(c.pure_args, INT64_C(0), __FILE__, __LINE__)->expr));
                        }
                    }
                }
            }
            return batt_m_batt_lang__checker_fn_no_av(arena);
        }
        default: {
            return batt_m_batt_lang__checker_fn_no_av(arena);
        }
        }
    }
}

static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_Checker_an_read(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self, batt_slice_i64 prov) {
    batt_slice_i64 c = batt_m_batt_lang__checker_Checker_an_contents_of(arena, self, prov);
    if (c->len == 0) {
        return batt_m_batt_lang__checker_fn_no_av(arena);
    }
    return _batt_as_ro_slice_m_batt_lang__checker_AEntry(_batt_new_slice_copy_m_batt_lang__checker_AEntry(arena, (const batt_m_batt_lang__checker_AEntry[]){ (batt_m_batt_lang__checker_AEntry){ .path = batt_m_batt_lang__checker_fn_wild_path(arena), .prov = c } }, 1));
}

static batt_slice_i64 batt_m_batt_lang__checker_Checker_an_place_ref(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *e) {
    {
        const batt_m_batt_lang__ast_Expr *_batt_m_0 = e;
        switch (_batt_m_0->tag) {
        case batt_m_batt_lang__ast_Expr_tag_Paren: {
            batt_m_batt_lang__ast_ParenExpr x = _batt_m_0->data.Paren;
            return batt_m_batt_lang__checker_Checker_an_place_ref(arena, self, x.expr);
        }
        case batt_m_batt_lang__ast_Expr_tag_Deref: {
            batt_m_batt_lang__ast_DerefExpr x = _batt_m_0->data.Deref;
            return batt_m_batt_lang__checker_fn_av_ref(arena, batt_m_batt_lang__checker_Checker_an_eval(arena, self, x.expr));
        }
        case batt_m_batt_lang__ast_Expr_tag_Index: {
            batt_m_batt_lang__ast_IndexExpr x = _batt_m_0->data.Index;
            return batt_m_batt_lang__checker_fn_av_ref(arena, batt_m_batt_lang__checker_Checker_an_eval(arena, self, x.x));
        }
        case batt_m_batt_lang__ast_Expr_tag_Selector: {
            batt_m_batt_lang__ast_SelectorExpr s = _batt_m_0->data.Selector;
            if (s.arrow) {
                return batt_m_batt_lang__checker_fn_av_ref(arena, batt_m_batt_lang__checker_Checker_an_eval(arena, self, s.x));
            }
            return batt_m_batt_lang__checker_Checker_an_place_ref(arena, self, s.x);
        }
        default: {
            return _batt_as_ro_slice_i64(_batt_new_slice_empty_i64(arena));
        }
        }
    }
}

static batt_slice_m_batt_lang__checker_AEntry batt_m_batt_lang__checker_Checker_an_pat_av(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *target, batt_text variant, bool is_ptr) {
    if (is_ptr) {
        batt_slice_i64 r = batt_m_batt_lang__checker_Checker_an_place_ref(arena, self, target);
        if (r->len == 0) {
            return batt_m_batt_lang__checker_fn_no_av(arena);
        }
        return _batt_as_ro_slice_m_batt_lang__checker_AEntry(_batt_new_slice_copy_m_batt_lang__checker_AEntry(arena, (const batt_m_batt_lang__checker_AEntry[]){ (batt_m_batt_lang__checker_AEntry){ .path = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)), .prov = r } }, 1));
    }
    if (batt_text_is_empty(variant)) {
        return batt_m_batt_lang__checker_Checker_an_eval(arena, self, target);
    }
    return batt_m_batt_lang__checker_fn_av_select(arena, batt_m_batt_lang__checker_Checker_an_eval(arena, self, target), variant);
}

static batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_Checker_an_ret_type(batt_arena *arena, const batt_m_batt_lang__checker_Checker *self) {
    if (self->in_anon_fn) {
        return (&self->anon_sig)->return_type;
    }
    if (self->cur_func_id >= INT64_C(0)) {
        return (&_batt_slice_ptr_m_batt_lang__checker_FuncInfo(self->funcs, self->cur_func_id, __FILE__, __LINE__)->sig)->return_type;
    }
    return batt_m_batt_lang__checker_fn_void_type(arena);
}

static void batt_m_batt_lang__checker_Checker_an_assign(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_AssignStmt s, batt_m_batt_lang__checker_Type t) {
    batt_slice_m_batt_lang__checker_AEntry nv = batt_m_batt_lang__checker_Checker_av_strip(arena, self, batt_m_batt_lang__checker_Checker_an_eval(arena, self, s.value), t);
    batt_slice_i64 val = batt_m_batt_lang__checker_fn_av_all(arena, nv);
    {
        batt_m_batt_lang__ast_AssignTarget _batt_m_0 = s.target;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__ast_AssignTarget_tag_Var: {
            batt_slice_text names = _batt_m_0.data.Var;
            batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_lookup_var(arena, self, _batt_slice_get_text(names, INT64_C(0), __FILE__, __LINE__));
            if (!_batt_m_1.ok) {
                return;
            }
            int64_t vi = _batt_m_1.value;
            batt_m_batt_lang__checker_VarInfo v = _batt_mut_slice_get_m_batt_lang__checker_VarInfo(self->vars, vi, __FILE__, __LINE__);
            batt_m_batt_lang__checker_Checker_an_set_var(arena, self, vi, batt_m_batt_lang__checker_fn_av_set_path(arena, v.av, _batt_slice_sub_text(arena, names, INT64_C(1), false, INT64_C(0), __FILE__, __LINE__), nv));
            break;
        }
        case batt_m_batt_lang__ast_AssignTarget_tag_Deref: {
            const batt_m_batt_lang__ast_Expr *e = _batt_m_0.data.Deref;
            batt_m_batt_lang__checker_Checker_an_store(arena, self, batt_m_batt_lang__checker_fn_av_ref(arena, batt_m_batt_lang__checker_Checker_an_eval(arena, self, e)), val);
            break;
        }
        case batt_m_batt_lang__ast_AssignTarget_tag_Index: {
            batt_m_batt_lang__ast_IndexTarget ix = _batt_m_0.data.Index;
            batt_opt_i64 _batt_m_2 = batt_m_batt_lang__checker_Checker_lookup_var(arena, self, ix.name);
            if (!_batt_m_2.ok) {
                return;
            }
            int64_t vi = _batt_m_2.value;
            batt_m_batt_lang__checker_Checker_an_store(arena, self, batt_m_batt_lang__checker_fn_av_ref(arena, _batt_mut_slice_ptr_m_batt_lang__checker_VarInfo(self->vars, vi, __FILE__, __LINE__)->av), val);
            break;
        }
        case batt_m_batt_lang__ast_AssignTarget_tag_PtrField: {
            batt_m_batt_lang__ast_PtrFieldTarget pf = _batt_m_0.data.PtrField;
            batt_slice_m_batt_lang__checker_AEntry base = batt_m_batt_lang__checker_fn_no_av(arena);
            if (batt_text_eq(pf.ptr_name, BATT_TEXT("self"))) {
                if (self->an_self_origin >= INT64_C(0)) {
                    base = _batt_as_ro_slice_m_batt_lang__checker_AEntry(_batt_new_slice_copy_m_batt_lang__checker_AEntry(arena, (const batt_m_batt_lang__checker_AEntry[]){
                        (batt_m_batt_lang__checker_AEntry){
                            .path = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)),
                            .prov = batt_m_batt_lang__checker_fn_prov_one(arena, self->an_self_origin),
                        },
                    }, 1));
                }
            } else {
                {
                    batt_opt_i64 _batt_m_3 = batt_m_batt_lang__checker_Checker_lookup_var(arena, self, pf.ptr_name);
                    if (_batt_m_3.ok) {
                        int64_t vi = _batt_m_3.value;
                        base = _batt_mut_slice_ptr_m_batt_lang__checker_VarInfo(self->vars, vi, __FILE__, __LINE__)->av;
                    }
                }
            }
            batt_slice_i64 target = batt_m_batt_lang__checker_fn_av_ref(arena, base);
            {
                batt_m_batt_lang__ast_OptExpr _batt_m_4 = pf.index;
                switch (_batt_m_4.tag) {
                case batt_m_batt_lang__ast_OptExpr_tag_Some: {
                    batt_m_batt_lang__checker_Checker_an_store(arena, self, batt_m_batt_lang__checker_fn_av_ref(arena, batt_m_batt_lang__checker_Checker_an_read(arena, self, target)), val);
                    break;
                }
                case batt_m_batt_lang__ast_OptExpr_tag_None: {
                    batt_m_batt_lang__checker_Checker_an_store(arena, self, target, val);
                    break;
                }
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_AssignTarget_tag_Chain: {
            const batt_m_batt_lang__ast_Expr *lhs = _batt_m_0.data.Chain;
            batt_m_batt_lang__checker_Checker_an_store(arena, self, batt_m_batt_lang__checker_Checker_an_place_ref(arena, self, lhs), val);
            break;
        }
        }
    }
}

static void batt_m_batt_lang__checker_Checker_an_report(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_text names, batt_slice_m_util__diag_Pos poss, batt_slice_bool is_value, batt_text self_name, batt_m_util__diag_Pos self_pos) {
    batt_m_batt_lang__checker_Checker_an_settle_self_pass(arena, self);
    bool generic = batt_m_batt_lang__checker_Checker_in_generic_module(arena, self);
    {
        int64_t _batt_e_0 = self->an_origin_cnt;
        for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
            if (_batt_mut_slice_get_bool(self->an_used, i, __FILE__, __LINE__) && !generic) {
                continue;
            }
            batt_text recur = BATT_TEXT("");
            {
                batt_mut_slice_m_batt_lang__checker_AProv _batt_it_1 = self->an_self_pass;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_batt_lang__checker_AProv *p = &_batt_it_1->ptr[_batt_i_1];
                    {
                        batt_slice_i64 _batt_it_2 = p->ids;
                        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                            int64_t id = _batt_it_2->ptr[_batt_i_2];
                            if (id == i) {
                                recur = BATT_TEXT("; passing it on to the function itself does not count, because nothing uses it there either");
                            }
                        }
                    }
                }
            }
            batt_m_util__diag_Pos pos = self_pos;
            batt_text msg = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'#' on method '"), self_name, BATT_TEXT("' is never used: it does not write through 'self', pass it with '#', or return / store it as a writable reference (declare it without '#'"), recur, BATT_TEXT(")") }, 5);
            if (i != self->an_self_origin) {
                batt_text hint = BATT_TEXT("");
                if (_batt_slice_get_bool(is_value, i, __FILE__, __LINE__)) {
                    hint = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("; if the body only needs a copy, read the fields it uses instead of copying '"), _batt_slice_get_text(names, i, __FILE__, __LINE__), BATT_TEXT("'") }, 3);
                }
                pos = _batt_slice_get_m_util__diag_Pos(poss, i, __FILE__, __LINE__);
                msg = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'#' on parameter '"), _batt_slice_get_text(names, i, __FILE__, __LINE__), BATT_TEXT("' is never used: the body does not write through it, pass it with '#', or return / store it as a writable reference (remove '#'"), hint, recur, BATT_TEXT(")") }, 6);
            }
            if (!generic) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, pos, msg);
                return;
            }
            batt_text name = self_name;
            if (i != self->an_self_origin) {
                name = _batt_slice_get_text(names, i, __FILE__, __LINE__);
            }
            batt_m_batt_lang__checker_ACase this_case = (batt_m_batt_lang__checker_ACase){
                .binds = (&_batt_mut_slice_ptr_m_batt_lang__checker_ModuleInfo(self->modules, self->cur_mod_idx, __FILE__, __LINE__)->mod_ast)->type_binds,
                .used = _batt_mut_slice_get_bool(self->an_used, i, __FILE__, __LINE__),
            };
            batt_m_batt_lang__checker_Checker_an_note_generic(arena, self, (batt_m_batt_lang__checker_AHash){
                .pos = pos,
                .is_self = (i == self->an_self_origin),
                .name = name,
                .msg = msg,
                .recur = recur,
                .cases = _batt_as_ro_slice_m_batt_lang__checker_ACase(_batt_new_slice_copy_m_batt_lang__checker_ACase(arena, (const batt_m_batt_lang__checker_ACase[]){ this_case }, 1)),
            });
        }
    }
}

static void batt_m_batt_lang__checker_Checker_an_note_generic(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__checker_AHash h) {
    {
        batt_mut_slice_m_batt_lang__checker_AHash _batt_it_0 = self->an_generic;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_AHash k = _batt_it_0->ptr[_batt_i_0];
            if (((k.pos.line == h.pos.line) && (k.pos.col == h.pos.col)) && batt_text_eq(k.pos.file, h.pos.file)) {
                batt_mut_slice_m_batt_lang__checker_ACase cases = _batt_new_slice_cap_m_batt_lang__checker_ACase(arena, batt_add_i64((int64_t)k.cases->len, (int64_t)h.cases->len), __FILE__, __LINE__);
                {
                    batt_slice_m_batt_lang__checker_ACase _batt_it_1 = k.cases;
                    for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                        batt_m_batt_lang__checker_ACase c = _batt_it_1->ptr[_batt_i_1];
                        _batt_mut_slice_push_m_batt_lang__checker_ACase(cases, c, __FILE__, __LINE__);
                    }
                }
                {
                    batt_slice_m_batt_lang__checker_ACase _batt_it_2 = h.cases;
                    for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                        batt_m_batt_lang__checker_ACase c = _batt_it_2->ptr[_batt_i_2];
                        _batt_mut_slice_push_m_batt_lang__checker_ACase(cases, c, __FILE__, __LINE__);
                    }
                }
                _batt_mut_slice_set_m_batt_lang__checker_AHash(self->an_generic, i, (batt_m_batt_lang__checker_AHash){
                    .pos = k.pos,
                    .is_self = k.is_self,
                    .name = k.name,
                    .msg = k.msg,
                    .recur = k.recur,
                    .cases = _batt_as_ro_slice_m_batt_lang__checker_ACase(cases),
                }, __FILE__, __LINE__);
                return;
            }
        }
    }
    batt_mut_slice_m_batt_lang__checker_AHash next = _batt_new_slice_cap_m_batt_lang__checker_AHash(arena, batt_add_i64((int64_t)(*(&self->an_generic))->len, INT64_C(1)), __FILE__, __LINE__);
    {
        batt_mut_slice_m_batt_lang__checker_AHash _batt_it_3 = self->an_generic;
        for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
            batt_m_batt_lang__checker_AHash k = _batt_it_3->ptr[_batt_i_3];
            _batt_mut_slice_push_m_batt_lang__checker_AHash(next, k, __FILE__, __LINE__);
        }
    }
    _batt_mut_slice_push_m_batt_lang__checker_AHash(next, h, __FILE__, __LINE__);
    self->an_generic = next;
}

static bool batt_m_batt_lang__checker_fn_always_unmut(batt_arena *, batt_slice_m_batt_lang__checker_ACase cases, bool used, int64_t pi) {
    {
        batt_slice_m_batt_lang__checker_ACase _batt_it_0 = cases;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ACase c = _batt_it_0->ptr[_batt_i_0];
            if ((c.used == used) && ((pi >= (int64_t)c.binds->len) || (_batt_slice_ptr_m_batt_lang__loader_TypeParamBind(c.binds, pi, __FILE__, __LINE__)->assume == batt_m_batt_lang__loader_Assume_Mut))) {
                return false;
            }
        }
    }
    return true;
}

static void batt_m_batt_lang__checker_Checker_an_report_generic(batt_arena *arena, batt_m_batt_lang__checker_Checker *self) {
    {
        batt_mut_slice_m_batt_lang__checker_AHash _batt_it_0 = self->an_generic;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_AHash h = _batt_it_0->ptr[_batt_i_0];
            bool any_used = false;
            bool any_unused = false;
            batt_mut_slice_m_batt_lang__checker_ACase checked = _batt_new_slice_cap_m_batt_lang__checker_ACase(arena, (int64_t)h.cases->len, __FILE__, __LINE__);
            {
                batt_slice_m_batt_lang__checker_ACase _batt_it_1 = h.cases;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_batt_lang__checker_ACase c = _batt_it_1->ptr[_batt_i_1];
                    if (c.used) {
                        any_used = true;
                    } else {
                        any_unused = true;
                    }
                    if (!(c.binds->len == 0) && (_batt_slice_ptr_m_batt_lang__loader_TypeParamBind(c.binds, INT64_C(0), __FILE__, __LINE__)->assume != batt_m_batt_lang__loader_Assume_None)) {
                        _batt_mut_slice_push_m_batt_lang__checker_ACase(checked, c, __FILE__, __LINE__);
                    }
                }
            }
            if (!any_unused) {
                continue;
            }
            batt_text names = BATT_TEXT("");
            batt_text plain = BATT_TEXT("");
            int64_t cnt = INT64_C(0);
            if (any_used && !(checked->len == 0)) {
                {
                    batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_2 = _batt_mut_slice_ptr_m_batt_lang__checker_ACase(checked, INT64_C(0), __FILE__, __LINE__)->binds;
                    for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                        int64_t pi = (int64_t)_batt_i_2;
                        batt_m_batt_lang__loader_TypeParamBind b = _batt_it_2->ptr[_batt_i_2];
                        if (!batt_m_batt_lang__checker_fn_always_unmut(arena, _batt_as_ro_slice_m_batt_lang__checker_ACase(checked), false, pi) || batt_m_batt_lang__checker_fn_always_unmut(arena, _batt_as_ro_slice_m_batt_lang__checker_ACase(checked), true, pi)) {
                            continue;
                        }
                        if (cnt > INT64_C(0)) {
                            names = batt_text_join(arena, (const batt_text[]){ names, BATT_TEXT(" and ") }, 2);
                            plain = batt_text_join(arena, (const batt_text[]){ plain, BATT_TEXT(", ") }, 2);
                        }
                        names = batt_text_join(arena, (const batt_text[]){ names, b.param_name }, 2);
                        plain = batt_text_join(arena, (const batt_text[]){ plain, b.param_name }, 2);
                        cnt = batt_add_i64(cnt, INT64_C(1));
                    }
                }
            }
            if (cnt == INT64_C(0)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, h.pos, h.msg);
                return;
            }
            batt_text unmut = batt_text_join(arena, (const batt_text[]){ names, BATT_TEXT(" is unmut") }, 2);
            batt_text needed = batt_text_join(arena, (const batt_text[]){ names, BATT_TEXT(" holds mutable references") }, 2);
            if (cnt > INT64_C(1)) {
                unmut = batt_text_join(arena, (const batt_text[]){ names, BATT_TEXT(" are unmut") }, 2);
                needed = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("any of "), plain, BATT_TEXT(" holds mutable references") }, 3);
            }
            if (h.is_self) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, h.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'#' on method '"), h.name, BATT_TEXT("' is never used when "), unmut, BATT_TEXT(": the body then only reads 'self' (it is needed when "), needed, BATT_TEXT("; declare the method with 'when unmut "), plain, BATT_TEXT("' and without '#'"), h.recur, BATT_TEXT(")") }, 11));
            } else {
                batt_m_batt_lang__checker_Checker_fail(arena, self, h.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'#' on parameter '"), h.name, BATT_TEXT("' is never used when "), unmut, BATT_TEXT(": the body then only reads '"), h.name, BATT_TEXT("' (it is needed when "), needed, BATT_TEXT("; declare the function with 'when unmut "), plain, BATT_TEXT("' and take '"), h.name, BATT_TEXT("' as read-only, without '#'"), h.recur, BATT_TEXT(")") }, 15));
            }
            return;
        }
    }
}

static void batt_m_batt_lang__checker_Checker_an_jump(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, bool is_cont) {
    if ((!self->an_on || (self->an_loop_cnt == INT64_C(0))) || !self->an_reach) {
        self->an_reach = false;
        return;
    }
    int64_t i = batt_sub_i64(self->an_loop_cnt, INT64_C(1));
    batt_m_batt_lang__checker_ALoop lp = _batt_mut_slice_get_m_batt_lang__checker_ALoop(self->an_loops, i, __FILE__, __LINE__);
    batt_m_batt_lang__checker_AState st = batt_m_batt_lang__checker_Checker_an_snapshot(arena, self);
    if (is_cont) {
        batt_m_batt_lang__checker_AState c = st;
        if (lp.has_cont) {
            c = batt_m_batt_lang__checker_fn_an_join(arena, lp.cont, st);
        }
        _batt_mut_slice_set_m_batt_lang__checker_ALoop(self->an_loops, i, (batt_m_batt_lang__checker_ALoop){ .has_brk = lp.has_brk, .brk = lp.brk, .has_cont = true, .cont = c }, __FILE__, __LINE__);
    } else {
        batt_m_batt_lang__checker_AState b = st;
        if (lp.has_brk) {
            b = batt_m_batt_lang__checker_fn_an_join(arena, lp.brk, st);
        }
        _batt_mut_slice_set_m_batt_lang__checker_ALoop(self->an_loops, i, (batt_m_batt_lang__checker_ALoop){ .has_brk = true, .brk = b, .has_cont = lp.has_cont, .cont = lp.cont }, __FILE__, __LINE__);
    }
    self->an_reach = false;
}

static void batt_m_batt_lang__checker_Checker_an_push_loop(batt_arena *arena, batt_m_batt_lang__checker_Checker *self) {
    if (self->an_loop_cnt == (int64_t)(*(&self->an_loops))->len) {
        batt_mut_slice_m_batt_lang__checker_ALoop next = _batt_new_slice_cap_m_batt_lang__checker_ALoop(arena, batt_add_i64(batt_mul_i64((int64_t)(*(&self->an_loops))->len, INT64_C(2)), INT64_C(4)), __FILE__, __LINE__);
        {
            batt_mut_slice_m_batt_lang__checker_ALoop _batt_it_0 = self->an_loops;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_batt_lang__checker_ALoop x = _batt_it_0->ptr[_batt_i_0];
                _batt_mut_slice_push_m_batt_lang__checker_ALoop(next, x, __FILE__, __LINE__);
            }
        }
        while ((int64_t)next->len < (int64_t)next->cap) {
            _batt_mut_slice_push_m_batt_lang__checker_ALoop(next, (batt_m_batt_lang__checker_ALoop){
                .has_brk = false,
                .brk = batt_m_batt_lang__checker_fn_unreachable_state(arena),
                .has_cont = false,
                .cont = batt_m_batt_lang__checker_fn_unreachable_state(arena),
            }, __FILE__, __LINE__);
        }
        self->an_loops = next;
    }
    _batt_mut_slice_set_m_batt_lang__checker_ALoop(self->an_loops, self->an_loop_cnt, (batt_m_batt_lang__checker_ALoop){
        .has_brk = false,
        .brk = batt_m_batt_lang__checker_fn_unreachable_state(arena),
        .has_cont = false,
        .cont = batt_m_batt_lang__checker_fn_unreachable_state(arena),
    }, __FILE__, __LINE__);
    self->an_loop_cnt = batt_add_i64(self->an_loop_cnt, INT64_C(1));
}

static batt_m_batt_lang__checker_ALoop batt_m_batt_lang__checker_Checker_an_pop_loop(batt_arena *, batt_m_batt_lang__checker_Checker *self) {
    self->an_loop_cnt = batt_sub_i64(self->an_loop_cnt, INT64_C(1));
    return _batt_mut_slice_get_m_batt_lang__checker_ALoop(self->an_loops, self->an_loop_cnt, __FILE__, __LINE__);
}

static void batt_m_batt_lang__checker_Checker_an_loop(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_Stmt stmt) {
    batt_m_batt_lang__checker_AState head = batt_m_batt_lang__checker_Checker_an_snapshot(arena, self);
    batt_m_batt_lang__checker_AState exit_ = head;
    int64_t iter = INT64_C(0);
    while (iter < INT64_C(64)) {
        iter = batt_add_i64(iter, INT64_C(1));
        batt_m_batt_lang__checker_Checker_an_restore(arena, self, head);
        batt_m_batt_lang__checker_Checker_an_push_loop(arena, self);
        batt_m_batt_lang__checker_Checker_check_loop_once(arena, self, stmt);
        batt_m_batt_lang__checker_ALoop lp = _batt_call_fn_batt_m_batt_lang__checker_Checker_an_pop_loop(arena, self, __FILE__, __LINE__);
        if (self->has_err) {
            return;
        }
        batt_m_batt_lang__checker_AState next = batt_m_batt_lang__checker_fn_an_join(arena, head, batt_m_batt_lang__checker_Checker_an_snapshot(arena, self));
        if (lp.has_cont) {
            next = batt_m_batt_lang__checker_fn_an_join(arena, next, lp.cont);
        }
        exit_ = head;
        if (lp.has_brk) {
            exit_ = batt_m_batt_lang__checker_fn_an_join(arena, exit_, lp.brk);
        }
        if (batt_m_batt_lang__checker_fn_an_state_eq(arena, next, head)) {
            break;
        }
        head = next;
    }
    batt_m_batt_lang__checker_Checker_an_restore(arena, self, exit_);
    self->an_reach = true;
}

static void batt_m_batt_lang__checker_Checker_an_body(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_slice_m_batt_lang__ast_Param eps, batt_m_batt_lang__checker_ResolvedSig sig, batt_slice_m_batt_lang__ast_Param pps, bool self_mut, batt_text self_name, batt_m_util__diag_Pos self_pos, batt_slice_m_batt_lang__ast_Stmt stmts) {
    int64_t cnt = INT64_C(0);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_0 = pps;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t j = (int64_t)_batt_i_0;
            batt_m_batt_lang__ast_Param p = _batt_it_0->ptr[_batt_i_0];
            if (((j < (int64_t)sig.pure_hash->len) && _batt_slice_get_bool(sig.pure_hash, j, __FILE__, __LINE__)) && !batt_text_eq(p.name, BATT_TEXT("_"))) {
                cnt = batt_add_i64(cnt, INT64_C(1));
            }
        }
    }
    if (self_mut) {
        cnt = batt_add_i64(cnt, INT64_C(1));
    }
    if (cnt == INT64_C(0)) {
        return;
    }
    batt_mut_slice_text names = _batt_new_slice_cap_text(arena, cnt, __FILE__, __LINE__);
    batt_mut_slice_m_util__diag_Pos poss = _batt_new_slice_cap_m_util__diag_Pos(arena, cnt, __FILE__, __LINE__);
    batt_mut_slice_bool is_value = _batt_new_slice_cap_bool(arena, cnt, __FILE__, __LINE__);
    batt_mut_slice_i64 origin_of = _batt_new_slice_fill_i64(arena, batt_neg_i64(INT64_C(1)), (int64_t)pps->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_1 = pps;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t j = (int64_t)_batt_i_1;
            batt_m_batt_lang__ast_Param p = _batt_it_1->ptr[_batt_i_1];
            if (((j < (int64_t)sig.pure_hash->len) && _batt_slice_get_bool(sig.pure_hash, j, __FILE__, __LINE__)) && !batt_text_eq(p.name, BATT_TEXT("_"))) {
                _batt_mut_slice_set_i64(origin_of, j, (int64_t)names->len, __FILE__, __LINE__);
                _batt_mut_slice_push_text(names, p.name, __FILE__, __LINE__);
                _batt_mut_slice_push_m_util__diag_Pos(poss, p.pos, __FILE__, __LINE__);
                batt_m_batt_lang__checker_Type t = _batt_slice_get_m_batt_lang__checker_Type(sig.pure_params, j, __FILE__, __LINE__);
                _batt_mut_slice_push_bool(is_value, (!t.is_ptr && !t.is_slice), __FILE__, __LINE__);
            }
        }
    }
    batt_mut_slice_m_batt_lang__checker_VarInfo saved_vars = self->vars;
    int64_t saved_var_cnt = self->var_cnt;
    int64_t saved_scope_level = self->scope_level;
    batt_mut_slice_m_batt_lang__checker_EffParamInfo saved_eff_params = self->eff_params;
    int64_t saved_eff_cnt = self->eff_cnt;
    int64_t saved_loop_depth = self->loop_depth;
    int64_t saved_arena_depth = self->arena_depth;
    self->vars = _batt_new_slice_fill_m_batt_lang__checker_VarInfo(arena, batt_m_batt_lang__checker_fn_dummy_var(arena), INT64_C(32), __FILE__, __LINE__);
    self->var_cnt = INT64_C(0);
    self->scope_level = INT64_C(0);
    self->eff_params = _batt_new_slice_fill_m_batt_lang__checker_EffParamInfo(arena, batt_m_batt_lang__checker_fn_dummy_eff(arena), INT64_C(8), __FILE__, __LINE__);
    self->eff_cnt = INT64_C(0);
    self->loop_depth = INT64_C(0);
    self->arena_depth = INT64_C(0);
    self->an_origin_cnt = cnt;
    self->an_self_origin = batt_neg_i64(INT64_C(1));
    if (self_mut) {
        self->an_self_origin = batt_sub_i64(cnt, INT64_C(1));
    }
    self->an_used = _batt_new_slice_fill_bool(arena, false, cnt, __FILE__, __LINE__);
    batt_mut_slice_m_batt_lang__checker_AProv cs = _batt_new_slice_cap_m_batt_lang__checker_AProv(arena, cnt, __FILE__, __LINE__);
    {
        int64_t _batt_e_2 = cnt;
        for (int64_t i = INT64_C(0); i < _batt_e_2; i++) {
            _batt_mut_slice_push_m_batt_lang__checker_AProv(cs, (batt_m_batt_lang__checker_AProv){ .ids = batt_m_batt_lang__checker_fn_prov_one(arena, i) }, __FILE__, __LINE__);
        }
    }
    self->an_contents = cs;
    self->an_sites = _batt_new_slice_empty_m_batt_lang__checker_ASite(arena);
    self->an_param_origin = _batt_as_ro_slice_i64(origin_of);
    self->an_self_pass = _batt_new_slice_fill_m_batt_lang__checker_AProv(arena, (batt_m_batt_lang__checker_AProv){ .ids = _batt_as_ro_slice_i64(_batt_new_slice_empty_i64(arena)) }, cnt, __FILE__, __LINE__);
    self->an_loops = _batt_new_slice_empty_m_batt_lang__checker_ALoop(arena);
    self->an_loop_cnt = INT64_C(0);
    self->an_reach = true;
    _batt_call_fn_batt_m_batt_lang__checker_Checker_push_scope(arena, self, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_3 = eps;
        for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
            int64_t i = (int64_t)_batt_i_3;
            batt_m_batt_lang__ast_Param p = _batt_it_3->ptr[_batt_i_3];
            if (!batt_text_eq(p.name, BATT_TEXT("_")) && (i < (int64_t)sig.effect_params->len)) {
                _batt_call_fn_batt_m_batt_lang__checker_Checker_declare_var(arena, self, p.pos, (batt_m_batt_lang__checker_VarInfo){
                    .name = p.name,
                    .typ = _batt_slice_get_m_batt_lang__checker_Type(sig.effect_params, i, __FILE__, __LINE__),
                    .is_mut = false,
                    .is_param = true,
                    .ro_view = false,
                    .decl_depth = INT64_C(0),
                    .val_depth = INT64_C(0),
                    .write_depth = INT64_C(0),
                    .scope_level = INT64_C(1),
                    .av = batt_m_batt_lang__checker_fn_no_av(arena),
                }, __FILE__, __LINE__);
                _batt_call_fn_batt_m_batt_lang__checker_Checker_add_eff_param(arena, self, p.name, p.pos, __FILE__, __LINE__);
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_4 = pps;
        for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
            int64_t j = (int64_t)_batt_i_4;
            batt_m_batt_lang__ast_Param p = _batt_it_4->ptr[_batt_i_4];
            if (!batt_text_eq(p.name, BATT_TEXT("_"))) {
                batt_m_batt_lang__checker_Type t = _batt_slice_get_m_batt_lang__checker_Type(sig.pure_params, j, __FILE__, __LINE__);
                batt_slice_m_batt_lang__checker_AEntry av = batt_m_batt_lang__checker_fn_no_av(arena);
                if (_batt_mut_slice_get_i64(origin_of, j, __FILE__, __LINE__) >= INT64_C(0)) {
                    if (t.is_ptr || t.is_slice) {
                        av = _batt_as_ro_slice_m_batt_lang__checker_AEntry(_batt_new_slice_copy_m_batt_lang__checker_AEntry(arena, (const batt_m_batt_lang__checker_AEntry[]){
                            (batt_m_batt_lang__checker_AEntry){
                                .path = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)),
                                .prov = batt_m_batt_lang__checker_fn_prov_one(arena, _batt_mut_slice_get_i64(origin_of, j, __FILE__, __LINE__)),
                            },
                        }, 1));
                    } else {
                        av = batt_m_batt_lang__checker_Checker_av_strip(arena, self, _batt_as_ro_slice_m_batt_lang__checker_AEntry(_batt_new_slice_copy_m_batt_lang__checker_AEntry(arena, (const batt_m_batt_lang__checker_AEntry[]){
                            (batt_m_batt_lang__checker_AEntry){
                                .path = batt_m_batt_lang__checker_fn_wild_path(arena),
                                .prov = batt_m_batt_lang__checker_fn_prov_one(arena, _batt_mut_slice_get_i64(origin_of, j, __FILE__, __LINE__)),
                            },
                        }, 1)), t);
                    }
                }
                _batt_call_fn_batt_m_batt_lang__checker_Checker_declare_var(arena, self, p.pos, (batt_m_batt_lang__checker_VarInfo){
                    .name = p.name,
                    .typ = t,
                    .is_mut = false,
                    .is_param = true,
                    .ro_view = _batt_call_fn_batt_m_batt_lang__checker_Checker_param_ro_view(arena, self, sig, j, __FILE__, __LINE__),
                    .decl_depth = INT64_C(0),
                    .val_depth = INT64_C(0),
                    .write_depth = INT64_C(0),
                    .scope_level = INT64_C(1),
                    .av = av,
                }, __FILE__, __LINE__);
            }
        }
    }
    self->an_on = true;
    {
        batt_slice_m_batt_lang__ast_Stmt _batt_it_5 = stmts;
        for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5->len; _batt_i_5++) {
            batt_m_batt_lang__ast_Stmt st = _batt_it_5->ptr[_batt_i_5];
            batt_m_batt_lang__checker_Checker_check_stmt(arena, self, st);
            if (self->has_err) {
                break;
            }
        }
    }
    self->an_on = false;
    _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
    self->vars = saved_vars;
    self->var_cnt = saved_var_cnt;
    self->scope_level = saved_scope_level;
    self->eff_params = saved_eff_params;
    self->eff_cnt = saved_eff_cnt;
    self->loop_depth = saved_loop_depth;
    self->arena_depth = saved_arena_depth;
    if (!self->has_err) {
        batt_m_batt_lang__checker_Checker_an_report(arena, self, _batt_as_ro_slice_text(names), _batt_as_ro_slice_m_util__diag_Pos(poss), _batt_as_ro_slice_bool(is_value), self_name, self_pos);
    }
}

static bool batt_m_batt_lang__checker_fn_ends_with_terminating(batt_arena *arena, batt_slice_m_batt_lang__ast_Stmt stmts) {
    batt_opt_m_batt_lang__ast_Stmt _batt_m_0 = _batt_slice_last_m_batt_lang__ast_Stmt(stmts);
    if (!_batt_m_0.ok) {
        return false;
    }
    batt_m_batt_lang__ast_Stmt last = _batt_m_0.value;
    {
        batt_m_batt_lang__ast_Stmt _batt_m_1 = last;
        switch (_batt_m_1.tag) {
        case batt_m_batt_lang__ast_Stmt_tag_Return: {
            return true;
        }
        case batt_m_batt_lang__ast_Stmt_tag_If: {
            batt_m_batt_lang__ast_IfStmt x = _batt_m_1.data.If;
            if (!batt_m_batt_lang__checker_fn_ends_with_terminating(arena, x.then_block->stmts)) {
                return false;
            }
            {
                batt_m_batt_lang__ast_ElseBranch _batt_m_2 = x.else_branch;
                switch (_batt_m_2.tag) {
                case batt_m_batt_lang__ast_ElseBranch_tag_None: {
                    return false;
                }
                case batt_m_batt_lang__ast_ElseBranch_tag_ElseBlock: {
                    const batt_m_batt_lang__ast_Block *eb = _batt_m_2.data.ElseBlock;
                    return batt_m_batt_lang__checker_fn_ends_with_terminating(arena, eb->stmts);
                }
                case batt_m_batt_lang__ast_ElseBranch_tag_ElseIf: {
                    const batt_m_batt_lang__ast_IfStmt *ei = _batt_m_2.data.ElseIf;
                    batt_slice_m_batt_lang__ast_Stmt s = _batt_as_ro_slice_m_batt_lang__ast_Stmt(_batt_new_slice_copy_m_batt_lang__ast_Stmt(arena, (const batt_m_batt_lang__ast_Stmt[]){ (batt_m_batt_lang__ast_Stmt){ .tag = batt_m_batt_lang__ast_Stmt_tag_If, .data = { .If = *ei } } }, 1));
                    return batt_m_batt_lang__checker_fn_ends_with_terminating(arena, s);
                }
                case batt_m_batt_lang__ast_ElseBranch_tag_ElseIfLet: {
                    const batt_m_batt_lang__ast_IfLetStmt *eil = _batt_m_2.data.ElseIfLet;
                    batt_slice_m_batt_lang__ast_Stmt s = _batt_as_ro_slice_m_batt_lang__ast_Stmt(_batt_new_slice_copy_m_batt_lang__ast_Stmt(arena, (const batt_m_batt_lang__ast_Stmt[]){ (batt_m_batt_lang__ast_Stmt){ .tag = batt_m_batt_lang__ast_Stmt_tag_IfLet, .data = { .IfLet = *eil } } }, 1));
                    return batt_m_batt_lang__checker_fn_ends_with_terminating(arena, s);
                }
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_IfLet: {
            batt_m_batt_lang__ast_IfLetStmt x = _batt_m_1.data.IfLet;
            if (!batt_m_batt_lang__checker_fn_ends_with_terminating(arena, x.then_block->stmts)) {
                return false;
            }
            {
                batt_m_batt_lang__ast_ElseBranch _batt_m_3 = x.else_branch;
                switch (_batt_m_3.tag) {
                case batt_m_batt_lang__ast_ElseBranch_tag_None: {
                    return false;
                }
                case batt_m_batt_lang__ast_ElseBranch_tag_ElseBlock: {
                    const batt_m_batt_lang__ast_Block *eb = _batt_m_3.data.ElseBlock;
                    return batt_m_batt_lang__checker_fn_ends_with_terminating(arena, eb->stmts);
                }
                case batt_m_batt_lang__ast_ElseBranch_tag_ElseIf: {
                    const batt_m_batt_lang__ast_IfStmt *ei = _batt_m_3.data.ElseIf;
                    batt_slice_m_batt_lang__ast_Stmt s = _batt_as_ro_slice_m_batt_lang__ast_Stmt(_batt_new_slice_copy_m_batt_lang__ast_Stmt(arena, (const batt_m_batt_lang__ast_Stmt[]){ (batt_m_batt_lang__ast_Stmt){ .tag = batt_m_batt_lang__ast_Stmt_tag_If, .data = { .If = *ei } } }, 1));
                    return batt_m_batt_lang__checker_fn_ends_with_terminating(arena, s);
                }
                case batt_m_batt_lang__ast_ElseBranch_tag_ElseIfLet: {
                    const batt_m_batt_lang__ast_IfLetStmt *eil = _batt_m_3.data.ElseIfLet;
                    batt_slice_m_batt_lang__ast_Stmt s = _batt_as_ro_slice_m_batt_lang__ast_Stmt(_batt_new_slice_copy_m_batt_lang__ast_Stmt(arena, (const batt_m_batt_lang__ast_Stmt[]){ (batt_m_batt_lang__ast_Stmt){ .tag = batt_m_batt_lang__ast_Stmt_tag_IfLet, .data = { .IfLet = *eil } } }, 1));
                    return batt_m_batt_lang__checker_fn_ends_with_terminating(arena, s);
                }
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Match: {
            batt_m_batt_lang__ast_MatchStmt x = _batt_m_1.data.Match;
            if (x.arms->len == 0) {
                return false;
            }
            {
                batt_slice_m_batt_lang__ast_MatchArm _batt_it_4 = x.arms;
                for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                    batt_m_batt_lang__ast_MatchArm arm = _batt_it_4->ptr[_batt_i_4];
                    if (!batt_m_batt_lang__checker_fn_ends_with_terminating(arena, arm.body->stmts)) {
                        return false;
                    }
                }
            }
            return true;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Arena: {
            batt_m_batt_lang__ast_ArenaStmt x = _batt_m_1.data.Arena;
            return batt_m_batt_lang__checker_fn_ends_with_terminating(arena, x.body->stmts);
        }
        default: {
            return false;
        }
        }
    }
}

static bool batt_m_batt_lang__checker_fn_ends_with_diverging(batt_arena *arena, batt_slice_m_batt_lang__ast_Stmt stmts) {
    batt_opt_m_batt_lang__ast_Stmt _batt_m_0 = _batt_slice_last_m_batt_lang__ast_Stmt(stmts);
    if (!_batt_m_0.ok) {
        return false;
    }
    batt_m_batt_lang__ast_Stmt last = _batt_m_0.value;
    {
        batt_m_batt_lang__ast_Stmt _batt_m_1 = last;
        switch (_batt_m_1.tag) {
        case batt_m_batt_lang__ast_Stmt_tag_Return:
        case batt_m_batt_lang__ast_Stmt_tag_Break:
        case batt_m_batt_lang__ast_Stmt_tag_Continue: {
            return true;
        }
        case batt_m_batt_lang__ast_Stmt_tag_If: {
            batt_m_batt_lang__ast_IfStmt x = _batt_m_1.data.If;
            if (!batt_m_batt_lang__checker_fn_ends_with_diverging(arena, x.then_block->stmts)) {
                return false;
            }
            {
                batt_m_batt_lang__ast_ElseBranch _batt_m_2 = x.else_branch;
                switch (_batt_m_2.tag) {
                case batt_m_batt_lang__ast_ElseBranch_tag_None: {
                    return false;
                }
                case batt_m_batt_lang__ast_ElseBranch_tag_ElseBlock: {
                    const batt_m_batt_lang__ast_Block *eb = _batt_m_2.data.ElseBlock;
                    return batt_m_batt_lang__checker_fn_ends_with_diverging(arena, eb->stmts);
                }
                case batt_m_batt_lang__ast_ElseBranch_tag_ElseIf: {
                    const batt_m_batt_lang__ast_IfStmt *ei = _batt_m_2.data.ElseIf;
                    batt_slice_m_batt_lang__ast_Stmt s = _batt_as_ro_slice_m_batt_lang__ast_Stmt(_batt_new_slice_copy_m_batt_lang__ast_Stmt(arena, (const batt_m_batt_lang__ast_Stmt[]){ (batt_m_batt_lang__ast_Stmt){ .tag = batt_m_batt_lang__ast_Stmt_tag_If, .data = { .If = *ei } } }, 1));
                    return batt_m_batt_lang__checker_fn_ends_with_diverging(arena, s);
                }
                case batt_m_batt_lang__ast_ElseBranch_tag_ElseIfLet: {
                    const batt_m_batt_lang__ast_IfLetStmt *eil = _batt_m_2.data.ElseIfLet;
                    batt_slice_m_batt_lang__ast_Stmt s = _batt_as_ro_slice_m_batt_lang__ast_Stmt(_batt_new_slice_copy_m_batt_lang__ast_Stmt(arena, (const batt_m_batt_lang__ast_Stmt[]){ (batt_m_batt_lang__ast_Stmt){ .tag = batt_m_batt_lang__ast_Stmt_tag_IfLet, .data = { .IfLet = *eil } } }, 1));
                    return batt_m_batt_lang__checker_fn_ends_with_diverging(arena, s);
                }
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_IfLet: {
            batt_m_batt_lang__ast_IfLetStmt x = _batt_m_1.data.IfLet;
            if (!batt_m_batt_lang__checker_fn_ends_with_diverging(arena, x.then_block->stmts)) {
                return false;
            }
            {
                batt_m_batt_lang__ast_ElseBranch _batt_m_3 = x.else_branch;
                switch (_batt_m_3.tag) {
                case batt_m_batt_lang__ast_ElseBranch_tag_None: {
                    return false;
                }
                case batt_m_batt_lang__ast_ElseBranch_tag_ElseBlock: {
                    const batt_m_batt_lang__ast_Block *eb = _batt_m_3.data.ElseBlock;
                    return batt_m_batt_lang__checker_fn_ends_with_diverging(arena, eb->stmts);
                }
                case batt_m_batt_lang__ast_ElseBranch_tag_ElseIf: {
                    const batt_m_batt_lang__ast_IfStmt *ei = _batt_m_3.data.ElseIf;
                    batt_slice_m_batt_lang__ast_Stmt s = _batt_as_ro_slice_m_batt_lang__ast_Stmt(_batt_new_slice_copy_m_batt_lang__ast_Stmt(arena, (const batt_m_batt_lang__ast_Stmt[]){ (batt_m_batt_lang__ast_Stmt){ .tag = batt_m_batt_lang__ast_Stmt_tag_If, .data = { .If = *ei } } }, 1));
                    return batt_m_batt_lang__checker_fn_ends_with_diverging(arena, s);
                }
                case batt_m_batt_lang__ast_ElseBranch_tag_ElseIfLet: {
                    const batt_m_batt_lang__ast_IfLetStmt *eil = _batt_m_3.data.ElseIfLet;
                    batt_slice_m_batt_lang__ast_Stmt s = _batt_as_ro_slice_m_batt_lang__ast_Stmt(_batt_new_slice_copy_m_batt_lang__ast_Stmt(arena, (const batt_m_batt_lang__ast_Stmt[]){ (batt_m_batt_lang__ast_Stmt){ .tag = batt_m_batt_lang__ast_Stmt_tag_IfLet, .data = { .IfLet = *eil } } }, 1));
                    return batt_m_batt_lang__checker_fn_ends_with_diverging(arena, s);
                }
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Match: {
            batt_m_batt_lang__ast_MatchStmt x = _batt_m_1.data.Match;
            if (x.arms->len == 0) {
                return false;
            }
            {
                batt_slice_m_batt_lang__ast_MatchArm _batt_it_4 = x.arms;
                for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                    batt_m_batt_lang__ast_MatchArm arm = _batt_it_4->ptr[_batt_i_4];
                    if (!batt_m_batt_lang__checker_fn_ends_with_diverging(arena, arm.body->stmts)) {
                        return false;
                    }
                }
            }
            return true;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Arena: {
            batt_m_batt_lang__ast_ArenaStmt x = _batt_m_1.data.Arena;
            return batt_m_batt_lang__checker_fn_ends_with_diverging(arena, x.body->stmts);
        }
        default: {
            return false;
        }
        }
    }
}

static void batt_m_batt_lang__checker_Checker_check_func_body(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, int64_t fid) {
    batt_m_batt_lang__checker_FuncInfo fi = _batt_mut_slice_get_m_batt_lang__checker_FuncInfo(self->funcs, fid, __FILE__, __LINE__);
    self->cur_func_id = fid;
    if (fi.recv_type_id >= INT64_C(0)) {
        self->has_method_self = true;
        self->cur_method_self = (batt_m_batt_lang__checker_Type){
            .is_ptr = true,
            .is_slice = false,
            .is_mut = fi.recv_mutate,
            .type_id = fi.recv_type_id,
        };
    } else {
        self->has_method_self = false;
        self->cur_method_self = batt_m_batt_lang__checker_fn_void_type(arena);
    }
    self->var_cnt = INT64_C(0);
    self->scope_level = INT64_C(0);
    self->eff_cnt = INT64_C(0);
    self->loop_depth = INT64_C(0);
    self->arena_depth = INT64_C(0);
    _batt_call_fn_batt_m_batt_lang__checker_Checker_push_scope(arena, self, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_0 = fi.decl.sig.effect_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__ast_Param p = _batt_it_0->ptr[_batt_i_0];
            if (!batt_text_eq(p.name, BATT_TEXT("_"))) {
                _batt_call_fn_batt_m_batt_lang__checker_Checker_declare_var(arena, self, p.pos, (batt_m_batt_lang__checker_VarInfo){
                    .name = p.name,
                    .typ = _batt_slice_get_m_batt_lang__checker_Type(fi.sig.effect_params, i, __FILE__, __LINE__),
                    .is_mut = false,
                    .is_param = true,
                    .ro_view = false,
                    .decl_depth = INT64_C(0),
                    .val_depth = INT64_C(0),
                    .write_depth = INT64_C(0),
                    .scope_level = INT64_C(1),
                    .av = batt_m_batt_lang__checker_fn_no_av(arena),
                }, __FILE__, __LINE__);
                _batt_call_fn_batt_m_batt_lang__checker_Checker_add_eff_param(arena, self, p.name, p.pos, __FILE__, __LINE__);
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_1 = fi.decl.sig.pure_params;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t j = (int64_t)_batt_i_1;
            batt_m_batt_lang__ast_Param p = _batt_it_1->ptr[_batt_i_1];
            if (!batt_text_eq(p.name, BATT_TEXT("_"))) {
                _batt_call_fn_batt_m_batt_lang__checker_Checker_declare_var(arena, self, p.pos, (batt_m_batt_lang__checker_VarInfo){
                    .name = p.name,
                    .typ = _batt_slice_get_m_batt_lang__checker_Type(fi.sig.pure_params, j, __FILE__, __LINE__),
                    .is_mut = false,
                    .is_param = true,
                    .ro_view = _batt_call_fn_batt_m_batt_lang__checker_Checker_param_ro_view(arena, self, fi.sig, j, __FILE__, __LINE__),
                    .decl_depth = INT64_C(0),
                    .val_depth = INT64_C(0),
                    .write_depth = INT64_C(0),
                    .scope_level = INT64_C(1),
                    .av = batt_m_batt_lang__checker_fn_no_av(arena),
                }, __FILE__, __LINE__);
            }
        }
    }
    batt_slice_m_batt_lang__ast_Stmt stmts = fi.decl.body->stmts;
    {
        batt_slice_m_batt_lang__ast_Stmt _batt_it_2 = stmts;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__ast_Stmt st = _batt_it_2->ptr[_batt_i_2];
            batt_m_batt_lang__checker_Checker_check_stmt(arena, self, st);
            if (self->has_err) {
                self->var_cnt = INT64_C(0);
                self->scope_level = INT64_C(0);
                self->eff_cnt = INT64_C(0);
                return;
            }
        }
    }
    {
        int64_t _batt_e_3 = self->eff_cnt;
        for (int64_t ei = INT64_C(0); ei < _batt_e_3; ei++) {
            batt_m_batt_lang__checker_EffParamInfo ep = _batt_mut_slice_get_m_batt_lang__checker_EffParamInfo(self->eff_params, ei, __FILE__, __LINE__);
            if (!ep.used) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, ep.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unused effect parameter '"), ep.name, BATT_TEXT("' (use '_' if intentionally unused)") }, 3));
                self->var_cnt = INT64_C(0);
                self->scope_level = INT64_C(0);
                self->eff_cnt = INT64_C(0);
                return;
            }
        }
    }
    if (fi.sig.has_return && !batt_m_batt_lang__checker_fn_ends_with_terminating(arena, stmts)) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, fi.decl.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("function '"), fi.name, BATT_TEXT("' may exit without returning a value") }, 3));
    }
    if (!self->has_err) {
        batt_text self_name = fi.name;
        if (fi.recv_type_id >= INT64_C(0)) {
            self_name = batt_text_join(arena, (const batt_text[]){ _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, fi.recv_type_id, __FILE__, __LINE__)->name, BATT_TEXT(".#"), fi.name }, 3);
        }
        batt_m_batt_lang__checker_Checker_an_body(arena, self, fi.decl.sig.effect_params, fi.sig, fi.decl.sig.pure_params, ((fi.recv_type_id >= INT64_C(0)) && fi.recv_mutate), self_name, fi.decl.pos, stmts);
    }
    self->var_cnt = INT64_C(0);
    self->scope_level = INT64_C(0);
    self->eff_cnt = INT64_C(0);
    self->has_method_self = false;
}

static void batt_m_batt_lang__checker_Checker_check_block(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Block *b) {
    _batt_call_fn_batt_m_batt_lang__checker_Checker_push_scope(arena, self, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_Stmt _batt_it_0 = b->stmts;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_Stmt st = _batt_it_0->ptr[_batt_i_0];
            batt_m_batt_lang__checker_Checker_check_stmt(arena, self, st);
            if (self->has_err) {
                _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                return;
            }
        }
    }
    _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
}

static void batt_m_batt_lang__checker_Checker_check_if_stmt(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_IfStmt s) {
    batt_m_batt_lang__checker_Type bool_t = batt_m_batt_lang__checker_fn_value_type(arena, self->bool_id);
    batt_m_batt_lang__checker_ExprRes cond = batt_m_batt_lang__checker_Checker_check_operand(arena, self, s.cond, true, bool_t);
    if (self->has_err) {
        return;
    }
    if (!batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), cond.typ), bool_t)) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *s.cond), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("if condition must be bool, got "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), cond.typ) }, 2));
        return;
    }
    batt_m_batt_lang__checker_AState an_pre = batt_m_batt_lang__checker_fn_unreachable_state(arena);
    if (self->an_on) {
        an_pre = batt_m_batt_lang__checker_Checker_an_snapshot(arena, self);
    }
    batt_m_batt_lang__checker_Checker_check_block(arena, self, s.then_block);
    if (self->has_err) {
        return;
    }
    batt_m_batt_lang__checker_AState an_then = batt_m_batt_lang__checker_fn_unreachable_state(arena);
    if (self->an_on) {
        an_then = batt_m_batt_lang__checker_Checker_an_snapshot(arena, self);
        batt_m_batt_lang__checker_Checker_an_restore(arena, self, an_pre);
    }
    {
        batt_m_batt_lang__ast_ElseBranch _batt_m_0 = s.else_branch;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__ast_ElseBranch_tag_None: {
            break;
        }
        case batt_m_batt_lang__ast_ElseBranch_tag_ElseIf: {
            const batt_m_batt_lang__ast_IfStmt *ei = _batt_m_0.data.ElseIf;
            batt_m_batt_lang__checker_Checker_check_if_stmt(arena, self, *ei);
            break;
        }
        case batt_m_batt_lang__ast_ElseBranch_tag_ElseIfLet: {
            const batt_m_batt_lang__ast_IfLetStmt *eil = _batt_m_0.data.ElseIfLet;
            batt_m_batt_lang__checker_Checker_check_if_let_stmt(arena, self, *eil);
            break;
        }
        case batt_m_batt_lang__ast_ElseBranch_tag_ElseBlock: {
            const batt_m_batt_lang__ast_Block *eb = _batt_m_0.data.ElseBlock;
            batt_m_batt_lang__checker_Checker_check_block(arena, self, eb);
            break;
        }
        }
    }
    if (self->an_on && !self->has_err) {
        batt_m_batt_lang__checker_Checker_an_restore(arena, self, batt_m_batt_lang__checker_fn_an_join(arena, an_then, batt_m_batt_lang__checker_Checker_an_snapshot(arena, self)));
    }
}

static void batt_m_batt_lang__checker_Checker_check_if_let_stmt(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_IfLetStmt s) {
    if (s.is_opt) {
        batt_m_batt_lang__checker_ExprRes target = batt_m_batt_lang__checker_Checker_check_expr_expected_opt(arena, self, s.value, false, batt_m_batt_lang__checker_fn_void_type(arena), true);
        if (self->has_err) {
            return;
        }
        if (!target.is_opt) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *s.value), BATT_TEXT("if let binding requires an optional ('... or none') expression"));
            return;
        }
        if (batt_m_batt_lang__checker_fn_type_is_effect(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), target.typ)) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("effect type "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), target.typ), BATT_TEXT(" cannot be bound to a local variable") }, 3));
            return;
        }
        batt_m_batt_lang__checker_AState an_pre = batt_m_batt_lang__checker_fn_unreachable_state(arena);
        if (self->an_on) {
            an_pre = batt_m_batt_lang__checker_Checker_an_snapshot(arena, self);
        }
        _batt_call_fn_batt_m_batt_lang__checker_Checker_push_scope(arena, self, __FILE__, __LINE__);
        if (!batt_text_eq(s.pattern.bind_name, BATT_TEXT("_"))) {
            int64_t bd = INT64_C(0);
            int64_t wd = INT64_C(0);
            if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), target.typ)) {
                bd = target.depth;
                wd = target.write_depth;
            }
            _batt_call_fn_batt_m_batt_lang__checker_Checker_declare_var(arena, self, s.pattern.pos, (batt_m_batt_lang__checker_VarInfo){
                .name = s.pattern.bind_name,
                .typ = target.typ,
                .is_mut = false,
                .is_param = false,
                .ro_view = false,
                .decl_depth = self->arena_depth,
                .val_depth = bd,
                .write_depth = wd,
                .scope_level = self->scope_level,
                .av = batt_m_batt_lang__checker_fn_no_av(arena),
            }, __FILE__, __LINE__);
            batt_m_batt_lang__checker_Checker_an_bind(arena, self, s.pattern.bind_name, batt_m_batt_lang__checker_Checker_an_eval(arena, self, s.value));
            if (self->has_err) {
                _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                return;
            }
        }
        {
            batt_slice_m_batt_lang__ast_Stmt _batt_it_0 = s.then_block->stmts;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_batt_lang__ast_Stmt st = _batt_it_0->ptr[_batt_i_0];
                batt_m_batt_lang__checker_Checker_check_stmt(arena, self, st);
                if (self->has_err) {
                    _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                    return;
                }
            }
        }
        _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
        batt_m_batt_lang__checker_AState an_then = batt_m_batt_lang__checker_fn_unreachable_state(arena);
        if (self->an_on) {
            an_then = batt_m_batt_lang__checker_Checker_an_snapshot(arena, self);
            batt_m_batt_lang__checker_Checker_an_restore(arena, self, an_pre);
        }
        {
            batt_m_batt_lang__ast_ElseBranch _batt_m_1 = s.else_branch;
            switch (_batt_m_1.tag) {
            case batt_m_batt_lang__ast_ElseBranch_tag_None: {
                break;
            }
            case batt_m_batt_lang__ast_ElseBranch_tag_ElseIf: {
                const batt_m_batt_lang__ast_IfStmt *ei = _batt_m_1.data.ElseIf;
                batt_m_batt_lang__checker_Checker_check_if_stmt(arena, self, *ei);
                break;
            }
            case batt_m_batt_lang__ast_ElseBranch_tag_ElseIfLet: {
                const batt_m_batt_lang__ast_IfLetStmt *eil = _batt_m_1.data.ElseIfLet;
                batt_m_batt_lang__checker_Checker_check_if_let_stmt(arena, self, *eil);
                break;
            }
            case batt_m_batt_lang__ast_ElseBranch_tag_ElseBlock: {
                const batt_m_batt_lang__ast_Block *eb = _batt_m_1.data.ElseBlock;
                batt_m_batt_lang__checker_Checker_check_block(arena, self, eb);
                break;
            }
            }
        }
        if (self->an_on && !self->has_err) {
            batt_m_batt_lang__checker_Checker_an_restore(arena, self, batt_m_batt_lang__checker_fn_an_join(arena, an_then, batt_m_batt_lang__checker_Checker_an_snapshot(arena, self)));
        }
        return;
    }
    bool target_is_arena = batt_m_batt_lang__checker_Checker_is_place_expr(arena, self, s.value);
    batt_m_batt_lang__checker_ExprRes target = batt_m_batt_lang__checker_Checker_check_expr_or_arena_place(arena, self, s.value, target_is_arena);
    if (self->has_err) {
        return;
    }
    if ((target.typ.is_ptr || target.typ.is_slice) || (target.typ.type_id < INT64_C(0))) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *s.value), BATT_TEXT("if let target must be an enum type"));
        return;
    }
    int64_t enum_id = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), target.typ.type_id, __FILE__, __LINE__);
    batt_m_batt_lang__checker_NamedType et = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, enum_id, __FILE__, __LINE__);
    if ((et.kind != batt_m_batt_lang__checker_TypeKind_IntEnum) && (et.kind != batt_m_batt_lang__checker_TypeKind_TaggedEnum)) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *s.value), BATT_TEXT("if let target must be an enum type"));
        return;
    }
    if ((et.is_opaque || et.is_sealed) && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, et)) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *s.value), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot match on opaque or sealed enum '"), et.name, BATT_TEXT("' outside module '"), et.module_name, BATT_TEXT("'") }, 5));
        return;
    }
    batt_m_batt_lang__ast_MatchPattern pat = s.pattern;
    batt_opt_i64 _batt_m_2 = batt_m_batt_lang__checker_Checker_lookup_type(arena, self, pat.pos, pat.module_name, pat.type_name);
    if (!_batt_m_2.ok) {
        return;
    }
    int64_t pat_tid = _batt_m_2.value;
    if (pat_tid != enum_id) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("if let pattern type does not match target enum"));
        return;
    }
    batt_m_batt_lang__checker_AState an_pre_e = batt_m_batt_lang__checker_fn_unreachable_state(arena);
    if (self->an_on) {
        an_pre_e = batt_m_batt_lang__checker_Checker_an_snapshot(arena, self);
    }
    _batt_call_fn_batt_m_batt_lang__checker_Checker_push_scope(arena, self, __FILE__, __LINE__);
    if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
        batt_opt_i64 _batt_m_3 = batt_m_batt_lang__checker_fn_find_enum_value(arena, et, pat.item_name);
        if (!_batt_m_3.ok) {
            _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
            batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("unknown enumerator in if let pattern"));
            return;
        }
        if (!batt_text_is_empty(pat.bind_name)) {
            _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
            batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("integer enum variant has no payload"));
            return;
        }
    } else {
        batt_opt_i64 _batt_m_4 = batt_m_batt_lang__checker_fn_find_variant(arena, et, pat.item_name);
        if (!_batt_m_4.ok) {
            _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
            batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("unknown variant in if let pattern"));
            return;
        }
        int64_t vidx = _batt_m_4.value;
        batt_m_batt_lang__checker_VariantInfo vi = _batt_slice_get_m_batt_lang__checker_VariantInfo(et.variants, vidx, __FILE__, __LINE__);
        if (vi.has_payload && batt_text_is_empty(pat.bind_name)) {
            _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
            batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("variant requires a payload binding"));
            return;
        }
        if (!vi.has_payload && !batt_text_is_empty(pat.bind_name)) {
            _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
            batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("variant has no payload"));
            return;
        }
        if (vi.has_payload && !batt_text_eq(pat.bind_name, BATT_TEXT("_"))) {
            batt_m_batt_lang__checker_Type bt = vi.payload;
            int64_t bd = INT64_C(0);
            int64_t wd = INT64_C(0);
            if (pat.bind_is_ptr) {
                if (!target_is_arena) {
                    _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                    batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("cannot bind pointer pattern '*' to non-arena value"));
                    return;
                }
                if (vi.payload.is_ptr || vi.payload.is_slice) {
                    _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                    batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("cannot bind pointer pattern '*' to pointer or slice payload"));
                    return;
                }
                bt = (batt_m_batt_lang__checker_Type){
                    .is_ptr = true,
                    .is_slice = false,
                    .is_mut = target.is_mut,
                    .type_id = vi.payload.type_id,
                };
                bd = target.depth;
                wd = target.write_depth;
            } else {
                if (target_is_arena && !target.is_mut) {
                    bt = batt_m_batt_lang__checker_Checker_read_only_view(arena, self, pat.pos, bt);
                    if (self->has_err) {
                        _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                        return;
                    }
                }
                if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), bt)) {
                    bd = target.depth;
                    wd = target.write_depth;
                }
            }
            _batt_call_fn_batt_m_batt_lang__checker_Checker_declare_var(arena, self, pat.pos, (batt_m_batt_lang__checker_VarInfo){
                .name = pat.bind_name,
                .typ = bt,
                .is_mut = false,
                .is_param = false,
                .ro_view = false,
                .decl_depth = self->arena_depth,
                .val_depth = bd,
                .write_depth = wd,
                .scope_level = self->scope_level,
                .av = batt_m_batt_lang__checker_fn_no_av(arena),
            }, __FILE__, __LINE__);
            batt_m_batt_lang__checker_Checker_an_bind(arena, self, pat.bind_name, batt_m_batt_lang__checker_Checker_an_pat_av(arena, self, s.value, pat.item_name, pat.bind_is_ptr));
            if (self->has_err) {
                _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                return;
            }
        } else if (pat.bind_is_ptr) {
            _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
            batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("cannot use pointer binding '*' with wildcard '_'"));
            return;
        }
    }
    {
        batt_slice_m_batt_lang__ast_Stmt _batt_it_5 = s.then_block->stmts;
        for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5->len; _batt_i_5++) {
            batt_m_batt_lang__ast_Stmt st = _batt_it_5->ptr[_batt_i_5];
            batt_m_batt_lang__checker_Checker_check_stmt(arena, self, st);
            if (self->has_err) {
                _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                return;
            }
        }
    }
    _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
    batt_m_batt_lang__checker_AState an_then_e = batt_m_batt_lang__checker_fn_unreachable_state(arena);
    if (self->an_on) {
        an_then_e = batt_m_batt_lang__checker_Checker_an_snapshot(arena, self);
        batt_m_batt_lang__checker_Checker_an_restore(arena, self, an_pre_e);
    }
    {
        batt_m_batt_lang__ast_ElseBranch _batt_m_6 = s.else_branch;
        switch (_batt_m_6.tag) {
        case batt_m_batt_lang__ast_ElseBranch_tag_None: {
            break;
        }
        case batt_m_batt_lang__ast_ElseBranch_tag_ElseIf: {
            const batt_m_batt_lang__ast_IfStmt *ei = _batt_m_6.data.ElseIf;
            batt_m_batt_lang__checker_Checker_check_if_stmt(arena, self, *ei);
            break;
        }
        case batt_m_batt_lang__ast_ElseBranch_tag_ElseIfLet: {
            const batt_m_batt_lang__ast_IfLetStmt *eil = _batt_m_6.data.ElseIfLet;
            batt_m_batt_lang__checker_Checker_check_if_let_stmt(arena, self, *eil);
            break;
        }
        case batt_m_batt_lang__ast_ElseBranch_tag_ElseBlock: {
            const batt_m_batt_lang__ast_Block *eb = _batt_m_6.data.ElseBlock;
            batt_m_batt_lang__checker_Checker_check_block(arena, self, eb);
            break;
        }
        }
    }
    if (self->an_on && !self->has_err) {
        batt_m_batt_lang__checker_Checker_an_restore(arena, self, batt_m_batt_lang__checker_fn_an_join(arena, an_then_e, batt_m_batt_lang__checker_Checker_an_snapshot(arena, self)));
    }
}

static batt_m_batt_lang__checker_ExprRes batt_m_batt_lang__checker_Checker_check_lvalue_expr(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, const batt_m_batt_lang__ast_Expr *e) {
    {
        const batt_m_batt_lang__ast_Expr *_batt_m_0 = e;
        switch (_batt_m_0->tag) {
        case batt_m_batt_lang__ast_Expr_tag_Ident: {
            batt_m_batt_lang__ast_IdentExpr id = _batt_m_0->data.Ident;
            if (batt_text_eq(id.name, BATT_TEXT("_"))) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, id.pos, BATT_TEXT("cannot assign to '_'"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_lookup_var(arena, self, id.name);
            if (!_batt_m_1.ok) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, id.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined variable '"), id.name, BATT_TEXT("'") }, 3));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            int64_t vi = _batt_m_1.value;
            batt_m_batt_lang__checker_VarInfo v = _batt_mut_slice_get_m_batt_lang__checker_VarInfo(self->vars, vi, __FILE__, __LINE__);
            if (!v.is_mut) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, id.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot assign to immutable variable '"), id.name, BATT_TEXT("'") }, 3));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            return batt_m_batt_lang__checker_fn_expr_res(arena, v.typ, true, v.decl_depth);
        }
        case batt_m_batt_lang__ast_Expr_tag_Selector: {
            batt_m_batt_lang__ast_SelectorExpr sel = _batt_m_0->data.Selector;
            if (sel.effect_op) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("'~>' cannot be used in assignment target"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (sel.mutate) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("'#' cannot be used in assignment target"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (sel.arrow) {
                batt_m_batt_lang__checker_ExprRes xr = batt_m_batt_lang__checker_Checker_check_expr(arena, self, sel.x);
                if (self->has_err) {
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                if (!xr.typ.is_ptr || !xr.typ.is_mut) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot assign field through non-mutable pointer type "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), xr.typ) }, 2));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), xr.typ.type_id, __FILE__, __LINE__);
                batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__);
                if (nt.kind != batt_m_batt_lang__checker_TypeKind_Struct) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("pointer target is not a struct"));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                if ((nt.is_opaque || nt.is_sealed) && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, nt)) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot assign field '"), sel.name, BATT_TEXT("' of opaque or sealed struct '"), nt.name, BATT_TEXT("' outside module '"), nt.module_name, BATT_TEXT("'") }, 7));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                batt_opt_i64 _batt_m_2 = batt_m_batt_lang__checker_fn_find_field(arena, nt, sel.name);
                if (!_batt_m_2.ok) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("struct '"), nt.name, BATT_TEXT("' has no field '"), sel.name, BATT_TEXT("'") }, 5));
                    return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
                }
                int64_t fidx = _batt_m_2.value;
                return batt_m_batt_lang__checker_fn_expr_res(arena, _batt_slice_ptr_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__)->typ, true, xr.write_depth);
            }
            batt_m_batt_lang__checker_ExprRes base = batt_m_batt_lang__checker_Checker_check_lvalue_expr(arena, self, sel.x);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if ((base.typ.is_ptr || base.typ.is_slice) || (base.typ.type_id < INT64_C(0))) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("target has no field"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), base.typ.type_id, __FILE__, __LINE__);
            batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__);
            if (nt.kind != batt_m_batt_lang__checker_TypeKind_Struct) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, BATT_TEXT("target has no field"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if ((nt.is_opaque || nt.is_sealed) && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, nt)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot assign field '"), sel.name, BATT_TEXT("' of opaque or sealed struct '"), nt.name, BATT_TEXT("' outside module '"), nt.module_name, BATT_TEXT("'") }, 7));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            batt_opt_i64 _batt_m_3 = batt_m_batt_lang__checker_fn_find_field(arena, nt, sel.name);
            if (!_batt_m_3.ok) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, sel.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("struct '"), nt.name, BATT_TEXT("' has no field '"), sel.name, BATT_TEXT("'") }, 5));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            int64_t fidx = _batt_m_3.value;
            return batt_m_batt_lang__checker_fn_expr_res(arena, _batt_slice_ptr_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__)->typ, true, base.write_depth);
        }
        case batt_m_batt_lang__ast_Expr_tag_Index: {
            batt_m_batt_lang__ast_IndexExpr ix = _batt_m_0->data.Index;
            batt_m_batt_lang__checker_ExprRes xr = batt_m_batt_lang__checker_Checker_check_expr(arena, self, ix.x);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (!xr.typ.is_slice || !xr.typ.is_mut) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, ix.pos, BATT_TEXT("cannot assign element of non-mutable slice"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            batt_m_batt_lang__checker_Type i64_t = batt_m_batt_lang__checker_fn_value_type(arena, self->i64_id);
            batt_m_batt_lang__checker_ExprRes ir = batt_m_batt_lang__checker_Checker_check_operand(arena, self, ix.index, true, i64_t);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (!batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), ir.typ), i64_t)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *ix.index), BATT_TEXT("slice index must be i64"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_value_type(arena, xr.typ.type_id), true, xr.write_depth);
        }
        case batt_m_batt_lang__ast_Expr_tag_Deref: {
            batt_m_batt_lang__ast_DerefExpr de = _batt_m_0->data.Deref;
            batt_m_batt_lang__checker_ExprRes xr = batt_m_batt_lang__checker_Checker_check_expr(arena, self, de.expr);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            if (!xr.typ.is_ptr || !xr.typ.is_mut) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, de.pos, BATT_TEXT("cannot assign through non-mutable pointer"));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            int64_t du = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), xr.typ.type_id, __FILE__, __LINE__);
            if (_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, du, __FILE__, __LINE__)->is_opaque && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, du, __FILE__, __LINE__))) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, de.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot dereference pointer to opaque type '"), _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, du, __FILE__, __LINE__)->name, BATT_TEXT("' outside module '"), _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, du, __FILE__, __LINE__)->module_name, BATT_TEXT("'") }, 5));
                return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
            }
            return batt_m_batt_lang__checker_fn_expr_res(arena, batt_m_batt_lang__checker_fn_value_type(arena, xr.typ.type_id), true, xr.write_depth);
        }
        default: {
            batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *e), BATT_TEXT("invalid assignment target"));
            return batt_m_batt_lang__checker_fn_empty_expr_res(arena);
        }
        }
    }
}

static void batt_m_batt_lang__checker_Checker_check_let_else_stmt(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_LetElseStmt s) {
    if (s.is_opt) {
        if (batt_text_eq(s.pattern.bind_name, BATT_TEXT("_")) && s.opt_is_mut) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot use 'mut' with blank identifier '_'"));
            return;
        }
        bool has_exp = false;
        batt_m_batt_lang__checker_Type exp_t = batt_m_batt_lang__checker_fn_void_type(arena);
        {
            batt_m_batt_lang__ast_OptTypeExpr _batt_m_0 = s.opt_typ;
            if (_batt_m_0.tag == batt_m_batt_lang__ast_OptTypeExpr_tag_Some) {
                batt_m_batt_lang__ast_TypeExpr te = _batt_m_0.data.Some;
                exp_t = batt_m_batt_lang__checker_Checker_resolve_type(arena, self, te);
                if (self->has_err) {
                    return;
                }
                has_exp = true;
            }
        }
        batt_m_batt_lang__checker_ExprRes target = batt_m_batt_lang__checker_Checker_check_expr_expected_opt(arena, self, s.value, has_exp, exp_t, true);
        if (self->has_err) {
            return;
        }
        if (!target.is_opt) {
            if (s.propagate) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *s.value), BATT_TEXT("'?' requires an optional ('... or none') expression"));
            } else {
                batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *s.value), BATT_TEXT("let ... else requires an optional ('... or none') expression"));
            }
            return;
        }
        if (batt_m_batt_lang__checker_fn_type_is_effect(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), target.typ)) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("effect type "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), target.typ), BATT_TEXT(" cannot be bound to a local variable") }, 3));
            return;
        }
        batt_m_batt_lang__checker_Type final_t = target.typ;
        if (has_exp) {
            if (!batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), target.typ, exp_t)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("variable '"), s.pattern.bind_name, BATT_TEXT("' type mismatch: got "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), target.typ), BATT_TEXT(", want "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), exp_t) }, 6));
                return;
            }
            final_t = exp_t;
        }
        if (s.propagate) {
            batt_m_batt_lang__checker_ResolvedSig cur_sig = _batt_mut_slice_ptr_m_batt_lang__checker_FuncInfo(self->funcs, self->cur_func_id, __FILE__, __LINE__)->sig;
            if (self->in_anon_fn) {
                cur_sig = self->anon_sig;
            }
            if (!cur_sig.can_be_none) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot use '?' in a function that does not return '... or none'"));
                return;
            }
        } else {
            batt_m_batt_lang__checker_Checker_check_block(arena, self, s.else_block);
            if (self->has_err) {
                return;
            }
            if (!batt_m_batt_lang__checker_fn_ends_with_diverging(arena, s.else_block->stmts)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.else_block->pos, BATT_TEXT("let ... else block must diverge (return, break, or continue)"));
                return;
            }
        }
        if (!batt_text_eq(s.pattern.bind_name, BATT_TEXT("_"))) {
            int64_t vd = INT64_C(0);
            int64_t wd = INT64_C(0);
            if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), final_t)) {
                vd = target.depth;
                wd = target.write_depth;
            }
            _batt_call_fn_batt_m_batt_lang__checker_Checker_declare_var(arena, self, s.pattern.pos, (batt_m_batt_lang__checker_VarInfo){
                .name = s.pattern.bind_name,
                .typ = final_t,
                .is_mut = s.opt_is_mut,
                .is_param = false,
                .ro_view = false,
                .decl_depth = self->arena_depth,
                .val_depth = vd,
                .write_depth = wd,
                .scope_level = self->scope_level,
                .av = batt_m_batt_lang__checker_fn_no_av(arena),
            }, __FILE__, __LINE__);
            batt_m_batt_lang__checker_Checker_an_bind(arena, self, s.pattern.bind_name, batt_m_batt_lang__checker_Checker_an_eval(arena, self, s.value));
        }
        return;
    }
    bool target_is_arena = batt_m_batt_lang__checker_Checker_is_place_expr(arena, self, s.value);
    batt_m_batt_lang__checker_ExprRes target = batt_m_batt_lang__checker_Checker_check_expr_or_arena_place(arena, self, s.value, target_is_arena);
    if (self->has_err) {
        return;
    }
    if ((target.typ.is_ptr || target.typ.is_slice) || (target.typ.type_id < INT64_C(0))) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *s.value), BATT_TEXT("let ... else target must be an enum type"));
        return;
    }
    int64_t enum_id = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), target.typ.type_id, __FILE__, __LINE__);
    batt_m_batt_lang__checker_NamedType et = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, enum_id, __FILE__, __LINE__);
    if ((et.kind != batt_m_batt_lang__checker_TypeKind_IntEnum) && (et.kind != batt_m_batt_lang__checker_TypeKind_TaggedEnum)) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *s.value), BATT_TEXT("let ... else target must be an enum type"));
        return;
    }
    if ((et.is_opaque || et.is_sealed) && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, et)) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *s.value), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot match on opaque or sealed enum '"), et.name, BATT_TEXT("' outside module '"), et.module_name, BATT_TEXT("'") }, 5));
        return;
    }
    batt_m_batt_lang__ast_MatchPattern pat = s.pattern;
    batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_lookup_type(arena, self, pat.pos, pat.module_name, pat.type_name);
    if (!_batt_m_1.ok) {
        return;
    }
    int64_t pat_tid = _batt_m_1.value;
    if (pat_tid != enum_id) {
        batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("let ... else pattern type does not match target enum"));
        return;
    }
    int64_t total = (int64_t)et.variants->len;
    if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
        total = (int64_t)et.enum_values->len;
    }
    batt_mut_slice_bool seen = _batt_new_slice_fill_bool(arena, false, total, __FILE__, __LINE__);
    int64_t seen_cnt = INT64_C(0);
    bool has_bind = false;
    batt_m_batt_lang__checker_Type bind_typ = batt_m_batt_lang__checker_fn_void_type(arena);
    if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
        batt_opt_i64 _batt_m_2 = batt_m_batt_lang__checker_fn_find_enum_value(arena, et, pat.item_name);
        if (!_batt_m_2.ok) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("unknown enumerator in let ... else pattern"));
            return;
        }
        int64_t eidx = _batt_m_2.value;
        if (!batt_text_is_empty(pat.bind_name)) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("integer enum variant has no payload"));
            return;
        }
        _batt_mut_slice_set_bool(seen, eidx, true, __FILE__, __LINE__);
        seen_cnt = INT64_C(1);
    } else {
        batt_opt_i64 _batt_m_3 = batt_m_batt_lang__checker_fn_find_variant(arena, et, pat.item_name);
        if (!_batt_m_3.ok) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("unknown variant in let ... else pattern"));
            return;
        }
        int64_t vidx = _batt_m_3.value;
        batt_m_batt_lang__checker_VariantInfo vi = _batt_slice_get_m_batt_lang__checker_VariantInfo(et.variants, vidx, __FILE__, __LINE__);
        if (vi.has_payload && batt_text_is_empty(pat.bind_name)) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("variant requires a payload binding"));
            return;
        }
        if (!vi.has_payload && !batt_text_is_empty(pat.bind_name)) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("variant has no payload"));
            return;
        }
        _batt_mut_slice_set_bool(seen, vidx, true, __FILE__, __LINE__);
        seen_cnt = INT64_C(1);
        if (vi.has_payload && !batt_text_eq(pat.bind_name, BATT_TEXT("_"))) {
            has_bind = true;
            if (pat.bind_is_ptr) {
                if (!target_is_arena) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("cannot bind pointer pattern '*' to non-arena value"));
                    return;
                }
                if (vi.payload.is_ptr || vi.payload.is_slice) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("cannot bind pointer pattern '*' to pointer or slice payload"));
                    return;
                }
                bind_typ = (batt_m_batt_lang__checker_Type){
                    .is_ptr = true,
                    .is_slice = false,
                    .is_mut = target.is_mut,
                    .type_id = vi.payload.type_id,
                };
            } else {
                bind_typ = vi.payload;
                if (target_is_arena && !target.is_mut) {
                    bind_typ = batt_m_batt_lang__checker_Checker_read_only_view(arena, self, pat.pos, bind_typ);
                    if (self->has_err) {
                        return;
                    }
                }
            }
        } else if (pat.bind_is_ptr) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("cannot use pointer binding '*' with wildcard '_'"));
            return;
        }
    }
    if (s.has_arms) {
        bool has_wildcard = false;
        {
            batt_slice_m_batt_lang__ast_MatchArm _batt_it_4 = s.else_arms;
            for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                int64_t ai = (int64_t)_batt_i_4;
                batt_m_batt_lang__ast_MatchArm arm = _batt_it_4->ptr[_batt_i_4];
                if (arm.is_wildcard) {
                    if (s.propagate) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, arm.pos, BATT_TEXT("cannot use wildcard '_' in let ... = expr? else (use let ... else without '?')"));
                        return;
                    }
                    if (ai != batt_sub_i64((int64_t)s.else_arms->len, INT64_C(1))) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, arm.pos, BATT_TEXT("wildcard '_' must be the last match arm"));
                        return;
                    }
                    if (seen_cnt == total) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, arm.pos, BATT_TEXT("unreachable wildcard '_' in let ... else (all variants already covered)"));
                        return;
                    }
                    has_wildcard = true;
                    batt_m_batt_lang__checker_Checker_check_block(arena, self, arm.body);
                    if (self->has_err) {
                        return;
                    }
                    if (!batt_m_batt_lang__checker_fn_ends_with_diverging(arena, arm.body->stmts)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, arm.pos, BATT_TEXT("let ... else arm must diverge (return, break, or continue)"));
                        return;
                    }
                    continue;
                }
                bool is_or = ((int64_t)arm.patterns->len > INT64_C(1));
                {
                    batt_slice_m_batt_lang__ast_MatchPattern _batt_it_5 = arm.patterns;
                    for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5->len; _batt_i_5++) {
                        batt_m_batt_lang__ast_MatchPattern ep = _batt_it_5->ptr[_batt_i_5];
                        batt_opt_i64 _batt_m_6 = batt_m_batt_lang__checker_Checker_lookup_type(arena, self, ep.pos, ep.module_name, ep.type_name);
                        if (!_batt_m_6.ok) {
                            return;
                        }
                        int64_t ep_tid = _batt_m_6.value;
                        if (ep_tid != enum_id) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, ep.pos, BATT_TEXT("match arm type does not match target enum"));
                            return;
                        }
                        if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                            batt_opt_i64 _batt_m_7 = batt_m_batt_lang__checker_fn_find_enum_value(arena, et, ep.item_name);
                            if (!_batt_m_7.ok) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, ep.pos, BATT_TEXT("unknown enumerator in match arm"));
                                return;
                            }
                            int64_t eidx = _batt_m_7.value;
                            if (_batt_mut_slice_get_bool(seen, eidx, __FILE__, __LINE__)) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, ep.pos, BATT_TEXT("duplicate match arm"));
                                return;
                            }
                            if (!batt_text_is_empty(ep.bind_name)) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, ep.pos, BATT_TEXT("integer enum variant has no payload"));
                                return;
                            }
                            _batt_mut_slice_set_bool(seen, eidx, true, __FILE__, __LINE__);
                            seen_cnt = batt_add_i64(seen_cnt, INT64_C(1));
                        } else {
                            batt_opt_i64 _batt_m_8 = batt_m_batt_lang__checker_fn_find_variant(arena, et, ep.item_name);
                            if (!_batt_m_8.ok) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, ep.pos, BATT_TEXT("unknown variant in match arm"));
                                return;
                            }
                            int64_t vidx = _batt_m_8.value;
                            if (_batt_mut_slice_get_bool(seen, vidx, __FILE__, __LINE__)) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, ep.pos, BATT_TEXT("duplicate match arm"));
                                return;
                            }
                            batt_m_batt_lang__checker_VariantInfo vi = _batt_slice_get_m_batt_lang__checker_VariantInfo(et.variants, vidx, __FILE__, __LINE__);
                            if (vi.has_payload && batt_text_is_empty(ep.bind_name)) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, ep.pos, BATT_TEXT("variant requires a payload binding"));
                                return;
                            }
                            if (!vi.has_payload && !batt_text_is_empty(ep.bind_name)) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, ep.pos, BATT_TEXT("variant has no payload"));
                                return;
                            }
                            if ((is_or && !batt_text_is_empty(ep.bind_name)) && !batt_text_eq(ep.bind_name, BATT_TEXT("_"))) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, ep.pos, BATT_TEXT("cannot bind variable in OR match pattern"));
                                return;
                            }
                            if (is_or && ep.bind_is_ptr) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, ep.pos, BATT_TEXT("cannot use pointer binding '*' with wildcard '_'"));
                                return;
                            }
                            _batt_mut_slice_set_bool(seen, vidx, true, __FILE__, __LINE__);
                            seen_cnt = batt_add_i64(seen_cnt, INT64_C(1));
                        }
                    }
                }
                if ((et.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) && !is_or) {
                    batt_m_batt_lang__ast_MatchPattern ep0 = _batt_slice_get_m_batt_lang__ast_MatchPattern(arm.patterns, INT64_C(0), __FILE__, __LINE__);
                    batt_opt_i64 _batt_or_9 = batt_m_batt_lang__checker_fn_find_variant(arena, et, ep0.item_name);
                    int64_t _batt_orv_9 = _batt_or_9.ok ? _batt_or_9.value : INT64_C(0);
                    batt_m_batt_lang__checker_VariantInfo vi = _batt_slice_get_m_batt_lang__checker_VariantInfo(et.variants, _batt_orv_9, __FILE__, __LINE__);
                    _batt_call_fn_batt_m_batt_lang__checker_Checker_push_scope(arena, self, __FILE__, __LINE__);
                    if (vi.has_payload && !batt_text_eq(ep0.bind_name, BATT_TEXT("_"))) {
                        batt_m_batt_lang__checker_Type bt = vi.payload;
                        int64_t bd = INT64_C(0);
                        int64_t wd = INT64_C(0);
                        if (ep0.bind_is_ptr) {
                            if (!target_is_arena) {
                                _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                                batt_m_batt_lang__checker_Checker_fail(arena, self, ep0.pos, BATT_TEXT("cannot bind pointer pattern '*' to non-arena value"));
                                return;
                            }
                            if (vi.payload.is_ptr || vi.payload.is_slice) {
                                _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                                batt_m_batt_lang__checker_Checker_fail(arena, self, ep0.pos, BATT_TEXT("cannot bind pointer pattern '*' to pointer or slice payload"));
                                return;
                            }
                            bt = (batt_m_batt_lang__checker_Type){
                                .is_ptr = true,
                                .is_slice = false,
                                .is_mut = target.is_mut,
                                .type_id = vi.payload.type_id,
                            };
                            bd = target.depth;
                            wd = target.write_depth;
                        } else {
                            if (target_is_arena && !target.is_mut) {
                                bt = batt_m_batt_lang__checker_Checker_read_only_view(arena, self, ep0.pos, bt);
                                if (self->has_err) {
                                    _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                                    return;
                                }
                            }
                            if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), bt)) {
                                bd = target.depth;
                                wd = target.write_depth;
                            }
                        }
                        _batt_call_fn_batt_m_batt_lang__checker_Checker_declare_var(arena, self, ep0.pos, (batt_m_batt_lang__checker_VarInfo){
                            .name = ep0.bind_name,
                            .typ = bt,
                            .is_mut = false,
                            .is_param = false,
                            .ro_view = false,
                            .decl_depth = self->arena_depth,
                            .val_depth = bd,
                            .write_depth = wd,
                            .scope_level = self->scope_level,
                            .av = batt_m_batt_lang__checker_fn_no_av(arena),
                        }, __FILE__, __LINE__);
                        batt_m_batt_lang__checker_Checker_an_bind(arena, self, ep0.bind_name, batt_m_batt_lang__checker_Checker_an_pat_av(arena, self, s.value, ep0.item_name, ep0.bind_is_ptr));
                    } else if (ep0.bind_is_ptr) {
                        _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                        batt_m_batt_lang__checker_Checker_fail(arena, self, ep0.pos, BATT_TEXT("cannot use pointer binding '*' with wildcard '_'"));
                        return;
                    }
                    {
                        batt_slice_m_batt_lang__ast_Stmt _batt_it_10 = arm.body->stmts;
                        for (size_t _batt_i_10 = 0; _batt_i_10 < _batt_it_10->len; _batt_i_10++) {
                            batt_m_batt_lang__ast_Stmt st = _batt_it_10->ptr[_batt_i_10];
                            batt_m_batt_lang__checker_Checker_check_stmt(arena, self, st);
                            if (self->has_err) {
                                _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                                return;
                            }
                        }
                    }
                    _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                } else {
                    batt_m_batt_lang__checker_Checker_check_block(arena, self, arm.body);
                    if (self->has_err) {
                        return;
                    }
                }
                if (!batt_m_batt_lang__checker_fn_ends_with_diverging(arena, arm.body->stmts)) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, arm.pos, BATT_TEXT("let ... else arm must diverge (return, break, or continue)"));
                    return;
                }
            }
        }
        if (s.propagate) {
            if (seen_cnt == total) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("unreachable '?' in let ... (all variants already handled)"));
                return;
            }
            batt_m_batt_lang__checker_ResolvedSig cur_sig = _batt_mut_slice_ptr_m_batt_lang__checker_FuncInfo(self->funcs, self->cur_func_id, __FILE__, __LINE__)->sig;
            if (self->in_anon_fn) {
                cur_sig = self->anon_sig;
            }
            if ((((!cur_sig.has_return || cur_sig.can_be_none) || cur_sig.return_type.is_ptr) || cur_sig.return_type.is_slice) || (cur_sig.return_type.type_id < INT64_C(0))) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot use '?' in a function that does not return an enum"));
                return;
            }
            int64_t ret_enum_id = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), cur_sig.return_type.type_id, __FILE__, __LINE__);
            batt_m_batt_lang__checker_NamedType ret_et = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, ret_enum_id, __FILE__, __LINE__);
            if ((ret_et.kind != batt_m_batt_lang__checker_TypeKind_IntEnum) && (ret_et.kind != batt_m_batt_lang__checker_TypeKind_TaggedEnum)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot use '?' in a function that does not return an enum"));
                return;
            }
            if ((ret_et.is_opaque || ret_et.is_sealed) && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, ret_et)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot construct opaque or sealed enum '"), ret_et.name, BATT_TEXT("' outside module '"), ret_et.module_name, BATT_TEXT("'") }, 5));
                return;
            }
            if (et.kind != ret_et.kind) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot propagate '"), et.name, BATT_TEXT("' to return type '"), ret_et.name, BATT_TEXT("'") }, 5));
                return;
            }
            {
                int64_t _batt_e_11 = total;
                for (int64_t idx = INT64_C(0); idx < _batt_e_11; idx++) {
                    if (_batt_mut_slice_get_bool(seen, idx, __FILE__, __LINE__)) {
                        continue;
                    }
                    if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                        batt_text ev_name = _batt_slice_ptr_m_batt_lang__checker_EnumValueInfo(et.enum_values, idx, __FILE__, __LINE__)->name;
                        if (enum_id != ret_enum_id) {
                            batt_opt_i64 _batt_m_12 = batt_m_batt_lang__checker_fn_find_enum_value(arena, ret_et, ev_name);
                            if (!_batt_m_12.ok) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot propagate enumerator '"), et.name, BATT_TEXT("."), ev_name, BATT_TEXT("' to return type '"), ret_et.name, BATT_TEXT("'") }, 7));
                                return;
                            }
                        }
                    } else {
                        batt_m_batt_lang__checker_VariantInfo vi = _batt_slice_get_m_batt_lang__checker_VariantInfo(et.variants, idx, __FILE__, __LINE__);
                        batt_m_batt_lang__checker_Type pv = vi.payload;
                        if ((vi.has_payload && target_is_arena) && !target.is_mut) {
                            if (pv.is_ptr || pv.is_slice) {
                                pv = (batt_m_batt_lang__checker_Type){
                                    .is_ptr = pv.is_ptr,
                                    .is_slice = pv.is_slice,
                                    .is_mut = false,
                                    .type_id = pv.type_id,
                                };
                            } else if (batt_m_batt_lang__checker_fn_type_contains_mut_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), pv)) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot propagate variant '"), et.name, BATT_TEXT("."), vi.name, BATT_TEXT("': its payload "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), pv), BATT_TEXT(" holds mutable references and cannot be taken out of a read-only place") }, 7));
                                return;
                            }
                        }
                        batt_opt_i64 _batt_m_13 = batt_m_batt_lang__checker_fn_find_variant(arena, ret_et, vi.name);
                        if (!_batt_m_13.ok) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot propagate variant '"), et.name, BATT_TEXT("."), vi.name, BATT_TEXT("' to return type '"), ret_et.name, BATT_TEXT("'") }, 7));
                            return;
                        }
                        int64_t rvidx = _batt_m_13.value;
                        batt_m_batt_lang__checker_VariantInfo rvi = _batt_slice_get_m_batt_lang__checker_VariantInfo(ret_et.variants, rvidx, __FILE__, __LINE__);
                        if ((vi.has_payload != rvi.has_payload) || (vi.has_payload && !batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), pv, rvi.payload))) {
                            if (enum_id == ret_enum_id) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot propagate variant '"), et.name, BATT_TEXT("."), vi.name, BATT_TEXT("' from a read-only place: '"), rvi.name, BATT_TEXT("' needs "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), rvi.payload), BATT_TEXT(" but only "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), pv), BATT_TEXT(" can be read") }, 11));
                            } else {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot propagate variant '"), et.name, BATT_TEXT("."), vi.name, BATT_TEXT("' to '"), ret_et.name, BATT_TEXT("."), rvi.name, BATT_TEXT("' (payload type mismatch)") }, 9));
                            }
                            return;
                        }
                        if (((batt_m_batt_lang__checker_Checker_judges_arena(arena, self) && vi.has_payload) && batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), vi.payload)) && (target.depth > INT64_C(0))) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot propagate arena-local value without 'keep'"));
                            return;
                        }
                    }
                }
            }
        } else if (!has_wildcard && (seen_cnt != total)) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("non-exhaustive let ... else on "), et.name }, 2));
            return;
        }
    } else {
        batt_m_batt_lang__checker_Checker_check_block(arena, self, s.else_block);
        if (self->has_err) {
            return;
        }
        if (!batt_m_batt_lang__checker_fn_ends_with_diverging(arena, s.else_block->stmts)) {
            batt_m_batt_lang__checker_Checker_fail(arena, self, s.else_block->pos, BATT_TEXT("let ... else block must diverge (return, break, or continue)"));
            return;
        }
    }
    if (has_bind) {
        int64_t bd = INT64_C(0);
        int64_t wd = INT64_C(0);
        if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), bind_typ)) {
            bd = target.depth;
            wd = target.write_depth;
        }
        _batt_call_fn_batt_m_batt_lang__checker_Checker_declare_var(arena, self, pat.pos, (batt_m_batt_lang__checker_VarInfo){
            .name = pat.bind_name,
            .typ = bind_typ,
            .is_mut = false,
            .is_param = false,
            .ro_view = false,
            .decl_depth = self->arena_depth,
            .val_depth = bd,
            .write_depth = wd,
            .scope_level = self->scope_level,
            .av = batt_m_batt_lang__checker_fn_no_av(arena),
        }, __FILE__, __LINE__);
        batt_m_batt_lang__checker_Checker_an_bind(arena, self, pat.bind_name, batt_m_batt_lang__checker_Checker_an_pat_av(arena, self, s.value, pat.item_name, pat.bind_is_ptr));
    }
}

static void batt_m_batt_lang__checker_Checker_check_stmt(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_Stmt stmt) {
    if (self->an_on && !self->an_reach) {
        return;
    }
    {
        batt_m_batt_lang__ast_Stmt _batt_m_0 = stmt;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__ast_Stmt_tag_Let: {
            batt_m_batt_lang__ast_LetStmt s = _batt_m_0.data.Let;
            if (batt_text_eq(s.name, BATT_TEXT("_")) && s.is_mut) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot use 'mut' with blank identifier '_'"));
                return;
            }
            bool has_exp = false;
            batt_m_batt_lang__checker_Type exp_t = batt_m_batt_lang__checker_fn_void_type(arena);
            {
                batt_m_batt_lang__ast_OptTypeExpr _batt_m_1 = s.typ;
                if (_batt_m_1.tag == batt_m_batt_lang__ast_OptTypeExpr_tag_Some) {
                    batt_m_batt_lang__ast_TypeExpr te = _batt_m_1.data.Some;
                    exp_t = batt_m_batt_lang__checker_Checker_resolve_type(arena, self, te);
                    if (self->has_err) {
                        return;
                    }
                    has_exp = true;
                }
            }
            batt_m_batt_lang__checker_ExprRes val = batt_m_batt_lang__checker_Checker_check_expr_expected(arena, self, s.value, has_exp, exp_t);
            if (self->has_err) {
                return;
            }
            if (val.typ.type_id < INT64_C(0)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot bind void expression in 'let'"));
                return;
            }
            if (batt_m_batt_lang__checker_fn_type_is_effect(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), val.typ)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("effect type "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), val.typ), BATT_TEXT(" cannot be bound to a local variable") }, 3));
                return;
            }
            batt_m_batt_lang__checker_Type final_t = val.typ;
            if (has_exp) {
                if (!batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), val.typ, exp_t)) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("variable '"), s.name, BATT_TEXT("' type mismatch: got "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), val.typ), BATT_TEXT(", want "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), exp_t) }, 6));
                    return;
                }
                final_t = exp_t;
            }
            if (!batt_text_eq(s.name, BATT_TEXT("_"))) {
                int64_t vd = val.depth;
                int64_t wd = val.write_depth;
                if (!batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), final_t)) {
                    vd = INT64_C(0);
                    wd = self->arena_depth;
                }
                _batt_call_fn_batt_m_batt_lang__checker_Checker_declare_var(arena, self, s.pos, (batt_m_batt_lang__checker_VarInfo){
                    .name = s.name,
                    .typ = final_t,
                    .is_mut = s.is_mut,
                    .is_param = false,
                    .ro_view = false,
                    .decl_depth = self->arena_depth,
                    .val_depth = vd,
                    .write_depth = wd,
                    .scope_level = self->scope_level,
                    .av = batt_m_batt_lang__checker_fn_no_av(arena),
                }, __FILE__, __LINE__);
                batt_m_batt_lang__checker_Checker_an_bind(arena, self, s.name, batt_m_batt_lang__checker_Checker_an_eval(arena, self, s.value));
            }
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Assign: {
            batt_m_batt_lang__ast_AssignStmt s = _batt_m_0.data.Assign;
            batt_m_batt_lang__checker_Type place_t = batt_m_batt_lang__checker_Checker_check_assign_stmt(arena, self, s);
            if (self->an_on && !self->has_err) {
                batt_m_batt_lang__checker_Checker_an_assign(arena, self, s, place_t);
            }
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_LetElse: {
            batt_m_batt_lang__ast_LetElseStmt s = _batt_m_0.data.LetElse;
            batt_m_batt_lang__checker_AState an_pre = batt_m_batt_lang__checker_fn_unreachable_state(arena);
            if (self->an_on) {
                an_pre = batt_m_batt_lang__checker_Checker_an_snapshot(arena, self);
            }
            batt_m_batt_lang__checker_Checker_check_let_else_stmt(arena, self, s);
            if (self->an_on && !self->has_err) {
                batt_m_batt_lang__checker_Checker_an_restore(arena, self, an_pre);
                if (s.propagate) {
                    batt_m_batt_lang__checker_Checker_an_return(arena, self, batt_m_batt_lang__checker_Checker_an_eval(arena, self, s.value), batt_m_batt_lang__checker_Checker_an_ret_type(arena, self));
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_If: {
            batt_m_batt_lang__ast_IfStmt s = _batt_m_0.data.If;
            batt_m_batt_lang__checker_Checker_check_if_stmt(arena, self, s);
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_IfLet: {
            batt_m_batt_lang__ast_IfLetStmt s = _batt_m_0.data.IfLet;
            batt_m_batt_lang__checker_Checker_check_if_let_stmt(arena, self, s);
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_While:
        case batt_m_batt_lang__ast_Stmt_tag_For: {
            if (self->an_on) {
                batt_m_batt_lang__checker_Checker_an_loop(arena, self, stmt);
            } else {
                batt_m_batt_lang__checker_Checker_check_loop_once(arena, self, stmt);
            }
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Arena: {
            batt_m_batt_lang__ast_ArenaStmt s = _batt_m_0.data.Arena;
            self->arena_depth = batt_add_i64(self->arena_depth, INT64_C(1));
            batt_m_batt_lang__checker_Checker_check_block(arena, self, s.body);
            self->arena_depth = batt_sub_i64(self->arena_depth, INT64_C(1));
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Break: {
            batt_m_util__diag_Pos pos = _batt_m_0.data.Break;
            if (self->loop_depth == INT64_C(0)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, pos, BATT_TEXT("'break' is only allowed inside a while loop"));
            }
            if (self->an_on) {
                batt_m_batt_lang__checker_Checker_an_jump(arena, self, false);
            }
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Continue: {
            batt_m_util__diag_Pos pos = _batt_m_0.data.Continue;
            if (self->loop_depth == INT64_C(0)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, pos, BATT_TEXT("'continue' is only allowed inside a while loop"));
            }
            if (self->an_on) {
                batt_m_batt_lang__checker_Checker_an_jump(arena, self, true);
            }
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Match: {
            batt_m_batt_lang__ast_MatchStmt s = _batt_m_0.data.Match;
            bool target_is_arena = batt_m_batt_lang__checker_Checker_is_place_expr(arena, self, s.target);
            batt_m_batt_lang__checker_ExprRes target = batt_m_batt_lang__checker_Checker_check_expr_or_arena_place(arena, self, s.target, target_is_arena);
            if (self->has_err) {
                return;
            }
            if ((target.typ.is_ptr || target.typ.is_slice) || (target.typ.type_id < INT64_C(0))) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *s.target), BATT_TEXT("match target must be an enum type"));
                return;
            }
            int64_t enum_id = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), target.typ.type_id, __FILE__, __LINE__);
            batt_m_batt_lang__checker_NamedType et = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, enum_id, __FILE__, __LINE__);
            if ((et.kind != batt_m_batt_lang__checker_TypeKind_IntEnum) && (et.kind != batt_m_batt_lang__checker_TypeKind_TaggedEnum)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *s.target), BATT_TEXT("match target must be an enum type"));
                return;
            }
            if ((et.is_opaque || et.is_sealed) && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, et)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *s.target), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot match on opaque or sealed enum '"), et.name, BATT_TEXT("' outside module '"), et.module_name, BATT_TEXT("'") }, 5));
                return;
            }
            int64_t total = (int64_t)et.variants->len;
            if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                total = (int64_t)et.enum_values->len;
            }
            batt_mut_slice_bool seen = _batt_new_slice_fill_bool(arena, false, total, __FILE__, __LINE__);
            int64_t seen_cnt = INT64_C(0);
            bool has_wildcard = false;
            batt_m_batt_lang__checker_AState an_pre = batt_m_batt_lang__checker_fn_unreachable_state(arena);
            batt_m_batt_lang__checker_AState an_acc = batt_m_batt_lang__checker_fn_unreachable_state(arena);
            if (self->an_on) {
                an_pre = batt_m_batt_lang__checker_Checker_an_snapshot(arena, self);
            }
            {
                batt_slice_m_batt_lang__ast_MatchArm _batt_it_2 = s.arms;
                for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                    int64_t ai = (int64_t)_batt_i_2;
                    batt_m_batt_lang__ast_MatchArm arm = _batt_it_2->ptr[_batt_i_2];
                    if (self->an_on && (ai > INT64_C(0))) {
                        an_acc = batt_m_batt_lang__checker_fn_an_join(arena, an_acc, batt_m_batt_lang__checker_Checker_an_snapshot(arena, self));
                        batt_m_batt_lang__checker_Checker_an_restore(arena, self, an_pre);
                    }
                    if (arm.is_wildcard) {
                        if (ai != batt_sub_i64((int64_t)s.arms->len, INT64_C(1))) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, arm.pos, BATT_TEXT("wildcard '_' must be the last match arm"));
                            return;
                        }
                        if (seen_cnt == total) {
                            batt_m_batt_lang__checker_Checker_fail(arena, self, arm.pos, BATT_TEXT("unreachable wildcard '_' in match (all variants already covered)"));
                            return;
                        }
                        has_wildcard = true;
                        batt_m_batt_lang__checker_Checker_check_block(arena, self, arm.body);
                        if (self->has_err) {
                            return;
                        }
                        continue;
                    }
                    bool is_or = ((int64_t)arm.patterns->len > INT64_C(1));
                    {
                        batt_slice_m_batt_lang__ast_MatchPattern _batt_it_3 = arm.patterns;
                        for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                            batt_m_batt_lang__ast_MatchPattern pat = _batt_it_3->ptr[_batt_i_3];
                            batt_opt_i64 _batt_m_4 = batt_m_batt_lang__checker_Checker_lookup_type(arena, self, pat.pos, pat.module_name, pat.type_name);
                            if (!_batt_m_4.ok) {
                                return;
                            }
                            int64_t pat_tid = _batt_m_4.value;
                            if (pat_tid != enum_id) {
                                batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("match arm type does not match target enum"));
                                return;
                            }
                            if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                                batt_opt_i64 _batt_m_5 = batt_m_batt_lang__checker_fn_find_enum_value(arena, et, pat.item_name);
                                if (!_batt_m_5.ok) {
                                    batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("unknown enumerator in match arm"));
                                    return;
                                }
                                int64_t eidx = _batt_m_5.value;
                                if (_batt_mut_slice_get_bool(seen, eidx, __FILE__, __LINE__)) {
                                    batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("duplicate match arm"));
                                    return;
                                }
                                if (!batt_text_is_empty(pat.bind_name)) {
                                    batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("integer enum variant has no payload"));
                                    return;
                                }
                                _batt_mut_slice_set_bool(seen, eidx, true, __FILE__, __LINE__);
                                seen_cnt = batt_add_i64(seen_cnt, INT64_C(1));
                            } else {
                                batt_opt_i64 _batt_m_6 = batt_m_batt_lang__checker_fn_find_variant(arena, et, pat.item_name);
                                if (!_batt_m_6.ok) {
                                    batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("unknown variant in match arm"));
                                    return;
                                }
                                int64_t vidx = _batt_m_6.value;
                                if (_batt_mut_slice_get_bool(seen, vidx, __FILE__, __LINE__)) {
                                    batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("duplicate match arm"));
                                    return;
                                }
                                batt_m_batt_lang__checker_VariantInfo vi = _batt_slice_get_m_batt_lang__checker_VariantInfo(et.variants, vidx, __FILE__, __LINE__);
                                if (vi.has_payload && batt_text_is_empty(pat.bind_name)) {
                                    batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("variant requires a payload binding"));
                                    return;
                                }
                                if (!vi.has_payload && !batt_text_is_empty(pat.bind_name)) {
                                    batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("variant has no payload"));
                                    return;
                                }
                                if ((is_or && !batt_text_is_empty(pat.bind_name)) && !batt_text_eq(pat.bind_name, BATT_TEXT("_"))) {
                                    batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("cannot bind variable in OR match pattern"));
                                    return;
                                }
                                if (is_or && pat.bind_is_ptr) {
                                    batt_m_batt_lang__checker_Checker_fail(arena, self, pat.pos, BATT_TEXT("cannot use pointer binding '*' with wildcard '_'"));
                                    return;
                                }
                                _batt_mut_slice_set_bool(seen, vidx, true, __FILE__, __LINE__);
                                seen_cnt = batt_add_i64(seen_cnt, INT64_C(1));
                            }
                        }
                    }
                    if ((et.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) && !is_or) {
                        batt_m_batt_lang__ast_MatchPattern pat0 = _batt_slice_get_m_batt_lang__ast_MatchPattern(arm.patterns, INT64_C(0), __FILE__, __LINE__);
                        batt_opt_i64 _batt_or_7 = batt_m_batt_lang__checker_fn_find_variant(arena, et, pat0.item_name);
                        int64_t _batt_orv_7 = _batt_or_7.ok ? _batt_or_7.value : INT64_C(0);
                        batt_m_batt_lang__checker_VariantInfo vi = _batt_slice_get_m_batt_lang__checker_VariantInfo(et.variants, _batt_orv_7, __FILE__, __LINE__);
                        _batt_call_fn_batt_m_batt_lang__checker_Checker_push_scope(arena, self, __FILE__, __LINE__);
                        if (vi.has_payload && !batt_text_eq(pat0.bind_name, BATT_TEXT("_"))) {
                            batt_m_batt_lang__checker_Type bt = vi.payload;
                            int64_t bd = INT64_C(0);
                            int64_t wd = INT64_C(0);
                            if (pat0.bind_is_ptr) {
                                if (!target_is_arena) {
                                    _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                                    batt_m_batt_lang__checker_Checker_fail(arena, self, pat0.pos, BATT_TEXT("cannot bind pointer pattern '*' to non-arena value"));
                                    return;
                                }
                                if (vi.payload.is_ptr || vi.payload.is_slice) {
                                    _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                                    batt_m_batt_lang__checker_Checker_fail(arena, self, pat0.pos, BATT_TEXT("cannot bind pointer pattern '*' to pointer or slice payload"));
                                    return;
                                }
                                bt = (batt_m_batt_lang__checker_Type){
                                    .is_ptr = true,
                                    .is_slice = false,
                                    .is_mut = target.is_mut,
                                    .type_id = vi.payload.type_id,
                                };
                                bd = target.depth;
                                wd = target.write_depth;
                            } else {
                                if (target_is_arena && !target.is_mut) {
                                    bt = batt_m_batt_lang__checker_Checker_read_only_view(arena, self, pat0.pos, bt);
                                    if (self->has_err) {
                                        _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                                        return;
                                    }
                                }
                                if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), bt)) {
                                    bd = target.depth;
                                    wd = target.write_depth;
                                }
                            }
                            _batt_call_fn_batt_m_batt_lang__checker_Checker_declare_var(arena, self, pat0.pos, (batt_m_batt_lang__checker_VarInfo){
                                .name = pat0.bind_name,
                                .typ = bt,
                                .is_mut = false,
                                .is_param = false,
                                .ro_view = false,
                                .decl_depth = self->arena_depth,
                                .val_depth = bd,
                                .write_depth = wd,
                                .scope_level = self->scope_level,
                                .av = batt_m_batt_lang__checker_fn_no_av(arena),
                            }, __FILE__, __LINE__);
                            batt_m_batt_lang__checker_Checker_an_bind(arena, self, pat0.bind_name, batt_m_batt_lang__checker_Checker_an_pat_av(arena, self, s.target, pat0.item_name, pat0.bind_is_ptr));
                        } else if (pat0.bind_is_ptr) {
                            _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                            batt_m_batt_lang__checker_Checker_fail(arena, self, pat0.pos, BATT_TEXT("cannot use pointer binding '*' with wildcard '_'"));
                            return;
                        }
                        {
                            batt_slice_m_batt_lang__ast_Stmt _batt_it_8 = arm.body->stmts;
                            for (size_t _batt_i_8 = 0; _batt_i_8 < _batt_it_8->len; _batt_i_8++) {
                                batt_m_batt_lang__ast_Stmt st = _batt_it_8->ptr[_batt_i_8];
                                batt_m_batt_lang__checker_Checker_check_stmt(arena, self, st);
                                if (self->has_err) {
                                    _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                                    return;
                                }
                            }
                        }
                        _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                    } else {
                        batt_m_batt_lang__checker_Checker_check_block(arena, self, arm.body);
                        if (self->has_err) {
                            return;
                        }
                    }
                }
            }
            if (!has_wildcard && (seen_cnt != total)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("non-exhaustive match on "), et.name }, 2));
            }
            if ((self->an_on && !self->has_err) && !(s.arms->len == 0)) {
                batt_m_batt_lang__checker_Checker_an_restore(arena, self, batt_m_batt_lang__checker_fn_an_join(arena, an_acc, batt_m_batt_lang__checker_Checker_an_snapshot(arena, self)));
            }
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Call: {
            batt_m_batt_lang__ast_CallStmt s = _batt_m_0.data.Call;
            {
                const batt_m_batt_lang__ast_Expr *_batt_m_9 = s.expr;
                if (_batt_m_9->tag == batt_m_batt_lang__ast_Expr_tag_Call) {
                    batt_m_batt_lang__ast_CallExpr ce = _batt_m_9->data.Call;
                    batt_m_batt_lang__checker_ExprRes cr = batt_m_batt_lang__checker_Checker_check_call(arena, self, ce);
                    if (!self->has_err && cr.is_opt) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("optional return value ('... or none') cannot be ignored (handle with 'else', '?', 'if let', or 'or')"));
                    } else if (!self->has_err && (cr.typ.type_id >= INT64_C(0))) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("return value of type "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), cr.typ), BATT_TEXT(" cannot be ignored (use 'let _ = ...' to discard)") }, 3));
                    }
                } else {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("call statement expression must be a call"));
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Assert: {
            batt_m_batt_lang__ast_AssertStmt s = _batt_m_0.data.Assert;
            if (!self->cur_in_test_file) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("assert statement is only allowed in '.test.bt' files"));
                return;
            }
            {
                const batt_m_batt_lang__ast_Expr *_batt_m_10 = s.cond;
                if (_batt_m_10->tag == batt_m_batt_lang__ast_Expr_tag_Bool) {
                    batt_m_batt_lang__ast_BoolLit bl = _batt_m_10->data.Bool;
                    if (bl.value) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("assert true is redundant; use 'smoke' for tests without assertions"));
                        return;
                    }
                }
            }
            batt_m_batt_lang__checker_ExprRes cr = batt_m_batt_lang__checker_Checker_check_expr(arena, self, s.cond);
            if (self->has_err) {
                return;
            }
            if (!batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), cr.typ, batt_m_batt_lang__checker_fn_value_type(arena, self->bool_id))) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *s.cond), BATT_TEXT("assert condition must be bool"));
                return;
            }
            if (s.has_msg) {
                batt_m_batt_lang__checker_ExprRes mr = batt_m_batt_lang__checker_Checker_check_expr(arena, self, s.msg);
                if (self->has_err) {
                    return;
                }
                if (!batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), mr.typ, batt_m_batt_lang__checker_fn_value_type(arena, self->text_id))) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *s.msg), BATT_TEXT("assert message must be text"));
                    return;
                }
            }
            batt_m_batt_lang__checker_Checker_mark_func_has_assert(arena, self, self->cur_func_id);
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Return: {
            batt_m_batt_lang__ast_ReturnStmt s = _batt_m_0.data.Return;
            batt_m_batt_lang__checker_ResolvedSig cur_sig = _batt_mut_slice_ptr_m_batt_lang__checker_FuncInfo(self->funcs, self->cur_func_id, __FILE__, __LINE__)->sig;
            if (self->in_anon_fn) {
                cur_sig = self->anon_sig;
            }
            batt_m_batt_lang__checker_Checker_check_return_stmt(arena, self, s, cur_sig);
            if (self->an_on && !self->has_err) {
                {
                    batt_m_batt_lang__ast_OptExpr _batt_m_11 = s.value;
                    if (_batt_m_11.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                        const batt_m_batt_lang__ast_Expr *rv = _batt_m_11.data.Some;
                        if (cur_sig.has_return) {
                            batt_m_batt_lang__checker_Checker_an_return(arena, self, batt_m_batt_lang__checker_Checker_an_eval(arena, self, rv), cur_sig.return_type);
                        }
                    }
                }
                self->an_reach = false;
            }
            break;
        }
        }
    }
}

static void batt_m_batt_lang__checker_Checker_check_return_stmt(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_ReturnStmt s, batt_m_batt_lang__checker_ResolvedSig cur_sig) {
    if (!cur_sig.has_return) {
        {
            batt_m_batt_lang__ast_OptExpr _batt_m_0 = s.value;
            if (_batt_m_0.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot return a value from a void function"));
            }
        }
        return;
    }
    {
        batt_m_batt_lang__ast_OptExpr _batt_m_1 = s.value;
        switch (_batt_m_1.tag) {
        case batt_m_batt_lang__ast_OptExpr_tag_None: {
            batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("missing return value"));
            break;
        }
        case batt_m_batt_lang__ast_OptExpr_tag_Some: {
            const batt_m_batt_lang__ast_Expr *val_expr = _batt_m_1.data.Some;
            {
                const batt_m_batt_lang__ast_Expr *_batt_m_2 = val_expr;
                if (_batt_m_2->tag == batt_m_batt_lang__ast_Expr_tag_NoneLit) {
                    batt_m_util__diag_Pos npos = _batt_m_2->data.NoneLit;
                    if (!cur_sig.can_be_none) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, npos, BATT_TEXT("cannot return 'none' from a function that does not return '... or none'"));
                    }
                    return;
                }
            }
            batt_m_batt_lang__checker_ExprRes vr = batt_m_batt_lang__checker_Checker_check_expr_expected_opt(arena, self, val_expr, true, cur_sig.return_type, cur_sig.can_be_none);
            if (self->has_err) {
                return;
            }
            if (!batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), vr.typ, cur_sig.return_type)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("return type mismatch: got "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), vr.typ), BATT_TEXT(", want "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), cur_sig.return_type) }, 4));
                return;
            }
            if ((batt_m_batt_lang__checker_Checker_judges_arena(arena, self) && batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), cur_sig.return_type)) && (vr.depth > INT64_C(0))) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot return arena-local value without 'keep'"));
                return;
            }
            break;
        }
        }
    }
}

static void batt_m_batt_lang__checker_Checker_check_loop_once(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_Stmt stmt) {
    {
        batt_m_batt_lang__ast_Stmt _batt_m_0 = stmt;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__ast_Stmt_tag_While: {
            batt_m_batt_lang__ast_WhileStmt s = _batt_m_0.data.While;
            batt_m_batt_lang__checker_Type bool_t = batt_m_batt_lang__checker_fn_value_type(arena, self->bool_id);
            batt_m_batt_lang__checker_ExprRes cond = batt_m_batt_lang__checker_Checker_check_operand(arena, self, s.cond, true, bool_t);
            if (self->has_err) {
                return;
            }
            if (!batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), cond.typ), bool_t)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *s.cond), BATT_TEXT("while condition must be bool"));
                return;
            }
            self->loop_depth = batt_add_i64(self->loop_depth, INT64_C(1));
            batt_m_batt_lang__checker_Checker_check_block(arena, self, s.body);
            self->loop_depth = batt_sub_i64(self->loop_depth, INT64_C(1));
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_For: {
            batt_m_batt_lang__ast_ForStmt s = _batt_m_0.data.For;
            batt_m_batt_lang__checker_Type i64_t = batt_m_batt_lang__checker_fn_value_type(arena, self->i64_id);
            batt_m_batt_lang__checker_Type val_t_res = i64_t;
            int64_t val_depth = INT64_C(0);
            int64_t val_wdepth = INT64_C(0);
            if (s.is_range) {
                if (s.val_is_ptr) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot use pointer binding '*' in for range loop"));
                    return;
                }
                if (s.has_idx) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("for range loop takes only one loop variable"));
                    return;
                }
                batt_m_batt_lang__checker_ExprRes sr = batt_m_batt_lang__checker_Checker_check_operand(arena, self, s.iter_expr, true, i64_t);
                if (self->has_err) {
                    return;
                }
                if (!batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), sr.typ), i64_t)) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *s.iter_expr), BATT_TEXT("for range start must be i64"));
                    return;
                }
                batt_m_batt_lang__checker_ExprRes er = batt_m_batt_lang__checker_Checker_check_operand(arena, self, s.end_expr, true, i64_t);
                if (self->has_err) {
                    return;
                }
                if (!batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), er.typ), i64_t)) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *s.end_expr), BATT_TEXT("for range end must be i64"));
                    return;
                }
            } else {
                batt_m_batt_lang__checker_ExprRes ir = batt_m_batt_lang__checker_Checker_check_expr(arena, self, s.iter_expr);
                if (self->has_err) {
                    return;
                }
                if (ir.typ.is_slice) {
                    if (s.val_is_ptr) {
                        val_t_res = (batt_m_batt_lang__checker_Type){
                            .is_ptr = true,
                            .is_slice = false,
                            .is_mut = ir.typ.is_mut,
                            .type_id = ir.typ.type_id,
                        };
                        val_depth = ir.depth;
                        val_wdepth = ir.write_depth;
                    } else {
                        batt_m_batt_lang__checker_Type elem_t = batt_m_batt_lang__checker_fn_value_type(arena, ir.typ.type_id);
                        if (!ir.typ.is_mut) {
                            val_t_res = batt_m_batt_lang__checker_Checker_read_only_view(arena, self, s.pos, elem_t);
                            if (self->has_err) {
                                return;
                            }
                        } else {
                            val_t_res = elem_t;
                        }
                        if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), val_t_res)) {
                            val_depth = ir.depth;
                            val_wdepth = ir.write_depth;
                        }
                    }
                } else if (!ir.typ.is_ptr && batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), ir.typ), batt_m_batt_lang__checker_fn_value_type(arena, self->text_id))) {
                    if (s.val_is_ptr) {
                        val_t_res = (batt_m_batt_lang__checker_Type){ .is_ptr = true, .is_slice = false, .is_mut = false, .type_id = self->u8_id };
                        val_depth = ir.depth;
                        val_wdepth = ir.write_depth;
                    } else {
                        val_t_res = batt_m_batt_lang__checker_fn_value_type(arena, self->u8_id);
                        val_depth = INT64_C(0);
                        val_wdepth = INT64_C(0);
                    }
                } else {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *s.iter_expr), BATT_TEXT("for-in target must be a slice, text, or range"));
                    return;
                }
                if ((s.has_idx && !batt_text_eq(s.idx_var, BATT_TEXT("_"))) && batt_text_eq(s.idx_var, s.val_var)) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate loop variable '"), s.idx_var, BATT_TEXT("'") }, 3));
                    return;
                }
            }
            _batt_call_fn_batt_m_batt_lang__checker_Checker_push_scope(arena, self, __FILE__, __LINE__);
            if (s.has_idx && !batt_text_eq(s.idx_var, BATT_TEXT("_"))) {
                _batt_call_fn_batt_m_batt_lang__checker_Checker_declare_var(arena, self, s.pos, (batt_m_batt_lang__checker_VarInfo){
                    .name = s.idx_var,
                    .typ = i64_t,
                    .is_mut = false,
                    .is_param = false,
                    .ro_view = false,
                    .decl_depth = self->arena_depth,
                    .val_depth = INT64_C(0),
                    .write_depth = INT64_C(0),
                    .scope_level = self->scope_level,
                    .av = batt_m_batt_lang__checker_fn_no_av(arena),
                }, __FILE__, __LINE__);
            }
            if (!batt_text_eq(s.val_var, BATT_TEXT("_"))) {
                _batt_call_fn_batt_m_batt_lang__checker_Checker_declare_var(arena, self, s.pos, (batt_m_batt_lang__checker_VarInfo){
                    .name = s.val_var,
                    .typ = val_t_res,
                    .is_mut = false,
                    .is_param = false,
                    .ro_view = false,
                    .decl_depth = self->arena_depth,
                    .val_depth = val_depth,
                    .write_depth = val_wdepth,
                    .scope_level = self->scope_level,
                    .av = batt_m_batt_lang__checker_fn_no_av(arena),
                }, __FILE__, __LINE__);
            } else if (s.val_is_ptr) {
                _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot use pointer binding '*' with wildcard '_'"));
                return;
            }
            if ((self->an_on && !s.is_range) && !batt_text_eq(s.val_var, BATT_TEXT("_"))) {
                batt_slice_i64 iter_ref = batt_m_batt_lang__checker_fn_av_ref(arena, batt_m_batt_lang__checker_Checker_an_eval(arena, self, s.iter_expr));
                if (s.val_is_ptr) {
                    batt_m_batt_lang__checker_Checker_an_bind(arena, self, s.val_var, _batt_as_ro_slice_m_batt_lang__checker_AEntry(_batt_new_slice_copy_m_batt_lang__checker_AEntry(arena, (const batt_m_batt_lang__checker_AEntry[]){
                        (batt_m_batt_lang__checker_AEntry){
                            .path = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)),
                            .prov = iter_ref,
                        },
                    }, 1)));
                } else {
                    batt_m_batt_lang__checker_Checker_an_bind(arena, self, s.val_var, batt_m_batt_lang__checker_Checker_an_read(arena, self, iter_ref));
                }
            }
            self->loop_depth = batt_add_i64(self->loop_depth, INT64_C(1));
            batt_m_batt_lang__checker_Checker_check_block(arena, self, s.body);
            self->loop_depth = batt_sub_i64(self->loop_depth, INT64_C(1));
            _batt_call_fn_batt_m_batt_lang__checker_Checker_pop_scope(arena, self, __FILE__, __LINE__);
            break;
        }
        default: {
            break;
        }
        }
    }
}

static batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_Checker_check_assign_stmt(batt_arena *arena, batt_m_batt_lang__checker_Checker *self, batt_m_batt_lang__ast_AssignStmt s) {
    {
        batt_m_batt_lang__ast_AssignTarget _batt_m_0 = s.target;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__ast_AssignTarget_tag_PtrField: {
            batt_m_batt_lang__ast_PtrFieldTarget pf = _batt_m_0.data.PtrField;
            batt_m_batt_lang__checker_Type pt = self->cur_method_self;
            int64_t p_wdepth = INT64_C(0);
            if (batt_text_eq(pf.ptr_name, BATT_TEXT("self"))) {
                if (!self->has_method_self) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("'self' can only be used inside a method"));
                    return batt_m_batt_lang__checker_fn_void_type(arena);
                }
            } else {
                if (batt_text_eq(pf.ptr_name, BATT_TEXT("_"))) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot assign to '_'"));
                    return batt_m_batt_lang__checker_fn_void_type(arena);
                }
                batt_opt_i64 _batt_m_1 = batt_m_batt_lang__checker_Checker_lookup_var(arena, self, pf.ptr_name);
                if (!_batt_m_1.ok) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined variable '"), pf.ptr_name, BATT_TEXT("'") }, 3));
                    return batt_m_batt_lang__checker_fn_void_type(arena);
                }
                int64_t vi = _batt_m_1.value;
                pt = _batt_mut_slice_ptr_m_batt_lang__checker_VarInfo(self->vars, vi, __FILE__, __LINE__)->typ;
                p_wdepth = _batt_mut_slice_ptr_m_batt_lang__checker_VarInfo(self->vars, vi, __FILE__, __LINE__)->write_depth;
            }
            if (!pt.is_ptr || !pt.is_mut) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot assign field through non-mutable pointer type "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), pt) }, 2));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), pt.type_id, __FILE__, __LINE__);
            batt_m_batt_lang__checker_NamedType nt = _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__);
            if (nt.kind != batt_m_batt_lang__checker_TypeKind_Struct) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("pointer target is not a struct"));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            if ((nt.is_opaque || nt.is_sealed) && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, nt)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot assign field '"), pf.field_name, BATT_TEXT("' of opaque or sealed struct '"), nt.name, BATT_TEXT("' outside module '"), nt.module_name, BATT_TEXT("'") }, 7));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            batt_opt_i64 _batt_m_2 = batt_m_batt_lang__checker_fn_find_field(arena, nt, pf.field_name);
            if (!_batt_m_2.ok) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("struct '"), nt.name, BATT_TEXT("' has no field '"), pf.field_name, BATT_TEXT("'") }, 5));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            int64_t fidx = _batt_m_2.value;
            batt_m_batt_lang__checker_Type ft = _batt_slice_ptr_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__)->typ;
            {
                batt_m_batt_lang__ast_OptExpr _batt_m_3 = pf.index;
                switch (_batt_m_3.tag) {
                case batt_m_batt_lang__ast_OptExpr_tag_Some: {
                    const batt_m_batt_lang__ast_Expr *idx_expr = _batt_m_3.data.Some;
                    if (!ft.is_slice || !ft.is_mut) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot assign element of non-mutable slice field"));
                        return batt_m_batt_lang__checker_fn_void_type(arena);
                    }
                    batt_m_batt_lang__checker_Type i64_t = batt_m_batt_lang__checker_fn_value_type(arena, self->i64_id);
                    batt_m_batt_lang__checker_ExprRes idx_r = batt_m_batt_lang__checker_Checker_check_operand(arena, self, idx_expr, true, i64_t);
                    if (self->has_err) {
                        return batt_m_batt_lang__checker_fn_void_type(arena);
                    }
                    if (!batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), idx_r.typ), i64_t)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *idx_expr), BATT_TEXT("slice index must be i64"));
                        return batt_m_batt_lang__checker_fn_void_type(arena);
                    }
                    batt_m_batt_lang__checker_Type elem_t = batt_m_batt_lang__checker_fn_value_type(arena, ft.type_id);
                    batt_m_batt_lang__checker_ExprRes val_r = batt_m_batt_lang__checker_Checker_check_expr_expected(arena, self, s.value, true, elem_t);
                    if (self->has_err) {
                        return batt_m_batt_lang__checker_fn_void_type(arena);
                    }
                    if (!batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), val_r.typ, elem_t)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("slice element assignment type mismatch"));
                        return batt_m_batt_lang__checker_fn_void_type(arena);
                    }
                    if ((batt_m_batt_lang__checker_Checker_judges_arena(arena, self) && batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), elem_t)) && (val_r.depth > p_wdepth)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot store arena-local value into outer pointer field without 'keep'"));
                        return batt_m_batt_lang__checker_fn_void_type(arena);
                    }
                    return elem_t;
                }
                case batt_m_batt_lang__ast_OptExpr_tag_None: {
                    batt_m_batt_lang__checker_ExprRes val_r = batt_m_batt_lang__checker_Checker_check_expr_expected(arena, self, s.value, true, ft);
                    if (self->has_err) {
                        return batt_m_batt_lang__checker_fn_void_type(arena);
                    }
                    if (!batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), val_r.typ, ft)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("field assignment type mismatch for '"), pf.field_name, BATT_TEXT("': got "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), val_r.typ), BATT_TEXT(", want "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), ft) }, 6));
                        return batt_m_batt_lang__checker_fn_void_type(arena);
                    }
                    if ((batt_m_batt_lang__checker_Checker_judges_arena(arena, self) && batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), ft)) && (val_r.depth > p_wdepth)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot store arena-local value into outer pointer field without 'keep'"));
                        return batt_m_batt_lang__checker_fn_void_type(arena);
                    }
                    return ft;
                }
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_AssignTarget_tag_Index: {
            batt_m_batt_lang__ast_IndexTarget ix = _batt_m_0.data.Index;
            if (batt_text_eq(ix.name, BATT_TEXT("_"))) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot assign to '_'"));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            batt_opt_i64 _batt_m_4 = batt_m_batt_lang__checker_Checker_lookup_var(arena, self, ix.name);
            if (!_batt_m_4.ok) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined variable '"), ix.name, BATT_TEXT("'") }, 3));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            int64_t vi = _batt_m_4.value;
            batt_m_batt_lang__checker_VarInfo v = _batt_mut_slice_get_m_batt_lang__checker_VarInfo(self->vars, vi, __FILE__, __LINE__);
            if (!v.typ.is_slice || !v.typ.is_mut) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot assign element of non-mutable slice"));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            batt_m_batt_lang__checker_Type i64_t = batt_m_batt_lang__checker_fn_value_type(arena, self->i64_id);
            batt_m_batt_lang__checker_ExprRes idx_r = batt_m_batt_lang__checker_Checker_check_operand(arena, self, ix.index, true, i64_t);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            if (!batt_m_batt_lang__checker_fn_type_equal(arena, batt_m_batt_lang__checker_fn_type_underlying(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), idx_r.typ), i64_t)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, batt_m_batt_lang__ast_expr_pos(arena, *ix.index), BATT_TEXT("slice index must be i64"));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            batt_m_batt_lang__checker_Type elem_t = batt_m_batt_lang__checker_fn_value_type(arena, v.typ.type_id);
            batt_m_batt_lang__checker_ExprRes val_r = batt_m_batt_lang__checker_Checker_check_expr_expected(arena, self, s.value, true, elem_t);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            if (!batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), val_r.typ, elem_t)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("slice element assignment type mismatch"));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            if ((batt_m_batt_lang__checker_Checker_judges_arena(arena, self) && batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), elem_t)) && (val_r.depth > v.write_depth)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot store arena-local value into outer slice without 'keep'"));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            return elem_t;
        }
        case batt_m_batt_lang__ast_AssignTarget_tag_Deref: {
            const batt_m_batt_lang__ast_Expr *de = _batt_m_0.data.Deref;
            batt_m_batt_lang__checker_ExprRes pt_r = batt_m_batt_lang__checker_Checker_check_expr(arena, self, de);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            if (!pt_r.typ.is_ptr || !pt_r.typ.is_mut) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot assign through non-mutable pointer"));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            int64_t du = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), pt_r.typ.type_id, __FILE__, __LINE__);
            if (_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, du, __FILE__, __LINE__)->is_opaque && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, du, __FILE__, __LINE__))) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot dereference pointer to opaque type '"), _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, du, __FILE__, __LINE__)->name, BATT_TEXT("' outside module '"), _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, du, __FILE__, __LINE__)->module_name, BATT_TEXT("'") }, 5));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            batt_m_batt_lang__checker_Type target_t = batt_m_batt_lang__checker_fn_value_type(arena, pt_r.typ.type_id);
            batt_m_batt_lang__checker_ExprRes val_r = batt_m_batt_lang__checker_Checker_check_expr_expected(arena, self, s.value, true, target_t);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            if (!batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), val_r.typ, target_t)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("assignment type mismatch"));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            if ((batt_m_batt_lang__checker_Checker_judges_arena(arena, self) && batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), target_t)) && (val_r.depth > pt_r.write_depth)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot store arena-local value into outer pointer without 'keep'"));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            return target_t;
        }
        case batt_m_batt_lang__ast_AssignTarget_tag_Var: {
            batt_slice_text parts = _batt_m_0.data.Var;
            batt_text root = _batt_slice_get_text(parts, INT64_C(0), __FILE__, __LINE__);
            if (batt_text_eq(root, BATT_TEXT("_"))) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot assign to '_'"));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            batt_opt_i64 _batt_m_5 = batt_m_batt_lang__checker_Checker_lookup_var(arena, self, root);
            if (!_batt_m_5.ok) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined variable '"), root, BATT_TEXT("'") }, 3));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            int64_t vi = _batt_m_5.value;
            batt_m_batt_lang__checker_VarInfo v = _batt_mut_slice_get_m_batt_lang__checker_VarInfo(self->vars, vi, __FILE__, __LINE__);
            if (!v.is_mut) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot assign to immutable variable '"), root, BATT_TEXT("'") }, 3));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            batt_m_batt_lang__checker_Type cur_t = v.typ;
            {
                int64_t _batt_e_6 = (int64_t)parts->len;
                for (int64_t pi = INT64_C(1); pi < _batt_e_6; pi++) {
                    batt_text fname = _batt_slice_get_text(parts, pi, __FILE__, __LINE__);
                    int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), cur_t.type_id, __FILE__, __LINE__);
                    if ((cur_t.is_ptr || cur_t.is_slice) || (_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->kind != batt_m_batt_lang__checker_TypeKind_Struct)) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("target has no field"));
                        return batt_m_batt_lang__checker_fn_void_type(arena);
                    }
                    if ((_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->is_opaque || _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->is_sealed) && !batt_m_batt_lang__checker_Checker_is_internal_type(arena, self, _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__))) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot assign field '"), fname, BATT_TEXT("' of opaque or sealed struct '"), _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->name, BATT_TEXT("' outside module '"), _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->module_name, BATT_TEXT("'") }, 7));
                        return batt_m_batt_lang__checker_fn_void_type(arena);
                    }
                    batt_opt_i64 _batt_m_7 = batt_m_batt_lang__checker_fn_find_field(arena, _batt_mut_slice_get_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__), fname);
                    if (!_batt_m_7.ok) {
                        batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("struct has no such field"));
                        return batt_m_batt_lang__checker_fn_void_type(arena);
                    }
                    int64_t fidx = _batt_m_7.value;
                    cur_t = _batt_slice_ptr_m_batt_lang__checker_FieldInfo(_batt_mut_slice_ptr_m_batt_lang__checker_NamedType(self->types, u, __FILE__, __LINE__)->fields, fidx, __FILE__, __LINE__)->typ;
                }
            }
            batt_m_batt_lang__checker_ExprRes val_r = batt_m_batt_lang__checker_Checker_check_expr_expected(arena, self, s.value, true, cur_t);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            if (!batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), val_r.typ, cur_t)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("assignment type mismatch for '"), root, BATT_TEXT("': got "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), val_r.typ), BATT_TEXT(", want "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), cur_t) }, 6));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            if (batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), cur_t)) {
                if (batt_m_batt_lang__checker_Checker_judges_arena(arena, self) && (val_r.depth > v.decl_depth)) {
                    batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cannot assign arena-local value to outer variable '"), root, BATT_TEXT("' without 'keep'") }, 3));
                    return batt_m_batt_lang__checker_fn_void_type(arena);
                }
                if ((val_r.depth > v.val_depth) || (val_r.write_depth < v.write_depth)) {
                    int64_t nvd = v.val_depth;
                    if (val_r.depth > nvd) {
                        nvd = val_r.depth;
                    }
                    int64_t nwd = v.write_depth;
                    if (val_r.write_depth < nwd) {
                        nwd = val_r.write_depth;
                    }
                    _batt_mut_slice_set_m_batt_lang__checker_VarInfo(self->vars, vi, (batt_m_batt_lang__checker_VarInfo){
                        .name = v.name,
                        .typ = v.typ,
                        .is_mut = v.is_mut,
                        .is_param = v.is_param,
                        .ro_view = v.ro_view,
                        .decl_depth = v.decl_depth,
                        .val_depth = nvd,
                        .write_depth = nwd,
                        .scope_level = v.scope_level,
                        .av = v.av,
                    }, __FILE__, __LINE__);
                }
            }
            return cur_t;
        }
        case batt_m_batt_lang__ast_AssignTarget_tag_Chain: {
            const batt_m_batt_lang__ast_Expr *lhs = _batt_m_0.data.Chain;
            batt_m_batt_lang__checker_ExprRes lr = batt_m_batt_lang__checker_Checker_check_lvalue_expr(arena, self, lhs);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            batt_m_batt_lang__checker_ExprRes val_r = batt_m_batt_lang__checker_Checker_check_expr_expected(arena, self, s.value, true, lr.typ);
            if (self->has_err) {
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            if (!batt_m_batt_lang__checker_fn_type_compatible(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), val_r.typ, lr.typ)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("assignment type mismatch: got "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), val_r.typ), BATT_TEXT(", want "), batt_m_batt_lang__checker_fn_type_str(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), lr.typ) }, 4));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            if ((batt_m_batt_lang__checker_Checker_judges_arena(arena, self) && batt_m_batt_lang__checker_fn_type_contains_arena_ref(arena, _batt_as_ro_slice_m_batt_lang__checker_NamedType(_batt_mut_slice_sub_m_batt_lang__checker_NamedType(arena, self->types, INT64_C(0), true, self->type_cnt, __FILE__, __LINE__)), lr.typ)) && (val_r.depth > lr.depth)) {
                batt_m_batt_lang__checker_Checker_fail(arena, self, s.pos, BATT_TEXT("cannot store arena-local value into outer target without 'keep'"));
                return batt_m_batt_lang__checker_fn_void_type(arena);
            }
            return lr.typ;
        }
        }
    }
}

static batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_fn_void_type(batt_arena *) {
    return (batt_m_batt_lang__checker_Type){
        .is_ptr = false,
        .is_slice = false,
        .is_mut = false,
        .type_id = batt_neg_i64(INT64_C(1)),
    };
}

static batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_fn_value_type(batt_arena *, int64_t tid) {
    return (batt_m_batt_lang__checker_Type){ .is_ptr = false, .is_slice = false, .is_mut = false, .type_id = tid };
}

static int64_t batt_m_batt_lang__checker_fn_underlying_id(batt_arena *, batt_slice_m_batt_lang__checker_NamedType types, int64_t tid) {
    int64_t cur = tid;
    while (((cur >= INT64_C(0)) && (_batt_slice_ptr_m_batt_lang__checker_NamedType(types, cur, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_Refined)) && (_batt_slice_ptr_m_batt_lang__checker_NamedType(types, cur, __FILE__, __LINE__)->base_id >= INT64_C(0))) {
        cur = _batt_slice_ptr_m_batt_lang__checker_NamedType(types, cur, __FILE__, __LINE__)->base_id;
    }
    {
        int64_t _batt_result = cur;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((_batt_result >= batt_neg_i64(INT64_C(1))) && (_batt_result < (int64_t)types->len)), "ensures failed: underlying_id");
#endif
        return _batt_result;
    }
}

static batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_fn_type_underlying(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t) {
    if (t.type_id < INT64_C(0)) {
        return t;
    }
    return (batt_m_batt_lang__checker_Type){
        .is_ptr = t.is_ptr,
        .is_slice = t.is_slice,
        .is_mut = t.is_mut,
        .type_id = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, types, t.type_id, __FILE__, __LINE__),
    };
}

static bool batt_m_batt_lang__checker_fn_type_equal(batt_arena *, batt_m_batt_lang__checker_Type a, batt_m_batt_lang__checker_Type b) {
    return ((((a.is_ptr == b.is_ptr) && (a.is_slice == b.is_slice)) && (a.is_mut == b.is_mut)) && (a.type_id == b.type_id));
}

static bool batt_m_batt_lang__checker_fn_type_compatible(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type actual, batt_m_batt_lang__checker_Type target) {
    if ((actual.is_ptr != target.is_ptr) || (actual.is_slice != target.is_slice)) {
        return false;
    }
    if (((actual.is_ptr || actual.is_slice) && !actual.is_mut) && target.is_mut) {
        return false;
    }
    if ((actual.type_id < INT64_C(0)) || (target.type_id < INT64_C(0))) {
        return (actual.type_id == target.type_id);
    }
    int64_t ua = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, types, actual.type_id, __FILE__, __LINE__);
    int64_t ut = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, types, target.type_id, __FILE__, __LINE__);
    if (ua == ut) {
        return true;
    }
    if (((!actual.is_ptr && !actual.is_slice) && (_batt_slice_ptr_m_batt_lang__checker_NamedType(types, ua, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_FnShape)) && (_batt_slice_ptr_m_batt_lang__checker_NamedType(types, ut, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_FnShape)) {
        return batt_m_batt_lang__checker_fn_sig_equal(arena, _batt_slice_ptr_m_batt_lang__checker_NamedType(types, ua, __FILE__, __LINE__)->fn_sig, _batt_slice_ptr_m_batt_lang__checker_NamedType(types, ut, __FILE__, __LINE__)->fn_sig);
    }
    return false;
}

static bool batt_m_batt_lang__checker_fn_type_is_effect(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t) {
    if (t.type_id < INT64_C(0)) {
        return false;
    }
    int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, types, t.type_id, __FILE__, __LINE__);
    return (_batt_slice_ptr_m_batt_lang__checker_NamedType(types, u, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_Effect);
}

static bool batt_m_batt_lang__checker_fn_type_is_int(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t) {
    if ((t.is_ptr || t.is_slice) || (t.type_id < INT64_C(0))) {
        return false;
    }
    int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, types, t.type_id, __FILE__, __LINE__);
    batt_m_batt_lang__checker_TypeKind k = _batt_slice_ptr_m_batt_lang__checker_NamedType(types, u, __FILE__, __LINE__)->kind;
    return ((k == batt_m_batt_lang__checker_TypeKind_U8) || (k == batt_m_batt_lang__checker_TypeKind_I64));
}

static batt_text batt_m_batt_lang__checker_fn_type_str(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t) {
    if (t.type_id < INT64_C(0)) {
        return BATT_TEXT("<void>");
    }
    batt_text name = _batt_slice_ptr_m_batt_lang__checker_NamedType(types, t.type_id, __FILE__, __LINE__)->name;
    if (_batt_slice_ptr_m_batt_lang__checker_NamedType(types, t.type_id, __FILE__, __LINE__)->assume == batt_m_batt_lang__checker_TypeAssume_UnmutRef) {
        return name;
    }
    if (_batt_slice_ptr_m_batt_lang__checker_NamedType(types, t.type_id, __FILE__, __LINE__)->assume == batt_m_batt_lang__checker_TypeAssume_MutRef) {
        if (t.is_mut) {
            return name;
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("read-only "), name }, 2);
    }
    if (_batt_slice_ptr_m_batt_lang__checker_NamedType(types, t.type_id, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_Effect) {
        return name;
    }
    if (t.is_slice) {
        if (t.is_mut) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mut "), name, BATT_TEXT("[]") }, 3);
        }
        return batt_text_join(arena, (const batt_text[]){ name, BATT_TEXT("[]") }, 2);
    }
    if (t.is_ptr) {
        if (t.is_mut) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mut "), name, BATT_TEXT("*") }, 3);
        }
        return batt_text_join(arena, (const batt_text[]){ name, BATT_TEXT("*") }, 2);
    }
    return name;
}

static batt_opt_bool batt_m_batt_lang__checker_fn_assumed_mut_ref(batt_arena *, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t) {
    if (t.type_id < INT64_C(0)) {
        return (batt_opt_bool){ .ok = false };
    }
    batt_m_batt_lang__checker_TypeAssume a = _batt_slice_ptr_m_batt_lang__checker_NamedType(types, t.type_id, __FILE__, __LINE__)->assume;
    if (a == batt_m_batt_lang__checker_TypeAssume_UnmutRef) {
        return (batt_opt_bool){ .ok = true, .value = false };
    }
    if (t.is_ptr || t.is_slice) {
        return (batt_opt_bool){ .ok = false };
    }
    if (a == batt_m_batt_lang__checker_TypeAssume_Unmut) {
        return (batt_opt_bool){ .ok = true, .value = false };
    }
    if (a == batt_m_batt_lang__checker_TypeAssume_Mut) {
        return (batt_opt_bool){ .ok = true, .value = true };
    }
    return (batt_opt_bool){ .ok = false };
}

static int64_t batt_m_batt_lang__checker_fn_short_walk_max(batt_arena *) {
    return INT64_C(16);
}

static batt_m_batt_lang__checker_ShortVisit batt_m_batt_lang__checker_fn_short_walk_visit(batt_arena *, batt_mut_slice_i64 seen, int64_t u) {
    {
        batt_mut_slice_i64 _batt_it_0 = seen;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t s = _batt_it_0->ptr[_batt_i_0];
            if (s == u) {
                return ((batt_m_batt_lang__checker_ShortVisit){ .tag = batt_m_batt_lang__checker_ShortVisit_tag_Seen });
            }
        }
    }
    if ((int64_t)seen->len == (int64_t)seen->cap) {
        return ((batt_m_batt_lang__checker_ShortVisit){ .tag = batt_m_batt_lang__checker_ShortVisit_tag_Full });
    }
    _batt_mut_slice_push_i64(seen, u, __FILE__, __LINE__);
    return ((batt_m_batt_lang__checker_ShortVisit){ .tag = batt_m_batt_lang__checker_ShortVisit_tag_Added });
}

static batt_m_batt_lang__checker_ShortWalk batt_m_batt_lang__checker_fn_contains_mut_ref_short(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t, batt_mut_slice_i64 seen) {
    {
        batt_opt_bool _batt_m_0 = batt_m_batt_lang__checker_fn_assumed_mut_ref(arena, types, t);
        if (_batt_m_0.ok) {
            bool known = _batt_m_0.value;
            if (known) {
                return ((batt_m_batt_lang__checker_ShortWalk){ .tag = batt_m_batt_lang__checker_ShortWalk_tag_Yes });
            }
            return ((batt_m_batt_lang__checker_ShortWalk){ .tag = batt_m_batt_lang__checker_ShortWalk_tag_No });
        }
    }
    if (t.is_ptr || t.is_slice) {
        if (t.is_mut) {
            return ((batt_m_batt_lang__checker_ShortWalk){ .tag = batt_m_batt_lang__checker_ShortWalk_tag_Yes });
        }
        return ((batt_m_batt_lang__checker_ShortWalk){ .tag = batt_m_batt_lang__checker_ShortWalk_tag_No });
    }
    if (t.type_id < INT64_C(0)) {
        return ((batt_m_batt_lang__checker_ShortWalk){ .tag = batt_m_batt_lang__checker_ShortWalk_tag_No });
    }
    int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, types, t.type_id, __FILE__, __LINE__);
    {
        batt_m_batt_lang__checker_ShortVisit _batt_m_1 = batt_m_batt_lang__checker_fn_short_walk_visit(arena, seen, u);
        switch (_batt_m_1.tag) {
        case batt_m_batt_lang__checker_ShortVisit_tag_Seen: {
            return ((batt_m_batt_lang__checker_ShortWalk){ .tag = batt_m_batt_lang__checker_ShortWalk_tag_No });
        }
        case batt_m_batt_lang__checker_ShortVisit_tag_Full: {
            return ((batt_m_batt_lang__checker_ShortWalk){ .tag = batt_m_batt_lang__checker_ShortWalk_tag_Full });
        }
        case batt_m_batt_lang__checker_ShortVisit_tag_Added: {
            break;
        }
        }
    }
    const batt_m_batt_lang__checker_NamedType *nt = _batt_slice_ptr_m_batt_lang__checker_NamedType(types, u, __FILE__, __LINE__);
    if (nt->kind == batt_m_batt_lang__checker_TypeKind_Struct) {
        {
            batt_slice_m_batt_lang__checker_FieldInfo _batt_it_2 = nt->fields;
            for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                batt_m_batt_lang__checker_FieldInfo f = _batt_it_2->ptr[_batt_i_2];
                batt_m_batt_lang__checker_ShortWalk r = batt_m_batt_lang__checker_fn_contains_mut_ref_short(arena, types, f.typ, seen);
                {
                    batt_m_batt_lang__checker_ShortWalk _batt_m_3 = r;
                    if (_batt_m_3.tag == batt_m_batt_lang__checker_ShortWalk_tag_No) {
                        continue;
                    }
                }
                return r;
            }
        }
    } else if (nt->kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
        {
            batt_slice_m_batt_lang__checker_VariantInfo _batt_it_4 = nt->variants;
            for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                batt_m_batt_lang__checker_VariantInfo v = _batt_it_4->ptr[_batt_i_4];
                if (v.has_payload) {
                    batt_m_batt_lang__checker_ShortWalk r = batt_m_batt_lang__checker_fn_contains_mut_ref_short(arena, types, v.payload, seen);
                    {
                        batt_m_batt_lang__checker_ShortWalk _batt_m_5 = r;
                        if (_batt_m_5.tag == batt_m_batt_lang__checker_ShortWalk_tag_No) {
                            continue;
                        }
                    }
                    return r;
                }
            }
        }
    }
    return ((batt_m_batt_lang__checker_ShortWalk){ .tag = batt_m_batt_lang__checker_ShortWalk_tag_No });
}

static bool batt_m_batt_lang__checker_fn_contains_mut_ref_dfs(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t, batt_mut_slice_bool seen) {
    {
        batt_opt_bool _batt_m_0 = batt_m_batt_lang__checker_fn_assumed_mut_ref(arena, types, t);
        if (_batt_m_0.ok) {
            bool known = _batt_m_0.value;
            return known;
        }
    }
    if (t.is_ptr || t.is_slice) {
        return t.is_mut;
    }
    if (t.type_id < INT64_C(0)) {
        return false;
    }
    int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, types, t.type_id, __FILE__, __LINE__);
    if (_batt_mut_slice_get_bool(seen, u, __FILE__, __LINE__)) {
        return false;
    }
    _batt_mut_slice_set_bool(seen, u, true, __FILE__, __LINE__);
    batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(types, u, __FILE__, __LINE__);
    if (nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) {
        {
            batt_slice_m_batt_lang__checker_FieldInfo _batt_it_1 = nt.fields;
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                batt_m_batt_lang__checker_FieldInfo f = _batt_it_1->ptr[_batt_i_1];
                if (_batt_call_fn_batt_m_batt_lang__checker_fn_contains_mut_ref_dfs(arena, types, f.typ, seen, __FILE__, __LINE__)) {
                    return true;
                }
            }
        }
    } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
        {
            batt_slice_m_batt_lang__checker_VariantInfo _batt_it_2 = nt.variants;
            for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                batt_m_batt_lang__checker_VariantInfo v = _batt_it_2->ptr[_batt_i_2];
                if (v.has_payload && _batt_call_fn_batt_m_batt_lang__checker_fn_contains_mut_ref_dfs(arena, types, v.payload, seen, __FILE__, __LINE__)) {
                    return true;
                }
            }
        }
    }
    return false;
}

static bool batt_m_batt_lang__checker_fn_type_contains_mut_ref(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t) {
    {
        batt_opt_bool _batt_m_0 = batt_m_batt_lang__checker_fn_assumed_mut_ref(arena, types, t);
        if (_batt_m_0.ok) {
            bool known = _batt_m_0.value;
            return known;
        }
    }
    if (t.is_ptr || t.is_slice) {
        return t.is_mut;
    }
    if (t.type_id < INT64_C(0)) {
        return false;
    }
    {
        batt_arena_mark _batt_am_0 = batt_arena_enter(arena);
        batt_mut_slice_i64 short_ = _batt_new_slice_cap_i64(arena, batt_m_batt_lang__checker_fn_short_walk_max(arena), __FILE__, __LINE__);
        {
            batt_m_batt_lang__checker_ShortWalk _batt_m_1 = batt_m_batt_lang__checker_fn_contains_mut_ref_short(arena, types, t, short_);
            switch (_batt_m_1.tag) {
            case batt_m_batt_lang__checker_ShortWalk_tag_No: {
                {
                    bool _batt_result = false;
                    batt_arena_leave(arena, _batt_am_0);
                    return _batt_result;
                }
            }
            case batt_m_batt_lang__checker_ShortWalk_tag_Yes: {
                {
                    bool _batt_result = true;
                    batt_arena_leave(arena, _batt_am_0);
                    return _batt_result;
                }
            }
            case batt_m_batt_lang__checker_ShortWalk_tag_Full: {
                break;
            }
            }
        }
        batt_mut_slice_bool seen = _batt_new_slice_fill_bool(arena, false, (int64_t)types->len, __FILE__, __LINE__);
        {
            bool _batt_result = _batt_call_fn_batt_m_batt_lang__checker_fn_contains_mut_ref_dfs(arena, types, t, seen, __FILE__, __LINE__);
            batt_arena_leave(arena, _batt_am_0);
            return _batt_result;
        }
    }
}

static batt_m_batt_lang__checker_ShortWalk batt_m_batt_lang__checker_fn_contains_arena_ref_short(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t, batt_mut_slice_i64 seen) {
    if (t.is_ptr || t.is_slice) {
        return ((batt_m_batt_lang__checker_ShortWalk){ .tag = batt_m_batt_lang__checker_ShortWalk_tag_Yes });
    }
    if (t.type_id < INT64_C(0)) {
        return ((batt_m_batt_lang__checker_ShortWalk){ .tag = batt_m_batt_lang__checker_ShortWalk_tag_No });
    }
    int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, types, t.type_id, __FILE__, __LINE__);
    if (_batt_slice_ptr_m_batt_lang__checker_NamedType(types, u, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_Text) {
        return ((batt_m_batt_lang__checker_ShortWalk){ .tag = batt_m_batt_lang__checker_ShortWalk_tag_Yes });
    }
    {
        batt_m_batt_lang__checker_ShortVisit _batt_m_0 = batt_m_batt_lang__checker_fn_short_walk_visit(arena, seen, u);
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_ShortVisit_tag_Seen: {
            return ((batt_m_batt_lang__checker_ShortWalk){ .tag = batt_m_batt_lang__checker_ShortWalk_tag_No });
        }
        case batt_m_batt_lang__checker_ShortVisit_tag_Full: {
            return ((batt_m_batt_lang__checker_ShortWalk){ .tag = batt_m_batt_lang__checker_ShortWalk_tag_Full });
        }
        case batt_m_batt_lang__checker_ShortVisit_tag_Added: {
            break;
        }
        }
    }
    const batt_m_batt_lang__checker_NamedType *nt = _batt_slice_ptr_m_batt_lang__checker_NamedType(types, u, __FILE__, __LINE__);
    if (nt->kind == batt_m_batt_lang__checker_TypeKind_Struct) {
        {
            batt_slice_m_batt_lang__checker_FieldInfo _batt_it_1 = nt->fields;
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                batt_m_batt_lang__checker_FieldInfo f = _batt_it_1->ptr[_batt_i_1];
                batt_m_batt_lang__checker_ShortWalk r = batt_m_batt_lang__checker_fn_contains_arena_ref_short(arena, types, f.typ, seen);
                {
                    batt_m_batt_lang__checker_ShortWalk _batt_m_2 = r;
                    if (_batt_m_2.tag == batt_m_batt_lang__checker_ShortWalk_tag_No) {
                        continue;
                    }
                }
                return r;
            }
        }
    } else if (nt->kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
        {
            batt_slice_m_batt_lang__checker_VariantInfo _batt_it_3 = nt->variants;
            for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                batt_m_batt_lang__checker_VariantInfo v = _batt_it_3->ptr[_batt_i_3];
                if (v.has_payload) {
                    batt_m_batt_lang__checker_ShortWalk r = batt_m_batt_lang__checker_fn_contains_arena_ref_short(arena, types, v.payload, seen);
                    {
                        batt_m_batt_lang__checker_ShortWalk _batt_m_4 = r;
                        if (_batt_m_4.tag == batt_m_batt_lang__checker_ShortWalk_tag_No) {
                            continue;
                        }
                    }
                    return r;
                }
            }
        }
    }
    return ((batt_m_batt_lang__checker_ShortWalk){ .tag = batt_m_batt_lang__checker_ShortWalk_tag_No });
}

static bool batt_m_batt_lang__checker_fn_contains_arena_ref_dfs(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t, batt_mut_slice_bool seen) {
    if (t.is_ptr || t.is_slice) {
        return true;
    }
    if (t.type_id < INT64_C(0)) {
        return false;
    }
    int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, types, t.type_id, __FILE__, __LINE__);
    if (_batt_slice_ptr_m_batt_lang__checker_NamedType(types, u, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_Text) {
        return true;
    }
    if (_batt_mut_slice_get_bool(seen, u, __FILE__, __LINE__)) {
        return false;
    }
    _batt_mut_slice_set_bool(seen, u, true, __FILE__, __LINE__);
    batt_m_batt_lang__checker_NamedType nt = _batt_slice_get_m_batt_lang__checker_NamedType(types, u, __FILE__, __LINE__);
    if (nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) {
        {
            batt_slice_m_batt_lang__checker_FieldInfo _batt_it_0 = nt.fields;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_batt_lang__checker_FieldInfo f = _batt_it_0->ptr[_batt_i_0];
                if (_batt_call_fn_batt_m_batt_lang__checker_fn_contains_arena_ref_dfs(arena, types, f.typ, seen, __FILE__, __LINE__)) {
                    return true;
                }
            }
        }
    } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
        {
            batt_slice_m_batt_lang__checker_VariantInfo _batt_it_1 = nt.variants;
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                batt_m_batt_lang__checker_VariantInfo v = _batt_it_1->ptr[_batt_i_1];
                if (v.has_payload && _batt_call_fn_batt_m_batt_lang__checker_fn_contains_arena_ref_dfs(arena, types, v.payload, seen, __FILE__, __LINE__)) {
                    return true;
                }
            }
        }
    }
    return false;
}

static bool batt_m_batt_lang__checker_fn_type_contains_arena_ref(batt_arena *arena, batt_slice_m_batt_lang__checker_NamedType types, batt_m_batt_lang__checker_Type t) {
    if (t.is_ptr || t.is_slice) {
        return true;
    }
    if (t.type_id < INT64_C(0)) {
        return false;
    }
    int64_t u = _batt_call_fn_batt_m_batt_lang__checker_fn_underlying_id(arena, types, t.type_id, __FILE__, __LINE__);
    if (_batt_slice_ptr_m_batt_lang__checker_NamedType(types, u, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_Text) {
        return true;
    }
    {
        batt_arena_mark _batt_am_0 = batt_arena_enter(arena);
        batt_mut_slice_i64 short_ = _batt_new_slice_cap_i64(arena, batt_m_batt_lang__checker_fn_short_walk_max(arena), __FILE__, __LINE__);
        {
            batt_m_batt_lang__checker_ShortWalk _batt_m_0 = batt_m_batt_lang__checker_fn_contains_arena_ref_short(arena, types, t, short_);
            switch (_batt_m_0.tag) {
            case batt_m_batt_lang__checker_ShortWalk_tag_No: {
                {
                    bool _batt_result = false;
                    batt_arena_leave(arena, _batt_am_0);
                    return _batt_result;
                }
            }
            case batt_m_batt_lang__checker_ShortWalk_tag_Yes: {
                {
                    bool _batt_result = true;
                    batt_arena_leave(arena, _batt_am_0);
                    return _batt_result;
                }
            }
            case batt_m_batt_lang__checker_ShortWalk_tag_Full: {
                break;
            }
            }
        }
        batt_mut_slice_bool seen = _batt_new_slice_fill_bool(arena, false, (int64_t)types->len, __FILE__, __LINE__);
        {
            bool _batt_result = _batt_call_fn_batt_m_batt_lang__checker_fn_contains_arena_ref_dfs(arena, types, t, seen, __FILE__, __LINE__);
            batt_arena_leave(arena, _batt_am_0);
            return _batt_result;
        }
    }
}

static bool batt_m_batt_lang__checker_fn_sig_equal(batt_arena *arena, batt_m_batt_lang__checker_ResolvedSig a, batt_m_batt_lang__checker_ResolvedSig b) {
    if (a.has_semi != b.has_semi) {
        return false;
    }
    if (((int64_t)a.effect_params->len != (int64_t)b.effect_params->len) || ((int64_t)a.pure_params->len != (int64_t)b.pure_params->len)) {
        return false;
    }
    {
        batt_slice_m_batt_lang__checker_Type _batt_it_0 = a.effect_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_Type ep = _batt_it_0->ptr[_batt_i_0];
            if (!batt_m_batt_lang__checker_fn_type_equal(arena, ep, _batt_slice_get_m_batt_lang__checker_Type(b.effect_params, i, __FILE__, __LINE__))) {
                return false;
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_Type _batt_it_1 = a.pure_params;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t j = (int64_t)_batt_i_1;
            batt_m_batt_lang__checker_Type pp = _batt_it_1->ptr[_batt_i_1];
            if (!batt_m_batt_lang__checker_fn_type_equal(arena, pp, _batt_slice_get_m_batt_lang__checker_Type(b.pure_params, j, __FILE__, __LINE__))) {
                return false;
            }
            if (((j < (int64_t)a.pure_hash->len) && (j < (int64_t)b.pure_hash->len)) && (_batt_slice_get_bool(a.pure_hash, j, __FILE__, __LINE__) != _batt_slice_get_bool(b.pure_hash, j, __FILE__, __LINE__))) {
                return false;
            }
        }
    }
    if ((a.has_return != b.has_return) || (a.can_be_none != b.can_be_none)) {
        return false;
    }
    if (a.has_return && !batt_m_batt_lang__checker_fn_type_equal(arena, a.return_type, b.return_type)) {
        return false;
    }
    return true;
}

static batt_opt_i64 batt_m_batt_lang__checker_fn_find_field(batt_arena *, batt_m_batt_lang__checker_NamedType nt, batt_text name) {
    {
        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_0 = nt.fields;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_FieldInfo f = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(f.name, name)) {
                {
                    int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
                    _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result < (int64_t)nt.fields->len)), "ensures failed: find_field");
#endif
                    return (batt_opt_i64){ .ok = true, .value = _batt_result };
                }
            }
        }
    }
    return (batt_opt_i64){ .ok = false };
}

static batt_opt_i64 batt_m_batt_lang__checker_fn_find_enum_value(batt_arena *, batt_m_batt_lang__checker_NamedType nt, batt_text name) {
    {
        batt_slice_m_batt_lang__checker_EnumValueInfo _batt_it_0 = nt.enum_values;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_EnumValueInfo ev = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(ev.name, name)) {
                {
                    int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
                    _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result < (int64_t)nt.enum_values->len)), "ensures failed: find_enum_value");
#endif
                    return (batt_opt_i64){ .ok = true, .value = _batt_result };
                }
            }
        }
    }
    return (batt_opt_i64){ .ok = false };
}

static batt_opt_i64 batt_m_batt_lang__checker_fn_find_variant(batt_arena *, batt_m_batt_lang__checker_NamedType nt, batt_text name) {
    {
        batt_slice_m_batt_lang__checker_VariantInfo _batt_it_0 = nt.variants;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_VariantInfo v = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(v.name, name)) {
                {
                    int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
                    _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result < (int64_t)nt.variants->len)), "ensures failed: find_variant");
#endif
                    return (batt_opt_i64){ .ok = true, .value = _batt_result };
                }
            }
        }
    }
    return (batt_opt_i64){ .ok = false };
}

static batt_opt_i64 batt_m_batt_lang__checker_fn_find_op(batt_arena *, batt_m_batt_lang__checker_NamedType nt, batt_text name) {
    {
        batt_slice_m_batt_lang__checker_OpInfo _batt_it_0 = nt.ops;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_OpInfo op = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(op.name, name)) {
                {
                    int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
                    _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result < (int64_t)nt.ops->len)), "ensures failed: find_op");
#endif
                    return (batt_opt_i64){ .ok = true, .value = _batt_result };
                }
            }
        }
    }
    return (batt_opt_i64){ .ok = false };
}
