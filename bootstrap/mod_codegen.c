#include "_batt_plat.h"
#include "mod_codegen.h"
#include "mod_batt_lang__ast.h"
#include "mod_batt_lang__checker.h"
#include "mod_batt_lang__loader.h"
#include "mod_util__diag.h"
#include "mod_util__strbuf.h"
#include "mod_util__chunk_chain__T_i64.h"
#include "mod_util__chunk_chain__T_text.h"
#include "mod_batt_lang__token.h"
#include "mod_util__chunk_chain__T_batt_lang__checker_ExprId.h"
#include "mod_util__text_hash_map__V_i64.h"

typedef struct batt_m_codegen_UseMapEntry batt_m_codegen_UseMapEntry;
typedef struct batt_m_codegen_ScopeVar batt_m_codegen_ScopeVar;
typedef struct batt_m_codegen_InspectHelper batt_m_codegen_InspectHelper;
typedef struct batt_m_codegen_HelperEntry batt_m_codegen_HelperEntry;
typedef struct batt_m_codegen_LocalSliceOp batt_m_codegen_LocalSliceOp;
typedef struct batt_m_codegen_Emitter batt_m_codegen_Emitter;
typedef struct batt_m_codegen_FormattedParams batt_m_codegen_FormattedParams;
typedef struct batt_m_codegen_KeepKind batt_m_codegen_KeepKind;
typedef struct batt_m_codegen_EmittedExpr batt_m_codegen_EmittedExpr;
typedef struct batt_m_codegen_EmittedPlace batt_m_codegen_EmittedPlace;
typedef struct batt_m_codegen_OrLeft batt_m_codegen_OrLeft;
typedef struct batt_m_codegen_IrRecv batt_m_codegen_IrRecv;
typedef struct batt_m_codegen_CNames batt_m_codegen_CNames;
typedef struct batt_m_codegen_Includes batt_m_codegen_Includes;
typedef struct batt_m_codegen_MatchTarget batt_m_codegen_MatchTarget;
BATT_DECLARE_SLICE(m_codegen_UseMapEntry, batt_m_codegen_UseMapEntry)
BATT_DECLARE_SLICE(m_codegen_ScopeVar, batt_m_codegen_ScopeVar)
BATT_DECLARE_SLICE(m_codegen_InspectHelper, batt_m_codegen_InspectHelper)
BATT_DECLARE_SLICE(m_codegen_HelperEntry, batt_m_codegen_HelperEntry)
BATT_DECLARE_SLICE(m_codegen_LocalSliceOp, batt_m_codegen_LocalSliceOp)
BATT_DECLARE_SLICE(m_codegen_Emitter, batt_m_codegen_Emitter)
BATT_DECLARE_SLICE(m_codegen_FormattedParams, batt_m_codegen_FormattedParams)
BATT_DECLARE_SLICE(m_codegen_KeepKind, batt_m_codegen_KeepKind)
BATT_DECLARE_SLICE(m_codegen_EmittedExpr, batt_m_codegen_EmittedExpr)
BATT_DECLARE_SLICE(m_codegen_EmittedPlace, batt_m_codegen_EmittedPlace)
BATT_DECLARE_SLICE(m_codegen_OrLeft, batt_m_codegen_OrLeft)
BATT_DECLARE_SLICE(m_codegen_IrRecv, batt_m_codegen_IrRecv)
BATT_DECLARE_SLICE(m_codegen_CNames, batt_m_codegen_CNames)
BATT_DECLARE_SLICE(m_codegen_Includes, batt_m_codegen_Includes)
BATT_DECLARE_SLICE(m_codegen_MatchTarget, batt_m_codegen_MatchTarget)
struct batt_m_codegen_UseMapEntry {
    batt_text alias;
    batt_m_batt_lang__checker_ModuleId mod_idx;
};
struct batt_m_codegen_ScopeVar {
    batt_text name;
    batt_m_batt_lang__checker_Type typ;
    int64_t scope_level;
};
struct batt_m_codegen_InspectHelper {
    batt_text key;
    batt_m_batt_lang__checker_Type typ;
    batt_m_batt_lang__checker_ModuleId viewer;
};
struct batt_m_codegen_HelperEntry {
    batt_text key;
    batt_m_batt_lang__checker_Type typ;
};
struct batt_m_codegen_LocalSliceOp {
    batt_text macro_name;
    batt_m_batt_lang__checker_TypeId type_id;
};
struct batt_m_codegen_FormattedParams {
    batt_text params_str;
    batt_slice_text unused_names;
};
typedef enum batt_m_codegen_KeepKind_tag : int32_t {
    batt_m_codegen_KeepKind_tag_Plain = 0,
    batt_m_codegen_KeepKind_tag_Text = 1,
    batt_m_codegen_KeepKind_tag_Helper = 2,
} batt_m_codegen_KeepKind_tag;
struct batt_m_codegen_KeepKind {
    batt_m_codegen_KeepKind_tag tag;
};
struct batt_m_codegen_EmittedExpr {
    batt_text code;
    batt_m_batt_lang__checker_Type typ;
    bool is_opt;
};
struct batt_m_codegen_EmittedPlace {
    batt_text ptr_code;
    batt_m_batt_lang__checker_Type typ;
    bool is_mut;
};
struct batt_m_codegen_OrLeft {
    batt_m_codegen_EmittedExpr r;
    batt_m_util__strbuf_StrBuf *pre;
    batt_text ind;
};
struct batt_m_codegen_IrRecv {
    batt_m_codegen_EmittedExpr x;
    batt_text ptr;
};
struct batt_m_codegen_CNames {
    batt_m_util__text_hash_map__V_i64_TextHashMap *taken;
};
struct batt_m_codegen_Includes {
    batt_m_batt_lang__checker_CheckedProgram prog;
    batt_slice_m_batt_lang__loader_Module raw_mods;
    batt_mut_slice_bool done;
};
struct batt_m_codegen_MatchTarget {
    batt_m_batt_lang__checker_TypeId enum_id;
    batt_text code;
    bool is_ptr;
    bool is_mut;
};
struct batt_m_codegen_Emitter {
    batt_m_batt_lang__checker_CheckedProgram prog;
    bool emit_lines;
    bool has_err;
    batt_m_util__diag_Diag err;
    batt_slice_m_batt_lang__loader_Module raw_mods;
    batt_m_batt_lang__checker_ModuleId cur_mod_idx;
    batt_m_batt_lang__checker_ModuleId home_idx;
    batt_slice_m_codegen_UseMapEntry cur_uses;
    batt_m_batt_lang__checker_FuncId cur_func_id;
    batt_m_batt_lang__checker_Type cur_ret_type;
    bool cur_ret_can_be_none;
    batt_text header_name;
    bool in_arena_fn;
    bool in_anon_fn;
    bool has_chain_code;
    batt_m_codegen_EmittedExpr chain_code;
    batt_m_codegen_EmittedPlace chain_place;
    batt_mut_slice_m_codegen_ScopeVar vars;
    int64_t var_cnt;
    int64_t scope_level;
    batt_slice_text contract_params;
    batt_mut_slice_text contract_names;
    batt_m_batt_lang__checker_IrBody body;
    int64_t match_seq;
    batt_mut_slice_m_codegen_HelperEntry new_helpers;
    batt_mut_slice_m_codegen_HelperEntry keep_helpers;
    batt_mut_slice_m_codegen_HelperEntry keep_roots;
    batt_mut_slice_m_codegen_InspectHelper inspect_helpers;
    batt_mut_slice_m_codegen_HelperEntry opt_helpers;
    batt_slice_m_batt_lang__checker_TypeId local_type_ids;
    batt_mut_slice_m_codegen_LocalSliceOp local_slice_ops;
    batt_m_util__chunk_chain__T_i64_ChunkChain *embed_helpers;
    batt_m_util__chunk_chain__T_i64_ChunkChain *embed_bytes_helpers;
    int64_t anon_fn_seq;
    batt_m_util__strbuf_StrBuf *anon_fns;
    batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain *fnval_thunks;
    batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain *early_fnvals;
    batt_m_batt_lang__checker_FuncId wrapper_fid;
    batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain *early_wrappers;
    batt_text cur_indent;
    batt_m_util__strbuf_StrBuf *pre_stmts;
    bool in_no_contracts_guard;
    bool in_condition;
    batt_m_util__diag_Pos cur_pos;
};
BATT_DEFINE_OPT(m_codegen_UseMapEntry, batt_m_codegen_UseMapEntry)
BATT_DEFINE_OPT(m_codegen_ScopeVar, batt_m_codegen_ScopeVar)
BATT_DEFINE_OPT(m_codegen_InspectHelper, batt_m_codegen_InspectHelper)
BATT_DEFINE_OPT(m_codegen_HelperEntry, batt_m_codegen_HelperEntry)
BATT_DEFINE_OPT(m_codegen_LocalSliceOp, batt_m_codegen_LocalSliceOp)
BATT_DEFINE_OPT(m_codegen_Emitter, batt_m_codegen_Emitter)
BATT_DEFINE_OPT(m_codegen_FormattedParams, batt_m_codegen_FormattedParams)
BATT_DEFINE_OPT(m_codegen_KeepKind, batt_m_codegen_KeepKind)
BATT_DEFINE_OPT(m_codegen_EmittedExpr, batt_m_codegen_EmittedExpr)
BATT_DEFINE_OPT(m_codegen_EmittedPlace, batt_m_codegen_EmittedPlace)
BATT_DEFINE_OPT(m_codegen_OrLeft, batt_m_codegen_OrLeft)
BATT_DEFINE_OPT(m_codegen_IrRecv, batt_m_codegen_IrRecv)
BATT_DEFINE_OPT(m_codegen_CNames, batt_m_codegen_CNames)
BATT_DEFINE_OPT(m_codegen_Includes, batt_m_codegen_Includes)
BATT_DEFINE_OPT(m_codegen_MatchTarget, batt_m_codegen_MatchTarget)

#ifndef _BATT_OPT_ptr_m_batt_lang__checker_IrBody
#define _BATT_OPT_ptr_m_batt_lang__checker_IrBody
typedef struct batt_opt_ptr_m_batt_lang__checker_IrBody { bool ok; const batt_m_batt_lang__checker_IrBody *value; } batt_opt_ptr_m_batt_lang__checker_IrBody;
#endif
#ifndef _BATT_OPT_ptr_m_util__chunk_chain__T_i64_Chunk
#define _BATT_OPT_ptr_m_util__chunk_chain__T_i64_Chunk
typedef struct batt_opt_ptr_m_util__chunk_chain__T_i64_Chunk { bool ok; const batt_m_util__chunk_chain__T_i64_Chunk *value; } batt_opt_ptr_m_util__chunk_chain__T_i64_Chunk;
#endif
#ifndef _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk
#define _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk
typedef struct batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk { bool ok; const batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk *value; } batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk;
#endif
#ifndef _BATT_OPT_ptr_m_batt_lang__ast_Expr
#define _BATT_OPT_ptr_m_batt_lang__ast_Expr
typedef struct batt_opt_ptr_m_batt_lang__ast_Expr { bool ok; const batt_m_batt_lang__ast_Expr *value; } batt_opt_ptr_m_batt_lang__ast_Expr;
#endif

BATT_DEFINE_MUT_SLICE_PTR(m_codegen_ScopeVar, batt_m_codegen_ScopeVar)
BATT_DEFINE_MUT_SLICE_SET(m_codegen_ScopeVar, batt_m_codegen_ScopeVar)
BATT_DEFINE_NEW_SLICE_CAP(m_codegen_ScopeVar, batt_m_codegen_ScopeVar)
BATT_DEFINE_MUT_SLICE_PUSH(m_codegen_ScopeVar, batt_m_codegen_ScopeVar)
BATT_DEFINE_SLICE_PTR(m_codegen_ScopeVar, batt_m_codegen_ScopeVar)
BATT_DEFINE_SLICE_GET(m_codegen_ScopeVar, batt_m_codegen_ScopeVar)
BATT_DEFINE_NEW_SLICE_EMPTY(m_codegen_UseMapEntry, batt_m_codegen_UseMapEntry)
BATT_DEFINE_SLICE_AS_RO(m_codegen_UseMapEntry, batt_m_codegen_UseMapEntry)
BATT_DEFINE_NEW_SLICE_CAP(m_codegen_UseMapEntry, batt_m_codegen_UseMapEntry)
BATT_DEFINE_MUT_SLICE_PUSH(m_codegen_UseMapEntry, batt_m_codegen_UseMapEntry)
BATT_DEFINE_NEW_SLICE_CAP(m_codegen_HelperEntry, batt_m_codegen_HelperEntry)
BATT_DEFINE_MUT_SLICE_PUSH(m_codegen_HelperEntry, batt_m_codegen_HelperEntry)
BATT_DEFINE_NEW_SLICE_CAP(m_codegen_LocalSliceOp, batt_m_codegen_LocalSliceOp)
BATT_DEFINE_MUT_SLICE_PUSH(m_codegen_LocalSliceOp, batt_m_codegen_LocalSliceOp)
BATT_DEFINE_NEW_SLICE_CAP(m_codegen_InspectHelper, batt_m_codegen_InspectHelper)
BATT_DEFINE_MUT_SLICE_PUSH(m_codegen_InspectHelper, batt_m_codegen_InspectHelper)
BATT_DEFINE_MUT_SLICE_PTR(m_codegen_OrLeft, batt_m_codegen_OrLeft)
BATT_DEFINE_NEW_SLICE_CAP(m_codegen_OrLeft, batt_m_codegen_OrLeft)
BATT_DEFINE_MUT_SLICE_PUSH(m_codegen_OrLeft, batt_m_codegen_OrLeft)

static const uint8_t _batt_embed_1[] = {
#embed "embeds/e1_test_runner.c"
};
static const uint8_t _batt_embed_0[] = {
#embed "embeds/e0_runtime.h"
};

static batt_m_batt_lang__checker_IrBody batt_m_codegen_fn_no_body(batt_arena *arena);
static batt_m_batt_lang__checker_TypeId batt_m_codegen_fn_underlying_tid(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_TypeId tid);
static bool batt_m_codegen_fn_is_refined_type(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_Type t);
static bool batt_m_codegen_fn_has_any_payload(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt);
static batt_opt_i64 batt_m_codegen_fn_find_field_idx(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, batt_text name);
static batt_opt_i64 batt_m_codegen_fn_find_variant_idx(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, batt_text name);
static batt_opt_i64 batt_m_codegen_fn_find_op_idx(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, batt_text name);
static void batt_m_codegen_Emitter_push_scope(batt_arena *arena, batt_m_codegen_Emitter *self);
static void batt_m_codegen_Emitter_pop_scope(batt_arena *arena, batt_m_codegen_Emitter *self);
static void batt_m_codegen_Emitter_add_var(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text name, batt_m_batt_lang__checker_Type typ);
static batt_opt_m_batt_lang__checker_VarId batt_m_codegen_Emitter_lookup_var(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text name);
static const batt_m_codegen_ScopeVar * batt_m_codegen_Emitter_var_at(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_VarId id);
static batt_opt_m_codegen_EmittedExpr batt_m_codegen_Emitter_find_source_var(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_IdentExpr id);
static batt_text batt_m_codegen_Emitter_contract_param(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ParamId id);
static void batt_m_codegen_Emitter_emit_hidden_params(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_text indent);
static bool batt_m_codegen_Emitter_names_unused_param(batt_arena *arena, const batt_m_codegen_Emitter *self);
static void batt_m_codegen_Emitter_set_uses(batt_arena *arena, batt_m_codegen_Emitter *self, batt_slice_m_batt_lang__ast_UseDecl uses);
static batt_opt_m_batt_lang__checker_ModuleId batt_m_codegen_Emitter_find_use_mod(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text alias);
static batt_opt_m_batt_lang__checker_TypeId batt_m_codegen_Emitter_find_type_in_ids(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_slice_m_batt_lang__checker_TypeId ids, batt_text name);
static batt_opt_i64 batt_m_codegen_Emitter_find_effect_idx(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text alias);
static batt_opt_m_batt_lang__checker_TypeId batt_m_codegen_Emitter_lookup_type_id(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text mod_alias, batt_text name);
static batt_opt_m_batt_lang__checker_FuncId batt_m_codegen_Emitter_find_cur_func(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text name);
static batt_opt_m_batt_lang__checker_TypeId batt_m_codegen_Emitter_lookup_bound_type(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__loader_TypeParamBind b);
static batt_m_batt_lang__checker_Type batt_m_codegen_Emitter_resolve_type_expr(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_TypeExpr te);
static batt_m_batt_lang__checker_Expected batt_m_codegen_Emitter_expected_by(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_OptTypeExpr typ);
static batt_text batt_m_codegen_fn_type_helper_key(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_Type t);
static batt_m_util__diag_Pos batt_m_codegen_fn_no_pos(batt_arena *arena);
static void batt_m_codegen_Emitter_mark_pos(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__diag_Pos pos);
static void batt_m_codegen_Emitter_flush_pre_stmts(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b);
static batt_text batt_m_codegen_Emitter_register_opt_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t);
static void batt_m_codegen_Emitter_emit_opt_helpers(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b);
static void batt_m_codegen_Emitter_use_local_slice_op(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text macro_name, batt_m_batt_lang__checker_TypeId tid);
static void batt_m_codegen_Emitter_emit_local_slice_ops(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b);
static bool batt_m_codegen_fn_i64_list_contains(batt_arena *arena, const batt_m_util__chunk_chain__T_i64_ChunkChain *xs, int64_t target);
static bool batt_m_codegen_fn_func_list_contains(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain *xs, batt_m_batt_lang__checker_FuncId target);
static batt_text batt_m_codegen_Emitter_register_embed_helper(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t asset_idx);
static batt_text batt_m_codegen_Emitter_register_embed_bytes_helper(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t asset_idx);
static void batt_m_codegen_Emitter_emit_embed_helpers(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b);
static batt_text batt_m_codegen_Emitter_register_new_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t);
static bool batt_m_codegen_Emitter_is_opaque_elsewhere(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t);
static bool batt_m_codegen_Emitter_is_external_opaque_ptr(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t);
static bool batt_m_codegen_Emitter_is_external_sealed(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_NamedType nt);
static bool batt_m_codegen_Emitter_is_own_type(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_NamedType nt);
static batt_m_codegen_KeepKind batt_m_codegen_Emitter_keep_kind(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t);
static bool batt_m_codegen_Emitter_is_keep_plain(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t);
static void batt_m_codegen_Emitter_ensure_keep_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t);
static batt_text batt_m_codegen_Emitter_emit_keep(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t, batt_text code);
static batt_text batt_m_codegen_Emitter_keep_scan_stmt(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t, batt_text code);
static batt_text batt_m_codegen_Emitter_keep_write_expr(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t, batt_text code);
static batt_text batt_m_codegen_Emitter_keep_map_param(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t);
static void batt_m_codegen_Emitter_emit_keep_ptr_scan(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_Type t);
static void batt_m_codegen_Emitter_emit_keep_ptr_write(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_Type t);
static void batt_m_codegen_Emitter_emit_keep_slice_scan(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_Type t);
static void batt_m_codegen_Emitter_emit_keep_slice_write(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_Type t);
static void batt_m_codegen_Emitter_emit_keep_variants(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt, batt_slice_text stmts);
static void batt_m_codegen_Emitter_emit_keep_value_scan(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt);
static void batt_m_codegen_Emitter_emit_keep_value_write(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt);
static void batt_m_codegen_Emitter_emit_keep_helper(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_codegen_HelperEntry h);
static void batt_m_codegen_Emitter_emit_opaque_keep_fns(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_TypeId tid);
static void batt_m_codegen_fn_emit_opaque_keep_decls(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_text cn);
static void batt_m_codegen_Emitter_emit_new_keep_helpers(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b);
static void batt_m_codegen_Emitter_ensure_inspect_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t);
static batt_text batt_m_codegen_Emitter_register_inspect_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t);
static batt_text batt_m_codegen_Emitter_inspect_prefix(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ModuleId viewer);
static void batt_m_codegen_Emitter_emit_inspect_helpers(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b);
static void batt_m_codegen_fn_push_refined_base_first(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_TypeId tid, batt_mut_slice_bool pending, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain *out);
static batt_slice_m_batt_lang__checker_TypeId batt_m_codegen_fn_refined_base_first(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_slice_m_batt_lang__checker_TypeId ids);
static void batt_m_codegen_fn_emit_named_type_group(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_Types types, batt_slice_m_batt_lang__checker_TypeId ids, bool define_all_slice_ops);
static batt_text batt_m_codegen_fn_param_c_name(batt_arena *arena, batt_text name, batt_slice_text contract_names, int64_t i);
static batt_m_codegen_FormattedParams batt_m_codegen_fn_format_resolved_params(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__ast_Signature ast_sig, batt_m_batt_lang__checker_ResolvedSig sig, batt_text leading, bool omit_unused, batt_slice_text contract_names);
static batt_text batt_m_codegen_fn_format_arg_names(batt_arena *arena, batt_m_batt_lang__ast_Signature ast_sig, batt_text leading, batt_slice_text contract_names);
static batt_text batt_m_codegen_fn_func_leading_param_used(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_FuncInfo fi, bool use_arena, bool use_self);
static batt_text batt_m_codegen_fn_func_leading_param(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_FuncInfo fi);
static batt_text batt_m_codegen_fn_func_leading_args(batt_arena *arena, batt_m_batt_lang__checker_FuncInfo fi);
static bool batt_m_codegen_fn_has_contract_kind(batt_arena *arena, batt_slice_m_batt_lang__ast_ContractClause contracts, bool want_ensures);
static bool batt_m_codegen_fn_has_refined_param(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_ResolvedSig sig);
static bool batt_m_codegen_fn_func_has_requires(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_FuncInfo fi);
static bool batt_m_codegen_fn_func_has_ensures(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_FuncInfo fi);
static bool batt_m_codegen_fn_func_needs_wrapper(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_FuncInfo fi);
static bool batt_m_codegen_fn_op_needs_wrapper(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_OpInfo op);
static bool batt_m_codegen_fn_struct_has_refined_field(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_NamedType nt);
static void batt_m_codegen_Emitter_emit_refined_decls(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__checker_TypeId ids);
static void batt_m_codegen_Emitter_emit_refined_defs(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__checker_TypeId ids);
static batt_text batt_m_codegen_fn_struct_ctor_params(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_NamedType nt);
static void batt_m_codegen_Emitter_emit_refined_pred(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt);
static void batt_m_codegen_fn_emit_refined_checked(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_text rkey, batt_text cname);
static void batt_m_codegen_Emitter_emit_struct_ctor(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt);
static void batt_m_codegen_Emitter_emit_param_refinements(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__ast_Signature ast_sig, batt_m_batt_lang__checker_ResolvedSig sig, bool at_call_site, batt_text indent);
static void batt_m_codegen_Emitter_emit_contract_list(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__ast_Signature sig, batt_slice_m_batt_lang__ast_ContractClause contracts, batt_slice_m_batt_lang__checker_Condition conds, bool want_ensures, bool at_call_site, batt_text label, batt_text indent);
static void batt_m_codegen_Emitter_emit_func_contracts(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_FuncInfo fi, bool want_ensures, bool at_call_site, batt_text indent);
static void batt_m_codegen_Emitter_setup_param_scope(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_Signature ast_sig, batt_m_batt_lang__checker_ResolvedSig sig);
static void batt_m_codegen_Emitter_set_func_context(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncInfo fi);
static void batt_m_codegen_Emitter_set_decl_context(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text module_name, batt_text file);
static bool batt_m_codegen_fn_is_arena_place_expr(batt_arena *arena, const batt_m_batt_lang__ast_Expr *expr);
static batt_text batt_m_codegen_fn_deref_ptr_code(batt_arena *arena, batt_text pcode);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_recv_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_SelectorExpr sel, bool *has_place_ptr, batt_text *place_ptr_code);
static batt_m_codegen_EmittedPlace batt_m_codegen_Emitter_emit_arena_place_ptr(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr);
static void batt_m_codegen_Emitter_emit_chain(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr);
static bool batt_m_codegen_fn_takes_place(batt_arena *arena, const batt_m_batt_lang__ast_Expr *e);
static batt_m_codegen_EmittedPlace batt_m_codegen_Emitter_emit_place_node(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr);
static batt_m_codegen_EmittedPlace batt_m_codegen_Emitter_index_place(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_EmittedExpr x, batt_text index);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_index_value(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_EmittedExpr x, batt_text index);
static batt_text batt_m_codegen_fn_field_code(batt_arena *arena, batt_text base, bool arrow, batt_text name);
static batt_m_codegen_EmittedExpr batt_m_codegen_fn_eexpr(batt_arena *arena, batt_text code, batt_m_batt_lang__checker_Type typ);
static batt_text batt_m_codegen_Emitter_adapt_slice_ro(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text code, batt_m_batt_lang__checker_Type actual, batt_m_batt_lang__checker_Type target);
static batt_text batt_m_codegen_Emitter_emit_expr_as(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr, batt_m_batt_lang__checker_Type target);
static batt_text batt_m_codegen_Emitter_checked_code(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text code, batt_m_batt_lang__checker_Type t);
static bool batt_m_codegen_fn_has_inner_newline(batt_arena *arena, batt_text s);
static bool batt_m_codegen_Emitter_wraps_exprs(batt_arena *arena, const batt_m_codegen_Emitter *self);
static batt_text batt_m_codegen_Emitter_variant_lit(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text cname, batt_text vname, batt_text payload);
static batt_text batt_m_codegen_Emitter_array_lit(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text ct, batt_slice_text items);
static int64_t batt_m_codegen_fn_struct_lit_inline_max(batt_arena *arena);
static batt_text batt_m_codegen_Emitter_struct_lit(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text cname, batt_slice_text inits);
static batt_text batt_m_codegen_fn_indent_continuation(batt_arena *arena, batt_text code, batt_text extra);
static batt_text batt_m_codegen_Emitter_text_lit(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text s);
static bool batt_m_codegen_fn_is_c_lvalue_expr(batt_arena *arena, const batt_m_batt_lang__ast_Expr *expr);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_expr(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_expr_expected(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr, batt_m_batt_lang__checker_Expected exp);
static batt_text batt_m_codegen_fn_paren_code(batt_arena *arena, batt_text code);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_join_or(batt_arena *arena, batt_m_codegen_Emitter *self, batt_mut_slice_m_codegen_OrLeft lefts, batt_m_codegen_EmittedExpr last);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_or(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_EmittedExpr lr, batt_m_codegen_EmittedExpr rr, batt_text rhs_pre);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_expr_node(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr, batt_m_batt_lang__checker_Expected exp);
static batt_text batt_m_codegen_Emitter_embed_code(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t idx, bool is_bytes);
static bool batt_m_codegen_fn_c_sig_equal(batt_arena *arena, batt_m_batt_lang__checker_ResolvedSig a, batt_m_batt_lang__checker_ResolvedSig b);
static batt_opt_m_batt_lang__checker_TypeId batt_m_codegen_Emitter_find_fn_type_id(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ResolvedSig sig);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_fn_value(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_text code, batt_m_batt_lang__checker_ResolvedSig sig);
static batt_m_batt_lang__checker_ResolvedSig batt_m_codegen_Emitter_resolve_sig_types(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_Signature ast_sig);
static batt_text batt_m_codegen_Emitter_fnval_name(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid);
static batt_text batt_m_codegen_Emitter_fnval_head(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid);
static batt_text batt_m_codegen_Emitter_emit_fnval_ref(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid);
static batt_opt_ptr_m_batt_lang__checker_IrBody batt_m_codegen_fn_find_anon_body(batt_arena *arena, batt_m_batt_lang__checker_IrBody outer, int64_t number);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_anon_fn(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_AnonFnExpr af);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_binary_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_BinaryExpr e);
static batt_text batt_m_codegen_Emitter_short_circuit(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__token_Kind op, batt_text left, batt_text right, batt_text rhs_pre);
static bool batt_m_codegen_fn_is_arithmetic(batt_arena *arena, batt_m_batt_lang__token_Kind op);
static batt_text batt_m_codegen_Emitter_binary_code(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__token_Kind op, batt_m_codegen_EmittedExpr left, batt_text right);
static batt_text batt_m_codegen_fn_tag_code(batt_arena *arena, batt_text code);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_enum_sel(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_TypeId tid, batt_text item_name);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_selector_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_SelectorExpr e);
static void batt_m_codegen_Emitter_emit_call_args_list(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__ast_CallExpr call, batt_m_batt_lang__checker_ResolvedSig sig, bool has_leading);
static batt_text batt_m_codegen_Emitter_wrapper_name(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_func_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, batt_m_batt_lang__checker_FuncId fid);
static batt_text batt_m_codegen_Emitter_callee_name(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_func_call(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid, batt_text callee, batt_text args);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_variant_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, batt_m_batt_lang__checker_TypeId tid, batt_text vname);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_fn_value_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, batt_text callee_code, batt_m_batt_lang__checker_Type callee_t);
static batt_text batt_m_codegen_Emitter_slice_op_code(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_SliceOp op, batt_m_codegen_EmittedExpr x);
static batt_text batt_m_codegen_Emitter_inspect_code(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_TypeId tid, batt_text code, bool arrow);
static batt_text batt_m_codegen_fn_builtin_code(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, batt_m_batt_lang__checker_OpInfo op, batt_text recv, batt_text args);
static batt_text batt_m_codegen_Emitter_recv_arg(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text code, bool is_lvalue, batt_m_batt_lang__checker_TypeId tid);
static batt_text batt_m_codegen_fn_value_call_code(batt_arena *arena, batt_text callee, batt_text args);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_call_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call);
static batt_opt_text batt_m_codegen_fn_c_builtin_type_name(batt_arena *arena, batt_text name);
static bool batt_m_codegen_fn_is_c_keyword(batt_arena *arena, batt_text name);
static bool batt_m_codegen_fn_is_c_std_name(batt_arena *arena, batt_text name);
static batt_text batt_m_codegen_fn_c_name(batt_arena *arena, batt_text name);
static bool batt_m_codegen_fn_is_c_reserved_prefix(batt_arena *arena, batt_text name);
static batt_text batt_m_codegen_fn_c_eff_type_name(batt_arena *arena, batt_text pkg_name, batt_text name);
static batt_text batt_m_codegen_fn_c_eff_slice_key(batt_arena *arena, batt_text pkg_name, batt_text name);
static batt_text batt_m_codegen_fn_c_eff_ast_type(batt_arena *arena, batt_text pkg_name, batt_m_batt_lang__ast_TypeExpr te);
static batt_text batt_m_codegen_fn_c_eff_ast_type_key(batt_arena *arena, batt_text pkg_name, batt_m_batt_lang__ast_TypeExpr te);
static batt_text batt_m_codegen_fn_c_eff_ast_return_type(batt_arena *arena, batt_text pkg_name, batt_m_batt_lang__ast_Signature sig);
static void batt_m_codegen_fn_emit_eff_opt_typedef(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_text pkg_name, batt_m_batt_lang__ast_Signature sig);
static batt_text batt_m_codegen_fn_find_eff_pkg_by_alias(batt_arena *arena, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_text alias);
static batt_text batt_m_codegen_fn_c_plat_ast_type(batt_arena *arena, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_m_batt_lang__ast_TypeExpr te);
static batt_text batt_m_codegen_fn_c_plat_ast_type_key(batt_arena *arena, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_m_batt_lang__ast_TypeExpr te);
static batt_text batt_m_codegen_fn_c_plat_ast_return_type(batt_arena *arena, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_m_batt_lang__ast_Signature sig);
static void batt_m_codegen_fn_emit_plat_opt_typedef(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_m_batt_lang__ast_Signature sig);
static batt_text batt_m_codegen_fn_c_resolved_type(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_Type t);
static batt_text batt_m_codegen_fn_c_opt_type(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_Type t);
static void batt_m_codegen_fn_emit_opt_typedef(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_Type t);
static batt_text batt_m_codegen_fn_c_resolved_return_type(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_ResolvedSig sig);
static batt_text batt_m_codegen_fn_fmt_param_decl(batt_arena *arena, batt_text ctype, batt_text name);
static void batt_m_codegen_fn_push_param_decl(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_text ctype, batt_text name);
static batt_text batt_m_codegen_fn_format_eff_ast_params(batt_arena *arena, batt_text pkg_name, batt_m_batt_lang__ast_Signature sig, batt_text leading);
static batt_text batt_m_codegen_fn_format_plat_ast_params(batt_arena *arena, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_m_batt_lang__ast_Signature sig, batt_text leading);
static void batt_m_codegen_fn_push_line_directive(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, bool emit_lines, batt_text file, int64_t line);
static void batt_m_codegen_fn_push_synthetic_line(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, bool emit_lines, batt_text tag);
static void batt_m_codegen_Emitter_fail_ir(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_text what);
static batt_m_codegen_EmitResult batt_m_codegen_Emitter_finish(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text code);
static batt_text batt_m_codegen_Emitter_emit_predicate(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_NamedType nt);
static batt_text batt_m_codegen_Emitter_emit_condition(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Condition cond, batt_m_util__diag_Pos pos, batt_text what);
static void batt_m_codegen_Emitter_check_ir(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs);
static int64_t batt_m_codegen_Emitter_param_count(batt_arena *arena, const batt_m_codegen_Emitter *self);
static void batt_m_codegen_Emitter_start_body(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrBody body, batt_m_util__diag_Pos pos);
static void batt_m_codegen_Emitter_need_value(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_ExprId id);
static void batt_m_codegen_Emitter_need_local(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_LocalId id);
static void batt_m_codegen_Emitter_need_block(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_BlockId id, int64_t user);
static void batt_m_codegen_Emitter_need_blocks(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_slice_m_batt_lang__checker_BlockId ids, int64_t want, int64_t user);
static void batt_m_codegen_Emitter_need_else(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_IrElse other, int64_t user);
static void batt_m_codegen_Emitter_check_ir_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t user, batt_m_batt_lang__checker_IrStmt st);
static void batt_m_codegen_Emitter_need_index(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_text what, int64_t i, int64_t n);
static void batt_m_codegen_Emitter_need_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_ExprId x);
static void batt_m_codegen_Emitter_need_args(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_slice_m_batt_lang__checker_ExprId args, batt_slice_m_batt_lang__checker_Type params, batt_text callee);
static batt_m_batt_lang__checker_NamedType batt_m_codegen_Emitter_base_type(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExpr e);
static void batt_m_codegen_Emitter_check_ir_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static batt_opt_m_batt_lang__checker_ExprId batt_m_codegen_fn_ir_inner(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static bool batt_m_codegen_fn_is_ir_place(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static bool batt_m_codegen_fn_is_ir_lvalue(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static bool batt_m_codegen_fn_ir_takes_place(batt_arena *arena, batt_m_batt_lang__checker_IrNode node);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_ir(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static batt_m_codegen_EmittedPlace batt_m_codegen_Emitter_emit_ir_place(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static void batt_m_codegen_Emitter_emit_ir_chain(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static batt_m_codegen_EmittedPlace batt_m_codegen_Emitter_emit_ir_place_node(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static batt_m_codegen_IrRecv batt_m_codegen_Emitter_emit_ir_recv(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, bool arrow);
static batt_text batt_m_codegen_Emitter_emit_ir_as(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_Type t);
static batt_text batt_m_codegen_Emitter_emit_ir_args(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_slice_m_batt_lang__checker_ExprId args, batt_slice_m_batt_lang__checker_Type params);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_ir_node(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static batt_text batt_m_codegen_Emitter_ir_code(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrExpr e);
static batt_text batt_m_codegen_Emitter_ir_struct(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_NamedType nt, batt_slice_m_batt_lang__checker_IrFieldInit inits);
static batt_text batt_m_codegen_Emitter_ir_binary(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrBinary b);
static batt_text batt_m_codegen_Emitter_ir_or_else(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrOrElse o);
static void batt_m_codegen_CNames_take(batt_arena *arena, batt_m_codegen_CNames *self, batt_text name);
static bool batt_m_codegen_CNames_are_free(batt_arena *arena, const batt_m_codegen_CNames *self, batt_slice_text names);
static void batt_m_codegen_CNames_take_all_in(batt_arena *arena, batt_m_codegen_CNames *self, batt_text code);
static batt_slice_text batt_m_codegen_fn_names_of_type(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, batt_text cname, batt_text key);
static batt_m_batt_lang__checker_NamedType batt_m_codegen_CNames_name_type(batt_arena *arena, batt_m_codegen_CNames *self, batt_m_batt_lang__checker_NamedType nt);
static batt_m_batt_lang__checker_FuncInfo batt_m_codegen_CNames_name_func(batt_arena *arena, batt_m_codegen_CNames *self, batt_m_batt_lang__checker_FuncInfo fi, batt_text base);
static void batt_m_codegen_CNames_take_fixed(batt_arena *arena, batt_m_codegen_CNames *self, batt_m_batt_lang__checker_CheckedProgram prog);
static bool batt_m_codegen_fn_is_builtin_name(batt_arena *arena, batt_text name);
static void batt_m_codegen_fn_emit_runtime_header(batt_arena *arena, batt_m_util__strbuf_StrBuf *b);
static batt_slice_m_batt_lang__loader_Module batt_m_codegen_fn_extract_raw_mods(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog);
static batt_m_codegen_Emitter * batt_m_codegen_fn_new_emitter(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, bool emit_lines);
static bool batt_m_codegen_fn_is_c_ident_char(batt_arena *arena, uint8_t ch);
static bool batt_m_codegen_fn_uses_c_ident(batt_arena *arena, batt_text code, batt_text ident);
static void batt_m_codegen_Emitter_emit_func_wrapper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_FuncId fi_idx);
static void batt_m_codegen_Emitter_emit_early_decls(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b);
static batt_text batt_m_codegen_fn_strip_contract_lines(batt_arena *arena, batt_text code);
static void batt_m_codegen_Emitter_emit_func_def(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_FuncId fi_idx, bool is_extern);
static bool batt_m_codegen_fn_contains_type(batt_arena *arena, batt_slice_m_batt_lang__checker_TypeId ids, batt_m_batt_lang__checker_TypeId target);
static batt_slice_m_batt_lang__checker_TypeId batt_m_codegen_fn_private_type_ids(batt_arena *arena, batt_slice_m_batt_lang__checker_TypeId all_ids, batt_slice_m_batt_lang__checker_TypeId pub_ids);
static batt_slice_m_batt_lang__checker_ModuleId batt_m_codegen_fn_members_of(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_ModuleId home_idx);
static bool batt_m_codegen_fn_in_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_ModuleId mod_idx);
static batt_slice_m_batt_lang__checker_FuncId batt_m_codegen_fn_sorted_ids(batt_arena *arena, batt_slice_m_batt_lang__checker_FuncId ids);
static batt_m_codegen_Includes batt_m_codegen_fn_make_includes(batt_arena *arena, const batt_m_codegen_Emitter *em);
static void batt_m_codegen_Includes_add(batt_arena *arena, batt_m_codegen_Includes *self, batt_m_util__strbuf_StrBuf *b, batt_text name);
static void batt_m_codegen_Includes_add_uses(batt_arena *arena, batt_m_codegen_Includes *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__loader_UseSite site, batt_slice_m_batt_lang__ast_UseDecl uses);
static void batt_m_codegen_Includes_add_header_of(batt_arena *arena, batt_m_codegen_Includes *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__loader_Module m);
static void batt_m_codegen_Includes_add_files_of(batt_arena *arena, batt_m_codegen_Includes *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__loader_Module m);
static void batt_m_codegen_fn_emit_opaque_decl(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt);
static void batt_m_codegen_Emitter_emit_func_proto(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_FuncInfo fi);
static void batt_m_codegen_Emitter_emit_source_body(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__checker_ModuleId members, batt_slice_m_batt_lang__checker_TypeId main_types, batt_slice_m_batt_lang__checker_FuncId main_funcs);
static void batt_m_codegen_Emitter_emit_refinement_stmt(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_Type t, batt_text expr_code, batt_text indent);
static void batt_m_codegen_Emitter_emit_arena_enter(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_text indent);
static void batt_m_codegen_Emitter_emit_arena_leave(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_text indent);
static batt_text batt_m_codegen_Emitter_returned(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t, batt_text code);
static void batt_m_codegen_Emitter_emit_stmts(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_BlockId block, batt_text indent);
static void batt_m_codegen_Emitter_emit_block(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_BlockId block, batt_text indent);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_value(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ExprId id);
static bool batt_m_codegen_fn_body_leaves_block(batt_arena *arena, batt_m_batt_lang__checker_IrBody body, batt_m_batt_lang__checker_BlockId block);
static batt_text batt_m_codegen_fn_strip_outer_parens(batt_arena *arena, batt_text s);
static void batt_m_codegen_Emitter_emit_if_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_IrIf s, batt_text indent, bool is_else_if);
static void batt_m_codegen_Emitter_emit_else(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_IrElse other, batt_text indent);
static void batt_m_codegen_Emitter_emit_match_payload_bind(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType et, batt_m_batt_lang__ast_MatchPattern pat, batt_text mvar, bool is_ptr_target, bool is_mut_target, batt_text ind);
static void batt_m_codegen_Emitter_emit_if_let_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_IrIfLet il, batt_text indent);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_lvalue_expr(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *e);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_lvalue_base(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *e);
static bool batt_m_codegen_fn_has_loop_break(batt_arena *arena, batt_m_batt_lang__checker_IrBody body, batt_m_batt_lang__checker_BlockId block);
static bool batt_m_codegen_fn_any_loop_break(batt_arena *arena, batt_m_batt_lang__checker_IrBody body, batt_slice_m_batt_lang__checker_BlockId blocks);
static bool batt_m_codegen_fn_else_has_loop_break(batt_arena *arena, batt_m_batt_lang__checker_IrBody body, batt_m_batt_lang__checker_IrElse other);
static bool batt_m_codegen_fn_stmt_has_loop_break(batt_arena *arena, batt_m_batt_lang__checker_IrBody body, batt_m_batt_lang__checker_StmtId id);
static batt_opt_i64 batt_m_codegen_fn_find_enum_val_idx(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, batt_text name);
static void batt_m_codegen_Emitter_emit_return_val(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__diag_Pos pos, batt_text val_code, batt_text indent);
static batt_m_codegen_MatchTarget batt_m_codegen_Emitter_emit_match_target(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *x);
static void batt_m_codegen_Emitter_emit_propagate_variant(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__diag_Pos pos, batt_text mvar, bool is_ptr_target, batt_m_batt_lang__checker_TypeId enum_tid, batt_m_batt_lang__checker_NamedType et, batt_m_batt_lang__checker_TypeId ret_enum_tid, batt_m_batt_lang__checker_NamedType ret_et, int64_t idx, batt_text indent);
static void batt_m_codegen_Emitter_emit_opt_let_else_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_IrLetElse le, batt_text indent);
static void batt_m_codegen_Emitter_emit_opt_return_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__diag_Pos pos, batt_m_codegen_EmittedExpr vr, batt_m_batt_lang__checker_Type ret_t, bool has_ens, batt_text indent);
static batt_text batt_m_codegen_fn_slice_acc(batt_arena *arena, bool is_slice);
static batt_text batt_m_codegen_Emitter_add_local(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_LocalId id);
static void batt_m_codegen_Emitter_emit_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_StmtId id, batt_text indent);

static inline batt_m_util__text_hash_map__V_i64_TextHashMap *_batt_new_m_util__text_hash_map__V_i64_TextHashMap(batt_arena *arena, batt_m_util__text_hash_map__V_i64_TextHashMap val) {
    batt_m_util__text_hash_map__V_i64_TextHashMap *p = BATT_ARENA_NEW(arena, batt_m_util__text_hash_map__V_i64_TextHashMap);
    *p = val;
    return p;
}

static inline batt_m_codegen_CNames *_batt_new_m_codegen_CNames(batt_arena *arena, batt_m_codegen_CNames val) {
    batt_m_codegen_CNames *p = BATT_ARENA_NEW(arena, batt_m_codegen_CNames);
    *p = val;
    return p;
}

static inline batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain *_batt_new_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain val) {
    batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain *p = BATT_ARENA_NEW(arena, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain);
    *p = val;
    return p;
}

static inline batt_m_batt_lang__ast_Expr *_batt_new_m_batt_lang__ast_Expr(batt_arena *arena, batt_m_batt_lang__ast_Expr val) {
    batt_m_batt_lang__ast_Expr *p = BATT_ARENA_NEW(arena, batt_m_batt_lang__ast_Expr);
    *p = val;
    return p;
}

static inline bool *_batt_new_bool(batt_arena *arena, bool val) {
    bool *p = BATT_ARENA_NEW(arena, bool);
    *p = val;
    return p;
}

static inline batt_text *_batt_new_text(batt_arena *arena, batt_text val) {
    batt_text *p = BATT_ARENA_NEW(arena, batt_text);
    *p = val;
    return p;
}

static inline batt_m_util__chunk_chain__T_batt_lang__checker_ExprId_ChunkChain *_batt_new_m_util__chunk_chain__T_batt_lang__checker_ExprId_ChunkChain(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_ExprId_ChunkChain val) {
    batt_m_util__chunk_chain__T_batt_lang__checker_ExprId_ChunkChain *p = BATT_ARENA_NEW(arena, batt_m_util__chunk_chain__T_batt_lang__checker_ExprId_ChunkChain);
    *p = val;
    return p;
}

static inline batt_m_util__chunk_chain__T_i64_ChunkChain *_batt_new_m_util__chunk_chain__T_i64_ChunkChain(batt_arena *arena, batt_m_util__chunk_chain__T_i64_ChunkChain val) {
    batt_m_util__chunk_chain__T_i64_ChunkChain *p = BATT_ARENA_NEW(arena, batt_m_util__chunk_chain__T_i64_ChunkChain);
    *p = val;
    return p;
}

static inline batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain *_batt_new_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain val) {
    batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain *p = BATT_ARENA_NEW(arena, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain);
    *p = val;
    return p;
}

static inline batt_m_codegen_Emitter *_batt_new_m_codegen_Emitter(batt_arena *arena, batt_m_codegen_Emitter val) {
    batt_m_codegen_Emitter *p = BATT_ARENA_NEW(arena, batt_m_codegen_Emitter);
    *p = val;
    return p;
}

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__checker_TypeId _batt_call_fn_batt_m_codegen_fn_underlying_tid(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_TypeId tid, const char *, int) {
    return batt_m_codegen_fn_underlying_tid(arena, types, tid);
}
#else
static inline batt_m_batt_lang__checker_TypeId _batt_call_fn_batt_m_codegen_fn_underlying_tid(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_TypeId tid, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_batt_lang__checker_TypeId_is_none(arena, &tid) || batt_m_batt_lang__checker_Types_has(arena, &types, tid)), "requires failed: underlying_tid", _batt_file, _batt_line);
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
    _BATT_CONTRACT_AT(((int64_t)(*(&self->vars))->cap > INT64_C(0)), "requires failed: add_var", _batt_file, _batt_line);
    batt_m_codegen_Emitter_add_var(arena, self, name, typ);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline const batt_m_codegen_ScopeVar * _batt_call_fn_batt_m_codegen_Emitter_var_at(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_VarId id, const char *, int) {
    return batt_m_codegen_Emitter_var_at(arena, self, id);
}
#else
static inline const batt_m_codegen_ScopeVar * _batt_call_fn_batt_m_codegen_Emitter_var_at(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_VarId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((id.index >= INT64_C(0)) && (id.index < self->var_cnt)), "requires failed: var_at", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_var_at(arena, self, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_text _batt_call_fn_batt_m_codegen_Emitter_contract_param(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ParamId id, const char *, int) {
    return batt_m_codegen_Emitter_contract_param(arena, self, id);
}
#else
static inline batt_text _batt_call_fn_batt_m_codegen_Emitter_contract_param(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ParamId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((id.index >= INT64_C(0)) && (id.index < (int64_t)(*(&self->contract_params))->len)), "requires failed: contract_param", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_contract_param(arena, self, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_text _batt_call_fn_batt_m_codegen_Emitter_fnval_name(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid, const char *, int) {
    return batt_m_codegen_Emitter_fnval_name(arena, self, fid);
}
#else
static inline batt_text _batt_call_fn_batt_m_codegen_Emitter_fnval_name(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_Funcs_has(arena, &(&self->prog)->funcs, fid), "requires failed: fnval_name", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_fnval_name(arena, self, fid);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_text _batt_call_fn_batt_m_codegen_Emitter_fnval_head(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid, const char *, int) {
    return batt_m_codegen_Emitter_fnval_head(arena, self, fid);
}
#else
static inline batt_text _batt_call_fn_batt_m_codegen_Emitter_fnval_head(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_Funcs_has(arena, &(&self->prog)->funcs, fid), "requires failed: fnval_head", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_fnval_head(arena, self, fid);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_text _batt_call_fn_batt_m_codegen_Emitter_emit_fnval_ref(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid, const char *, int) {
    return batt_m_codegen_Emitter_emit_fnval_ref(arena, self, fid);
}
#else
static inline batt_text _batt_call_fn_batt_m_codegen_Emitter_emit_fnval_ref(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_Funcs_has(arena, &(&self->prog)->funcs, fid), "requires failed: emit_fnval_ref", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_fnval_ref(arena, self, fid);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_codegen_EmittedExpr _batt_call_fn_batt_m_codegen_Emitter_emit_enum_sel(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_TypeId tid, batt_text item_name, const char *, int) {
    return batt_m_codegen_Emitter_emit_enum_sel(arena, self, tid, item_name);
}
#else
static inline batt_m_codegen_EmittedExpr _batt_call_fn_batt_m_codegen_Emitter_emit_enum_sel(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_TypeId tid, batt_text item_name, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_Types_has(arena, &(&self->prog)->types, tid), "requires failed: emit_enum_sel", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_enum_sel(arena, self, tid, item_name);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_text _batt_call_fn_batt_m_codegen_Emitter_wrapper_name(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid, const char *, int) {
    return batt_m_codegen_Emitter_wrapper_name(arena, self, fid);
}
#else
static inline batt_text _batt_call_fn_batt_m_codegen_Emitter_wrapper_name(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_Funcs_has(arena, &(&self->prog)->funcs, fid), "requires failed: wrapper_name", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_wrapper_name(arena, self, fid);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_codegen_EmittedExpr _batt_call_fn_batt_m_codegen_Emitter_emit_func_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, batt_m_batt_lang__checker_FuncId fid, const char *, int) {
    return batt_m_codegen_Emitter_emit_func_call(arena, self, call, fid);
}
#else
static inline batt_m_codegen_EmittedExpr _batt_call_fn_batt_m_codegen_Emitter_emit_func_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, batt_m_batt_lang__checker_FuncId fid, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_Funcs_has(arena, &(&self->prog)->funcs, fid), "requires failed: emit_func_call", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_func_call(arena, self, call, fid);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_text _batt_call_fn_batt_m_codegen_Emitter_callee_name(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid, const char *, int) {
    return batt_m_codegen_Emitter_callee_name(arena, self, fid);
}
#else
static inline batt_text _batt_call_fn_batt_m_codegen_Emitter_callee_name(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_Funcs_has(arena, &(&self->prog)->funcs, fid), "requires failed: callee_name", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_callee_name(arena, self, fid);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_codegen_EmittedExpr _batt_call_fn_batt_m_codegen_Emitter_func_call(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid, batt_text callee, batt_text args, const char *, int) {
    return batt_m_codegen_Emitter_func_call(arena, self, fid, callee, args);
}
#else
static inline batt_m_codegen_EmittedExpr _batt_call_fn_batt_m_codegen_Emitter_func_call(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid, batt_text callee, batt_text args, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_Funcs_has(arena, &(&self->prog)->funcs, fid), "requires failed: func_call", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_func_call(arena, self, fid, callee, args);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_codegen_EmittedExpr _batt_call_fn_batt_m_codegen_Emitter_emit_variant_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, batt_m_batt_lang__checker_TypeId tid, batt_text vname, const char *, int) {
    return batt_m_codegen_Emitter_emit_variant_call(arena, self, call, tid, vname);
}
#else
static inline batt_m_codegen_EmittedExpr _batt_call_fn_batt_m_codegen_Emitter_emit_variant_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, batt_m_batt_lang__checker_TypeId tid, batt_text vname, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_Types_has(arena, &(&self->prog)->types, tid), "requires failed: emit_variant_call", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_variant_call(arena, self, call, tid, vname);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_opt_m_batt_lang__checker_ExprId _batt_call_fn_batt_m_codegen_fn_ir_inner(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *, int) {
    return batt_m_codegen_fn_ir_inner(arena, exprs, id);
}
#else
static inline batt_opt_m_batt_lang__checker_ExprId _batt_call_fn_batt_m_codegen_fn_ir_inner(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &exprs, id), "requires failed: ir_inner", _batt_file, _batt_line);
    return batt_m_codegen_fn_ir_inner(arena, exprs, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline bool _batt_call_fn_batt_m_codegen_fn_is_ir_place(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *, int) {
    return batt_m_codegen_fn_is_ir_place(arena, exprs, id);
}
#else
static inline bool _batt_call_fn_batt_m_codegen_fn_is_ir_place(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &exprs, id), "requires failed: is_ir_place", _batt_file, _batt_line);
    return batt_m_codegen_fn_is_ir_place(arena, exprs, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline bool _batt_call_fn_batt_m_codegen_fn_is_ir_lvalue(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *, int) {
    return batt_m_codegen_fn_is_ir_lvalue(arena, exprs, id);
}
#else
static inline bool _batt_call_fn_batt_m_codegen_fn_is_ir_lvalue(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &exprs, id), "requires failed: is_ir_lvalue", _batt_file, _batt_line);
    return batt_m_codegen_fn_is_ir_lvalue(arena, exprs, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_codegen_EmittedExpr _batt_call_fn_batt_m_codegen_Emitter_emit_ir(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *, int) {
    return batt_m_codegen_Emitter_emit_ir(arena, self, exprs, id);
}
#else
static inline batt_m_codegen_EmittedExpr _batt_call_fn_batt_m_codegen_Emitter_emit_ir(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &exprs, id), "requires failed: emit_ir", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_ir(arena, self, exprs, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_codegen_EmittedPlace _batt_call_fn_batt_m_codegen_Emitter_emit_ir_place(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *, int) {
    return batt_m_codegen_Emitter_emit_ir_place(arena, self, exprs, id);
}
#else
static inline batt_m_codegen_EmittedPlace _batt_call_fn_batt_m_codegen_Emitter_emit_ir_place(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &exprs, id), "requires failed: emit_ir_place", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_ir_place(arena, self, exprs, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_codegen_Emitter_emit_ir_chain(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *, int) {
    batt_m_codegen_Emitter_emit_ir_chain(arena, self, exprs, id);
}
#else
static inline void _batt_call_fn_batt_m_codegen_Emitter_emit_ir_chain(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &exprs, id), "requires failed: emit_ir_chain", _batt_file, _batt_line);
    batt_m_codegen_Emitter_emit_ir_chain(arena, self, exprs, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_codegen_EmittedPlace _batt_call_fn_batt_m_codegen_Emitter_emit_ir_place_node(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *, int) {
    return batt_m_codegen_Emitter_emit_ir_place_node(arena, self, exprs, id);
}
#else
static inline batt_m_codegen_EmittedPlace _batt_call_fn_batt_m_codegen_Emitter_emit_ir_place_node(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &exprs, id), "requires failed: emit_ir_place_node", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_ir_place_node(arena, self, exprs, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_codegen_IrRecv _batt_call_fn_batt_m_codegen_Emitter_emit_ir_recv(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, bool arrow, const char *, int) {
    return batt_m_codegen_Emitter_emit_ir_recv(arena, self, exprs, id, arrow);
}
#else
static inline batt_m_codegen_IrRecv _batt_call_fn_batt_m_codegen_Emitter_emit_ir_recv(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, bool arrow, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &exprs, id), "requires failed: emit_ir_recv", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_ir_recv(arena, self, exprs, id, arrow);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_text _batt_call_fn_batt_m_codegen_Emitter_emit_ir_as(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_Type t, const char *, int) {
    return batt_m_codegen_Emitter_emit_ir_as(arena, self, exprs, id, t);
}
#else
static inline batt_text _batt_call_fn_batt_m_codegen_Emitter_emit_ir_as(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_Type t, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &exprs, id), "requires failed: emit_ir_as", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_ir_as(arena, self, exprs, id, t);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_text _batt_call_fn_batt_m_codegen_Emitter_emit_ir_args(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_slice_m_batt_lang__checker_ExprId args, batt_slice_m_batt_lang__checker_Type params, const char *, int) {
    return batt_m_codegen_Emitter_emit_ir_args(arena, self, exprs, args, params);
}
#else
static inline batt_text _batt_call_fn_batt_m_codegen_Emitter_emit_ir_args(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_slice_m_batt_lang__checker_ExprId args, batt_slice_m_batt_lang__checker_Type params, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)args->len == (int64_t)params->len), "requires failed: emit_ir_args", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_ir_args(arena, self, exprs, args, params);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_codegen_EmittedExpr _batt_call_fn_batt_m_codegen_Emitter_emit_ir_node(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *, int) {
    return batt_m_codegen_Emitter_emit_ir_node(arena, self, exprs, id);
}
#else
static inline batt_m_codegen_EmittedExpr _batt_call_fn_batt_m_codegen_Emitter_emit_ir_node(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &exprs, id), "requires failed: emit_ir_node", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_ir_node(arena, self, exprs, id);
}
#endif

batt_m_batt_lang__checker_CheckedProgram batt_m_codegen_with_c_names(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog) {
    batt_m_codegen_CNames *names = _batt_new_m_codegen_CNames(arena, (batt_m_codegen_CNames){
        .taken = _batt_new_m_util__text_hash_map__V_i64_TextHashMap(arena, batt_m_util__text_hash_map__V_i64_make(arena)),
    });
    batt_m_codegen_CNames_take_fixed(arena, names, prog);
    batt_mut_slice_m_batt_lang__checker_NamedType types = _batt_new_slice_cap_m_batt_lang__checker_NamedType(arena, batt_m_batt_lang__checker_Types_len(arena, &prog.types), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_NamedType _batt_it_0 = prog.types.list;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_NamedType nt = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_m_batt_lang__checker_NamedType(types, nt, __FILE__, __LINE__);
        }
    }
    batt_mut_slice_m_batt_lang__checker_FuncInfo funcs = _batt_new_slice_cap_m_batt_lang__checker_FuncInfo(arena, batt_m_batt_lang__checker_Funcs_len(arena, &prog.funcs), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_FuncInfo _batt_it_1 = prog.funcs.list;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_FuncInfo fi = _batt_it_1->ptr[_batt_i_1];
            _batt_mut_slice_push_m_batt_lang__checker_FuncInfo(funcs, fi, __FILE__, __LINE__);
        }
    }
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_2 = prog.modules.list;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__checker_ModuleInfo m = _batt_it_2->ptr[_batt_i_2];
            {
                batt_slice_m_batt_lang__checker_TypeId _batt_it_3 = m.all_type_ids;
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                    batt_m_batt_lang__checker_TypeId tid = _batt_it_3->ptr[_batt_i_3];
                    _batt_mut_slice_set_m_batt_lang__checker_NamedType(types, tid.index, batt_m_codegen_CNames_name_type(arena, names, _batt_mut_slice_get_m_batt_lang__checker_NamedType(types, tid.index, __FILE__, __LINE__)), __FILE__, __LINE__);
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_4 = prog.main_type_ids;
        for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
            batt_m_batt_lang__checker_TypeId tid = _batt_it_4->ptr[_batt_i_4];
            _batt_mut_slice_set_m_batt_lang__checker_NamedType(types, tid.index, batt_m_codegen_CNames_name_type(arena, names, _batt_mut_slice_get_m_batt_lang__checker_NamedType(types, tid.index, __FILE__, __LINE__)), __FILE__, __LINE__);
        }
    }
    batt_mut_slice_bool is_test = _batt_new_slice_fill_bool(arena, false, (int64_t)funcs->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_TestInfo _batt_it_5 = prog.tests;
        for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5->len; _batt_i_5++) {
            batt_m_batt_lang__checker_TestInfo t = _batt_it_5->ptr[_batt_i_5];
            _batt_mut_slice_set_bool(is_test, t.func_id.index, true, __FILE__, __LINE__);
        }
    }
    batt_mut_slice_m_batt_lang__checker_FuncId ids = _batt_new_slice_cap_m_batt_lang__checker_FuncId(arena, (int64_t)funcs->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_6 = prog.modules.list;
        for (size_t _batt_i_6 = 0; _batt_i_6 < _batt_it_6->len; _batt_i_6++) {
            batt_m_batt_lang__checker_ModuleInfo m = _batt_it_6->ptr[_batt_i_6];
            {
                batt_slice_m_batt_lang__checker_FuncId _batt_it_7 = m.all_func_ids;
                for (size_t _batt_i_7 = 0; _batt_i_7 < _batt_it_7->len; _batt_i_7++) {
                    batt_m_batt_lang__checker_FuncId fid = _batt_it_7->ptr[_batt_i_7];
                    _batt_mut_slice_push_m_batt_lang__checker_FuncId(ids, fid, __FILE__, __LINE__);
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_FuncId _batt_it_8 = prog.main_func_ids;
        for (size_t _batt_i_8 = 0; _batt_i_8 < _batt_it_8->len; _batt_i_8++) {
            batt_m_batt_lang__checker_FuncId fid = _batt_it_8->ptr[_batt_i_8];
            _batt_mut_slice_push_m_batt_lang__checker_FuncId(ids, fid, __FILE__, __LINE__);
        }
    }
    {
        batt_mut_slice_m_batt_lang__checker_FuncId _batt_it_9 = ids;
        for (size_t _batt_i_9 = 0; _batt_i_9 < _batt_it_9->len; _batt_i_9++) {
            batt_m_batt_lang__checker_FuncId fid = _batt_it_9->ptr[_batt_i_9];
            batt_m_batt_lang__checker_FuncInfo fi = _batt_mut_slice_get_m_batt_lang__checker_FuncInfo(funcs, fid.index, __FILE__, __LINE__);
            if (fi.is_entry || _batt_mut_slice_get_bool(is_test, fid.index, __FILE__, __LINE__)) {
                continue;
            }
            batt_text base = fi.cname;
            if (!batt_m_batt_lang__checker_TypeId_is_none(arena, &fi.recv_type_id)) {
                base = batt_text_join(arena, (const batt_text[]){ _batt_mut_slice_ptr_m_batt_lang__checker_NamedType(types, fi.recv_type_id.index, __FILE__, __LINE__)->cname, BATT_TEXT("_"), fi.name }, 3);
            }
            _batt_mut_slice_set_m_batt_lang__checker_FuncInfo(funcs, fid.index, batt_m_codegen_CNames_name_func(arena, names, fi, base), __FILE__, __LINE__);
        }
    }
    return (batt_m_batt_lang__checker_CheckedProgram){
        .platform_file = prog.platform_file,
        .effects = prog.effects,
        .source_file = prog.source_file,
        .types = (batt_m_batt_lang__checker_Types){ .list = _batt_as_ro_slice_m_batt_lang__checker_NamedType(types) },
        .predicates = prog.predicates,
        .bodies = prog.bodies,
        .platform_type_ids = prog.platform_type_ids,
        .main_type_ids = prog.main_type_ids,
        .platform_type_names = prog.platform_type_names,
        .main_type_names = prog.main_type_names,
        .modules = prog.modules,
        .module_names = prog.module_names,
        .entries = prog.entries,
        .funcs = (batt_m_batt_lang__checker_Funcs){ .list = _batt_as_ro_slice_m_batt_lang__checker_FuncInfo(funcs) },
        .main_func_ids = prog.main_func_ids,
        .main_func_names = prog.main_func_names,
        .embeds = prog.embeds,
        .tests = prog.tests,
    };
}

batt_text batt_m_codegen_emit_runtime_only_header(batt_arena *arena, bool emit_lines) {
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__);
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt runtime>"));
    batt_m_codegen_fn_emit_runtime_header(arena, b);
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

batt_text batt_m_codegen_emit_effect_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, int64_t eff_idx, bool emit_lines) {
    batt_m_batt_lang__checker_EffectInfo eff = _batt_slice_get_m_batt_lang__checker_EffectInfo(prog.effects, eff_idx, __FILE__, __LINE__);
    batt_text pkg = eff.pkg_name;
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(4096), __FILE__, __LINE__);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(
        "#pragma once\n"
        "#include \"_batt_runtime.h\"\n"
    ));
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("<batt effect "), pkg, BATT_TEXT(">") }, 3));
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_0 = eff.type_ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_TypeId tid = _batt_it_0->ptr[_batt_i_0];
            batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &prog.types, tid, __FILE__, __LINE__);
            if (nt.kind == batt_m_batt_lang__checker_TypeKind_Effect) {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("typedef struct "), nt.cname, BATT_TEXT(" "), nt.cname, BATT_TEXT(";") }, 5));
            }
        }
    }
    batt_m_codegen_fn_emit_named_type_group(arena, b, prog.types, eff.type_ids, true);
    {
        batt_slice_m_batt_lang__ast_EffectItem _batt_it_1 = eff.eff_ast.file.decls;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__ast_EffectItem decl = _batt_it_1->ptr[_batt_i_1];
            {
                batt_m_batt_lang__ast_EffectItem _batt_m_2 = decl;
                switch (_batt_m_2.tag) {
                case batt_m_batt_lang__ast_EffectItem_tag_Operation: {
                    batt_m_batt_lang__ast_OperationDecl d = _batt_m_2.data.Operation;
                    batt_text recv = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, const batt_"), pkg, BATT_TEXT("_"), d.type_name, BATT_TEXT(" *self") }, 5);
                    if (d.mutate) {
                        recv = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, batt_"), pkg, BATT_TEXT("_"), d.type_name, BATT_TEXT(" *self") }, 5);
                    }
                    batt_m_codegen_fn_emit_eff_opt_typedef(arena, b, pkg, d.sig);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ batt_m_codegen_fn_c_eff_ast_return_type(arena, pkg, d.sig), BATT_TEXT(" batt_"), pkg, BATT_TEXT("_"), d.type_name, BATT_TEXT("_"), d.name, BATT_TEXT("("), batt_m_codegen_fn_format_eff_ast_params(arena, pkg, d.sig, recv), BATT_TEXT(");") }, 10));
                    break;
                }
                case batt_m_batt_lang__ast_EffectItem_tag_ExternC: {
                    batt_m_batt_lang__ast_ExternCDecl d = _batt_m_2.data.ExternC;
                    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_m_util__strbuf_text_trim(arena, d.code));
                    break;
                }
                default: {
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
        batt_slice_m_batt_lang__loader_LoadedEffect _batt_it_0 = effects;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__loader_LoadedEffect eff = _batt_it_0->ptr[_batt_i_0];
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#include \"eff_"), eff.pkg_name, BATT_TEXT(".h\"") }, 3));
        }
    }
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt platform>"));
    {
        batt_slice_m_batt_lang__ast_EntryDecl _batt_it_1 = pf.entries;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__ast_EntryDecl d = _batt_it_1->ptr[_batt_i_1];
            batt_m_codegen_fn_emit_plat_opt_typedef(arena, b, effects, d.sig);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ batt_m_codegen_fn_c_plat_ast_return_type(arena, effects, d.sig), BATT_TEXT(" batt_"), d.name, BATT_TEXT("("), batt_m_codegen_fn_format_plat_ast_params(arena, effects, d.sig, BATT_TEXT("batt_arena *arena")), BATT_TEXT(");") }, 6));
        }
    }
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

batt_m_codegen_EmitResult batt_m_codegen_emit_platform_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text header_name, bool emit_lines) {
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(8192), __FILE__, __LINE__);
    batt_m_codegen_Emitter *em = batt_m_codegen_fn_new_emitter(arena, prog, emit_lines);
    em->header_name = BATT_TEXT("platform");
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#pragma once"));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("#include "));
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)34);
    batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, header_name);
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)34);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(""));
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt generated>"));
    batt_m_util__strbuf_StrBuf *body_buf = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(4096), __FILE__, __LINE__);
    batt_m_codegen_Emitter_emit_refined_decls(arena, em, body_buf, prog.platform_type_ids);
    batt_m_codegen_Emitter_emit_refined_defs(arena, em, body_buf, prog.platform_type_ids);
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_0 = prog.platform_type_ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_TypeId pid = _batt_it_0->ptr[_batt_i_0];
            batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &prog.types, pid, __FILE__, __LINE__);
            {
                batt_slice_m_batt_lang__checker_OpInfo _batt_it_1 = nt.ops;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_batt_lang__checker_OpInfo op = _batt_it_1->ptr[_batt_i_1];
                    if (batt_m_codegen_fn_op_needs_wrapper(arena, prog.types, op)) {
                        em->cur_mod_idx = batt_m_batt_lang__checker_no_module(arena);
                        em->cur_func_id = batt_m_batt_lang__checker_no_func(arena);
                        em->cur_ret_type = op.sig.return_type;
                        em->cur_ret_can_be_none = op.sig.can_be_none;
                        em->match_seq = INT64_C(0);
                        em->pre_stmts = batt_m_util__strbuf_make(arena);
                        batt_m_codegen_Emitter_set_uses(arena, em, prog.source_file.uses);
                        batt_m_codegen_Emitter_setup_param_scope(arena, em, op.decl.sig, op.sig);
                        batt_text recv = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, const "), nt.cname, BATT_TEXT(" *self") }, 3);
                        if (op.mutate) {
                            recv = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, "), nt.cname, BATT_TEXT(" *self") }, 3);
                        }
                        batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, prog.types, op.decl.sig, op.sig, recv, false, _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)));
                        batt_text arg_names = batt_m_codegen_fn_format_arg_names(arena, op.decl.sig, BATT_TEXT("arena, self"), _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)));
                        batt_text ret_ct = batt_m_codegen_fn_c_resolved_return_type(arena, prog.types, op.sig);
                        batt_text label = batt_text_join(arena, (const batt_text[]){ nt.name, BATT_TEXT("."), op.name }, 3);
                        batt_m_util__strbuf_StrBuf *checks = batt_m_util__strbuf_make(arena);
                        batt_m_codegen_Emitter_emit_param_refinements(arena, em, checks, op.decl.sig, op.sig, true, BATT_TEXT("    "));
                        batt_m_codegen_Emitter_emit_contract_list(arena, em, checks, op.decl.sig, op.decl.contracts, op.conds, false, true, label, BATT_TEXT("    "));
                        batt_m_codegen_FormattedParams checked_fp = batt_m_codegen_fn_format_resolved_params(arena, prog.types, op.decl.sig, op.sig, recv, false, _batt_as_ro_slice_text(em->contract_names));
                        batt_text checked_args = batt_m_codegen_fn_format_arg_names(arena, op.decl.sig, BATT_TEXT("arena, self"), _batt_as_ro_slice_text(em->contract_names));
                        batt_m_util__strbuf_StrBuf_push_line(arena, body_buf, batt_text_join(arena, (const batt_text[]){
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
                            batt_m_util__strbuf_StrBuf_push_line(arena, body_buf, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), nt.cname, BATT_TEXT("_"), op.name, BATT_TEXT("("), arg_names, BATT_TEXT(");") }, 7));
                        } else {
                            batt_m_util__strbuf_StrBuf_push_line(arena, body_buf, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    return "), nt.cname, BATT_TEXT("_"), op.name, BATT_TEXT("("), arg_names, BATT_TEXT(");") }, 7));
                        }
                        batt_m_util__strbuf_StrBuf_push_line(arena, body_buf, batt_text_join(arena, (const batt_text[]){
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
                            checked_fp.params_str,
                            BATT_TEXT(", const char *_batt_file, int _batt_line) {"),
                        }, 9));
                        batt_m_util__strbuf_StrBuf_push_text(arena, body_buf, batt_m_util__strbuf_StrBuf_to_text(arena, checks));
                        if (!op.sig.has_return) {
                            batt_m_util__strbuf_StrBuf_push_line(arena, body_buf, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), nt.cname, BATT_TEXT("_"), op.name, BATT_TEXT("("), checked_args, BATT_TEXT(");") }, 7));
                            batt_m_codegen_Emitter_emit_contract_list(arena, em, body_buf, op.decl.sig, op.decl.contracts, op.conds, true, true, label, BATT_TEXT("    "));
                        } else if (op.sig.can_be_none) {
                            batt_m_util__strbuf_StrBuf *ens_b = batt_m_util__strbuf_make(arena);
                            if (batt_m_codegen_fn_is_refined_type(arena, prog.types, op.sig.return_type)) {
                                batt_text rkey = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &prog.types, batt_m_batt_lang__checker_Type_id(arena, &op.sig.return_type), __FILE__, __LINE__)->slice_key;
                                batt_m_util__strbuf_StrBuf_push_line(arena, ens_b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("        _BATT_CONTRACT_AT(_batt_pred_"), rkey, BATT_TEXT("(arena, _batt_result), \"refinement failed: "), rkey, BATT_TEXT("\", _batt_file, _batt_line);") }, 5));
                            }
                            batt_m_codegen_Emitter_emit_contract_list(arena, em, ens_b, op.decl.sig, op.decl.contracts, op.conds, true, true, label, BATT_TEXT("        "));
                            batt_text ens_str = batt_m_util__strbuf_StrBuf_to_text(arena, ens_b);
                            if (batt_text_is_empty(ens_str)) {
                                batt_m_util__strbuf_StrBuf_push_line(arena, body_buf, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    return "), nt.cname, BATT_TEXT("_"), op.name, BATT_TEXT("("), checked_args, BATT_TEXT(");") }, 7));
                            } else {
                                batt_m_util__strbuf_StrBuf_push_line(arena, body_buf, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), batt_m_codegen_fn_fmt_param_decl(arena, ret_ct, BATT_TEXT("_batt_opt")), BATT_TEXT(" = "), nt.cname, BATT_TEXT("_"), op.name, BATT_TEXT("("), checked_args, BATT_TEXT(");") }, 9));
                                batt_m_util__strbuf_StrBuf_push_line(arena, body_buf, BATT_TEXT("    if (_batt_opt.ok) {"));
                                if (batt_m_codegen_fn_uses_c_ident(arena, ens_str, BATT_TEXT("_batt_result"))) {
                                    batt_m_util__strbuf_StrBuf_push_line(arena, body_buf, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("        "), batt_m_codegen_fn_fmt_param_decl(arena, batt_m_codegen_fn_c_resolved_type(arena, prog.types, op.sig.return_type), BATT_TEXT("_batt_result")), BATT_TEXT(" = _batt_opt.value;") }, 3));
                                }
                                batt_m_util__strbuf_StrBuf_push_text(arena, body_buf, ens_str);
                                batt_m_util__strbuf_StrBuf_push_line(arena, body_buf, BATT_TEXT("    }"));
                                batt_m_util__strbuf_StrBuf_push_line(arena, body_buf, BATT_TEXT("    return _batt_opt;"));
                            }
                        } else {
                            batt_m_util__strbuf_StrBuf_push_line(arena, body_buf, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), batt_m_codegen_fn_fmt_param_decl(arena, ret_ct, BATT_TEXT("_batt_result")), BATT_TEXT(" = "), nt.cname, BATT_TEXT("_"), op.name, BATT_TEXT("("), checked_args, BATT_TEXT(");") }, 9));
                            if (batt_m_codegen_fn_is_refined_type(arena, prog.types, op.sig.return_type)) {
                                batt_text rkey = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &prog.types, batt_m_batt_lang__checker_Type_id(arena, &op.sig.return_type), __FILE__, __LINE__)->slice_key;
                                batt_m_util__strbuf_StrBuf_push_line(arena, body_buf, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    _BATT_CONTRACT_AT(_batt_pred_"), rkey, BATT_TEXT("(arena, _batt_result), \"refinement failed: "), rkey, BATT_TEXT("\", _batt_file, _batt_line);") }, 5));
                            }
                            batt_m_codegen_Emitter_emit_contract_list(arena, em, body_buf, op.decl.sig, op.decl.contracts, op.conds, true, true, label, BATT_TEXT("    "));
                            batt_m_util__strbuf_StrBuf_push_line(arena, body_buf, BATT_TEXT("    return _batt_result;"));
                        }
                        batt_m_util__strbuf_StrBuf_push_line(arena, body_buf, BATT_TEXT(
                            "}\n"
                            "#endif\n"
                        ));
                    }
                }
            }
        }
    }
    batt_m_codegen_Emitter_emit_opt_helpers(arena, em, b);
    batt_m_codegen_Emitter_emit_inspect_helpers(arena, em, b);
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, body_buf));
    return batt_m_codegen_Emitter_finish(arena, em, batt_m_util__strbuf_StrBuf_to_text(arena, b));
}

batt_m_codegen_EmitResult batt_m_codegen_emit_module_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text plat_header, batt_m_batt_lang__checker_ModuleId mod_idx, bool emit_lines) {
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(8192), __FILE__, __LINE__);
    batt_m_codegen_Emitter *em = batt_m_codegen_fn_new_emitter(arena, prog, emit_lines);
    em->header_name = _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, mod_idx, __FILE__, __LINE__)->name;
    em->home_idx = mod_idx;
    batt_mut_slice_m_batt_lang__checker_ModuleId members = _batt_new_slice_cap_m_batt_lang__checker_ModuleId(arena, batt_m_batt_lang__checker_Modules_len(arena, &prog.modules), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_ModuleId _batt_it_0 = batt_m_codegen_fn_members_of(arena, prog, mod_idx);
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ModuleId mi = _batt_it_0->ptr[_batt_i_0];
            if (batt_m_codegen_fn_in_header(arena, prog, mi)) {
                _batt_mut_slice_push_m_batt_lang__checker_ModuleId(members, mi, __FILE__, __LINE__);
            }
        }
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#pragma once"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#include \""), plat_header, BATT_TEXT("\"") }, 3));
    batt_m_codegen_Includes incs = batt_m_codegen_fn_make_includes(arena, em);
    _batt_mut_slice_set_bool(incs.done, mod_idx.index, true, __FILE__, __LINE__);
    {
        batt_mut_slice_m_batt_lang__checker_ModuleId _batt_it_1 = members;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_ModuleId mi = _batt_it_1->ptr[_batt_i_1];
            batt_m_codegen_Includes_add_header_of(arena, &incs, b, _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, mi, __FILE__, __LINE__)->mod_ast);
        }
    }
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt generated>"));
    batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain non_opaque_pub = batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_make(arena);
    batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain pub_funcs = batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_make(arena);
    {
        batt_mut_slice_m_batt_lang__checker_ModuleId _batt_it_2 = members;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__checker_ModuleId mi = _batt_it_2->ptr[_batt_i_2];
            {
                batt_slice_m_batt_lang__checker_TypeId _batt_it_3 = _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, mi, __FILE__, __LINE__)->pub_type_ids;
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                    batt_m_batt_lang__checker_TypeId tid = _batt_it_3->ptr[_batt_i_3];
                    batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &prog.types, tid, __FILE__, __LINE__);
                    if (nt.is_opaque) {
                        batt_m_codegen_fn_emit_opaque_decl(arena, b, nt);
                    } else {
                        batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_push(arena, &non_opaque_pub, tid);
                    }
                }
            }
            {
                batt_slice_m_batt_lang__checker_FuncId _batt_it_4 = _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, mi, __FILE__, __LINE__)->pub_func_ids;
                for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                    batt_m_batt_lang__checker_FuncId fid = _batt_it_4->ptr[_batt_i_4];
                    batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_push(arena, &pub_funcs, fid);
                }
            }
        }
    }
    batt_m_codegen_fn_emit_named_type_group(arena, b, prog.types, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_to_slice(arena, &non_opaque_pub), true);
    batt_slice_m_batt_lang__checker_FuncId pfids = batt_m_codegen_fn_sorted_ids(arena, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_to_slice(arena, &pub_funcs));
    batt_m_util__strbuf_StrBuf *proto_buf = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(2048), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_FuncId _batt_it_5 = pfids;
        for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5->len; _batt_i_5++) {
            batt_m_batt_lang__checker_FuncId fid = _batt_it_5->ptr[_batt_i_5];
            if (!batt_text_is_empty(*(&_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &prog.funcs, fid, __FILE__, __LINE__)->blocked_by))) {
                continue;
            }
            batt_m_codegen_Emitter_emit_func_proto(arena, em, proto_buf, *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &prog.funcs, fid, __FILE__, __LINE__));
        }
    }
    if (!(pfids->len == 0)) {
        batt_m_util__strbuf_StrBuf_push_byte(arena, proto_buf, (uint8_t)10);
    }
    batt_m_util__strbuf_StrBuf *wrap_buf = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(4096), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_FuncId _batt_it_6 = pfids;
        for (size_t _batt_i_6 = 0; _batt_i_6 < _batt_it_6->len; _batt_i_6++) {
            batt_m_batt_lang__checker_FuncId fid = _batt_it_6->ptr[_batt_i_6];
            if (!batt_text_is_empty(*(&_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &prog.funcs, fid, __FILE__, __LINE__)->blocked_by))) {
                continue;
            }
            if (batt_m_codegen_fn_func_needs_wrapper(arena, prog, *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &prog.funcs, fid, __FILE__, __LINE__))) {
                batt_m_codegen_Emitter_emit_func_wrapper(arena, em, wrap_buf, fid);
            }
        }
    }
    batt_m_util__strbuf_StrBuf *pred_buf = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(2048), __FILE__, __LINE__);
    batt_m_codegen_Emitter_emit_refined_defs(arena, em, pred_buf, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_to_slice(arena, &non_opaque_pub));
    batt_m_codegen_Emitter_emit_opt_helpers(arena, em, b);
    batt_m_codegen_Emitter_emit_embed_helpers(arena, em, b);
    batt_m_codegen_Emitter_emit_refined_decls(arena, em, b, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_to_slice(arena, &non_opaque_pub));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, proto_buf));
    batt_m_codegen_Emitter_emit_inspect_helpers(arena, em, b);
    batt_m_codegen_Emitter_emit_early_decls(arena, em, b);
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, wrap_buf));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, em->anon_fns));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, pred_buf));
    return batt_m_codegen_Emitter_finish(arena, em, batt_m_util__strbuf_StrBuf_to_text(arena, b));
}

batt_m_codegen_EmitResult batt_m_codegen_emit_module_source(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text plat_header, batt_m_batt_lang__checker_ModuleId mod_idx, bool emit_lines) {
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__);
    batt_m_codegen_Emitter *em = batt_m_codegen_fn_new_emitter(arena, prog, emit_lines);
    em->cur_mod_idx = mod_idx;
    em->home_idx = mod_idx;
    batt_slice_m_batt_lang__checker_ModuleId members = batt_m_codegen_fn_members_of(arena, prog, mod_idx);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#include \""), plat_header, BATT_TEXT("\"") }, 3));
    batt_m_codegen_Includes incs = batt_m_codegen_fn_make_includes(arena, em);
    batt_m_codegen_Includes_add(arena, &incs, b, _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, mod_idx, __FILE__, __LINE__)->name);
    {
        batt_slice_m_batt_lang__checker_ModuleId _batt_it_0 = members;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ModuleId mi = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Includes_add_header_of(arena, &incs, b, _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, mi, __FILE__, __LINE__)->mod_ast);
            batt_m_codegen_Includes_add_files_of(arena, &incs, b, _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, mi, __FILE__, __LINE__)->mod_ast);
        }
    }
    batt_m_codegen_Emitter_emit_source_body(arena, em, b, members, _batt_as_ro_slice_m_batt_lang__checker_TypeId(_batt_new_slice_empty_m_batt_lang__checker_TypeId(arena)), _batt_as_ro_slice_m_batt_lang__checker_FuncId(_batt_new_slice_empty_m_batt_lang__checker_FuncId(arena)));
    return batt_m_codegen_Emitter_finish(arena, em, batt_m_util__strbuf_StrBuf_to_text(arena, b));
}

batt_m_codegen_EmitResult batt_m_codegen_emit_main_source(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text plat_header, bool emit_lines) {
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__);
    batt_m_codegen_Emitter *em = batt_m_codegen_fn_new_emitter(arena, prog, emit_lines);
    batt_slice_m_batt_lang__checker_ModuleId members = batt_m_codegen_fn_members_of(arena, prog, batt_m_batt_lang__checker_no_module(arena));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#include \""), plat_header, BATT_TEXT("\"") }, 3));
    batt_m_codegen_Includes incs = batt_m_codegen_fn_make_includes(arena, em);
    {
        batt_slice_m_batt_lang__checker_ModuleId _batt_it_0 = members;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ModuleId mi = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Includes_add_header_of(arena, &incs, b, _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, mi, __FILE__, __LINE__)->mod_ast);
            batt_m_codegen_Includes_add_files_of(arena, &incs, b, _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, mi, __FILE__, __LINE__)->mod_ast);
        }
    }
    batt_m_codegen_Includes_add_uses(arena, &incs, b, batt_m_batt_lang__loader_main_site(arena, prog.source_file), prog.source_file.uses);
    batt_m_codegen_Emitter_emit_source_body(arena, em, b, members, prog.main_type_ids, prog.main_func_ids);
    return batt_m_codegen_Emitter_finish(arena, em, batt_m_util__strbuf_StrBuf_to_text(arena, b));
}

batt_text batt_m_codegen_emit_test_main_source(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text plat_header, bool emit_lines) {
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(8192), __FILE__, __LINE__);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(
        "#include <errno.h>\n"
        "#include <signal.h>\n"
        "#include <stdio.h>\n"
        "#include <stdlib.h>\n"
        "#include <string.h>\n"
        "#include <unistd.h>\n"
        "#include <sys/wait.h>"
    ));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("#include "));
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)34);
    batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, plat_header);
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)34);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(""));
    batt_m_codegen_Includes incs = batt_m_codegen_fn_make_includes(arena, batt_m_codegen_fn_new_emitter(arena, prog, emit_lines));
    batt_m_util__strbuf_StrBuf *protos = batt_m_util__strbuf_make(arena);
    {
        batt_slice_m_batt_lang__checker_TestInfo _batt_it_0 = prog.tests;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_TestInfo ti = _batt_it_0->ptr[_batt_i_0];
            if (batt_m_batt_lang__checker_Modules_has(arena, &prog.modules, ti.module_idx)) {
                batt_m_codegen_Includes_add(arena, &incs, b, _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, ti.module_idx, __FILE__, __LINE__)->name);
                if (!batt_m_codegen_fn_in_header(arena, prog, ti.module_idx)) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, protos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("extern void "), ti.cname, BATT_TEXT("(batt_arena *);") }, 3));
                }
            }
        }
    }
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, protos));
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt test runner>"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(
        "typedef struct {\n"
        "    int32_t kind;\n"
        "    const char *name;\n"
        "    const char *expect_msg;\n"
        "    const char *file;\n"
        "    int64_t line;\n"
        "    void (*fn)(batt_arena *);\n"
        "} batt_test_case;\n"
        "\n"
        "static const batt_test_case batt_tests[] = {"
    ));
    {
        batt_slice_m_batt_lang__checker_TestInfo _batt_it_1 = prog.tests;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_TestInfo ti = _batt_it_1->ptr[_batt_i_1];
            int64_t kind_num = INT64_C(0);
            {
                batt_m_batt_lang__ast_TestKind _batt_m_2 = ti.kind;
                switch (_batt_m_2) {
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
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("};\n"));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_from_bytes(_batt_embed_1, sizeof(_batt_embed_1)));
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

static batt_m_batt_lang__checker_IrBody batt_m_codegen_fn_no_body(batt_arena *arena) {
    return (batt_m_batt_lang__checker_IrBody){
        .exprs = (batt_m_batt_lang__checker_IrExprs){
            .list = _batt_as_ro_slice_m_batt_lang__checker_IrExpr(_batt_new_slice_empty_m_batt_lang__checker_IrExpr(arena)),
        },
        .stmts = _batt_as_ro_slice_m_batt_lang__checker_IrStmt(_batt_new_slice_empty_m_batt_lang__checker_IrStmt(arena)),
        .blocks = _batt_as_ro_slice_m_batt_lang__checker_IrBlock(_batt_new_slice_empty_m_batt_lang__checker_IrBlock(arena)),
        .locals = _batt_as_ro_slice_m_batt_lang__checker_IrLocal(_batt_new_slice_empty_m_batt_lang__checker_IrLocal(arena)),
        .anon_fns = _batt_as_ro_slice_m_batt_lang__checker_IrAnonFn(_batt_new_slice_empty_m_batt_lang__checker_IrAnonFn(arena)),
        .root = (batt_m_batt_lang__checker_BlockId){ .index = batt_neg_i64(INT64_C(1)) },
    };
}

static batt_m_batt_lang__checker_TypeId batt_m_codegen_fn_underlying_tid(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_TypeId tid) {
    batt_m_batt_lang__checker_TypeId cur = tid;
    while ((!batt_m_batt_lang__checker_TypeId_is_none(arena, &cur) && (_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, cur, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_Refined)) && !batt_m_batt_lang__checker_TypeId_is_none(arena, &_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, cur, __FILE__, __LINE__)->base_id)) {
        cur = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, cur, __FILE__, __LINE__)->base_id;
    }
    {
        batt_m_batt_lang__checker_TypeId _batt_result = cur;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((batt_m_batt_lang__checker_TypeId_is_none(arena, (const batt_m_batt_lang__checker_TypeId[1]){ _batt_result }) || batt_m_batt_lang__checker_Types_has(arena, &types, _batt_result)), "ensures failed: underlying_tid");
#endif
        return _batt_result;
    }
}

static bool batt_m_codegen_fn_is_refined_type(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_Type t) {
    return (batt_m_batt_lang__checker_Type_is_value(arena, &t) && (_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_Refined));
}

static bool batt_m_codegen_fn_has_any_payload(batt_arena *, batt_m_batt_lang__checker_NamedType nt) {
    {
        batt_slice_m_batt_lang__checker_VariantInfo _batt_it_0 = nt.variants;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_VariantInfo v = _batt_it_0->ptr[_batt_i_0];
            if (v.has_payload) {
                return true;
            }
        }
    }
    return false;
}

static batt_opt_i64 batt_m_codegen_fn_find_field_idx(batt_arena *, batt_m_batt_lang__checker_NamedType nt, batt_text name) {
    {
        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_0 = nt.fields;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_FieldInfo f = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(f.name, name)) {
                {
                    int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
                    _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result < (int64_t)nt.fields->len)), "ensures failed: find_field_idx");
#endif
                    return (batt_opt_i64){ .ok = true, .value = _batt_result };
                }
            }
        }
    }
    return (batt_opt_i64){ .ok = false };
}

static batt_opt_i64 batt_m_codegen_fn_find_variant_idx(batt_arena *, batt_m_batt_lang__checker_NamedType nt, batt_text name) {
    {
        batt_slice_m_batt_lang__checker_VariantInfo _batt_it_0 = nt.variants;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_VariantInfo v = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(v.name, name)) {
                {
                    int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
                    _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result < (int64_t)nt.variants->len)), "ensures failed: find_variant_idx");
#endif
                    return (batt_opt_i64){ .ok = true, .value = _batt_result };
                }
            }
        }
    }
    return (batt_opt_i64){ .ok = false };
}

static batt_opt_i64 batt_m_codegen_fn_find_op_idx(batt_arena *, batt_m_batt_lang__checker_NamedType nt, batt_text name) {
    {
        batt_slice_m_batt_lang__checker_OpInfo _batt_it_0 = nt.ops;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            const batt_m_batt_lang__checker_OpInfo *op = &_batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(*(&op->name), name)) {
                {
                    int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
                    _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result < (int64_t)nt.ops->len)), "ensures failed: find_op_idx");
#endif
                    return (batt_opt_i64){ .ok = true, .value = _batt_result };
                }
            }
        }
    }
    return (batt_opt_i64){ .ok = false };
}

static void batt_m_codegen_Emitter_push_scope(batt_arena *, batt_m_codegen_Emitter *self) {
    self->scope_level = batt_add_i64(self->scope_level, INT64_C(1));
#ifndef BATT_NO_CONTRACTS
    _BATT_CONTRACT((self->scope_level > INT64_C(0)), "ensures failed: push_scope");
#endif
}

static void batt_m_codegen_Emitter_pop_scope(batt_arena *, batt_m_codegen_Emitter *self) {
    while ((self->var_cnt > INT64_C(0)) && (_batt_mut_slice_ptr_m_codegen_ScopeVar(self->vars, batt_sub_i64(self->var_cnt, INT64_C(1)), __FILE__, __LINE__)->scope_level == self->scope_level)) {
        self->var_cnt = batt_sub_i64(self->var_cnt, INT64_C(1));
    }
    self->scope_level = batt_sub_i64(self->scope_level, INT64_C(1));
#ifndef BATT_NO_CONTRACTS
    _BATT_CONTRACT((self->scope_level >= INT64_C(0)), "ensures failed: pop_scope");
#endif
}

static void batt_m_codegen_Emitter_add_var(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text name, batt_m_batt_lang__checker_Type typ) {
    batt_m_codegen_ScopeVar v = (batt_m_codegen_ScopeVar){ .name = name, .typ = typ, .scope_level = self->scope_level };
    if (self->var_cnt < (int64_t)(*(&self->vars))->len) {
        _batt_mut_slice_set_m_codegen_ScopeVar(self->vars, self->var_cnt, v, __FILE__, __LINE__);
        self->var_cnt = batt_add_i64(self->var_cnt, INT64_C(1));
        return;
    }
    if ((int64_t)(*(&self->vars))->len == (int64_t)(*(&self->vars))->cap) {
        batt_mut_slice_m_codegen_ScopeVar next = _batt_new_slice_cap_m_codegen_ScopeVar(arena, batt_mul_i64((int64_t)(*(&self->vars))->cap, INT64_C(2)), __FILE__, __LINE__);
        {
            batt_mut_slice_m_codegen_ScopeVar _batt_it_0 = self->vars;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_codegen_ScopeVar prev = _batt_it_0->ptr[_batt_i_0];
                _batt_mut_slice_push_m_codegen_ScopeVar(next, prev, __FILE__, __LINE__);
            }
        }
        self->vars = next;
    }
    _batt_mut_slice_push_m_codegen_ScopeVar(*(&self->vars), v, __FILE__, __LINE__);
    self->var_cnt = batt_add_i64(self->var_cnt, INT64_C(1));
}

static batt_opt_m_batt_lang__checker_VarId batt_m_codegen_Emitter_lookup_var(batt_arena *, const batt_m_codegen_Emitter *self, batt_text name) {
    int64_t i = batt_sub_i64(self->var_cnt, INT64_C(1));
    while (i >= INT64_C(0)) {
        if (batt_text_eq(*(&_batt_slice_ptr_m_codegen_ScopeVar(self->vars, i, __FILE__, __LINE__)->name), name)) {
            {
                batt_m_batt_lang__checker_VarId _batt_result = (batt_m_batt_lang__checker_VarId){ .index = i };
#ifndef BATT_NO_CONTRACTS
                _BATT_CONTRACT(((_batt_result.index >= INT64_C(0)) && (_batt_result.index < self->var_cnt)), "ensures failed: lookup_var");
#endif
                return (batt_opt_m_batt_lang__checker_VarId){ .ok = true, .value = _batt_result };
            }
        }
        i = batt_sub_i64(i, INT64_C(1));
    }
    return (batt_opt_m_batt_lang__checker_VarId){ .ok = false };
}

static const batt_m_codegen_ScopeVar * batt_m_codegen_Emitter_var_at(batt_arena *, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_VarId id) {
    return _batt_slice_ptr_m_codegen_ScopeVar(self->vars, id.index, __FILE__, __LINE__);
}

static batt_opt_m_codegen_EmittedExpr batt_m_codegen_Emitter_find_source_var(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_IdentExpr id) {
    batt_opt_m_batt_lang__checker_VarId _batt_m_0 = batt_m_codegen_Emitter_lookup_var(arena, self, id.name);
    if (!_batt_m_0.ok) {
        return (batt_opt_m_codegen_EmittedExpr){ .ok = false };
    }
    batt_m_batt_lang__checker_VarId vi = _batt_m_0.value;
    return (batt_opt_m_codegen_EmittedExpr){ .ok = true, .value = batt_m_codegen_fn_eexpr(arena, batt_m_codegen_fn_c_name(arena, id.name), _batt_call_fn_batt_m_codegen_Emitter_var_at(arena, self, vi, __FILE__, __LINE__)->typ) };
}

static batt_text batt_m_codegen_Emitter_contract_param(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ParamId id) {
    int64_t i = id.index;
    batt_text name = _batt_mut_slice_ptr_m_codegen_ScopeVar(self->vars, i, __FILE__, __LINE__)->name;
    batt_opt_m_batt_lang__checker_VarId _batt_or_0 = batt_m_codegen_Emitter_lookup_var(arena, self, name);
    batt_m_batt_lang__checker_VarId _batt_orv_0 = _batt_or_0.ok ? _batt_or_0.value : (batt_m_batt_lang__checker_VarId){ .index = i };
    batt_m_batt_lang__checker_VarId nearest = _batt_orv_0;
    if ((nearest.index == i) && !batt_text_eq(name, BATT_TEXT("_"))) {
        return batt_m_codegen_fn_c_name(arena, name);
    }
    if (batt_text_is_empty(*_batt_mut_slice_ptr_text(self->contract_names, i, __FILE__, __LINE__))) {
        _batt_mut_slice_set_text(self->contract_names, i, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_param_"), _batt_slice_get_text(self->contract_params, i, __FILE__, __LINE__) }, 2), __FILE__, __LINE__);
    }
    return _batt_mut_slice_get_text(self->contract_names, i, __FILE__, __LINE__);
}

static void batt_m_codegen_Emitter_emit_hidden_params(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_text indent) {
    batt_m_util__strbuf_StrBuf *decls = batt_m_util__strbuf_make(arena);
    {
        batt_slice_text _batt_it_0 = self->contract_names;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_text c = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_ScopeVar v = _batt_slice_get_m_codegen_ScopeVar(self->vars, i, __FILE__, __LINE__);
            if (!batt_text_is_empty(c) && !batt_text_eq(v.name, BATT_TEXT("_"))) {
                batt_m_util__strbuf_StrBuf_push_text(arena, decls, indent);
                batt_m_codegen_fn_push_param_decl(arena, decls, batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, v.typ), c);
                batt_m_util__strbuf_StrBuf_push_line(arena, decls, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), batt_m_codegen_fn_c_name(arena, v.name), BATT_TEXT(";") }, 3));
            }
        }
    }
    if (batt_m_util__strbuf_StrBuf_len(arena, decls) == INT64_C(0)) {
        return;
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, decls));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
}

static bool batt_m_codegen_Emitter_names_unused_param(batt_arena *, const batt_m_codegen_Emitter *self) {
    bool found = false;
    {
        batt_slice_text _batt_it_0 = self->contract_names;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_text c = _batt_it_0->ptr[_batt_i_0];
            if (!batt_text_is_empty(c) && batt_text_eq(*(&_batt_slice_ptr_m_codegen_ScopeVar(self->vars, i, __FILE__, __LINE__)->name), BATT_TEXT("_"))) {
                found = true;
            }
        }
    }
    return found;
}

static void batt_m_codegen_Emitter_set_uses(batt_arena *arena, batt_m_codegen_Emitter *self, batt_slice_m_batt_lang__ast_UseDecl uses) {
    if (uses->len == 0) {
        batt_slice_m_codegen_UseMapEntry empty = _batt_as_ro_slice_m_codegen_UseMapEntry(_batt_new_slice_empty_m_codegen_UseMapEntry(arena));
        self->cur_uses = empty;
        return;
    }
    batt_m_batt_lang__loader_UseSite site = batt_m_batt_lang__loader_main_site(arena, (&self->prog)->source_file);
    if (!batt_m_batt_lang__checker_ModuleId_is_none(arena, &self->cur_mod_idx)) {
        site = batt_m_batt_lang__loader_module_site(arena, _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &(&self->prog)->modules, self->cur_mod_idx, __FILE__, __LINE__)->mod_ast);
    }
    batt_mut_slice_m_codegen_UseMapEntry out = _batt_new_slice_cap_m_codegen_UseMapEntry(arena, (int64_t)uses->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_UseDecl _batt_it_0 = uses;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_UseDecl u = _batt_it_0->ptr[_batt_i_0];
            {
                batt_opt_text _batt_m_1 = batt_m_batt_lang__loader_resolve_use_canon(arena, self->raw_mods, site, uses, u);
                if (_batt_m_1.ok) {
                    batt_text canon = _batt_m_1.value;
                    {
                        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_2 = (&(&self->prog)->modules)->list;
                        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                            batt_m_batt_lang__checker_ModuleInfo m = _batt_it_2->ptr[_batt_i_2];
                            if (batt_text_eq(m.name, canon)) {
                                _batt_mut_slice_push_m_codegen_UseMapEntry(out, (batt_m_codegen_UseMapEntry){ .alias = u.alias, .mod_idx = m.id }, __FILE__, __LINE__);
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    self->cur_uses = _batt_as_ro_slice_m_codegen_UseMapEntry(out);
}

static batt_opt_m_batt_lang__checker_ModuleId batt_m_codegen_Emitter_find_use_mod(batt_arena *, const batt_m_codegen_Emitter *self, batt_text alias) {
    {
        batt_slice_m_codegen_UseMapEntry _batt_it_0 = self->cur_uses;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_codegen_UseMapEntry u = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(u.alias, alias)) {
                return (batt_opt_m_batt_lang__checker_ModuleId){ .ok = true, .value = u.mod_idx };
            }
        }
    }
    return (batt_opt_m_batt_lang__checker_ModuleId){ .ok = false };
}

static batt_opt_m_batt_lang__checker_TypeId batt_m_codegen_Emitter_find_type_in_ids(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_slice_m_batt_lang__checker_TypeId ids, batt_text name) {
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_0 = ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_TypeId tid = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(*(&_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, tid, __FILE__, __LINE__)->name), name)) {
                return (batt_opt_m_batt_lang__checker_TypeId){ .ok = true, .value = tid };
            }
        }
    }
    return (batt_opt_m_batt_lang__checker_TypeId){ .ok = false };
}

static batt_opt_i64 batt_m_codegen_Emitter_find_effect_idx(batt_arena *, const batt_m_codegen_Emitter *self, batt_text alias) {
    {
        batt_slice_m_batt_lang__checker_EffectInfo _batt_it_0 = (&self->prog)->effects;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_EffectInfo e = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(e.alias, alias)) {
                return (batt_opt_i64){ .ok = true, .value = i };
            }
        }
    }
    return (batt_opt_i64){ .ok = false };
}

static batt_opt_m_batt_lang__checker_TypeId batt_m_codegen_Emitter_lookup_type_id(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text mod_alias, batt_text name) {
    if (!batt_text_is_empty(mod_alias)) {
        {
            batt_opt_m_batt_lang__checker_ModuleId _batt_m_0 = batt_m_codegen_Emitter_find_use_mod(arena, self, mod_alias);
            if (_batt_m_0.ok) {
                batt_m_batt_lang__checker_ModuleId mi = _batt_m_0.value;
                return batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap_get(arena, &_batt_call_fn_batt_m_batt_lang__checker_CheckedProgram_names(arena, &self->prog, mi, __FILE__, __LINE__)->pub_types, name);
            }
        }
        {
            batt_opt_i64 _batt_m_1 = batt_m_codegen_Emitter_find_effect_idx(arena, self, mod_alias);
            if (_batt_m_1.ok) {
                int64_t ei = _batt_m_1.value;
                return batt_m_codegen_Emitter_find_type_in_ids(arena, self, _batt_slice_ptr_m_batt_lang__checker_EffectInfo((&self->prog)->effects, ei, __FILE__, __LINE__)->type_ids, name);
            }
        }
        return (batt_opt_m_batt_lang__checker_TypeId){ .ok = false };
    }
    if (batt_text_eq(name, BATT_TEXT("bool"))) {
        return (batt_opt_m_batt_lang__checker_TypeId){ .ok = true, .value = batt_m_batt_lang__checker_bool_id(arena) };
    }
    if (batt_text_eq(name, BATT_TEXT("u8"))) {
        return (batt_opt_m_batt_lang__checker_TypeId){ .ok = true, .value = batt_m_batt_lang__checker_u8_id(arena) };
    }
    if (batt_text_eq(name, BATT_TEXT("i64"))) {
        return (batt_opt_m_batt_lang__checker_TypeId){ .ok = true, .value = batt_m_batt_lang__checker_i64_id(arena) };
    }
    if (batt_text_eq(name, BATT_TEXT("text"))) {
        return (batt_opt_m_batt_lang__checker_TypeId){ .ok = true, .value = batt_m_batt_lang__checker_text_id(arena) };
    }
    if (!batt_m_batt_lang__checker_ModuleId_is_none(arena, &self->cur_mod_idx)) {
        batt_opt_m_batt_lang__checker_TypeId _batt_or_2 = batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap_get(arena, &_batt_call_fn_batt_m_batt_lang__checker_CheckedProgram_names(arena, &self->prog, self->cur_mod_idx, __FILE__, __LINE__)->all_types, name);
        batt_opt_m_batt_lang__checker_TypeId _batt_orv_2;
        if (_batt_or_2.ok) {
            _batt_orv_2 = _batt_or_2;
        } else {
            _batt_orv_2 = batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap_get(arena, (&self->prog)->platform_type_names, name);
        }
        return _batt_orv_2;
    }
    batt_opt_m_batt_lang__checker_TypeId _batt_or_3 = batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap_get(arena, (&self->prog)->main_type_names, name);
    batt_opt_m_batt_lang__checker_TypeId _batt_orv_3;
    if (_batt_or_3.ok) {
        _batt_orv_3 = _batt_or_3;
    } else {
        _batt_orv_3 = batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap_get(arena, (&self->prog)->platform_type_names, name);
    }
    return _batt_orv_3;
}

static batt_opt_m_batt_lang__checker_FuncId batt_m_codegen_Emitter_find_cur_func(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text name) {
    if (!batt_m_batt_lang__checker_ModuleId_is_none(arena, &self->cur_mod_idx)) {
        return batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap_get(arena, &_batt_call_fn_batt_m_batt_lang__checker_CheckedProgram_names(arena, &self->prog, self->cur_mod_idx, __FILE__, __LINE__)->all_funcs, name);
    }
    return batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap_get(arena, (&self->prog)->main_func_names, name);
}

static batt_opt_m_batt_lang__checker_TypeId batt_m_codegen_Emitter_lookup_bound_type(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__loader_TypeParamBind b) {
    batt_text name = b.target_type.name;
    if (!batt_text_is_empty(b.target_mod)) {
        {
            batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_0 = (&(&self->prog)->modules)->list;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_batt_lang__checker_ModuleInfo m = _batt_it_0->ptr[_batt_i_0];
                if (batt_text_eq(m.name, b.target_mod)) {
                    if (b.is_own) {
                        return batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap_get(arena, &_batt_call_fn_batt_m_batt_lang__checker_CheckedProgram_names(arena, &self->prog, m.id, __FILE__, __LINE__)->all_types, name);
                    }
                    return batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap_get(arena, &_batt_call_fn_batt_m_batt_lang__checker_CheckedProgram_names(arena, &self->prog, m.id, __FILE__, __LINE__)->pub_types, name);
                }
            }
        }
        return (batt_opt_m_batt_lang__checker_TypeId){ .ok = false };
    }
    if (b.is_own) {
        return batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap_get(arena, (&self->prog)->main_type_names, name);
    }
    if (batt_text_eq(name, BATT_TEXT("bool"))) {
        return (batt_opt_m_batt_lang__checker_TypeId){ .ok = true, .value = batt_m_batt_lang__checker_bool_id(arena) };
    }
    if (batt_text_eq(name, BATT_TEXT("u8"))) {
        return (batt_opt_m_batt_lang__checker_TypeId){ .ok = true, .value = batt_m_batt_lang__checker_u8_id(arena) };
    }
    if (batt_text_eq(name, BATT_TEXT("i64"))) {
        return (batt_opt_m_batt_lang__checker_TypeId){ .ok = true, .value = batt_m_batt_lang__checker_i64_id(arena) };
    }
    if (batt_text_eq(name, BATT_TEXT("text"))) {
        return (batt_opt_m_batt_lang__checker_TypeId){ .ok = true, .value = batt_m_batt_lang__checker_text_id(arena) };
    }
    return batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap_get(arena, (&self->prog)->platform_type_names, name);
}

static batt_m_batt_lang__checker_Type batt_m_codegen_Emitter_resolve_type_expr(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_TypeExpr te) {
    if (batt_text_is_empty(te.module_name) && !batt_m_batt_lang__checker_ModuleId_is_none(arena, &self->cur_mod_idx)) {
        batt_slice_m_batt_lang__loader_TypeParamBind binds = (&_batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &(&self->prog)->modules, self->cur_mod_idx, __FILE__, __LINE__)->mod_ast)->type_binds;
        {
            batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_0 = binds;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_batt_lang__loader_TypeParamBind b = _batt_it_0->ptr[_batt_i_0];
                if (batt_text_eq(b.param_name, te.name)) {
                    batt_opt_m_batt_lang__checker_TypeId _batt_m_1 = batt_m_codegen_Emitter_lookup_bound_type(arena, self, b);
                    if (!_batt_m_1.ok) {
                        return ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void });
                    }
                    batt_m_batt_lang__checker_TypeId tid = _batt_m_1.value;
                    batt_m_batt_lang__checker_Type t = _batt_call_fn_batt_m_batt_lang__checker_written_type(arena, te, tid, __FILE__, __LINE__);
                    if (batt_m_batt_lang__checker_Type_is_ref(arena, &t)) {
                        return t;
                    }
                    return _batt_call_fn_batt_m_batt_lang__checker_written_type(arena, b.target_type, tid, __FILE__, __LINE__);
                }
            }
        }
    }
    batt_opt_m_batt_lang__checker_TypeId _batt_m_2 = batt_m_codegen_Emitter_lookup_type_id(arena, self, te.module_name, te.name);
    if (!_batt_m_2.ok) {
        return ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void });
    }
    batt_m_batt_lang__checker_TypeId tid = _batt_m_2.value;
    return _batt_call_fn_batt_m_batt_lang__checker_written_type(arena, te, tid, __FILE__, __LINE__);
}

static batt_m_batt_lang__checker_Expected batt_m_codegen_Emitter_expected_by(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_OptTypeExpr typ) {
    {
        batt_m_batt_lang__ast_OptTypeExpr _batt_m_0 = typ;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__ast_OptTypeExpr_tag_None: {
            return ((batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Any });
        }
        case batt_m_batt_lang__ast_OptTypeExpr_tag_Some: {
            batt_m_batt_lang__ast_TypeExpr te = _batt_m_0.data.Some;
            return (batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Of, .data = { .Of = batt_m_codegen_Emitter_resolve_type_expr(arena, self, te) } };
        }
        }
    }
}

static batt_text batt_m_codegen_fn_type_helper_key(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_Type t) {
    batt_text sk = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__)->slice_key;
    if (batt_m_batt_lang__checker_Type_is_slice(arena, &t)) {
        if (batt_m_batt_lang__checker_Type_is_mut(arena, &t)) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mslice_"), sk }, 2);
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("slice_"), sk }, 2);
    }
    if (batt_m_batt_lang__checker_Type_is_ptr(arena, &t)) {
        if (batt_m_batt_lang__checker_Type_is_mut(arena, &t)) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mptr_"), sk }, 2);
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("ptr_"), sk }, 2);
    }
    return sk;
}

static batt_m_util__diag_Pos batt_m_codegen_fn_no_pos(batt_arena *) {
    return (batt_m_util__diag_Pos){ .file = BATT_TEXT(""), .line = INT64_C(0), .col = INT64_C(0) };
}

static void batt_m_codegen_Emitter_mark_pos(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__diag_Pos pos) {
    batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, pos.file, pos.line);
}

static void batt_m_codegen_Emitter_flush_pre_stmts(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b) {
    if (batt_m_util__strbuf_StrBuf_len(arena, self->pre_stmts) == INT64_C(0)) {
        return;
    }
    batt_text code = batt_m_util__strbuf_StrBuf_to_text(arena, self->pre_stmts);
    self->pre_stmts = batt_m_util__strbuf_make(arena);
    if (!self->emit_lines) {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, code);
        return;
    }
    int64_t start = INT64_C(0);
    while (start < batt_text_len(code)) {
        int64_t end = batt_text_len(code);
        {
            batt_opt_i64 _batt_m_0 = batt_text_index_byte(batt_text_sub(code, start, false, INT64_C(0)), (uint8_t)10);
            if (_batt_m_0.ok) {
                int64_t off = _batt_m_0.value;
                end = batt_add_i64(batt_add_i64(start, off), INT64_C(1));
            }
        }
        if (batt_text_byte(code, start) != (uint8_t)35) {
            batt_m_codegen_Emitter_mark_pos(arena, self, b, self->cur_pos);
        }
        batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_sub(code, start, true, end));
        start = end;
    }
    batt_m_codegen_Emitter_mark_pos(arena, self, b, self->cur_pos);
}

static batt_text batt_m_codegen_Emitter_register_opt_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t) {
    batt_text key = batt_m_codegen_fn_type_helper_key(arena, (&self->prog)->types, t);
    if (!batt_m_batt_lang__checker_Type_is_ref(arena, &t)) {
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_opt_"), key }, 2);
    }
    {
        batt_mut_slice_m_codegen_HelperEntry _batt_it_0 = self->opt_helpers;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_codegen_HelperEntry h = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(h.key, key)) {
                return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_opt_"), key }, 2);
            }
        }
    }
    if ((int64_t)(*(&self->opt_helpers))->len == (int64_t)(*(&self->opt_helpers))->cap) {
        batt_mut_slice_m_codegen_HelperEntry next = _batt_new_slice_cap_m_codegen_HelperEntry(arena, batt_mul_i64((int64_t)(*(&self->opt_helpers))->cap, INT64_C(2)), __FILE__, __LINE__);
        {
            batt_mut_slice_m_codegen_HelperEntry _batt_it_1 = self->opt_helpers;
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                batt_m_codegen_HelperEntry prev = _batt_it_1->ptr[_batt_i_1];
                _batt_mut_slice_push_m_codegen_HelperEntry(next, prev, __FILE__, __LINE__);
            }
        }
        self->opt_helpers = next;
    }
    _batt_mut_slice_push_m_codegen_HelperEntry(*(&self->opt_helpers), (batt_m_codegen_HelperEntry){ .key = key, .typ = t }, __FILE__, __LINE__);
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_opt_"), key }, 2);
}

static void batt_m_codegen_Emitter_emit_opt_helpers(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b) {
    if ((*(&self->opt_helpers))->len == 0) {
        return;
    }
    {
        batt_slice_m_codegen_HelperEntry _batt_it_0 = self->opt_helpers;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_codegen_HelperEntry h = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_fn_emit_opt_typedef(arena, b, (&self->prog)->types, h.typ);
        }
    }
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
}

static void batt_m_codegen_Emitter_use_local_slice_op(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text macro_name, batt_m_batt_lang__checker_TypeId tid) {
    bool is_local = false;
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_0 = self->local_type_ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_TypeId ltid = _batt_it_0->ptr[_batt_i_0];
            if (batt_m_batt_lang__checker_TypeId_eq(arena, &ltid, tid)) {
                is_local = true;
                break;
            }
        }
    }
    if (!is_local) {
        return;
    }
    {
        batt_mut_slice_m_codegen_LocalSliceOp _batt_it_1 = self->local_slice_ops;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_codegen_LocalSliceOp e = _batt_it_1->ptr[_batt_i_1];
            if (batt_m_batt_lang__checker_TypeId_eq(arena, &e.type_id, tid) && batt_text_eq(e.macro_name, macro_name)) {
                return;
            }
        }
    }
    if ((int64_t)(*(&self->local_slice_ops))->len == (int64_t)(*(&self->local_slice_ops))->cap) {
        batt_mut_slice_m_codegen_LocalSliceOp next = _batt_new_slice_cap_m_codegen_LocalSliceOp(arena, batt_mul_i64((int64_t)(*(&self->local_slice_ops))->cap, INT64_C(2)), __FILE__, __LINE__);
        {
            batt_mut_slice_m_codegen_LocalSliceOp _batt_it_2 = self->local_slice_ops;
            for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                batt_m_codegen_LocalSliceOp prev = _batt_it_2->ptr[_batt_i_2];
                _batt_mut_slice_push_m_codegen_LocalSliceOp(next, prev, __FILE__, __LINE__);
            }
        }
        self->local_slice_ops = next;
    }
    _batt_mut_slice_push_m_codegen_LocalSliceOp(*(&self->local_slice_ops), (batt_m_codegen_LocalSliceOp){ .macro_name = macro_name, .type_id = tid }, __FILE__, __LINE__);
}

static void batt_m_codegen_Emitter_emit_local_slice_ops(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b) {
    if ((*(&self->local_slice_ops))->len == 0) {
        return;
    }
    {
        batt_slice_m_codegen_LocalSliceOp _batt_it_0 = self->local_slice_ops;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_codegen_LocalSliceOp e = _batt_it_0->ptr[_batt_i_0];
            batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, e.type_id, __FILE__, __LINE__);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ e.macro_name, BATT_TEXT("("), nt.slice_key, BATT_TEXT(", "), nt.cname, BATT_TEXT(")") }, 6));
        }
    }
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
}

static bool batt_m_codegen_fn_i64_list_contains(batt_arena *arena, const batt_m_util__chunk_chain__T_i64_ChunkChain *xs, int64_t target) {
    batt_opt_ptr_m_util__chunk_chain__T_i64_Chunk _batt_m_0 = batt_m_util__chunk_chain__T_i64_ChunkChain_first_chunk(arena, xs);
    if (!_batt_m_0.ok) {
        return false;
    }
    const batt_m_util__chunk_chain__T_i64_Chunk *cur = _batt_m_0.value;
    while (true) {
        {
            batt_slice_i64 _batt_it_1 = batt_m_util__chunk_chain__T_i64_Chunk_as_slice(arena, cur);
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                int64_t v = _batt_it_1->ptr[_batt_i_1];
                if (v == target) {
                    return true;
                }
            }
        }
        batt_opt_ptr_m_util__chunk_chain__T_i64_Chunk _batt_m_2 = batt_m_util__chunk_chain__T_i64_Chunk_next(arena, cur);
        if (!_batt_m_2.ok) {
            return false;
        }
        const batt_m_util__chunk_chain__T_i64_Chunk *nxt = _batt_m_2.value;
        cur = nxt;
    }
    return false;
}

static bool batt_m_codegen_fn_func_list_contains(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain *xs, batt_m_batt_lang__checker_FuncId target) {
    batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk _batt_m_0 = batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_first_chunk(arena, xs);
    if (!_batt_m_0.ok) {
        return false;
    }
    const batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk *cur = _batt_m_0.value;
    while (true) {
        {
            batt_slice_m_batt_lang__checker_FuncId _batt_it_1 = batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk_as_slice(arena, cur);
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                batt_m_batt_lang__checker_FuncId v = _batt_it_1->ptr[_batt_i_1];
                if (batt_m_batt_lang__checker_FuncId_eq(arena, &v, target)) {
                    return true;
                }
            }
        }
        batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk _batt_m_2 = batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk_next(arena, cur);
        if (!_batt_m_2.ok) {
            return false;
        }
        const batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk *nxt = _batt_m_2.value;
        cur = nxt;
    }
    return false;
}

static batt_text batt_m_codegen_Emitter_register_embed_helper(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t asset_idx) {
    if (batt_m_codegen_fn_i64_list_contains(arena, self->embed_helpers, asset_idx)) {
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_embed_"), batt_i64_to_text(arena, asset_idx) }, 2);
    }
    batt_m_util__chunk_chain__T_i64_ChunkChain_push(arena, self->embed_helpers, asset_idx);
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_embed_"), batt_i64_to_text(arena, asset_idx) }, 2);
}

static batt_text batt_m_codegen_Emitter_register_embed_bytes_helper(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t asset_idx) {
    batt_m_codegen_Emitter_register_embed_helper(arena, self, asset_idx);
    if (batt_m_codegen_fn_i64_list_contains(arena, self->embed_bytes_helpers, asset_idx)) {
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("&_batt_embed_hdr_"), batt_i64_to_text(arena, asset_idx) }, 2);
    }
    batt_m_util__chunk_chain__T_i64_ChunkChain_push(arena, self->embed_bytes_helpers, asset_idx);
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("&_batt_embed_hdr_"), batt_i64_to_text(arena, asset_idx) }, 2);
}

static void batt_m_codegen_Emitter_emit_embed_helpers(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b) {
    batt_slice_i64 helpers = batt_m_util__chunk_chain__T_i64_ChunkChain_to_slice(arena, self->embed_helpers);
    if (helpers->len == 0) {
        return;
    }
    batt_slice_i64 bytes_helpers = batt_m_util__chunk_chain__T_i64_ChunkChain_to_slice(arena, self->embed_bytes_helpers);
    {
        batt_slice_i64 _batt_it_0 = helpers;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t idx = _batt_it_0->ptr[_batt_i_0];
            bool is_bytes = false;
            {
                batt_slice_i64 _batt_it_1 = bytes_helpers;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    int64_t bidx = _batt_it_1->ptr[_batt_i_1];
                    if (bidx == idx) {
                        is_bytes = true;
                        break;
                    }
                }
            }
            batt_text bundle_name = _batt_slice_ptr_m_batt_lang__loader_EmbedAsset((&self->prog)->embeds, idx, __FILE__, __LINE__)->bundle_name;
            if (is_bytes) {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                    BATT_TEXT("static uint8_t _batt_embed_"),
                    batt_i64_to_text(arena, idx),
                    BATT_TEXT(
                        "[] = {\n"
                        "#embed \"embeds/"
                    ),
                    bundle_name,
                    BATT_TEXT(
                        "\"\n"
                        "};\n"
                        "static const batt_slice_hdr_u8 _batt_embed_hdr_"
                    ),
                    batt_i64_to_text(arena, idx),
                    BATT_TEXT(" = { .ptr = _batt_embed_"),
                    batt_i64_to_text(arena, idx),
                    BATT_TEXT(", .len = sizeof(_batt_embed_"),
                    batt_i64_to_text(arena, idx),
                    BATT_TEXT("), .cap = sizeof(_batt_embed_"),
                    batt_i64_to_text(arena, idx),
                    BATT_TEXT(") };"),
                }, 13));
            } else {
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
    }
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
}

static batt_text batt_m_codegen_Emitter_register_new_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t) {
    batt_text key = batt_m_codegen_fn_type_helper_key(arena, (&self->prog)->types, t);
    {
        batt_mut_slice_m_codegen_HelperEntry _batt_it_0 = self->new_helpers;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_codegen_HelperEntry h = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(h.key, key)) {
                return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_"), key }, 2);
            }
        }
    }
    if ((int64_t)(*(&self->new_helpers))->len == (int64_t)(*(&self->new_helpers))->cap) {
        batt_mut_slice_m_codegen_HelperEntry next = _batt_new_slice_cap_m_codegen_HelperEntry(arena, batt_mul_i64((int64_t)(*(&self->new_helpers))->cap, INT64_C(2)), __FILE__, __LINE__);
        {
            batt_mut_slice_m_codegen_HelperEntry _batt_it_1 = self->new_helpers;
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                batt_m_codegen_HelperEntry prev = _batt_it_1->ptr[_batt_i_1];
                _batt_mut_slice_push_m_codegen_HelperEntry(next, prev, __FILE__, __LINE__);
            }
        }
        self->new_helpers = next;
    }
    _batt_mut_slice_push_m_codegen_HelperEntry(*(&self->new_helpers), (batt_m_codegen_HelperEntry){ .key = key, .typ = t }, __FILE__, __LINE__);
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_"), key }, 2);
}

static bool batt_m_codegen_Emitter_is_opaque_elsewhere(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t) {
    if (!batt_m_batt_lang__checker_Type_is_ptr(arena, &t) || batt_m_batt_lang__checker_Type_is_void(arena, &t)) {
        return false;
    }
    batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__);
    return (_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__)->is_opaque && !batt_m_codegen_fn_contains_type(arena, self->local_type_ids, u));
}

static bool batt_m_codegen_Emitter_is_external_opaque_ptr(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t) {
    if (!batt_m_batt_lang__checker_Type_is_ptr(arena, &t) || batt_m_batt_lang__checker_Type_is_void(arena, &t)) {
        return false;
    }
    batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__), __FILE__, __LINE__);
    return (nt.is_opaque && (!batt_text_is_empty(*(&self->header_name)) || !batt_m_codegen_Emitter_is_own_type(arena, self, nt)));
}

static bool batt_m_codegen_Emitter_is_external_sealed(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_NamedType nt) {
    return (nt.is_sealed && !batt_m_codegen_Emitter_is_own_type(arena, self, nt));
}

static bool batt_m_codegen_Emitter_is_own_type(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_NamedType nt) {
    return (!batt_m_batt_lang__checker_ModuleId_is_none(arena, &self->cur_mod_idx) && batt_text_eq(*(&_batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &(&self->prog)->modules, self->cur_mod_idx, __FILE__, __LINE__)->name), nt.module_name));
}

static batt_m_codegen_KeepKind batt_m_codegen_Emitter_keep_kind(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t) {
    if (batt_m_batt_lang__checker_Type_is_ref(arena, &t)) {
        return ((batt_m_codegen_KeepKind){ .tag = batt_m_codegen_KeepKind_tag_Helper });
    }
    if (batt_m_batt_lang__checker_Type_is_void(arena, &t)) {
        return ((batt_m_codegen_KeepKind){ .tag = batt_m_codegen_KeepKind_tag_Plain });
    }
    batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__), __FILE__, __LINE__);
    if (nt.kind == batt_m_batt_lang__checker_TypeKind_Text) {
        return ((batt_m_codegen_KeepKind){ .tag = batt_m_codegen_KeepKind_tag_Text });
    }
    if (nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) {
        {
            batt_slice_m_batt_lang__checker_FieldInfo _batt_it_0 = nt.fields;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_batt_lang__checker_FieldInfo f = _batt_it_0->ptr[_batt_i_0];
                if (!batt_m_codegen_Emitter_is_keep_plain(arena, self, f.typ)) {
                    return ((batt_m_codegen_KeepKind){ .tag = batt_m_codegen_KeepKind_tag_Helper });
                }
            }
        }
    } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
        {
            batt_slice_m_batt_lang__checker_VariantInfo _batt_it_1 = nt.variants;
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                batt_m_batt_lang__checker_VariantInfo v = _batt_it_1->ptr[_batt_i_1];
                if (v.has_payload && !batt_m_codegen_Emitter_is_keep_plain(arena, self, v.payload)) {
                    return ((batt_m_codegen_KeepKind){ .tag = batt_m_codegen_KeepKind_tag_Helper });
                }
            }
        }
    }
    return ((batt_m_codegen_KeepKind){ .tag = batt_m_codegen_KeepKind_tag_Plain });
}

static bool batt_m_codegen_Emitter_is_keep_plain(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t) {
    {
        batt_m_codegen_KeepKind _batt_m_0 = batt_m_codegen_Emitter_keep_kind(arena, self, t);
        if (_batt_m_0.tag == batt_m_codegen_KeepKind_tag_Plain) {
            return true;
        }
    }
    return false;
}

static void batt_m_codegen_Emitter_ensure_keep_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t) {
    batt_m_codegen_KeepKind _batt_m_0 = batt_m_codegen_Emitter_keep_kind(arena, self, t);
    if (_batt_m_0.tag != batt_m_codegen_KeepKind_tag_Helper) {
        return;
    }
    batt_text key = batt_m_codegen_fn_type_helper_key(arena, (&self->prog)->types, t);
    {
        batt_mut_slice_m_codegen_HelperEntry _batt_it_1 = self->keep_helpers;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_codegen_HelperEntry h = _batt_it_1->ptr[_batt_i_1];
            if (batt_text_eq(h.key, key)) {
                return;
            }
        }
    }
    if ((int64_t)(*(&self->keep_helpers))->len == (int64_t)(*(&self->keep_helpers))->cap) {
        batt_mut_slice_m_codegen_HelperEntry next = _batt_new_slice_cap_m_codegen_HelperEntry(arena, batt_mul_i64((int64_t)(*(&self->keep_helpers))->cap, INT64_C(2)), __FILE__, __LINE__);
        {
            batt_mut_slice_m_codegen_HelperEntry _batt_it_2 = self->keep_helpers;
            for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                batt_m_codegen_HelperEntry prev = _batt_it_2->ptr[_batt_i_2];
                _batt_mut_slice_push_m_codegen_HelperEntry(next, prev, __FILE__, __LINE__);
            }
        }
        self->keep_helpers = next;
    }
    _batt_mut_slice_push_m_codegen_HelperEntry(*(&self->keep_helpers), (batt_m_codegen_HelperEntry){ .key = key, .typ = t }, __FILE__, __LINE__);
    if (batt_m_batt_lang__checker_Type_is_ref(arena, &t)) {
        if (!batt_m_codegen_Emitter_is_opaque_elsewhere(arena, self, t)) {
            batt_m_codegen_Emitter_ensure_keep_helper(arena, self, _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__));
        }
        return;
    }
    batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_3 = nt.fields;
        for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
            batt_m_batt_lang__checker_FieldInfo f = _batt_it_3->ptr[_batt_i_3];
            batt_m_codegen_Emitter_ensure_keep_helper(arena, self, f.typ);
        }
    }
    {
        batt_slice_m_batt_lang__checker_VariantInfo _batt_it_4 = nt.variants;
        for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
            batt_m_batt_lang__checker_VariantInfo v = _batt_it_4->ptr[_batt_i_4];
            if (v.has_payload) {
                batt_m_codegen_Emitter_ensure_keep_helper(arena, self, v.payload);
            }
        }
    }
}

static batt_text batt_m_codegen_Emitter_emit_keep(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t, batt_text code) {
    {
        batt_m_codegen_KeepKind _batt_m_0 = batt_m_codegen_Emitter_keep_kind(arena, self, t);
        switch (_batt_m_0.tag) {
        case batt_m_codegen_KeepKind_tag_Plain: {
            return code;
        }
        case batt_m_codegen_KeepKind_tag_Text: {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_keep_root_text(arena, "), code, BATT_TEXT(")") }, 3);
        }
        case batt_m_codegen_KeepKind_tag_Helper: {
            break;
        }
        }
    }
    batt_m_codegen_Emitter_ensure_keep_helper(arena, self, t);
    batt_text key = batt_m_codegen_fn_type_helper_key(arena, (&self->prog)->types, t);
    batt_text call = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_keep_root_"), key, BATT_TEXT("(arena, "), code, BATT_TEXT(")") }, 5);
    {
        batt_mut_slice_m_codegen_HelperEntry _batt_it_1 = self->keep_roots;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_codegen_HelperEntry h = _batt_it_1->ptr[_batt_i_1];
            if (batt_text_eq(h.key, key)) {
                return call;
            }
        }
    }
    if ((int64_t)(*(&self->keep_roots))->len == (int64_t)(*(&self->keep_roots))->cap) {
        batt_mut_slice_m_codegen_HelperEntry next = _batt_new_slice_cap_m_codegen_HelperEntry(arena, batt_mul_i64((int64_t)(*(&self->keep_roots))->cap, INT64_C(2)), __FILE__, __LINE__);
        {
            batt_mut_slice_m_codegen_HelperEntry _batt_it_2 = self->keep_roots;
            for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                batt_m_codegen_HelperEntry prev = _batt_it_2->ptr[_batt_i_2];
                _batt_mut_slice_push_m_codegen_HelperEntry(next, prev, __FILE__, __LINE__);
            }
        }
        self->keep_roots = next;
    }
    _batt_mut_slice_push_m_codegen_HelperEntry(*(&self->keep_roots), (batt_m_codegen_HelperEntry){ .key = key, .typ = t }, __FILE__, __LINE__);
    return call;
}

static batt_text batt_m_codegen_Emitter_keep_scan_stmt(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t, batt_text code) {
    {
        batt_m_codegen_KeepKind _batt_m_0 = batt_m_codegen_Emitter_keep_kind(arena, self, t);
        if (_batt_m_0.tag == batt_m_codegen_KeepKind_tag_Text) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_keep_note_text(arena, plan, "), code, BATT_TEXT(");") }, 3);
        }
    }
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_keep_scan_"), batt_m_codegen_fn_type_helper_key(arena, (&self->prog)->types, t), BATT_TEXT("(arena, plan, map, "), code, BATT_TEXT(");") }, 5);
}

static batt_text batt_m_codegen_Emitter_keep_write_expr(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t, batt_text code) {
    {
        batt_m_codegen_KeepKind _batt_m_0 = batt_m_codegen_Emitter_keep_kind(arena, self, t);
        switch (_batt_m_0.tag) {
        case batt_m_codegen_KeepKind_tag_Plain: {
            return code;
        }
        case batt_m_codegen_KeepKind_tag_Text: {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_keep_text(plan, "), code, BATT_TEXT(")") }, 3);
        }
        case batt_m_codegen_KeepKind_tag_Helper: {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_keep_"), batt_m_codegen_fn_type_helper_key(arena, (&self->prog)->types, t), BATT_TEXT("(plan, map, "), code, BATT_TEXT(")") }, 5);
        }
        }
    }
}

static batt_text batt_m_codegen_Emitter_keep_map_param(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t) {
    batt_text unused = BATT_TEXT("batt_keep_map *");
    batt_text used = BATT_TEXT("batt_keep_map *map");
    if (batt_m_codegen_Emitter_is_opaque_elsewhere(arena, self, t)) {
        return used;
    }
    if (batt_m_batt_lang__checker_Type_is_ref(arena, &t)) {
        if (batt_m_codegen_Emitter_is_keep_plain(arena, self, _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__))) {
            return unused;
        }
        return used;
    }
    batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_0 = nt.fields;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_FieldInfo f = _batt_it_0->ptr[_batt_i_0];
            {
                batt_m_codegen_KeepKind _batt_m_1 = batt_m_codegen_Emitter_keep_kind(arena, self, f.typ);
                if (_batt_m_1.tag == batt_m_codegen_KeepKind_tag_Helper) {
                    return used;
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_VariantInfo _batt_it_2 = nt.variants;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__checker_VariantInfo v = _batt_it_2->ptr[_batt_i_2];
            if (v.has_payload) {
                {
                    batt_m_codegen_KeepKind _batt_m_3 = batt_m_codegen_Emitter_keep_kind(arena, self, v.payload);
                    if (_batt_m_3.tag == batt_m_codegen_KeepKind_tag_Helper) {
                        return used;
                    }
                }
            }
        }
    }
    return unused;
}

static void batt_m_codegen_Emitter_emit_keep_ptr_scan(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_Type t) {
    batt_m_batt_lang__checker_Type elem_t = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__);
    batt_text elem_ct = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, elem_t);
    if (batt_m_codegen_Emitter_is_keep_plain(arena, self, elem_t)) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
            BATT_TEXT(
                "    if (!batt_arena_in_active_lane(arena, val)) { return; }\n"
                "    batt_keep_note_bytes(arena, plan, val, sizeof("
            ),
            elem_ct,
            BATT_TEXT("), sizeof("),
            elem_ct,
            BATT_TEXT("), alignof("),
            elem_ct,
            BATT_TEXT("));"),
        }, 7));
        return;
    }
    batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT(
            "    if (!batt_arena_in_active_lane(arena, val)) { return; }\n"
            "    if (!batt_keep_scan_once(arena, map, val, batt_keep_ptr_tag("
        ),
        batt_i64_to_text(arena, u.index),
        BATT_TEXT(
            "))) { return; }\n"
            "    batt_keep_note(arena, plan, val, sizeof("
        ),
        elem_ct,
        BATT_TEXT("), alignof("),
        elem_ct,
        BATT_TEXT(
            "));\n"
            "    "
        ),
        batt_m_codegen_Emitter_keep_scan_stmt(arena, self, elem_t, BATT_TEXT("*val")),
    }, 8));
}

static void batt_m_codegen_Emitter_emit_keep_ptr_write(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_Type t) {
    batt_m_batt_lang__checker_Type elem_t = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__);
    batt_text elem_ct = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, elem_t);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT("    "),
        elem_ct,
        BATT_TEXT(" *p = ("),
        elem_ct,
        BATT_TEXT(
            " *)batt_keep_addr(plan, val);\n"
            "    if (p == nullptr) { return val; }"
        ),
    }, 5));
    if (!batt_m_codegen_Emitter_is_keep_plain(arena, self, elem_t)) {
        batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__);
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    if (batt_keep_write_once(map, val, batt_keep_ptr_tag("), batt_i64_to_text(arena, u.index), BATT_TEXT("))) { *p = "), batt_m_codegen_Emitter_keep_write_expr(arena, self, elem_t, BATT_TEXT("*val")), BATT_TEXT("; }") }, 5));
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return p;"));
}

static void batt_m_codegen_Emitter_emit_keep_slice_scan(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_Type t) {
    batt_m_batt_lang__checker_Type elem_t = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__);
    batt_text elem_ct = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, elem_t);
    batt_text hdr_ct = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_slice_hdr_"), _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__)->slice_key }, 2);
    bool plain = batt_m_codegen_Emitter_is_keep_plain(arena, self, elem_t);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (!batt_arena_in_active_lane(arena, val)) { return; }"));
    if (!plain) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (!batt_keep_scan_once(arena, map, val, 0)) { return; }"));
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT("    batt_keep_note(arena, plan, val, sizeof("),
        hdr_ct,
        BATT_TEXT("), alignof("),
        hdr_ct,
        BATT_TEXT(
            "));\n"
            "    if (val->cap == 0 || !batt_arena_in_active_lane(arena, val->ptr)) { return; }"
        ),
    }, 5));
    if (plain) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    batt_keep_note_bytes(arena, plan, val->ptr, val->len * sizeof("), elem_ct, BATT_TEXT("), val->cap * sizeof("), elem_ct, BATT_TEXT("), alignof("), elem_ct, BATT_TEXT("));") }, 7));
        return;
    }
    batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT("    batt_keep_note(arena, plan, val->ptr, val->cap * sizeof("),
        elem_ct,
        BATT_TEXT("), alignof("),
        elem_ct,
        BATT_TEXT(
            "));\n"
            "    if (!batt_keep_scan_once(arena, map, val->ptr, batt_keep_elems_tag("
        ),
        batt_i64_to_text(arena, u.index),
        BATT_TEXT(
            ", val->len))) { return; }\n"
            "    for (size_t i = 0; i < val->len; i++) {\n"
            "        "
        ),
        batt_m_codegen_Emitter_keep_scan_stmt(arena, self, elem_t, BATT_TEXT("val->ptr[i]")),
        BATT_TEXT(
            "\n"
            "    }"
        ),
    }, 9));
}

static void batt_m_codegen_Emitter_emit_keep_slice_write(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_Type t) {
    batt_m_batt_lang__checker_Type elem_t = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__);
    batt_text elem_ct = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, elem_t);
    batt_text hdr_ct = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_slice_hdr_"), _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__)->slice_key }, 2);
    bool plain = batt_m_codegen_Emitter_is_keep_plain(arena, self, elem_t);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT("    "),
        hdr_ct,
        BATT_TEXT(" *h = ("),
        hdr_ct,
        BATT_TEXT(
            " *)batt_keep_addr(plan, val);\n"
            "    if (h == nullptr) { return val; }"
        ),
    }, 5));
    if (!plain) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    if (!batt_keep_write_once(map, val, 0)) { return h; }"));
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT(
            "    if (val->cap == 0) {\n"
            "        *h = ("
        ),
        hdr_ct,
        BATT_TEXT(
            "){ .ptr = nullptr, .len = 0, .cap = 0 };\n"
            "        return h;\n"
            "    }\n"
            "    "
        ),
        elem_ct,
        BATT_TEXT(" *p = ("),
        elem_ct,
        BATT_TEXT(
            " *)batt_keep_addr(plan, val->ptr);\n"
            "    *h = ("
        ),
        hdr_ct,
        BATT_TEXT("){ .ptr = p == nullptr ? val->ptr : p, .len = val->len, .cap = val->cap };"),
    }, 9));
    if (!plain) {
        batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__);
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
            BATT_TEXT("    if (p == nullptr || !batt_keep_write_once(map, val->ptr, batt_keep_elems_tag("),
            batt_i64_to_text(arena, u.index),
            BATT_TEXT(
                ", val->len))) { return h; }\n"
                "    for (size_t i = 0; i < val->len; i++) {\n"
                "        p[i] = "
            ),
            batt_m_codegen_Emitter_keep_write_expr(arena, self, elem_t, BATT_TEXT("val->ptr[i]")),
            BATT_TEXT(
                ";\n"
                "    }"
            ),
        }, 5));
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return h;"));
}

static void batt_m_codegen_Emitter_emit_keep_variants(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt, batt_slice_text stmts) {
    int64_t i = INT64_C(0);
    if ((int64_t)stmts->len > INT64_C(1)) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    switch (val.tag) {"));
    }
    {
        batt_slice_m_batt_lang__checker_VariantInfo _batt_it_0 = nt.variants;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_VariantInfo v = _batt_it_0->ptr[_batt_i_0];
            if (v.has_payload && !batt_m_codegen_Emitter_is_keep_plain(arena, self, v.payload)) {
                batt_text tag = batt_text_join(arena, (const batt_text[]){ nt.cname, BATT_TEXT("_tag_"), v.name }, 3);
                if ((int64_t)stmts->len == INT64_C(1)) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    if (val.tag == "), tag, BATT_TEXT(") { "), _batt_slice_get_text(stmts, INT64_C(0), __FILE__, __LINE__), BATT_TEXT(" }") }, 5));
                } else {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        BATT_TEXT("    case "),
                        tag,
                        BATT_TEXT(
                            ":\n"
                            "        "
                        ),
                        _batt_slice_get_text(stmts, i, __FILE__, __LINE__),
                        BATT_TEXT(
                            "\n"
                            "        break;"
                        ),
                    }, 5));
                }
                i = batt_add_i64(i, INT64_C(1));
            }
        }
    }
    if ((int64_t)stmts->len > INT64_C(1)) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(
            "    default: break;\n"
            "    }"
        ));
    }
}

static void batt_m_codegen_Emitter_emit_keep_value_scan(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt) {
    batt_mut_slice_text stmts = _batt_new_slice_cap_text(arena, (int64_t)nt.variants->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_0 = nt.fields;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_FieldInfo f = _batt_it_0->ptr[_batt_i_0];
            if (!batt_m_codegen_Emitter_is_keep_plain(arena, self, f.typ)) {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), batt_m_codegen_Emitter_keep_scan_stmt(arena, self, f.typ, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("val."), batt_m_codegen_fn_c_name(arena, f.name) }, 2)) }, 2));
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_VariantInfo _batt_it_1 = nt.variants;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_VariantInfo v = _batt_it_1->ptr[_batt_i_1];
            if (v.has_payload && !batt_m_codegen_Emitter_is_keep_plain(arena, self, v.payload)) {
                _batt_mut_slice_push_text(stmts, batt_m_codegen_Emitter_keep_scan_stmt(arena, self, v.payload, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("val.data."), batt_m_codegen_fn_c_name(arena, v.name) }, 2)), __FILE__, __LINE__);
            }
        }
    }
    batt_m_codegen_Emitter_emit_keep_variants(arena, self, b, nt, _batt_as_ro_slice_text(stmts));
}

static void batt_m_codegen_Emitter_emit_keep_value_write(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt) {
    batt_mut_slice_text stmts = _batt_new_slice_cap_text(arena, (int64_t)nt.variants->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_0 = nt.fields;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_FieldInfo f = _batt_it_0->ptr[_batt_i_0];
            if (!batt_m_codegen_Emitter_is_keep_plain(arena, self, f.typ)) {
                batt_text place = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("val."), batt_m_codegen_fn_c_name(arena, f.name) }, 2);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), place, BATT_TEXT(" = "), batt_m_codegen_Emitter_keep_write_expr(arena, self, f.typ, place), BATT_TEXT(";") }, 5));
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_VariantInfo _batt_it_1 = nt.variants;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_VariantInfo v = _batt_it_1->ptr[_batt_i_1];
            if (v.has_payload && !batt_m_codegen_Emitter_is_keep_plain(arena, self, v.payload)) {
                batt_text place = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("val.data."), batt_m_codegen_fn_c_name(arena, v.name) }, 2);
                _batt_mut_slice_push_text(stmts, batt_text_join(arena, (const batt_text[]){ place, BATT_TEXT(" = "), batt_m_codegen_Emitter_keep_write_expr(arena, self, v.payload, place), BATT_TEXT(";") }, 4), __FILE__, __LINE__);
            }
        }
    }
    batt_m_codegen_Emitter_emit_keep_variants(arena, self, b, nt, _batt_as_ro_slice_text(stmts));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    return val;"));
}

static void batt_m_codegen_Emitter_emit_keep_helper(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_codegen_HelperEntry h) {
    batt_m_batt_lang__checker_Type t = h.typ;
    batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, t);
    batt_text val = batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val"));
    batt_text map = batt_m_codegen_Emitter_keep_map_param(arena, self, t);
    bool external = batt_m_codegen_Emitter_is_opaque_elsewhere(arena, self, t);
    batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__), __FILE__, __LINE__);
    batt_text access = BATT_TEXT("ro");
    if (batt_m_batt_lang__checker_Type_is_mut(arena, &t)) {
        access = BATT_TEXT("mut");
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static void _batt_keep_scan_"), h.key, BATT_TEXT("(batt_arena *arena, batt_keep_plan *plan, "), map, BATT_TEXT(", "), val, BATT_TEXT(") {") }, 7));
    if (external) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    batt_keep_scan_"), access, BATT_TEXT("_"), nt.cname, BATT_TEXT("(arena, plan, map, val);") }, 5));
    } else if (batt_m_batt_lang__checker_Type_is_slice(arena, &t)) {
        batt_m_codegen_Emitter_emit_keep_slice_scan(arena, self, b, t);
    } else if (batt_m_batt_lang__checker_Type_is_ptr(arena, &t)) {
        batt_m_codegen_Emitter_emit_keep_ptr_scan(arena, self, b, t);
    } else {
        batt_m_codegen_Emitter_emit_keep_value_scan(arena, self, b, nt);
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}\n"));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static "), ct, BATT_TEXT(" _batt_keep_"), h.key, BATT_TEXT("(const batt_keep_plan *plan, "), map, BATT_TEXT(", "), val, BATT_TEXT(") {") }, 9));
    if (external) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    return batt_keep_"), access, BATT_TEXT("_"), nt.cname, BATT_TEXT("(plan, map, val);") }, 5));
    } else if (batt_m_batt_lang__checker_Type_is_slice(arena, &t)) {
        batt_m_codegen_Emitter_emit_keep_slice_write(arena, self, b, t);
    } else if (batt_m_batt_lang__checker_Type_is_ptr(arena, &t)) {
        batt_m_codegen_Emitter_emit_keep_ptr_write(arena, self, b, t);
    } else {
        batt_m_codegen_Emitter_emit_keep_value_write(arena, self, b, nt);
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}\n"));
}

static void batt_m_codegen_Emitter_emit_opaque_keep_fns(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_TypeId tid) {
    batt_text cn = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, tid, __FILE__, __LINE__)->cname;
    batt_m_batt_lang__checker_Type t = _batt_call_fn_batt_m_batt_lang__checker_ptr_type(arena, tid, false, __FILE__, __LINE__);
    batt_text map = batt_m_codegen_Emitter_keep_map_param(arena, self, t);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT(
            "\n"
            "void batt_keep_scan_ro_"
        ),
        cn,
        BATT_TEXT("(batt_arena *arena, batt_keep_plan *plan, "),
        map,
        BATT_TEXT(", const "),
        cn,
        BATT_TEXT(" *val) {"),
    }, 7));
    batt_m_codegen_Emitter_emit_keep_ptr_scan(arena, self, b, t);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT(
            "}\n"
            "\n"
            "void batt_keep_scan_mut_"
        ),
        cn,
        BATT_TEXT("(batt_arena *arena, batt_keep_plan *plan, batt_keep_map *map, "),
        cn,
        BATT_TEXT(
            " *val) {\n"
            "    batt_keep_scan_ro_"
        ),
        cn,
        BATT_TEXT(
            "(arena, plan, map, val);\n"
            "}\n"
            "\n"
            "const "
        ),
        cn,
        BATT_TEXT(" *batt_keep_ro_"),
        cn,
        BATT_TEXT("(const batt_keep_plan *plan, "),
        map,
        BATT_TEXT(", const "),
        cn,
        BATT_TEXT(" *val) {"),
    }, 15));
    batt_m_codegen_Emitter_emit_keep_ptr_write(arena, self, b, t);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT(
            "}\n"
            "\n"
        ),
        cn,
        BATT_TEXT(" *batt_keep_mut_"),
        cn,
        BATT_TEXT("(const batt_keep_plan *plan, "),
        map,
        BATT_TEXT(", "),
        cn,
        BATT_TEXT(" *val) {"),
    }, 9));
    batt_m_codegen_Emitter_emit_keep_ptr_write(arena, self, b, t);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
}

static void batt_m_codegen_fn_emit_opaque_keep_decls(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_text cn) {
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT("extern void batt_keep_scan_ro_"),
        cn,
        BATT_TEXT("(batt_arena *arena, batt_keep_plan *plan, batt_keep_map *map, const "),
        cn,
        BATT_TEXT(
            " *val);\n"
            "extern void batt_keep_scan_mut_"
        ),
        cn,
        BATT_TEXT("(batt_arena *arena, batt_keep_plan *plan, batt_keep_map *map, "),
        cn,
        BATT_TEXT(
            " *val);\n"
            "extern const "
        ),
        cn,
        BATT_TEXT(" *batt_keep_ro_"),
        cn,
        BATT_TEXT("(const batt_keep_plan *plan, batt_keep_map *map, const "),
        cn,
        BATT_TEXT(
            " *val);\n"
            "extern "
        ),
        cn,
        BATT_TEXT(" *batt_keep_mut_"),
        cn,
        BATT_TEXT("(const batt_keep_plan *plan, batt_keep_map *map, "),
        cn,
        BATT_TEXT(" *val);"),
    }, 21));
}

static void batt_m_codegen_Emitter_emit_new_keep_helpers(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b) {
    {
        batt_slice_m_codegen_HelperEntry _batt_it_0 = self->new_helpers;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_codegen_HelperEntry h = _batt_it_0->ptr[_batt_i_0];
            batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, h.typ);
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
        batt_slice_m_codegen_HelperEntry _batt_it_1 = self->keep_helpers;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_codegen_HelperEntry h = _batt_it_1->ptr[_batt_i_1];
            batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, h.typ);
            batt_text val = batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val"));
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static void _batt_keep_scan_"), h.key, BATT_TEXT("(batt_arena *arena, batt_keep_plan *plan, batt_keep_map *map, "), val, BATT_TEXT(");") }, 5));
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static "), ct, BATT_TEXT(" _batt_keep_"), h.key, BATT_TEXT("(const batt_keep_plan *plan, batt_keep_map *map, "), val, BATT_TEXT(");") }, 7));
        }
    }
    if (!((*(&self->keep_helpers))->len == 0)) {
        batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    }
    {
        batt_slice_m_codegen_HelperEntry _batt_it_2 = self->keep_helpers;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_codegen_HelperEntry h = _batt_it_2->ptr[_batt_i_2];
            batt_m_codegen_Emitter_emit_keep_helper(arena, self, b, h);
        }
    }
    {
        batt_slice_m_codegen_HelperEntry _batt_it_3 = self->keep_roots;
        for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
            batt_m_codegen_HelperEntry h = _batt_it_3->ptr[_batt_i_3];
            batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, h.typ);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                BATT_TEXT("static "),
                ct,
                BATT_TEXT(" _batt_keep_root_"),
                h.key,
                BATT_TEXT("(batt_arena *arena, "),
                batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                BATT_TEXT(
                    ") {\n"
                    "    batt_keep_plan plan = {0};\n"
                    "    batt_keep_map map = {0};\n"
                    "    _batt_keep_scan_"
                ),
                h.key,
                BATT_TEXT(
                    "(arena, &plan, &map, val);\n"
                    "    batt_keep_place(arena, &plan);\n"
                    "    return _batt_keep_"
                ),
                h.key,
                BATT_TEXT(
                    "(&plan, &map, val);\n"
                    "}"
                ),
            }, 11));
            batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
        }
    }
}

static void batt_m_codegen_Emitter_ensure_inspect_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t) {
    batt_text key = batt_m_codegen_fn_type_helper_key(arena, (&self->prog)->types, t);
    {
        batt_mut_slice_m_codegen_InspectHelper _batt_it_0 = self->inspect_helpers;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_codegen_InspectHelper h = _batt_it_0->ptr[_batt_i_0];
            if (batt_m_batt_lang__checker_ModuleId_eq(arena, &h.viewer, self->cur_mod_idx) && batt_text_eq(h.key, key)) {
                return;
            }
        }
    }
    if ((int64_t)(*(&self->inspect_helpers))->len == (int64_t)(*(&self->inspect_helpers))->cap) {
        batt_mut_slice_m_codegen_InspectHelper next = _batt_new_slice_cap_m_codegen_InspectHelper(arena, batt_mul_i64((int64_t)(*(&self->inspect_helpers))->cap, INT64_C(2)), __FILE__, __LINE__);
        {
            batt_mut_slice_m_codegen_InspectHelper _batt_it_1 = self->inspect_helpers;
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                batt_m_codegen_InspectHelper prev = _batt_it_1->ptr[_batt_i_1];
                _batt_mut_slice_push_m_codegen_InspectHelper(next, prev, __FILE__, __LINE__);
            }
        }
        self->inspect_helpers = next;
    }
    _batt_mut_slice_push_m_codegen_InspectHelper(*(&self->inspect_helpers), (batt_m_codegen_InspectHelper){ .key = key, .typ = t, .viewer = self->cur_mod_idx }, __FILE__, __LINE__);
    if (batt_m_batt_lang__checker_Type_is_slice(arena, &t)) {
        batt_m_codegen_Emitter_ensure_inspect_helper(arena, self, _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__));
    } else if (batt_m_batt_lang__checker_Type_is_ptr(arena, &t)) {
        batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__);
        batt_m_batt_lang__checker_TypeKind knd = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__)->kind;
        if ((knd != batt_m_batt_lang__checker_TypeKind_Effect) && !batt_m_codegen_Emitter_is_external_opaque_ptr(arena, self, t)) {
            batt_m_codegen_Emitter_ensure_inspect_helper(arena, self, _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__));
        }
    } else if (!batt_m_batt_lang__checker_Type_is_void(arena, &t)) {
        batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__);
        batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__);
        if (batt_m_codegen_Emitter_is_external_sealed(arena, self, nt)) {
            return;
        }
        if (nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) {
            {
                batt_slice_m_batt_lang__checker_FieldInfo _batt_it_2 = nt.fields;
                for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                    batt_m_batt_lang__checker_FieldInfo f = _batt_it_2->ptr[_batt_i_2];
                    batt_m_codegen_Emitter_ensure_inspect_helper(arena, self, f.typ);
                }
            }
        } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
            {
                batt_slice_m_batt_lang__checker_VariantInfo _batt_it_3 = nt.variants;
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                    batt_m_batt_lang__checker_VariantInfo v = _batt_it_3->ptr[_batt_i_3];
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
    return batt_text_join(arena, (const batt_text[]){ batt_m_codegen_Emitter_inspect_prefix(arena, self, self->cur_mod_idx), batt_m_codegen_fn_type_helper_key(arena, (&self->prog)->types, t) }, 2);
}

static batt_text batt_m_codegen_Emitter_inspect_prefix(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ModuleId viewer) {
    if (!batt_text_is_empty(*(&self->header_name))) {
        if (batt_m_batt_lang__checker_ModuleId_is_none(arena, &viewer)) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_inspect_0in_"), self->header_name, BATT_TEXT("__") }, 3);
        }
        batt_text name = _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &(&self->prog)->modules, viewer, __FILE__, __LINE__)->name;
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_inspect_"), batt_i64_to_text(arena, batt_text_len(name)), BATT_TEXT("in_"), name, BATT_TEXT("__") }, 5);
    }
    if (batt_m_batt_lang__checker_ModuleId_eq(arena, &viewer, self->home_idx)) {
        return BATT_TEXT("_batt_inspect_");
    }
    batt_text name = _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &(&self->prog)->modules, viewer, __FILE__, __LINE__)->name;
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_inspect_"), batt_i64_to_text(arena, batt_text_len(name)), BATT_TEXT("by_"), name, BATT_TEXT("__") }, 5);
}

static void batt_m_codegen_Emitter_emit_inspect_helpers(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b) {
    if ((*(&self->inspect_helpers))->len == 0) {
        return;
    }
    batt_text storage = BATT_TEXT("static");
    if (!batt_text_is_empty(*(&self->header_name))) {
        storage = BATT_TEXT("static inline");
    }
    {
        batt_mut_slice_m_codegen_InspectHelper _batt_it_0 = self->inspect_helpers;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_codegen_InspectHelper h = _batt_it_0->ptr[_batt_i_0];
            batt_text fn_prefix = batt_m_codegen_Emitter_inspect_prefix(arena, self, h.viewer);
            batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, h.typ);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ storage, BATT_TEXT(" batt_text "), fn_prefix, h.key, BATT_TEXT("(batt_arena *arena, "), batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")), BATT_TEXT(");") }, 7));
        }
    }
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    batt_m_batt_lang__checker_ModuleId prev_mod = self->cur_mod_idx;
    {
        batt_mut_slice_m_codegen_InspectHelper _batt_it_1 = self->inspect_helpers;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_codegen_InspectHelper h = _batt_it_1->ptr[_batt_i_1];
            self->cur_mod_idx = h.viewer;
            batt_text fn_prefix = batt_m_codegen_Emitter_inspect_prefix(arena, self, h.viewer);
            batt_m_batt_lang__checker_Type t = h.typ;
            batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, t);
            if (batt_m_batt_lang__checker_Type_is_slice(arena, &t)) {
                batt_m_batt_lang__checker_Type elem_t = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__);
                batt_text elem_key = batt_m_codegen_fn_type_helper_key(arena, (&self->prog)->types, elem_t);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                    storage,
                    BATT_TEXT(" batt_text "),
                    fn_prefix,
                    h.key,
                    BATT_TEXT("(batt_arena *arena, "),
                    batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                    BATT_TEXT(
                        ") {\n"
                        "    if (val->len == 0) { return BATT_TEXT(\"[]\"); }\n"
                        "    size_t n = val->len * 2 + 1;\n"
                        "    batt_text *items = (batt_text *)batt_arena_alloc(arena, n * sizeof(batt_text), alignof(batt_text));\n"
                        "    size_t pos = 0;\n"
                        "    items[pos++] = BATT_TEXT(\"[\");\n"
                        "    for (size_t i = 0; i < val->len; i++) {\n"
                        "        if (i > 0) { items[pos++] = BATT_TEXT(\", \"); }\n"
                        "        items[pos++] = "
                    ),
                    fn_prefix,
                    elem_key,
                    BATT_TEXT(
                        "(arena, val->ptr[i]);\n"
                        "    }\n"
                        "    items[pos++] = BATT_TEXT(\"]\");\n"
                        "    return batt_text_join(arena, items, pos);"
                    ),
                }, 10));
            } else if (batt_m_batt_lang__checker_Type_is_ptr(arena, &t)) {
                batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__);
                batt_m_batt_lang__checker_TypeKind knd = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__)->kind;
                if ((knd == batt_m_batt_lang__checker_TypeKind_Effect) || batt_m_codegen_Emitter_is_external_opaque_ptr(arena, self, t)) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        storage,
                        BATT_TEXT(" batt_text "),
                        fn_prefix,
                        h.key,
                        BATT_TEXT("(batt_arena *, "),
                        ct,
                        BATT_TEXT(
                            ") {\n"
                            "    return BATT_TEXT(\"<opaque>\");"
                        ),
                    }, 7));
                } else {
                    batt_text elem_key = batt_m_codegen_fn_type_helper_key(arena, (&self->prog)->types, _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__));
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        storage,
                        BATT_TEXT(" batt_text "),
                        fn_prefix,
                        h.key,
                        BATT_TEXT("(batt_arena *arena, "),
                        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                        BATT_TEXT(
                            ") {\n"
                            "    return "
                        ),
                        fn_prefix,
                        elem_key,
                        BATT_TEXT("(arena, *val);"),
                    }, 10));
                }
            } else {
                batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__);
                batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__);
                if (batt_m_codegen_Emitter_is_external_sealed(arena, self, nt)) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        storage,
                        BATT_TEXT(" batt_text "),
                        fn_prefix,
                        h.key,
                        BATT_TEXT("(batt_arena *, "),
                        ct,
                        BATT_TEXT(
                            ") {\n"
                            "    return BATT_TEXT(\"<sealed>\");"
                        ),
                    }, 7));
                } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_Bool) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        storage,
                        BATT_TEXT(" batt_text "),
                        fn_prefix,
                        h.key,
                        BATT_TEXT("(batt_arena *, "),
                        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                        BATT_TEXT(
                            ") {\n"
                            "    return batt_bool_to_text(val);"
                        ),
                    }, 7));
                } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_U8) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        storage,
                        BATT_TEXT(" batt_text "),
                        fn_prefix,
                        h.key,
                        BATT_TEXT("(batt_arena *arena, "),
                        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                        BATT_TEXT(
                            ") {\n"
                            "    return batt_u8_to_text(arena, val);"
                        ),
                    }, 7));
                } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_I64) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        storage,
                        BATT_TEXT(" batt_text "),
                        fn_prefix,
                        h.key,
                        BATT_TEXT("(batt_arena *arena, "),
                        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                        BATT_TEXT(
                            ") {\n"
                            "    return batt_i64_to_text(arena, val);"
                        ),
                    }, 7));
                } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_Text) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        storage,
                        BATT_TEXT(" batt_text "),
                        fn_prefix,
                        h.key,
                        BATT_TEXT("(batt_arena *arena, "),
                        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                        BATT_TEXT(
                            ") {\n"
                            "    return batt_inspect_text(arena, val);"
                        ),
                    }, 7));
                } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        storage,
                        BATT_TEXT(" batt_text "),
                        fn_prefix,
                        h.key,
                        BATT_TEXT("(batt_arena *, "),
                        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                        BATT_TEXT(
                            ") {\n"
                            "    switch (val) {"
                        ),
                    }, 7));
                    {
                        batt_slice_m_batt_lang__checker_EnumValueInfo _batt_it_2 = nt.enum_values;
                        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                            batt_m_batt_lang__checker_EnumValueInfo ev = _batt_it_2->ptr[_batt_i_2];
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
                    if (nt.fields->len == 0) {
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                            storage,
                            BATT_TEXT(" batt_text "),
                            fn_prefix,
                            h.key,
                            BATT_TEXT("(batt_arena *, "),
                            ct,
                            BATT_TEXT(
                                ") {\n"
                                "    return BATT_TEXT(\""
                            ),
                            nt.name,
                            BATT_TEXT(" {}\");"),
                        }, 9));
                    } else {
                        int64_t part_cnt = batt_add_i64(batt_mul_i64((int64_t)nt.fields->len, INT64_C(2)), INT64_C(1));
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                            storage,
                            BATT_TEXT(" batt_text "),
                            fn_prefix,
                            h.key,
                            BATT_TEXT("(batt_arena *arena, "),
                            batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                            BATT_TEXT(
                                ") {\n"
                                "    const batt_text parts[] = {"
                            ),
                        }, 7));
                        {
                            batt_slice_m_batt_lang__checker_FieldInfo _batt_it_3 = nt.fields;
                            for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                                int64_t fi = (int64_t)_batt_i_3;
                                batt_m_batt_lang__checker_FieldInfo f = _batt_it_3->ptr[_batt_i_3];
                                batt_text fkey = batt_m_codegen_fn_type_helper_key(arena, (&self->prog)->types, f.typ);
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
                                        "        "
                                    ),
                                    fn_prefix,
                                    fkey,
                                    BATT_TEXT("(arena, val."),
                                    batt_m_codegen_fn_c_name(arena, f.name),
                                    BATT_TEXT("),"),
                                }, 9));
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
                        storage,
                        BATT_TEXT(" batt_text "),
                        fn_prefix,
                        h.key,
                        BATT_TEXT("("),
                        arena_p,
                        BATT_TEXT(", "),
                        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("val")),
                        BATT_TEXT(
                            ") {\n"
                            "    switch (val.tag) {"
                        ),
                    }, 9));
                    {
                        batt_slice_m_batt_lang__checker_VariantInfo _batt_it_4 = nt.variants;
                        for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                            batt_m_batt_lang__checker_VariantInfo v = _batt_it_4->ptr[_batt_i_4];
                            if (!v.has_payload) {
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    case "), nt.cname, BATT_TEXT("_tag_"), v.name, BATT_TEXT(": return BATT_TEXT(\""), nt.name, BATT_TEXT("."), v.name, BATT_TEXT("\");") }, 9));
                            } else {
                                batt_text pkey = batt_m_codegen_fn_type_helper_key(arena, (&self->prog)->types, v.payload);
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
                                    BATT_TEXT("(\"), "),
                                    fn_prefix,
                                    pkey,
                                    BATT_TEXT("(arena, val.data."),
                                    batt_m_codegen_fn_c_name(arena, v.name),
                                    BATT_TEXT(
                                        "), BATT_TEXT(\")\") };\n"
                                        "        return batt_text_join(arena, parts, 3);\n"
                                        "    }"
                                    ),
                                }, 14));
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
                        storage,
                        BATT_TEXT(" batt_text "),
                        fn_prefix,
                        h.key,
                        BATT_TEXT("(batt_arena *, "),
                        ct,
                        BATT_TEXT(
                            ") {\n"
                            "    return BATT_TEXT(\"<fn>\");"
                        ),
                    }, 7));
                } else {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                        storage,
                        BATT_TEXT(" batt_text "),
                        fn_prefix,
                        h.key,
                        BATT_TEXT("(batt_arena *, "),
                        ct,
                        BATT_TEXT(
                            ") {\n"
                            "    return BATT_TEXT(\"<opaque>\");"
                        ),
                    }, 7));
                }
            }
            batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}\n"));
        }
    }
    self->cur_mod_idx = prev_mod;
}

static void batt_m_codegen_fn_push_refined_base_first(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_TypeId tid, batt_mut_slice_bool pending, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain *out) {
    if (!_batt_mut_slice_get_bool(pending, tid.index, __FILE__, __LINE__)) {
        return;
    }
    _batt_mut_slice_set_bool(pending, tid.index, false, __FILE__, __LINE__);
    batt_m_codegen_fn_push_refined_base_first(arena, types, _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__)->base_id, pending, out);
    batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_push(arena, out, tid);
}

static batt_slice_m_batt_lang__checker_TypeId batt_m_codegen_fn_refined_base_first(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_slice_m_batt_lang__checker_TypeId ids) {
    batt_mut_slice_bool pending = _batt_new_slice_fill_bool(arena, false, batt_m_batt_lang__checker_Types_len(arena, &types), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_0 = ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_TypeId tid = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_set_bool(pending, tid.index, (_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_Refined), __FILE__, __LINE__);
        }
    }
    batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain *out = _batt_new_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain(arena, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_make(arena));
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_1 = ids;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_TypeId tid = _batt_it_1->ptr[_batt_i_1];
            batt_m_codegen_fn_push_refined_base_first(arena, types, tid, pending, out);
        }
    }
    return batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_to_slice(arena, out);
}

static void batt_m_codegen_fn_emit_named_type_group(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_Types types, batt_slice_m_batt_lang__checker_TypeId ids, bool define_all_slice_ops) {
    if (ids->len == 0) {
        return;
    }
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_0 = ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_TypeId tid = _batt_it_0->ptr[_batt_i_0];
            batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__);
            if (nt.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("typedef enum "), nt.cname, BATT_TEXT(" : int32_t {") }, 3));
                {
                    batt_slice_m_batt_lang__checker_EnumValueInfo _batt_it_1 = nt.enum_values;
                    for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                        batt_m_batt_lang__checker_EnumValueInfo ev = _batt_it_1->ptr[_batt_i_1];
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
        batt_slice_m_batt_lang__checker_TypeId _batt_it_2 = batt_m_codegen_fn_refined_base_first(arena, types, ids);
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__checker_TypeId tid = _batt_it_2->ptr[_batt_i_2];
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("typedef "), _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__)->base_id, __FILE__, __LINE__)->cname, BATT_TEXT(" "), _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__)->cname, BATT_TEXT(";") }, 5));
        }
    }
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_3 = ids;
        for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
            batt_m_batt_lang__checker_TypeId tid = _batt_it_3->ptr[_batt_i_3];
            batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__);
            if ((((nt.kind == batt_m_batt_lang__checker_TypeKind_Refined) || (nt.kind == batt_m_batt_lang__checker_TypeKind_IntEnum)) || (nt.kind == batt_m_batt_lang__checker_TypeKind_Struct)) || (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("BATT_DECLARE_SLICE("), nt.slice_key, BATT_TEXT(", "), nt.cname, BATT_TEXT(")") }, 5));
            }
        }
    }
    batt_mut_slice_bool emitted_fn = _batt_new_slice_fill_bool(arena, false, batt_m_batt_lang__checker_Types_len(arena, &types), __FILE__, __LINE__);
    bool fn_progress = true;
    while (fn_progress) {
        fn_progress = false;
        {
            batt_slice_m_batt_lang__checker_TypeId _batt_it_4 = ids;
            for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                batt_m_batt_lang__checker_TypeId tid = _batt_it_4->ptr[_batt_i_4];
                if (!_batt_mut_slice_get_bool(emitted_fn, tid.index, __FILE__, __LINE__) && (_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_FnShape)) {
                    batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__);
                    bool ready = true;
                    {
                        batt_slice_m_batt_lang__checker_Type _batt_it_5 = nt.fn_sig.effect_params;
                        for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5->len; _batt_i_5++) {
                            batt_m_batt_lang__checker_Type ep = _batt_it_5->ptr[_batt_i_5];
                            if ((!batt_m_batt_lang__checker_Type_is_void(arena, &ep) && (_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, batt_m_batt_lang__checker_Type_id(arena, &ep), __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_FnShape)) && !_batt_mut_slice_get_bool(emitted_fn, batt_m_batt_lang__checker_Type_id(arena, &ep).index, __FILE__, __LINE__)) {
                                {
                                    batt_slice_m_batt_lang__checker_TypeId _batt_it_6 = ids;
                                    for (size_t _batt_i_6 = 0; _batt_i_6 < _batt_it_6->len; _batt_i_6++) {
                                        batt_m_batt_lang__checker_TypeId gid = _batt_it_6->ptr[_batt_i_6];
                                        if (batt_m_batt_lang__checker_TypeId_eq(arena, &gid, batt_m_batt_lang__checker_Type_id(arena, &ep))) {
                                            ready = false;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    {
                        batt_slice_m_batt_lang__checker_Type _batt_it_7 = nt.fn_sig.pure_params;
                        for (size_t _batt_i_7 = 0; _batt_i_7 < _batt_it_7->len; _batt_i_7++) {
                            batt_m_batt_lang__checker_Type pp = _batt_it_7->ptr[_batt_i_7];
                            if ((!batt_m_batt_lang__checker_Type_is_void(arena, &pp) && (_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, batt_m_batt_lang__checker_Type_id(arena, &pp), __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_FnShape)) && !_batt_mut_slice_get_bool(emitted_fn, batt_m_batt_lang__checker_Type_id(arena, &pp).index, __FILE__, __LINE__)) {
                                {
                                    batt_slice_m_batt_lang__checker_TypeId _batt_it_8 = ids;
                                    for (size_t _batt_i_8 = 0; _batt_i_8 < _batt_it_8->len; _batt_i_8++) {
                                        batt_m_batt_lang__checker_TypeId gid = _batt_it_8->ptr[_batt_i_8];
                                        if (batt_m_batt_lang__checker_TypeId_eq(arena, &gid, batt_m_batt_lang__checker_Type_id(arena, &pp))) {
                                            ready = false;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if (((nt.fn_sig.has_return && !batt_m_batt_lang__checker_Type_is_void(arena, &nt.fn_sig.return_type)) && (_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, batt_m_batt_lang__checker_Type_id(arena, &nt.fn_sig.return_type), __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_FnShape)) && !_batt_mut_slice_get_bool(emitted_fn, batt_m_batt_lang__checker_Type_id(arena, &nt.fn_sig.return_type).index, __FILE__, __LINE__)) {
                        {
                            batt_slice_m_batt_lang__checker_TypeId _batt_it_9 = ids;
                            for (size_t _batt_i_9 = 0; _batt_i_9 < _batt_it_9->len; _batt_i_9++) {
                                batt_m_batt_lang__checker_TypeId gid = _batt_it_9->ptr[_batt_i_9];
                                if (batt_m_batt_lang__checker_TypeId_eq(arena, &gid, batt_m_batt_lang__checker_Type_id(arena, &nt.fn_sig.return_type))) {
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
                            batt_slice_m_batt_lang__checker_Type _batt_it_10 = nt.fn_sig.effect_params;
                            for (size_t _batt_i_10 = 0; _batt_i_10 < _batt_it_10->len; _batt_i_10++) {
                                batt_m_batt_lang__checker_Type ep = _batt_it_10->ptr[_batt_i_10];
                                batt_m_util__strbuf_StrBuf_push_text(arena, pb, BATT_TEXT(", "));
                                batt_m_util__strbuf_StrBuf_push_text(arena, pb, batt_m_codegen_fn_c_resolved_type(arena, types, ep));
                            }
                        }
                        {
                            batt_slice_m_batt_lang__checker_Type _batt_it_11 = nt.fn_sig.pure_params;
                            for (size_t _batt_i_11 = 0; _batt_i_11 < _batt_it_11->len; _batt_i_11++) {
                                batt_m_batt_lang__checker_Type pp = _batt_it_11->ptr[_batt_i_11];
                                batt_m_util__strbuf_StrBuf_push_text(arena, pb, BATT_TEXT(", "));
                                batt_m_util__strbuf_StrBuf_push_text(arena, pb, batt_m_codegen_fn_c_resolved_type(arena, types, pp));
                            }
                        }
                        batt_text ret_c = batt_m_codegen_fn_c_resolved_return_type(arena, types, nt.fn_sig);
                        if (nt.fn_sig.can_be_none) {
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("typedef struct "), ret_c, BATT_TEXT(" "), ret_c, BATT_TEXT(";") }, 5));
                        }
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("typedef "), ret_c, BATT_TEXT(" (*"), nt.cname, BATT_TEXT(")("), batt_m_util__strbuf_StrBuf_to_text(arena, pb), BATT_TEXT(");") }, 7));
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("BATT_DECLARE_SLICE("), nt.slice_key, BATT_TEXT(", "), nt.cname, BATT_TEXT(")") }, 5));
                        _batt_mut_slice_set_bool(emitted_fn, tid.index, true, __FILE__, __LINE__);
                        fn_progress = true;
                    }
                }
            }
        }
    }
    batt_mut_slice_bool emitted = _batt_new_slice_fill_bool(arena, false, batt_m_batt_lang__checker_Types_len(arena, &types), __FILE__, __LINE__);
    bool progress = true;
    while (progress) {
        progress = false;
        {
            batt_slice_m_batt_lang__checker_TypeId _batt_it_12 = ids;
            for (size_t _batt_i_12 = 0; _batt_i_12 < _batt_it_12->len; _batt_i_12++) {
                batt_m_batt_lang__checker_TypeId tid = _batt_it_12->ptr[_batt_i_12];
                if (!_batt_mut_slice_get_bool(emitted, tid.index, __FILE__, __LINE__)) {
                    batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__);
                    if (nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) {
                        bool ready = true;
                        {
                            batt_slice_m_batt_lang__checker_FieldInfo _batt_it_13 = nt.fields;
                            for (size_t _batt_i_13 = 0; _batt_i_13 < _batt_it_13->len; _batt_i_13++) {
                                batt_m_batt_lang__checker_FieldInfo f = _batt_it_13->ptr[_batt_i_13];
                                batt_m_batt_lang__checker_Type ft = f.typ;
                                if (batt_m_batt_lang__checker_Type_is_value(arena, &ft)) {
                                    batt_m_batt_lang__checker_TypeId dep = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, types, batt_m_batt_lang__checker_Type_id(arena, &ft), __FILE__, __LINE__);
                                    batt_m_batt_lang__checker_TypeKind dk = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, dep, __FILE__, __LINE__)->kind;
                                    if (((dk == batt_m_batt_lang__checker_TypeKind_Struct) || (dk == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) && !_batt_mut_slice_get_bool(emitted, dep.index, __FILE__, __LINE__)) {
                                        bool in_grp = false;
                                        {
                                            batt_slice_m_batt_lang__checker_TypeId _batt_it_14 = ids;
                                            for (size_t _batt_i_14 = 0; _batt_i_14 < _batt_it_14->len; _batt_i_14++) {
                                                batt_m_batt_lang__checker_TypeId gid = _batt_it_14->ptr[_batt_i_14];
                                                if (batt_m_batt_lang__checker_TypeId_eq(arena, &gid, dep)) {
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
                                batt_slice_m_batt_lang__checker_FieldInfo _batt_it_15 = nt.fields;
                                for (size_t _batt_i_15 = 0; _batt_i_15 < _batt_it_15->len; _batt_i_15++) {
                                    batt_m_batt_lang__checker_FieldInfo f = _batt_it_15->ptr[_batt_i_15];
                                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), batt_m_codegen_fn_fmt_param_decl(arena, batt_m_codegen_fn_c_resolved_type(arena, types, f.typ), batt_m_codegen_fn_c_name(arena, f.name)), BATT_TEXT(";") }, 3));
                                }
                            }
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("};"));
                            _batt_mut_slice_set_bool(emitted, tid.index, true, __FILE__, __LINE__);
                            progress = true;
                        }
                    } else if (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
                        bool ready = true;
                        {
                            batt_slice_m_batt_lang__checker_VariantInfo _batt_it_16 = nt.variants;
                            for (size_t _batt_i_16 = 0; _batt_i_16 < _batt_it_16->len; _batt_i_16++) {
                                batt_m_batt_lang__checker_VariantInfo v = _batt_it_16->ptr[_batt_i_16];
                                if (v.has_payload && batt_m_batt_lang__checker_Type_is_value(arena, &v.payload)) {
                                    batt_m_batt_lang__checker_TypeId dep = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, types, batt_m_batt_lang__checker_Type_id(arena, &v.payload), __FILE__, __LINE__);
                                    batt_m_batt_lang__checker_TypeKind dk = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, dep, __FILE__, __LINE__)->kind;
                                    if (((dk == batt_m_batt_lang__checker_TypeKind_Struct) || (dk == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) && !_batt_mut_slice_get_bool(emitted, dep.index, __FILE__, __LINE__)) {
                                        bool in_grp = false;
                                        {
                                            batt_slice_m_batt_lang__checker_TypeId _batt_it_17 = ids;
                                            for (size_t _batt_i_17 = 0; _batt_i_17 < _batt_it_17->len; _batt_i_17++) {
                                                batt_m_batt_lang__checker_TypeId gid = _batt_it_17->ptr[_batt_i_17];
                                                if (batt_m_batt_lang__checker_TypeId_eq(arena, &gid, dep)) {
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
                                batt_slice_m_batt_lang__checker_VariantInfo _batt_it_18 = nt.variants;
                                for (size_t _batt_i_18 = 0; _batt_i_18 < _batt_it_18->len; _batt_i_18++) {
                                    batt_m_batt_lang__checker_VariantInfo v = _batt_it_18->ptr[_batt_i_18];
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
                                    batt_slice_m_batt_lang__checker_VariantInfo _batt_it_19 = nt.variants;
                                    for (size_t _batt_i_19 = 0; _batt_i_19 < _batt_it_19->len; _batt_i_19++) {
                                        batt_m_batt_lang__checker_VariantInfo v = _batt_it_19->ptr[_batt_i_19];
                                        if (v.has_payload) {
                                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("        "), batt_m_codegen_fn_fmt_param_decl(arena, batt_m_codegen_fn_c_resolved_type(arena, types, v.payload), batt_m_codegen_fn_c_name(arena, v.name)), BATT_TEXT(";") }, 3));
                                        }
                                    }
                                }
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("    } data;"));
                            }
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("};"));
                            _batt_mut_slice_set_bool(emitted, tid.index, true, __FILE__, __LINE__);
                            progress = true;
                        }
                    } else {
                        _batt_mut_slice_set_bool(emitted, tid.index, true, __FILE__, __LINE__);
                    }
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_20 = ids;
        for (size_t _batt_i_20 = 0; _batt_i_20 < _batt_it_20->len; _batt_i_20++) {
            batt_m_batt_lang__checker_TypeId tid = _batt_it_20->ptr[_batt_i_20];
            batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__);
            if (((((nt.kind == batt_m_batt_lang__checker_TypeKind_Refined) || (nt.kind == batt_m_batt_lang__checker_TypeKind_IntEnum)) || (nt.kind == batt_m_batt_lang__checker_TypeKind_Struct)) || (nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) || (nt.kind == batt_m_batt_lang__checker_TypeKind_FnShape)) {
                if (define_all_slice_ops) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("BATT_DEFINE_SLICE_OPS("), nt.slice_key, BATT_TEXT(", "), nt.cname, BATT_TEXT(")") }, 5));
                } else {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("BATT_DEFINE_OPT("), nt.slice_key, BATT_TEXT(", "), nt.cname, BATT_TEXT(")") }, 5));
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_21 = ids;
        for (size_t _batt_i_21 = 0; _batt_i_21 < _batt_it_21->len; _batt_i_21++) {
            batt_m_batt_lang__checker_TypeId tid = _batt_it_21->ptr[_batt_i_21];
            batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__);
            if ((nt.kind == batt_m_batt_lang__checker_TypeKind_FnShape) && nt.fn_sig.can_be_none) {
                batt_m_codegen_fn_emit_opt_typedef(arena, b, types, nt.fn_sig.return_type);
            }
        }
    }
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
}

static batt_text batt_m_codegen_fn_param_c_name(batt_arena *arena, batt_text name, batt_slice_text contract_names, int64_t i) {
    if (!batt_text_eq(name, BATT_TEXT("_"))) {
        return batt_m_codegen_fn_c_name(arena, name);
    }
    if (i < (int64_t)contract_names->len) {
        return _batt_slice_get_text(contract_names, i, __FILE__, __LINE__);
    }
    return BATT_TEXT("");
}

static batt_m_codegen_FormattedParams batt_m_codegen_fn_format_resolved_params(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__ast_Signature ast_sig, batt_m_batt_lang__checker_ResolvedSig sig, batt_text leading, bool omit_unused, batt_slice_text contract_names) {
    batt_m_util__strbuf_StrBuf *b = batt_m_util__strbuf_make(arena);
    int64_t count = INT64_C(0);
    if (!batt_text_is_empty(leading)) {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, leading);
        count = INT64_C(1);
    }
    int64_t total_p = batt_add_i64((int64_t)ast_sig.effect_params->len, (int64_t)ast_sig.pure_params->len);
    batt_mut_slice_text unused = _batt_new_slice_fill_text(arena, BATT_TEXT(""), total_p, __FILE__, __LINE__);
    int64_t unused_cnt = INT64_C(0);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_0 = ast_sig.effect_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__ast_Param p = _batt_it_0->ptr[_batt_i_0];
            if (count > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, types, _batt_slice_get_m_batt_lang__checker_Type(sig.effect_params, i, __FILE__, __LINE__));
            batt_text name = batt_m_codegen_fn_param_c_name(arena, p.name, contract_names, i);
            if (batt_text_is_empty(name)) {
                if (omit_unused) {
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, ct);
                } else {
                    batt_text pname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_unused_"), batt_i64_to_text(arena, unused_cnt) }, 2);
                    _batt_mut_slice_set_text(unused, unused_cnt, pname, __FILE__, __LINE__);
                    unused_cnt = batt_add_i64(unused_cnt, INT64_C(1));
                    batt_m_codegen_fn_push_param_decl(arena, b, ct, pname);
                }
            } else {
                batt_m_codegen_fn_push_param_decl(arena, b, ct, name);
            }
            count = batt_add_i64(count, INT64_C(1));
        }
    }
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_1 = ast_sig.pure_params;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t j = (int64_t)_batt_i_1;
            batt_m_batt_lang__ast_Param p = _batt_it_1->ptr[_batt_i_1];
            if (count > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, types, _batt_slice_get_m_batt_lang__checker_Type(sig.pure_params, j, __FILE__, __LINE__));
            batt_text name = batt_m_codegen_fn_param_c_name(arena, p.name, contract_names, batt_add_i64((int64_t)ast_sig.effect_params->len, j));
            if (batt_text_is_empty(name)) {
                if (omit_unused) {
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, ct);
                } else {
                    batt_text pname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_unused_"), batt_i64_to_text(arena, unused_cnt) }, 2);
                    _batt_mut_slice_set_text(unused, unused_cnt, pname, __FILE__, __LINE__);
                    unused_cnt = batt_add_i64(unused_cnt, INT64_C(1));
                    batt_m_codegen_fn_push_param_decl(arena, b, ct, pname);
                }
            } else {
                batt_m_codegen_fn_push_param_decl(arena, b, ct, name);
            }
            count = batt_add_i64(count, INT64_C(1));
        }
    }
    if (count == INT64_C(0)) {
        return (batt_m_codegen_FormattedParams){
            .params_str = BATT_TEXT("void"),
            .unused_names = _batt_as_ro_slice_text(_batt_mut_slice_sub_text(arena, unused, INT64_C(0), true, unused_cnt, __FILE__, __LINE__)),
        };
    }
    return (batt_m_codegen_FormattedParams){
        .params_str = batt_m_util__strbuf_StrBuf_to_text(arena, b),
        .unused_names = _batt_as_ro_slice_text(_batt_mut_slice_sub_text(arena, unused, INT64_C(0), true, unused_cnt, __FILE__, __LINE__)),
    };
}

static batt_text batt_m_codegen_fn_format_arg_names(batt_arena *arena, batt_m_batt_lang__ast_Signature ast_sig, batt_text leading, batt_slice_text contract_names) {
    batt_m_util__strbuf_StrBuf *b = batt_m_util__strbuf_make(arena);
    int64_t count = INT64_C(0);
    if (!batt_text_is_empty(leading)) {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, leading);
        count = INT64_C(1);
    }
    int64_t unused_cnt = INT64_C(0);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_0 = ast_sig.effect_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__ast_Param p = _batt_it_0->ptr[_batt_i_0];
            if (count > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_text name = batt_m_codegen_fn_param_c_name(arena, p.name, contract_names, i);
            if (batt_text_is_empty(name)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_unused_"), batt_i64_to_text(arena, unused_cnt) }, 2));
                unused_cnt = batt_add_i64(unused_cnt, INT64_C(1));
            } else {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, name);
            }
            count = batt_add_i64(count, INT64_C(1));
        }
    }
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_1 = ast_sig.pure_params;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t j = (int64_t)_batt_i_1;
            batt_m_batt_lang__ast_Param p = _batt_it_1->ptr[_batt_i_1];
            if (count > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_text name = batt_m_codegen_fn_param_c_name(arena, p.name, contract_names, batt_add_i64((int64_t)ast_sig.effect_params->len, j));
            if (batt_text_is_empty(name)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_unused_"), batt_i64_to_text(arena, unused_cnt) }, 2));
                unused_cnt = batt_add_i64(unused_cnt, INT64_C(1));
            } else {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, name);
            }
            count = batt_add_i64(count, INT64_C(1));
        }
    }
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

static batt_text batt_m_codegen_fn_func_leading_param_used(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_FuncInfo fi, bool use_arena, bool use_self) {
    batt_text arena_p = BATT_TEXT("batt_arena *");
    if (use_arena) {
        arena_p = BATT_TEXT("batt_arena *arena");
    }
    if (!batt_m_batt_lang__checker_TypeId_is_none(arena, &fi.recv_type_id)) {
        batt_text cn = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, fi.recv_type_id, __FILE__, __LINE__)->cname;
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

static batt_text batt_m_codegen_fn_func_leading_param(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_FuncInfo fi) {
    if (!batt_m_batt_lang__checker_TypeId_is_none(arena, &fi.recv_type_id)) {
        batt_text cn = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, fi.recv_type_id, __FILE__, __LINE__)->cname;
        if (fi.recv_mutate) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, "), cn, BATT_TEXT(" *self") }, 3);
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, const "), cn, BATT_TEXT(" *self") }, 3);
    }
    return BATT_TEXT("batt_arena *arena");
}

static batt_text batt_m_codegen_fn_func_leading_args(batt_arena *arena, batt_m_batt_lang__checker_FuncInfo fi) {
    if (!batt_m_batt_lang__checker_TypeId_is_none(arena, &fi.recv_type_id)) {
        return BATT_TEXT("arena, self");
    }
    return BATT_TEXT("arena");
}

static bool batt_m_codegen_fn_has_contract_kind(batt_arena *, batt_slice_m_batt_lang__ast_ContractClause contracts, bool want_ensures) {
    {
        batt_slice_m_batt_lang__ast_ContractClause _batt_it_0 = contracts;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_ContractClause c = _batt_it_0->ptr[_batt_i_0];
            if (c.is_ensures == want_ensures) {
                return true;
            }
        }
    }
    return false;
}

static bool batt_m_codegen_fn_has_refined_param(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_ResolvedSig sig) {
    {
        batt_slice_m_batt_lang__checker_Type _batt_it_0 = sig.pure_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_Type p = _batt_it_0->ptr[_batt_i_0];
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
    if ((fi.entry_idx >= INT64_C(0)) && batt_m_codegen_fn_has_contract_kind(arena, (&_batt_slice_ptr_m_batt_lang__checker_EntryInfo(prog.entries, fi.entry_idx, __FILE__, __LINE__)->decl)->contracts, false)) {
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
    if ((fi.entry_idx >= INT64_C(0)) && batt_m_codegen_fn_has_contract_kind(arena, (&_batt_slice_ptr_m_batt_lang__checker_EntryInfo(prog.entries, fi.entry_idx, __FILE__, __LINE__)->decl)->contracts, true)) {
        return true;
    }
    return false;
}

static bool batt_m_codegen_fn_func_needs_wrapper(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_FuncInfo fi) {
    return (batt_m_codegen_fn_has_refined_param(arena, prog.types, fi.sig) || batt_m_codegen_fn_func_has_requires(arena, prog, fi));
}

static bool batt_m_codegen_fn_op_needs_wrapper(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_OpInfo op) {
    if (!op.has_decl) {
        return false;
    }
    if (batt_m_codegen_fn_has_refined_param(arena, types, op.sig)) {
        return true;
    }
    if (op.sig.has_return && batt_m_codegen_fn_is_refined_type(arena, types, op.sig.return_type)) {
        return true;
    }
    return !(op.decl.contracts->len == 0);
}

static bool batt_m_codegen_fn_struct_has_refined_field(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_NamedType nt) {
    {
        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_0 = nt.fields;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_FieldInfo f = _batt_it_0->ptr[_batt_i_0];
            if (batt_m_codegen_fn_is_refined_type(arena, types, f.typ)) {
                return true;
            }
        }
    }
    return false;
}

static void batt_m_codegen_Emitter_emit_refined_decls(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__checker_TypeId ids) {
    batt_m_batt_lang__checker_Types types = (&self->prog)->types;
    batt_m_util__strbuf_StrBuf *preds = batt_m_util__strbuf_make(arena);
    batt_m_util__strbuf_StrBuf *makers = batt_m_util__strbuf_make(arena);
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_0 = batt_m_codegen_fn_refined_base_first(arena, types, ids);
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_TypeId tid = _batt_it_0->ptr[_batt_i_0];
            batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__);
            if (nt.has_refined_decl) {
                batt_m_util__strbuf_StrBuf_push_line(arena, preds, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static inline bool _batt_pred_"), nt.slice_key, BATT_TEXT("(batt_arena *arena, "), batt_m_codegen_fn_fmt_param_decl(arena, _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, nt.base_id, __FILE__, __LINE__)->cname, BATT_TEXT("self")), BATT_TEXT(");") }, 5));
                batt_m_util__strbuf_StrBuf_push_line(arena, makers, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static inline "), nt.cname, BATT_TEXT(" _batt_checked_"), nt.slice_key, BATT_TEXT("(batt_arena *arena, "), nt.cname, BATT_TEXT(" value, const char *file, int line);") }, 7));
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_1 = ids;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_TypeId tid = _batt_it_1->ptr[_batt_i_1];
            batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__);
            if ((nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) && batt_m_codegen_fn_struct_has_refined_field(arena, types, nt)) {
                batt_m_util__strbuf_StrBuf_push_line(arena, makers, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static inline "), nt.cname, BATT_TEXT(" _batt_ctor_"), nt.slice_key, BATT_TEXT("(batt_arena *arena, "), batt_m_codegen_fn_struct_ctor_params(arena, types, nt), BATT_TEXT(", const char *file, int line);") }, 7));
            }
        }
    }
    if (batt_m_util__strbuf_StrBuf_len(arena, preds) > INT64_C(0)) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
        batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, preds));
        batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
    }
    if (batt_m_util__strbuf_StrBuf_len(arena, makers) > INT64_C(0)) {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, makers));
        batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    }
}

static void batt_m_codegen_Emitter_emit_refined_defs(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__checker_TypeId ids) {
    batt_m_batt_lang__checker_Types types = (&self->prog)->types;
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_0 = batt_m_codegen_fn_refined_base_first(arena, types, ids);
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_TypeId tid = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Emitter_emit_refined_pred(arena, self, b, *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__));
        }
    }
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_1 = ids;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_TypeId tid = _batt_it_1->ptr[_batt_i_1];
            if ((_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_Struct) && batt_m_codegen_fn_struct_has_refined_field(arena, types, *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__))) {
                batt_m_codegen_Emitter_emit_struct_ctor(arena, self, b, *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__));
            }
        }
    }
}

static batt_text batt_m_codegen_fn_struct_ctor_params(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_NamedType nt) {
    batt_m_util__strbuf_StrBuf *pb = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(128), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_0 = nt.fields;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_FieldInfo f = _batt_it_0->ptr[_batt_i_0];
            if (i > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, pb, BATT_TEXT(", "));
            }
            batt_m_codegen_fn_push_param_decl(arena, pb, batt_m_codegen_fn_c_resolved_type(arena, types, f.typ), batt_m_codegen_fn_c_name(arena, f.name));
        }
    }
    return batt_m_util__strbuf_StrBuf_to_text(arena, pb);
}

static void batt_m_codegen_Emitter_emit_refined_pred(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt) {
    if (!nt.has_refined_decl) {
        return;
    }
    batt_text base_ct = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, nt.base_id, __FILE__, __LINE__)->cname;
    batt_text saved_ind = self->cur_indent;
    batt_m_util__strbuf_StrBuf *saved_pre = self->pre_stmts;
    int64_t saved_seq = self->match_seq;
    batt_m_util__diag_Pos saved_pos = self->cur_pos;
    self->cur_indent = BATT_TEXT("    ");
    self->pre_stmts = batt_m_util__strbuf_make(arena);
    self->match_seq = INT64_C(0);
    batt_text cond = batt_m_codegen_Emitter_emit_predicate(arena, self, nt);
    self->cur_pos = nt.refined_decl.pos;
    batt_m_util__strbuf_StrBuf *body = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(256), __FILE__, __LINE__);
    if (_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, nt.base_id, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_Refined) {
        batt_m_util__strbuf_StrBuf_push_line(arena, body, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    if (!_batt_pred_"), _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, nt.base_id, __FILE__, __LINE__)->slice_key, BATT_TEXT("(arena, self)) { return false; }") }, 3));
    }
    batt_m_codegen_Emitter_flush_pre_stmts(arena, self, body);
    batt_m_codegen_Emitter_mark_pos(arena, self, body, nt.refined_decl.pos);
    batt_m_util__strbuf_StrBuf_push_line(arena, body, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    return "), cond, BATT_TEXT(";") }, 3));
    self->cur_indent = saved_ind;
    self->pre_stmts = saved_pre;
    self->match_seq = saved_seq;
    self->cur_pos = saved_pos;
    batt_text body_str = batt_m_util__strbuf_StrBuf_to_text(arena, body);
    batt_text arena_p = BATT_TEXT("batt_arena *");
    if (batt_m_codegen_fn_uses_c_ident(arena, body_str, BATT_TEXT("arena"))) {
        arena_p = BATT_TEXT("batt_arena *arena");
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
    batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, nt.refined_decl.pos.file, nt.refined_decl.pos.line);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static inline bool _batt_pred_"), nt.slice_key, BATT_TEXT("("), arena_p, BATT_TEXT(", "), batt_m_codegen_fn_fmt_param_decl(arena, base_ct, BATT_TEXT("self")), BATT_TEXT(") {") }, 7));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, body_str);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(
        "}\n"
        "#endif"
    ));
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    batt_m_codegen_fn_emit_refined_checked(arena, b, nt.slice_key, nt.cname);
}

static void batt_m_codegen_fn_emit_refined_checked(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_text rkey, batt_text cname) {
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT(
            "#ifdef BATT_NO_CONTRACTS\n"
            "static inline "
        ),
        cname,
        BATT_TEXT(" _batt_checked_"),
        rkey,
        BATT_TEXT("(batt_arena *, "),
        cname,
        BATT_TEXT(
            " value, const char *, int) {\n"
            "    return value;\n"
            "}\n"
            "#else\n"
            "static inline "
        ),
        cname,
        BATT_TEXT(" _batt_checked_"),
        rkey,
        BATT_TEXT("(batt_arena *arena, "),
        cname,
        BATT_TEXT(
            " value, const char *_batt_file, int _batt_line) {\n"
            "    _BATT_CONTRACT_AT(_batt_pred_"
        ),
        rkey,
        BATT_TEXT("(arena, value), \"refinement failed: "),
        rkey,
        BATT_TEXT(
            "\", _batt_file, _batt_line);\n"
            "    return value;\n"
            "}\n"
            "#endif"
        ),
    }, 17));
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
}

static void batt_m_codegen_Emitter_emit_struct_ctor(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt) {
    batt_text params_str = batt_m_codegen_fn_struct_ctor_params(arena, (&self->prog)->types, nt);
    batt_m_util__strbuf_StrBuf *ib = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(128), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_0 = nt.fields;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t k = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_FieldInfo f = _batt_it_0->ptr[_batt_i_0];
            if (k > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, ib, BATT_TEXT(", "));
            }
            batt_m_util__strbuf_StrBuf_push_text(arena, ib, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("."), batt_m_codegen_fn_c_name(arena, f.name), BATT_TEXT(" = "), batt_m_codegen_fn_c_name(arena, f.name) }, 4));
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
        BATT_TEXT("(batt_arena *, "),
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
        BATT_TEXT("(batt_arena *arena, "),
        params_str,
        BATT_TEXT(", const char *_batt_file, int _batt_line) {"),
    }, 17));
    {
        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_1 = nt.fields;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_FieldInfo f = _batt_it_1->ptr[_batt_i_1];
            if (batt_m_codegen_fn_is_refined_type(arena, (&self->prog)->types, f.typ)) {
                batt_text rkey = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &f.typ), __FILE__, __LINE__)->slice_key;
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    _BATT_CONTRACT_AT(_batt_pred_"), rkey, BATT_TEXT("(arena, "), batt_m_codegen_fn_c_name(arena, f.name), BATT_TEXT("), \"refinement failed: "), rkey, BATT_TEXT("\", _batt_file, _batt_line);") }, 7));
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
        batt_slice_m_batt_lang__ast_Param _batt_it_0 = ast_sig.pure_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__ast_Param p = _batt_it_0->ptr[_batt_i_0];
            batt_m_batt_lang__checker_Type pt = _batt_slice_get_m_batt_lang__checker_Type(sig.pure_params, i, __FILE__, __LINE__);
            if (batt_m_codegen_fn_is_refined_type(arena, (&self->prog)->types, pt)) {
                int64_t at = batt_add_i64((int64_t)ast_sig.effect_params->len, i);
                if (batt_text_eq(p.name, BATT_TEXT("_"))) {
                    _batt_mut_slice_set_text(self->contract_names, at, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_param_"), batt_i64_to_text(arena, at) }, 2), __FILE__, __LINE__);
                }
                batt_text name = batt_m_codegen_fn_param_c_name(arena, p.name, _batt_as_ro_slice_text(self->contract_names), at);
                batt_text rkey = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &pt), __FILE__, __LINE__)->slice_key;
                if (at_call_site) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_BATT_CONTRACT_AT(_batt_pred_"), rkey, BATT_TEXT("(arena, "), name, BATT_TEXT("), \"refinement failed: "), rkey, BATT_TEXT("\", _batt_file, _batt_line);") }, 8));
                } else {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
                    batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, p.pos.file, p.pos.line);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_BATT_CONTRACT(_batt_pred_"), rkey, BATT_TEXT("(arena, "), name, BATT_TEXT("), \"refinement failed: "), rkey, BATT_TEXT("\");") }, 8));
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
                }
            }
        }
    }
}

static void batt_m_codegen_Emitter_emit_contract_list(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__ast_Signature sig, batt_slice_m_batt_lang__ast_ContractClause contracts, batt_slice_m_batt_lang__checker_Condition conds, bool want_ensures, bool at_call_site, batt_text label, batt_text indent) {
    batt_mut_slice_text params = _batt_new_slice_cap_text(arena, batt_add_i64((int64_t)sig.effect_params->len, (int64_t)sig.pure_params->len), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_0 = sig.effect_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_Param p = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_text(params, p.name, __FILE__, __LINE__);
        }
    }
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_1 = sig.pure_params;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__ast_Param p = _batt_it_1->ptr[_batt_i_1];
            _batt_mut_slice_push_text(params, p.name, __FILE__, __LINE__);
        }
    }
    self->contract_params = _batt_as_ro_slice_text(params);
    {
        batt_slice_m_batt_lang__ast_ContractClause _batt_it_2 = contracts;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            int64_t i = (int64_t)_batt_i_2;
            batt_m_batt_lang__ast_ContractClause cl = _batt_it_2->ptr[_batt_i_2];
            if (cl.is_ensures == want_ensures) {
                batt_text saved_ind = self->cur_indent;
                self->cur_indent = indent;
                batt_m_batt_lang__checker_Condition checked = ((batt_m_batt_lang__checker_Condition){ .tag = batt_m_batt_lang__checker_Condition_tag_None });
                if (i < (int64_t)conds->len) {
                    checked = _batt_slice_get_m_batt_lang__checker_Condition(conds, i, __FILE__, __LINE__);
                }
                batt_text cond = batt_m_codegen_Emitter_emit_condition(arena, self, checked, cl.pos, BATT_TEXT("the contract"));
                self->cur_indent = saved_ind;
                batt_m_util__diag_Pos saved_pos = self->cur_pos;
                self->cur_pos = cl.pos;
                batt_text kind_s = BATT_TEXT("requires");
                if (want_ensures) {
                    kind_s = BATT_TEXT("ensures");
                }
                if (at_call_site) {
                    batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
                    batt_m_codegen_Emitter_mark_pos(arena, self, b, cl.pos);
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_BATT_CONTRACT_AT("), cond, BATT_TEXT(", \""), kind_s, BATT_TEXT(" failed: ") }, 6));
                    batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, label);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("\", _batt_file, _batt_line);"));
                    batt_m_codegen_fn_push_synthetic_line(arena, b, self->emit_lines, BATT_TEXT("<batt generated>"));
                } else if (self->in_no_contracts_guard) {
                    batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
                    batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, cl.pos.file, cl.pos.line);
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_BATT_CONTRACT("), cond, BATT_TEXT(", \""), kind_s, BATT_TEXT(" failed: ") }, 6));
                    batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, label);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("\");"));
                } else {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
                    batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
                    batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, cl.pos.file, cl.pos.line);
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_BATT_CONTRACT("), cond, BATT_TEXT(", \""), kind_s, BATT_TEXT(" failed: ") }, 6));
                    batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, label);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("\");"));
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
                }
                self->cur_pos = saved_pos;
            }
        }
    }
}

static void batt_m_codegen_Emitter_emit_func_contracts(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_FuncInfo fi, bool want_ensures, bool at_call_site, batt_text indent) {
    if (fi.entry_idx >= INT64_C(0)) {
        batt_m_batt_lang__checker_EntryInfo ed = _batt_slice_get_m_batt_lang__checker_EntryInfo((&self->prog)->entries, fi.entry_idx, __FILE__, __LINE__);
        batt_m_codegen_Emitter_emit_contract_list(arena, self, b, ed.decl.sig, ed.decl.contracts, ed.conds, want_ensures, at_call_site, fi.name, indent);
    }
    if (fi.has_header_decl && batt_m_codegen_fn_has_contract_kind(arena, fi.header_decl.contracts, want_ensures)) {
        batt_m_codegen_Emitter_emit_contract_list(arena, self, b, fi.header_decl.sig, fi.header_decl.contracts, fi.conds, want_ensures, at_call_site, fi.name, indent);
    }
    batt_m_codegen_Emitter_emit_contract_list(arena, self, b, fi.decl.sig, fi.decl.contracts, fi.conds, want_ensures, at_call_site, fi.name, indent);
}

static void batt_m_codegen_Emitter_setup_param_scope(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_Signature ast_sig, batt_m_batt_lang__checker_ResolvedSig sig) {
    self->vars = _batt_new_slice_cap_m_codegen_ScopeVar(arena, INT64_C(64), __FILE__, __LINE__);
    self->var_cnt = INT64_C(0);
    self->scope_level = INT64_C(0);
    _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_0 = ast_sig.effect_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__ast_Param p = _batt_it_0->ptr[_batt_i_0];
            _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, p.name, _batt_slice_get_m_batt_lang__checker_Type(sig.effect_params, i, __FILE__, __LINE__), __FILE__, __LINE__);
        }
    }
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_1 = ast_sig.pure_params;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t j = (int64_t)_batt_i_1;
            batt_m_batt_lang__ast_Param p = _batt_it_1->ptr[_batt_i_1];
            _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, p.name, _batt_slice_get_m_batt_lang__checker_Type(sig.pure_params, j, __FILE__, __LINE__), __FILE__, __LINE__);
        }
    }
    self->contract_names = _batt_new_slice_fill_text(arena, BATT_TEXT(""), self->var_cnt, __FILE__, __LINE__);
}

static void batt_m_codegen_Emitter_set_func_context(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncInfo fi) {
    batt_m_codegen_Emitter_set_decl_context(arena, self, fi.module_name, fi.decl.pos.file);
}

static void batt_m_codegen_Emitter_set_decl_context(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text module_name, batt_text file) {
    if (batt_text_is_empty(module_name)) {
        self->cur_mod_idx = batt_m_batt_lang__checker_no_module(arena);
        batt_m_codegen_Emitter_set_uses(arena, self, (&(&self->prog)->source_file)->uses);
        return;
    }
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_0 = (&(&self->prog)->modules)->list;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ModuleInfo m = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(m.name, module_name)) {
                self->cur_mod_idx = m.id;
                {
                    batt_slice_m_batt_lang__ast_SourceFile _batt_it_1 = m.mod_ast.files;
                    for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                        batt_m_batt_lang__ast_SourceFile sf = _batt_it_1->ptr[_batt_i_1];
                        if (batt_text_eq(sf.filename, file)) {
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

static bool batt_m_codegen_fn_is_arena_place_expr(batt_arena *, const batt_m_batt_lang__ast_Expr *expr) {
    const batt_m_batt_lang__ast_Expr *e = expr;
    while (true) {
        {
            const batt_m_batt_lang__ast_Expr *_batt_m_0 = e;
            if (_batt_m_0->tag == batt_m_batt_lang__ast_Expr_tag_Deref || _batt_m_0->tag == batt_m_batt_lang__ast_Expr_tag_Index) {
                return true;
            }
            if (_batt_m_0->tag == batt_m_batt_lang__ast_Expr_tag_Selector) {
                batt_m_batt_lang__ast_SelectorExpr s = _batt_m_0->data.Selector;
                if (s.arrow) {
                    return true;
                }
                e = s.x;
            }
            if (_batt_m_0->tag == batt_m_batt_lang__ast_Expr_tag_Paren) {
                batt_m_batt_lang__ast_ParenExpr p = _batt_m_0->data.Paren;
                e = p.expr;
            }
            if (_batt_m_0->tag != batt_m_batt_lang__ast_Expr_tag_Deref && _batt_m_0->tag != batt_m_batt_lang__ast_Expr_tag_Index && _batt_m_0->tag != batt_m_batt_lang__ast_Expr_tag_Selector && _batt_m_0->tag != batt_m_batt_lang__ast_Expr_tag_Paren) {
                break;
            }
        }
    }
    return false;
}

static batt_text batt_m_codegen_fn_deref_ptr_code(batt_arena *arena, batt_text pcode) {
    if (!batt_text_is_empty(pcode) && ((batt_text_byte(pcode, INT64_C(0)) == (uint8_t)42) || (batt_text_byte(pcode, INT64_C(0)) == (uint8_t)38))) {
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*("), pcode, BATT_TEXT(")") }, 3);
    }
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*"), pcode }, 2);
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_recv_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_SelectorExpr sel, bool *has_place_ptr, batt_text *place_ptr_code) {
    if (!sel.arrow && batt_m_codegen_fn_is_arena_place_expr(arena, sel.x)) {
        batt_m_codegen_EmittedPlace pl = batt_m_codegen_Emitter_emit_arena_place_ptr(arena, self, sel.x);
        batt_m_batt_lang__checker_Type pt = pl.typ;
        if ((!pl.is_mut && batt_m_batt_lang__checker_Type_is_ref(arena, &pt)) && batt_m_batt_lang__checker_Type_is_mut(arena, &pt)) {
            pt = batt_m_batt_lang__checker_Type_read_only(arena, &pt);
        }
        if (!batt_m_batt_lang__checker_Type_is_slice(arena, &pt) && !batt_m_batt_lang__checker_Type_is_ptr(arena, &pt)) {
            *has_place_ptr = true;
            *place_ptr_code = pl.ptr_code;
        }
        return batt_m_codegen_fn_eexpr(arena, batt_m_codegen_fn_deref_ptr_code(arena, pl.ptr_code), pt);
    }
    return batt_m_codegen_Emitter_emit_expr(arena, self, sel.x);
}

static batt_m_codegen_EmittedPlace batt_m_codegen_Emitter_emit_arena_place_ptr(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr) {
    if (self->has_chain_code) {
        self->has_chain_code = false;
        return self->chain_place;
    }
    batt_m_codegen_Emitter_emit_chain(arena, self, expr);
    return batt_m_codegen_Emitter_emit_place_node(arena, self, expr);
}

static void batt_m_codegen_Emitter_emit_chain(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr) {
    int64_t n = batt_m_batt_lang__ast_chain_len(arena, expr);
    while (n > INT64_C(0)) {
        const batt_m_batt_lang__ast_Expr *e = _batt_call_fn_batt_m_batt_lang__ast_chain_at(arena, expr, n, __FILE__, __LINE__);
        if (batt_m_codegen_fn_takes_place(arena, _batt_call_fn_batt_m_batt_lang__ast_chain_at(arena, expr, batt_sub_i64(n, INT64_C(1)), __FILE__, __LINE__)) && batt_m_codegen_fn_is_arena_place_expr(arena, e)) {
            batt_m_codegen_EmittedPlace pl = batt_m_codegen_Emitter_emit_place_node(arena, self, e);
            self->chain_place = pl;
        } else {
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_node(arena, self, e, ((batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Any }));
            self->chain_code = r;
        }
        self->has_chain_code = true;
        n = batt_sub_i64(n, INT64_C(1));
    }
}

static bool batt_m_codegen_fn_takes_place(batt_arena *, const batt_m_batt_lang__ast_Expr *e) {
    {
        const batt_m_batt_lang__ast_Expr *_batt_m_0 = e;
        switch (_batt_m_0->tag) {
        case batt_m_batt_lang__ast_Expr_tag_Selector: {
            batt_m_batt_lang__ast_SelectorExpr s = _batt_m_0->data.Selector;
            return !s.arrow;
        }
        case batt_m_batt_lang__ast_Expr_tag_Call: {
            batt_m_batt_lang__ast_CallExpr c = _batt_m_0->data.Call;
            {
                const batt_m_batt_lang__ast_Expr *_batt_m_1 = c.callee;
                if (_batt_m_1->tag == batt_m_batt_lang__ast_Expr_tag_Selector) {
                    batt_m_batt_lang__ast_SelectorExpr s = _batt_m_1->data.Selector;
                    return !s.arrow;
                }
            }
            return false;
        }
        default: {
            return false;
        }
        }
    }
}

static batt_m_codegen_EmittedPlace batt_m_codegen_Emitter_emit_place_node(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr) {
    {
        const batt_m_batt_lang__ast_Expr *_batt_m_0 = expr;
        switch (_batt_m_0->tag) {
        case batt_m_batt_lang__ast_Expr_tag_Paren: {
            batt_m_batt_lang__ast_ParenExpr e = _batt_m_0->data.Paren;
            return batt_m_codegen_Emitter_emit_arena_place_ptr(arena, self, e.expr);
        }
        case batt_m_batt_lang__ast_Expr_tag_Deref: {
            batt_m_batt_lang__ast_DerefExpr e = _batt_m_0->data.Deref;
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr(arena, self, e.expr);
            return (batt_m_codegen_EmittedPlace){
                .ptr_code = r.code,
                .typ = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &r.typ), __FILE__, __LINE__),
                .is_mut = batt_m_batt_lang__checker_Type_is_mut(arena, &r.typ),
            };
        }
        case batt_m_batt_lang__ast_Expr_tag_Index: {
            batt_m_batt_lang__ast_IndexExpr e = _batt_m_0->data.Index;
            batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, e.x);
            batt_m_codegen_EmittedExpr ir = batt_m_codegen_Emitter_emit_expr_expected(arena, self, e.index, (batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Of, .data = { .Of = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_i64_id(arena), __FILE__, __LINE__) } });
            return batt_m_codegen_Emitter_index_place(arena, self, xr, ir.code);
        }
        case batt_m_batt_lang__ast_Expr_tag_Selector: {
            batt_m_batt_lang__ast_SelectorExpr e = _batt_m_0->data.Selector;
            if (e.arrow) {
                batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, e.x);
                batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &xr.typ), __FILE__, __LINE__);
                batt_opt_i64 _batt_or_1 = batt_m_codegen_fn_find_field_idx(arena, *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__), e.name);
                int64_t _batt_orv_1 = _batt_or_1.ok ? _batt_or_1.value : INT64_C(0);
                int64_t fidx = _batt_orv_1;
                batt_m_batt_lang__checker_Type ft = _batt_slice_ptr_m_batt_lang__checker_FieldInfo(_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__)->fields, fidx, __FILE__, __LINE__)->typ;
                return (batt_m_codegen_EmittedPlace){
                    .ptr_code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("&"), batt_m_codegen_fn_field_code(arena, xr.code, true, e.name) }, 2),
                    .typ = ft,
                    .is_mut = batt_m_batt_lang__checker_Type_is_mut(arena, &xr.typ),
                };
            }
            batt_m_codegen_EmittedPlace base = batt_m_codegen_Emitter_emit_arena_place_ptr(arena, self, e.x);
            batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &base.typ), __FILE__, __LINE__);
            batt_opt_i64 _batt_or_2 = batt_m_codegen_fn_find_field_idx(arena, *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__), e.name);
            int64_t _batt_orv_2 = _batt_or_2.ok ? _batt_or_2.value : INT64_C(0);
            int64_t fidx = _batt_orv_2;
            batt_m_batt_lang__checker_Type ft = _batt_slice_ptr_m_batt_lang__checker_FieldInfo(_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__)->fields, fidx, __FILE__, __LINE__)->typ;
            return (batt_m_codegen_EmittedPlace){
                .ptr_code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("&"), batt_m_codegen_fn_field_code(arena, base.ptr_code, true, e.name) }, 2),
                .typ = ft,
                .is_mut = base.is_mut,
            };
        }
        default: {
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr(arena, self, expr);
            return (batt_m_codegen_EmittedPlace){
                .ptr_code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("&"), r.code }, 2),
                .typ = r.typ,
                .is_mut = false,
            };
        }
        }
    }
}

static batt_m_codegen_EmittedPlace batt_m_codegen_Emitter_index_place(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_EmittedExpr x, batt_text index) {
    batt_text sk = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &x.typ), __FILE__, __LINE__)->slice_key;
    batt_text fn_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_slice_ptr_"), sk }, 2);
    if (batt_m_batt_lang__checker_Type_is_mut(arena, &x.typ)) {
        batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_MUT_SLICE_PTR"), batt_m_batt_lang__checker_Type_id(arena, &x.typ));
        fn_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_mut_slice_ptr_"), sk }, 2);
    } else {
        batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_SLICE_PTR"), batt_m_batt_lang__checker_Type_id(arena, &x.typ));
    }
    return (batt_m_codegen_EmittedPlace){
        .ptr_code = batt_text_join(arena, (const batt_text[]){ fn_name, BATT_TEXT("("), x.code, BATT_TEXT(", "), index, BATT_TEXT(", __FILE__, __LINE__)") }, 6),
        .typ = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &x.typ), __FILE__, __LINE__),
        .is_mut = batt_m_batt_lang__checker_Type_is_mut(arena, &x.typ),
    };
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_index_value(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_EmittedExpr x, batt_text index) {
    batt_text sk = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &x.typ), __FILE__, __LINE__)->slice_key;
    batt_text fn_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_slice_get_"), sk }, 2);
    if (batt_m_batt_lang__checker_Type_is_mut(arena, &x.typ)) {
        batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_MUT_SLICE_GET"), batt_m_batt_lang__checker_Type_id(arena, &x.typ));
        fn_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_mut_slice_get_"), sk }, 2);
    } else {
        batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_SLICE_GET"), batt_m_batt_lang__checker_Type_id(arena, &x.typ));
    }
    return batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ fn_name, BATT_TEXT("("), x.code, BATT_TEXT(", "), index, BATT_TEXT(", __FILE__, __LINE__)") }, 6), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &x.typ), __FILE__, __LINE__));
}

static batt_text batt_m_codegen_fn_field_code(batt_arena *arena, batt_text base, bool arrow, batt_text name) {
    batt_text b = base;
    if (!batt_text_is_empty(b) && ((batt_text_byte(b, INT64_C(0)) == (uint8_t)42) || (batt_text_byte(b, INT64_C(0)) == (uint8_t)38))) {
        b = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), b, BATT_TEXT(")") }, 3);
    }
    if (arrow) {
        return batt_text_join(arena, (const batt_text[]){ b, BATT_TEXT("->"), batt_m_codegen_fn_c_name(arena, name) }, 3);
    }
    return batt_text_join(arena, (const batt_text[]){ b, BATT_TEXT("."), batt_m_codegen_fn_c_name(arena, name) }, 3);
}

static batt_m_codegen_EmittedExpr batt_m_codegen_fn_eexpr(batt_arena *, batt_text code, batt_m_batt_lang__checker_Type typ) {
    return (batt_m_codegen_EmittedExpr){ .code = code, .typ = typ, .is_opt = false };
}

static batt_text batt_m_codegen_Emitter_adapt_slice_ro(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text code, batt_m_batt_lang__checker_Type actual, batt_m_batt_lang__checker_Type target) {
    if (((batt_m_batt_lang__checker_Type_is_slice(arena, &actual) && batt_m_batt_lang__checker_Type_is_mut(arena, &actual)) && batt_m_batt_lang__checker_Type_is_slice(arena, &target)) && !batt_m_batt_lang__checker_Type_is_mut(arena, &target)) {
        batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_SLICE_AS_RO"), batt_m_batt_lang__checker_Type_id(arena, &actual));
        batt_text sk = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &actual), __FILE__, __LINE__)->slice_key;
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_as_ro_slice_"), sk, BATT_TEXT("("), code, BATT_TEXT(")") }, 5);
    }
    return code;
}

static batt_text batt_m_codegen_Emitter_emit_expr_as(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr, batt_m_batt_lang__checker_Type target) {
    batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, expr, (batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Of, .data = { .Of = target } });
    return batt_m_codegen_Emitter_adapt_slice_ro(arena, self, r.code, r.typ, target);
}

static batt_text batt_m_codegen_Emitter_checked_code(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text code, batt_m_batt_lang__checker_Type t) {
    if (!batt_m_codegen_fn_is_refined_type(arena, (&self->prog)->types, t)) {
        return code;
    }
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_checked_"), _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__)->slice_key, BATT_TEXT("(arena, "), code, BATT_TEXT(", __FILE__, __LINE__)") }, 5);
}

static bool batt_m_codegen_fn_has_inner_newline(batt_arena *, batt_text s) {
    return ((batt_text_len(s) > INT64_C(1)) && batt_text_contains(batt_text_sub(s, INT64_C(0), true, batt_sub_i64(batt_text_len(s), INT64_C(1))), BATT_TEXT("\n")));
}

static bool batt_m_codegen_Emitter_wraps_exprs(batt_arena *, const batt_m_codegen_Emitter *self) {
    return !self->emit_lines;
}

static batt_text batt_m_codegen_Emitter_variant_lit(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text cname, batt_text vname, batt_text payload) {
    if (!batt_text_contains(payload, BATT_TEXT("\n"))) {
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), cname, BATT_TEXT("){ .tag = "), cname, BATT_TEXT("_tag_"), vname, BATT_TEXT(", .data = { ."), batt_m_codegen_fn_c_name(arena, vname), BATT_TEXT(" = "), payload, BATT_TEXT(" } }") }, 11);
    }
    batt_text ind = self->cur_indent;
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), cname, BATT_TEXT("){\n"), ind, BATT_TEXT("    .tag = "), cname, BATT_TEXT("_tag_"), vname, BATT_TEXT(",\n"), ind, BATT_TEXT("    .data = {\n"), ind, BATT_TEXT("        ."), batt_m_codegen_fn_c_name(arena, vname), BATT_TEXT(" = "), batt_m_codegen_fn_indent_continuation(arena, payload, BATT_TEXT("        ")), BATT_TEXT(",\n"), ind, BATT_TEXT("    },\n"), ind, BATT_TEXT("}") }, 21);
}

static batt_text batt_m_codegen_Emitter_array_lit(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text ct, batt_slice_text items) {
    batt_m_util__strbuf_StrBuf *b = batt_m_util__strbuf_make(arena);
    batt_text ind = self->cur_indent;
    bool has_nl = false;
    {
        batt_slice_text _batt_it_0 = items;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_text it = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_contains(it, BATT_TEXT("\n"))) {
                has_nl = true;
            }
        }
    }
    if (has_nl) {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), ct, BATT_TEXT("){\n") }, 3));
        {
            batt_slice_text _batt_it_1 = items;
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                batt_text it = _batt_it_1->ptr[_batt_i_1];
                batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("    "), batt_m_codegen_fn_indent_continuation(arena, it, BATT_TEXT("    ")), BATT_TEXT(",\n") }, 4));
            }
        }
        batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("}") }, 2));
        return batt_m_util__strbuf_StrBuf_to_text(arena, b);
    }
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), ct, BATT_TEXT("){ ") }, 3));
    {
        batt_slice_text _batt_it_2 = items;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            int64_t i = (int64_t)_batt_i_2;
            batt_text it = _batt_it_2->ptr[_batt_i_2];
            if (i > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_m_util__strbuf_StrBuf_push_text(arena, b, it);
        }
    }
    batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" }"));
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

static int64_t batt_m_codegen_fn_struct_lit_inline_max(batt_arena *) {
    return INT64_C(80);
}

static batt_text batt_m_codegen_Emitter_struct_lit(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text cname, batt_slice_text inits) {
    int64_t total = INT64_C(0);
    bool has_nl = false;
    {
        batt_slice_text _batt_it_0 = inits;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_text init = _batt_it_0->ptr[_batt_i_0];
            total = batt_add_i64(batt_add_i64(total, batt_text_len(init)), INT64_C(2));
            if (batt_text_contains(init, BATT_TEXT("\n"))) {
                has_nl = true;
            }
        }
    }
    batt_m_util__strbuf_StrBuf *b = batt_m_util__strbuf_make(arena);
    if (has_nl || (batt_m_codegen_Emitter_wraps_exprs(arena, self) && (total > batt_m_codegen_fn_struct_lit_inline_max(arena)))) {
        batt_text ind = self->cur_indent;
        batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), cname, BATT_TEXT("){\n") }, 3));
        {
            batt_slice_text _batt_it_1 = inits;
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                batt_text init = _batt_it_1->ptr[_batt_i_1];
                batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("    "), batt_m_codegen_fn_indent_continuation(arena, init, BATT_TEXT("    ")), BATT_TEXT(",\n") }, 4));
            }
        }
        batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("}") }, 2));
        return batt_m_util__strbuf_StrBuf_to_text(arena, b);
    }
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), cname, BATT_TEXT("){ ") }, 3));
    {
        batt_slice_text _batt_it_2 = inits;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            int64_t i = (int64_t)_batt_i_2;
            batt_text init = _batt_it_2->ptr[_batt_i_2];
            if (i > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_m_util__strbuf_StrBuf_push_text(arena, b, init);
        }
    }
    batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(" }"));
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

static batt_text batt_m_codegen_fn_indent_continuation(batt_arena *arena, batt_text code, batt_text extra) {
    if (!batt_text_contains(code, BATT_TEXT("\n"))) {
        return code;
    }
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, batt_add_i64(batt_text_len(code), INT64_C(32)), __FILE__, __LINE__);
    {
        batt_text _batt_it_0 = code;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0.len; _batt_i_0++) {
            uint8_t ch = _batt_it_0.ptr[_batt_i_0];
            batt_m_util__strbuf_StrBuf_push_byte(arena, b, ch);
            if (ch == (uint8_t)10) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, extra);
            }
        }
    }
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

static batt_text batt_m_codegen_Emitter_text_lit(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text s) {
    batt_text base_indent = self->cur_indent;
    int64_t n = batt_text_len(s);
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, batt_add_i64(n, INT64_C(32)), __FILE__, __LINE__);
    if (!batt_m_codegen_Emitter_wraps_exprs(arena, self) || !batt_m_codegen_fn_has_inner_newline(arena, s)) {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("BATT_TEXT(\""));
        batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, s);
        batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("\")"));
        return batt_m_util__strbuf_StrBuf_to_text(arena, b);
    }
    batt_text line_ind = batt_text_join(arena, (const batt_text[]){ base_indent, BATT_TEXT("    ") }, 2);
    batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("BATT_TEXT(\n"));
    int64_t start = INT64_C(0);
    while (start < n) {
        int64_t chunk_end = n;
        {
            batt_opt_i64 _batt_m_0 = batt_text_index_byte(batt_text_sub(s, start, false, INT64_C(0)), (uint8_t)10);
            if (_batt_m_0.ok) {
                int64_t off = _batt_m_0.value;
                chunk_end = batt_add_i64(batt_add_i64(start, off), INT64_C(1));
            }
        }
        batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ line_ind, BATT_TEXT("\"") }, 2));
        batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, batt_text_sub(s, start, true, chunk_end));
        batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("\"\n"));
        start = chunk_end;
    }
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ base_indent, BATT_TEXT(")") }, 2));
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

static bool batt_m_codegen_fn_is_c_lvalue_expr(batt_arena *, const batt_m_batt_lang__ast_Expr *expr) {
    const batt_m_batt_lang__ast_Expr *e = expr;
    while (true) {
        {
            const batt_m_batt_lang__ast_Expr *_batt_m_0 = e;
            if (_batt_m_0->tag == batt_m_batt_lang__ast_Expr_tag_Ident || _batt_m_0->tag == batt_m_batt_lang__ast_Expr_tag_SelfExpr || _batt_m_0->tag == batt_m_batt_lang__ast_Expr_tag_Deref) {
                return true;
            }
            if (_batt_m_0->tag == batt_m_batt_lang__ast_Expr_tag_Selector) {
                batt_m_batt_lang__ast_SelectorExpr s = _batt_m_0->data.Selector;
                if (s.arrow) {
                    return true;
                }
                e = s.x;
            }
            if (_batt_m_0->tag != batt_m_batt_lang__ast_Expr_tag_Ident && _batt_m_0->tag != batt_m_batt_lang__ast_Expr_tag_SelfExpr && _batt_m_0->tag != batt_m_batt_lang__ast_Expr_tag_Deref && _batt_m_0->tag != batt_m_batt_lang__ast_Expr_tag_Selector) {
                break;
            }
        }
    }
    return false;
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_expr(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr) {
    return batt_m_codegen_Emitter_emit_expr_expected(arena, self, expr, ((batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Any }));
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_expr_expected(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr, batt_m_batt_lang__checker_Expected exp) {
    if (self->has_chain_code) {
        self->has_chain_code = false;
        return self->chain_code;
    }
    batt_m_codegen_Emitter_emit_chain(arena, self, expr);
    return batt_m_codegen_Emitter_emit_expr_node(arena, self, expr, exp);
}

static batt_text batt_m_codegen_fn_paren_code(batt_arena *arena, batt_text code) {
    if (batt_text_len(batt_m_codegen_fn_strip_outer_parens(arena, code)) < batt_text_len(code)) {
        return code;
    }
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), code, BATT_TEXT(")") }, 3);
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_join_or(batt_arena *arena, batt_m_codegen_Emitter *self, batt_mut_slice_m_codegen_OrLeft lefts, batt_m_codegen_EmittedExpr last) {
    batt_m_codegen_EmittedExpr r = last;
    int64_t i = (int64_t)lefts->len;
    while (i > INT64_C(0)) {
        i = batt_sub_i64(i, INT64_C(1));
        batt_text rhs_pre = batt_m_util__strbuf_StrBuf_to_text(arena, self->pre_stmts);
        self->pre_stmts = _batt_mut_slice_ptr_m_codegen_OrLeft(lefts, i, __FILE__, __LINE__)->pre;
        self->cur_indent = _batt_mut_slice_ptr_m_codegen_OrLeft(lefts, i, __FILE__, __LINE__)->ind;
        r = batt_m_codegen_Emitter_emit_or(arena, self, _batt_mut_slice_ptr_m_codegen_OrLeft(lefts, i, __FILE__, __LINE__)->r, r, rhs_pre);
    }
    return r;
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_or(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_EmittedExpr lr, batt_m_codegen_EmittedExpr rr, batt_text rhs_pre) {
    batt_m_batt_lang__checker_Type res_t = lr.typ;
    if ((((batt_m_batt_lang__checker_Type_is_slice(arena, &lr.typ) && batt_m_batt_lang__checker_Type_is_mut(arena, &lr.typ)) && batt_m_batt_lang__checker_Type_is_slice(arena, &rr.typ)) && !batt_m_batt_lang__checker_Type_is_mut(arena, &rr.typ)) || (((batt_m_batt_lang__checker_Type_is_ptr(arena, &lr.typ) && batt_m_batt_lang__checker_Type_is_mut(arena, &lr.typ)) && batt_m_batt_lang__checker_Type_is_ptr(arena, &rr.typ)) && !batt_m_batt_lang__checker_Type_is_mut(arena, &rr.typ))) {
        res_t = rr.typ;
    }
    if (!batt_m_batt_lang__checker_TypeId_eq(arena, (const batt_m_batt_lang__checker_TypeId[1]){ batt_m_batt_lang__checker_Type_id(arena, &lr.typ) }, batt_m_batt_lang__checker_Type_id(arena, &rr.typ))) {
        res_t = _batt_call_fn_batt_m_batt_lang__checker_Type_with_id(arena, &res_t, _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &res_t), __FILE__, __LINE__), __FILE__, __LINE__);
    }
    batt_text lhs_opt_ct = batt_m_codegen_Emitter_register_opt_helper(arena, self, lr.typ);
    int64_t seq = self->match_seq;
    self->match_seq = batt_add_i64(seq, INT64_C(1));
    batt_text ovar = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_or_"), batt_i64_to_text(arena, seq) }, 2);
    batt_text vvar = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_orv_"), batt_i64_to_text(arena, seq) }, 2);
    batt_text ind = self->cur_indent;
    batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, batt_m_codegen_fn_fmt_param_decl(arena, lhs_opt_ct, ovar), BATT_TEXT(" = "), lr.code, BATT_TEXT(";") }, 5));
    if (rr.is_opt) {
        batt_text res_opt_ct = batt_m_codegen_Emitter_register_opt_helper(arena, self, res_t);
        batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, batt_m_codegen_fn_fmt_param_decl(arena, res_opt_ct, vvar), BATT_TEXT(";") }, 3));
        batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("if ("), ovar, BATT_TEXT(".ok) {") }, 4));
        if (batt_text_eq(lhs_opt_ct, res_opt_ct)) {
            batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("    "), vvar, BATT_TEXT(" = "), ovar, BATT_TEXT(";") }, 6));
        } else {
            batt_text av = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, batt_text_join(arena, (const batt_text[]){ ovar, BATT_TEXT(".value") }, 2), lr.typ, res_t);
            batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("    "), vvar, BATT_TEXT(" = ("), res_opt_ct, BATT_TEXT("){ .ok = true, .value = "), av, BATT_TEXT(" };") }, 8));
        }
        batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("} else {") }, 2));
        if (!batt_text_is_empty(rhs_pre)) {
            batt_m_util__strbuf_StrBuf_push_text(arena, self->pre_stmts, rhs_pre);
        }
        batt_text rhs_opt_ct = batt_m_codegen_Emitter_register_opt_helper(arena, self, rr.typ);
        if (batt_text_eq(rhs_opt_ct, res_opt_ct)) {
            batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("    "), vvar, BATT_TEXT(" = "), rr.code, BATT_TEXT(";") }, 6));
        } else {
            batt_text rvar = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_orr_"), batt_i64_to_text(arena, seq) }, 2);
            batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("    "), batt_m_codegen_fn_fmt_param_decl(arena, rhs_opt_ct, rvar), BATT_TEXT(" = "), rr.code, BATT_TEXT(";") }, 6));
            batt_text rav = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, batt_text_join(arena, (const batt_text[]){ rvar, BATT_TEXT(".value") }, 2), rr.typ, res_t);
            batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("    "), vvar, BATT_TEXT(" = "), rvar, BATT_TEXT(".ok ? ("), res_opt_ct, BATT_TEXT("){ .ok = true, .value = "), rav, BATT_TEXT(" } : ("), res_opt_ct, BATT_TEXT("){ .ok = false };") }, 12));
        }
        batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("}") }, 2));
        return (batt_m_codegen_EmittedExpr){ .code = vvar, .typ = res_t, .is_opt = true };
    }
    batt_text res_ct = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, res_t);
    batt_text lhs_val = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, batt_text_join(arena, (const batt_text[]){ ovar, BATT_TEXT(".value") }, 2), lr.typ, res_t);
    batt_text rhs_val = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, rr.code, rr.typ, res_t);
    if (batt_text_is_empty(rhs_pre)) {
        batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, batt_m_codegen_fn_fmt_param_decl(arena, res_ct, vvar), BATT_TEXT(" = "), ovar, BATT_TEXT(".ok ? "), lhs_val, BATT_TEXT(" : "), rhs_val, BATT_TEXT(";") }, 9));
    } else {
        batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, batt_m_codegen_fn_fmt_param_decl(arena, res_ct, vvar), BATT_TEXT(";") }, 3));
        batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("if ("), ovar, BATT_TEXT(".ok) {") }, 4));
        batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("    "), vvar, BATT_TEXT(" = "), lhs_val, BATT_TEXT(";") }, 6));
        batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("} else {") }, 2));
        batt_m_util__strbuf_StrBuf_push_text(arena, self->pre_stmts, rhs_pre);
        batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("    "), vvar, BATT_TEXT(" = "), rhs_val, BATT_TEXT(";") }, 6));
        batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("}") }, 2));
    }
    return batt_m_codegen_fn_eexpr(arena, vvar, res_t);
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_expr_node(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *expr, batt_m_batt_lang__checker_Expected exp) {
    {
        const batt_m_batt_lang__ast_Expr *_batt_m_0 = expr;
        switch (_batt_m_0->tag) {
        case batt_m_batt_lang__ast_Expr_tag_Ident: {
            batt_m_batt_lang__ast_IdentExpr e = _batt_m_0->data.Ident;
            {
                batt_opt_m_codegen_EmittedExpr _batt_m_1 = batt_m_codegen_Emitter_find_source_var(arena, self, e);
                if (_batt_m_1.ok) {
                    batt_m_codegen_EmittedExpr v = _batt_m_1.value;
                    return v;
                }
            }
            {
                batt_opt_m_batt_lang__checker_FuncId _batt_m_2 = batt_m_codegen_Emitter_find_cur_func(arena, self, e.name);
                if (_batt_m_2.ok) {
                    batt_m_batt_lang__checker_FuncId fid = _batt_m_2.value;
                    batt_text sym = _batt_call_fn_batt_m_codegen_Emitter_emit_fnval_ref(arena, self, fid, __FILE__, __LINE__);
                    return batt_m_codegen_Emitter_fn_value(arena, self, e.pos, sym, _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, fid, __FILE__, __LINE__)->sig);
                }
            }
            return batt_m_codegen_fn_eexpr(arena, e.name, ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }));
        }
        case batt_m_batt_lang__ast_Expr_tag_Result: {
            batt_m_util__diag_Pos pos = _batt_m_0->data.Result;
            batt_m_codegen_Emitter_fail_ir(arena, self, pos, BATT_TEXT("'result' outside a contract"));
            return batt_m_codegen_fn_eexpr(arena, BATT_TEXT(""), ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }));
        }
        case batt_m_batt_lang__ast_Expr_tag_SelfExpr: {
            batt_m_batt_lang__checker_FuncInfo fi = *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, self->cur_func_id, __FILE__, __LINE__);
            batt_m_batt_lang__checker_Type st = _batt_call_fn_batt_m_batt_lang__checker_ptr_type(arena, fi.recv_type_id, fi.recv_mutate, __FILE__, __LINE__);
            return batt_m_codegen_fn_eexpr(arena, BATT_TEXT("self"), st);
        }
        case batt_m_batt_lang__ast_Expr_tag_Int: {
            batt_m_batt_lang__ast_IntLit e = _batt_m_0->data.Int;
            batt_m_batt_lang__checker_Type want = batt_m_batt_lang__checker_Expected_or_else(arena, &exp, ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }));
            if (batt_m_batt_lang__checker_Type_is_value(arena, &want)) {
                batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &want), __FILE__, __LINE__);
                if (_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_U8) {
                    return batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(uint8_t)"), e.value }, 2), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_u8_id(arena), __FILE__, __LINE__));
                }
            }
            return batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("INT64_C("), e.value, BATT_TEXT(")") }, 3), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_i64_id(arena), __FILE__, __LINE__));
        }
        case batt_m_batt_lang__ast_Expr_tag_Byte: {
            batt_m_batt_lang__ast_ByteLit e = _batt_m_0->data.Byte;
            return batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(uint8_t)"), batt_u8_to_text(arena, e.value) }, 2), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_u8_id(arena), __FILE__, __LINE__));
        }
        case batt_m_batt_lang__ast_Expr_tag_Bool: {
            batt_m_batt_lang__ast_BoolLit e = _batt_m_0->data.Bool;
            if (e.value) {
                return batt_m_codegen_fn_eexpr(arena, BATT_TEXT("true"), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_bool_id(arena), __FILE__, __LINE__));
            }
            return batt_m_codegen_fn_eexpr(arena, BATT_TEXT("false"), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_bool_id(arena), __FILE__, __LINE__));
        }
        case batt_m_batt_lang__ast_Expr_tag_String: {
            batt_m_batt_lang__ast_StringLit e = _batt_m_0->data.String;
            return batt_m_codegen_fn_eexpr(arena, batt_m_codegen_Emitter_text_lit(arena, self, e.value), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_text_id(arena), __FILE__, __LINE__));
        }
        case batt_m_batt_lang__ast_Expr_tag_NoneLit: {
            return batt_m_codegen_fn_eexpr(arena, BATT_TEXT(""), ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }));
        }
        case batt_m_batt_lang__ast_Expr_tag_Embed: {
            batt_m_batt_lang__ast_EmbedExpr e = _batt_m_0->data.Embed;
            batt_text owner_pkg = BATT_TEXT("");
            if (!batt_m_batt_lang__checker_ModuleId_is_none(arena, &self->cur_mod_idx)) {
                owner_pkg = (&_batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &(&self->prog)->modules, self->cur_mod_idx, __FILE__, __LINE__)->mod_ast)->pkg_name;
            }
            int64_t found_idx = batt_neg_i64(INT64_C(1));
            {
                batt_slice_m_batt_lang__loader_EmbedAsset _batt_it_3 = (&self->prog)->embeds;
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                    int64_t ei = (int64_t)_batt_i_3;
                    batt_m_batt_lang__loader_EmbedAsset emb = _batt_it_3->ptr[_batt_i_3];
                    if (batt_text_eq(emb.pkg_name, owner_pkg) && batt_text_eq(emb.rel_path, e.path)) {
                        found_idx = ei;
                        break;
                    }
                }
            }
            batt_m_batt_lang__checker_Type out_typ = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_text_id(arena), __FILE__, __LINE__);
            if (e.is_bytes) {
                out_typ = _batt_call_fn_batt_m_batt_lang__checker_slice_type(arena, batt_m_batt_lang__checker_u8_id(arena), false, __FILE__, __LINE__);
            }
            return batt_m_codegen_fn_eexpr(arena, batt_m_codegen_Emitter_embed_code(arena, self, found_idx, e.is_bytes), out_typ);
        }
        case batt_m_batt_lang__ast_Expr_tag_Interp: {
            batt_m_batt_lang__ast_InterpExpr e = _batt_m_0->data.Interp;
            bool is_ml = false;
            {
                batt_slice_text _batt_it_4 = e.parts;
                for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                    batt_text part = _batt_it_4->ptr[_batt_i_4];
                    if (batt_m_codegen_Emitter_wraps_exprs(arena, self) && batt_m_codegen_fn_has_inner_newline(arena, part)) {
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
            int64_t max_parts = batt_add_i64((int64_t)e.parts->len, (int64_t)e.exprs->len);
            batt_mut_slice_text items = _batt_new_slice_fill_text(arena, BATT_TEXT(""), max_parts, __FILE__, __LINE__);
            int64_t cnt = INT64_C(0);
            {
                batt_slice_text _batt_it_5 = e.parts;
                for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5->len; _batt_i_5++) {
                    int64_t i = (int64_t)_batt_i_5;
                    batt_text part = _batt_it_5->ptr[_batt_i_5];
                    if (!batt_text_is_empty(part)) {
                        _batt_mut_slice_set_text(items, cnt, batt_m_codegen_Emitter_text_lit(arena, self, part), __FILE__, __LINE__);
                        cnt = batt_add_i64(cnt, INT64_C(1));
                    }
                    if (i < (int64_t)e.exprs->len) {
                        batt_m_codegen_EmittedExpr er = batt_m_codegen_Emitter_emit_expr(arena, self, _batt_new_m_batt_lang__ast_Expr(arena, _batt_slice_get_m_batt_lang__ast_Expr(e.exprs, i, __FILE__, __LINE__)));
                        if (batt_text_contains(er.code, BATT_TEXT("\n"))) {
                            is_ml = true;
                        }
                        if (batt_m_batt_lang__checker_Type_is_slice(arena, &er.typ)) {
                            if (batt_m_batt_lang__checker_Type_is_mut(arena, &er.typ)) {
                                _batt_mut_slice_set_text(items, cnt, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_mut_u8_slice_to_text(arena, "), er.code, BATT_TEXT(")") }, 3), __FILE__, __LINE__);
                            } else {
                                _batt_mut_slice_set_text(items, cnt, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_u8_slice_to_text(arena, "), er.code, BATT_TEXT(")") }, 3), __FILE__, __LINE__);
                            }
                        } else {
                            batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &er.typ), __FILE__, __LINE__);
                            batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__);
                            batt_opt_i64 _batt_or_6 = batt_m_codegen_fn_find_op_idx(arena, nt, BATT_TEXT("to_text"));
                            int64_t _batt_orv_6 = _batt_or_6.ok ? _batt_or_6.value : INT64_C(0);
                            int64_t oidx = _batt_orv_6;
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
                                batt_m_batt_lang__checker_FuncInfo mfi = *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, op.func_id, __FILE__, __LINE__);
                                batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, u, __FILE__, __LINE__));
                                if (batt_m_codegen_fn_func_needs_wrapper(arena, self->prog, mfi)) {
                                    _batt_mut_slice_set_text(items, cnt, batt_text_join(arena, (const batt_text[]){ _batt_call_fn_batt_m_codegen_Emitter_wrapper_name(arena, self, op.func_id, __FILE__, __LINE__), BATT_TEXT("(arena, ("), batt_m_codegen_Emitter_array_lit(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("const "), ct, BATT_TEXT("[1]") }, 3), _batt_as_ro_slice_text(_batt_new_slice_copy_text(arena, (const batt_text[]){ batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), er.code, BATT_TEXT(")") }, 3) }, 1))), BATT_TEXT("), __FILE__, __LINE__)") }, 4), __FILE__, __LINE__);
                                } else {
                                    _batt_mut_slice_set_text(items, cnt, batt_text_join(arena, (const batt_text[]){ mfi.cname, BATT_TEXT("(arena, ("), batt_m_codegen_Emitter_array_lit(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("const "), ct, BATT_TEXT("[1]") }, 3), _batt_as_ro_slice_text(_batt_new_slice_copy_text(arena, (const batt_text[]){ batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), er.code, BATT_TEXT(")") }, 3) }, 1))), BATT_TEXT("))") }, 4), __FILE__, __LINE__);
                                }
                            }
                        }
                        cnt = batt_add_i64(cnt, INT64_C(1));
                    }
                }
            }
            self->cur_indent = saved_ind;
            if (cnt == INT64_C(0)) {
                return batt_m_codegen_fn_eexpr(arena, BATT_TEXT("BATT_TEXT(\"\")"), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_text_id(arena), __FILE__, __LINE__));
            }
            if (cnt == INT64_C(1)) {
                return batt_m_codegen_fn_eexpr(arena, _batt_mut_slice_get_text(items, INT64_C(0), __FILE__, __LINE__), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_text_id(arena), __FILE__, __LINE__));
            }
            batt_m_util__strbuf_StrBuf *jb = batt_m_util__strbuf_make(arena);
            if (is_ml) {
                batt_m_util__strbuf_StrBuf_push_text(arena, jb, BATT_TEXT("batt_text_join(arena, (const batt_text[]){\n"));
                {
                    int64_t _batt_e_7 = cnt;
                    for (int64_t k = INT64_C(0); k < _batt_e_7; k++) {
                        batt_m_util__strbuf_StrBuf_push_text(arena, jb, batt_text_join(arena, (const batt_text[]){ item_ind, _batt_mut_slice_get_text(items, k, __FILE__, __LINE__), BATT_TEXT(",\n") }, 3));
                    }
                }
                batt_m_util__strbuf_StrBuf_push_text(arena, jb, batt_text_join(arena, (const batt_text[]){ saved_ind, BATT_TEXT("}, "), batt_i64_to_text(arena, cnt), BATT_TEXT(")") }, 4));
            } else {
                batt_m_util__strbuf_StrBuf_push_text(arena, jb, BATT_TEXT("batt_text_join(arena, (const batt_text[]){ "));
                {
                    int64_t _batt_e_8 = cnt;
                    for (int64_t k = INT64_C(0); k < _batt_e_8; k++) {
                        if (k > INT64_C(0)) {
                            batt_m_util__strbuf_StrBuf_push_text(arena, jb, BATT_TEXT(", "));
                        }
                        batt_m_util__strbuf_StrBuf_push_text(arena, jb, _batt_mut_slice_get_text(items, k, __FILE__, __LINE__));
                    }
                }
                batt_m_util__strbuf_StrBuf_push_text(arena, jb, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" }, "), batt_i64_to_text(arena, cnt), BATT_TEXT(")") }, 3));
            }
            return batt_m_codegen_fn_eexpr(arena, batt_m_util__strbuf_StrBuf_to_text(arena, jb), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_text_id(arena), __FILE__, __LINE__));
        }
        case batt_m_batt_lang__ast_Expr_tag_Paren: {
            batt_m_batt_lang__ast_ParenExpr e = _batt_m_0->data.Paren;
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, e.expr, exp);
            return (batt_m_codegen_EmittedExpr){
                .code = batt_m_codegen_fn_paren_code(arena, r.code),
                .typ = r.typ,
                .is_opt = r.is_opt,
            };
        }
        case batt_m_batt_lang__ast_Expr_tag_OrElse: {
            batt_m_batt_lang__ast_OrElseExpr e = _batt_m_0->data.OrElse;
            batt_slice_m_batt_lang__ast_OrElseExpr parts = batt_m_batt_lang__ast_or_chain(arena, e);
            batt_mut_slice_m_codegen_OrLeft lefts = _batt_new_slice_cap_m_codegen_OrLeft(arena, (int64_t)parts->len, __FILE__, __LINE__);
            batt_m_batt_lang__checker_Expected want = exp;
            {
                batt_slice_m_batt_lang__ast_OrElseExpr _batt_it_9 = parts;
                for (size_t _batt_i_9 = 0; _batt_i_9 < _batt_it_9->len; _batt_i_9++) {
                    batt_m_batt_lang__ast_OrElseExpr p = _batt_it_9->ptr[_batt_i_9];
                    batt_m_codegen_EmittedExpr lr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, p.expr, want);
                    want = (batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Of, .data = { .Of = lr.typ } };
                    _batt_mut_slice_push_m_codegen_OrLeft(lefts, (batt_m_codegen_OrLeft){ .r = lr, .pre = self->pre_stmts, .ind = self->cur_indent }, __FILE__, __LINE__);
                    self->pre_stmts = batt_m_util__strbuf_make(arena);
                    self->cur_indent = batt_text_join(arena, (const batt_text[]){ self->cur_indent, BATT_TEXT("    ") }, 2);
                }
            }
            return batt_m_codegen_Emitter_join_or(arena, self, lefts, batt_m_codegen_Emitter_emit_expr_expected(arena, self, _batt_slice_ptr_m_batt_lang__ast_OrElseExpr(parts, batt_sub_i64((int64_t)parts->len, INT64_C(1)), __FILE__, __LINE__)->fallback, want));
        }
        case batt_m_batt_lang__ast_Expr_tag_Deref: {
            batt_m_batt_lang__ast_DerefExpr e = _batt_m_0->data.Deref;
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr(arena, self, e.expr);
            return batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*"), r.code }, 2), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &r.typ), __FILE__, __LINE__));
        }
        case batt_m_batt_lang__ast_Expr_tag_Unary: {
            batt_m_batt_lang__ast_UnaryExpr e = _batt_m_0->data.Unary;
            if (e.op == batt_m_batt_lang__token_Kind_Bang) {
                batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, e.expr, (batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Of, .data = { .Of = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_bool_id(arena), __FILE__, __LINE__) } });
                return batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("!"), r.code }, 2), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_bool_id(arena), __FILE__, __LINE__));
            }
            if (e.op == batt_m_batt_lang__token_Kind_Amp) {
                batt_m_codegen_EmittedPlace pl = batt_m_codegen_Emitter_emit_arena_place_ptr(arena, self, e.expr);
                batt_m_batt_lang__checker_Type ptr_t = _batt_call_fn_batt_m_batt_lang__checker_ptr_type(arena, batt_m_batt_lang__checker_Type_id(arena, &pl.typ), pl.is_mut, __FILE__, __LINE__);
                return batt_m_codegen_fn_eexpr(arena, pl.ptr_code, ptr_t);
            }
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, e.expr, (batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Of, .data = { .Of = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_i64_id(arena), __FILE__, __LINE__) } });
            return batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_neg_i64("), r.code, BATT_TEXT(")") }, 3), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_i64_id(arena), __FILE__, __LINE__));
        }
        case batt_m_batt_lang__ast_Expr_tag_New: {
            batt_m_batt_lang__ast_NewExpr e = _batt_m_0->data.New;
            batt_m_batt_lang__checker_Expected inner = ((batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Any });
            bool is_mut = true;
            {
                batt_opt_m_batt_lang__checker_Ref _batt_m_10 = batt_m_batt_lang__checker_Expected_pointee(arena, &exp);
                if (_batt_m_10.ok) {
                    batt_m_batt_lang__checker_Ref want = _batt_m_10.value;
                    inner = (batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Of, .data = { .Of = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, want.id, __FILE__, __LINE__) } };
                    is_mut = want.is_mut;
                }
            }
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, e.expr, inner);
            batt_m_batt_lang__checker_Type elem_t = batt_m_batt_lang__checker_Expected_or_else(arena, &inner, r.typ);
            batt_text val_code = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, r.code, r.typ, elem_t);
            batt_text helper = batt_m_codegen_Emitter_register_new_helper(arena, self, elem_t);
            batt_m_batt_lang__checker_Type ptr_t = _batt_call_fn_batt_m_batt_lang__checker_ptr_type(arena, batt_m_batt_lang__checker_Type_id(arena, &elem_t), is_mut, __FILE__, __LINE__);
            return batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ helper, BATT_TEXT("(arena, "), batt_m_codegen_Emitter_checked_code(arena, self, val_code, elem_t), BATT_TEXT(")") }, 4), ptr_t);
        }
        case batt_m_batt_lang__ast_Expr_tag_NewSlice: {
            batt_m_batt_lang__ast_NewSliceExpr e = _batt_m_0->data.NewSlice;
            batt_m_batt_lang__checker_Expected elem = ((batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Any });
            bool is_mut = true;
            {
                batt_opt_m_batt_lang__checker_Ref _batt_m_11 = batt_m_batt_lang__checker_Expected_slice_of(arena, &exp);
                if (_batt_m_11.ok) {
                    batt_m_batt_lang__checker_Ref want = _batt_m_11.value;
                    elem = (batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Of, .data = { .Of = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, want.id, __FILE__, __LINE__) } };
                    is_mut = want.is_mut;
                }
            }
            {
                batt_m_batt_lang__ast_OptExpr _batt_m_12 = e.init;
                switch (_batt_m_12.tag) {
                case batt_m_batt_lang__ast_OptExpr_tag_Some: {
                    const batt_m_batt_lang__ast_Expr *init_e = _batt_m_12.data.Some;
                    batt_m_codegen_EmittedExpr ir = batt_m_codegen_Emitter_emit_expr_expected(arena, self, init_e, elem);
                    batt_m_batt_lang__checker_Type final_et = batt_m_batt_lang__checker_Expected_or_else(arena, &elem, ir.typ);
                    batt_text init_code = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, ir.code, ir.typ, final_et);
                    batt_text len_code = BATT_TEXT("0");
                    {
                        batt_m_batt_lang__ast_OptExpr _batt_m_13 = e.len_expr;
                        if (_batt_m_13.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                            const batt_m_batt_lang__ast_Expr *le = _batt_m_13.data.Some;
                            batt_m_codegen_EmittedExpr lr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, le, (batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Of, .data = { .Of = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_i64_id(arena), __FILE__, __LINE__) } });
                            len_code = lr.code;
                        }
                    }
                    batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_NEW_SLICE_FILL"), batt_m_batt_lang__checker_Type_id(arena, &final_et));
                    batt_text sk = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &final_et), __FILE__, __LINE__)->slice_key;
                    batt_text code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_slice_fill_"), sk, BATT_TEXT("(arena, "), batt_m_codegen_Emitter_checked_code(arena, self, init_code, final_et), BATT_TEXT(", "), len_code, BATT_TEXT(", __FILE__, __LINE__)") }, 7);
                    batt_m_batt_lang__checker_Type res_t = _batt_call_fn_batt_m_batt_lang__checker_slice_type(arena, batt_m_batt_lang__checker_Type_id(arena, &final_et), is_mut, __FILE__, __LINE__);
                    if (!is_mut) {
                        batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_SLICE_AS_RO"), batt_m_batt_lang__checker_Type_id(arena, &final_et));
                        code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_as_ro_slice_"), sk, BATT_TEXT("("), code, BATT_TEXT(")") }, 5);
                    }
                    return batt_m_codegen_fn_eexpr(arena, code, res_t);
                }
                case batt_m_batt_lang__ast_OptExpr_tag_None: {
                    {
                        batt_m_batt_lang__ast_OptExpr _batt_m_14 = e.len_expr;
                        if (_batt_m_14.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                            const batt_m_batt_lang__ast_Expr *cap_e = _batt_m_14.data.Some;
                            batt_m_batt_lang__checker_Expected _batt_m_15 = elem;
                            if (_batt_m_15.tag != batt_m_batt_lang__checker_Expected_tag_Of) {
                                batt_m_codegen_Emitter_fail_ir(arena, self, e.pos, BATT_TEXT("a slice is built, but no type is asked for"));
                                return batt_m_codegen_fn_eexpr(arena, BATT_TEXT(""), ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }));
                            }
                            batt_m_batt_lang__checker_Type elem_t = _batt_m_15.data.Of;
                            batt_m_codegen_EmittedExpr cr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, cap_e, (batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Of, .data = { .Of = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_i64_id(arena), __FILE__, __LINE__) } });
                            batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_NEW_SLICE_CAP"), batt_m_batt_lang__checker_Type_id(arena, &elem_t));
                            batt_text sk = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &elem_t), __FILE__, __LINE__)->slice_key;
                            batt_m_batt_lang__checker_Type res_t = _batt_call_fn_batt_m_batt_lang__checker_slice_type(arena, batt_m_batt_lang__checker_Type_id(arena, &elem_t), true, __FILE__, __LINE__);
                            return batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_slice_cap_"), sk, BATT_TEXT("(arena, "), cr.code, BATT_TEXT(", __FILE__, __LINE__)") }, 5), res_t);
                        }
                    }
                    batt_opt_m_batt_lang__ast_Expr _batt_m_16 = _batt_slice_first_m_batt_lang__ast_Expr(e.elems);
                    if (!_batt_m_16.ok) {
                        batt_m_batt_lang__checker_Expected _batt_m_17 = elem;
                        if (_batt_m_17.tag != batt_m_batt_lang__checker_Expected_tag_Of) {
                            batt_m_codegen_Emitter_fail_ir(arena, self, e.pos, BATT_TEXT("a slice is built, but no type is asked for"));
                            return batt_m_codegen_fn_eexpr(arena, BATT_TEXT(""), ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }));
                        }
                        batt_m_batt_lang__checker_Type elem_t = _batt_m_17.data.Of;
                        batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_NEW_SLICE_EMPTY"), batt_m_batt_lang__checker_Type_id(arena, &elem_t));
                        batt_text sk = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &elem_t), __FILE__, __LINE__)->slice_key;
                        batt_text code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_slice_empty_"), sk, BATT_TEXT("(arena)") }, 3);
                        batt_m_batt_lang__checker_Type res_t = _batt_call_fn_batt_m_batt_lang__checker_slice_type(arena, batt_m_batt_lang__checker_Type_id(arena, &elem_t), is_mut, __FILE__, __LINE__);
                        if (!is_mut) {
                            batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_SLICE_AS_RO"), batt_m_batt_lang__checker_Type_id(arena, &elem_t));
                            code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_as_ro_slice_"), sk, BATT_TEXT("("), code, BATT_TEXT(")") }, 5);
                        }
                        return batt_m_codegen_fn_eexpr(arena, code, res_t);
                    }
                    batt_m_batt_lang__ast_Expr first_elem = _batt_m_16.value;
                    batt_m_codegen_EmittedExpr first_r = batt_m_codegen_Emitter_emit_expr_expected(arena, self, _batt_new_m_batt_lang__ast_Expr(arena, first_elem), elem);
                    batt_m_batt_lang__checker_Type final_et = batt_m_batt_lang__checker_Expected_or_else(arena, &elem, first_r.typ);
                    batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_NEW_SLICE_COPY"), batt_m_batt_lang__checker_Type_id(arena, &final_et));
                    batt_text sk = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &final_et), __FILE__, __LINE__)->slice_key;
                    batt_text elem_ct = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, final_et);
                    batt_m_util__strbuf_StrBuf *b = batt_m_util__strbuf_make(arena);
                    batt_mut_slice_text items = _batt_new_slice_fill_text(arena, BATT_TEXT(""), (int64_t)e.elems->len, __FILE__, __LINE__);
                    _batt_mut_slice_set_text(items, INT64_C(0), batt_m_codegen_Emitter_checked_code(arena, self, batt_m_codegen_Emitter_adapt_slice_ro(arena, self, first_r.code, first_r.typ, final_et), final_et), __FILE__, __LINE__);
                    {
                        int64_t _batt_e_18 = (int64_t)e.elems->len;
                        for (int64_t i = INT64_C(1); i < _batt_e_18; i++) {
                            _batt_mut_slice_set_text(items, i, batt_m_codegen_Emitter_checked_code(arena, self, batt_m_codegen_Emitter_emit_expr_as(arena, self, _batt_new_m_batt_lang__ast_Expr(arena, _batt_slice_get_m_batt_lang__ast_Expr(e.elems, i, __FILE__, __LINE__)), final_et), final_et), __FILE__, __LINE__);
                        }
                    }
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_slice_copy_"), sk, BATT_TEXT("(arena, "), batt_m_codegen_Emitter_array_lit(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("const "), elem_ct, BATT_TEXT("[]") }, 3), _batt_as_ro_slice_text(items)), BATT_TEXT(", "), batt_i64_to_text(arena, (int64_t)e.elems->len), BATT_TEXT(")") }, 7));
                    batt_text code = batt_m_util__strbuf_StrBuf_to_text(arena, b);
                    batt_m_batt_lang__checker_Type res_t = _batt_call_fn_batt_m_batt_lang__checker_slice_type(arena, batt_m_batt_lang__checker_Type_id(arena, &final_et), is_mut, __FILE__, __LINE__);
                    if (!is_mut) {
                        batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_SLICE_AS_RO"), batt_m_batt_lang__checker_Type_id(arena, &final_et));
                        code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_as_ro_slice_"), sk, BATT_TEXT("("), code, BATT_TEXT(")") }, 5);
                    }
                    return batt_m_codegen_fn_eexpr(arena, code, res_t);
                }
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_Index: {
            batt_m_batt_lang__ast_IndexExpr e = _batt_m_0->data.Index;
            batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, e.x);
            batt_m_codegen_EmittedExpr ir = batt_m_codegen_Emitter_emit_expr_expected(arena, self, e.index, (batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Of, .data = { .Of = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_i64_id(arena), __FILE__, __LINE__) } });
            return batt_m_codegen_Emitter_index_value(arena, self, xr, ir.code);
        }
        case batt_m_batt_lang__ast_Expr_tag_Slice: {
            batt_m_batt_lang__ast_SliceExpr e = _batt_m_0->data.Slice;
            batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, e.x);
            batt_text lo_code = BATT_TEXT("INT64_C(0)");
            {
                batt_m_batt_lang__ast_OptExpr _batt_m_19 = e.low;
                if (_batt_m_19.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                    const batt_m_batt_lang__ast_Expr *lo = _batt_m_19.data.Some;
                    batt_m_codegen_EmittedExpr lr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, lo, (batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Of, .data = { .Of = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_i64_id(arena), __FILE__, __LINE__) } });
                    lo_code = lr.code;
                }
            }
            batt_text has_hi = BATT_TEXT("false");
            batt_text hi_code = BATT_TEXT("INT64_C(0)");
            {
                batt_m_batt_lang__ast_OptExpr _batt_m_20 = e.high;
                if (_batt_m_20.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                    const batt_m_batt_lang__ast_Expr *hi = _batt_m_20.data.Some;
                    batt_m_codegen_EmittedExpr hr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, hi, (batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Of, .data = { .Of = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_i64_id(arena), __FILE__, __LINE__) } });
                    has_hi = BATT_TEXT("true");
                    hi_code = hr.code;
                }
            }
            if (!batt_m_batt_lang__checker_Type_is_slice(arena, &xr.typ)) {
                return batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_text_sub("), xr.code, BATT_TEXT(", "), lo_code, BATT_TEXT(", "), has_hi, BATT_TEXT(", "), hi_code, BATT_TEXT(")") }, 9), xr.typ);
            }
            batt_text sk = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &xr.typ), __FILE__, __LINE__)->slice_key;
            if (batt_m_batt_lang__checker_Type_is_mut(arena, &xr.typ)) {
                batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_MUT_SLICE_SUB"), batt_m_batt_lang__checker_Type_id(arena, &xr.typ));
                return batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_mut_slice_sub_"), sk, BATT_TEXT("(arena, "), xr.code, BATT_TEXT(", "), lo_code, BATT_TEXT(", "), has_hi, BATT_TEXT(", "), hi_code, BATT_TEXT(", __FILE__, __LINE__)") }, 11), xr.typ);
            }
            batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_SLICE_SUB"), batt_m_batt_lang__checker_Type_id(arena, &xr.typ));
            return batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_slice_sub_"), sk, BATT_TEXT("(arena, "), xr.code, BATT_TEXT(", "), lo_code, BATT_TEXT(", "), has_hi, BATT_TEXT(", "), hi_code, BATT_TEXT(", __FILE__, __LINE__)") }, 11), xr.typ);
        }
        case batt_m_batt_lang__ast_Expr_tag_StructLit: {
            batt_m_batt_lang__ast_StructLit e = _batt_m_0->data.StructLit;
            batt_opt_m_batt_lang__checker_TypeId _batt_or_21 = batt_m_codegen_Emitter_lookup_type_id(arena, self, e.module_name, e.type_name);
            batt_m_batt_lang__checker_TypeId _batt_orv_21 = _batt_or_21.ok ? _batt_or_21.value : batt_m_batt_lang__checker_no_type(arena);
            batt_m_batt_lang__checker_TypeId tid = _batt_orv_21;
            batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, tid, __FILE__, __LINE__);
            batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__);
            batt_m_util__strbuf_StrBuf *b = batt_m_util__strbuf_make(arena);
            if (batt_m_codegen_fn_struct_has_refined_field(arena, (&self->prog)->types, nt)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_ctor_"), nt.slice_key, BATT_TEXT("(arena, ") }, 3));
                {
                    batt_slice_m_batt_lang__checker_FieldInfo _batt_it_22 = nt.fields;
                    for (size_t _batt_i_22 = 0; _batt_i_22 < _batt_it_22->len; _batt_i_22++) {
                        int64_t fi = (int64_t)_batt_i_22;
                        batt_m_batt_lang__checker_FieldInfo f = _batt_it_22->ptr[_batt_i_22];
                        if (fi > INT64_C(0)) {
                            batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
                        }
                        {
                            batt_slice_m_batt_lang__ast_FieldInit _batt_it_23 = e.fields;
                            for (size_t _batt_i_23 = 0; _batt_i_23 < _batt_it_23->len; _batt_i_23++) {
                                batt_m_batt_lang__ast_FieldInit finit = _batt_it_23->ptr[_batt_i_23];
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
                batt_mut_slice_text inits = _batt_new_slice_cap_text(arena, (int64_t)e.fields->len, __FILE__, __LINE__);
                {
                    batt_slice_m_batt_lang__ast_FieldInit _batt_it_24 = e.fields;
                    for (size_t _batt_i_24 = 0; _batt_i_24 < _batt_it_24->len; _batt_i_24++) {
                        batt_m_batt_lang__ast_FieldInit finit = _batt_it_24->ptr[_batt_i_24];
                        batt_opt_i64 _batt_or_25 = batt_m_codegen_fn_find_field_idx(arena, nt, finit.name);
                        int64_t _batt_orv_25 = _batt_or_25.ok ? _batt_or_25.value : INT64_C(0);
                        int64_t fidx = _batt_orv_25;
                        _batt_mut_slice_push_text(inits, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("."), batt_m_codegen_fn_c_name(arena, finit.name), BATT_TEXT(" = "), batt_m_codegen_Emitter_emit_expr_as(arena, self, finit.value, _batt_slice_ptr_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__)->typ) }, 4), __FILE__, __LINE__);
                    }
                }
                batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_codegen_Emitter_struct_lit(arena, self, nt.cname, _batt_as_ro_slice_text(inits)));
            }
            return batt_m_codegen_fn_eexpr(arena, batt_m_util__strbuf_StrBuf_to_text(arena, b), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, tid, __FILE__, __LINE__));
        }
        case batt_m_batt_lang__ast_Expr_tag_Binary: {
            batt_m_batt_lang__ast_BinaryExpr e = _batt_m_0->data.Binary;
            return batt_m_codegen_Emitter_emit_binary_expr(arena, self, e);
        }
        case batt_m_batt_lang__ast_Expr_tag_Selector: {
            batt_m_batt_lang__ast_SelectorExpr e = _batt_m_0->data.Selector;
            return batt_m_codegen_Emitter_emit_selector_expr(arena, self, e);
        }
        case batt_m_batt_lang__ast_Expr_tag_Call: {
            batt_m_batt_lang__ast_CallExpr e = _batt_m_0->data.Call;
            return batt_m_codegen_Emitter_emit_call_expr(arena, self, e);
        }
        case batt_m_batt_lang__ast_Expr_tag_AnonFn: {
            batt_m_batt_lang__ast_AnonFnExpr e = _batt_m_0->data.AnonFn;
            return batt_m_codegen_Emitter_emit_anon_fn(arena, self, e);
        }
        }
    }
}

static batt_text batt_m_codegen_Emitter_embed_code(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t idx, bool is_bytes) {
    if ((idx < INT64_C(0)) || _batt_slice_ptr_m_batt_lang__loader_EmbedAsset((&self->prog)->embeds, idx, __FILE__, __LINE__)->is_empty) {
        if (is_bytes) {
            return BATT_TEXT("batt_empty_u8_slice()");
        }
        return BATT_TEXT("BATT_TEXT(\"\")");
    }
    if (is_bytes) {
        return batt_m_codegen_Emitter_register_embed_bytes_helper(arena, self, idx);
    }
    batt_text sym = batt_m_codegen_Emitter_register_embed_helper(arena, self, idx);
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_text_from_bytes("), sym, BATT_TEXT(", sizeof("), sym, BATT_TEXT("))") }, 5);
}

static bool batt_m_codegen_fn_c_sig_equal(batt_arena *arena, batt_m_batt_lang__checker_ResolvedSig a, batt_m_batt_lang__checker_ResolvedSig b) {
    if (((a.has_semi != b.has_semi) || (a.has_return != b.has_return)) || (a.can_be_none != b.can_be_none)) {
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
            batt_m_batt_lang__checker_Type bp = _batt_slice_get_m_batt_lang__checker_Type(b.effect_params, i, __FILE__, __LINE__);
            if (!batt_m_batt_lang__checker_Type_eq(arena, &ep, bp)) {
                return false;
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_Type _batt_it_1 = a.pure_params;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t j = (int64_t)_batt_i_1;
            batt_m_batt_lang__checker_Type pp = _batt_it_1->ptr[_batt_i_1];
            batt_m_batt_lang__checker_Type bp = _batt_slice_get_m_batt_lang__checker_Type(b.pure_params, j, __FILE__, __LINE__);
            if (!batt_m_batt_lang__checker_Type_eq(arena, &pp, bp)) {
                return false;
            }
        }
    }
    if (a.has_return) {
        batt_m_batt_lang__checker_Type ra = a.return_type;
        batt_m_batt_lang__checker_Type rb = b.return_type;
        if (!batt_m_batt_lang__checker_Type_eq(arena, &ra, rb)) {
            return false;
        }
    }
    return true;
}

static batt_opt_m_batt_lang__checker_TypeId batt_m_codegen_Emitter_find_fn_type_id(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ResolvedSig sig) {
    if (!batt_m_batt_lang__checker_ModuleId_is_none(arena, &self->cur_mod_idx)) {
        {
            batt_slice_m_batt_lang__checker_TypeId _batt_it_0 = _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &(&self->prog)->modules, self->cur_mod_idx, __FILE__, __LINE__)->all_type_ids;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_batt_lang__checker_TypeId tid = _batt_it_0->ptr[_batt_i_0];
                batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, tid, __FILE__, __LINE__);
                if ((nt.kind == batt_m_batt_lang__checker_TypeKind_FnShape) && batt_m_codegen_fn_c_sig_equal(arena, nt.fn_sig, sig)) {
                    return (batt_opt_m_batt_lang__checker_TypeId){ .ok = true, .value = tid };
                }
            }
        }
    } else {
        {
            batt_slice_m_batt_lang__checker_TypeId _batt_it_1 = (&self->prog)->main_type_ids;
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                batt_m_batt_lang__checker_TypeId tid = _batt_it_1->ptr[_batt_i_1];
                batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, tid, __FILE__, __LINE__);
                if ((nt.kind == batt_m_batt_lang__checker_TypeKind_FnShape) && batt_m_codegen_fn_c_sig_equal(arena, nt.fn_sig, sig)) {
                    return (batt_opt_m_batt_lang__checker_TypeId){ .ok = true, .value = tid };
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_NamedType _batt_it_2 = (&(&self->prog)->types)->list;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__checker_NamedType nt = _batt_it_2->ptr[_batt_i_2];
            if ((nt.kind == batt_m_batt_lang__checker_TypeKind_FnShape) && batt_m_codegen_fn_c_sig_equal(arena, nt.fn_sig, sig)) {
                return (batt_opt_m_batt_lang__checker_TypeId){ .ok = true, .value = nt.id };
            }
        }
    }
    return (batt_opt_m_batt_lang__checker_TypeId){ .ok = false };
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_fn_value(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_text code, batt_m_batt_lang__checker_ResolvedSig sig) {
    batt_opt_m_batt_lang__checker_TypeId _batt_m_0 = batt_m_codegen_Emitter_find_fn_type_id(arena, self, sig);
    if (!_batt_m_0.ok) {
        batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("no type for the function "), code }, 2));
        return batt_m_codegen_fn_eexpr(arena, code, ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }));
    }
    batt_m_batt_lang__checker_TypeId tid = _batt_m_0.value;
    return batt_m_codegen_fn_eexpr(arena, code, _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, tid, __FILE__, __LINE__));
}

static batt_m_batt_lang__checker_ResolvedSig batt_m_codegen_Emitter_resolve_sig_types(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_Signature ast_sig) {
    batt_mut_slice_m_batt_lang__checker_Type eps = _batt_new_slice_fill_m_batt_lang__checker_Type(arena, ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }), (int64_t)ast_sig.effect_params->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_0 = ast_sig.effect_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__ast_Param ep = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_set_m_batt_lang__checker_Type(eps, i, batt_m_codegen_Emitter_resolve_type_expr(arena, self, ep.typ), __FILE__, __LINE__);
        }
    }
    batt_mut_slice_m_batt_lang__checker_Type pps = _batt_new_slice_fill_m_batt_lang__checker_Type(arena, ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }), (int64_t)ast_sig.pure_params->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_1 = ast_sig.pure_params;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t j = (int64_t)_batt_i_1;
            batt_m_batt_lang__ast_Param pp = _batt_it_1->ptr[_batt_i_1];
            _batt_mut_slice_set_m_batt_lang__checker_Type(pps, j, batt_m_codegen_Emitter_resolve_type_expr(arena, self, pp.typ), __FILE__, __LINE__);
            if (!pp.hash) {
                _batt_mut_slice_set_m_batt_lang__checker_Type(pps, j, batt_m_batt_lang__checker_Type_read_only(arena, _batt_mut_slice_ptr_m_batt_lang__checker_Type(pps, j, __FILE__, __LINE__)), __FILE__, __LINE__);
            }
        }
    }
    bool has_ret = false;
    batt_m_batt_lang__checker_Type ret_t = ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void });
    {
        batt_m_batt_lang__ast_OptTypeExpr _batt_m_2 = ast_sig.return_type;
        if (_batt_m_2.tag == batt_m_batt_lang__ast_OptTypeExpr_tag_Some) {
            batt_m_batt_lang__ast_TypeExpr rt = _batt_m_2.data.Some;
            has_ret = true;
            ret_t = batt_m_codegen_Emitter_resolve_type_expr(arena, self, rt);
        }
    }
    batt_mut_slice_bool ph = _batt_new_slice_fill_bool(arena, false, (int64_t)ast_sig.pure_params->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_3 = ast_sig.pure_params;
        for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
            int64_t k = (int64_t)_batt_i_3;
            batt_m_batt_lang__ast_Param pp = _batt_it_3->ptr[_batt_i_3];
            _batt_mut_slice_set_bool(ph, k, pp.hash, __FILE__, __LINE__);
        }
    }
    return (batt_m_batt_lang__checker_ResolvedSig){
        .has_semi = ast_sig.has_semi,
        .effect_params = _batt_as_ro_slice_m_batt_lang__checker_Type(_batt_mut_slice_sub_m_batt_lang__checker_Type(arena, eps, INT64_C(0), true, (int64_t)ast_sig.effect_params->len, __FILE__, __LINE__)),
        .pure_params = _batt_as_ro_slice_m_batt_lang__checker_Type(_batt_mut_slice_sub_m_batt_lang__checker_Type(arena, pps, INT64_C(0), true, (int64_t)ast_sig.pure_params->len, __FILE__, __LINE__)),
        .pure_hash = _batt_as_ro_slice_bool(_batt_mut_slice_sub_bool(arena, ph, INT64_C(0), true, (int64_t)ast_sig.pure_params->len, __FILE__, __LINE__)),
        .hash_dropped = _batt_as_ro_slice_bool(_batt_new_slice_fill_bool(arena, false, (int64_t)ast_sig.pure_params->len, __FILE__, __LINE__)),
        .has_return = has_ret,
        .can_be_none = ast_sig.can_be_none,
        .return_type = ret_t,
    };
}

static batt_text batt_m_codegen_Emitter_fnval_name(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid) {
    batt_text cname = _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, fid, __FILE__, __LINE__)->cname;
    if (batt_text_is_empty(*(&self->header_name))) {
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_fnval_"), cname }, 2);
    }
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_fnval_"), batt_i64_to_text(arena, batt_text_len(*(&self->header_name))), BATT_TEXT("in_"), self->header_name, BATT_TEXT("__"), cname }, 6);
}

static batt_text batt_m_codegen_Emitter_fnval_head(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid) {
    batt_m_batt_lang__checker_FuncInfo fi = *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, fid, __FILE__, __LINE__);
    batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, (&self->prog)->types, fi.decl.sig, fi.sig, BATT_TEXT("batt_arena *arena"), false, _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)));
    batt_text storage = BATT_TEXT("static");
    if (!batt_text_is_empty(*(&self->header_name))) {
        storage = BATT_TEXT("static inline");
    }
    return batt_text_join(arena, (const batt_text[]){ storage, BATT_TEXT(" "), batt_m_codegen_fn_c_resolved_return_type(arena, (&self->prog)->types, fi.sig), BATT_TEXT(" "), _batt_call_fn_batt_m_codegen_Emitter_fnval_name(arena, self, fid, __FILE__, __LINE__), BATT_TEXT("("), fp.params_str, BATT_TEXT(")") }, 8);
}

static batt_text batt_m_codegen_Emitter_emit_fnval_ref(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid) {
    batt_m_batt_lang__checker_FuncInfo fi = *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, fid, __FILE__, __LINE__);
    if (!batt_m_codegen_fn_func_needs_wrapper(arena, self->prog, fi)) {
        return fi.cname;
    }
    batt_text sym = _batt_call_fn_batt_m_codegen_Emitter_fnval_name(arena, self, fid, __FILE__, __LINE__);
    if (!batt_m_batt_lang__checker_FuncId_is_none(arena, &self->wrapper_fid) && !batt_m_codegen_fn_func_list_contains(arena, self->early_fnvals, fid)) {
        batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_push(arena, self->early_fnvals, fid);
    }
    if (batt_m_codegen_fn_func_list_contains(arena, self->fnval_thunks, fid)) {
        return sym;
    }
    batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_push(arena, self->fnval_thunks, fid);
    batt_text arg_names = batt_m_codegen_fn_format_arg_names(arena, fi.decl.sig, BATT_TEXT("arena"), _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)));
    batt_m_util__strbuf_StrBuf_push_line(arena, self->anon_fns, batt_text_join(arena, (const batt_text[]){ _batt_call_fn_batt_m_codegen_Emitter_fnval_head(arena, self, fid, __FILE__, __LINE__), BATT_TEXT(" {") }, 2));
    batt_m_codegen_Emitter_mark_pos(arena, self, self->anon_fns, fi.decl.pos);
    if (!fi.sig.has_return) {
        batt_m_util__strbuf_StrBuf_push_line(arena, self->anon_fns, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    _batt_call_fn_"), fi.cname, BATT_TEXT("("), arg_names, BATT_TEXT(", __FILE__, __LINE__);") }, 5));
    } else {
        batt_m_util__strbuf_StrBuf_push_line(arena, self->anon_fns, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    return _batt_call_fn_"), fi.cname, BATT_TEXT("("), arg_names, BATT_TEXT(", __FILE__, __LINE__);") }, 5));
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, self->anon_fns, BATT_TEXT("}\n"));
    batt_m_codegen_fn_push_synthetic_line(arena, self->anon_fns, self->emit_lines, BATT_TEXT("<batt generated>"));
    return sym;
}

static batt_opt_ptr_m_batt_lang__checker_IrBody batt_m_codegen_fn_find_anon_body(batt_arena *, batt_m_batt_lang__checker_IrBody outer, int64_t number) {
    {
        batt_slice_m_batt_lang__checker_IrAnonFn _batt_it_0 = outer.anon_fns;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_IrAnonFn f = _batt_it_0->ptr[_batt_i_0];
            if (f.number == number) {
                return (batt_opt_ptr_m_batt_lang__checker_IrBody){ .ok = true, .value = f.body };
            }
        }
    }
    return (batt_opt_ptr_m_batt_lang__checker_IrBody){ .ok = false };
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_anon_fn(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_AnonFnExpr af) {
    batt_m_batt_lang__checker_ResolvedSig rsig = batt_m_codegen_Emitter_resolve_sig_types(arena, self, af.sig);
    int64_t seq = self->anon_fn_seq;
    self->anon_fn_seq = batt_add_i64(seq, INT64_C(1));
    batt_text aname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_anon_"), batt_i64_to_text(arena, seq) }, 2);
    if (rsig.can_be_none) {
        batt_m_codegen_Emitter_register_opt_helper(arena, self, rsig.return_type);
    }
    batt_m_batt_lang__checker_IrBody outer = self->body;
    batt_opt_ptr_m_batt_lang__checker_IrBody _batt_m_0 = batt_m_codegen_fn_find_anon_body(arena, outer, af.number);
    if (!_batt_m_0.ok) {
        batt_m_codegen_Emitter_fail_ir(arena, self, af.pos, BATT_TEXT("no body for the anonymous function"));
        return batt_m_codegen_fn_eexpr(arena, BATT_TEXT(""), ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }));
    }
    const batt_m_batt_lang__checker_IrBody *body = _batt_m_0.value;
    batt_mut_slice_m_codegen_ScopeVar saved_vars = self->vars;
    int64_t saved_var_cnt = self->var_cnt;
    batt_mut_slice_text saved_contract_names = self->contract_names;
    int64_t saved_scope_level = self->scope_level;
    batt_m_batt_lang__checker_Type saved_ret_type = self->cur_ret_type;
    bool saved_ret_opt = self->cur_ret_can_be_none;
    bool saved_in_anon_fn = self->in_anon_fn;
    bool saved_in_arena_fn = self->in_arena_fn;
    batt_text saved_indent = self->cur_indent;
    int64_t saved_match_seq = self->match_seq;
    batt_m_util__strbuf_StrBuf *saved_pre_stmts = self->pre_stmts;
    batt_m_util__diag_Pos saved_pos = self->cur_pos;
    self->vars = _batt_new_slice_cap_m_codegen_ScopeVar(arena, INT64_C(32), __FILE__, __LINE__);
    self->var_cnt = INT64_C(0);
    self->scope_level = INT64_C(0);
    self->cur_ret_type = rsig.return_type;
    self->cur_ret_can_be_none = rsig.can_be_none;
    self->in_anon_fn = true;
    self->in_arena_fn = af.is_arena;
    self->cur_indent = BATT_TEXT("    ");
    self->match_seq = INT64_C(0);
    self->pre_stmts = batt_m_util__strbuf_make(arena);
    batt_m_codegen_Emitter_setup_param_scope(arena, self, af.sig, rsig);
    batt_m_util__strbuf_StrBuf *body_b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(256), __FILE__, __LINE__);
    batt_m_codegen_Emitter_emit_param_refinements(arena, self, body_b, af.sig, rsig, false, BATT_TEXT("    "));
    batt_m_codegen_Emitter_emit_arena_enter(arena, self, body_b, BATT_TEXT("    "));
    batt_m_codegen_Emitter_start_body(arena, self, *body, af.pos);
    if (self->has_err) {
        return batt_m_codegen_fn_eexpr(arena, BATT_TEXT(""), ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }));
    }
    batt_m_codegen_Emitter_emit_stmts(arena, self, body_b, body->root, BATT_TEXT("    "));
    if (!rsig.has_return && !batt_m_codegen_fn_body_leaves_block(arena, *body, body->root)) {
        batt_m_codegen_Emitter_emit_arena_leave(arena, self, body_b, BATT_TEXT("    "));
    }
    batt_text body_str = batt_m_util__strbuf_StrBuf_to_text(arena, body_b);
    batt_slice_text own_names = _batt_as_ro_slice_text(self->contract_names);
    bool names_unused = batt_m_codegen_Emitter_names_unused_param(arena, self);
    self->body = outer;
    self->vars = saved_vars;
    self->var_cnt = saved_var_cnt;
    self->contract_names = saved_contract_names;
    self->scope_level = saved_scope_level;
    self->cur_ret_type = saved_ret_type;
    self->cur_ret_can_be_none = saved_ret_opt;
    self->in_anon_fn = saved_in_anon_fn;
    self->in_arena_fn = saved_in_arena_fn;
    self->cur_indent = saved_indent;
    self->match_seq = saved_match_seq;
    self->pre_stmts = saved_pre_stmts;
    self->cur_pos = saved_pos;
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
    batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, (&self->prog)->types, af.sig, rsig, lead, true, own_names);
    batt_text ret_c = batt_m_codegen_fn_c_resolved_return_type(arena, (&self->prog)->types, rsig);
    batt_m_codegen_fn_push_line_directive(arena, self->anon_fns, self->emit_lines, af.pos.file, af.pos.line);
    if ((use_arena != use_arena_nc) || names_unused) {
        batt_m_codegen_FormattedParams fp_nc = batt_m_codegen_fn_format_resolved_params(arena, (&self->prog)->types, af.sig, rsig, lead_nc, true, _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)));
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
    return batt_m_codegen_Emitter_fn_value(arena, self, af.pos, aname, rsig);
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_binary_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_BinaryExpr e) {
    if ((e.op == batt_m_batt_lang__token_Kind_And) || (e.op == batt_m_batt_lang__token_Kind_Or)) {
        batt_m_codegen_EmittedExpr lr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, e.left, (batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Of, .data = { .Of = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_bool_id(arena), __FILE__, __LINE__) } });
        batt_m_util__strbuf_StrBuf *saved_pre = self->pre_stmts;
        batt_text saved_ind = self->cur_indent;
        self->pre_stmts = batt_m_util__strbuf_make(arena);
        self->cur_indent = batt_text_join(arena, (const batt_text[]){ saved_ind, BATT_TEXT("    ") }, 2);
        batt_m_codegen_EmittedExpr rr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, e.right, (batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Of, .data = { .Of = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_bool_id(arena), __FILE__, __LINE__) } });
        batt_text rhs_pre = batt_m_util__strbuf_StrBuf_to_text(arena, self->pre_stmts);
        self->pre_stmts = saved_pre;
        self->cur_indent = saved_ind;
        return batt_m_codegen_fn_eexpr(arena, batt_m_codegen_Emitter_short_circuit(arena, self, e.op, lr.code, rr.code, rhs_pre), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_bool_id(arena), __FILE__, __LINE__));
    }
    batt_m_codegen_EmittedExpr lr = batt_m_codegen_Emitter_emit_expr(arena, self, e.left);
    batt_m_codegen_EmittedExpr rr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, e.right, (batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Of, .data = { .Of = lr.typ } });
    if (batt_m_codegen_fn_is_arithmetic(arena, e.op)) {
        return batt_m_codegen_fn_eexpr(arena, batt_m_codegen_Emitter_binary_code(arena, self, e.op, lr, rr.code), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &lr.typ), __FILE__, __LINE__), __FILE__, __LINE__));
    }
    return batt_m_codegen_fn_eexpr(arena, batt_m_codegen_Emitter_binary_code(arena, self, e.op, lr, rr.code), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_bool_id(arena), __FILE__, __LINE__));
}

static batt_text batt_m_codegen_Emitter_short_circuit(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__token_Kind op, batt_text left, batt_text right, batt_text rhs_pre) {
    batt_text ind = self->cur_indent;
    if (!batt_text_is_empty(rhs_pre)) {
        int64_t seq = self->match_seq;
        self->match_seq = batt_add_i64(seq, INT64_C(1));
        batt_text vvar = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_sc_"), batt_i64_to_text(arena, seq) }, 2);
        batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("bool "), vvar, BATT_TEXT(" = "), left, BATT_TEXT(";") }, 6));
        if (op == batt_m_batt_lang__token_Kind_And) {
            batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("if ("), vvar, BATT_TEXT(") {") }, 4));
        } else {
            batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("if (!"), vvar, BATT_TEXT(") {") }, 4));
        }
        batt_m_util__strbuf_StrBuf_push_text(arena, self->pre_stmts, rhs_pre);
        batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("    "), vvar, BATT_TEXT(" = "), right, BATT_TEXT(";") }, 6));
        batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("}") }, 2));
        return vvar;
    }
    batt_text op_s = BATT_TEXT(" && ");
    if (op == batt_m_batt_lang__token_Kind_Or) {
        op_s = BATT_TEXT(" || ");
    }
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), left, op_s, right, BATT_TEXT(")") }, 5);
}

static bool batt_m_codegen_fn_is_arithmetic(batt_arena *, batt_m_batt_lang__token_Kind op) {
    return (((((op == batt_m_batt_lang__token_Kind_Plus) || (op == batt_m_batt_lang__token_Kind_Minus)) || (op == batt_m_batt_lang__token_Kind_Star)) || (op == batt_m_batt_lang__token_Kind_Slash)) || (op == batt_m_batt_lang__token_Kind_Percent));
}

static batt_text batt_m_codegen_Emitter_binary_code(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__token_Kind op, batt_m_codegen_EmittedExpr left, batt_text right) {
    batt_m_batt_lang__checker_TypeId lu = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &left.typ), __FILE__, __LINE__);
    bool is_u8 = (_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, lu, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_U8);
    if (batt_m_codegen_fn_is_arithmetic(arena, op)) {
        batt_text fn_name = BATT_TEXT("");
        if (is_u8) {
            if (op == batt_m_batt_lang__token_Kind_Plus) {
                fn_name = BATT_TEXT("batt_add_u8");
            } else if (op == batt_m_batt_lang__token_Kind_Minus) {
                fn_name = BATT_TEXT("batt_sub_u8");
            } else if (op == batt_m_batt_lang__token_Kind_Star) {
                fn_name = BATT_TEXT("batt_mul_u8");
            } else if (op == batt_m_batt_lang__token_Kind_Slash) {
                fn_name = BATT_TEXT("batt_div_u8");
            } else {
                fn_name = BATT_TEXT("batt_mod_u8");
            }
        } else {
            if (op == batt_m_batt_lang__token_Kind_Plus) {
                fn_name = BATT_TEXT("batt_add_i64");
            } else if (op == batt_m_batt_lang__token_Kind_Minus) {
                fn_name = BATT_TEXT("batt_sub_i64");
            } else if (op == batt_m_batt_lang__token_Kind_Star) {
                fn_name = BATT_TEXT("batt_mul_i64");
            } else if (op == batt_m_batt_lang__token_Kind_Slash) {
                fn_name = BATT_TEXT("batt_div_i64");
            } else {
                fn_name = BATT_TEXT("batt_mod_i64");
            }
        }
        return batt_text_join(arena, (const batt_text[]){ fn_name, BATT_TEXT("("), left.code, BATT_TEXT(", "), right, BATT_TEXT(")") }, 6);
    }
    batt_text op_s = BATT_TEXT(" == ");
    if (op == batt_m_batt_lang__token_Kind_Neq) {
        op_s = BATT_TEXT(" != ");
    } else if (op == batt_m_batt_lang__token_Kind_Lt) {
        op_s = BATT_TEXT(" < ");
    } else if (op == batt_m_batt_lang__token_Kind_Le) {
        op_s = BATT_TEXT(" <= ");
    } else if (op == batt_m_batt_lang__token_Kind_Gt) {
        op_s = BATT_TEXT(" > ");
    } else if (op == batt_m_batt_lang__token_Kind_Ge) {
        op_s = BATT_TEXT(" >= ");
    }
    if (_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, lu, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), batt_m_codegen_fn_tag_code(arena, left.code), op_s, batt_m_codegen_fn_tag_code(arena, right), BATT_TEXT(")") }, 5);
    }
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), left.code, op_s, right, BATT_TEXT(")") }, 5);
}

static batt_text batt_m_codegen_fn_tag_code(batt_arena *arena, batt_text code) {
    if (batt_text_starts_with(code, BATT_TEXT("*"))) {
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), code, BATT_TEXT(").tag") }, 3);
    }
    return batt_text_join(arena, (const batt_text[]){ code, BATT_TEXT(".tag") }, 2);
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_enum_sel(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_TypeId tid, batt_text item_name) {
    batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, tid, __FILE__, __LINE__);
    if (nt.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
        return batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ nt.cname, BATT_TEXT("_"), item_name }, 3), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, tid, __FILE__, __LINE__));
    }
    return batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(("), nt.cname, BATT_TEXT("){ .tag = "), nt.cname, BATT_TEXT("_tag_"), item_name, BATT_TEXT(" })") }, 7), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, tid, __FILE__, __LINE__));
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_selector_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_SelectorExpr e) {
    if (!e.arrow && !e.mutate) {
        {
            const batt_m_batt_lang__ast_Expr *_batt_m_0 = e.x;
            switch (_batt_m_0->tag) {
            case batt_m_batt_lang__ast_Expr_tag_Ident: {
                batt_m_batt_lang__ast_IdentExpr id = _batt_m_0->data.Ident;
                bool is_var = false;
                {
                    batt_opt_m_codegen_EmittedExpr _batt_m_1 = batt_m_codegen_Emitter_find_source_var(arena, self, id);
                    if (_batt_m_1.ok) {
                        is_var = true;
                    }
                }
                if (!is_var) {
                    {
                        batt_opt_m_batt_lang__checker_ModuleId _batt_m_2 = batt_m_codegen_Emitter_find_use_mod(arena, self, id.name);
                        if (_batt_m_2.ok) {
                            batt_m_batt_lang__checker_ModuleId mi = _batt_m_2.value;
                            {
                                batt_opt_m_batt_lang__checker_FuncId _batt_m_3 = batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap_get(arena, &_batt_call_fn_batt_m_batt_lang__checker_CheckedProgram_names(arena, &self->prog, mi, __FILE__, __LINE__)->pub_funcs, e.name);
                                if (_batt_m_3.ok) {
                                    batt_m_batt_lang__checker_FuncId fid = _batt_m_3.value;
                                    batt_text sym = _batt_call_fn_batt_m_codegen_Emitter_emit_fnval_ref(arena, self, fid, __FILE__, __LINE__);
                                    return batt_m_codegen_Emitter_fn_value(arena, self, e.pos, sym, _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, fid, __FILE__, __LINE__)->sig);
                                }
                            }
                        }
                    }
                    {
                        batt_opt_m_batt_lang__checker_TypeId _batt_m_4 = batt_m_codegen_Emitter_lookup_type_id(arena, self, BATT_TEXT(""), id.name);
                        if (_batt_m_4.ok) {
                            batt_m_batt_lang__checker_TypeId tid = _batt_m_4.value;
                            batt_m_batt_lang__checker_TypeKind k = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, tid, __FILE__, __LINE__)->kind;
                            if ((k == batt_m_batt_lang__checker_TypeKind_IntEnum) || (k == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) {
                                return _batt_call_fn_batt_m_codegen_Emitter_emit_enum_sel(arena, self, tid, e.name, __FILE__, __LINE__);
                            }
                        }
                    }
                }
                break;
            }
            case batt_m_batt_lang__ast_Expr_tag_Selector: {
                batt_m_batt_lang__ast_SelectorExpr inner = _batt_m_0->data.Selector;
                if (!inner.arrow && !inner.mutate) {
                    {
                        const batt_m_batt_lang__ast_Expr *_batt_m_5 = inner.x;
                        if (_batt_m_5->tag == batt_m_batt_lang__ast_Expr_tag_Ident) {
                            batt_m_batt_lang__ast_IdentExpr mod_id = _batt_m_5->data.Ident;
                            {
                                batt_opt_m_batt_lang__checker_TypeId _batt_m_6 = batt_m_codegen_Emitter_lookup_type_id(arena, self, mod_id.name, inner.name);
                                if (_batt_m_6.ok) {
                                    batt_m_batt_lang__checker_TypeId tid = _batt_m_6.value;
                                    batt_m_batt_lang__checker_TypeKind k = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, tid, __FILE__, __LINE__)->kind;
                                    if ((k == batt_m_batt_lang__checker_TypeKind_IntEnum) || (k == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) {
                                        return _batt_call_fn_batt_m_codegen_Emitter_emit_enum_sel(arena, self, tid, e.name, __FILE__, __LINE__);
                                    }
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
    if (!e.arrow && batt_m_codegen_fn_is_arena_place_expr(arena, e.x)) {
        batt_m_codegen_EmittedPlace base = batt_m_codegen_Emitter_emit_arena_place_ptr(arena, self, e.x);
        batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &base.typ), __FILE__, __LINE__);
        batt_opt_i64 _batt_or_7 = batt_m_codegen_fn_find_field_idx(arena, *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__), e.name);
        int64_t _batt_orv_7 = _batt_or_7.ok ? _batt_or_7.value : INT64_C(0);
        int64_t fidx = _batt_orv_7;
        batt_m_batt_lang__checker_Type ft = _batt_slice_ptr_m_batt_lang__checker_FieldInfo(_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__)->fields, fidx, __FILE__, __LINE__)->typ;
        batt_text code = batt_m_codegen_fn_field_code(arena, base.ptr_code, true, e.name);
        if ((!base.is_mut && batt_m_batt_lang__checker_Type_is_ref(arena, &ft)) && batt_m_batt_lang__checker_Type_is_mut(arena, &ft)) {
            ft = batt_m_batt_lang__checker_Type_read_only(arena, &ft);
        }
        return batt_m_codegen_fn_eexpr(arena, code, ft);
    }
    batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, e.x);
    batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &xr.typ), __FILE__, __LINE__);
    batt_opt_i64 _batt_or_8 = batt_m_codegen_fn_find_field_idx(arena, *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__), e.name);
    int64_t _batt_orv_8 = _batt_or_8.ok ? _batt_or_8.value : INT64_C(0);
    int64_t fidx = _batt_orv_8;
    batt_m_batt_lang__checker_Type ft = _batt_slice_ptr_m_batt_lang__checker_FieldInfo(_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__)->fields, fidx, __FILE__, __LINE__)->typ;
    if (e.arrow) {
        if ((!batt_m_batt_lang__checker_Type_is_mut(arena, &xr.typ) && batt_m_batt_lang__checker_Type_is_ref(arena, &ft)) && batt_m_batt_lang__checker_Type_is_mut(arena, &ft)) {
            ft = batt_m_batt_lang__checker_Type_read_only(arena, &ft);
        }
        return batt_m_codegen_fn_eexpr(arena, batt_m_codegen_fn_field_code(arena, xr.code, true, e.name), ft);
    }
    return batt_m_codegen_fn_eexpr(arena, batt_m_codegen_fn_field_code(arena, xr.code, false, e.name), ft);
}

static void batt_m_codegen_Emitter_emit_call_args_list(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__ast_CallExpr call, batt_m_batt_lang__checker_ResolvedSig sig, bool has_leading) {
    int64_t cnt = INT64_C(0);
    if (has_leading) {
        cnt = INT64_C(1);
    }
    {
        batt_slice_m_batt_lang__ast_CallArg _batt_it_0 = call.effect_args;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__ast_CallArg ea = _batt_it_0->ptr[_batt_i_0];
            if (cnt > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_codegen_Emitter_emit_expr_as(arena, self, ea.expr, _batt_slice_get_m_batt_lang__checker_Type(sig.effect_params, i, __FILE__, __LINE__)));
            cnt = batt_add_i64(cnt, INT64_C(1));
        }
    }
    {
        batt_slice_m_batt_lang__ast_CallArg _batt_it_1 = call.pure_args;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t j = (int64_t)_batt_i_1;
            batt_m_batt_lang__ast_CallArg pa = _batt_it_1->ptr[_batt_i_1];
            if (cnt > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_codegen_Emitter_emit_expr_as(arena, self, pa.expr, _batt_slice_get_m_batt_lang__checker_Type(sig.pure_params, j, __FILE__, __LINE__)));
            cnt = batt_add_i64(cnt, INT64_C(1));
        }
    }
}

static batt_text batt_m_codegen_Emitter_wrapper_name(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid) {
    if ((!batt_m_batt_lang__checker_FuncId_is_none(arena, &self->wrapper_fid) && (fid.index > (&self->wrapper_fid)->index)) && !batt_m_codegen_fn_func_list_contains(arena, self->early_wrappers, fid)) {
        batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_push(arena, self->early_wrappers, fid);
    }
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_call_fn_"), _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, fid, __FILE__, __LINE__)->cname }, 2);
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_func_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, batt_m_batt_lang__checker_FuncId fid) {
    batt_m_util__strbuf_StrBuf *args = batt_m_util__strbuf_make(arena);
    batt_m_codegen_Emitter_emit_call_args_list(arena, self, args, call, _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, fid, __FILE__, __LINE__)->sig, true);
    return _batt_call_fn_batt_m_codegen_Emitter_func_call(arena, self, fid, _batt_call_fn_batt_m_codegen_Emitter_callee_name(arena, self, fid, __FILE__, __LINE__), batt_m_util__strbuf_StrBuf_to_text(arena, args), __FILE__, __LINE__);
}

static batt_text batt_m_codegen_Emitter_callee_name(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid) {
    if (batt_m_codegen_fn_func_needs_wrapper(arena, self->prog, *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, fid, __FILE__, __LINE__))) {
        return _batt_call_fn_batt_m_codegen_Emitter_wrapper_name(arena, self, fid, __FILE__, __LINE__);
    }
    return _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, fid, __FILE__, __LINE__)->cname;
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_func_call(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid, batt_text callee, batt_text args) {
    batt_m_batt_lang__checker_FuncInfo fi = *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, fid, __FILE__, __LINE__);
    batt_text code = batt_text_join(arena, (const batt_text[]){ callee, BATT_TEXT("(arena"), args, BATT_TEXT(")") }, 4);
    if (batt_m_codegen_fn_func_needs_wrapper(arena, self->prog, fi)) {
        code = batt_text_join(arena, (const batt_text[]){ callee, BATT_TEXT("(arena"), args, BATT_TEXT(", __FILE__, __LINE__)") }, 4);
    }
    if (!fi.sig.has_return) {
        return batt_m_codegen_fn_eexpr(arena, code, ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }));
    }
    return (batt_m_codegen_EmittedExpr){ .code = code, .typ = fi.sig.return_type, .is_opt = fi.sig.can_be_none };
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_variant_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, batt_m_batt_lang__checker_TypeId tid, batt_text vname) {
    batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, tid, __FILE__, __LINE__);
    batt_opt_i64 _batt_or_0 = batt_m_codegen_fn_find_variant_idx(arena, nt, vname);
    int64_t _batt_orv_0 = _batt_or_0.ok ? _batt_or_0.value : INT64_C(0);
    int64_t vidx = _batt_orv_0;
    batt_m_batt_lang__checker_Type pt = _batt_slice_ptr_m_batt_lang__checker_VariantInfo(nt.variants, vidx, __FILE__, __LINE__)->payload;
    batt_text arg_code = batt_m_codegen_Emitter_checked_code(arena, self, batt_m_codegen_Emitter_emit_expr_as(arena, self, _batt_slice_ptr_m_batt_lang__ast_CallArg(call.pure_args, INT64_C(0), __FILE__, __LINE__)->expr, pt), pt);
    return batt_m_codegen_fn_eexpr(arena, batt_m_codegen_Emitter_variant_lit(arena, self, nt.cname, vname, arg_code), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, tid, __FILE__, __LINE__));
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_fn_value_call(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call, batt_text callee_code, batt_m_batt_lang__checker_Type callee_t) {
    batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &callee_t), __FILE__, __LINE__);
    batt_m_batt_lang__checker_ResolvedSig sig = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__)->fn_sig;
    batt_m_util__strbuf_StrBuf *args = batt_m_util__strbuf_make(arena);
    batt_m_codegen_Emitter_emit_call_args_list(arena, self, args, call, sig, true);
    batt_text code = batt_m_codegen_fn_value_call_code(arena, callee_code, batt_m_util__strbuf_StrBuf_to_text(arena, args));
    if (!sig.has_return) {
        return batt_m_codegen_fn_eexpr(arena, code, ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }));
    }
    return (batt_m_codegen_EmittedExpr){ .code = code, .typ = sig.return_type, .is_opt = sig.can_be_none };
}

static batt_text batt_m_codegen_Emitter_slice_op_code(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_SliceOp op, batt_m_codegen_EmittedExpr x) {
    batt_text base = x.code;
    if (!batt_text_is_empty(base) && (batt_text_byte(base, INT64_C(0)) == (uint8_t)42)) {
        base = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), base, BATT_TEXT(")") }, 3);
    }
    batt_text sk = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &x.typ), __FILE__, __LINE__)->slice_key;
    batt_m_batt_lang__checker_TypeId tid = batt_m_batt_lang__checker_Type_id(arena, &x.typ);
    {
        batt_m_batt_lang__checker_SliceOp _batt_m_0 = op;
        switch (_batt_m_0) {
        case batt_m_batt_lang__checker_SliceOp_Len: {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(int64_t)"), base, BATT_TEXT("->len") }, 3);
        }
        case batt_m_batt_lang__checker_SliceOp_Cap: {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(int64_t)"), base, BATT_TEXT("->cap") }, 3);
        }
        case batt_m_batt_lang__checker_SliceOp_IsEmpty: {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), base, BATT_TEXT("->len == 0)") }, 3);
        }
        case batt_m_batt_lang__checker_SliceOp_First: {
            if (batt_m_batt_lang__checker_Type_is_mut(arena, &x.typ)) {
                batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_MUT_SLICE_FIRST"), tid);
                return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_mut_slice_first_"), sk, BATT_TEXT("("), x.code, BATT_TEXT(")") }, 5);
            }
            batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_SLICE_FIRST"), tid);
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_slice_first_"), sk, BATT_TEXT("("), x.code, BATT_TEXT(")") }, 5);
        }
        case batt_m_batt_lang__checker_SliceOp_Last: {
            if (batt_m_batt_lang__checker_Type_is_mut(arena, &x.typ)) {
                batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_MUT_SLICE_LAST"), tid);
                return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_mut_slice_last_"), sk, BATT_TEXT("("), x.code, BATT_TEXT(")") }, 5);
            }
            batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_SLICE_LAST"), tid);
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_slice_last_"), sk, BATT_TEXT("("), x.code, BATT_TEXT(")") }, 5);
        }
        case batt_m_batt_lang__checker_SliceOp_Inspect: {
            return batt_text_join(arena, (const batt_text[]){ batt_m_codegen_Emitter_register_inspect_helper(arena, self, x.typ), BATT_TEXT("(arena, "), x.code, BATT_TEXT(")") }, 4);
        }
        case batt_m_batt_lang__checker_SliceOp_ToText: {
            if (batt_m_batt_lang__checker_Type_is_mut(arena, &x.typ)) {
                return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_mut_u8_slice_to_text(arena, "), x.code, BATT_TEXT(")") }, 3);
            }
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_u8_slice_to_text(arena, "), x.code, BATT_TEXT(")") }, 3);
        }
        }
    }
}

static batt_text batt_m_codegen_Emitter_inspect_code(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_TypeId tid, batt_text code, bool arrow) {
    batt_text helper = batt_m_codegen_Emitter_register_inspect_helper(arena, self, _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, tid, __FILE__, __LINE__));
    if (arrow) {
        return batt_text_join(arena, (const batt_text[]){ helper, BATT_TEXT("(arena, *"), code, BATT_TEXT(")") }, 4);
    }
    return batt_text_join(arena, (const batt_text[]){ helper, BATT_TEXT("(arena, "), code, BATT_TEXT(")") }, 4);
}

static batt_text batt_m_codegen_fn_builtin_code(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, batt_m_batt_lang__checker_OpInfo op, batt_text recv, batt_text args) {
    if (op.needs_arena) {
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), nt.name, BATT_TEXT("_"), op.name, BATT_TEXT("(arena, "), recv, args, BATT_TEXT(")") }, 8);
    }
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), nt.name, BATT_TEXT("_"), op.name, BATT_TEXT("("), recv, args, BATT_TEXT(")") }, 8);
}

static batt_text batt_m_codegen_Emitter_recv_arg(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text code, bool is_lvalue, batt_m_batt_lang__checker_TypeId tid) {
    if (is_lvalue) {
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("&"), code }, 2);
    }
    batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, tid, __FILE__, __LINE__));
    return batt_m_codegen_Emitter_array_lit(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("const "), ct, BATT_TEXT("[1]") }, 3), _batt_as_ro_slice_text(_batt_new_slice_copy_text(arena, (const batt_text[]){ code }, 1)));
}

static batt_text batt_m_codegen_fn_value_call_code(batt_arena *arena, batt_text callee, batt_text args) {
    if (!batt_text_is_empty(callee) && (batt_text_byte(callee, INT64_C(0)) == (uint8_t)42)) {
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), callee, BATT_TEXT(")(arena"), args, BATT_TEXT(")") }, 5);
    }
    return batt_text_join(arena, (const batt_text[]){ callee, BATT_TEXT("(arena"), args, BATT_TEXT(")") }, 4);
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_call_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_CallExpr call) {
    {
        const batt_m_batt_lang__ast_Expr *_batt_m_0 = call.callee;
        switch (_batt_m_0->tag) {
        case batt_m_batt_lang__ast_Expr_tag_Ident: {
            batt_m_batt_lang__ast_IdentExpr id = _batt_m_0->data.Ident;
            {
                batt_opt_m_codegen_EmittedExpr _batt_m_1 = batt_m_codegen_Emitter_find_source_var(arena, self, id);
                if (_batt_m_1.ok) {
                    batt_m_codegen_EmittedExpr v = _batt_m_1.value;
                    return batt_m_codegen_Emitter_emit_fn_value_call(arena, self, call, v.code, v.typ);
                }
            }
            batt_opt_m_batt_lang__checker_FuncId _batt_m_2 = batt_m_codegen_Emitter_find_cur_func(arena, self, id.name);
            if (!_batt_m_2.ok) {
                batt_m_codegen_Emitter_fail_ir(arena, self, id.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("no function '"), id.name, BATT_TEXT("'") }, 3));
                return batt_m_codegen_fn_eexpr(arena, BATT_TEXT(""), ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }));
            }
            batt_m_batt_lang__checker_FuncId fid = _batt_m_2.value;
            return _batt_call_fn_batt_m_codegen_Emitter_emit_func_call(arena, self, call, fid, __FILE__, __LINE__);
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
                            batt_opt_m_codegen_EmittedExpr _batt_m_4 = batt_m_codegen_Emitter_find_source_var(arena, self, id);
                            if (_batt_m_4.ok) {
                                is_var = true;
                            }
                        }
                        if (!is_var) {
                            {
                                batt_opt_m_batt_lang__checker_ModuleId _batt_m_5 = batt_m_codegen_Emitter_find_use_mod(arena, self, id.name);
                                if (_batt_m_5.ok) {
                                    batt_m_batt_lang__checker_ModuleId mi = _batt_m_5.value;
                                    batt_opt_m_batt_lang__checker_FuncId _batt_or_6 = batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap_get(arena, &_batt_call_fn_batt_m_batt_lang__checker_CheckedProgram_names(arena, &self->prog, mi, __FILE__, __LINE__)->pub_funcs, sel.name);
                                    batt_m_batt_lang__checker_FuncId _batt_orv_6 = _batt_or_6.ok ? _batt_or_6.value : batt_m_batt_lang__checker_no_func(arena);
                                    batt_m_batt_lang__checker_FuncId fid = _batt_orv_6;
                                    return _batt_call_fn_batt_m_codegen_Emitter_emit_func_call(arena, self, call, fid, __FILE__, __LINE__);
                                }
                            }
                            {
                                batt_opt_m_batt_lang__checker_TypeId _batt_m_7 = batt_m_codegen_Emitter_lookup_type_id(arena, self, BATT_TEXT(""), id.name);
                                if (_batt_m_7.ok) {
                                    batt_m_batt_lang__checker_TypeId tid = _batt_m_7.value;
                                    if (_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, tid, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
                                        return _batt_call_fn_batt_m_codegen_Emitter_emit_variant_call(arena, self, call, tid, sel.name, __FILE__, __LINE__);
                                    }
                                }
                            }
                        }
                        break;
                    }
                    case batt_m_batt_lang__ast_Expr_tag_Selector: {
                        batt_m_batt_lang__ast_SelectorExpr inner = _batt_m_3->data.Selector;
                        if (!inner.arrow && !inner.mutate) {
                            {
                                const batt_m_batt_lang__ast_Expr *_batt_m_8 = inner.x;
                                if (_batt_m_8->tag == batt_m_batt_lang__ast_Expr_tag_Ident) {
                                    batt_m_batt_lang__ast_IdentExpr mod_id = _batt_m_8->data.Ident;
                                    {
                                        batt_opt_m_batt_lang__checker_TypeId _batt_m_9 = batt_m_codegen_Emitter_lookup_type_id(arena, self, mod_id.name, inner.name);
                                        if (_batt_m_9.ok) {
                                            batt_m_batt_lang__checker_TypeId tid = _batt_m_9.value;
                                            if (_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, tid, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
                                                return _batt_call_fn_batt_m_codegen_Emitter_emit_variant_call(arena, self, call, tid, sel.name, __FILE__, __LINE__);
                                            }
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
            bool *has_place_ptr = _batt_new_bool(arena, false);
            batt_text *place_ptr_code = _batt_new_text(arena, BATT_TEXT(""));
            batt_m_codegen_EmittedExpr recv = batt_m_codegen_Emitter_emit_recv_expr(arena, self, sel, has_place_ptr, place_ptr_code);
            if (batt_m_batt_lang__checker_Type_is_slice(arena, &recv.typ)) {
                if (batt_text_eq(sel.name, BATT_TEXT("push"))) {
                    batt_text sk = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &recv.typ), __FILE__, __LINE__)->slice_key;
                    batt_m_batt_lang__checker_Type elem_t = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &recv.typ), __FILE__, __LINE__);
                    batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, _batt_slice_ptr_m_batt_lang__ast_CallArg(call.pure_args, INT64_C(0), __FILE__, __LINE__)->expr, elem_t);
                    if (batt_m_codegen_fn_is_refined_type(arena, (&self->prog)->types, elem_t)) {
                        int64_t seq = self->match_seq;
                        self->match_seq = batt_add_i64(self->match_seq, INT64_C(1));
                        batt_text vname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_pv_"), batt_i64_to_text(arena, seq) }, 2);
                        batt_text elem_ct = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, elem_t);
                        batt_text rkey = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &elem_t), __FILE__, __LINE__)->slice_key;
                        batt_text rname = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &elem_t), __FILE__, __LINE__)->name;
                        batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ self->cur_indent, batt_m_codegen_fn_fmt_param_decl(arena, elem_ct, vname), BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 5));
                        if (!self->in_no_contracts_guard) {
                            batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
                        }
                        batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, batt_text_join(arena, (const batt_text[]){ self->cur_indent, BATT_TEXT("_BATT_CONTRACT(_batt_pred_"), rkey, BATT_TEXT("(arena, "), vname, BATT_TEXT("), \"refinement check failed for "), rname, BATT_TEXT("\");") }, 8));
                        if (!self->in_no_contracts_guard) {
                            batt_m_util__strbuf_StrBuf_push_line(arena, self->pre_stmts, BATT_TEXT("#endif"));
                        }
                        val_code = vname;
                    }
                    batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_MUT_SLICE_PUSH"), batt_m_batt_lang__checker_Type_id(arena, &recv.typ));
                    return batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_mut_slice_push_"), sk, BATT_TEXT("("), recv.code, BATT_TEXT(", "), val_code, BATT_TEXT(", __FILE__, __LINE__)") }, 7), ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }));
                }
                batt_opt_m_batt_lang__checker_SliceOp _batt_or_10 = batt_m_batt_lang__checker_slice_op_named(arena, sel.name);
                batt_m_batt_lang__checker_SliceOp _batt_orv_10 = _batt_or_10.ok ? _batt_or_10.value : batt_m_batt_lang__checker_SliceOp_ToText;
                batt_m_batt_lang__checker_SliceOp op = _batt_orv_10;
                batt_text code = batt_m_codegen_Emitter_slice_op_code(arena, self, op, recv);
                if ((op == batt_m_batt_lang__checker_SliceOp_Len) || (op == batt_m_batt_lang__checker_SliceOp_Cap)) {
                    return batt_m_codegen_fn_eexpr(arena, code, _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_i64_id(arena), __FILE__, __LINE__));
                }
                if (op == batt_m_batt_lang__checker_SliceOp_IsEmpty) {
                    return batt_m_codegen_fn_eexpr(arena, code, _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_bool_id(arena), __FILE__, __LINE__));
                }
                if ((op == batt_m_batt_lang__checker_SliceOp_First) || (op == batt_m_batt_lang__checker_SliceOp_Last)) {
                    return (batt_m_codegen_EmittedExpr){
                        .code = code,
                        .typ = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &recv.typ), __FILE__, __LINE__),
                        .is_opt = true,
                    };
                }
                return batt_m_codegen_fn_eexpr(arena, code, _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_text_id(arena), __FILE__, __LINE__));
            }
            batt_m_batt_lang__checker_TypeId target_tid = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &recv.typ), __FILE__, __LINE__);
            if (batt_text_eq(sel.name, BATT_TEXT("inspect"))) {
                return batt_m_codegen_fn_eexpr(arena, batt_m_codegen_Emitter_inspect_code(arena, self, target_tid, recv.code, sel.arrow), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_text_id(arena), __FILE__, __LINE__));
            }
            batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, target_tid, __FILE__, __LINE__);
            batt_opt_i64 _batt_m_11 = batt_m_codegen_fn_find_op_idx(arena, nt, sel.name);
            if (!_batt_m_11.ok) {
                batt_opt_i64 _batt_or_12 = batt_m_codegen_fn_find_field_idx(arena, nt, sel.name);
                int64_t _batt_orv_12 = _batt_or_12.ok ? _batt_or_12.value : INT64_C(0);
                int64_t fidx = _batt_orv_12;
                batt_m_batt_lang__checker_Type ft = _batt_slice_ptr_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__)->typ;
                batt_text base_code = recv.code;
                if (!batt_text_is_empty(base_code) && (batt_text_byte(base_code, INT64_C(0)) == (uint8_t)42)) {
                    base_code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), base_code, BATT_TEXT(")") }, 3);
                }
                batt_text fcode = batt_text_join(arena, (const batt_text[]){ base_code, BATT_TEXT("."), batt_m_codegen_fn_c_name(arena, sel.name) }, 3);
                if (sel.arrow) {
                    fcode = batt_text_join(arena, (const batt_text[]){ base_code, BATT_TEXT("->"), batt_m_codegen_fn_c_name(arena, sel.name) }, 3);
                }
                return batt_m_codegen_Emitter_emit_fn_value_call(arena, self, call, fcode, ft);
            }
            int64_t oidx = _batt_m_11.value;
            batt_m_batt_lang__checker_OpInfo op = _batt_slice_get_m_batt_lang__checker_OpInfo(nt.ops, oidx, __FILE__, __LINE__);
            if (op.is_builtin) {
                batt_text arg = recv.code;
                if (sel.arrow) {
                    {
                        const batt_m_batt_lang__ast_Expr *_batt_m_13 = sel.x;
                        switch (_batt_m_13->tag) {
                        case batt_m_batt_lang__ast_Expr_tag_Ident:
                        case batt_m_batt_lang__ast_Expr_tag_SelfExpr:
                        case batt_m_batt_lang__ast_Expr_tag_Selector: {
                            arg = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*"), arg }, 2);
                            break;
                        }
                        default: {
                            arg = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*("), arg, BATT_TEXT(")") }, 3);
                            break;
                        }
                        }
                    }
                }
                batt_m_util__strbuf_StrBuf *args = batt_m_util__strbuf_make(arena);
                batt_m_codegen_Emitter_emit_call_args_list(arena, self, args, call, op.sig, true);
                return (batt_m_codegen_EmittedExpr){
                    .code = batt_m_codegen_fn_builtin_code(arena, nt, op, arg, batt_m_util__strbuf_StrBuf_to_text(arena, args)),
                    .typ = op.sig.return_type,
                    .is_opt = op.sig.can_be_none,
                };
            }
            batt_text recv_arg = recv.code;
            if (*has_place_ptr) {
                recv_arg = *place_ptr_code;
            } else if (!sel.arrow) {
                recv_arg = batt_m_codegen_Emitter_recv_arg(arena, self, recv.code, batt_m_codegen_fn_is_c_lvalue_expr(arena, sel.x), target_tid);
            }
            if (!batt_m_batt_lang__checker_FuncId_is_none(arena, &op.func_id)) {
                batt_text callee = _batt_call_fn_batt_m_codegen_Emitter_callee_name(arena, self, op.func_id, __FILE__, __LINE__);
                batt_m_util__strbuf_StrBuf *args = batt_m_util__strbuf_make(arena);
                batt_m_codegen_Emitter_emit_call_args_list(arena, self, args, call, _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, op.func_id, __FILE__, __LINE__)->sig, true);
                return _batt_call_fn_batt_m_codegen_Emitter_func_call(arena, self, op.func_id, callee, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(", "), recv_arg, batt_m_util__strbuf_StrBuf_to_text(arena, args) }, 3), __FILE__, __LINE__);
            }
            bool wrapped = batt_m_codegen_fn_op_needs_wrapper(arena, (&self->prog)->types, op);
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
                return batt_m_codegen_fn_eexpr(arena, batt_m_util__strbuf_StrBuf_to_text(arena, b), ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }));
            }
            return (batt_m_codegen_EmittedExpr){
                .code = batt_m_util__strbuf_StrBuf_to_text(arena, b),
                .typ = op.sig.return_type,
                .is_opt = op.sig.can_be_none,
            };
        }
        default: {
            batt_m_codegen_EmittedExpr cr = batt_m_codegen_Emitter_emit_expr(arena, self, call.callee);
            return batt_m_codegen_Emitter_emit_fn_value_call(arena, self, call, cr.code, cr.typ);
        }
        }
    }
}

static batt_opt_text batt_m_codegen_fn_c_builtin_type_name(batt_arena *, batt_text name) {
    if (batt_text_eq(name, BATT_TEXT("bool"))) {
        return (batt_opt_text){ .ok = true, .value = BATT_TEXT("bool") };
    }
    if (batt_text_eq(name, BATT_TEXT("u8"))) {
        return (batt_opt_text){ .ok = true, .value = BATT_TEXT("uint8_t") };
    }
    if (batt_text_eq(name, BATT_TEXT("i64"))) {
        return (batt_opt_text){ .ok = true, .value = BATT_TEXT("int64_t") };
    }
    if (batt_text_eq(name, BATT_TEXT("text"))) {
        return (batt_opt_text){ .ok = true, .value = BATT_TEXT("batt_text") };
    }
    return (batt_opt_text){ .ok = false };
}

static bool batt_m_codegen_fn_is_c_keyword(batt_arena *, batt_text name) {
    int64_t n = batt_text_len(name);
    if (n == INT64_C(2)) {
        return batt_text_eq(name, BATT_TEXT("do"));
    }
    if (n == INT64_C(3)) {
        return batt_text_eq(name, BATT_TEXT("int"));
    }
    if (n == INT64_C(4)) {
        if ((batt_text_eq(name, BATT_TEXT("auto")) || batt_text_eq(name, BATT_TEXT("bool"))) || batt_text_eq(name, BATT_TEXT("case"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("char")) || batt_text_eq(name, BATT_TEXT("goto"))) || batt_text_eq(name, BATT_TEXT("long"))) {
            return true;
        }
        return batt_text_eq(name, BATT_TEXT("void"));
    }
    if (n == INT64_C(5)) {
        if ((batt_text_eq(name, BATT_TEXT("const")) || batt_text_eq(name, BATT_TEXT("float"))) || batt_text_eq(name, BATT_TEXT("short"))) {
            return true;
        }
        return batt_text_eq(name, BATT_TEXT("union"));
    }
    if (n == INT64_C(6)) {
        if ((batt_text_eq(name, BATT_TEXT("double")) || batt_text_eq(name, BATT_TEXT("extern"))) || batt_text_eq(name, BATT_TEXT("inline"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("signed")) || batt_text_eq(name, BATT_TEXT("sizeof"))) || batt_text_eq(name, BATT_TEXT("static"))) {
            return true;
        }
        return (batt_text_eq(name, BATT_TEXT("switch")) || batt_text_eq(name, BATT_TEXT("typeof")));
    }
    if (n == INT64_C(7)) {
        if ((batt_text_eq(name, BATT_TEXT("alignas")) || batt_text_eq(name, BATT_TEXT("alignof"))) || batt_text_eq(name, BATT_TEXT("default"))) {
            return true;
        }
        return (batt_text_eq(name, BATT_TEXT("nullptr")) || batt_text_eq(name, BATT_TEXT("typedef")));
    }
    if (n == INT64_C(8)) {
        if ((batt_text_eq(name, BATT_TEXT("register")) || batt_text_eq(name, BATT_TEXT("restrict"))) || batt_text_eq(name, BATT_TEXT("unsigned"))) {
            return true;
        }
        return batt_text_eq(name, BATT_TEXT("volatile"));
    }
    if (n == INT64_C(9)) {
        return batt_text_eq(name, BATT_TEXT("constexpr"));
    }
    if (n == INT64_C(12)) {
        return batt_text_eq(name, BATT_TEXT("thread_local"));
    }
    if (n == INT64_C(13)) {
        return (batt_text_eq(name, BATT_TEXT("static_assert")) || batt_text_eq(name, BATT_TEXT("typeof_unqual")));
    }
    return false;
}

static bool batt_m_codegen_fn_is_c_std_name(batt_arena *, batt_text name) {
    int64_t n = batt_text_len(name);
    if (n == INT64_C(3)) {
        return ((batt_text_eq(name, BATT_TEXT("EOF")) || batt_text_eq(name, BATT_TEXT("abs"))) || batt_text_eq(name, BATT_TEXT("div")));
    }
    if (n == INT64_C(4)) {
        if ((batt_text_eq(name, BATT_TEXT("NULL")) || batt_text_eq(name, BATT_TEXT("atof"))) || batt_text_eq(name, BATT_TEXT("atoi"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("atol")) || batt_text_eq(name, BATT_TEXT("exit"))) || batt_text_eq(name, BATT_TEXT("feof"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("free")) || batt_text_eq(name, BATT_TEXT("getc"))) || batt_text_eq(name, BATT_TEXT("labs"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("ldiv")) || batt_text_eq(name, BATT_TEXT("putc"))) || batt_text_eq(name, BATT_TEXT("puts"))) {
            return true;
        }
        return batt_text_eq(name, BATT_TEXT("rand"));
    }
    if (n == INT64_C(5)) {
        if ((batt_text_eq(name, BATT_TEXT("abort")) || batt_text_eq(name, BATT_TEXT("atoll"))) || batt_text_eq(name, BATT_TEXT("fgetc"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("fgets")) || batt_text_eq(name, BATT_TEXT("fopen"))) || batt_text_eq(name, BATT_TEXT("fputc"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("fputs")) || batt_text_eq(name, BATT_TEXT("fread"))) || batt_text_eq(name, BATT_TEXT("fseek"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("ftell")) || batt_text_eq(name, BATT_TEXT("llabs"))) || batt_text_eq(name, BATT_TEXT("lldiv"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("mblen")) || batt_text_eq(name, BATT_TEXT("qsort"))) || batt_text_eq(name, BATT_TEXT("scanf"))) {
            return true;
        }
        return (batt_text_eq(name, BATT_TEXT("srand")) || batt_text_eq(name, BATT_TEXT("stdin")));
    }
    if (n == INT64_C(6)) {
        if ((batt_text_eq(name, BATT_TEXT("BUFSIZ")) || batt_text_eq(name, BATT_TEXT("INT8_C"))) || batt_text_eq(name, BATT_TEXT("atexit"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("calloc")) || batt_text_eq(name, BATT_TEXT("fclose"))) || batt_text_eq(name, BATT_TEXT("ferror"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("fflush")) || batt_text_eq(name, BATT_TEXT("fscanf"))) || batt_text_eq(name, BATT_TEXT("fwrite"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("getenv")) || batt_text_eq(name, BATT_TEXT("malloc"))) || batt_text_eq(name, BATT_TEXT("mbtowc"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("memchr")) || batt_text_eq(name, BATT_TEXT("memcmp"))) || batt_text_eq(name, BATT_TEXT("memcpy"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("memset")) || batt_text_eq(name, BATT_TEXT("perror"))) || batt_text_eq(name, BATT_TEXT("printf"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("remove")) || batt_text_eq(name, BATT_TEXT("rename"))) || batt_text_eq(name, BATT_TEXT("rewind"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("setbuf")) || batt_text_eq(name, BATT_TEXT("size_t"))) || batt_text_eq(name, BATT_TEXT("sscanf"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("stderr")) || batt_text_eq(name, BATT_TEXT("stdout"))) || batt_text_eq(name, BATT_TEXT("strcat"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("strchr")) || batt_text_eq(name, BATT_TEXT("strcmp"))) || batt_text_eq(name, BATT_TEXT("strcpy"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("strdup")) || batt_text_eq(name, BATT_TEXT("strlen"))) || batt_text_eq(name, BATT_TEXT("strspn"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("strstr")) || batt_text_eq(name, BATT_TEXT("strtod"))) || batt_text_eq(name, BATT_TEXT("strtof"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("strtok")) || batt_text_eq(name, BATT_TEXT("strtol"))) || batt_text_eq(name, BATT_TEXT("system"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("tmpnam")) || batt_text_eq(name, BATT_TEXT("ungetc"))) || batt_text_eq(name, BATT_TEXT("vscanf"))) {
            return true;
        }
        return batt_text_eq(name, BATT_TEXT("wctomb"));
    }
    if (n == INT64_C(7)) {
        if ((batt_text_eq(name, BATT_TEXT("INT16_C")) || batt_text_eq(name, BATT_TEXT("INT32_C"))) || batt_text_eq(name, BATT_TEXT("INT64_C"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("TMP_MAX")) || batt_text_eq(name, BATT_TEXT("UINT8_C"))) || batt_text_eq(name, BATT_TEXT("bsearch"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("fgetpos")) || batt_text_eq(name, BATT_TEXT("fprintf"))) || batt_text_eq(name, BATT_TEXT("freopen"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("fsetpos")) || batt_text_eq(name, BATT_TEXT("getchar"))) || batt_text_eq(name, BATT_TEXT("int64_t"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("memccpy")) || batt_text_eq(name, BATT_TEXT("memmove"))) || batt_text_eq(name, BATT_TEXT("putchar"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("realloc")) || batt_text_eq(name, BATT_TEXT("setvbuf"))) || batt_text_eq(name, BATT_TEXT("sprintf"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("strcoll")) || batt_text_eq(name, BATT_TEXT("strcspn"))) || batt_text_eq(name, BATT_TEXT("strncat"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("strncmp")) || batt_text_eq(name, BATT_TEXT("strncpy"))) || batt_text_eq(name, BATT_TEXT("strndup"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("strpbrk")) || batt_text_eq(name, BATT_TEXT("strrchr"))) || batt_text_eq(name, BATT_TEXT("strtold"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("strtoll")) || batt_text_eq(name, BATT_TEXT("strtoul"))) || batt_text_eq(name, BATT_TEXT("strxfrm"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("tmpfile")) || batt_text_eq(name, BATT_TEXT("uint8_t"))) || batt_text_eq(name, BATT_TEXT("vfscanf"))) {
            return true;
        }
        return (batt_text_eq(name, BATT_TEXT("vprintf")) || batt_text_eq(name, BATT_TEXT("vsscanf")));
    }
    if (n == INT64_C(8)) {
        if ((batt_text_eq(name, BATT_TEXT("INT8_MAX")) || batt_text_eq(name, BATT_TEXT("INT8_MIN"))) || batt_text_eq(name, BATT_TEXT("INTMAX_C"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("L_tmpnam")) || batt_text_eq(name, BATT_TEXT("RAND_MAX"))) || batt_text_eq(name, BATT_TEXT("SEEK_CUR"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("SEEK_END")) || batt_text_eq(name, BATT_TEXT("SEEK_SET"))) || batt_text_eq(name, BATT_TEXT("SIZE_MAX"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("UINT16_C")) || batt_text_eq(name, BATT_TEXT("UINT32_C"))) || batt_text_eq(name, BATT_TEXT("UINT64_C"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("WINT_MAX")) || batt_text_eq(name, BATT_TEXT("WINT_MIN"))) || batt_text_eq(name, BATT_TEXT("clearerr"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("mbstowcs")) || batt_text_eq(name, BATT_TEXT("offsetof"))) || batt_text_eq(name, BATT_TEXT("snprintf"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("strerror")) || batt_text_eq(name, BATT_TEXT("strfromd"))) || batt_text_eq(name, BATT_TEXT("strfromf"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("strfroml")) || batt_text_eq(name, BATT_TEXT("strtod32"))) || batt_text_eq(name, BATT_TEXT("strtod64"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("strtoull")) || batt_text_eq(name, BATT_TEXT("vfprintf"))) || batt_text_eq(name, BATT_TEXT("vsprintf"))) {
            return true;
        }
        return batt_text_eq(name, BATT_TEXT("wcstombs"));
    }
    if (n == INT64_C(9)) {
        if ((batt_text_eq(name, BATT_TEXT("FOPEN_MAX")) || batt_text_eq(name, BATT_TEXT("INT16_MAX"))) || batt_text_eq(name, BATT_TEXT("INT16_MIN"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("INT32_MAX")) || batt_text_eq(name, BATT_TEXT("INT32_MIN"))) || batt_text_eq(name, BATT_TEXT("INT64_MAX"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("INT64_MIN")) || batt_text_eq(name, BATT_TEXT("UINT8_MAX"))) || batt_text_eq(name, BATT_TEXT("UINTMAX_C"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("WCHAR_MAX")) || batt_text_eq(name, BATT_TEXT("WCHAR_MIN"))) || batt_text_eq(name, BATT_TEXT("call_once"))) {
            return true;
        }
        return (batt_text_eq(name, BATT_TEXT("strtod128")) || batt_text_eq(name, BATT_TEXT("vsnprintf")));
    }
    if (n == INT64_C(10)) {
        if ((batt_text_eq(name, BATT_TEXT("INT8_WIDTH")) || batt_text_eq(name, BATT_TEXT("INTMAX_MAX"))) || batt_text_eq(name, BATT_TEXT("INTMAX_MIN"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("INTPTR_MAX")) || batt_text_eq(name, BATT_TEXT("INTPTR_MIN"))) || batt_text_eq(name, BATT_TEXT("MB_CUR_MAX"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("SIZE_WIDTH")) || batt_text_eq(name, BATT_TEXT("UINT16_MAX"))) || batt_text_eq(name, BATT_TEXT("UINT32_MAX"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("UINT64_MAX")) || batt_text_eq(name, BATT_TEXT("WINT_WIDTH"))) || batt_text_eq(name, BATT_TEXT("free_sized"))) {
            return true;
        }
        return ((batt_text_eq(name, BATT_TEXT("quick_exit")) || batt_text_eq(name, BATT_TEXT("strfromd32"))) || batt_text_eq(name, BATT_TEXT("strfromd64")));
    }
    if (n == INT64_C(11)) {
        if ((batt_text_eq(name, BATT_TEXT("INT16_WIDTH")) || batt_text_eq(name, BATT_TEXT("INT32_WIDTH"))) || batt_text_eq(name, BATT_TEXT("INT64_WIDTH"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("PTRDIFF_MAX")) || batt_text_eq(name, BATT_TEXT("PTRDIFF_MIN"))) || batt_text_eq(name, BATT_TEXT("UINT8_WIDTH"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("UINTMAX_MAX")) || batt_text_eq(name, BATT_TEXT("UINTPTR_MAX"))) || batt_text_eq(name, BATT_TEXT("WCHAR_WIDTH"))) {
            return true;
        }
        return (batt_text_eq(name, BATT_TEXT("strfromd128")) || batt_text_eq(name, BATT_TEXT("unreachable")));
    }
    if (n == INT64_C(12)) {
        if ((batt_text_eq(name, BATT_TEXT("EXIT_FAILURE")) || batt_text_eq(name, BATT_TEXT("EXIT_SUCCESS"))) || batt_text_eq(name, BATT_TEXT("FILENAME_MAX"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("INTMAX_WIDTH")) || batt_text_eq(name, BATT_TEXT("INTPTR_WIDTH"))) || batt_text_eq(name, BATT_TEXT("UINT16_WIDTH"))) {
            return true;
        }
        return ((batt_text_eq(name, BATT_TEXT("UINT32_WIDTH")) || batt_text_eq(name, BATT_TEXT("UINT64_WIDTH"))) || batt_text_eq(name, BATT_TEXT("memalignment")));
    }
    if (n == INT64_C(13)) {
        if ((batt_text_eq(name, BATT_TEXT("INT_FAST8_MAX")) || batt_text_eq(name, BATT_TEXT("INT_FAST8_MIN"))) || batt_text_eq(name, BATT_TEXT("PTRDIFF_WIDTH"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("UINTMAX_WIDTH")) || batt_text_eq(name, BATT_TEXT("UINTPTR_WIDTH"))) || batt_text_eq(name, BATT_TEXT("aligned_alloc"))) {
            return true;
        }
        return batt_text_eq(name, BATT_TEXT("at_quick_exit"));
    }
    if (n == INT64_C(14)) {
        if ((batt_text_eq(name, BATT_TEXT("INT_FAST16_MAX")) || batt_text_eq(name, BATT_TEXT("INT_FAST16_MIN"))) || batt_text_eq(name, BATT_TEXT("INT_FAST32_MAX"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("INT_FAST32_MIN")) || batt_text_eq(name, BATT_TEXT("INT_FAST64_MAX"))) || batt_text_eq(name, BATT_TEXT("INT_FAST64_MIN"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("INT_LEAST8_MAX")) || batt_text_eq(name, BATT_TEXT("INT_LEAST8_MIN"))) || batt_text_eq(name, BATT_TEXT("ONCE_FLAG_INIT"))) {
            return true;
        }
        return ((batt_text_eq(name, BATT_TEXT("SIG_ATOMIC_MAX")) || batt_text_eq(name, BATT_TEXT("SIG_ATOMIC_MIN"))) || batt_text_eq(name, BATT_TEXT("UINT_FAST8_MAX")));
    }
    if (n == INT64_C(15)) {
        if ((batt_text_eq(name, BATT_TEXT("INT_FAST8_WIDTH")) || batt_text_eq(name, BATT_TEXT("INT_LEAST16_MAX"))) || batt_text_eq(name, BATT_TEXT("INT_LEAST16_MIN"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("INT_LEAST32_MAX")) || batt_text_eq(name, BATT_TEXT("INT_LEAST32_MIN"))) || batt_text_eq(name, BATT_TEXT("INT_LEAST64_MAX"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("INT_LEAST64_MIN")) || batt_text_eq(name, BATT_TEXT("UINT_FAST16_MAX"))) || batt_text_eq(name, BATT_TEXT("UINT_FAST32_MAX"))) {
            return true;
        }
        return ((batt_text_eq(name, BATT_TEXT("UINT_FAST64_MAX")) || batt_text_eq(name, BATT_TEXT("UINT_LEAST8_MAX"))) || batt_text_eq(name, BATT_TEXT("memset_explicit")));
    }
    if (n == INT64_C(16)) {
        if ((batt_text_eq(name, BATT_TEXT("INT_FAST16_WIDTH")) || batt_text_eq(name, BATT_TEXT("INT_FAST32_WIDTH"))) || batt_text_eq(name, BATT_TEXT("INT_FAST64_WIDTH"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("INT_LEAST8_WIDTH")) || batt_text_eq(name, BATT_TEXT("SIG_ATOMIC_WIDTH"))) || batt_text_eq(name, BATT_TEXT("UINT_FAST8_WIDTH"))) {
            return true;
        }
        return ((batt_text_eq(name, BATT_TEXT("UINT_LEAST16_MAX")) || batt_text_eq(name, BATT_TEXT("UINT_LEAST32_MAX"))) || batt_text_eq(name, BATT_TEXT("UINT_LEAST64_MAX")));
    }
    if (n == INT64_C(17)) {
        if ((batt_text_eq(name, BATT_TEXT("INT_LEAST16_WIDTH")) || batt_text_eq(name, BATT_TEXT("INT_LEAST32_WIDTH"))) || batt_text_eq(name, BATT_TEXT("INT_LEAST64_WIDTH"))) {
            return true;
        }
        if ((batt_text_eq(name, BATT_TEXT("UINT_FAST16_WIDTH")) || batt_text_eq(name, BATT_TEXT("UINT_FAST32_WIDTH"))) || batt_text_eq(name, BATT_TEXT("UINT_FAST64_WIDTH"))) {
            return true;
        }
        return batt_text_eq(name, BATT_TEXT("UINT_LEAST8_WIDTH"));
    }
    if (n == INT64_C(18)) {
        if ((batt_text_eq(name, BATT_TEXT("UINT_LEAST16_WIDTH")) || batt_text_eq(name, BATT_TEXT("UINT_LEAST32_WIDTH"))) || batt_text_eq(name, BATT_TEXT("UINT_LEAST64_WIDTH"))) {
            return true;
        }
        return batt_text_eq(name, BATT_TEXT("free_aligned_sized"));
    }
    return false;
}

static batt_text batt_m_codegen_fn_c_name(batt_arena *arena, batt_text name) {
    int64_t start = INT64_C(0);
    while (((batt_sub_i64(batt_text_len(name), start) > INT64_C(2)) && (batt_text_byte(name, start) == (uint8_t)117)) && (batt_text_byte(name, batt_add_i64(start, INT64_C(1))) == (uint8_t)95)) {
        start = batt_add_i64(start, INT64_C(2));
    }
    if (batt_m_codegen_fn_is_c_reserved_prefix(arena, batt_text_sub(name, start, true, batt_text_len(name)))) {
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("u_"), name }, 2);
    }
    int64_t n = batt_text_len(name);
    while ((n > INT64_C(0)) && (batt_text_byte(name, batt_sub_i64(n, INT64_C(1))) == (uint8_t)95)) {
        n = batt_sub_i64(n, INT64_C(1));
    }
    batt_text base = batt_text_sub(name, INT64_C(0), true, n);
    if (batt_m_codegen_fn_is_c_keyword(arena, base) || batt_m_codegen_fn_is_c_std_name(arena, base)) {
        return batt_text_join(arena, (const batt_text[]){ name, BATT_TEXT("_") }, 2);
    }
    return name;
}

static bool batt_m_codegen_fn_is_c_reserved_prefix(batt_arena *, batt_text name) {
    if ((batt_text_len(name) >= INT64_C(2)) && (batt_text_byte(name, INT64_C(0)) == (uint8_t)95)) {
        uint8_t c = batt_text_byte(name, INT64_C(1));
        if ((c == (uint8_t)95) || ((c >= (uint8_t)65) && (c <= (uint8_t)90))) {
            return true;
        }
    }
    return (((batt_text_starts_with(name, BATT_TEXT("batt_")) || batt_text_starts_with(name, BATT_TEXT("_batt_"))) || batt_text_starts_with(name, BATT_TEXT("BATT_"))) || batt_text_starts_with(name, BATT_TEXT("_BATT_")));
}

static batt_text batt_m_codegen_fn_c_eff_type_name(batt_arena *arena, batt_text pkg_name, batt_text name) {
    batt_opt_text _batt_or_0 = batt_m_codegen_fn_c_builtin_type_name(arena, name);
    batt_text _batt_orv_0 = _batt_or_0.ok ? _batt_or_0.value : batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), pkg_name, BATT_TEXT("_"), name }, 4);
    return _batt_orv_0;
}

static batt_text batt_m_codegen_fn_c_eff_slice_key(batt_arena *arena, batt_text pkg_name, batt_text name) {
    {
        batt_opt_text _batt_m_0 = batt_m_codegen_fn_c_builtin_type_name(arena, name);
        if (_batt_m_0.ok) {
            return name;
        }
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

static batt_text batt_m_codegen_fn_c_eff_ast_type_key(batt_arena *arena, batt_text pkg_name, batt_m_batt_lang__ast_TypeExpr te) {
    batt_text sk = batt_m_codegen_fn_c_eff_slice_key(arena, pkg_name, te.name);
    if (te.is_slice) {
        if (te.is_mut) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mslice_"), sk }, 2);
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("slice_"), sk }, 2);
    }
    if (te.is_ptr) {
        if (te.is_mut) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mptr_"), sk }, 2);
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("ptr_"), sk }, 2);
    }
    return sk;
}

static batt_text batt_m_codegen_fn_c_eff_ast_return_type(batt_arena *arena, batt_text pkg_name, batt_m_batt_lang__ast_Signature sig) {
    {
        batt_m_batt_lang__ast_OptTypeExpr _batt_m_0 = sig.return_type;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__ast_OptTypeExpr_tag_None: {
            return BATT_TEXT("void");
        }
        case batt_m_batt_lang__ast_OptTypeExpr_tag_Some: {
            batt_m_batt_lang__ast_TypeExpr te = _batt_m_0.data.Some;
            if (sig.can_be_none) {
                return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_opt_"), batt_m_codegen_fn_c_eff_ast_type_key(arena, pkg_name, te) }, 2);
            }
            return batt_m_codegen_fn_c_eff_ast_type(arena, pkg_name, te);
        }
        }
    }
}

static void batt_m_codegen_fn_emit_eff_opt_typedef(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_text pkg_name, batt_m_batt_lang__ast_Signature sig) {
    if (!sig.can_be_none) {
        return;
    }
    {
        batt_m_batt_lang__ast_OptTypeExpr _batt_m_0 = sig.return_type;
        if (_batt_m_0.tag == batt_m_batt_lang__ast_OptTypeExpr_tag_Some) {
            batt_m_batt_lang__ast_TypeExpr te = _batt_m_0.data.Some;
            if (!te.is_ptr && !te.is_slice) {
                return;
            }
            batt_text key = batt_m_codegen_fn_c_eff_ast_type_key(arena, pkg_name, te);
            batt_text ct = batt_m_codegen_fn_c_eff_ast_type(arena, pkg_name, te);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                BATT_TEXT("#ifndef _BATT_OPT_"),
                key,
                BATT_TEXT(
                    "\n"
                    "#define _BATT_OPT_"
                ),
                key,
                BATT_TEXT(
                    "\n"
                    "typedef struct batt_opt_"
                ),
                key,
                BATT_TEXT(" { bool ok; "),
                batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("value")),
                BATT_TEXT("; } batt_opt_"),
                key,
                BATT_TEXT(
                    ";\n"
                    "#endif"
                ),
            }, 11));
        }
    }
}

static batt_text batt_m_codegen_fn_find_eff_pkg_by_alias(batt_arena *, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_text alias) {
    {
        batt_slice_m_batt_lang__loader_LoadedEffect _batt_it_0 = effects;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__loader_LoadedEffect eff = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(eff.alias, alias)) {
                return eff.pkg_name;
            }
        }
    }
    return alias;
}

static batt_text batt_m_codegen_fn_c_plat_ast_type(batt_arena *arena, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_m_batt_lang__ast_TypeExpr te) {
    batt_text pkg_name = BATT_TEXT("");
    if (!batt_text_is_empty(te.module_name)) {
        pkg_name = batt_m_codegen_fn_find_eff_pkg_by_alias(arena, effects, te.module_name);
    }
    return batt_m_codegen_fn_c_eff_ast_type(arena, pkg_name, te);
}

static batt_text batt_m_codegen_fn_c_plat_ast_type_key(batt_arena *arena, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_m_batt_lang__ast_TypeExpr te) {
    batt_text pkg_name = BATT_TEXT("");
    if (!batt_text_is_empty(te.module_name)) {
        pkg_name = batt_m_codegen_fn_find_eff_pkg_by_alias(arena, effects, te.module_name);
    }
    return batt_m_codegen_fn_c_eff_ast_type_key(arena, pkg_name, te);
}

static batt_text batt_m_codegen_fn_c_plat_ast_return_type(batt_arena *arena, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_m_batt_lang__ast_Signature sig) {
    {
        batt_m_batt_lang__ast_OptTypeExpr _batt_m_0 = sig.return_type;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__ast_OptTypeExpr_tag_None: {
            return BATT_TEXT("void");
        }
        case batt_m_batt_lang__ast_OptTypeExpr_tag_Some: {
            batt_m_batt_lang__ast_TypeExpr te = _batt_m_0.data.Some;
            if (sig.can_be_none) {
                return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_opt_"), batt_m_codegen_fn_c_plat_ast_type_key(arena, effects, te) }, 2);
            }
            return batt_m_codegen_fn_c_plat_ast_type(arena, effects, te);
        }
        }
    }
}

static void batt_m_codegen_fn_emit_plat_opt_typedef(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_m_batt_lang__ast_Signature sig) {
    if (!sig.can_be_none) {
        return;
    }
    {
        batt_m_batt_lang__ast_OptTypeExpr _batt_m_0 = sig.return_type;
        if (_batt_m_0.tag == batt_m_batt_lang__ast_OptTypeExpr_tag_Some) {
            batt_m_batt_lang__ast_TypeExpr te = _batt_m_0.data.Some;
            if (!te.is_ptr && !te.is_slice) {
                return;
            }
            batt_text key = batt_m_codegen_fn_c_plat_ast_type_key(arena, effects, te);
            batt_text ct = batt_m_codegen_fn_c_plat_ast_type(arena, effects, te);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
                BATT_TEXT("#ifndef _BATT_OPT_"),
                key,
                BATT_TEXT(
                    "\n"
                    "#define _BATT_OPT_"
                ),
                key,
                BATT_TEXT(
                    "\n"
                    "typedef struct batt_opt_"
                ),
                key,
                BATT_TEXT(" { bool ok; "),
                batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("value")),
                BATT_TEXT("; } batt_opt_"),
                key,
                BATT_TEXT(
                    ";\n"
                    "#endif"
                ),
            }, 11));
        }
    }
}

static batt_text batt_m_codegen_fn_c_resolved_type(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_Type t) {
    if (batt_m_batt_lang__checker_Type_is_void(arena, &t)) {
        return BATT_TEXT("void");
    }
    batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__);
    if (batt_m_batt_lang__checker_Type_is_slice(arena, &t)) {
        if (batt_m_batt_lang__checker_Type_is_mut(arena, &t)) {
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_mut_slice_"), nt.slice_key }, 2);
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_slice_"), nt.slice_key }, 2);
    }
    if (batt_m_batt_lang__checker_Type_is_ptr(arena, &t)) {
        if (batt_m_batt_lang__checker_Type_is_mut(arena, &t)) {
            return batt_text_join(arena, (const batt_text[]){ nt.cname, BATT_TEXT(" *") }, 2);
        }
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("const "), nt.cname, BATT_TEXT(" *") }, 3);
    }
    return nt.cname;
}

static batt_text batt_m_codegen_fn_c_opt_type(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_Type t) {
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_opt_"), batt_m_codegen_fn_type_helper_key(arena, types, t) }, 2);
}

static void batt_m_codegen_fn_emit_opt_typedef(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_Type t) {
    if (!batt_m_batt_lang__checker_Type_is_ref(arena, &t)) {
        return;
    }
    batt_text key = batt_m_codegen_fn_type_helper_key(arena, types, t);
    batt_text ct = batt_m_codegen_fn_c_resolved_type(arena, types, t);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT("#ifndef _BATT_OPT_"),
        key,
        BATT_TEXT(
            "\n"
            "#define _BATT_OPT_"
        ),
        key,
        BATT_TEXT(
            "\n"
            "typedef struct batt_opt_"
        ),
        key,
        BATT_TEXT(" { bool ok; "),
        batt_m_codegen_fn_fmt_param_decl(arena, ct, BATT_TEXT("value")),
        BATT_TEXT("; } batt_opt_"),
        key,
        BATT_TEXT(
            ";\n"
            "#endif"
        ),
    }, 11));
}

static batt_text batt_m_codegen_fn_c_resolved_return_type(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_ResolvedSig sig) {
    if (!sig.has_return) {
        return BATT_TEXT("void");
    }
    if (sig.can_be_none) {
        return batt_m_codegen_fn_c_opt_type(arena, types, sig.return_type);
    }
    return batt_m_codegen_fn_c_resolved_type(arena, types, sig.return_type);
}

static batt_text batt_m_codegen_fn_fmt_param_decl(batt_arena *arena, batt_text ctype, batt_text name) {
    if (batt_text_is_empty(ctype) || (batt_text_byte(ctype, batt_sub_i64(batt_text_len(ctype), INT64_C(1))) != (uint8_t)42)) {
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
    if (!batt_text_is_empty(leading)) {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, leading);
        count = INT64_C(1);
    }
    int64_t unused_idx = INT64_C(0);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_0 = sig.effect_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_Param p = _batt_it_0->ptr[_batt_i_0];
            if (count > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_text pname = batt_m_codegen_fn_c_name(arena, p.name);
            if (batt_text_eq(p.name, BATT_TEXT("_"))) {
                pname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_unused_"), batt_i64_to_text(arena, unused_idx) }, 2);
                unused_idx = batt_add_i64(unused_idx, INT64_C(1));
            }
            batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_eff_ast_type(arena, pkg_name, p.typ), pname);
            count = batt_add_i64(count, INT64_C(1));
        }
    }
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_1 = sig.pure_params;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__ast_Param p = _batt_it_1->ptr[_batt_i_1];
            if (count > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_text pname = batt_m_codegen_fn_c_name(arena, p.name);
            if (batt_text_eq(p.name, BATT_TEXT("_"))) {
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
    if (!batt_text_is_empty(leading)) {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, leading);
        count = INT64_C(1);
    }
    int64_t unused_idx = INT64_C(0);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_0 = sig.effect_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_Param p = _batt_it_0->ptr[_batt_i_0];
            if (count > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_text pname = batt_m_codegen_fn_c_name(arena, p.name);
            if (batt_text_eq(p.name, BATT_TEXT("_"))) {
                pname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_unused_"), batt_i64_to_text(arena, unused_idx) }, 2);
                unused_idx = batt_add_i64(unused_idx, INT64_C(1));
            }
            batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_plat_ast_type(arena, effects, p.typ), pname);
            count = batt_add_i64(count, INT64_C(1));
        }
    }
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_1 = sig.pure_params;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__ast_Param p = _batt_it_1->ptr[_batt_i_1];
            if (count > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_text pname = batt_m_codegen_fn_c_name(arena, p.name);
            if (batt_text_eq(p.name, BATT_TEXT("_"))) {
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

static void batt_m_codegen_fn_push_line_directive(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, bool emit_lines, batt_text file, int64_t line) {
    if ((!emit_lines || batt_text_is_empty(file)) || (line <= INT64_C(0))) {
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

static void batt_m_codegen_Emitter_fail_ir(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_text what) {
    if (self->has_err) {
        return;
    }
    self->has_err = true;
    self->err = batt_m_util__diag_make(arena, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("internal error: typed IR: "), what }, 2));
}

static batt_m_codegen_EmitResult batt_m_codegen_Emitter_finish(batt_arena *, const batt_m_codegen_Emitter *self, batt_text code) {
    if (self->has_err) {
        return (batt_m_codegen_EmitResult){ .tag = batt_m_codegen_EmitResult_tag_Err, .data = { .Err = self->err } };
    }
    return (batt_m_codegen_EmitResult){ .tag = batt_m_codegen_EmitResult_tag_Ok, .data = { .Ok = code } };
}

static batt_text batt_m_codegen_Emitter_emit_predicate(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_NamedType nt) {
    self->contract_params = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena));
    batt_m_batt_lang__checker_Condition cond = ((batt_m_batt_lang__checker_Condition){ .tag = batt_m_batt_lang__checker_Condition_tag_None });
    if (batt_m_batt_lang__checker_Types_has(arena, &(&self->prog)->types, nt.id)) {
        cond = _batt_call_fn_batt_m_batt_lang__checker_CheckedProgram_predicate(arena, &self->prog, nt.id, __FILE__, __LINE__);
    }
    return batt_m_codegen_Emitter_emit_condition(arena, self, cond, nt.refined_decl.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'"), nt.name, BATT_TEXT("'") }, 3));
}

static batt_text batt_m_codegen_Emitter_emit_condition(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Condition cond, batt_m_util__diag_Pos pos, batt_text what) {
    batt_m_batt_lang__checker_Condition _batt_m_0 = cond;
    if (_batt_m_0.tag != batt_m_batt_lang__checker_Condition_tag_Typed) {
        batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("no condition for "), what }, 2));
        return BATT_TEXT("");
    }
    batt_m_batt_lang__checker_IrCond c = _batt_m_0.data.Typed;
    bool was_in = self->in_condition;
    self->in_condition = true;
    batt_text code = BATT_TEXT("");
    batt_m_codegen_Emitter_need_index(arena, self, pos, BATT_TEXT("expression"), c.root.index, batt_m_batt_lang__checker_IrExprs_len(arena, &c.exprs));
    batt_m_codegen_Emitter_check_ir(arena, self, c.exprs);
    if (!self->has_err) {
        code = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, c.exprs, c.root, __FILE__, __LINE__).code;
    }
    self->in_condition = was_in;
    return code;
}

static void batt_m_codegen_Emitter_check_ir(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs) {
    {
        batt_slice_m_batt_lang__checker_IrExpr _batt_it_0 = exprs.list;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_IrExpr e = _batt_it_0->ptr[_batt_i_0];
            if (self->has_err) {
                return;
            }
            bool has_type = batt_m_batt_lang__checker_Types_has(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &e.typ));
            {
                batt_m_batt_lang__checker_IrNode _batt_m_1 = e.node;
                if (_batt_m_1.tag == batt_m_batt_lang__checker_IrNode_tag_Tree) {
                    has_type = (has_type || batt_m_batt_lang__checker_Type_is_void(arena, &e.typ));
                }
            }
            if (!has_type) {
                batt_m_codegen_Emitter_fail_ir(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("expression "), batt_i64_to_text(arena, i), BATT_TEXT(" has no type") }, 3));
                return;
            }
            batt_m_codegen_Emitter_check_ir_expr(arena, self, exprs, (batt_m_batt_lang__checker_ExprId){ .index = i });
        }
    }
}

static int64_t batt_m_codegen_Emitter_param_count(batt_arena *, const batt_m_codegen_Emitter *self) {
    if (self->in_condition) {
        return (int64_t)(*(&self->contract_params))->len;
    }
    return (int64_t)(*(&self->contract_names))->len;
}

static void batt_m_codegen_Emitter_start_body(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrBody body, batt_m_util__diag_Pos pos) {
    self->body = body;
    batt_m_codegen_Emitter_check_ir(arena, self, body.exprs);
    {
        batt_slice_m_batt_lang__checker_IrLocal _batt_it_0 = body.locals;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_IrLocal l = _batt_it_0->ptr[_batt_i_0];
            if (!batt_m_batt_lang__checker_Types_has(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &l.typ))) {
                batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("variable '"), l.name, BATT_TEXT("' has no type") }, 3));
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_IrStmt _batt_it_1 = body.stmts;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t i = (int64_t)_batt_i_1;
            batt_m_batt_lang__checker_IrStmt st = _batt_it_1->ptr[_batt_i_1];
            if (self->has_err) {
                return;
            }
            batt_m_codegen_Emitter_check_ir_stmt(arena, self, i, st);
        }
    }
    batt_m_codegen_Emitter_need_block(arena, self, pos, body.root, (int64_t)body.stmts->len);
}

static void batt_m_codegen_Emitter_need_value(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_ExprId id) {
    batt_m_codegen_Emitter_need_index(arena, self, pos, BATT_TEXT("expression"), id.index, batt_m_batt_lang__checker_IrExprs_len(arena, &(&self->body)->exprs));
    if (self->has_err) {
        return;
    }
    if (batt_m_batt_lang__checker_Type_is_void(arena, &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &(&self->body)->exprs, id, __FILE__, __LINE__)->typ)) {
        batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("expression "), batt_i64_to_text(arena, id.index), BATT_TEXT(" has no value") }, 3));
    }
}

static void batt_m_codegen_Emitter_need_local(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_LocalId id) {
    if (!batt_m_batt_lang__checker_LocalId_is_none(arena, &id)) {
        batt_m_codegen_Emitter_need_index(arena, self, pos, BATT_TEXT("variable"), id.index, (int64_t)(*(&(&self->body)->locals))->len);
    }
}

static void batt_m_codegen_Emitter_need_block(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_BlockId id, int64_t user) {
    batt_m_codegen_Emitter_need_index(arena, self, pos, BATT_TEXT("block"), id.index, (int64_t)(*(&(&self->body)->blocks))->len);
    if (self->has_err) {
        return;
    }
    {
        batt_slice_m_batt_lang__checker_StmtId _batt_it_0 = _batt_call_fn_batt_m_batt_lang__checker_IrBody_block(arena, &self->body, id, __FILE__, __LINE__);
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_StmtId st = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Emitter_need_index(arena, self, pos, BATT_TEXT("statement"), st.index, (int64_t)(*(&(&self->body)->stmts))->len);
            if (st.index >= user) {
                batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("statement "), batt_i64_to_text(arena, user), BATT_TEXT(" uses "), batt_i64_to_text(arena, st.index), BATT_TEXT(", which comes after it") }, 5));
            }
        }
    }
}

static void batt_m_codegen_Emitter_need_blocks(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_slice_m_batt_lang__checker_BlockId ids, int64_t want, int64_t user) {
    if ((int64_t)ids->len != want) {
        batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ batt_i64_to_text(arena, (int64_t)ids->len), BATT_TEXT(" blocks for the "), batt_i64_to_text(arena, want), BATT_TEXT(" arms") }, 4));
    }
    {
        batt_slice_m_batt_lang__checker_BlockId _batt_it_0 = ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_BlockId id = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Emitter_need_block(arena, self, pos, id, user);
        }
    }
}

static void batt_m_codegen_Emitter_need_else(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_IrElse other, int64_t user) {
    {
        batt_m_batt_lang__checker_IrElse _batt_m_0 = other;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_IrElse_tag_None: {
            break;
        }
        case batt_m_batt_lang__checker_IrElse_tag_Block: {
            batt_m_batt_lang__checker_BlockId id = _batt_m_0.data.Block;
            batt_m_codegen_Emitter_need_block(arena, self, pos, id, user);
            break;
        }
        case batt_m_batt_lang__checker_IrElse_tag_If: {
            batt_m_batt_lang__checker_StmtId id = _batt_m_0.data.If;
            batt_m_codegen_Emitter_need_index(arena, self, pos, BATT_TEXT("statement"), id.index, user);
            if (self->has_err) {
                return;
            }
            {
                const batt_m_batt_lang__checker_IrStmtNode *_batt_m_1 = &_batt_call_fn_batt_m_batt_lang__checker_IrBody_stmt(arena, &self->body, id, __FILE__, __LINE__)->node;
                switch (_batt_m_1->tag) {
                case batt_m_batt_lang__checker_IrStmtNode_tag_If:
                case batt_m_batt_lang__checker_IrStmtNode_tag_IfLet: {
                    break;
                }
                default: {
                    batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("statement "), batt_i64_to_text(arena, id.index), BATT_TEXT(" after 'else' is no 'if'") }, 3));
                    break;
                }
                }
            }
            break;
        }
        }
    }
}

static void batt_m_codegen_Emitter_check_ir_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t user, batt_m_batt_lang__checker_IrStmt st) {
    batt_m_util__diag_Pos pos = st.pos;
    {
        batt_m_batt_lang__checker_IrStmtNode _batt_m_0 = st.node;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_IrStmtNode_tag_Break:
        case batt_m_batt_lang__checker_IrStmtNode_tag_Continue:
        case batt_m_batt_lang__checker_IrStmtNode_tag_Assign: {
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Let: {
            batt_m_batt_lang__checker_IrLet s = _batt_m_0.data.Let;
            batt_m_codegen_Emitter_need_local(arena, self, pos, s.local);
            batt_m_codegen_Emitter_need_value(arena, self, pos, s.value);
            if (!batt_m_batt_lang__checker_Types_has(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &s.typ))) {
                batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("statement "), batt_i64_to_text(arena, user), BATT_TEXT(" has no type") }, 3));
            }
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Call: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.Call;
            batt_m_codegen_Emitter_need_index(arena, self, pos, BATT_TEXT("expression"), x.index, batt_m_batt_lang__checker_IrExprs_len(arena, &(&self->body)->exprs));
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Assert: {
            batt_m_batt_lang__checker_IrAssert s = _batt_m_0.data.Assert;
            batt_m_codegen_Emitter_need_value(arena, self, pos, s.cond);
            {
                batt_m_batt_lang__checker_IrBound _batt_m_1 = s.message;
                if (_batt_m_1.tag == batt_m_batt_lang__checker_IrBound_tag_At) {
                    batt_m_batt_lang__checker_ExprId m = _batt_m_1.data.At;
                    batt_m_codegen_Emitter_need_value(arena, self, pos, m);
                }
            }
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Return: {
            batt_m_batt_lang__checker_IrReturn x = _batt_m_0.data.Return;
            {
                batt_m_batt_lang__checker_IrReturn _batt_m_2 = x;
                if (_batt_m_2.tag == batt_m_batt_lang__checker_IrReturn_tag_Value) {
                    batt_m_batt_lang__checker_ExprId id = _batt_m_2.data.Value;
                    batt_m_codegen_Emitter_need_value(arena, self, pos, id);
                }
            }
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_If: {
            batt_m_batt_lang__checker_IrIf s = _batt_m_0.data.If;
            batt_m_codegen_Emitter_need_value(arena, self, pos, s.cond);
            batt_m_codegen_Emitter_need_block(arena, self, pos, s.then, user);
            batt_m_codegen_Emitter_need_else(arena, self, pos, s.other, user);
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_While: {
            batt_m_batt_lang__checker_IrWhile s = _batt_m_0.data.While;
            batt_m_codegen_Emitter_need_value(arena, self, pos, s.cond);
            batt_m_codegen_Emitter_need_block(arena, self, pos, s.body, user);
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Range: {
            batt_m_batt_lang__checker_IrRange s = _batt_m_0.data.Range;
            batt_m_codegen_Emitter_need_local(arena, self, pos, s.local);
            batt_m_codegen_Emitter_need_value(arena, self, pos, s.low);
            batt_m_codegen_Emitter_need_value(arena, self, pos, s.high);
            batt_m_codegen_Emitter_need_block(arena, self, pos, s.body, user);
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Each: {
            batt_m_batt_lang__checker_IrEach s = _batt_m_0.data.Each;
            batt_m_codegen_Emitter_need_local(arena, self, pos, s.index);
            batt_m_codegen_Emitter_need_local(arena, self, pos, s.item);
            batt_m_codegen_Emitter_need_value(arena, self, pos, s.x);
            batt_m_codegen_Emitter_need_block(arena, self, pos, s.body, user);
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_IfLet: {
            batt_m_batt_lang__checker_IrIfLet s = _batt_m_0.data.IfLet;
            batt_m_codegen_Emitter_need_block(arena, self, pos, s.then, user);
            batt_m_codegen_Emitter_need_else(arena, self, pos, s.other, user);
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_LetElse: {
            batt_m_batt_lang__checker_IrLetElse s = _batt_m_0.data.LetElse;
            int64_t want = INT64_C(1);
            if (s.stmt->propagate || s.stmt->has_arms) {
                want = (int64_t)(*(&s.stmt->else_arms))->len;
            }
            batt_m_codegen_Emitter_need_blocks(arena, self, pos, s.blocks, want, user);
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Match: {
            batt_m_batt_lang__checker_IrMatch s = _batt_m_0.data.Match;
            batt_m_codegen_Emitter_need_blocks(arena, self, pos, s.arms, (int64_t)(*(&s.stmt->arms))->len, user);
            break;
        }
        }
    }
}

static void batt_m_codegen_Emitter_need_index(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_text what, int64_t i, int64_t n) {
    if ((i < INT64_C(0)) || (i >= n)) {
        batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("no "), what, BATT_TEXT(" "), batt_i64_to_text(arena, i), BATT_TEXT(" (there are "), batt_i64_to_text(arena, n), BATT_TEXT(")") }, 7));
    }
}

static void batt_m_codegen_Emitter_need_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_ExprId x) {
    batt_m_util__diag_Pos pos = _batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, id, __FILE__, __LINE__)->pos;
    batt_m_codegen_Emitter_need_index(arena, self, pos, BATT_TEXT("expression"), x.index, batt_m_batt_lang__checker_IrExprs_len(arena, &exprs));
    if (x.index >= id.index) {
        batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("expression "), batt_i64_to_text(arena, id.index), BATT_TEXT(" uses "), batt_i64_to_text(arena, x.index), BATT_TEXT(", which comes after it") }, 5));
    }
    if (self->has_err) {
        return;
    }
    if (batt_m_batt_lang__checker_Type_is_void(arena, &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, x, __FILE__, __LINE__)->typ)) {
        batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("expression "), batt_i64_to_text(arena, x.index), BATT_TEXT(" has no value") }, 3));
    }
}

static void batt_m_codegen_Emitter_need_args(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_slice_m_batt_lang__checker_ExprId args, batt_slice_m_batt_lang__checker_Type params, batt_text callee) {
    if ((int64_t)args->len != (int64_t)params->len) {
        batt_m_codegen_Emitter_fail_ir(arena, self, _batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, id, __FILE__, __LINE__)->pos, batt_text_join(arena, (const batt_text[]){ batt_i64_to_text(arena, (int64_t)args->len), BATT_TEXT(" arguments for the "), batt_i64_to_text(arena, (int64_t)params->len), BATT_TEXT(" parameters of "), callee }, 5));
    }
    {
        batt_slice_m_batt_lang__checker_ExprId _batt_it_0 = args;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ExprId a = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, a);
        }
    }
}

static batt_m_batt_lang__checker_NamedType batt_m_codegen_Emitter_base_type(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExpr e) {
    return *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &e.typ), __FILE__, __LINE__), __FILE__, __LINE__);
}

static void batt_m_codegen_Emitter_check_ir_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id) {
    batt_m_batt_lang__checker_IrExpr e = *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, id, __FILE__, __LINE__);
    {
        batt_m_batt_lang__checker_IrNode _batt_m_0 = e.node;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_IrNode_tag_SelfValue:
        case batt_m_batt_lang__checker_IrNode_tag_Receiver:
        case batt_m_batt_lang__checker_IrNode_tag_Result:
        case batt_m_batt_lang__checker_IrNode_tag_Int:
        case batt_m_batt_lang__checker_IrNode_tag_Bool:
        case batt_m_batt_lang__checker_IrNode_tag_Text: {
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Tree: {
            if (self->in_condition) {
                batt_m_codegen_Emitter_fail_ir(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("expression "), batt_i64_to_text(arena, id.index), BATT_TEXT(" of a condition is only in the syntax tree") }, 3));
            }
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Param: {
            batt_m_batt_lang__checker_ParamId i = _batt_m_0.data.Param;
            batt_m_codegen_Emitter_need_index(arena, self, e.pos, BATT_TEXT("parameter"), i.index, batt_m_codegen_Emitter_param_count(arena, self));
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Local: {
            batt_m_batt_lang__checker_LocalId i = _batt_m_0.data.Local;
            int64_t n = (int64_t)(*(&(&self->body)->locals))->len;
            if (self->in_condition) {
                n = INT64_C(0);
            }
            batt_m_codegen_Emitter_need_index(arena, self, e.pos, BATT_TEXT("variable"), i.index, n);
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_FuncValue: {
            batt_m_batt_lang__checker_FuncId fid = _batt_m_0.data.FuncValue;
            batt_m_codegen_Emitter_need_index(arena, self, e.pos, BATT_TEXT("function"), fid.index, batt_m_batt_lang__checker_Funcs_len(arena, &(&self->prog)->funcs));
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Embed: {
            int64_t i = _batt_m_0.data.Embed;
            batt_m_codegen_Emitter_need_index(arena, self, e.pos, BATT_TEXT("embedded file"), i, (int64_t)(*(&(&self->prog)->embeds))->len);
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_EnumValue: {
            int64_t i = _batt_m_0.data.EnumValue;
            batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &e.typ), __FILE__, __LINE__);
            batt_m_codegen_Emitter_need_index(arena, self, e.pos, BATT_TEXT("enum value"), i, batt_add_i64((int64_t)nt.enum_values->len, (int64_t)nt.variants->len));
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Variant: {
            batt_m_batt_lang__checker_IrVariant v = _batt_m_0.data.Variant;
            batt_m_codegen_Emitter_need_index(arena, self, e.pos, BATT_TEXT("variant"), v.variant, (int64_t)(*(&_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &e.typ), __FILE__, __LINE__)->variants))->len);
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, v.payload);
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Struct: {
            batt_slice_m_batt_lang__checker_IrFieldInit inits = _batt_m_0.data.Struct;
            int64_t n = (int64_t)batt_m_codegen_Emitter_base_type(arena, self, e).fields->len;
            if ((int64_t)inits->len != n) {
                batt_m_codegen_Emitter_fail_ir(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ batt_i64_to_text(arena, (int64_t)inits->len), BATT_TEXT(" values for the "), batt_i64_to_text(arena, n), BATT_TEXT(" fields") }, 4));
            }
            {
                batt_slice_m_batt_lang__checker_IrFieldInit _batt_it_1 = inits;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_batt_lang__checker_IrFieldInit f = _batt_it_1->ptr[_batt_i_1];
                    batt_m_codegen_Emitter_need_index(arena, self, e.pos, BATT_TEXT("field"), f.field, n);
                    batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, f.value);
                }
            }
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Paren: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.Paren;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, x);
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Not: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.Not;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, x);
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Neg: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.Neg;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, x);
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Deref: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.Deref;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, x);
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_AddrOf: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.AddrOf;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, x);
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Binary: {
            batt_m_batt_lang__checker_IrBinary b = _batt_m_0.data.Binary;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, b.left);
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, b.right);
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_OrElse: {
            batt_m_batt_lang__checker_IrOrElse o = _batt_m_0.data.OrElse;
            {
                batt_slice_m_batt_lang__checker_ExprId _batt_it_2 = o.lefts;
                for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                    batt_m_batt_lang__checker_ExprId l = _batt_it_2->ptr[_batt_i_2];
                    batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, l);
                }
            }
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, o.fallback);
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Index: {
            batt_m_batt_lang__checker_IrIndex i = _batt_m_0.data.Index;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, i.x);
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, i.index);
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_TextSub: {
            batt_m_batt_lang__checker_IrTextSub t = _batt_m_0.data.TextSub;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, t.x);
            {
                batt_m_batt_lang__checker_IrBound _batt_m_3 = t.low;
                if (_batt_m_3.tag == batt_m_batt_lang__checker_IrBound_tag_At) {
                    batt_m_batt_lang__checker_ExprId low = _batt_m_3.data.At;
                    batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, low);
                }
            }
            {
                batt_m_batt_lang__checker_IrBound _batt_m_4 = t.high;
                if (_batt_m_4.tag == batt_m_batt_lang__checker_IrBound_tag_At) {
                    batt_m_batt_lang__checker_ExprId high = _batt_m_4.data.At;
                    batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, high);
                }
            }
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Field: {
            batt_m_batt_lang__checker_IrField f = _batt_m_0.data.Field;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, f.x);
            if (self->has_err) {
                return;
            }
            batt_m_codegen_Emitter_need_index(arena, self, e.pos, BATT_TEXT("field"), f.field, (int64_t)batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, f.x, __FILE__, __LINE__)).fields->len);
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_DirectCall: {
            batt_m_batt_lang__checker_IrCall c = _batt_m_0.data.DirectCall;
            batt_m_codegen_Emitter_need_index(arena, self, e.pos, BATT_TEXT("function"), c.func_id.index, batt_m_batt_lang__checker_Funcs_len(arena, &(&self->prog)->funcs));
            if (self->has_err) {
                return;
            }
            batt_m_codegen_Emitter_need_args(arena, self, exprs, id, c.args, (&_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, c.func_id, __FILE__, __LINE__)->sig)->pure_params, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("function "), batt_i64_to_text(arena, c.func_id.index) }, 2));
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_ValueCall: {
            batt_m_batt_lang__checker_IrValueCall c = _batt_m_0.data.ValueCall;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, c.callee);
            if (self->has_err) {
                return;
            }
            batt_m_batt_lang__checker_NamedType shape = batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, c.callee, __FILE__, __LINE__));
            if (shape.kind != batt_m_batt_lang__checker_TypeKind_FnShape) {
                batt_m_codegen_Emitter_fail_ir(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("expression "), batt_i64_to_text(arena, c.callee.index), BATT_TEXT(" is no function") }, 3));
                return;
            }
            batt_m_codegen_Emitter_need_args(arena, self, exprs, id, c.args, shape.fn_sig.pure_params, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'"), shape.name, BATT_TEXT("'") }, 3));
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Method: {
            batt_m_batt_lang__checker_IrMethod m = _batt_m_0.data.Method;
            batt_m_codegen_Emitter_need_index(arena, self, e.pos, BATT_TEXT("function"), m.func_id.index, batt_m_batt_lang__checker_Funcs_len(arena, &(&self->prog)->funcs));
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, m.recv);
            if (self->has_err) {
                return;
            }
            batt_m_codegen_Emitter_need_args(arena, self, exprs, id, m.args, (&_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, m.func_id, __FILE__, __LINE__)->sig)->pure_params, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("function "), batt_i64_to_text(arena, m.func_id.index) }, 2));
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Builtin: {
            batt_m_batt_lang__checker_IrBuiltin c = _batt_m_0.data.Builtin;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, c.recv);
            if (self->has_err) {
                return;
            }
            batt_slice_m_batt_lang__checker_OpInfo ops = batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, c.recv, __FILE__, __LINE__)).ops;
            batt_m_codegen_Emitter_need_index(arena, self, e.pos, BATT_TEXT("operation"), c.op, (int64_t)ops->len);
            if (self->has_err) {
                return;
            }
            batt_m_codegen_Emitter_need_args(arena, self, exprs, id, c.args, (&_batt_slice_ptr_m_batt_lang__checker_OpInfo(ops, c.op, __FILE__, __LINE__)->sig)->pure_params, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'"), _batt_slice_ptr_m_batt_lang__checker_OpInfo(ops, c.op, __FILE__, __LINE__)->name, BATT_TEXT("'") }, 3));
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_SliceOp: {
            batt_m_batt_lang__checker_IrSliceCall s = _batt_m_0.data.SliceOp;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, s.x);
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Inspect: {
            batt_m_batt_lang__checker_IrInspect i = _batt_m_0.data.Inspect;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, i.x);
            break;
        }
        }
    }
}

static batt_opt_m_batt_lang__checker_ExprId batt_m_codegen_fn_ir_inner(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id) {
    {
        const batt_m_batt_lang__checker_IrNode *_batt_m_0 = &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, id, __FILE__, __LINE__)->node;
        switch (_batt_m_0->tag) {
        case batt_m_batt_lang__checker_IrNode_tag_Binary: {
            batt_m_batt_lang__checker_IrBinary b = _batt_m_0->data.Binary;
            return (batt_opt_m_batt_lang__checker_ExprId){ .ok = true, .value = b.left };
        }
        case batt_m_batt_lang__checker_IrNode_tag_Index: {
            batt_m_batt_lang__checker_IrIndex i = _batt_m_0->data.Index;
            return (batt_opt_m_batt_lang__checker_ExprId){ .ok = true, .value = i.x };
        }
        case batt_m_batt_lang__checker_IrNode_tag_TextSub: {
            batt_m_batt_lang__checker_IrTextSub t = _batt_m_0->data.TextSub;
            return (batt_opt_m_batt_lang__checker_ExprId){ .ok = true, .value = t.x };
        }
        case batt_m_batt_lang__checker_IrNode_tag_Field: {
            batt_m_batt_lang__checker_IrField f = _batt_m_0->data.Field;
            return (batt_opt_m_batt_lang__checker_ExprId){ .ok = true, .value = f.x };
        }
        case batt_m_batt_lang__checker_IrNode_tag_ValueCall: {
            batt_m_batt_lang__checker_IrValueCall c = _batt_m_0->data.ValueCall;
            return (batt_opt_m_batt_lang__checker_ExprId){ .ok = true, .value = c.callee };
        }
        case batt_m_batt_lang__checker_IrNode_tag_Method: {
            batt_m_batt_lang__checker_IrMethod m = _batt_m_0->data.Method;
            return (batt_opt_m_batt_lang__checker_ExprId){ .ok = true, .value = m.recv };
        }
        case batt_m_batt_lang__checker_IrNode_tag_Builtin: {
            batt_m_batt_lang__checker_IrBuiltin c = _batt_m_0->data.Builtin;
            return (batt_opt_m_batt_lang__checker_ExprId){ .ok = true, .value = c.recv };
        }
        case batt_m_batt_lang__checker_IrNode_tag_SliceOp: {
            batt_m_batt_lang__checker_IrSliceCall s = _batt_m_0->data.SliceOp;
            return (batt_opt_m_batt_lang__checker_ExprId){ .ok = true, .value = s.x };
        }
        case batt_m_batt_lang__checker_IrNode_tag_Inspect: {
            batt_m_batt_lang__checker_IrInspect i = _batt_m_0->data.Inspect;
            return (batt_opt_m_batt_lang__checker_ExprId){ .ok = true, .value = i.x };
        }
        default: {
            return (batt_opt_m_batt_lang__checker_ExprId){ .ok = false };
        }
        }
    }
}

static bool batt_m_codegen_fn_is_ir_place(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id) {
    batt_m_batt_lang__checker_ExprId cur = id;
    while (true) {
        {
            const batt_m_batt_lang__checker_IrNode *_batt_m_0 = &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, cur, __FILE__, __LINE__)->node;
            if (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Deref || _batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Index) {
                return true;
            }
            if (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Field) {
                batt_m_batt_lang__checker_IrField f = _batt_m_0->data.Field;
                if (f.arrow) {
                    return true;
                }
                cur = f.x;
            }
            if (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Paren) {
                batt_m_batt_lang__checker_ExprId x = _batt_m_0->data.Paren;
                cur = x;
            }
            if (_batt_m_0->tag != batt_m_batt_lang__checker_IrNode_tag_Deref && _batt_m_0->tag != batt_m_batt_lang__checker_IrNode_tag_Index && _batt_m_0->tag != batt_m_batt_lang__checker_IrNode_tag_Field && _batt_m_0->tag != batt_m_batt_lang__checker_IrNode_tag_Paren) {
                break;
            }
        }
    }
    return false;
}

static bool batt_m_codegen_fn_is_ir_lvalue(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id) {
    batt_m_batt_lang__checker_ExprId cur = id;
    while (true) {
        {
            const batt_m_batt_lang__checker_IrNode *_batt_m_0 = &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, cur, __FILE__, __LINE__)->node;
            if (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Param || _batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Local || _batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_SelfValue || _batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Receiver || _batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Deref) {
                return true;
            }
            if (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Field) {
                batt_m_batt_lang__checker_IrField f = _batt_m_0->data.Field;
                if (f.arrow) {
                    return true;
                }
                cur = f.x;
            }
            if (_batt_m_0->tag != batt_m_batt_lang__checker_IrNode_tag_Param && _batt_m_0->tag != batt_m_batt_lang__checker_IrNode_tag_Local && _batt_m_0->tag != batt_m_batt_lang__checker_IrNode_tag_SelfValue && _batt_m_0->tag != batt_m_batt_lang__checker_IrNode_tag_Receiver && _batt_m_0->tag != batt_m_batt_lang__checker_IrNode_tag_Deref && _batt_m_0->tag != batt_m_batt_lang__checker_IrNode_tag_Field) {
                break;
            }
        }
    }
    return false;
}

static bool batt_m_codegen_fn_ir_takes_place(batt_arena *, batt_m_batt_lang__checker_IrNode node) {
    {
        batt_m_batt_lang__checker_IrNode _batt_m_0 = node;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_IrNode_tag_Field: {
            batt_m_batt_lang__checker_IrField f = _batt_m_0.data.Field;
            return !f.arrow;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Method: {
            batt_m_batt_lang__checker_IrMethod m = _batt_m_0.data.Method;
            return !m.arrow;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Builtin: {
            batt_m_batt_lang__checker_IrBuiltin c = _batt_m_0.data.Builtin;
            return !c.arrow;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Inspect: {
            batt_m_batt_lang__checker_IrInspect i = _batt_m_0.data.Inspect;
            return !i.arrow;
        }
        case batt_m_batt_lang__checker_IrNode_tag_SliceOp: {
            return true;
        }
        default: {
            return false;
        }
        }
    }
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_ir(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id) {
    if (self->has_chain_code) {
        self->has_chain_code = false;
        return self->chain_code;
    }
    _batt_call_fn_batt_m_codegen_Emitter_emit_ir_chain(arena, self, exprs, id, __FILE__, __LINE__);
    return _batt_call_fn_batt_m_codegen_Emitter_emit_ir_node(arena, self, exprs, id, __FILE__, __LINE__);
}

static batt_m_codegen_EmittedPlace batt_m_codegen_Emitter_emit_ir_place(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id) {
    if (self->has_chain_code) {
        self->has_chain_code = false;
        return self->chain_place;
    }
    _batt_call_fn_batt_m_codegen_Emitter_emit_ir_chain(arena, self, exprs, id, __FILE__, __LINE__);
    return _batt_call_fn_batt_m_codegen_Emitter_emit_ir_place_node(arena, self, exprs, id, __FILE__, __LINE__);
}

static void batt_m_codegen_Emitter_emit_ir_chain(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id) {
    batt_m_util__chunk_chain__T_batt_lang__checker_ExprId_ChunkChain *parts = _batt_new_m_util__chunk_chain__T_batt_lang__checker_ExprId_ChunkChain(arena, batt_m_util__chunk_chain__T_batt_lang__checker_ExprId_make(arena));
    batt_m_batt_lang__checker_ExprId cur = id;
    while (true) {
        batt_opt_m_batt_lang__checker_ExprId _batt_m_0 = _batt_call_fn_batt_m_codegen_fn_ir_inner(arena, exprs, cur, __FILE__, __LINE__);
        if (!_batt_m_0.ok) {
            break;
        }
        batt_m_batt_lang__checker_ExprId x = _batt_m_0.value;
        batt_m_util__chunk_chain__T_batt_lang__checker_ExprId_ChunkChain_push(arena, parts, cur);
        cur = x;
    }
    while (batt_m_util__chunk_chain__T_batt_lang__checker_ExprId_ChunkChain_len(arena, parts) > INT64_C(0)) {
        batt_m_batt_lang__checker_ExprId user = _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_ExprId_ChunkChain_pop(arena, parts, __FILE__, __LINE__);
        if (batt_m_codegen_fn_ir_takes_place(arena, _batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, user, __FILE__, __LINE__)->node) && _batt_call_fn_batt_m_codegen_fn_is_ir_place(arena, exprs, cur, __FILE__, __LINE__)) {
            batt_m_codegen_EmittedPlace pl = _batt_call_fn_batt_m_codegen_Emitter_emit_ir_place_node(arena, self, exprs, cur, __FILE__, __LINE__);
            self->chain_place = pl;
        } else {
            batt_m_codegen_EmittedExpr r = _batt_call_fn_batt_m_codegen_Emitter_emit_ir_node(arena, self, exprs, cur, __FILE__, __LINE__);
            self->chain_code = r;
        }
        self->has_chain_code = true;
        cur = user;
    }
}

static batt_m_codegen_EmittedPlace batt_m_codegen_Emitter_emit_ir_place_node(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id) {
    batt_m_batt_lang__checker_IrExpr e = *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, id, __FILE__, __LINE__);
    {
        batt_m_batt_lang__checker_IrNode _batt_m_0 = e.node;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_IrNode_tag_Paren: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.Paren;
            return _batt_call_fn_batt_m_codegen_Emitter_emit_ir_place(arena, self, exprs, x, __FILE__, __LINE__);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Deref: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.Deref;
            batt_m_codegen_EmittedExpr p = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, x, __FILE__, __LINE__);
            return (batt_m_codegen_EmittedPlace){
                .ptr_code = p.code,
                .typ = e.typ,
                .is_mut = batt_m_batt_lang__checker_Type_is_mut(arena, &p.typ),
            };
        }
        case batt_m_batt_lang__checker_IrNode_tag_Index: {
            batt_m_batt_lang__checker_IrIndex i = _batt_m_0.data.Index;
            batt_m_codegen_EmittedExpr x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, i.x, __FILE__, __LINE__);
            return batt_m_codegen_Emitter_index_place(arena, self, x, _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, i.index, __FILE__, __LINE__).code);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Field: {
            batt_m_batt_lang__checker_IrField f = _batt_m_0.data.Field;
            batt_text name = _batt_slice_ptr_m_batt_lang__checker_FieldInfo(batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, f.x, __FILE__, __LINE__)).fields, f.field, __FILE__, __LINE__)->name;
            if (f.arrow) {
                batt_m_codegen_EmittedExpr x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, f.x, __FILE__, __LINE__);
                return (batt_m_codegen_EmittedPlace){
                    .ptr_code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("&"), batt_m_codegen_fn_field_code(arena, x.code, true, name) }, 2),
                    .typ = e.typ,
                    .is_mut = batt_m_batt_lang__checker_Type_is_mut(arena, &x.typ),
                };
            }
            batt_m_codegen_EmittedPlace x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir_place(arena, self, exprs, f.x, __FILE__, __LINE__);
            return (batt_m_codegen_EmittedPlace){
                .ptr_code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("&"), batt_m_codegen_fn_field_code(arena, x.ptr_code, true, name) }, 2),
                .typ = e.typ,
                .is_mut = x.is_mut,
            };
        }
        default: {
            batt_m_codegen_EmittedExpr x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, id, __FILE__, __LINE__);
            return (batt_m_codegen_EmittedPlace){
                .ptr_code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("&"), x.code }, 2),
                .typ = e.typ,
                .is_mut = false,
            };
        }
        }
    }
}

static batt_m_codegen_IrRecv batt_m_codegen_Emitter_emit_ir_recv(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, bool arrow) {
    if (arrow || !_batt_call_fn_batt_m_codegen_fn_is_ir_place(arena, exprs, id, __FILE__, __LINE__)) {
        return (batt_m_codegen_IrRecv){
            .x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, id, __FILE__, __LINE__),
            .ptr = BATT_TEXT(""),
        };
    }
    batt_text ptr = _batt_call_fn_batt_m_codegen_Emitter_emit_ir_place(arena, self, exprs, id, __FILE__, __LINE__).ptr_code;
    return (batt_m_codegen_IrRecv){
        .x = batt_m_codegen_fn_eexpr(arena, batt_m_codegen_fn_deref_ptr_code(arena, ptr), _batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, id, __FILE__, __LINE__)->typ),
        .ptr = ptr,
    };
}

static batt_text batt_m_codegen_Emitter_emit_ir_as(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_Type t) {
    batt_m_codegen_EmittedExpr x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, id, __FILE__, __LINE__);
    return batt_m_codegen_Emitter_adapt_slice_ro(arena, self, x.code, x.typ, t);
}

static batt_text batt_m_codegen_Emitter_emit_ir_args(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_slice_m_batt_lang__checker_ExprId args, batt_slice_m_batt_lang__checker_Type params) {
    batt_m_util__strbuf_StrBuf *b = batt_m_util__strbuf_make(arena);
    {
        batt_slice_m_batt_lang__checker_ExprId _batt_it_0 = args;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_ExprId a = _batt_it_0->ptr[_batt_i_0];
            batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(", "), _batt_call_fn_batt_m_codegen_Emitter_emit_ir_as(arena, self, exprs, a, _batt_slice_get_m_batt_lang__checker_Type(params, i, __FILE__, __LINE__), __FILE__, __LINE__) }, 2));
        }
    }
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_ir_node(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id) {
    batt_m_batt_lang__checker_IrExpr e = *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, id, __FILE__, __LINE__);
    return (batt_m_codegen_EmittedExpr){
        .code = batt_m_codegen_Emitter_ir_code(arena, self, exprs, e),
        .typ = e.typ,
        .is_opt = e.is_opt,
    };
}

static batt_text batt_m_codegen_Emitter_ir_code(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrExpr e) {
    {
        batt_m_batt_lang__checker_IrNode _batt_m_0 = e.node;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_IrNode_tag_SelfValue:
        case batt_m_batt_lang__checker_IrNode_tag_Receiver: {
            return BATT_TEXT("self");
        }
        case batt_m_batt_lang__checker_IrNode_tag_Result: {
            return BATT_TEXT("_batt_result");
        }
        case batt_m_batt_lang__checker_IrNode_tag_Tree: {
            batt_m_batt_lang__checker_IrTree t = _batt_m_0.data.Tree;
            return batt_m_codegen_Emitter_emit_expr_expected(arena, self, t.expr, t.expected).code;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Param: {
            batt_m_batt_lang__checker_ParamId i = _batt_m_0.data.Param;
            if (self->in_condition) {
                return _batt_call_fn_batt_m_codegen_Emitter_contract_param(arena, self, i, __FILE__, __LINE__);
            }
            return batt_m_codegen_fn_c_name(arena, _batt_mut_slice_ptr_m_codegen_ScopeVar(self->vars, i.index, __FILE__, __LINE__)->name);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Local: {
            batt_m_batt_lang__checker_LocalId i = _batt_m_0.data.Local;
            return batt_m_codegen_fn_c_name(arena, _batt_call_fn_batt_m_batt_lang__checker_IrBody_local(arena, &self->body, i, __FILE__, __LINE__)->name);
        }
        case batt_m_batt_lang__checker_IrNode_tag_FuncValue: {
            batt_m_batt_lang__checker_FuncId fid = _batt_m_0.data.FuncValue;
            return _batt_call_fn_batt_m_codegen_Emitter_emit_fnval_ref(arena, self, fid, __FILE__, __LINE__);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Int: {
            batt_text v = _batt_m_0.data.Int;
            if (batt_m_codegen_Emitter_base_type(arena, self, e).kind == batt_m_batt_lang__checker_TypeKind_U8) {
                return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(uint8_t)"), v }, 2);
            }
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("INT64_C("), v, BATT_TEXT(")") }, 3);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Bool: {
            bool v = _batt_m_0.data.Bool;
            if (v) {
                return BATT_TEXT("true");
            }
            return BATT_TEXT("false");
        }
        case batt_m_batt_lang__checker_IrNode_tag_Text: {
            batt_text v = _batt_m_0.data.Text;
            return batt_m_codegen_Emitter_text_lit(arena, self, v);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Embed: {
            int64_t i = _batt_m_0.data.Embed;
            return batt_m_codegen_Emitter_embed_code(arena, self, i, batt_m_batt_lang__checker_Type_is_slice(arena, &e.typ));
        }
        case batt_m_batt_lang__checker_IrNode_tag_EnumValue: {
            int64_t i = _batt_m_0.data.EnumValue;
            batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &e.typ), __FILE__, __LINE__);
            if (nt.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                return _batt_call_fn_batt_m_codegen_Emitter_emit_enum_sel(arena, self, nt.id, _batt_slice_ptr_m_batt_lang__checker_EnumValueInfo(nt.enum_values, i, __FILE__, __LINE__)->name, __FILE__, __LINE__).code;
            }
            return _batt_call_fn_batt_m_codegen_Emitter_emit_enum_sel(arena, self, nt.id, _batt_slice_ptr_m_batt_lang__checker_VariantInfo(nt.variants, i, __FILE__, __LINE__)->name, __FILE__, __LINE__).code;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Variant: {
            batt_m_batt_lang__checker_IrVariant v = _batt_m_0.data.Variant;
            batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &e.typ), __FILE__, __LINE__);
            batt_m_batt_lang__checker_VariantInfo info = _batt_slice_get_m_batt_lang__checker_VariantInfo(nt.variants, v.variant, __FILE__, __LINE__);
            batt_text payload = _batt_call_fn_batt_m_codegen_Emitter_emit_ir_as(arena, self, exprs, v.payload, info.payload, __FILE__, __LINE__);
            return batt_m_codegen_Emitter_variant_lit(arena, self, nt.cname, info.name, batt_m_codegen_Emitter_checked_code(arena, self, payload, info.payload));
        }
        case batt_m_batt_lang__checker_IrNode_tag_Struct: {
            batt_slice_m_batt_lang__checker_IrFieldInit inits = _batt_m_0.data.Struct;
            return batt_m_codegen_Emitter_ir_struct(arena, self, exprs, batt_m_codegen_Emitter_base_type(arena, self, e), inits);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Paren: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.Paren;
            return batt_m_codegen_fn_paren_code(arena, _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, x, __FILE__, __LINE__).code);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Not: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.Not;
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("!"), _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, x, __FILE__, __LINE__).code }, 2);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Neg: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.Neg;
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_neg_i64("), _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, x, __FILE__, __LINE__).code, BATT_TEXT(")") }, 3);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Deref: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.Deref;
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*"), _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, x, __FILE__, __LINE__).code }, 2);
        }
        case batt_m_batt_lang__checker_IrNode_tag_AddrOf: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.AddrOf;
            return _batt_call_fn_batt_m_codegen_Emitter_emit_ir_place(arena, self, exprs, x, __FILE__, __LINE__).ptr_code;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Binary: {
            batt_m_batt_lang__checker_IrBinary b = _batt_m_0.data.Binary;
            return batt_m_codegen_Emitter_ir_binary(arena, self, exprs, b);
        }
        case batt_m_batt_lang__checker_IrNode_tag_OrElse: {
            batt_m_batt_lang__checker_IrOrElse o = _batt_m_0.data.OrElse;
            return batt_m_codegen_Emitter_ir_or_else(arena, self, exprs, o);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Index: {
            batt_m_batt_lang__checker_IrIndex i = _batt_m_0.data.Index;
            batt_m_codegen_EmittedExpr x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, i.x, __FILE__, __LINE__);
            return batt_m_codegen_Emitter_index_value(arena, self, x, _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, i.index, __FILE__, __LINE__).code).code;
        }
        case batt_m_batt_lang__checker_IrNode_tag_TextSub: {
            batt_m_batt_lang__checker_IrTextSub t = _batt_m_0.data.TextSub;
            batt_text x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, t.x, __FILE__, __LINE__).code;
            batt_text low = BATT_TEXT("INT64_C(0)");
            {
                batt_m_batt_lang__checker_IrBound _batt_m_1 = t.low;
                if (_batt_m_1.tag == batt_m_batt_lang__checker_IrBound_tag_At) {
                    batt_m_batt_lang__checker_ExprId b = _batt_m_1.data.At;
                    low = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, b, __FILE__, __LINE__).code;
                }
            }
            batt_m_batt_lang__checker_IrBound _batt_m_2 = t.high;
            if (_batt_m_2.tag != batt_m_batt_lang__checker_IrBound_tag_At) {
                return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_text_sub("), x, BATT_TEXT(", "), low, BATT_TEXT(", false, INT64_C(0))") }, 5);
            }
            batt_m_batt_lang__checker_ExprId b = _batt_m_2.data.At;
            return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_text_sub("), x, BATT_TEXT(", "), low, BATT_TEXT(", true, "), _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, b, __FILE__, __LINE__).code, BATT_TEXT(")") }, 7);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Field: {
            batt_m_batt_lang__checker_IrField f = _batt_m_0.data.Field;
            batt_text name = _batt_slice_ptr_m_batt_lang__checker_FieldInfo(batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, f.x, __FILE__, __LINE__)).fields, f.field, __FILE__, __LINE__)->name;
            if (!f.arrow && _batt_call_fn_batt_m_codegen_fn_is_ir_place(arena, exprs, f.x, __FILE__, __LINE__)) {
                return batt_m_codegen_fn_field_code(arena, _batt_call_fn_batt_m_codegen_Emitter_emit_ir_place(arena, self, exprs, f.x, __FILE__, __LINE__).ptr_code, true, name);
            }
            return batt_m_codegen_fn_field_code(arena, _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, f.x, __FILE__, __LINE__).code, f.arrow, name);
        }
        case batt_m_batt_lang__checker_IrNode_tag_DirectCall: {
            batt_m_batt_lang__checker_IrCall c = _batt_m_0.data.DirectCall;
            batt_text args = _batt_call_fn_batt_m_codegen_Emitter_emit_ir_args(arena, self, exprs, c.args, (&_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, c.func_id, __FILE__, __LINE__)->sig)->pure_params, __FILE__, __LINE__);
            return _batt_call_fn_batt_m_codegen_Emitter_func_call(arena, self, c.func_id, _batt_call_fn_batt_m_codegen_Emitter_callee_name(arena, self, c.func_id, __FILE__, __LINE__), args, __FILE__, __LINE__).code;
        }
        case batt_m_batt_lang__checker_IrNode_tag_ValueCall: {
            batt_m_batt_lang__checker_IrValueCall c = _batt_m_0.data.ValueCall;
            batt_m_codegen_EmittedExpr callee = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, c.callee, __FILE__, __LINE__);
            batt_m_batt_lang__checker_ResolvedSig sig = batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, c.callee, __FILE__, __LINE__)).fn_sig;
            return batt_m_codegen_fn_value_call_code(arena, callee.code, _batt_call_fn_batt_m_codegen_Emitter_emit_ir_args(arena, self, exprs, c.args, sig.pure_params, __FILE__, __LINE__));
        }
        case batt_m_batt_lang__checker_IrNode_tag_Method: {
            batt_m_batt_lang__checker_IrMethod m = _batt_m_0.data.Method;
            batt_m_codegen_IrRecv recv = _batt_call_fn_batt_m_codegen_Emitter_emit_ir_recv(arena, self, exprs, m.recv, m.arrow, __FILE__, __LINE__);
            batt_text arg = recv.x.code;
            if (!batt_text_is_empty(recv.ptr)) {
                arg = recv.ptr;
            } else if (!m.arrow) {
                arg = batt_m_codegen_Emitter_recv_arg(arena, self, arg, _batt_call_fn_batt_m_codegen_fn_is_ir_lvalue(arena, exprs, m.recv, __FILE__, __LINE__), batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, m.recv, __FILE__, __LINE__)).id);
            }
            batt_text callee = _batt_call_fn_batt_m_codegen_Emitter_callee_name(arena, self, m.func_id, __FILE__, __LINE__);
            batt_text args = _batt_call_fn_batt_m_codegen_Emitter_emit_ir_args(arena, self, exprs, m.args, (&_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, m.func_id, __FILE__, __LINE__)->sig)->pure_params, __FILE__, __LINE__);
            return _batt_call_fn_batt_m_codegen_Emitter_func_call(arena, self, m.func_id, callee, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(", "), arg, args }, 3), __FILE__, __LINE__).code;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Builtin: {
            batt_m_batt_lang__checker_IrBuiltin c = _batt_m_0.data.Builtin;
            batt_text arg = _batt_call_fn_batt_m_codegen_Emitter_emit_ir_recv(arena, self, exprs, c.recv, c.arrow, __FILE__, __LINE__).x.code;
            if (c.arrow) {
                {
                    const batt_m_batt_lang__checker_IrNode *_batt_m_3 = &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, c.recv, __FILE__, __LINE__)->node;
                    switch (_batt_m_3->tag) {
                    case batt_m_batt_lang__checker_IrNode_tag_Param:
                    case batt_m_batt_lang__checker_IrNode_tag_Receiver:
                    case batt_m_batt_lang__checker_IrNode_tag_Field: {
                        arg = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*"), arg }, 2);
                        break;
                    }
                    default: {
                        arg = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*("), arg, BATT_TEXT(")") }, 3);
                        break;
                    }
                    }
                }
            }
            batt_m_batt_lang__checker_NamedType nt = batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, c.recv, __FILE__, __LINE__));
            batt_m_batt_lang__checker_OpInfo op = _batt_slice_get_m_batt_lang__checker_OpInfo(nt.ops, c.op, __FILE__, __LINE__);
            return batt_m_codegen_fn_builtin_code(arena, nt, op, arg, _batt_call_fn_batt_m_codegen_Emitter_emit_ir_args(arena, self, exprs, c.args, op.sig.pure_params, __FILE__, __LINE__));
        }
        case batt_m_batt_lang__checker_IrNode_tag_SliceOp: {
            batt_m_batt_lang__checker_IrSliceCall s = _batt_m_0.data.SliceOp;
            return batt_m_codegen_Emitter_slice_op_code(arena, self, s.op, _batt_call_fn_batt_m_codegen_Emitter_emit_ir_recv(arena, self, exprs, s.x, false, __FILE__, __LINE__).x);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Inspect: {
            batt_m_batt_lang__checker_IrInspect i = _batt_m_0.data.Inspect;
            batt_text x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir_recv(arena, self, exprs, i.x, i.arrow, __FILE__, __LINE__).x.code;
            return batt_m_codegen_Emitter_inspect_code(arena, self, batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, i.x, __FILE__, __LINE__)).id, x, i.arrow);
        }
        }
    }
}

static batt_text batt_m_codegen_Emitter_ir_struct(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_NamedType nt, batt_slice_m_batt_lang__checker_IrFieldInit inits) {
    batt_mut_slice_text vals = _batt_new_slice_cap_text(arena, (int64_t)inits->len, __FILE__, __LINE__);
    if (!batt_m_codegen_fn_struct_has_refined_field(arena, (&self->prog)->types, nt)) {
        {
            batt_slice_m_batt_lang__checker_IrFieldInit _batt_it_0 = inits;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_batt_lang__checker_IrFieldInit f = _batt_it_0->ptr[_batt_i_0];
                batt_m_batt_lang__checker_FieldInfo info = _batt_slice_get_m_batt_lang__checker_FieldInfo(nt.fields, f.field, __FILE__, __LINE__);
                _batt_mut_slice_push_text(vals, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("."), batt_m_codegen_fn_c_name(arena, info.name), BATT_TEXT(" = "), _batt_call_fn_batt_m_codegen_Emitter_emit_ir_as(arena, self, exprs, f.value, info.typ, __FILE__, __LINE__) }, 4), __FILE__, __LINE__);
            }
        }
        return batt_m_codegen_Emitter_struct_lit(arena, self, nt.cname, _batt_as_ro_slice_text(vals));
    }
    batt_m_util__strbuf_StrBuf *args = batt_m_util__strbuf_make(arena);
    {
        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_1 = nt.fields;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t i = (int64_t)_batt_i_1;
            batt_m_batt_lang__checker_FieldInfo info = _batt_it_1->ptr[_batt_i_1];
            {
                batt_slice_m_batt_lang__checker_IrFieldInit _batt_it_2 = inits;
                for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                    batt_m_batt_lang__checker_IrFieldInit f = _batt_it_2->ptr[_batt_i_2];
                    if (f.field == i) {
                        batt_m_util__strbuf_StrBuf_push_text(arena, args, batt_text_join(arena, (const batt_text[]){ _batt_call_fn_batt_m_codegen_Emitter_emit_ir_as(arena, self, exprs, f.value, info.typ, __FILE__, __LINE__), BATT_TEXT(", ") }, 2));
                    }
                }
            }
        }
    }
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_ctor_"), nt.slice_key, BATT_TEXT("(arena, "), batt_m_util__strbuf_StrBuf_to_text(arena, args), BATT_TEXT("__FILE__, __LINE__)") }, 5);
}

static batt_text batt_m_codegen_Emitter_ir_binary(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrBinary b) {
    batt_m_codegen_EmittedExpr left = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, b.left, __FILE__, __LINE__);
    if ((b.op != batt_m_batt_lang__token_Kind_And) && (b.op != batt_m_batt_lang__token_Kind_Or)) {
        return batt_m_codegen_Emitter_binary_code(arena, self, b.op, left, _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, b.right, __FILE__, __LINE__).code);
    }
    batt_m_util__strbuf_StrBuf *saved_pre = self->pre_stmts;
    batt_text saved_ind = self->cur_indent;
    self->pre_stmts = batt_m_util__strbuf_make(arena);
    self->cur_indent = batt_text_join(arena, (const batt_text[]){ saved_ind, BATT_TEXT("    ") }, 2);
    batt_text right = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, b.right, __FILE__, __LINE__).code;
    batt_text rhs_pre = batt_m_util__strbuf_StrBuf_to_text(arena, self->pre_stmts);
    self->pre_stmts = saved_pre;
    self->cur_indent = saved_ind;
    return batt_m_codegen_Emitter_short_circuit(arena, self, b.op, left.code, right, rhs_pre);
}

static batt_text batt_m_codegen_Emitter_ir_or_else(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrOrElse o) {
    batt_mut_slice_m_codegen_OrLeft lefts = _batt_new_slice_cap_m_codegen_OrLeft(arena, (int64_t)o.lefts->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_ExprId _batt_it_0 = o.lefts;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ExprId l = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_EmittedExpr r = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, l, __FILE__, __LINE__);
            _batt_mut_slice_push_m_codegen_OrLeft(lefts, (batt_m_codegen_OrLeft){ .r = r, .pre = self->pre_stmts, .ind = self->cur_indent }, __FILE__, __LINE__);
            self->pre_stmts = batt_m_util__strbuf_make(arena);
            self->cur_indent = batt_text_join(arena, (const batt_text[]){ self->cur_indent, BATT_TEXT("    ") }, 2);
        }
    }
    return batt_m_codegen_Emitter_join_or(arena, self, lefts, _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, o.fallback, __FILE__, __LINE__)).code;
}

static void batt_m_codegen_CNames_take(batt_arena *arena, batt_m_codegen_CNames *self, batt_text name) {
    batt_m_util__text_hash_map__V_i64_TextHashMap_insert(arena, self->taken, name, INT64_C(0));
}

static bool batt_m_codegen_CNames_are_free(batt_arena *arena, const batt_m_codegen_CNames *self, batt_slice_text names) {
    {
        batt_slice_text _batt_it_0 = names;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_text n = _batt_it_0->ptr[_batt_i_0];
            {
                batt_opt_i64 _batt_m_1 = batt_m_util__text_hash_map__V_i64_TextHashMap_get(arena, self->taken, n);
                if (_batt_m_1.ok) {
                    return false;
                }
            }
        }
    }
    return true;
}

static void batt_m_codegen_CNames_take_all_in(batt_arena *arena, batt_m_codegen_CNames *self, batt_text code) {
    int64_t start = batt_neg_i64(INT64_C(1));
    {
        int64_t _batt_e_0 = batt_text_len(code);
        for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
            uint8_t c = batt_text_byte(code, i);
            bool in_name = ((((c == (uint8_t)95) || ((c >= (uint8_t)97) && (c <= (uint8_t)122))) || ((c >= (uint8_t)65) && (c <= (uint8_t)90))) || ((c >= (uint8_t)48) && (c <= (uint8_t)57)));
            if (in_name && (start < INT64_C(0))) {
                start = i;
            } else if (!in_name && (start >= INT64_C(0))) {
                batt_text word = batt_text_sub(code, start, true, i);
                if (batt_text_starts_with(word, BATT_TEXT("batt_")) || batt_text_starts_with(word, BATT_TEXT("_batt_"))) {
                    batt_m_codegen_CNames_take(arena, self, word);
                }
                start = batt_neg_i64(INT64_C(1));
            }
        }
    }
}

static batt_slice_text batt_m_codegen_fn_names_of_type(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, batt_text cname, batt_text key) {
    batt_mut_slice_text names = _batt_new_slice_cap_text(arena, batt_add_i64(batt_add_i64(batt_add_i64(INT64_C(68), (int64_t)nt.enum_values->len), (int64_t)nt.variants->len), (int64_t)nt.ops->len), __FILE__, __LINE__);
    _batt_mut_slice_push_text(names, cname, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_EnumValueInfo _batt_it_0 = nt.enum_values;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_EnumValueInfo ev = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_text(names, batt_text_join(arena, (const batt_text[]){ cname, BATT_TEXT("_"), ev.name }, 3), __FILE__, __LINE__);
        }
    }
    if (!(nt.variants->len == 0)) {
        _batt_mut_slice_push_text(names, batt_text_join(arena, (const batt_text[]){ cname, BATT_TEXT("_tag") }, 2), __FILE__, __LINE__);
    }
    {
        batt_slice_m_batt_lang__checker_VariantInfo _batt_it_1 = nt.variants;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_VariantInfo v = _batt_it_1->ptr[_batt_i_1];
            _batt_mut_slice_push_text(names, batt_text_join(arena, (const batt_text[]){ cname, BATT_TEXT("_tag_"), v.name }, 3), __FILE__, __LINE__);
        }
    }
    _batt_mut_slice_push_text(names, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_slice_"), key }, 2), __FILE__, __LINE__);
    _batt_mut_slice_push_text(names, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_mut_slice_"), key }, 2), __FILE__, __LINE__);
    _batt_mut_slice_push_text(names, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_slice_hdr_"), key }, 2), __FILE__, __LINE__);
    {
        batt_mut_slice_text _batt_it_2 = _batt_new_slice_copy_text(arena, (const batt_text[]){ BATT_TEXT("cap"), BATT_TEXT("copy"), BATT_TEXT("empty"), BATT_TEXT("fill") }, 4);
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_text op = _batt_it_2->ptr[_batt_i_2];
            _batt_mut_slice_push_text(names, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_slice_"), op, BATT_TEXT("_"), key }, 4), __FILE__, __LINE__);
        }
    }
    {
        batt_mut_slice_text _batt_it_3 = _batt_new_slice_copy_text(arena, (const batt_text[]){ key, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("slice_"), key }, 2), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mslice_"), key }, 2), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("ptr_"), key }, 2), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mptr_"), key }, 2) }, 5);
        for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
            batt_text k = _batt_it_3->ptr[_batt_i_3];
            _batt_mut_slice_push_text(names, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_opt_"), k }, 2), __FILE__, __LINE__);
            _batt_mut_slice_push_text(names, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_"), k }, 2), __FILE__, __LINE__);
            _batt_mut_slice_push_text(names, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_keep_"), k }, 2), __FILE__, __LINE__);
            _batt_mut_slice_push_text(names, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_keep_scan_"), k }, 2), __FILE__, __LINE__);
            _batt_mut_slice_push_text(names, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_keep_root_"), k }, 2), __FILE__, __LINE__);
            _batt_mut_slice_push_text(names, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_inspect_"), k }, 2), __FILE__, __LINE__);
        }
    }
    if (nt.is_opaque) {
        {
            batt_mut_slice_text _batt_it_4 = _batt_new_slice_copy_text(arena, (const batt_text[]){ BATT_TEXT("scan_ro"), BATT_TEXT("scan_mut"), BATT_TEXT("ro"), BATT_TEXT("mut") }, 4);
            for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                batt_text op = _batt_it_4->ptr[_batt_i_4];
                _batt_mut_slice_push_text(names, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_keep_"), op, BATT_TEXT("_"), cname }, 4), __FILE__, __LINE__);
            }
        }
    }
    return _batt_as_ro_slice_text(names);
}

static batt_m_batt_lang__checker_NamedType batt_m_codegen_CNames_name_type(batt_arena *arena, batt_m_codegen_CNames *self, batt_m_batt_lang__checker_NamedType nt) {
    batt_text cname = nt.cname;
    batt_text key = nt.slice_key;
    batt_slice_text names = batt_m_codegen_fn_names_of_type(arena, nt, cname, key);
    int64_t n = INT64_C(1);
    while (!batt_m_codegen_CNames_are_free(arena, self, names)) {
        n = batt_add_i64(n, INT64_C(1));
        cname = batt_text_join(arena, (const batt_text[]){ nt.cname, BATT_TEXT("_"), batt_i64_to_text(arena, n) }, 3);
        key = batt_text_join(arena, (const batt_text[]){ nt.slice_key, BATT_TEXT("_"), batt_i64_to_text(arena, n) }, 3);
        names = batt_m_codegen_fn_names_of_type(arena, nt, cname, key);
    }
    {
        batt_slice_text _batt_it_0 = names;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_text name = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_CNames_take(arena, self, name);
        }
    }
    if (n == INT64_C(1)) {
        return nt;
    }
    return (batt_m_batt_lang__checker_NamedType){
        .id = nt.id,
        .name = nt.name,
        .module_name = nt.module_name,
        .cname = cname,
        .slice_key = key,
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
    };
}

static batt_m_batt_lang__checker_FuncInfo batt_m_codegen_CNames_name_func(batt_arena *arena, batt_m_codegen_CNames *self, batt_m_batt_lang__checker_FuncInfo fi, batt_text base) {
    batt_text cname = base;
    int64_t n = INT64_C(1);
    while (!batt_m_codegen_CNames_are_free(arena, self, _batt_as_ro_slice_text(_batt_new_slice_copy_text(arena, (const batt_text[]){ cname }, 1)))) {
        n = batt_add_i64(n, INT64_C(1));
        cname = batt_text_join(arena, (const batt_text[]){ base, BATT_TEXT("_"), batt_i64_to_text(arena, n) }, 3);
    }
    batt_m_codegen_CNames_take(arena, self, cname);
    if (batt_text_eq(cname, fi.cname)) {
        return fi;
    }
    return (batt_m_batt_lang__checker_FuncInfo){
        .id = fi.id,
        .module_name = fi.module_name,
        .recv_type_id = fi.recv_type_id,
        .recv_mutate = fi.recv_mutate,
        .name = fi.name,
        .cname = cname,
        .decl = fi.decl,
        .has_header_decl = fi.has_header_decl,
        .header_decl = fi.header_decl,
        .sig = fi.sig,
        .is_entry = fi.is_entry,
        .is_public = fi.is_public,
        .entry_idx = fi.entry_idx,
        .blocked_by = fi.blocked_by,
        .conds = fi.conds,
    };
}

static void batt_m_codegen_CNames_take_fixed(batt_arena *arena, batt_m_codegen_CNames *self, batt_m_batt_lang__checker_CheckedProgram prog) {
    batt_m_codegen_CNames_take_all_in(arena, self, batt_text_from_bytes(_batt_embed_0, sizeof(_batt_embed_0)));
    {
        batt_slice_m_batt_lang__checker_NamedType _batt_it_0 = prog.types.list;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_NamedType nt = _batt_it_0->ptr[_batt_i_0];
            if ((batt_text_is_empty(nt.module_name) && batt_text_eq(nt.name, nt.slice_key)) && batt_m_codegen_fn_is_builtin_name(arena, nt.name)) {
                {
                    batt_slice_text _batt_it_1 = batt_m_codegen_fn_names_of_type(arena, nt, nt.cname, nt.slice_key);
                    for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                        batt_text name = _batt_it_1->ptr[_batt_i_1];
                        batt_m_codegen_CNames_take(arena, self, name);
                    }
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_2 = prog.platform_type_ids;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__checker_TypeId tid = _batt_it_2->ptr[_batt_i_2];
            batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &prog.types, tid, __FILE__, __LINE__);
            {
                batt_slice_text _batt_it_3 = batt_m_codegen_fn_names_of_type(arena, nt, nt.cname, nt.slice_key);
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                    batt_text name = _batt_it_3->ptr[_batt_i_3];
                    batt_m_codegen_CNames_take(arena, self, name);
                }
            }
            {
                batt_slice_m_batt_lang__checker_OpInfo _batt_it_4 = nt.ops;
                for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                    batt_m_batt_lang__checker_OpInfo op = _batt_it_4->ptr[_batt_i_4];
                    batt_m_codegen_CNames_take(arena, self, batt_text_join(arena, (const batt_text[]){ nt.cname, BATT_TEXT("_"), op.name }, 3));
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_EffectInfo _batt_it_5 = prog.effects;
        for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5->len; _batt_i_5++) {
            batt_m_batt_lang__checker_EffectInfo eff = _batt_it_5->ptr[_batt_i_5];
            {
                batt_slice_m_batt_lang__ast_EffectItem _batt_it_6 = eff.eff_ast.file.decls;
                for (size_t _batt_i_6 = 0; _batt_i_6 < _batt_it_6->len; _batt_i_6++) {
                    batt_m_batt_lang__ast_EffectItem item = _batt_it_6->ptr[_batt_i_6];
                    {
                        batt_m_batt_lang__ast_EffectItem _batt_m_7 = item;
                        if (_batt_m_7.tag == batt_m_batt_lang__ast_EffectItem_tag_ExternC) {
                            batt_m_batt_lang__ast_ExternCDecl c = _batt_m_7.data.ExternC;
                            batt_m_codegen_CNames_take_all_in(arena, self, c.code);
                        }
                    }
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_EntryInfo _batt_it_8 = prog.entries;
        for (size_t _batt_i_8 = 0; _batt_i_8 < _batt_it_8->len; _batt_i_8++) {
            batt_m_batt_lang__checker_EntryInfo e = _batt_it_8->ptr[_batt_i_8];
            batt_m_codegen_CNames_take(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), e.decl.name }, 2));
        }
    }
    {
        batt_slice_m_batt_lang__checker_TestInfo _batt_it_9 = prog.tests;
        for (size_t _batt_i_9 = 0; _batt_i_9 < _batt_it_9->len; _batt_i_9++) {
            batt_m_batt_lang__checker_TestInfo t = _batt_it_9->ptr[_batt_i_9];
            batt_m_codegen_CNames_take(arena, self, t.cname);
        }
    }
}

static bool batt_m_codegen_fn_is_builtin_name(batt_arena *arena, batt_text name) {
    {
        batt_opt_text _batt_m_0 = batt_m_codegen_fn_c_builtin_type_name(arena, name);
        if (_batt_m_0.ok) {
            return true;
        }
    }
    return false;
}

static void batt_m_codegen_fn_emit_runtime_header(batt_arena *arena, batt_m_util__strbuf_StrBuf *b) {
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_from_bytes(_batt_embed_0, sizeof(_batt_embed_0)));
}

static batt_slice_m_batt_lang__loader_Module batt_m_codegen_fn_extract_raw_mods(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog) {
    batt_mut_slice_m_batt_lang__loader_Module out = _batt_new_slice_cap_m_batt_lang__loader_Module(arena, batt_m_batt_lang__checker_Modules_len(arena, &prog.modules), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_0 = prog.modules.list;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ModuleInfo m = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_m_batt_lang__loader_Module(out, m.mod_ast, __FILE__, __LINE__);
        }
    }
    return _batt_as_ro_slice_m_batt_lang__loader_Module(out);
}

static batt_m_codegen_Emitter * batt_m_codegen_fn_new_emitter(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, bool emit_lines) {
    batt_slice_m_codegen_UseMapEntry empty_u = _batt_as_ro_slice_m_codegen_UseMapEntry(_batt_new_slice_empty_m_codegen_UseMapEntry(arena));
    return _batt_new_m_codegen_Emitter(arena, (batt_m_codegen_Emitter){
        .prog = prog,
        .has_err = false,
        .err = batt_m_util__diag_make(arena, batt_m_codegen_fn_no_pos(arena), BATT_TEXT("")),
        .raw_mods = batt_m_codegen_fn_extract_raw_mods(arena, prog),
        .emit_lines = emit_lines,
        .cur_mod_idx = batt_m_batt_lang__checker_no_module(arena),
        .home_idx = batt_m_batt_lang__checker_no_module(arena),
        .cur_uses = empty_u,
        .cur_func_id = batt_m_batt_lang__checker_no_func(arena),
        .cur_ret_type = ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }),
        .cur_ret_can_be_none = false,
        .header_name = BATT_TEXT(""),
        .has_chain_code = false,
        .chain_code = batt_m_codegen_fn_eexpr(arena, BATT_TEXT(""), ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void })),
        .chain_place = (batt_m_codegen_EmittedPlace){
            .ptr_code = BATT_TEXT(""),
            .typ = ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }),
            .is_mut = false,
        },
        .vars = _batt_new_slice_cap_m_codegen_ScopeVar(arena, INT64_C(64), __FILE__, __LINE__),
        .var_cnt = INT64_C(0),
        .scope_level = INT64_C(0),
        .contract_params = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)),
        .contract_names = _batt_new_slice_empty_text(arena),
        .in_condition = false,
        .body = batt_m_codegen_fn_no_body(arena),
        .match_seq = INT64_C(0),
        .in_arena_fn = false,
        .new_helpers = _batt_new_slice_cap_m_codegen_HelperEntry(arena, INT64_C(32), __FILE__, __LINE__),
        .keep_helpers = _batt_new_slice_cap_m_codegen_HelperEntry(arena, INT64_C(32), __FILE__, __LINE__),
        .keep_roots = _batt_new_slice_cap_m_codegen_HelperEntry(arena, INT64_C(8), __FILE__, __LINE__),
        .inspect_helpers = _batt_new_slice_cap_m_codegen_InspectHelper(arena, INT64_C(32), __FILE__, __LINE__),
        .opt_helpers = _batt_new_slice_cap_m_codegen_HelperEntry(arena, INT64_C(16), __FILE__, __LINE__),
        .local_type_ids = _batt_as_ro_slice_m_batt_lang__checker_TypeId(_batt_new_slice_empty_m_batt_lang__checker_TypeId(arena)),
        .local_slice_ops = _batt_new_slice_cap_m_codegen_LocalSliceOp(arena, INT64_C(32), __FILE__, __LINE__),
        .embed_helpers = _batt_new_m_util__chunk_chain__T_i64_ChunkChain(arena, batt_m_util__chunk_chain__T_i64_make(arena)),
        .embed_bytes_helpers = _batt_new_m_util__chunk_chain__T_i64_ChunkChain(arena, batt_m_util__chunk_chain__T_i64_make(arena)),
        .in_anon_fn = false,
        .anon_fn_seq = INT64_C(0),
        .anon_fns = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(256), __FILE__, __LINE__),
        .fnval_thunks = _batt_new_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain(arena, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_make(arena)),
        .early_fnvals = _batt_new_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain(arena, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_make(arena)),
        .wrapper_fid = batt_m_batt_lang__checker_no_func(arena),
        .early_wrappers = _batt_new_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain(arena, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_make(arena)),
        .cur_indent = BATT_TEXT("    "),
        .pre_stmts = batt_m_util__strbuf_make(arena),
        .in_no_contracts_guard = false,
        .cur_pos = batt_m_codegen_fn_no_pos(arena),
    });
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
        int64_t _batt_e_0 = n;
        for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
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
                    int64_t _batt_e_1 = m;
                    for (int64_t k = INT64_C(1); k < _batt_e_1; k++) {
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

static void batt_m_codegen_Emitter_emit_func_wrapper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_FuncId fi_idx) {
    batt_m_batt_lang__checker_FuncInfo fi = *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, fi_idx, __FILE__, __LINE__);
    self->cur_func_id = fi_idx;
    self->cur_ret_type = fi.sig.return_type;
    self->cur_ret_can_be_none = fi.sig.can_be_none;
    self->match_seq = INT64_C(0);
    self->pre_stmts = batt_m_util__strbuf_make(arena);
    batt_m_codegen_Emitter_set_func_context(arena, self, fi);
    batt_m_codegen_Emitter_setup_param_scope(arena, self, fi.decl.sig, fi.sig);
    batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, (&self->prog)->types, fi.decl.sig, fi.sig, batt_m_codegen_fn_func_leading_param(arena, (&self->prog)->types, fi), false, _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)));
    batt_text arg_names = batt_m_codegen_fn_format_arg_names(arena, fi.decl.sig, batt_m_codegen_fn_func_leading_args(arena, fi), _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)));
    batt_text ret_ct = batt_m_codegen_fn_c_resolved_return_type(arena, (&self->prog)->types, fi.sig);
    batt_m_util__strbuf_StrBuf *checks = batt_m_util__strbuf_make(arena);
    self->wrapper_fid = fi_idx;
    batt_m_codegen_Emitter_emit_param_refinements(arena, self, checks, fi.decl.sig, fi.sig, true, BATT_TEXT("    "));
    batt_m_codegen_Emitter_emit_func_contracts(arena, self, checks, fi, false, true, BATT_TEXT("    "));
    self->wrapper_fid = batt_m_batt_lang__checker_no_func(arena);
    batt_m_codegen_FormattedParams checked_fp = batt_m_codegen_fn_format_resolved_params(arena, (&self->prog)->types, fi.decl.sig, fi.sig, batt_m_codegen_fn_func_leading_param(arena, (&self->prog)->types, fi), false, _batt_as_ro_slice_text(self->contract_names));
    batt_text checked_args = batt_m_codegen_fn_format_arg_names(arena, fi.decl.sig, batt_m_codegen_fn_func_leading_args(arena, fi), _batt_as_ro_slice_text(self->contract_names));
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
        checked_fp.params_str,
        BATT_TEXT(", const char *_batt_file, int _batt_line) {"),
    }, 7));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, checks));
    if (!fi.sig.has_return) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), fi.cname, BATT_TEXT("("), checked_args, BATT_TEXT(");") }, 5));
    } else {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    return "), fi.cname, BATT_TEXT("("), checked_args, BATT_TEXT(");") }, 5));
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(
        "}\n"
        "#endif\n"
    ));
}

static void batt_m_codegen_Emitter_emit_early_decls(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b) {
    batt_slice_m_batt_lang__checker_FuncId fids = batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_to_slice(arena, self->early_wrappers);
    {
        batt_slice_m_batt_lang__checker_FuncId _batt_it_0 = fids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_FuncId fid = _batt_it_0->ptr[_batt_i_0];
            batt_m_batt_lang__checker_FuncInfo fi = *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, fid, __FILE__, __LINE__);
            batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, (&self->prog)->types, fi.decl.sig, fi.sig, batt_m_codegen_fn_func_leading_param(arena, (&self->prog)->types, fi), false, _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)));
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static inline "), batt_m_codegen_fn_c_resolved_return_type(arena, (&self->prog)->types, fi.sig), BATT_TEXT(" _batt_call_fn_"), fi.cname, BATT_TEXT("("), fp.params_str, BATT_TEXT(", const char *file, int line);") }, 7));
        }
    }
    batt_slice_m_batt_lang__checker_FuncId vals = batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_to_slice(arena, self->early_fnvals);
    {
        batt_slice_m_batt_lang__checker_FuncId _batt_it_1 = vals;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_FuncId fid = _batt_it_1->ptr[_batt_i_1];
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ _batt_call_fn_batt_m_codegen_Emitter_fnval_head(arena, self, fid, __FILE__, __LINE__), BATT_TEXT(";") }, 2));
        }
    }
    if (!(fids->len == 0) || !(vals->len == 0)) {
        batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    }
}

static batt_text batt_m_codegen_fn_strip_contract_lines(batt_arena *arena, batt_text code) {
    batt_m_util__strbuf_StrBuf *out = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, batt_text_len(code), __FILE__, __LINE__);
    int64_t n = batt_text_len(code);
    int64_t start = INT64_C(0);
    int64_t nc_depth = INT64_C(0);
    while (start < n) {
        int64_t end = n;
        {
            batt_opt_i64 _batt_m_0 = batt_text_index_byte(batt_text_sub(code, start, false, INT64_C(0)), (uint8_t)10);
            if (_batt_m_0.ok) {
                int64_t off = _batt_m_0.value;
                end = batt_add_i64(start, off);
            }
        }
        batt_text line = batt_text_sub(code, start, true, end);
        if (nc_depth > INT64_C(0)) {
            if (batt_text_starts_with(line, BATT_TEXT("#if"))) {
                nc_depth = batt_add_i64(nc_depth, INT64_C(1));
            } else if (batt_text_eq(line, BATT_TEXT("#endif"))) {
                nc_depth = batt_sub_i64(nc_depth, INT64_C(1));
            }
        } else if (batt_text_eq(line, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"))) {
            nc_depth = INT64_C(1);
        } else if (!batt_m_codegen_fn_uses_c_ident(arena, line, BATT_TEXT("_BATT_CONTRACT")) && !batt_m_codegen_fn_uses_c_ident(arena, line, BATT_TEXT("_BATT_CONTRACT_AT"))) {
            batt_m_util__strbuf_StrBuf_push_line(arena, out, line);
        }
        start = batt_add_i64(end, INT64_C(1));
    }
    return batt_m_util__strbuf_StrBuf_to_text(arena, out);
}

static void batt_m_codegen_Emitter_emit_func_def(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_FuncId fi_idx, bool is_extern) {
    batt_m_batt_lang__checker_FuncInfo fi = *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, fi_idx, __FILE__, __LINE__);
    self->cur_func_id = fi_idx;
    self->cur_ret_type = fi.sig.return_type;
    self->cur_ret_can_be_none = fi.sig.can_be_none;
    self->in_arena_fn = fi.decl.is_arena;
    self->match_seq = INT64_C(0);
    self->pre_stmts = batt_m_util__strbuf_make(arena);
    batt_m_codegen_Emitter_set_func_context(arena, self, fi);
    batt_m_codegen_Emitter_setup_param_scope(arena, self, fi.decl.sig, fi.sig);
    batt_m_util__strbuf_StrBuf *body_b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(512), __FILE__, __LINE__);
    if (fi.is_entry) {
        batt_m_codegen_Emitter_emit_param_refinements(arena, self, body_b, fi.decl.sig, fi.sig, false, BATT_TEXT("    "));
        batt_m_codegen_Emitter_emit_func_contracts(arena, self, body_b, fi, false, false, BATT_TEXT("    "));
    }
    batt_m_codegen_Emitter_emit_arena_enter(arena, self, body_b, BATT_TEXT("    "));
    const batt_m_batt_lang__checker_FuncBody *_batt_m_0 = _batt_call_fn_batt_m_batt_lang__checker_CheckedProgram_body(arena, &self->prog, fi_idx, __FILE__, __LINE__);
    if (_batt_m_0->tag != batt_m_batt_lang__checker_FuncBody_tag_Typed) {
        batt_m_codegen_Emitter_fail_ir(arena, self, fi.decl.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("no body for '"), fi.name, BATT_TEXT("'") }, 3));
        return;
    }
    batt_m_batt_lang__checker_IrBody body = _batt_m_0->data.Typed;
    batt_m_codegen_Emitter_start_body(arena, self, body, fi.decl.pos);
    if (self->has_err) {
        return;
    }
    batt_m_codegen_Emitter_emit_stmts(arena, self, body_b, body.root, BATT_TEXT("    "));
    if (!fi.sig.has_return) {
        if (batt_m_codegen_fn_func_has_ensures(arena, self->prog, fi)) {
            batt_m_codegen_Emitter_emit_func_contracts(arena, self, body_b, fi, true, false, BATT_TEXT("    "));
        }
        if (!batt_m_codegen_fn_body_leaves_block(arena, body, body.root)) {
            batt_m_codegen_Emitter_emit_arena_leave(arena, self, body_b, BATT_TEXT("    "));
        }
    }
    batt_m_util__strbuf_StrBuf *head_b = batt_m_util__strbuf_make(arena);
    batt_m_codegen_Emitter_emit_hidden_params(arena, self, head_b, BATT_TEXT("    "));
    batt_text body_str = batt_text_join(arena, (const batt_text[]){ batt_m_util__strbuf_StrBuf_to_text(arena, head_b), batt_m_util__strbuf_StrBuf_to_text(arena, body_b) }, 2);
    bool use_arena = batt_m_codegen_fn_uses_c_ident(arena, body_str, BATT_TEXT("arena"));
    bool use_self = (!batt_m_batt_lang__checker_TypeId_is_none(arena, &fi.recv_type_id) && batt_m_codegen_fn_uses_c_ident(arena, body_str, BATT_TEXT("self")));
    batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, (&self->prog)->types, fi.decl.sig, fi.sig, batt_m_codegen_fn_func_leading_param_used(arena, (&self->prog)->types, fi, use_arena, use_self), true, _batt_as_ro_slice_text(self->contract_names));
    batt_text body_nc = batt_m_codegen_fn_strip_contract_lines(arena, body_str);
    bool use_arena_nc = batt_m_codegen_fn_uses_c_ident(arena, body_nc, BATT_TEXT("arena"));
    bool use_self_nc = (!batt_m_batt_lang__checker_TypeId_is_none(arena, &fi.recv_type_id) && batt_m_codegen_fn_uses_c_ident(arena, body_nc, BATT_TEXT("self")));
    batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, fi.decl.pos.file, fi.decl.pos.line);
    batt_text storage = BATT_TEXT("");
    if (!is_extern) {
        storage = BATT_TEXT("static ");
    }
    batt_text ret_c = batt_m_codegen_fn_c_resolved_return_type(arena, (&self->prog)->types, fi.sig);
    if (((use_arena != use_arena_nc) || (use_self != use_self_nc)) || batt_m_codegen_Emitter_names_unused_param(arena, self)) {
        batt_m_codegen_FormattedParams fp_nc = batt_m_codegen_fn_format_resolved_params(arena, (&self->prog)->types, fi.decl.sig, fi.sig, batt_m_codegen_fn_func_leading_param_used(arena, (&self->prog)->types, fi, use_arena_nc, use_self_nc), true, _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)));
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

static bool batt_m_codegen_fn_contains_type(batt_arena *arena, batt_slice_m_batt_lang__checker_TypeId ids, batt_m_batt_lang__checker_TypeId target) {
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_0 = ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_TypeId id = _batt_it_0->ptr[_batt_i_0];
            if (batt_m_batt_lang__checker_TypeId_eq(arena, &id, target)) {
                return true;
            }
        }
    }
    return false;
}

static batt_slice_m_batt_lang__checker_TypeId batt_m_codegen_fn_private_type_ids(batt_arena *arena, batt_slice_m_batt_lang__checker_TypeId all_ids, batt_slice_m_batt_lang__checker_TypeId pub_ids) {
    if ((int64_t)all_ids->len == (int64_t)pub_ids->len) {
        batt_slice_m_batt_lang__checker_TypeId empty = _batt_as_ro_slice_m_batt_lang__checker_TypeId(_batt_new_slice_empty_m_batt_lang__checker_TypeId(arena));
        return empty;
    }
    batt_mut_slice_m_batt_lang__checker_TypeId out = _batt_new_slice_cap_m_batt_lang__checker_TypeId(arena, (int64_t)all_ids->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_0 = all_ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_TypeId id = _batt_it_0->ptr[_batt_i_0];
            if (!batt_m_codegen_fn_contains_type(arena, pub_ids, id)) {
                _batt_mut_slice_push_m_batt_lang__checker_TypeId(out, id, __FILE__, __LINE__);
            }
        }
    }
    return _batt_as_ro_slice_m_batt_lang__checker_TypeId(out);
}

static batt_slice_m_batt_lang__checker_ModuleId batt_m_codegen_fn_members_of(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_ModuleId home_idx) {
    batt_mut_slice_m_batt_lang__checker_ModuleId out = _batt_new_slice_cap_m_batt_lang__checker_ModuleId(arena, batt_add_i64(batt_m_batt_lang__checker_Modules_len(arena, &prog.modules), INT64_C(1)), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_0 = prog.modules.list;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ModuleInfo m = _batt_it_0->ptr[_batt_i_0];
            {
                batt_m_batt_lang__loader_Home _batt_m_1 = m.mod_ast.home;
                switch (_batt_m_1.tag) {
                case batt_m_batt_lang__loader_Home_tag_Own: {
                    break;
                }
                case batt_m_batt_lang__loader_Home_tag_Main: {
                    if (batt_m_batt_lang__checker_ModuleId_is_none(arena, &home_idx)) {
                        _batt_mut_slice_push_m_batt_lang__checker_ModuleId(out, m.id, __FILE__, __LINE__);
                    }
                    break;
                }
                case batt_m_batt_lang__loader_Home_tag_Module: {
                    batt_text name = _batt_m_1.data.Module;
                    if (!batt_m_batt_lang__checker_ModuleId_is_none(arena, &home_idx) && batt_text_eq(*(&_batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, home_idx, __FILE__, __LINE__)->name), name)) {
                        _batt_mut_slice_push_m_batt_lang__checker_ModuleId(out, m.id, __FILE__, __LINE__);
                    }
                    break;
                }
                }
            }
        }
    }
    if (!batt_m_batt_lang__checker_ModuleId_is_none(arena, &home_idx)) {
        _batt_mut_slice_push_m_batt_lang__checker_ModuleId(out, home_idx, __FILE__, __LINE__);
    }
    return _batt_as_ro_slice_m_batt_lang__checker_ModuleId(out);
}

static bool batt_m_codegen_fn_in_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_ModuleId mod_idx) {
    batt_m_batt_lang__loader_Module m = _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, mod_idx, __FILE__, __LINE__)->mod_ast;
    {
        batt_m_batt_lang__loader_Home _batt_m_0 = m.home;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__loader_Home_tag_Own: {
            return true;
        }
        case batt_m_batt_lang__loader_Home_tag_Main: {
            return false;
        }
        case batt_m_batt_lang__loader_Home_tag_Module: {
            break;
        }
        }
    }
    {
        batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_1 = m.type_binds;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__loader_TypeParamBind b = _batt_it_1->ptr[_batt_i_1];
            {
                batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_2 = prog.modules.list;
                for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                    batt_m_batt_lang__checker_ModuleInfo t = _batt_it_2->ptr[_batt_i_2];
                    if (batt_text_eq(t.name, b.target_mod)) {
                        if (!batt_m_codegen_fn_in_header(arena, prog, t.id)) {
                            return false;
                        }
                        batt_opt_m_batt_lang__checker_TypeId _batt_m_3 = batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap_get(arena, &_batt_call_fn_batt_m_batt_lang__checker_CheckedProgram_names(arena, &prog, t.id, __FILE__, __LINE__)->pub_types, b.target_type.name);
                        if (!_batt_m_3.ok) {
                            return false;
                        }
                    }
                }
            }
        }
    }
    return true;
}

static batt_slice_m_batt_lang__checker_FuncId batt_m_codegen_fn_sorted_ids(batt_arena *arena, batt_slice_m_batt_lang__checker_FuncId ids) {
    batt_mut_slice_m_batt_lang__checker_FuncId out = _batt_new_slice_cap_m_batt_lang__checker_FuncId(arena, (int64_t)ids->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_FuncId _batt_it_0 = ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_FuncId id = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_m_batt_lang__checker_FuncId(out, id, __FILE__, __LINE__);
            int64_t i = batt_sub_i64((int64_t)out->len, INT64_C(1));
            while ((i > INT64_C(0)) && (_batt_mut_slice_ptr_m_batt_lang__checker_FuncId(out, batt_sub_i64(i, INT64_C(1)), __FILE__, __LINE__)->index > id.index)) {
                _batt_mut_slice_set_m_batt_lang__checker_FuncId(out, i, _batt_mut_slice_get_m_batt_lang__checker_FuncId(out, batt_sub_i64(i, INT64_C(1)), __FILE__, __LINE__), __FILE__, __LINE__);
                i = batt_sub_i64(i, INT64_C(1));
            }
            _batt_mut_slice_set_m_batt_lang__checker_FuncId(out, i, id, __FILE__, __LINE__);
        }
    }
    return _batt_as_ro_slice_m_batt_lang__checker_FuncId(out);
}

static batt_m_codegen_Includes batt_m_codegen_fn_make_includes(batt_arena *arena, const batt_m_codegen_Emitter *em) {
    return (batt_m_codegen_Includes){
        .prog = em->prog,
        .raw_mods = em->raw_mods,
        .done = _batt_new_slice_fill_bool(arena, false, batt_m_batt_lang__checker_Modules_len(arena, &(&em->prog)->modules), __FILE__, __LINE__),
    };
}

static void batt_m_codegen_Includes_add(batt_arena *arena, batt_m_codegen_Includes *self, batt_m_util__strbuf_StrBuf *b, batt_text name) {
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_0 = (&(&self->prog)->modules)->list;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ModuleInfo m = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(m.name, name)) {
                if (_batt_mut_slice_get_bool(self->done, m.id.index, __FILE__, __LINE__)) {
                    return;
                }
                _batt_mut_slice_set_bool(self->done, m.id.index, true, __FILE__, __LINE__);
                {
                    batt_m_batt_lang__loader_Home _batt_m_1 = m.mod_ast.home;
                    switch (_batt_m_1.tag) {
                    case batt_m_batt_lang__loader_Home_tag_Own: {
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#include \"mod_"), name, BATT_TEXT(".h\"") }, 3));
                        break;
                    }
                    case batt_m_batt_lang__loader_Home_tag_Module: {
                        batt_text home = _batt_m_1.data.Module;
                        batt_m_codegen_Includes_add(arena, self, b, home);
                        break;
                    }
                    case batt_m_batt_lang__loader_Home_tag_Main: {
                        break;
                    }
                    }
                }
                return;
            }
        }
    }
}

static void batt_m_codegen_Includes_add_uses(batt_arena *arena, batt_m_codegen_Includes *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__loader_UseSite site, batt_slice_m_batt_lang__ast_UseDecl uses) {
    {
        batt_slice_m_batt_lang__ast_UseDecl _batt_it_0 = uses;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_UseDecl u = _batt_it_0->ptr[_batt_i_0];
            {
                batt_opt_text _batt_m_1 = batt_m_batt_lang__loader_resolve_use_canon(arena, self->raw_mods, site, uses, u);
                if (_batt_m_1.ok) {
                    batt_text name = _batt_m_1.value;
                    batt_m_codegen_Includes_add(arena, self, b, name);
                }
            }
        }
    }
}

static void batt_m_codegen_Includes_add_header_of(batt_arena *arena, batt_m_codegen_Includes *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__loader_Module m) {
    {
        batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_0 = m.type_binds;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__loader_TypeParamBind tb = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Includes_add(arena, self, b, tb.target_mod);
        }
    }
    batt_m_codegen_Includes_add_uses(arena, self, b, batt_m_batt_lang__loader_module_site(arena, m), m.header.uses);
}

static void batt_m_codegen_Includes_add_files_of(batt_arena *arena, batt_m_codegen_Includes *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__loader_Module m) {
    batt_m_batt_lang__loader_UseSite site = batt_m_batt_lang__loader_module_site(arena, m);
    {
        batt_slice_m_batt_lang__ast_SourceFile _batt_it_0 = m.files;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_SourceFile sf = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Includes_add_uses(arena, self, b, site, sf.uses);
        }
    }
}

static void batt_m_codegen_fn_emit_opaque_decl(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt) {
    if (nt.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("typedef enum "), nt.cname, BATT_TEXT(" : int32_t "), nt.cname, BATT_TEXT(";") }, 5));
    } else {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("typedef struct "), nt.cname, BATT_TEXT(" "), nt.cname, BATT_TEXT(";") }, 5));
    }
    batt_m_codegen_fn_emit_opaque_keep_decls(arena, b, nt.cname);
}

static void batt_m_codegen_Emitter_emit_func_proto(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_FuncInfo fi) {
    if (fi.sig.can_be_none) {
        batt_m_codegen_Emitter_register_opt_helper(arena, self, fi.sig.return_type);
    }
    batt_text storage = BATT_TEXT("static");
    if (fi.is_public) {
        storage = BATT_TEXT("extern");
    }
    batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, (&self->prog)->types, fi.decl.sig, fi.sig, batt_m_codegen_fn_func_leading_param(arena, (&self->prog)->types, fi), true, _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ storage, BATT_TEXT(" "), batt_m_codegen_fn_c_resolved_return_type(arena, (&self->prog)->types, fi.sig), BATT_TEXT(" "), fi.cname, BATT_TEXT("("), fp.params_str, BATT_TEXT(");") }, 8));
}

static void batt_m_codegen_Emitter_emit_source_body(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__checker_ModuleId members, batt_slice_m_batt_lang__checker_TypeId main_types, batt_slice_m_batt_lang__checker_FuncId main_funcs) {
    batt_m_batt_lang__checker_CheckedProgram prog = self->prog;
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    batt_m_codegen_fn_push_synthetic_line(arena, b, self->emit_lines, BATT_TEXT("<batt generated>"));
    batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain tids = batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_make(arena);
    batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain all_funcs = batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_make(arena);
    batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain local_funcs = batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_make(arena);
    {
        batt_slice_m_batt_lang__checker_ModuleId _batt_it_0 = members;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ModuleId mi = _batt_it_0->ptr[_batt_i_0];
            batt_m_batt_lang__checker_ModuleInfo m = *_batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, mi, __FILE__, __LINE__);
            bool declared = batt_m_codegen_fn_in_header(arena, prog, mi);
            {
                batt_slice_m_batt_lang__checker_TypeId _batt_it_1 = m.pub_type_ids;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_batt_lang__checker_TypeId tid = _batt_it_1->ptr[_batt_i_1];
                    if (_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &prog.types, tid, __FILE__, __LINE__)->is_opaque) {
                        batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_push(arena, &tids, tid);
                        if (!declared) {
                            batt_m_codegen_fn_emit_opaque_decl(arena, b, *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &prog.types, tid, __FILE__, __LINE__));
                        }
                    } else if (!declared) {
                        batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_push(arena, &tids, tid);
                    }
                }
            }
            {
                batt_slice_m_batt_lang__checker_TypeId _batt_it_2 = batt_m_codegen_fn_private_type_ids(arena, m.all_type_ids, m.pub_type_ids);
                for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                    batt_m_batt_lang__checker_TypeId tid = _batt_it_2->ptr[_batt_i_2];
                    batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_push(arena, &tids, tid);
                }
            }
            {
                batt_slice_m_batt_lang__checker_FuncId _batt_it_3 = m.all_func_ids;
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                    batt_m_batt_lang__checker_FuncId fid = _batt_it_3->ptr[_batt_i_3];
                    if (!batt_text_is_empty(*(&_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &prog.funcs, fid, __FILE__, __LINE__)->blocked_by))) {
                        continue;
                    }
                    batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_push(arena, &all_funcs, fid);
                    if (!declared || !_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &prog.funcs, fid, __FILE__, __LINE__)->is_public) {
                        batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_push(arena, &local_funcs, fid);
                    }
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_4 = main_types;
        for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
            batt_m_batt_lang__checker_TypeId tid = _batt_it_4->ptr[_batt_i_4];
            batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_push(arena, &tids, tid);
        }
    }
    {
        batt_slice_m_batt_lang__checker_FuncId _batt_it_5 = main_funcs;
        for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5->len; _batt_i_5++) {
            batt_m_batt_lang__checker_FuncId fid = _batt_it_5->ptr[_batt_i_5];
            batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_push(arena, &all_funcs, fid);
            batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_push(arena, &local_funcs, fid);
        }
    }
    batt_slice_m_batt_lang__checker_TypeId type_ids = batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_to_slice(arena, &tids);
    self->local_type_ids = type_ids;
    batt_m_codegen_fn_emit_named_type_group(arena, b, prog.types, type_ids, false);
    batt_m_util__strbuf_StrBuf *pred_buf = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(2048), __FILE__, __LINE__);
    batt_m_codegen_Emitter_emit_refined_defs(arena, self, pred_buf, type_ids);
    batt_m_util__strbuf_StrBuf *fwd_buf = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(2048), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_FuncId _batt_it_6 = batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_to_slice(arena, &local_funcs);
        for (size_t _batt_i_6 = 0; _batt_i_6 < _batt_it_6->len; _batt_i_6++) {
            batt_m_batt_lang__checker_FuncId fid = _batt_it_6->ptr[_batt_i_6];
            if (!_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &prog.funcs, fid, __FILE__, __LINE__)->is_entry) {
                batt_m_codegen_Emitter_emit_func_proto(arena, self, fwd_buf, *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &prog.funcs, fid, __FILE__, __LINE__));
            }
        }
    }
    batt_m_util__strbuf_StrBuf_push_byte(arena, fwd_buf, (uint8_t)10);
    batt_m_util__strbuf_StrBuf *wrap_buf = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(4096), __FILE__, __LINE__);
    batt_m_util__strbuf_StrBuf *func_buf = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(16384), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_FuncId _batt_it_7 = batt_m_codegen_fn_sorted_ids(arena, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_to_slice(arena, &local_funcs));
        for (size_t _batt_i_7 = 0; _batt_i_7 < _batt_it_7->len; _batt_i_7++) {
            batt_m_batt_lang__checker_FuncId fid = _batt_it_7->ptr[_batt_i_7];
            if (batt_m_codegen_fn_func_needs_wrapper(arena, prog, *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &prog.funcs, fid, __FILE__, __LINE__))) {
                batt_m_codegen_Emitter_emit_func_wrapper(arena, self, wrap_buf, fid);
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_FuncId _batt_it_8 = batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_to_slice(arena, &all_funcs);
        for (size_t _batt_i_8 = 0; _batt_i_8 < _batt_it_8->len; _batt_i_8++) {
            int64_t f = (int64_t)_batt_i_8;
            batt_m_batt_lang__checker_FuncId fid = _batt_it_8->ptr[_batt_i_8];
            if (f > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, func_buf, (uint8_t)10);
            }
            batt_m_codegen_Emitter_emit_func_def(arena, self, func_buf, fid, _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &prog.funcs, fid, __FILE__, __LINE__)->is_public);
        }
    }
    {
        batt_slice_m_batt_lang__checker_ModuleId _batt_it_9 = members;
        for (size_t _batt_i_9 = 0; _batt_i_9 < _batt_it_9->len; _batt_i_9++) {
            batt_m_batt_lang__checker_ModuleId mi = _batt_it_9->ptr[_batt_i_9];
            {
                batt_slice_m_batt_lang__checker_TypeId _batt_it_10 = _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, mi, __FILE__, __LINE__)->pub_type_ids;
                for (size_t _batt_i_10 = 0; _batt_i_10 < _batt_it_10->len; _batt_i_10++) {
                    batt_m_batt_lang__checker_TypeId tid = _batt_it_10->ptr[_batt_i_10];
                    if (_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &prog.types, tid, __FILE__, __LINE__)->is_opaque) {
                        batt_m_codegen_Emitter_ensure_keep_helper(arena, self, _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, tid, __FILE__, __LINE__));
                        batt_m_codegen_Emitter_emit_opaque_keep_fns(arena, self, func_buf, tid);
                    }
                }
            }
        }
    }
    batt_m_codegen_Emitter_emit_opt_helpers(arena, self, b);
    batt_m_codegen_Emitter_emit_local_slice_ops(arena, self, b);
    batt_m_codegen_Emitter_emit_embed_helpers(arena, self, b);
    batt_m_codegen_Emitter_emit_refined_decls(arena, self, b, type_ids);
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, fwd_buf));
    batt_m_codegen_Emitter_emit_new_keep_helpers(arena, self, b);
    batt_m_codegen_Emitter_emit_inspect_helpers(arena, self, b);
    batt_m_codegen_Emitter_emit_early_decls(arena, self, b);
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, wrap_buf));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, self->anon_fns));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, pred_buf));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, func_buf));
}

static void batt_m_codegen_Emitter_emit_refinement_stmt(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_Type t, batt_text expr_code, batt_text indent) {
    if (!batt_m_codegen_fn_is_refined_type(arena, (&self->prog)->types, t)) {
        return;
    }
    batt_text rkey = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__)->slice_key;
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
    batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, pos.file, pos.line);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_BATT_CONTRACT(_batt_pred_"), rkey, BATT_TEXT("(arena, "), expr_code, BATT_TEXT("), \"refinement failed: "), rkey, BATT_TEXT("\");") }, 8));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
}

static void batt_m_codegen_Emitter_emit_arena_enter(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_text indent) {
    if (self->in_arena_fn) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("batt_arena_mark _batt_am = batt_arena_enter(arena);") }, 2));
    }
}

static void batt_m_codegen_Emitter_emit_arena_leave(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_text indent) {
    if (self->in_arena_fn) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("batt_arena_leave(arena, _batt_am);") }, 2));
    }
}

static batt_text batt_m_codegen_Emitter_returned(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t, batt_text code) {
    if (self->in_arena_fn) {
        return batt_m_codegen_Emitter_emit_keep(arena, self, t, code);
    }
    return code;
}

static void batt_m_codegen_Emitter_emit_stmts(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_BlockId block, batt_text indent) {
    {
        batt_slice_m_batt_lang__checker_StmtId _batt_it_0 = _batt_call_fn_batt_m_batt_lang__checker_IrBody_block(arena, &self->body, block, __FILE__, __LINE__);
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_StmtId id = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Emitter_emit_stmt(arena, self, b, id, indent);
        }
    }
}

static void batt_m_codegen_Emitter_emit_block(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_BlockId block, batt_text indent) {
    _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
    batt_m_codegen_Emitter_emit_stmts(arena, self, b, block, indent);
    _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_value(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ExprId id) {
    return _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, (&self->body)->exprs, id, __FILE__, __LINE__);
}

static bool batt_m_codegen_fn_body_leaves_block(batt_arena *arena, batt_m_batt_lang__checker_IrBody body, batt_m_batt_lang__checker_BlockId block) {
    batt_opt_m_batt_lang__checker_StmtId _batt_m_0 = _batt_slice_last_m_batt_lang__checker_StmtId(_batt_call_fn_batt_m_batt_lang__checker_IrBody_block(arena, &body, block, __FILE__, __LINE__));
    if (!_batt_m_0.ok) {
        return false;
    }
    batt_m_batt_lang__checker_StmtId last = _batt_m_0.value;
    {
        const batt_m_batt_lang__checker_IrStmtNode *_batt_m_1 = &_batt_call_fn_batt_m_batt_lang__checker_IrBody_stmt(arena, &body, last, __FILE__, __LINE__)->node;
        switch (_batt_m_1->tag) {
        case batt_m_batt_lang__checker_IrStmtNode_tag_Return:
        case batt_m_batt_lang__checker_IrStmtNode_tag_Continue: {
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

static void batt_m_codegen_Emitter_emit_if_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_IrIf s, batt_text indent, bool is_else_if) {
    self->cur_pos = pos;
    if (is_else_if) {
        self->cur_indent = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
        batt_m_codegen_EmittedExpr cond = batt_m_codegen_Emitter_emit_value(arena, self, s.cond);
        if (batt_m_util__strbuf_StrBuf_len(arena, self->pre_stmts) > INT64_C(0)) {
            batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("{"));
            batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
            batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, pos.file, pos.line);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("if ("), batt_m_codegen_fn_strip_outer_parens(arena, cond.code), BATT_TEXT(") {") }, 4));
            batt_m_codegen_Emitter_emit_block(arena, self, b, s.then, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("    ") }, 2));
            batt_m_codegen_Emitter_emit_else(arena, self, b, s.other, inner);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            return;
        }
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("if ("), batt_m_codegen_fn_strip_outer_parens(arena, cond.code), BATT_TEXT(") {") }, 3));
    } else {
        self->cur_indent = indent;
        batt_m_codegen_EmittedExpr cond = batt_m_codegen_Emitter_emit_value(arena, self, s.cond);
        batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
        batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, pos.file, pos.line);
        batt_m_util__strbuf_StrBuf_push_text(arena, b, indent);
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("if ("), batt_m_codegen_fn_strip_outer_parens(arena, cond.code), BATT_TEXT(") {") }, 3));
    }
    batt_m_codegen_Emitter_emit_block(arena, self, b, s.then, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
    batt_m_codegen_Emitter_emit_else(arena, self, b, s.other, indent);
}

static void batt_m_codegen_Emitter_emit_else(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_IrElse other, batt_text indent) {
    {
        batt_m_batt_lang__checker_IrElse _batt_m_0 = other;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_IrElse_tag_None: {
            break;
        }
        case batt_m_batt_lang__checker_IrElse_tag_If: {
            batt_m_batt_lang__checker_StmtId id = _batt_m_0.data.If;
            batt_m_batt_lang__checker_IrStmt st = *_batt_call_fn_batt_m_batt_lang__checker_IrBody_stmt(arena, &self->body, id, __FILE__, __LINE__);
            {
                batt_m_batt_lang__checker_IrStmtNode _batt_m_1 = st.node;
                if (_batt_m_1.tag == batt_m_batt_lang__checker_IrStmtNode_tag_If) {
                    batt_m_batt_lang__checker_IrIf s = _batt_m_1.data.If;
                    batt_m_codegen_Emitter_mark_pos(arena, self, b, st.pos);
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("} else ") }, 2));
                    batt_m_codegen_Emitter_emit_if_stmt(arena, self, b, st.pos, s, indent, true);
                    return;
                }
            }
            {
                batt_m_batt_lang__checker_IrStmtNode _batt_m_2 = st.node;
                if (_batt_m_2.tag == batt_m_batt_lang__checker_IrStmtNode_tag_IfLet) {
                    batt_m_batt_lang__checker_IrIfLet s = _batt_m_2.data.IfLet;
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("} else {") }, 2));
                    batt_m_codegen_Emitter_emit_if_let_stmt(arena, self, b, s, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
                }
            }
            break;
        }
        case batt_m_batt_lang__checker_IrElse_tag_Block: {
            batt_m_batt_lang__checker_BlockId block = _batt_m_0.data.Block;
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("} else {") }, 2));
            batt_m_codegen_Emitter_emit_block(arena, self, b, block, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
            break;
        }
        }
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
}

static void batt_m_codegen_Emitter_emit_match_payload_bind(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType et, batt_m_batt_lang__ast_MatchPattern pat, batt_text mvar, bool is_ptr_target, bool is_mut_target, batt_text ind) {
    if (((et.kind != batt_m_batt_lang__checker_TypeKind_TaggedEnum) || batt_text_is_empty(pat.bind_name)) || batt_text_eq(pat.bind_name, BATT_TEXT("_"))) {
        return;
    }
    batt_opt_i64 _batt_or_0 = batt_m_codegen_fn_find_variant_idx(arena, et, pat.item_name);
    int64_t _batt_orv_0 = _batt_or_0.ok ? _batt_or_0.value : INT64_C(0);
    int64_t vidx = _batt_orv_0;
    batt_m_batt_lang__checker_Type raw_pt = _batt_slice_ptr_m_batt_lang__checker_VariantInfo(et.variants, vidx, __FILE__, __LINE__)->payload;
    batt_text acc = BATT_TEXT(".");
    if (is_ptr_target) {
        acc = BATT_TEXT("->");
    }
    if (pat.bind_is_ptr) {
        batt_m_batt_lang__checker_Type bt = _batt_call_fn_batt_m_batt_lang__checker_ptr_type(arena, batt_m_batt_lang__checker_Type_id(arena, &raw_pt), is_mut_target, __FILE__, __LINE__);
        batt_m_util__strbuf_StrBuf_push_text(arena, b, ind);
        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, bt), batt_m_codegen_fn_c_name(arena, pat.bind_name));
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = &"), mvar, acc, BATT_TEXT("data."), batt_m_codegen_fn_c_name(arena, pat.item_name), BATT_TEXT(";") }, 6));
        _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, pat.bind_name, bt, __FILE__, __LINE__);
    } else {
        batt_m_batt_lang__checker_Type bt = raw_pt;
        if (((is_ptr_target && !is_mut_target) && batt_m_batt_lang__checker_Type_is_ref(arena, &bt)) && batt_m_batt_lang__checker_Type_is_mut(arena, &bt)) {
            bt = batt_m_batt_lang__checker_Type_read_only(arena, &bt);
        }
        batt_m_util__strbuf_StrBuf_push_text(arena, b, ind);
        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, bt), batt_m_codegen_fn_c_name(arena, pat.bind_name));
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), mvar, acc, BATT_TEXT("data."), batt_m_codegen_fn_c_name(arena, pat.item_name), BATT_TEXT(";") }, 6));
        _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, pat.bind_name, bt, __FILE__, __LINE__);
    }
}

static void batt_m_codegen_Emitter_emit_if_let_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_IrIfLet il, batt_text indent) {
    batt_m_batt_lang__ast_IfLetStmt s = *il.stmt;
    batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
    self->cur_indent = inner;
    self->cur_pos = s.pos;
    if (s.is_opt) {
        batt_m_codegen_EmittedExpr tr = batt_m_codegen_Emitter_emit_expr(arena, self, s.value);
        batt_text opt_ct = batt_m_codegen_Emitter_register_opt_helper(arena, self, tr.typ);
        batt_text mvar = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_m_"), batt_i64_to_text(arena, self->match_seq) }, 2);
        self->match_seq = batt_add_i64(self->match_seq, INT64_C(1));
        batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, s.pos.file, s.pos.line);
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
        batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
        batt_m_codegen_Emitter_mark_pos(arena, self, b, s.pos);
        batt_m_util__strbuf_StrBuf_push_text(arena, b, inner);
        batt_m_codegen_fn_push_param_decl(arena, b, opt_ct, mvar);
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), tr.code, BATT_TEXT(";") }, 3));
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("if ("), mvar, BATT_TEXT(".ok) {") }, 4));
        batt_text body_ind = batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("    ") }, 2);
        _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
        if (!batt_text_is_empty(s.pattern.bind_name) && !batt_text_eq(s.pattern.bind_name, BATT_TEXT("_"))) {
            batt_m_util__strbuf_StrBuf_push_text(arena, b, body_ind);
            batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, tr.typ), batt_m_codegen_fn_c_name(arena, s.pattern.bind_name));
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), mvar, BATT_TEXT(".value;") }, 3));
            _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, s.pattern.bind_name, tr.typ, __FILE__, __LINE__);
        }
        batt_m_codegen_Emitter_emit_stmts(arena, self, b, il.then, body_ind);
        _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
        batt_m_codegen_Emitter_emit_else(arena, self, b, il.other, inner);
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
        return;
    }
    batt_m_codegen_MatchTarget target = batt_m_codegen_Emitter_emit_match_target(arena, self, s.value);
    bool is_ptr_target = target.is_ptr;
    batt_m_batt_lang__checker_TypeId enum_tid = target.enum_id;
    batt_m_batt_lang__checker_NamedType et = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, enum_tid, __FILE__, __LINE__);
    batt_text mvar = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_m_"), batt_i64_to_text(arena, self->match_seq) }, 2);
    self->match_seq = batt_add_i64(self->match_seq, INT64_C(1));
    batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, s.pos.file, s.pos.line);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
    batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
    batt_m_codegen_Emitter_mark_pos(arena, self, b, s.pos);
    batt_m_util__strbuf_StrBuf_push_text(arena, b, inner);
    if (is_ptr_target) {
        batt_m_batt_lang__checker_Type pt = _batt_call_fn_batt_m_batt_lang__checker_ptr_type(arena, enum_tid, target.is_mut, __FILE__, __LINE__);
        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, pt), mvar);
    } else {
        batt_m_codegen_fn_push_param_decl(arena, b, et.cname, mvar);
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), target.code, BATT_TEXT(";") }, 3));
    batt_m_batt_lang__ast_MatchPattern pat = s.pattern;
    if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
        if (is_ptr_target) {
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("if (*"), mvar, BATT_TEXT(" == "), et.cname, BATT_TEXT("_"), pat.item_name, BATT_TEXT(") {") }, 8));
        } else {
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("if ("), mvar, BATT_TEXT(" == "), et.cname, BATT_TEXT("_"), pat.item_name, BATT_TEXT(") {") }, 8));
        }
    } else {
        if (is_ptr_target) {
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("if ("), mvar, BATT_TEXT("->tag == "), et.cname, BATT_TEXT("_tag_"), pat.item_name, BATT_TEXT(") {") }, 8));
        } else {
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("if ("), mvar, BATT_TEXT(".tag == "), et.cname, BATT_TEXT("_tag_"), pat.item_name, BATT_TEXT(") {") }, 8));
        }
    }
    batt_text body_ind = batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("    ") }, 2);
    _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
    batt_m_codegen_Emitter_emit_match_payload_bind(arena, self, b, et, pat, mvar, is_ptr_target, target.is_mut, body_ind);
    batt_m_codegen_Emitter_emit_stmts(arena, self, b, il.then, body_ind);
    _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
    batt_m_codegen_Emitter_emit_else(arena, self, b, il.other, inner);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_lvalue_expr(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *e) {
    int64_t n = INT64_C(0);
    const batt_m_batt_lang__ast_Expr *base = e;
    while (true) {
        batt_opt_ptr_m_batt_lang__ast_Expr _batt_m_0 = batt_m_batt_lang__ast_field_owner(arena, base);
        if (!_batt_m_0.ok) {
            break;
        }
        const batt_m_batt_lang__ast_Expr *x = _batt_m_0.value;
        {
            const batt_m_batt_lang__ast_Expr *_batt_m_1 = x;
            if (_batt_m_1->tag == batt_m_batt_lang__ast_Expr_tag_Index) {
                break;
            }
        }
        base = x;
        n = batt_add_i64(n, INT64_C(1));
    }
    batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_lvalue_base(arena, self, base);
    while (n > INT64_C(0)) {
        n = batt_sub_i64(n, INT64_C(1));
        const batt_m_batt_lang__ast_Expr *f = e;
        {
            int64_t _batt_e_2 = n;
            for (int64_t _batt_i_2 = INT64_C(0); _batt_i_2 < _batt_e_2; _batt_i_2++) {
                batt_opt_ptr_m_batt_lang__ast_Expr _batt_or_3 = batt_m_batt_lang__ast_field_owner(arena, f);
                const batt_m_batt_lang__ast_Expr *_batt_orv_3 = _batt_or_3.ok ? _batt_or_3.value : f;
                f = _batt_orv_3;
            }
        }
        {
            const batt_m_batt_lang__ast_Expr *_batt_m_4 = f;
            if (_batt_m_4->tag == batt_m_batt_lang__ast_Expr_tag_Selector) {
                batt_m_batt_lang__ast_SelectorExpr sel = _batt_m_4->data.Selector;
                batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &r.typ), __FILE__, __LINE__);
                batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__);
                batt_opt_i64 _batt_or_5 = batt_m_codegen_fn_find_field_idx(arena, nt, sel.name);
                int64_t _batt_orv_5 = _batt_or_5.ok ? _batt_or_5.value : INT64_C(0);
                int64_t fidx = _batt_orv_5;
                r = batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ r.code, BATT_TEXT("."), batt_m_codegen_fn_c_name(arena, sel.name) }, 3), _batt_slice_ptr_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__)->typ);
            }
        }
    }
    return r;
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_lvalue_base(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *e) {
    {
        const batt_m_batt_lang__ast_Expr *_batt_m_0 = e;
        switch (_batt_m_0->tag) {
        case batt_m_batt_lang__ast_Expr_tag_Selector: {
            batt_m_batt_lang__ast_SelectorExpr sel = _batt_m_0->data.Selector;
            if (sel.arrow) {
                batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, sel.x);
                batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &xr.typ), __FILE__, __LINE__);
                batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__);
                batt_opt_i64 _batt_or_1 = batt_m_codegen_fn_find_field_idx(arena, nt, sel.name);
                int64_t _batt_orv_1 = _batt_or_1.ok ? _batt_or_1.value : INT64_C(0);
                int64_t fidx = _batt_orv_1;
                return batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ xr.code, BATT_TEXT("->"), batt_m_codegen_fn_c_name(arena, sel.name) }, 3), _batt_slice_ptr_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__)->typ);
            }
            {
                const batt_m_batt_lang__ast_Expr *_batt_m_2 = sel.x;
                if (_batt_m_2->tag == batt_m_batt_lang__ast_Expr_tag_Index) {
                    batt_m_batt_lang__ast_IndexExpr ix = _batt_m_2->data.Index;
                    batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, ix.x);
                    batt_m_codegen_EmittedExpr ir = batt_m_codegen_Emitter_emit_expr_expected(arena, self, ix.index, (batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Of, .data = { .Of = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_i64_id(arena), __FILE__, __LINE__) } });
                    batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_MUT_SLICE_PTR"), batt_m_batt_lang__checker_Type_id(arena, &xr.typ));
                    batt_text sk = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &xr.typ), __FILE__, __LINE__)->slice_key;
                    batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &xr.typ), __FILE__, __LINE__);
                    batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__);
                    batt_opt_i64 _batt_or_3 = batt_m_codegen_fn_find_field_idx(arena, nt, sel.name);
                    int64_t _batt_orv_3 = _batt_or_3.ok ? _batt_or_3.value : INT64_C(0);
                    int64_t fidx = _batt_orv_3;
                    return batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_mut_slice_ptr_"), sk, BATT_TEXT("("), xr.code, BATT_TEXT(", "), ir.code, BATT_TEXT(", __FILE__, __LINE__)->"), batt_m_codegen_fn_c_name(arena, sel.name) }, 8), _batt_slice_ptr_m_batt_lang__checker_FieldInfo(nt.fields, fidx, __FILE__, __LINE__)->typ);
                }
            }
            return batt_m_codegen_Emitter_emit_expr(arena, self, e);
        }
        case batt_m_batt_lang__ast_Expr_tag_Index: {
            batt_m_batt_lang__ast_IndexExpr ix = _batt_m_0->data.Index;
            batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, ix.x);
            batt_m_codegen_EmittedExpr ir = batt_m_codegen_Emitter_emit_expr_expected(arena, self, ix.index, (batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Of, .data = { .Of = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_i64_id(arena), __FILE__, __LINE__) } });
            batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_MUT_SLICE_PTR"), batt_m_batt_lang__checker_Type_id(arena, &xr.typ));
            batt_text sk = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &xr.typ), __FILE__, __LINE__)->slice_key;
            return batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*_batt_mut_slice_ptr_"), sk, BATT_TEXT("("), xr.code, BATT_TEXT(", "), ir.code, BATT_TEXT(", __FILE__, __LINE__)") }, 7), _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &xr.typ), __FILE__, __LINE__));
        }
        case batt_m_batt_lang__ast_Expr_tag_Paren: {
            batt_m_batt_lang__ast_ParenExpr p = _batt_m_0->data.Paren;
            batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_lvalue_expr(arena, self, p.expr);
            return batt_m_codegen_fn_eexpr(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), r.code, BATT_TEXT(")") }, 3), r.typ);
        }
        default: {
            return batt_m_codegen_Emitter_emit_expr(arena, self, e);
        }
        }
    }
}

static bool batt_m_codegen_fn_has_loop_break(batt_arena *arena, batt_m_batt_lang__checker_IrBody body, batt_m_batt_lang__checker_BlockId block) {
    {
        batt_slice_m_batt_lang__checker_StmtId _batt_it_0 = _batt_call_fn_batt_m_batt_lang__checker_IrBody_block(arena, &body, block, __FILE__, __LINE__);
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_StmtId id = _batt_it_0->ptr[_batt_i_0];
            if (batt_m_codegen_fn_stmt_has_loop_break(arena, body, id)) {
                return true;
            }
        }
    }
    return false;
}

static bool batt_m_codegen_fn_any_loop_break(batt_arena *arena, batt_m_batt_lang__checker_IrBody body, batt_slice_m_batt_lang__checker_BlockId blocks) {
    {
        batt_slice_m_batt_lang__checker_BlockId _batt_it_0 = blocks;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_BlockId block = _batt_it_0->ptr[_batt_i_0];
            if (batt_m_codegen_fn_has_loop_break(arena, body, block)) {
                return true;
            }
        }
    }
    return false;
}

static bool batt_m_codegen_fn_else_has_loop_break(batt_arena *arena, batt_m_batt_lang__checker_IrBody body, batt_m_batt_lang__checker_IrElse other) {
    {
        batt_m_batt_lang__checker_IrElse _batt_m_0 = other;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_IrElse_tag_None: {
            return false;
        }
        case batt_m_batt_lang__checker_IrElse_tag_If: {
            batt_m_batt_lang__checker_StmtId id = _batt_m_0.data.If;
            return batt_m_codegen_fn_stmt_has_loop_break(arena, body, id);
        }
        case batt_m_batt_lang__checker_IrElse_tag_Block: {
            batt_m_batt_lang__checker_BlockId block = _batt_m_0.data.Block;
            return batt_m_codegen_fn_has_loop_break(arena, body, block);
        }
        }
    }
}

static bool batt_m_codegen_fn_stmt_has_loop_break(batt_arena *arena, batt_m_batt_lang__checker_IrBody body, batt_m_batt_lang__checker_StmtId id) {
    {
        const batt_m_batt_lang__checker_IrStmtNode *_batt_m_0 = &_batt_call_fn_batt_m_batt_lang__checker_IrBody_stmt(arena, &body, id, __FILE__, __LINE__)->node;
        switch (_batt_m_0->tag) {
        case batt_m_batt_lang__checker_IrStmtNode_tag_Break: {
            return true;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_If: {
            batt_m_batt_lang__checker_IrIf s = _batt_m_0->data.If;
            return (batt_m_codegen_fn_has_loop_break(arena, body, s.then) || batt_m_codegen_fn_else_has_loop_break(arena, body, s.other));
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_IfLet: {
            batt_m_batt_lang__checker_IrIfLet s = _batt_m_0->data.IfLet;
            return (batt_m_codegen_fn_has_loop_break(arena, body, s.then) || batt_m_codegen_fn_else_has_loop_break(arena, body, s.other));
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_LetElse: {
            batt_m_batt_lang__checker_IrLetElse s = _batt_m_0->data.LetElse;
            return batt_m_codegen_fn_any_loop_break(arena, body, s.blocks);
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Match: {
            batt_m_batt_lang__checker_IrMatch s = _batt_m_0->data.Match;
            return batt_m_codegen_fn_any_loop_break(arena, body, s.arms);
        }
        default: {
            return false;
        }
        }
    }
}

static batt_opt_i64 batt_m_codegen_fn_find_enum_val_idx(batt_arena *, batt_m_batt_lang__checker_NamedType nt, batt_text name) {
    {
        batt_slice_m_batt_lang__checker_EnumValueInfo _batt_it_0 = nt.enum_values;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_EnumValueInfo ev = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(ev.name, name)) {
                return (batt_opt_i64){ .ok = true, .value = i };
            }
        }
    }
    return (batt_opt_i64){ .ok = false };
}

static void batt_m_codegen_Emitter_emit_return_val(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__diag_Pos pos, batt_text val_code, batt_text indent) {
    bool has_ens = false;
    batt_m_batt_lang__checker_Type ret_t = self->cur_ret_type;
    if (!self->in_anon_fn && !batt_m_batt_lang__checker_FuncId_is_none(arena, &self->cur_func_id)) {
        batt_m_batt_lang__checker_FuncInfo fi = *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, self->cur_func_id, __FILE__, __LINE__);
        has_ens = batt_m_codegen_fn_func_has_ensures(arena, self->prog, fi);
        ret_t = fi.sig.return_type;
    }
    bool needs_tmp = ((self->in_arena_fn || batt_m_codegen_fn_is_refined_type(arena, (&self->prog)->types, ret_t)) || has_ens);
    if (needs_tmp) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
        batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
        batt_m_codegen_Emitter_mark_pos(arena, self, b, pos);
        batt_m_util__strbuf_StrBuf_push_text(arena, b, inner);
        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, ret_t), BATT_TEXT("_batt_result"));
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), batt_m_codegen_Emitter_returned(arena, self, ret_t, batt_m_codegen_fn_indent_continuation(arena, val_code, BATT_TEXT("    "))), BATT_TEXT(";") }, 3));
        batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, pos, ret_t, BATT_TEXT("_batt_result"), inner);
        if (has_ens) {
            batt_m_codegen_Emitter_emit_func_contracts(arena, self, b, *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, self->cur_func_id, __FILE__, __LINE__), true, false, inner);
        }
        batt_m_codegen_Emitter_emit_arena_leave(arena, self, b, inner);
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("return _batt_result;") }, 2));
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
    } else {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("return "), val_code, BATT_TEXT(";") }, 4));
    }
}

static batt_m_codegen_MatchTarget batt_m_codegen_Emitter_emit_match_target(batt_arena *arena, batt_m_codegen_Emitter *self, const batt_m_batt_lang__ast_Expr *x) {
    if (batt_m_codegen_fn_is_arena_place_expr(arena, x)) {
        batt_m_codegen_EmittedPlace pl = batt_m_codegen_Emitter_emit_arena_place_ptr(arena, self, x);
        return (batt_m_codegen_MatchTarget){
            .enum_id = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &pl.typ), __FILE__, __LINE__),
            .code = pl.ptr_code,
            .is_ptr = true,
            .is_mut = pl.is_mut,
        };
    }
    batt_m_codegen_EmittedExpr r = batt_m_codegen_Emitter_emit_expr(arena, self, x);
    return (batt_m_codegen_MatchTarget){
        .enum_id = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &r.typ), __FILE__, __LINE__),
        .code = r.code,
        .is_ptr = false,
        .is_mut = false,
    };
}

static void batt_m_codegen_Emitter_emit_propagate_variant(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__diag_Pos pos, batt_text mvar, bool is_ptr_target, batt_m_batt_lang__checker_TypeId enum_tid, batt_m_batt_lang__checker_NamedType et, batt_m_batt_lang__checker_TypeId ret_enum_tid, batt_m_batt_lang__checker_NamedType ret_et, int64_t idx, batt_text indent) {
    if (batt_m_batt_lang__checker_TypeId_eq(arena, &enum_tid, ret_enum_tid)) {
        if (is_ptr_target) {
            batt_m_codegen_Emitter_emit_return_val(arena, self, b, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*"), mvar }, 2), indent);
        } else {
            batt_m_codegen_Emitter_emit_return_val(arena, self, b, pos, mvar, indent);
        }
        return;
    }
    if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
        batt_text ev_name = _batt_slice_ptr_m_batt_lang__checker_EnumValueInfo(et.enum_values, idx, __FILE__, __LINE__)->name;
        batt_m_codegen_Emitter_emit_return_val(arena, self, b, pos, batt_text_join(arena, (const batt_text[]){ ret_et.cname, BATT_TEXT("_"), ev_name }, 3), indent);
        return;
    }
    batt_m_batt_lang__checker_VariantInfo vi = _batt_slice_get_m_batt_lang__checker_VariantInfo(et.variants, idx, __FILE__, __LINE__);
    if (vi.has_payload) {
        batt_opt_i64 _batt_or_0 = batt_m_codegen_fn_find_variant_idx(arena, ret_et, vi.name);
        int64_t _batt_orv_0 = _batt_or_0.ok ? _batt_or_0.value : INT64_C(0);
        int64_t rvidx = _batt_orv_0;
        batt_m_batt_lang__checker_VariantInfo rvi = _batt_slice_get_m_batt_lang__checker_VariantInfo(ret_et.variants, rvidx, __FILE__, __LINE__);
        batt_text acc = BATT_TEXT(".");
        if (is_ptr_target) {
            acc = BATT_TEXT("->");
        }
        batt_text raw_payload = batt_text_join(arena, (const batt_text[]){ mvar, acc, BATT_TEXT("data."), batt_m_codegen_fn_c_name(arena, vi.name) }, 4);
        if (batt_m_codegen_fn_is_refined_type(arena, (&self->prog)->types, rvi.payload) && !batt_m_batt_lang__checker_TypeId_eq(arena, (const batt_m_batt_lang__checker_TypeId[1]){ batt_m_batt_lang__checker_Type_id(arena, &vi.payload) }, batt_m_batt_lang__checker_Type_id(arena, &rvi.payload))) {
            batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, pos, rvi.payload, raw_payload, indent);
        }
        batt_text payload_code = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, raw_payload, vi.payload, rvi.payload);
        batt_text val_code = batt_m_codegen_Emitter_variant_lit(arena, self, ret_et.cname, vi.name, payload_code);
        batt_m_codegen_Emitter_emit_return_val(arena, self, b, pos, val_code, indent);
    } else {
        batt_text val_code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), ret_et.cname, BATT_TEXT("){ .tag = "), ret_et.cname, BATT_TEXT("_tag_"), vi.name, BATT_TEXT(" }") }, 7);
        batt_m_codegen_Emitter_emit_return_val(arena, self, b, pos, val_code, indent);
    }
}

static void batt_m_codegen_Emitter_emit_opt_let_else_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_IrLetElse le, batt_text indent) {
    batt_m_batt_lang__ast_LetElseStmt s = *le.stmt;
    batt_m_batt_lang__checker_Expected exp = batt_m_codegen_Emitter_expected_by(arena, self, s.opt_typ);
    batt_m_codegen_EmittedExpr tr = batt_m_codegen_Emitter_emit_expr_expected(arena, self, s.value, exp);
    batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
    batt_m_batt_lang__checker_Type final_t = batt_m_batt_lang__checker_Expected_or_else(arena, &exp, tr.typ);
    batt_text opt_ct = batt_m_codegen_Emitter_register_opt_helper(arena, self, tr.typ);
    batt_text mvar = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_m_"), batt_i64_to_text(arena, self->match_seq) }, 2);
    self->match_seq = batt_add_i64(self->match_seq, INT64_C(1));
    batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, s.pos.file, s.pos.line);
    batt_m_util__strbuf_StrBuf_push_text(arena, b, indent);
    batt_m_codegen_fn_push_param_decl(arena, b, opt_ct, mvar);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), tr.code, BATT_TEXT(";") }, 3));
    batt_text arm_ind = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("if (!"), mvar, BATT_TEXT(".ok) {") }, 4));
    if (s.propagate) {
        batt_text ret_opt_ct = batt_m_codegen_Emitter_register_opt_helper(arena, self, self->cur_ret_type);
        batt_m_codegen_Emitter_emit_arena_leave(arena, self, b, arm_ind);
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("return ("), ret_opt_ct, BATT_TEXT("){ .ok = false };") }, 4));
    } else {
        batt_m_codegen_Emitter_emit_block(arena, self, b, _batt_slice_get_m_batt_lang__checker_BlockId(le.blocks, INT64_C(0), __FILE__, __LINE__), arm_ind);
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
    batt_text raw_val = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, batt_text_join(arena, (const batt_text[]){ mvar, BATT_TEXT(".value") }, 2), tr.typ, final_t);
    if (batt_text_eq(s.pattern.bind_name, BATT_TEXT("_"))) {
        if (batt_m_codegen_fn_is_refined_type(arena, (&self->prog)->types, final_t)) {
            batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, s.pos, final_t, raw_val, indent);
        }
    } else {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, indent);
        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, final_t), batt_m_codegen_fn_c_name(arena, s.pattern.bind_name));
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), raw_val, BATT_TEXT(";") }, 3));
        batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, s.pos, final_t, batt_m_codegen_fn_c_name(arena, s.pattern.bind_name), indent);
        _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, s.pattern.bind_name, final_t, __FILE__, __LINE__);
    }
}

static void batt_m_codegen_Emitter_emit_opt_return_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__diag_Pos pos, batt_m_codegen_EmittedExpr vr, batt_m_batt_lang__checker_Type ret_t, bool has_ens, batt_text indent) {
    batt_text opt_ct = batt_m_codegen_Emitter_register_opt_helper(arena, self, ret_t);
    if (vr.is_opt) {
        batt_text vr_opt_ct = batt_m_codegen_Emitter_register_opt_helper(arena, self, vr.typ);
        bool same_opt = batt_text_eq(vr_opt_ct, opt_ct);
        bool needs_tmp = (((!same_opt || self->in_arena_fn) || batt_m_codegen_fn_is_refined_type(arena, (&self->prog)->types, ret_t)) || has_ens);
        if (needs_tmp) {
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
            batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
            batt_m_codegen_Emitter_mark_pos(arena, self, b, pos);
            batt_m_util__strbuf_StrBuf_push_text(arena, b, inner);
            batt_m_codegen_fn_push_param_decl(arena, b, vr_opt_ct, BATT_TEXT("_batt_opt"));
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), vr.code, BATT_TEXT(";") }, 3));
            batt_text returned = batt_m_codegen_Emitter_returned(arena, self, vr.typ, BATT_TEXT("_batt_opt.value"));
            if (!batt_text_eq(returned, BATT_TEXT("_batt_opt.value"))) {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("if (_batt_opt.ok) { _batt_opt.value = "), returned, BATT_TEXT("; }") }, 4));
            }
            if (batt_m_codegen_fn_is_refined_type(arena, (&self->prog)->types, ret_t) || has_ens) {
                batt_m_util__strbuf_StrBuf *chk_b = batt_m_util__strbuf_make(arena);
                batt_text sub = batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("    ") }, 2);
                if (batt_m_codegen_fn_is_refined_type(arena, (&self->prog)->types, ret_t)) {
                    batt_text rkey = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &ret_t), __FILE__, __LINE__)->slice_key;
                    batt_m_codegen_fn_push_line_directive(arena, chk_b, self->emit_lines, pos.file, pos.line);
                    batt_m_util__strbuf_StrBuf_push_line(arena, chk_b, batt_text_join(arena, (const batt_text[]){ sub, BATT_TEXT("_BATT_CONTRACT(_batt_pred_"), rkey, BATT_TEXT("(arena, _batt_result), \"refinement failed: "), rkey, BATT_TEXT("\");") }, 6));
                }
                if (has_ens) {
                    self->in_no_contracts_guard = true;
                    batt_m_codegen_Emitter_emit_func_contracts(arena, self, chk_b, *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, self->cur_func_id, __FILE__, __LINE__), true, false, sub);
                    self->in_no_contracts_guard = false;
                }
                batt_text chk_str = batt_m_util__strbuf_StrBuf_to_text(arena, chk_b);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("if (_batt_opt.ok) {") }, 2));
                if (batt_m_codegen_fn_uses_c_ident(arena, chk_str, BATT_TEXT("_batt_result"))) {
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, sub);
                    batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, ret_t), BATT_TEXT("_batt_result"));
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), batt_m_codegen_Emitter_adapt_slice_ro(arena, self, BATT_TEXT("_batt_opt.value"), vr.typ, ret_t), BATT_TEXT(";") }, 3));
                }
                batt_m_util__strbuf_StrBuf_push_text(arena, b, chk_str);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
                batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
            }
            batt_m_codegen_Emitter_emit_arena_leave(arena, self, b, inner);
            if (same_opt) {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("return _batt_opt;") }, 2));
            } else {
                batt_text av = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, BATT_TEXT("_batt_opt.value"), vr.typ, ret_t);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("return _batt_opt.ok ? ("), opt_ct, BATT_TEXT("){ .ok = true, .value = "), av, BATT_TEXT(" } : ("), opt_ct, BATT_TEXT("){ .ok = false };") }, 8));
            }
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
        } else {
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("return "), vr.code, BATT_TEXT(";") }, 4));
        }
        return;
    }
    batt_text val_code = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, vr.code, vr.typ, ret_t);
    bool needs_tmp = ((self->in_arena_fn || batt_m_codegen_fn_is_refined_type(arena, (&self->prog)->types, ret_t)) || has_ens);
    if (needs_tmp) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
        batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
        batt_m_codegen_Emitter_mark_pos(arena, self, b, pos);
        batt_m_util__strbuf_StrBuf_push_text(arena, b, inner);
        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, ret_t), BATT_TEXT("_batt_result"));
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), batt_m_codegen_Emitter_returned(arena, self, ret_t, batt_m_codegen_fn_indent_continuation(arena, val_code, BATT_TEXT("    "))), BATT_TEXT(";") }, 3));
        batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, pos, ret_t, BATT_TEXT("_batt_result"), inner);
        if (has_ens) {
            batt_m_codegen_Emitter_emit_func_contracts(arena, self, b, *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, self->cur_func_id, __FILE__, __LINE__), true, false, inner);
        }
        batt_m_codegen_Emitter_emit_arena_leave(arena, self, b, inner);
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("return ("), opt_ct, BATT_TEXT("){ .ok = true, .value = _batt_result };") }, 4));
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
    } else {
        if (batt_text_contains(val_code, BATT_TEXT("\n"))) {
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("return ("), opt_ct, BATT_TEXT("){") }, 4));
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    .ok = true,") }, 2));
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    .value = "), batt_m_codegen_fn_indent_continuation(arena, val_code, BATT_TEXT("    ")), BATT_TEXT(",") }, 4));
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("};") }, 2));
        } else {
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("return ("), opt_ct, BATT_TEXT("){ .ok = true, .value = "), val_code, BATT_TEXT(" };") }, 6));
        }
    }
}

static batt_text batt_m_codegen_fn_slice_acc(batt_arena *, bool is_slice) {
    if (is_slice) {
        return BATT_TEXT("->");
    }
    return BATT_TEXT(".");
}

static batt_text batt_m_codegen_Emitter_add_local(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_LocalId id) {
    batt_m_batt_lang__checker_IrLocal l = *_batt_call_fn_batt_m_batt_lang__checker_IrBody_local(arena, &self->body, id, __FILE__, __LINE__);
    _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, l.name, l.typ, __FILE__, __LINE__);
    return batt_m_codegen_fn_c_name(arena, l.name);
}

static void batt_m_codegen_Emitter_emit_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_StmtId id, batt_text indent) {
    batt_m_batt_lang__checker_IrStmtNode node = _batt_call_fn_batt_m_batt_lang__checker_IrBody_stmt(arena, &self->body, id, __FILE__, __LINE__)->node;
    batt_m_util__diag_Pos pos = _batt_call_fn_batt_m_batt_lang__checker_IrBody_stmt(arena, &self->body, id, __FILE__, __LINE__)->pos;
    self->cur_indent = indent;
    self->cur_pos = pos;
    {
        batt_m_batt_lang__checker_IrStmtNode _batt_m_0 = node;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_IrStmtNode_tag_Let: {
            batt_m_batt_lang__checker_IrLet s = _batt_m_0.data.Let;
            batt_m_codegen_EmittedExpr val = batt_m_codegen_Emitter_emit_value(arena, self, s.value);
            batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
            batt_m_batt_lang__checker_Type final_t = s.typ;
            batt_text code = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, val.code, val.typ, final_t);
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, pos.file, pos.line);
            if (batt_m_batt_lang__checker_LocalId_is_none(arena, &s.local)) {
                if (batt_m_codegen_fn_is_refined_type(arena, (&self->prog)->types, final_t)) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
                    batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
                    batt_m_codegen_Emitter_mark_pos(arena, self, b, pos);
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, inner);
                    batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, final_t), BATT_TEXT("_batt_discard"));
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), code, BATT_TEXT(";") }, 3));
                    batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, pos, final_t, BATT_TEXT("_batt_discard"), inner);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
                } else {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, code, BATT_TEXT(";") }, 3));
                }
            } else {
                batt_text name = _batt_call_fn_batt_m_batt_lang__checker_IrBody_local(arena, &self->body, s.local, __FILE__, __LINE__)->name;
                batt_m_util__strbuf_StrBuf_push_text(arena, b, indent);
                batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, final_t), batt_m_codegen_fn_c_name(arena, name));
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), code, BATT_TEXT(";") }, 3));
                batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, pos, final_t, batt_m_codegen_fn_c_name(arena, name), indent);
                _batt_call_fn_batt_m_codegen_Emitter_add_var(arena, self, name, final_t, __FILE__, __LINE__);
            }
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Assign: {
            const batt_m_batt_lang__ast_AssignStmt *a = _batt_m_0.data.Assign;
            batt_m_batt_lang__ast_AssignStmt s = *a;
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, s.pos.file, s.pos.line);
            {
                batt_m_batt_lang__ast_AssignTarget _batt_m_1 = s.target;
                switch (_batt_m_1.tag) {
                case batt_m_batt_lang__ast_AssignTarget_tag_PtrField: {
                    batt_m_batt_lang__ast_PtrFieldTarget pf = _batt_m_1.data.PtrField;
                    batt_m_batt_lang__checker_FuncInfo fi = *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, self->cur_func_id, __FILE__, __LINE__);
                    batt_m_batt_lang__checker_Type pt = ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void });
                    if (batt_text_eq(pf.ptr_name, BATT_TEXT("self"))) {
                        pt = _batt_call_fn_batt_m_batt_lang__checker_ptr_type(arena, fi.recv_type_id, fi.recv_mutate, __FILE__, __LINE__);
                    } else {
                        batt_opt_m_batt_lang__checker_VarId _batt_or_2 = batt_m_codegen_Emitter_lookup_var(arena, self, pf.ptr_name);
                        batt_m_batt_lang__checker_VarId _batt_orv_2 = _batt_or_2.ok ? _batt_or_2.value : (batt_m_batt_lang__checker_VarId){ .index = INT64_C(0) };
                        batt_m_batt_lang__checker_VarId vi = _batt_orv_2;
                        pt = _batt_call_fn_batt_m_codegen_Emitter_var_at(arena, self, vi, __FILE__, __LINE__)->typ;
                    }
                    batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &pt), __FILE__, __LINE__);
                    batt_opt_i64 _batt_or_3 = batt_m_codegen_fn_find_field_idx(arena, *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__), pf.field_name);
                    int64_t _batt_orv_3 = _batt_or_3.ok ? _batt_or_3.value : INT64_C(0);
                    int64_t fidx = _batt_orv_3;
                    batt_m_batt_lang__checker_Type ft = _batt_slice_ptr_m_batt_lang__checker_FieldInfo(_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__)->fields, fidx, __FILE__, __LINE__)->typ;
                    {
                        batt_m_batt_lang__ast_OptExpr _batt_m_4 = pf.index;
                        switch (_batt_m_4.tag) {
                        case batt_m_batt_lang__ast_OptExpr_tag_Some: {
                            const batt_m_batt_lang__ast_Expr *idx_e = _batt_m_4.data.Some;
                            batt_m_codegen_EmittedExpr idx_r = batt_m_codegen_Emitter_emit_expr(arena, self, idx_e);
                            batt_m_batt_lang__checker_Type elem_t = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &ft), __FILE__, __LINE__);
                            batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, s.value, elem_t);
                            batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
                            batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_MUT_SLICE_SET"), batt_m_batt_lang__checker_Type_id(arena, &ft));
                            batt_text sk = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &ft), __FILE__, __LINE__)->slice_key;
                            if (batt_m_codegen_fn_is_refined_type(arena, (&self->prog)->types, elem_t)) {
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
                                batt_m_codegen_Emitter_mark_pos(arena, self, b, s.pos);
                                batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
                                batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, elem_t), BATT_TEXT("_batt_v"));
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 3));
                                batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, s.pos, elem_t, BATT_TEXT("_batt_v"), batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
                                batt_m_codegen_Emitter_mark_pos(arena, self, b, s.pos);
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    _batt_mut_slice_set_"), sk, BATT_TEXT("("), batt_m_codegen_fn_c_name(arena, pf.ptr_name), BATT_TEXT("->"), batt_m_codegen_fn_c_name(arena, pf.field_name), BATT_TEXT(", "), idx_r.code, BATT_TEXT(", _batt_v, __FILE__, __LINE__);") }, 10));
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
                            } else {
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_batt_mut_slice_set_"), sk, BATT_TEXT("("), batt_m_codegen_fn_c_name(arena, pf.ptr_name), BATT_TEXT("->"), batt_m_codegen_fn_c_name(arena, pf.field_name), BATT_TEXT(", "), idx_r.code, BATT_TEXT(", "), val_code, BATT_TEXT(", __FILE__, __LINE__);") }, 12));
                            }
                            break;
                        }
                        case batt_m_batt_lang__ast_OptExpr_tag_None: {
                            batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, s.value, ft);
                            batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
                            batt_text lhs = batt_text_join(arena, (const batt_text[]){ batt_m_codegen_fn_c_name(arena, pf.ptr_name), BATT_TEXT("->"), batt_m_codegen_fn_c_name(arena, pf.field_name) }, 3);
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, lhs, BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 5));
                            batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, s.pos, ft, lhs, indent);
                            break;
                        }
                        }
                    }
                    break;
                }
                case batt_m_batt_lang__ast_AssignTarget_tag_Index: {
                    batt_m_batt_lang__ast_IndexTarget ix = _batt_m_1.data.Index;
                    batt_opt_m_batt_lang__checker_VarId _batt_or_5 = batt_m_codegen_Emitter_lookup_var(arena, self, ix.name);
                    batt_m_batt_lang__checker_VarId _batt_orv_5 = _batt_or_5.ok ? _batt_or_5.value : (batt_m_batt_lang__checker_VarId){ .index = INT64_C(0) };
                    batt_m_batt_lang__checker_VarId vi = _batt_orv_5;
                    batt_m_batt_lang__checker_Type st = _batt_call_fn_batt_m_codegen_Emitter_var_at(arena, self, vi, __FILE__, __LINE__)->typ;
                    batt_m_batt_lang__checker_Type elem_t = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &st), __FILE__, __LINE__);
                    batt_m_codegen_EmittedExpr idx_r = batt_m_codegen_Emitter_emit_expr(arena, self, ix.index);
                    batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, s.value, elem_t);
                    batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
                    batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_MUT_SLICE_SET"), batt_m_batt_lang__checker_Type_id(arena, &st));
                    batt_text sk = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &st), __FILE__, __LINE__)->slice_key;
                    if (batt_m_codegen_fn_is_refined_type(arena, (&self->prog)->types, elem_t)) {
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
                        batt_m_codegen_Emitter_mark_pos(arena, self, b, s.pos);
                        batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
                        batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, elem_t), BATT_TEXT("_batt_v"));
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 3));
                        batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, s.pos, elem_t, BATT_TEXT("_batt_v"), batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
                        batt_m_codegen_Emitter_mark_pos(arena, self, b, s.pos);
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    _batt_mut_slice_set_"), sk, BATT_TEXT("("), batt_m_codegen_fn_c_name(arena, ix.name), BATT_TEXT(", "), idx_r.code, BATT_TEXT(", _batt_v, __FILE__, __LINE__);") }, 8));
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
                    } else {
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_batt_mut_slice_set_"), sk, BATT_TEXT("("), batt_m_codegen_fn_c_name(arena, ix.name), BATT_TEXT(", "), idx_r.code, BATT_TEXT(", "), val_code, BATT_TEXT(", __FILE__, __LINE__);") }, 10));
                    }
                    break;
                }
                case batt_m_batt_lang__ast_AssignTarget_tag_Deref: {
                    const batt_m_batt_lang__ast_Expr *de = _batt_m_1.data.Deref;
                    batt_m_codegen_EmittedExpr dr = batt_m_codegen_Emitter_emit_expr(arena, self, de);
                    batt_m_batt_lang__checker_Type target_t = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &dr.typ), __FILE__, __LINE__);
                    batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, s.value, target_t);
                    batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
                    batt_text lhs = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*("), dr.code, BATT_TEXT(")") }, 3);
                    {
                        const batt_m_batt_lang__ast_Expr *_batt_m_6 = de;
                        switch (_batt_m_6->tag) {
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
                    batt_slice_text parts = _batt_m_1.data.Var;
                    batt_opt_m_batt_lang__checker_VarId _batt_or_7 = batt_m_codegen_Emitter_lookup_var(arena, self, _batt_slice_get_text(parts, INT64_C(0), __FILE__, __LINE__));
                    batt_m_batt_lang__checker_VarId _batt_orv_7 = _batt_or_7.ok ? _batt_or_7.value : (batt_m_batt_lang__checker_VarId){ .index = INT64_C(0) };
                    batt_m_batt_lang__checker_VarId vi = _batt_orv_7;
                    batt_m_batt_lang__checker_Type cur_t = _batt_call_fn_batt_m_codegen_Emitter_var_at(arena, self, vi, __FILE__, __LINE__)->typ;
                    batt_m_util__strbuf_StrBuf *lhs_b = batt_m_util__strbuf_make(arena);
                    batt_m_util__strbuf_StrBuf_push_text(arena, lhs_b, batt_m_codegen_fn_c_name(arena, _batt_slice_get_text(parts, INT64_C(0), __FILE__, __LINE__)));
                    {
                        int64_t _batt_e_8 = (int64_t)parts->len;
                        for (int64_t pi = INT64_C(1); pi < _batt_e_8; pi++) {
                            batt_m_batt_lang__checker_TypeId u = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &cur_t), __FILE__, __LINE__);
                            batt_opt_i64 _batt_or_9 = batt_m_codegen_fn_find_field_idx(arena, *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__), _batt_slice_get_text(parts, pi, __FILE__, __LINE__));
                            int64_t _batt_orv_9 = _batt_or_9.ok ? _batt_or_9.value : INT64_C(0);
                            int64_t fidx = _batt_orv_9;
                            cur_t = _batt_slice_ptr_m_batt_lang__checker_FieldInfo(_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, u, __FILE__, __LINE__)->fields, fidx, __FILE__, __LINE__)->typ;
                            batt_m_util__strbuf_StrBuf_push_text(arena, lhs_b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("."), batt_m_codegen_fn_c_name(arena, _batt_slice_get_text(parts, pi, __FILE__, __LINE__)) }, 2));
                        }
                    }
                    batt_text lhs = batt_m_util__strbuf_StrBuf_to_text(arena, lhs_b);
                    batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, s.value, cur_t);
                    batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, lhs, BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 5));
                    batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, s.pos, cur_t, lhs, indent);
                    break;
                }
                case batt_m_batt_lang__ast_AssignTarget_tag_Chain: {
                    const batt_m_batt_lang__ast_Expr *lhs_expr = _batt_m_1.data.Chain;
                    {
                        const batt_m_batt_lang__ast_Expr *_batt_m_10 = lhs_expr;
                        if (_batt_m_10->tag == batt_m_batt_lang__ast_Expr_tag_Index) {
                            batt_m_batt_lang__ast_IndexExpr ix = _batt_m_10->data.Index;
                            batt_m_codegen_EmittedExpr xr = batt_m_codegen_Emitter_emit_expr(arena, self, ix.x);
                            batt_m_batt_lang__checker_Type elem_t = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &xr.typ), __FILE__, __LINE__);
                            batt_m_codegen_EmittedExpr ir = batt_m_codegen_Emitter_emit_expr_expected(arena, self, ix.index, (batt_m_batt_lang__checker_Expected){ .tag = batt_m_batt_lang__checker_Expected_tag_Of, .data = { .Of = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_i64_id(arena), __FILE__, __LINE__) } });
                            batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, s.value, elem_t);
                            batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
                            batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_MUT_SLICE_SET"), batt_m_batt_lang__checker_Type_id(arena, &xr.typ));
                            batt_text sk = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &xr.typ), __FILE__, __LINE__)->slice_key;
                            if (batt_m_codegen_fn_is_refined_type(arena, (&self->prog)->types, elem_t)) {
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
                                batt_m_codegen_Emitter_mark_pos(arena, self, b, s.pos);
                                batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
                                batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, elem_t), BATT_TEXT("_batt_v"));
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), val_code, BATT_TEXT(";") }, 3));
                                batt_m_codegen_Emitter_emit_refinement_stmt(arena, self, b, s.pos, elem_t, BATT_TEXT("_batt_v"), batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
                                batt_m_codegen_Emitter_mark_pos(arena, self, b, s.pos);
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    _batt_mut_slice_set_"), sk, BATT_TEXT("("), xr.code, BATT_TEXT(", "), ir.code, BATT_TEXT(", _batt_v, __FILE__, __LINE__);") }, 8));
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
                            } else {
                                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("_batt_mut_slice_set_"), sk, BATT_TEXT("("), xr.code, BATT_TEXT(", "), ir.code, BATT_TEXT(", "), val_code, BATT_TEXT(", __FILE__, __LINE__);") }, 10));
                            }
                        } else {
                            batt_m_codegen_EmittedExpr lr = batt_m_codegen_Emitter_emit_lvalue_expr(arena, self, lhs_expr);
                            batt_text val_code = batt_m_codegen_Emitter_emit_expr_as(arena, self, s.value, lr.typ);
                            batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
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
        case batt_m_batt_lang__checker_IrStmtNode_tag_LetElse: {
            batt_m_batt_lang__checker_IrLetElse le = _batt_m_0.data.LetElse;
            batt_m_batt_lang__ast_LetElseStmt s = *le.stmt;
            if (s.is_opt) {
                batt_m_codegen_Emitter_emit_opt_let_else_stmt(arena, self, b, le, indent);
                return;
            }
            batt_m_codegen_MatchTarget target = batt_m_codegen_Emitter_emit_match_target(arena, self, s.value);
            bool is_ptr_target = target.is_ptr;
            batt_m_batt_lang__checker_TypeId enum_tid = target.enum_id;
            batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
            batt_m_batt_lang__checker_NamedType et = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, enum_tid, __FILE__, __LINE__);
            batt_text mvar = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_m_"), batt_i64_to_text(arena, self->match_seq) }, 2);
            self->match_seq = batt_add_i64(self->match_seq, INT64_C(1));
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, s.pos.file, s.pos.line);
            batt_m_util__strbuf_StrBuf_push_text(arena, b, indent);
            if (is_ptr_target) {
                batt_m_batt_lang__checker_Type pt = _batt_call_fn_batt_m_batt_lang__checker_ptr_type(arena, enum_tid, target.is_mut, __FILE__, __LINE__);
                batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, pt), mvar);
            } else {
                batt_m_codegen_fn_push_param_decl(arena, b, et.cname, mvar);
            }
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), target.code, BATT_TEXT(";") }, 3));
            batt_text sep = BATT_TEXT("_tag_");
            batt_text tag_expr = batt_text_join(arena, (const batt_text[]){ mvar, BATT_TEXT(".tag") }, 2);
            if (is_ptr_target) {
                tag_expr = batt_text_join(arena, (const batt_text[]){ mvar, BATT_TEXT("->tag") }, 2);
            }
            if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                sep = BATT_TEXT("_");
                tag_expr = mvar;
                if (is_ptr_target) {
                    tag_expr = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*"), mvar }, 2);
                }
            }
            batt_m_batt_lang__ast_MatchPattern pat = s.pattern;
            batt_text arm_ind = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
            if (s.propagate) {
                batt_m_batt_lang__checker_Type ret_t = self->cur_ret_type;
                if (!self->in_anon_fn && !batt_m_batt_lang__checker_FuncId_is_none(arena, &self->cur_func_id)) {
                    ret_t = (&_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, self->cur_func_id, __FILE__, __LINE__)->sig)->return_type;
                }
                batt_m_batt_lang__checker_TypeId ret_enum_tid = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &ret_t), __FILE__, __LINE__);
                batt_m_batt_lang__checker_NamedType ret_et = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, ret_enum_tid, __FILE__, __LINE__);
                int64_t total = (int64_t)et.variants->len;
                if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                    total = (int64_t)et.enum_values->len;
                }
                batt_mut_slice_bool handled = _batt_new_slice_fill_bool(arena, false, total, __FILE__, __LINE__);
                int64_t pat_idx = INT64_C(0);
                if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                    batt_opt_i64 _batt_or_11 = batt_m_codegen_fn_find_enum_val_idx(arena, et, pat.item_name);
                    int64_t _batt_orv_11 = _batt_or_11.ok ? _batt_or_11.value : INT64_C(0);
                    pat_idx = _batt_orv_11;
                } else {
                    batt_opt_i64 _batt_or_12 = batt_m_codegen_fn_find_variant_idx(arena, et, pat.item_name);
                    int64_t _batt_orv_12 = _batt_or_12.ok ? _batt_or_12.value : INT64_C(0);
                    pat_idx = _batt_orv_12;
                }
                _batt_mut_slice_set_bool(handled, pat_idx, true, __FILE__, __LINE__);
                {
                    batt_slice_m_batt_lang__ast_MatchArm _batt_it_13 = s.else_arms;
                    for (size_t _batt_i_13 = 0; _batt_i_13 < _batt_it_13->len; _batt_i_13++) {
                        batt_m_batt_lang__ast_MatchArm arm = _batt_it_13->ptr[_batt_i_13];
                        {
                            batt_slice_m_batt_lang__ast_MatchPattern _batt_it_14 = arm.patterns;
                            for (size_t _batt_i_14 = 0; _batt_i_14 < _batt_it_14->len; _batt_i_14++) {
                                batt_m_batt_lang__ast_MatchPattern ep = _batt_it_14->ptr[_batt_i_14];
                                if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                                    batt_opt_i64 _batt_or_15 = batt_m_codegen_fn_find_enum_val_idx(arena, et, ep.item_name);
                                    int64_t _batt_orv_15 = _batt_or_15.ok ? _batt_or_15.value : INT64_C(0);
                                    _batt_mut_slice_set_bool(handled, _batt_orv_15, true, __FILE__, __LINE__);
                                } else {
                                    batt_opt_i64 _batt_or_16 = batt_m_codegen_fn_find_variant_idx(arena, et, ep.item_name);
                                    int64_t _batt_orv_16 = _batt_or_16.ok ? _batt_or_16.value : INT64_C(0);
                                    _batt_mut_slice_set_bool(handled, _batt_orv_16, true, __FILE__, __LINE__);
                                }
                            }
                        }
                    }
                }
                int64_t rem_cnt = INT64_C(0);
                int64_t only_rem = batt_neg_i64(INT64_C(1));
                {
                    int64_t _batt_e_17 = total;
                    for (int64_t idx = INT64_C(0); idx < _batt_e_17; idx++) {
                        if (!_batt_mut_slice_get_bool(handled, idx, __FILE__, __LINE__)) {
                            rem_cnt = batt_add_i64(rem_cnt, INT64_C(1));
                            only_rem = idx;
                        }
                    }
                }
                if ((s.else_arms->len == 0) && (batt_m_batt_lang__checker_TypeId_eq(arena, &enum_tid, ret_enum_tid) || (rem_cnt == INT64_C(1)))) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("if ("), tag_expr, BATT_TEXT(" != "), et.cname, sep, pat.item_name, BATT_TEXT(") {") }, 8));
                    batt_m_codegen_Emitter_emit_propagate_variant(arena, self, b, s.pos, mvar, is_ptr_target, enum_tid, et, ret_enum_tid, ret_et, only_rem, arm_ind);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
                } else {
                    batt_text sub_ind = batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("    ") }, 2);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("if ("), tag_expr, BATT_TEXT(" != "), et.cname, sep, pat.item_name, BATT_TEXT(") {") }, 8));
                    {
                        batt_slice_m_batt_lang__ast_MatchArm _batt_it_18 = s.else_arms;
                        for (size_t _batt_i_18 = 0; _batt_i_18 < _batt_it_18->len; _batt_i_18++) {
                            int64_t ai = (int64_t)_batt_i_18;
                            batt_m_batt_lang__ast_MatchArm arm = _batt_it_18->ptr[_batt_i_18];
                            batt_m_util__strbuf_StrBuf *cond_buf = batt_m_util__strbuf_make(arena);
                            {
                                batt_slice_m_batt_lang__ast_MatchPattern _batt_it_19 = arm.patterns;
                                for (size_t _batt_i_19 = 0; _batt_i_19 < _batt_it_19->len; _batt_i_19++) {
                                    int64_t pi = (int64_t)_batt_i_19;
                                    batt_m_batt_lang__ast_MatchPattern ep = _batt_it_19->ptr[_batt_i_19];
                                    if (pi > INT64_C(0)) {
                                        batt_m_util__strbuf_StrBuf_push_text(arena, cond_buf, BATT_TEXT(" || "));
                                    }
                                    batt_m_util__strbuf_StrBuf_push_text(arena, cond_buf, batt_text_join(arena, (const batt_text[]){ tag_expr, BATT_TEXT(" == "), et.cname, sep, ep.item_name }, 5));
                                }
                            }
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("if ("), batt_m_util__strbuf_StrBuf_to_text(arena, cond_buf), BATT_TEXT(") {") }, 4));
                            _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
                            if ((et.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) && ((int64_t)arm.patterns->len == INT64_C(1))) {
                                batt_m_codegen_Emitter_emit_match_payload_bind(arena, self, b, et, _batt_slice_get_m_batt_lang__ast_MatchPattern(arm.patterns, INT64_C(0), __FILE__, __LINE__), mvar, is_ptr_target, target.is_mut, sub_ind);
                            }
                            batt_m_codegen_Emitter_emit_stmts(arena, self, b, _batt_slice_get_m_batt_lang__checker_BlockId(le.blocks, ai, __FILE__, __LINE__), sub_ind);
                            _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("}") }, 2));
                        }
                    }
                    if (batt_m_batt_lang__checker_TypeId_eq(arena, &enum_tid, ret_enum_tid) || (rem_cnt == INT64_C(1))) {
                        batt_m_codegen_Emitter_emit_propagate_variant(arena, self, b, s.pos, mvar, is_ptr_target, enum_tid, et, ret_enum_tid, ret_et, only_rem, arm_ind);
                    } else {
                        int64_t rem_seen = INT64_C(0);
                        {
                            int64_t _batt_e_20 = total;
                            for (int64_t idx = INT64_C(0); idx < _batt_e_20; idx++) {
                                if (_batt_mut_slice_get_bool(handled, idx, __FILE__, __LINE__)) {
                                    continue;
                                }
                                rem_seen = batt_add_i64(rem_seen, INT64_C(1));
                                batt_text vname = BATT_TEXT("");
                                if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                                    vname = _batt_slice_ptr_m_batt_lang__checker_EnumValueInfo(et.enum_values, idx, __FILE__, __LINE__)->name;
                                } else {
                                    vname = _batt_slice_ptr_m_batt_lang__checker_VariantInfo(et.variants, idx, __FILE__, __LINE__)->name;
                                }
                                if (rem_seen == rem_cnt) {
                                    batt_m_codegen_Emitter_emit_propagate_variant(arena, self, b, s.pos, mvar, is_ptr_target, enum_tid, et, ret_enum_tid, ret_et, idx, arm_ind);
                                } else {
                                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("if ("), tag_expr, BATT_TEXT(" == "), et.cname, sep, vname, BATT_TEXT(") {") }, 8));
                                    batt_m_codegen_Emitter_emit_propagate_variant(arena, self, b, s.pos, mvar, is_ptr_target, enum_tid, et, ret_enum_tid, ret_et, idx, sub_ind);
                                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("}") }, 2));
                                }
                            }
                        }
                    }
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
                }
            } else if (!s.has_arms) {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("if ("), tag_expr, BATT_TEXT(" != "), et.cname, sep, pat.item_name, BATT_TEXT(") {") }, 8));
                batt_m_codegen_Emitter_emit_block(arena, self, b, _batt_slice_get_m_batt_lang__checker_BlockId(le.blocks, INT64_C(0), __FILE__, __LINE__), arm_ind);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            } else if ((int64_t)s.else_arms->len == INT64_C(1)) {
                batt_m_batt_lang__ast_MatchArm arm = _batt_slice_get_m_batt_lang__ast_MatchArm(s.else_arms, INT64_C(0), __FILE__, __LINE__);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("if ("), tag_expr, BATT_TEXT(" != "), et.cname, sep, pat.item_name, BATT_TEXT(") {") }, 8));
                _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
                if ((!arm.is_wildcard && (et.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) && ((int64_t)arm.patterns->len == INT64_C(1))) {
                    batt_m_codegen_Emitter_emit_match_payload_bind(arena, self, b, et, _batt_slice_get_m_batt_lang__ast_MatchPattern(arm.patterns, INT64_C(0), __FILE__, __LINE__), mvar, is_ptr_target, target.is_mut, arm_ind);
                }
                batt_m_codegen_Emitter_emit_stmts(arena, self, b, _batt_slice_get_m_batt_lang__checker_BlockId(le.blocks, INT64_C(0), __FILE__, __LINE__), arm_ind);
                _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            } else {
                batt_text sub_ind = batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("    ") }, 2);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("if ("), tag_expr, BATT_TEXT(" != "), et.cname, sep, pat.item_name, BATT_TEXT(") {") }, 8));
                {
                    batt_slice_m_batt_lang__ast_MatchArm _batt_it_21 = s.else_arms;
                    for (size_t _batt_i_21 = 0; _batt_i_21 < _batt_it_21->len; _batt_i_21++) {
                        int64_t ai = (int64_t)_batt_i_21;
                        batt_m_batt_lang__ast_MatchArm arm = _batt_it_21->ptr[_batt_i_21];
                        bool is_last = (arm.is_wildcard || (ai == batt_sub_i64((int64_t)s.else_arms->len, INT64_C(1))));
                        batt_text body_ind = sub_ind;
                        if (is_last) {
                            body_ind = arm_ind;
                        } else {
                            batt_m_util__strbuf_StrBuf *cond_buf = batt_m_util__strbuf_make(arena);
                            {
                                batt_slice_m_batt_lang__ast_MatchPattern _batt_it_22 = arm.patterns;
                                for (size_t _batt_i_22 = 0; _batt_i_22 < _batt_it_22->len; _batt_i_22++) {
                                    int64_t pi = (int64_t)_batt_i_22;
                                    batt_m_batt_lang__ast_MatchPattern ep = _batt_it_22->ptr[_batt_i_22];
                                    if (pi > INT64_C(0)) {
                                        batt_m_util__strbuf_StrBuf_push_text(arena, cond_buf, BATT_TEXT(" || "));
                                    }
                                    batt_m_util__strbuf_StrBuf_push_text(arena, cond_buf, batt_text_join(arena, (const batt_text[]){ tag_expr, BATT_TEXT(" == "), et.cname, sep, ep.item_name }, 5));
                                }
                            }
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("if ("), batt_m_util__strbuf_StrBuf_to_text(arena, cond_buf), BATT_TEXT(") {") }, 4));
                        }
                        _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
                        if ((!arm.is_wildcard && (et.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) && ((int64_t)arm.patterns->len == INT64_C(1))) {
                            batt_m_codegen_Emitter_emit_match_payload_bind(arena, self, b, et, _batt_slice_get_m_batt_lang__ast_MatchPattern(arm.patterns, INT64_C(0), __FILE__, __LINE__), mvar, is_ptr_target, target.is_mut, body_ind);
                        }
                        batt_m_codegen_Emitter_emit_stmts(arena, self, b, _batt_slice_get_m_batt_lang__checker_BlockId(le.blocks, ai, __FILE__, __LINE__), body_ind);
                        _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
                        if (!is_last) {
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ arm_ind, BATT_TEXT("}") }, 2));
                        }
                    }
                }
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            }
            batt_m_codegen_Emitter_emit_match_payload_bind(arena, self, b, et, pat, mvar, is_ptr_target, target.is_mut, indent);
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_If: {
            batt_m_batt_lang__checker_IrIf s = _batt_m_0.data.If;
            batt_m_codegen_Emitter_emit_if_stmt(arena, self, b, pos, s, indent, false);
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_IfLet: {
            batt_m_batt_lang__checker_IrIfLet s = _batt_m_0.data.IfLet;
            batt_m_codegen_Emitter_emit_if_let_stmt(arena, self, b, s, indent);
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_While: {
            batt_m_batt_lang__checker_IrWhile s = _batt_m_0.data.While;
            self->cur_indent = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
            batt_m_codegen_EmittedExpr cond = batt_m_codegen_Emitter_emit_value(arena, self, s.cond);
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, pos.file, pos.line);
            if (batt_m_util__strbuf_StrBuf_len(arena, self->pre_stmts) > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("while (true) {") }, 2));
                batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    if (!("), batt_m_codegen_fn_strip_outer_parens(arena, cond.code), BATT_TEXT(")) { break; }") }, 4));
            } else {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("while ("), batt_m_codegen_fn_strip_outer_parens(arena, cond.code), BATT_TEXT(") {") }, 4));
            }
            batt_m_codegen_Emitter_emit_block(arena, self, b, s.body, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2));
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Range: {
            batt_m_batt_lang__checker_IrRange s = _batt_m_0.data.Range;
            int64_t seq = self->match_seq;
            self->match_seq = batt_add_i64(self->match_seq, INT64_C(1));
            batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
            batt_text body_ind = batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("    ") }, 2);
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, pos.file, pos.line);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
            _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
            self->cur_indent = inner;
            batt_m_codegen_EmittedExpr low = batt_m_codegen_Emitter_emit_value(arena, self, s.low);
            batt_m_codegen_EmittedExpr high = batt_m_codegen_Emitter_emit_value(arena, self, s.high);
            batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
            batt_text vname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_i_"), batt_i64_to_text(arena, seq) }, 2);
            if (!batt_m_batt_lang__checker_LocalId_is_none(arena, &s.local)) {
                vname = batt_m_codegen_Emitter_add_local(arena, self, s.local);
            }
            if (s.is_inclusive) {
                batt_m_codegen_Emitter_mark_pos(arena, self, b, pos);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("int64_t _batt_s_"), batt_i64_to_text(arena, seq), BATT_TEXT(" = "), low.code, BATT_TEXT(";") }, 6));
                batt_m_codegen_Emitter_mark_pos(arena, self, b, pos);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("int64_t _batt_e_"), batt_i64_to_text(arena, seq), BATT_TEXT(" = "), high.code, BATT_TEXT(";") }, 6));
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("bool _batt_go_"), batt_i64_to_text(arena, seq), BATT_TEXT(" = (_batt_s_"), batt_i64_to_text(arena, seq), BATT_TEXT(" <= _batt_e_"), batt_i64_to_text(arena, seq), BATT_TEXT(");") }, 8));
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("for (int64_t "), vname, BATT_TEXT(" = _batt_s_"), batt_i64_to_text(arena, seq), BATT_TEXT("; _batt_go_"), batt_i64_to_text(arena, seq), BATT_TEXT("; _batt_go_"), batt_i64_to_text(arena, seq), BATT_TEXT(" = ("), vname, BATT_TEXT(" < _batt_e_"), batt_i64_to_text(arena, seq), BATT_TEXT("), "), vname, BATT_TEXT(" = _batt_go_"), batt_i64_to_text(arena, seq), BATT_TEXT(" ? ("), vname, BATT_TEXT(" + 1) : "), vname, BATT_TEXT(") {") }, 22));
            } else {
                batt_m_codegen_Emitter_mark_pos(arena, self, b, pos);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("int64_t _batt_e_"), batt_i64_to_text(arena, seq), BATT_TEXT(" = "), high.code, BATT_TEXT(";") }, 6));
                batt_m_codegen_Emitter_mark_pos(arena, self, b, pos);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("for (int64_t "), vname, BATT_TEXT(" = "), low.code, BATT_TEXT("; "), vname, BATT_TEXT(" < _batt_e_"), batt_i64_to_text(arena, seq), BATT_TEXT("; "), vname, BATT_TEXT("++) {") }, 12));
            }
            batt_m_codegen_Emitter_emit_block(arena, self, b, s.body, body_ind);
            _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Each: {
            batt_m_batt_lang__checker_IrEach s = _batt_m_0.data.Each;
            int64_t seq = self->match_seq;
            self->match_seq = batt_add_i64(self->match_seq, INT64_C(1));
            batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
            batt_text body_ind = batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("    ") }, 2);
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, pos.file, pos.line);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
            _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
            self->cur_indent = inner;
            batt_m_codegen_EmittedExpr x = batt_m_codegen_Emitter_emit_value(arena, self, s.x);
            batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
            batt_text iter_ct = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, x.typ);
            batt_text it_var = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_it_"), batt_i64_to_text(arena, seq) }, 2);
            batt_text idx_c = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_i_"), batt_i64_to_text(arena, seq) }, 2);
            batt_text acc = batt_m_codegen_fn_slice_acc(arena, batt_m_batt_lang__checker_Type_is_slice(arena, &x.typ));
            batt_m_codegen_Emitter_mark_pos(arena, self, b, pos);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, batt_m_codegen_fn_fmt_param_decl(arena, iter_ct, it_var), BATT_TEXT(" = "), x.code, BATT_TEXT(";") }, 5));
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("for (size_t "), idx_c, BATT_TEXT(" = 0; "), idx_c, BATT_TEXT(" < "), it_var, acc, BATT_TEXT("len; "), idx_c, BATT_TEXT("++) {") }, 11));
            if (!batt_m_batt_lang__checker_LocalId_is_none(arena, &s.index)) {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ body_ind, BATT_TEXT("int64_t "), batt_m_codegen_Emitter_add_local(arena, self, s.index), BATT_TEXT(" = (int64_t)"), idx_c, BATT_TEXT(";") }, 6));
            }
            if (!batt_m_batt_lang__checker_LocalId_is_none(arena, &s.item)) {
                batt_text item_ct = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, _batt_call_fn_batt_m_batt_lang__checker_IrBody_local(arena, &self->body, s.item, __FILE__, __LINE__)->typ);
                batt_text addr = BATT_TEXT("");
                if (s.by_ptr) {
                    addr = BATT_TEXT("&");
                }
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ body_ind, batt_m_codegen_fn_fmt_param_decl(arena, item_ct, batt_m_codegen_Emitter_add_local(arena, self, s.item)), BATT_TEXT(" = "), addr, it_var, acc, BATT_TEXT("ptr["), idx_c, BATT_TEXT("];") }, 9));
            }
            batt_m_codegen_Emitter_emit_block(arena, self, b, s.body, body_ind);
            _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Break: {
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, pos.file, pos.line);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("break;") }, 2));
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Continue: {
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, pos.file, pos.line);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("continue;") }, 2));
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Match: {
            batt_m_batt_lang__checker_IrMatch m = _batt_m_0.data.Match;
            batt_m_batt_lang__ast_MatchStmt s = *m.stmt;
            batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
            self->cur_indent = inner;
            batt_m_codegen_MatchTarget target = batt_m_codegen_Emitter_emit_match_target(arena, self, s.target);
            bool is_ptr_target = target.is_ptr;
            batt_m_batt_lang__checker_TypeId enum_tid = target.enum_id;
            batt_m_batt_lang__checker_NamedType et = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, enum_tid, __FILE__, __LINE__);
            batt_text mvar = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_m_"), batt_i64_to_text(arena, self->match_seq) }, 2);
            self->match_seq = batt_add_i64(self->match_seq, INT64_C(1));
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, s.pos.file, s.pos.line);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("{") }, 2));
            batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
            batt_m_codegen_Emitter_mark_pos(arena, self, b, s.pos);
            batt_m_util__strbuf_StrBuf_push_text(arena, b, inner);
            if (is_ptr_target) {
                batt_m_batt_lang__checker_Type pt = _batt_call_fn_batt_m_batt_lang__checker_ptr_type(arena, enum_tid, target.is_mut, __FILE__, __LINE__);
                batt_m_codegen_fn_push_param_decl(arena, b, batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, pt), mvar);
            } else {
                batt_m_codegen_fn_push_param_decl(arena, b, et.cname, mvar);
            }
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), target.code, BATT_TEXT(";") }, 3));
            batt_text tag_expr = batt_text_join(arena, (const batt_text[]){ mvar, BATT_TEXT(".tag") }, 2);
            if (is_ptr_target) {
                tag_expr = batt_text_join(arena, (const batt_text[]){ mvar, BATT_TEXT("->tag") }, 2);
            }
            batt_text sep = BATT_TEXT("_tag_");
            if (et.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                tag_expr = mvar;
                if (is_ptr_target) {
                    tag_expr = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("*"), mvar }, 2);
                }
                sep = BATT_TEXT("_");
            }
            if (((((int64_t)s.arms->len == INT64_C(2)) && !_batt_slice_ptr_m_batt_lang__ast_MatchArm(s.arms, INT64_C(0), __FILE__, __LINE__)->is_wildcard) && ((int64_t)(*(&_batt_slice_ptr_m_batt_lang__ast_MatchArm(s.arms, INT64_C(0), __FILE__, __LINE__)->patterns))->len == INT64_C(1))) && _batt_slice_ptr_m_batt_lang__ast_MatchArm(s.arms, INT64_C(1), __FILE__, __LINE__)->is_wildcard) {
                batt_m_batt_lang__ast_MatchArm a0 = _batt_slice_get_m_batt_lang__ast_MatchArm(s.arms, INT64_C(0), __FILE__, __LINE__);
                batt_m_batt_lang__ast_MatchArm a1 = _batt_slice_get_m_batt_lang__ast_MatchArm(s.arms, INT64_C(1), __FILE__, __LINE__);
                batt_m_batt_lang__ast_MatchPattern pat0 = _batt_slice_get_m_batt_lang__ast_MatchPattern(a0.patterns, INT64_C(0), __FILE__, __LINE__);
                batt_text body_ind = batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("    ") }, 2);
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("if ("), tag_expr, BATT_TEXT(" == "), et.cname, sep, pat0.item_name, BATT_TEXT(") {") }, 8));
                _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
                batt_m_codegen_Emitter_emit_match_payload_bind(arena, self, b, et, pat0, mvar, is_ptr_target, target.is_mut, body_ind);
                batt_m_codegen_Emitter_emit_stmts(arena, self, b, _batt_slice_get_m_batt_lang__checker_BlockId(m.arms, INT64_C(0), __FILE__, __LINE__), body_ind);
                _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
                if (!((*(&a1.body->stmts))->len == 0)) {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("} else {") }, 2));
                    _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
                    batt_m_codegen_Emitter_emit_stmts(arena, self, b, _batt_slice_get_m_batt_lang__checker_BlockId(m.arms, INT64_C(1), __FILE__, __LINE__), body_ind);
                    _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
                }
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
            } else if (batt_m_codegen_fn_any_loop_break(arena, self->body, m.arms)) {
                batt_text body_ind = batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("    ") }, 2);
                {
                    batt_slice_m_batt_lang__ast_MatchArm _batt_it_23 = s.arms;
                    for (size_t _batt_i_23 = 0; _batt_i_23 < _batt_it_23->len; _batt_i_23++) {
                        int64_t ai = (int64_t)_batt_i_23;
                        batt_m_batt_lang__ast_MatchArm arm = _batt_it_23->ptr[_batt_i_23];
                        batt_m_util__strbuf_StrBuf *cond_buf = batt_m_util__strbuf_make(arena);
                        if (arm.is_wildcard) {
                            bool first_neg = true;
                            {
                                batt_slice_m_batt_lang__ast_MatchArm _batt_it_24 = s.arms;
                                for (size_t _batt_i_24 = 0; _batt_i_24 < _batt_it_24->len; _batt_i_24++) {
                                    batt_m_batt_lang__ast_MatchArm prev_arm = _batt_it_24->ptr[_batt_i_24];
                                    if (prev_arm.is_wildcard) {
                                        continue;
                                    }
                                    {
                                        batt_slice_m_batt_lang__ast_MatchPattern _batt_it_25 = prev_arm.patterns;
                                        for (size_t _batt_i_25 = 0; _batt_i_25 < _batt_it_25->len; _batt_i_25++) {
                                            batt_m_batt_lang__ast_MatchPattern ep = _batt_it_25->ptr[_batt_i_25];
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
                                batt_slice_m_batt_lang__ast_MatchPattern _batt_it_26 = arm.patterns;
                                for (size_t _batt_i_26 = 0; _batt_i_26 < _batt_it_26->len; _batt_i_26++) {
                                    int64_t pi = (int64_t)_batt_i_26;
                                    batt_m_batt_lang__ast_MatchPattern pat = _batt_it_26->ptr[_batt_i_26];
                                    if (pi > INT64_C(0)) {
                                        batt_m_util__strbuf_StrBuf_push_text(arena, cond_buf, BATT_TEXT(" || "));
                                    }
                                    batt_m_util__strbuf_StrBuf_push_text(arena, cond_buf, batt_text_join(arena, (const batt_text[]){ tag_expr, BATT_TEXT(" == "), et.cname, sep, pat.item_name }, 5));
                                }
                            }
                        }
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("if ("), batt_m_util__strbuf_StrBuf_to_text(arena, cond_buf), BATT_TEXT(") {") }, 4));
                        _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
                        if ((!arm.is_wildcard && (et.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) && ((int64_t)arm.patterns->len == INT64_C(1))) {
                            batt_m_codegen_Emitter_emit_match_payload_bind(arena, self, b, et, _batt_slice_get_m_batt_lang__ast_MatchPattern(arm.patterns, INT64_C(0), __FILE__, __LINE__), mvar, is_ptr_target, target.is_mut, body_ind);
                        }
                        batt_m_codegen_Emitter_emit_stmts(arena, self, b, _batt_slice_get_m_batt_lang__checker_BlockId(m.arms, ai, __FILE__, __LINE__), body_ind);
                        _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("}") }, 2));
                    }
                }
            } else {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("switch ("), tag_expr, BATT_TEXT(") {") }, 4));
                {
                    batt_slice_m_batt_lang__ast_MatchArm _batt_it_27 = s.arms;
                    for (size_t _batt_i_27 = 0; _batt_i_27 < _batt_it_27->len; _batt_i_27++) {
                        int64_t ai = (int64_t)_batt_i_27;
                        batt_m_batt_lang__ast_MatchArm arm = _batt_it_27->ptr[_batt_i_27];
                        if (arm.is_wildcard) {
                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("default: {") }, 2));
                        } else {
                            {
                                batt_slice_m_batt_lang__ast_MatchPattern _batt_it_28 = arm.patterns;
                                for (size_t _batt_i_28 = 0; _batt_i_28 < _batt_it_28->len; _batt_i_28++) {
                                    int64_t pi = (int64_t)_batt_i_28;
                                    batt_m_batt_lang__ast_MatchPattern pat = _batt_it_28->ptr[_batt_i_28];
                                    if (pi == batt_sub_i64((int64_t)arm.patterns->len, INT64_C(1))) {
                                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("case "), et.cname, sep, pat.item_name, BATT_TEXT(": {") }, 6));
                                    } else {
                                        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("case "), et.cname, sep, pat.item_name, BATT_TEXT(":") }, 6));
                                    }
                                }
                            }
                        }
                        batt_text body_ind = batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("    ") }, 2);
                        _batt_call_fn_batt_m_codegen_Emitter_push_scope(arena, self, __FILE__, __LINE__);
                        if ((!arm.is_wildcard && (et.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum)) && ((int64_t)arm.patterns->len == INT64_C(1))) {
                            batt_m_codegen_Emitter_emit_match_payload_bind(arena, self, b, et, _batt_slice_get_m_batt_lang__ast_MatchPattern(arm.patterns, INT64_C(0), __FILE__, __LINE__), mvar, is_ptr_target, target.is_mut, body_ind);
                        }
                        batt_m_codegen_Emitter_emit_stmts(arena, self, b, _batt_slice_get_m_batt_lang__checker_BlockId(m.arms, ai, __FILE__, __LINE__), body_ind);
                        _batt_call_fn_batt_m_codegen_Emitter_pop_scope(arena, self, __FILE__, __LINE__);
                        if (!batt_m_codegen_fn_body_leaves_block(arena, self->body, _batt_slice_get_m_batt_lang__checker_BlockId(m.arms, ai, __FILE__, __LINE__))) {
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
        case batt_m_batt_lang__checker_IrStmtNode_tag_Call: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.Call;
            batt_m_codegen_EmittedExpr er = batt_m_codegen_Emitter_emit_value(arena, self, x);
            batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, pos.file, pos.line);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, er.code, BATT_TEXT(";") }, 3));
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Assert: {
            batt_m_batt_lang__checker_IrAssert s = _batt_m_0.data.Assert;
            batt_m_codegen_EmittedExpr cond = batt_m_codegen_Emitter_emit_value(arena, self, s.cond);
            batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, pos.file, pos.line);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("if (!("), batt_m_codegen_fn_strip_outer_parens(arena, cond.code), BATT_TEXT(")) {") }, 4));
            batt_text inner = batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("    ") }, 2);
            {
                batt_m_batt_lang__checker_IrBound _batt_m_29 = s.message;
                if (_batt_m_29.tag == batt_m_batt_lang__checker_IrBound_tag_At) {
                    batt_m_batt_lang__checker_ExprId m = _batt_m_29.data.At;
                    self->cur_indent = inner;
                    batt_m_codegen_EmittedExpr mr = batt_m_codegen_Emitter_emit_value(arena, self, m);
                    batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
                    batt_m_codegen_Emitter_mark_pos(arena, self, b, pos);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("batt_text _batt_amsg = "), mr.code, BATT_TEXT(";") }, 4));
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("batt_assert_fail(\"") }, 2));
                    batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, pos.file);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("\", "), batt_i64_to_text(arena, pos.line), BATT_TEXT(", (const char *)_batt_amsg.ptr, _batt_amsg.len);") }, 3));
                } else {
                    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ inner, BATT_TEXT("batt_assert_fail(\"") }, 2));
                    batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, pos.file);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("\", "), batt_i64_to_text(arena, pos.line), BATT_TEXT(", \"\", 0);") }, 3));
                }
            }
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("}") }, 2));
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Return: {
            batt_m_batt_lang__checker_IrReturn x = _batt_m_0.data.Return;
            bool has_ens = false;
            batt_m_batt_lang__checker_Type ret_t = self->cur_ret_type;
            if (!self->in_anon_fn && !batt_m_batt_lang__checker_FuncId_is_none(arena, &self->cur_func_id)) {
                batt_m_batt_lang__checker_FuncInfo fi = *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, self->cur_func_id, __FILE__, __LINE__);
                has_ens = batt_m_codegen_fn_func_has_ensures(arena, self->prog, fi);
                ret_t = fi.sig.return_type;
            }
            batt_m_codegen_fn_push_line_directive(arena, b, self->emit_lines, pos.file, pos.line);
            {
                batt_m_batt_lang__checker_IrReturn _batt_m_30 = x;
                switch (_batt_m_30.tag) {
                case batt_m_batt_lang__checker_IrReturn_tag_Nothing: {
                    if (has_ens) {
                        batt_m_codegen_Emitter_emit_func_contracts(arena, self, b, *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, self->cur_func_id, __FILE__, __LINE__), true, false, indent);
                    }
                    batt_m_codegen_Emitter_emit_arena_leave(arena, self, b, indent);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("return;") }, 2));
                    break;
                }
                case batt_m_batt_lang__checker_IrReturn_tag_None: {
                    batt_text opt_ct = batt_m_codegen_Emitter_register_opt_helper(arena, self, ret_t);
                    batt_m_codegen_Emitter_emit_arena_leave(arena, self, b, indent);
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ indent, BATT_TEXT("return ("), opt_ct, BATT_TEXT("){ .ok = false };") }, 4));
                    break;
                }
                case batt_m_batt_lang__checker_IrReturn_tag_Value: {
                    batt_m_batt_lang__checker_ExprId v = _batt_m_30.data.Value;
                    batt_m_codegen_EmittedExpr vr = batt_m_codegen_Emitter_emit_value(arena, self, v);
                    batt_m_codegen_Emitter_flush_pre_stmts(arena, self, b);
                    if (self->cur_ret_can_be_none) {
                        batt_m_codegen_Emitter_emit_opt_return_stmt(arena, self, b, pos, vr, ret_t, has_ens, indent);
                        return;
                    }
                    batt_text val_code = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, vr.code, vr.typ, ret_t);
                    batt_m_codegen_Emitter_emit_return_val(arena, self, b, pos, val_code, indent);
                    break;
                }
                }
            }
            break;
        }
        }
    }
}
