#include "_batt_plat.h"
#include "mod_codegen.h"
#include "mod_batt_lang__checker.h"
#include "mod_util__diag.h"
#include "mod_cir.h"
#include "mod_util__chunk_chain__T_cir_Stmt.h"
#include "mod_util__chunk_chain__T_cir_Var.h"
#include "mod_batt_lang__ast.h"
#include "mod_util__strbuf.h"
#include "mod_util__chunk_chain__T_i64.h"
#include "mod_util__chunk_chain__T_text.h"
#include "mod_batt_lang__token.h"
#include "mod_util__text_hash_map__V_i64.h"
#include "mod_util__chunk_chain__T_batt_lang__checker_ExprId.h"
#include "mod_batt_lang__loader.h"

typedef struct batt_m_util__stack__T_codegen_Branch_Stack batt_m_util__stack__T_codegen_Branch_Stack;
typedef struct batt_m_codegen_CFuncState batt_m_codegen_CFuncState;
typedef struct batt_m_codegen_CPre batt_m_codegen_CPre;
typedef struct batt_m_codegen_Operands batt_m_codegen_Operands;
typedef struct batt_m_codegen_Operand batt_m_codegen_Operand;
typedef struct batt_m_codegen_InspectHelper batt_m_codegen_InspectHelper;
typedef struct batt_m_codegen_HelperEntry batt_m_codegen_HelperEntry;
typedef struct batt_m_codegen_LocalSliceOp batt_m_codegen_LocalSliceOp;
typedef struct batt_m_codegen_Frame batt_m_codegen_Frame;
typedef struct batt_m_codegen_Contracts batt_m_codegen_Contracts;
typedef struct batt_m_codegen_Emitter batt_m_codegen_Emitter;
typedef struct batt_m_codegen_FormattedParams batt_m_codegen_FormattedParams;
typedef struct batt_m_codegen_KeepKind batt_m_codegen_KeepKind;
typedef struct batt_m_codegen_EmittedExpr batt_m_codegen_EmittedExpr;
typedef struct batt_m_codegen_EmittedPlace batt_m_codegen_EmittedPlace;
typedef struct batt_m_codegen_OrLeft batt_m_codegen_OrLeft;
typedef struct batt_m_codegen_WrittenFun batt_m_codegen_WrittenFun;
typedef struct batt_m_codegen_CNames batt_m_codegen_CNames;
typedef struct batt_m_codegen_Includes batt_m_codegen_Includes;
typedef struct batt_m_codegen_Matched batt_m_codegen_Matched;
typedef struct batt_m_codegen_Branch batt_m_codegen_Branch;
typedef struct batt_m_codegen_AssignPlace batt_m_codegen_AssignPlace;
typedef enum batt_m_codegen_PlaceStep : int32_t {
    batt_m_codegen_PlaceStep_None = 0,
    batt_m_codegen_PlaceStep_Deref = 1,
    batt_m_codegen_PlaceStep_Arrow = 2,
} batt_m_codegen_PlaceStep;
typedef struct batt_m_codegen_Verifier batt_m_codegen_Verifier;
BATT_DECLARE_SLICE(m_util__stack__T_codegen_Branch_Stack, batt_m_util__stack__T_codegen_Branch_Stack)
BATT_DECLARE_SLICE(m_codegen_CFuncState, batt_m_codegen_CFuncState)
BATT_DECLARE_SLICE(m_codegen_CPre, batt_m_codegen_CPre)
BATT_DECLARE_SLICE(m_codegen_Operands, batt_m_codegen_Operands)
BATT_DECLARE_SLICE(m_codegen_Operand, batt_m_codegen_Operand)
BATT_DECLARE_SLICE(m_codegen_InspectHelper, batt_m_codegen_InspectHelper)
BATT_DECLARE_SLICE(m_codegen_HelperEntry, batt_m_codegen_HelperEntry)
BATT_DECLARE_SLICE(m_codegen_LocalSliceOp, batt_m_codegen_LocalSliceOp)
BATT_DECLARE_SLICE(m_codegen_Frame, batt_m_codegen_Frame)
BATT_DECLARE_SLICE(m_codegen_Contracts, batt_m_codegen_Contracts)
BATT_DECLARE_SLICE(m_codegen_Emitter, batt_m_codegen_Emitter)
BATT_DECLARE_SLICE(m_codegen_FormattedParams, batt_m_codegen_FormattedParams)
BATT_DECLARE_SLICE(m_codegen_KeepKind, batt_m_codegen_KeepKind)
BATT_DECLARE_SLICE(m_codegen_EmittedExpr, batt_m_codegen_EmittedExpr)
BATT_DECLARE_SLICE(m_codegen_EmittedPlace, batt_m_codegen_EmittedPlace)
BATT_DECLARE_SLICE(m_codegen_OrLeft, batt_m_codegen_OrLeft)
BATT_DECLARE_SLICE(m_codegen_WrittenFun, batt_m_codegen_WrittenFun)
BATT_DECLARE_SLICE(m_codegen_CNames, batt_m_codegen_CNames)
BATT_DECLARE_SLICE(m_codegen_Includes, batt_m_codegen_Includes)
BATT_DECLARE_SLICE(m_codegen_Matched, batt_m_codegen_Matched)
BATT_DECLARE_SLICE(m_codegen_Branch, batt_m_codegen_Branch)
BATT_DECLARE_SLICE(m_codegen_AssignPlace, batt_m_codegen_AssignPlace)
BATT_DECLARE_SLICE(m_codegen_PlaceStep, batt_m_codegen_PlaceStep)
BATT_DECLARE_SLICE(m_codegen_Verifier, batt_m_codegen_Verifier)
struct batt_m_util__stack__T_codegen_Branch_Stack {
    batt_mut_slice_m_codegen_Branch data;
    int64_t count;
};
struct batt_m_codegen_CFuncState {
    batt_m_util__chunk_chain__T_cir_Var_ChunkChain *vars;
    batt_m_cir_VarId arena_var;
    batt_m_cir_VarId receiver;
    batt_m_cir_VarId mark;
    batt_m_cir_VarId returned;
    batt_slice_m_cir_VarId params;
    batt_mut_slice_m_cir_VarId locals;
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *pre;
    batt_m_cir_Timing pre_timing;
    batt_m_util__diag_Pos pos;
    int64_t seq;
    batt_m_cir_LoopId loop;
    int64_t loop_cnt;
    batt_mut_slice_bool is_lent;
};
struct batt_m_codegen_CPre {
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *stmts;
    batt_m_cir_Timing timing;
};
struct batt_m_codegen_Operands {
    batt_mut_slice_m_codegen_Operand list;
    int64_t len;
    bool in_call;
};
struct batt_m_codegen_Operand {
    batt_m_cir_Expr x;
    batt_m_batt_lang__checker_Type typ;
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
struct batt_m_codegen_Contracts {
    batt_m_batt_lang__ast_Signature decl;
    batt_slice_m_batt_lang__ast_ContractClause clauses;
    batt_slice_m_batt_lang__checker_Condition conds;
    batt_text label;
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
    batt_m_cir_Expr x;
    batt_m_batt_lang__checker_Type typ;
    bool is_opt;
};
struct batt_m_codegen_EmittedPlace {
    batt_m_cir_Expr ptr;
    batt_m_batt_lang__checker_Type typ;
    bool is_mut;
};
struct batt_m_codegen_OrLeft {
    batt_m_codegen_EmittedExpr r;
    batt_m_codegen_CPre outer;
};
struct batt_m_codegen_WrittenFun {
    batt_text body;
    bool uses_arena;
    bool uses_self;
    bool uses_arena_unguarded;
    bool uses_self_unguarded;
    batt_slice_text names;
    bool names_unused;
};
struct batt_m_codegen_CNames {
    batt_m_util__text_hash_map__V_i64_TextHashMap *taken;
};
struct batt_m_codegen_Includes {
    batt_m_batt_lang__checker_Modules modules;
    batt_mut_slice_bool done;
};
struct batt_m_codegen_Matched {
    batt_m_batt_lang__checker_NamedType typ;
    batt_m_cir_Expr x;
    bool is_ptr;
};
struct batt_m_codegen_Branch {
    batt_m_util__diag_Pos pos;
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *before;
    batt_m_cir_Expr cond;
    batt_m_cir_Block then;
    bool is_let;
};
struct batt_m_codegen_AssignPlace {
    batt_m_codegen_Operand base;
    batt_m_codegen_PlaceStep through;
    batt_slice_text fields;
};
struct batt_m_codegen_Verifier {
    batt_m_batt_lang__checker_CheckedProgram prog;
    bool has_err;
    batt_m_util__diag_Diag err;
};
struct batt_m_codegen_Frame {
    batt_m_batt_lang__ast_Signature decl;
    batt_m_batt_lang__checker_ResolvedSig sig;
    const batt_m_batt_lang__checker_IrPaths *paths;
    batt_m_codegen_Contracts contracts;
    bool checks_args;
    bool is_arena;
};
struct batt_m_codegen_Emitter {
    batt_m_batt_lang__checker_CheckedProgram prog;
    bool emit_lines;
    bool has_err;
    batt_m_util__diag_Diag err;
    batt_m_batt_lang__checker_ModuleId cur_mod_idx;
    batt_m_batt_lang__checker_ModuleId home_idx;
    batt_m_codegen_Frame frame;
    batt_text header_name;
    bool has_chain_code;
    batt_m_codegen_EmittedExpr chain_code;
    batt_m_codegen_EmittedPlace chain_place;
    batt_m_batt_lang__checker_IrBody body;
    batt_m_codegen_CFuncState fun;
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
    bool in_condition;
};
BATT_DEFINE_OPT(m_util__stack__T_codegen_Branch_Stack, batt_m_util__stack__T_codegen_Branch_Stack)
BATT_DEFINE_OPT(m_codegen_CFuncState, batt_m_codegen_CFuncState)
BATT_DEFINE_OPT(m_codegen_CPre, batt_m_codegen_CPre)
BATT_DEFINE_OPT(m_codegen_Operands, batt_m_codegen_Operands)
BATT_DEFINE_OPT(m_codegen_Operand, batt_m_codegen_Operand)
BATT_DEFINE_OPT(m_codegen_InspectHelper, batt_m_codegen_InspectHelper)
BATT_DEFINE_OPT(m_codegen_HelperEntry, batt_m_codegen_HelperEntry)
BATT_DEFINE_OPT(m_codegen_LocalSliceOp, batt_m_codegen_LocalSliceOp)
BATT_DEFINE_OPT(m_codegen_Frame, batt_m_codegen_Frame)
BATT_DEFINE_OPT(m_codegen_Contracts, batt_m_codegen_Contracts)
BATT_DEFINE_OPT(m_codegen_Emitter, batt_m_codegen_Emitter)
BATT_DEFINE_OPT(m_codegen_FormattedParams, batt_m_codegen_FormattedParams)
BATT_DEFINE_OPT(m_codegen_KeepKind, batt_m_codegen_KeepKind)
BATT_DEFINE_OPT(m_codegen_EmittedExpr, batt_m_codegen_EmittedExpr)
BATT_DEFINE_OPT(m_codegen_EmittedPlace, batt_m_codegen_EmittedPlace)
BATT_DEFINE_OPT(m_codegen_OrLeft, batt_m_codegen_OrLeft)
BATT_DEFINE_OPT(m_codegen_WrittenFun, batt_m_codegen_WrittenFun)
BATT_DEFINE_OPT(m_codegen_CNames, batt_m_codegen_CNames)
BATT_DEFINE_OPT(m_codegen_Includes, batt_m_codegen_Includes)
BATT_DEFINE_OPT(m_codegen_Matched, batt_m_codegen_Matched)
BATT_DEFINE_OPT(m_codegen_Branch, batt_m_codegen_Branch)
BATT_DEFINE_OPT(m_codegen_AssignPlace, batt_m_codegen_AssignPlace)
BATT_DEFINE_OPT(m_codegen_PlaceStep, batt_m_codegen_PlaceStep)
BATT_DEFINE_OPT(m_codegen_Verifier, batt_m_codegen_Verifier)

#ifndef _BATT_OPT_ptr_m_util__chunk_chain__T_i64_Chunk
#define _BATT_OPT_ptr_m_util__chunk_chain__T_i64_Chunk
typedef struct batt_opt_ptr_m_util__chunk_chain__T_i64_Chunk { bool ok; const batt_m_util__chunk_chain__T_i64_Chunk *value; } batt_opt_ptr_m_util__chunk_chain__T_i64_Chunk;
#endif
#ifndef _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk
#define _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk
typedef struct batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk { bool ok; const batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk *value; } batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk;
#endif

BATT_DEFINE_NEW_SLICE_CAP(m_codegen_Branch, batt_m_codegen_Branch)
BATT_DEFINE_MUT_SLICE_SET(m_codegen_Branch, batt_m_codegen_Branch)
BATT_DEFINE_MUT_SLICE_PUSH(m_codegen_Branch, batt_m_codegen_Branch)
BATT_DEFINE_MUT_SLICE_GET(m_codegen_Branch, batt_m_codegen_Branch)
BATT_DEFINE_NEW_SLICE_FILL(m_codegen_Operand, batt_m_codegen_Operand)
BATT_DEFINE_MUT_SLICE_SET(m_codegen_Operand, batt_m_codegen_Operand)
BATT_DEFINE_SLICE_PTR(m_codegen_Operand, batt_m_codegen_Operand)
BATT_DEFINE_SLICE_SUB(m_codegen_Operand, batt_m_codegen_Operand)
BATT_DEFINE_MUT_SLICE_GET(m_codegen_Operand, batt_m_codegen_Operand)
BATT_DEFINE_MUT_SLICE_SUB(m_codegen_Operand, batt_m_codegen_Operand)
BATT_DEFINE_MUT_SLICE_PTR(m_codegen_Operand, batt_m_codegen_Operand)
BATT_DEFINE_NEW_SLICE_CAP(m_codegen_HelperEntry, batt_m_codegen_HelperEntry)
BATT_DEFINE_MUT_SLICE_PUSH(m_codegen_HelperEntry, batt_m_codegen_HelperEntry)
BATT_DEFINE_NEW_SLICE_CAP(m_codegen_LocalSliceOp, batt_m_codegen_LocalSliceOp)
BATT_DEFINE_MUT_SLICE_PUSH(m_codegen_LocalSliceOp, batt_m_codegen_LocalSliceOp)
BATT_DEFINE_NEW_SLICE_CAP(m_codegen_InspectHelper, batt_m_codegen_InspectHelper)
BATT_DEFINE_MUT_SLICE_PUSH(m_codegen_InspectHelper, batt_m_codegen_InspectHelper)
BATT_DEFINE_NEW_SLICE_CAP(m_codegen_OrLeft, batt_m_codegen_OrLeft)
BATT_DEFINE_MUT_SLICE_PUSH(m_codegen_OrLeft, batt_m_codegen_OrLeft)
BATT_DEFINE_MUT_SLICE_PTR(m_codegen_OrLeft, batt_m_codegen_OrLeft)

static const uint8_t _batt_embed_1[] = {
#embed "embeds/e1_test_runner.c"
};
static const uint8_t _batt_embed_0[] = {
#embed "embeds/e0_runtime.h"
};

extern batt_m_util__stack__T_codegen_Branch_Stack batt_m_util__stack__T_codegen_Branch_make(batt_arena *arena);
extern void batt_m_util__stack__T_codegen_Branch_Stack_push(batt_arena *arena, batt_m_util__stack__T_codegen_Branch_Stack *self, batt_m_codegen_Branch v);
extern batt_opt_m_codegen_Branch batt_m_util__stack__T_codegen_Branch_Stack_pop(batt_arena *arena, batt_m_util__stack__T_codegen_Branch_Stack *self);
static batt_m_codegen_CFuncState batt_m_codegen_fn_no_func_state(batt_arena *arena);
static batt_m_cir_VarId batt_m_codegen_Emitter_new_cvar(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text name, batt_text ctype);
static int64_t batt_m_codegen_Emitter_next_seq(batt_arena *arena, batt_m_codegen_Emitter *self);
static batt_m_cir_Expr batt_m_codegen_Emitter_arena_x(batt_arena *arena, const batt_m_codegen_Emitter *self);
static batt_m_cir_Stmt batt_m_codegen_Emitter_stmt(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_cir_StmtNode node);
static batt_m_cir_Stmt batt_m_codegen_Emitter_decl(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_cir_VarId id, batt_m_cir_Expr value);
static void batt_m_codegen_Emitter_hoist(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_cir_Stmt s, batt_m_cir_Timing timing);
static batt_m_cir_Expr batt_m_codegen_Emitter_hoist_value(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text name, batt_text ctype, batt_m_cir_Expr x);
static batt_m_codegen_CPre batt_m_codegen_Emitter_open_pre(batt_arena *arena, batt_m_codegen_Emitter *self);
static batt_m_codegen_CPre batt_m_codegen_Emitter_close_pre(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_CPre outer);
static void batt_m_codegen_fn_move_stmts(batt_arena *arena, const batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *from, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *to);
static void batt_m_codegen_Emitter_flush_pre(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out);
static batt_m_codegen_Operands * batt_m_codegen_fn_operands(batt_arena *arena, int64_t n, bool in_call);
static void batt_m_codegen_Operands_add(batt_arena *arena, batt_m_codegen_Operands *self, batt_m_codegen_Operand o);
static batt_m_codegen_Operand batt_m_codegen_fn_constant(batt_arena *arena, batt_text name);
static batt_m_cir_Expr batt_m_codegen_Operands_at(batt_arena *arena, const batt_m_codegen_Operands *self, int64_t i);
static batt_slice_m_cir_Expr batt_m_codegen_Operands_exprs(batt_arena *arena, const batt_m_codegen_Operands *self);
static bool batt_m_codegen_Emitter_is_read_late(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_codegen_Operand o);
static batt_m_batt_lang__checker_TypeKind batt_m_codegen_Emitter_base_kind(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t);
static void batt_m_codegen_Emitter_hold(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_Operands *ops, int64_t i);
static void batt_m_codegen_Emitter_add_operand(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_Operands *ops, batt_m_codegen_Operand next, batt_m_codegen_CPre own);
static void batt_m_codegen_Emitter_keep_order(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_Operands *ops, batt_slice_i64 ranks);
static batt_m_batt_lang__checker_IrBody batt_m_codegen_fn_no_body(batt_arena *arena);
static batt_m_batt_lang__checker_TypeId batt_m_codegen_fn_underlying_tid(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_TypeId tid);
static bool batt_m_codegen_fn_is_refined_type(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_Type t);
static bool batt_m_codegen_fn_has_any_payload(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt);
static batt_text batt_m_codegen_fn_type_helper_key(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_Type t);
static batt_m_util__diag_Pos batt_m_codegen_fn_no_pos(batt_arena *arena);
static void batt_m_codegen_Emitter_mark_pos(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__diag_Pos pos);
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
static batt_m_cir_Expr batt_m_codegen_Emitter_emit_keep(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t, batt_m_cir_Expr x);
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
static bool batt_m_codegen_fn_func_needs_wrapper(batt_arena *arena, batt_m_batt_lang__checker_FuncInfo fi);
static bool batt_m_codegen_fn_op_needs_wrapper(batt_arena *arena, batt_m_batt_lang__checker_OpInfo op);
static batt_m_codegen_Frame batt_m_codegen_fn_func_frame(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_FuncInfo fi);
static batt_m_codegen_Frame batt_m_codegen_fn_no_frame(batt_arena *arena);
static batt_m_codegen_Frame batt_m_codegen_fn_op_frame(batt_arena *arena, batt_m_batt_lang__checker_OpInfo op, batt_text label);
static batt_m_codegen_Frame batt_m_codegen_fn_anon_frame(batt_arena *arena, batt_m_batt_lang__checker_IrAnonFn f);
static bool batt_m_codegen_fn_has_checked_field(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt);
static void batt_m_codegen_Emitter_emit_refined_decls(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__checker_TypeId ids);
static void batt_m_codegen_Emitter_emit_refined_defs(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__checker_TypeId ids);
static batt_text batt_m_codegen_fn_struct_ctor_params(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_NamedType nt);
static void batt_m_codegen_fn_emit_refined_checked(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_text rkey, batt_text cname);
static void batt_m_codegen_Emitter_set_func_context(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncInfo fi);
static batt_m_codegen_EmittedExpr batt_m_codegen_fn_eexpr(batt_arena *arena, batt_m_cir_Expr x, batt_m_batt_lang__checker_Type typ);
static batt_m_codegen_Operand batt_m_codegen_EmittedExpr_operand(batt_arena *arena, const batt_m_codegen_EmittedExpr *self);
static batt_m_codegen_Operand batt_m_codegen_EmittedPlace_operand(batt_arena *arena, const batt_m_codegen_EmittedPlace *self);
static batt_text batt_m_codegen_Emitter_slice_key(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t);
static batt_text batt_m_codegen_Emitter_slice_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text name, batt_text macro, batt_m_batt_lang__checker_Type t);
static batt_m_cir_Expr batt_m_codegen_Emitter_adapt_slice_ro(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_cir_Expr x, batt_m_batt_lang__checker_Type actual, batt_m_batt_lang__checker_Type target);
static batt_m_cir_Expr batt_m_codegen_Emitter_checked(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_cir_Expr x, batt_m_batt_lang__checker_IrCheck check);
static batt_m_cir_Expr batt_m_codegen_fn_c_payload(batt_arena *arena, batt_text name, batt_m_cir_Expr x);
static batt_m_cir_Expr batt_m_codegen_fn_c_variant(batt_arena *arena, batt_text cname, batt_text vname, batt_m_cir_Expr payload);
static batt_m_cir_Expr batt_m_codegen_fn_c_enum_value(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, int64_t i);
static batt_m_cir_Expr batt_m_codegen_fn_c_opt_none(batt_arena *arena, batt_text opt_ct);
static batt_m_cir_Expr batt_m_codegen_fn_c_opt_some(batt_arena *arena, batt_text opt_ct, batt_m_cir_Expr x);
static bool batt_m_codegen_fn_sig_changes(batt_arena *arena, batt_m_batt_lang__checker_ResolvedSig sig);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_or_else(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrOrElse o);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_or(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_EmittedExpr lr, batt_m_codegen_EmittedExpr rr, batt_m_codegen_CPre own);
static batt_m_cir_Expr batt_m_codegen_Emitter_emit_short_circuit(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrBinary b);
static batt_text batt_m_codegen_fn_arithmetic_name(batt_arena *arena, batt_m_batt_lang__token_Kind op);
static batt_text batt_m_codegen_fn_comparison_text(batt_arena *arena, batt_m_batt_lang__token_Kind op);
static batt_m_cir_Expr batt_m_codegen_Emitter_binary(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__token_Kind op, batt_m_batt_lang__checker_Type t, batt_m_cir_Expr left, batt_m_cir_Expr right);
static batt_m_cir_Expr batt_m_codegen_Emitter_slice_op(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_SliceOp op, batt_m_cir_Expr x, batt_m_batt_lang__checker_Type t);
static batt_m_cir_Expr batt_m_codegen_Emitter_embedded(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t idx, bool is_bytes);
static batt_text batt_m_codegen_Emitter_fnval_name(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid);
static batt_text batt_m_codegen_Emitter_fnval_head(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid);
static batt_text batt_m_codegen_Emitter_emit_fnval_ref(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid);
static bool batt_m_codegen_fn_is_arithmetic(batt_arena *arena, batt_m_batt_lang__token_Kind op);
static batt_text batt_m_codegen_Emitter_wrapper_name(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid);
static batt_text batt_m_codegen_Emitter_callee_name(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid);
static void batt_m_codegen_Emitter_start_fun(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_Signature decl, batt_m_batt_lang__checker_ResolvedSig sig, batt_text receiver);
static batt_text batt_m_codegen_fn_cvar_name(batt_arena *arena, batt_text name, batt_text declared, int64_t i);
static bool batt_m_codegen_fn_is_unnamed(batt_arena *arena, batt_m_batt_lang__ast_Signature decl, int64_t i);
static batt_m_codegen_WrittenFun batt_m_codegen_Emitter_finish_fun(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_Signature decl, batt_m_util__diag_Pos pos, const batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *stmts);
static batt_mut_slice_bool batt_m_codegen_fn_lent_locals(batt_arena *arena, batt_m_batt_lang__checker_IrBody body, batt_m_batt_lang__checker_CheckedProgram prog);
static void batt_m_codegen_fn_mark_lent(batt_arena *arena, batt_mut_slice_bool is_lent, batt_m_batt_lang__checker_IrBody body, batt_m_batt_lang__checker_ExprId place);
static void batt_m_codegen_Emitter_emit_body(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_util__diag_Pos pos);
static void batt_m_codegen_Emitter_emit_steps(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_slice_m_batt_lang__checker_IrStep steps, bool is_caller);
static void batt_m_codegen_Emitter_emit_step(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrStep step, bool is_caller);
static void batt_m_codegen_Emitter_emit_value_check(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrCheck check, batt_m_cir_Expr x, bool is_caller);
static void batt_m_codegen_Emitter_emit_contract(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, int64_t i, batt_text kind, bool is_caller);
static batt_text batt_m_codegen_Emitter_emit_anon_fn(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrAnonFn f);
static batt_text batt_m_codegen_fn_anon_lead(batt_arena *arena, bool uses_arena);
static void batt_m_codegen_Emitter_push_fun(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_text head, batt_m_batt_lang__ast_Signature decl, batt_m_batt_lang__checker_ResolvedSig sig, batt_m_codegen_WrittenFun w, batt_text lead, batt_text lead_nc);
static void batt_m_codegen_Emitter_emit_refined_pred(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt);
static void batt_m_codegen_Emitter_emit_struct_ctor(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt);
static batt_opt_text batt_m_codegen_fn_c_builtin_type_name(batt_arena *arena, batt_text name);
static bool batt_m_codegen_fn_is_c_keyword(batt_arena *arena, batt_text name);
static bool batt_m_codegen_fn_is_c_std_name(batt_arena *arena, batt_text name);
static batt_text batt_m_codegen_fn_c_name(batt_arena *arena, batt_text name);
static bool batt_m_codegen_fn_is_c_reserved_prefix(batt_arena *arena, batt_text name);
static batt_text batt_m_codegen_fn_c_resolved_type(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_Type t);
static batt_text batt_m_codegen_fn_c_opt_type(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_Type t);
static void batt_m_codegen_fn_emit_opt_typedef(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_Type t);
static batt_text batt_m_codegen_fn_c_resolved_return_type(batt_arena *arena, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_ResolvedSig sig);
static void batt_m_codegen_fn_push_param_decl(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_text ctype, batt_text name);
static void batt_m_codegen_fn_push_synthetic_line(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, bool emit_lines, batt_text tag);
static void batt_m_codegen_fn_emit_op_proto(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_EffectOpId id);
static void batt_m_codegen_Emitter_fail_ir(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_text what);
static batt_m_codegen_EmitResult batt_m_codegen_Emitter_finish(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_text code);
static batt_m_cir_Expr batt_m_codegen_Emitter_emit_predicate(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_NamedType nt);
static batt_m_cir_Expr batt_m_codegen_Emitter_emit_condition(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Condition cond, batt_m_util__diag_Pos pos, batt_text what);
static void batt_m_codegen_Emitter_check_ir(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs);
static bool batt_m_codegen_fn_is_ir_call(batt_arena *arena, batt_m_batt_lang__checker_IrNode node);
static void batt_m_codegen_Emitter_start_body(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrBody body, batt_m_util__diag_Pos pos);
static void batt_m_codegen_Emitter_need_value(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_ExprId id);
static void batt_m_codegen_Emitter_need_local(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_LocalId id);
static void batt_m_codegen_Emitter_need_block(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_BlockId id, int64_t user);
static void batt_m_codegen_Emitter_need_pattern(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_ExprId x, batt_m_batt_lang__checker_IrPattern pattern);
static void batt_m_codegen_Emitter_need_item(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_ExprId x, batt_m_batt_lang__checker_IrItem it);
static int64_t batt_m_codegen_fn_item_count(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt);
static bool batt_m_codegen_fn_item_payload(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, int64_t i);
static void batt_m_codegen_Emitter_need_arms(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_ExprId x, batt_slice_m_batt_lang__checker_IrArm arms, int64_t user);
static void batt_m_codegen_Emitter_need_rest(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_IrLetElse s);
static void batt_m_codegen_Emitter_need_pair(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_ExprId x, batt_m_batt_lang__checker_TypeId ret_id, batt_m_batt_lang__checker_IrItemPair pair);
static void batt_m_codegen_Emitter_need_else(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_IrElse other, int64_t user);
static void batt_m_codegen_Emitter_check_ir_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t user, batt_m_batt_lang__checker_IrStmt st);
static bool batt_m_codegen_Emitter_is_writable(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ExprId id);
static void batt_m_codegen_Emitter_need_paths(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos);
static void batt_m_codegen_Emitter_need_order(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_slice_m_batt_lang__checker_IrStep steps, int64_t limit);
static int64_t batt_m_codegen_Emitter_count_args(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_mut_slice_i64 counts, batt_slice_m_batt_lang__checker_IrStep steps, int64_t first, bool is_here);
static void batt_m_codegen_Emitter_count_step(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_mut_slice_i64 counts, int64_t i);
static void batt_m_codegen_Emitter_need_steps(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_text what, int64_t count, bool is_needed);
static void batt_m_codegen_Emitter_need_check(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_IrCheck check, batt_m_batt_lang__checker_Type t);
static void batt_m_codegen_Emitter_need_index(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_text what, int64_t i, int64_t n);
static void batt_m_codegen_Emitter_need_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_ExprId x);
static void batt_m_codegen_Emitter_need_args(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_slice_m_batt_lang__checker_ExprId args, batt_m_batt_lang__checker_ResolvedSig sig, batt_text callee);
static batt_m_batt_lang__checker_NamedType batt_m_codegen_Emitter_base_type(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExpr e);
static void batt_m_codegen_Emitter_check_ir_op(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_IrOpCall c);
static void batt_m_codegen_Emitter_check_ir_sub(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_IrSub s);
static void batt_m_codegen_Emitter_check_ir_interp(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_IrInterpValue v);
static void batt_m_codegen_Emitter_need_slice(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_ExprId x);
static void batt_m_codegen_Emitter_need_anon_sig(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrAnonFn f);
static void batt_m_codegen_Emitter_check_ir_expr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static batt_opt_m_batt_lang__checker_ExprId batt_m_codegen_fn_ir_inner(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static bool batt_m_codegen_fn_is_ir_place(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static bool batt_m_codegen_fn_is_ir_lvalue(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static bool batt_m_codegen_fn_ir_takes_place(batt_arena *arena, batt_m_batt_lang__checker_IrNode node);
static void batt_m_codegen_CNames_take(batt_arena *arena, batt_m_codegen_CNames *self, batt_text name);
static bool batt_m_codegen_CNames_are_free(batt_arena *arena, const batt_m_codegen_CNames *self, batt_slice_text names);
static void batt_m_codegen_CNames_take_all_in(batt_arena *arena, batt_m_codegen_CNames *self, batt_text code);
static batt_slice_text batt_m_codegen_fn_names_of_type(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, batt_text cname, batt_text key);
static batt_m_batt_lang__checker_NamedType batt_m_codegen_CNames_name_type(batt_arena *arena, batt_m_codegen_CNames *self, batt_m_batt_lang__checker_NamedType nt);
static batt_m_batt_lang__checker_FuncInfo batt_m_codegen_CNames_name_func(batt_arena *arena, batt_m_codegen_CNames *self, batt_m_batt_lang__checker_FuncInfo fi, batt_text base);
static void batt_m_codegen_CNames_take_fixed(batt_arena *arena, batt_m_codegen_CNames *self, batt_m_batt_lang__checker_CheckedProgram prog);
static bool batt_m_codegen_fn_is_builtin_name(batt_arena *arena, batt_text name);
static void batt_m_codegen_fn_emit_runtime_header(batt_arena *arena, batt_m_util__strbuf_StrBuf *b);
static batt_m_codegen_Emitter * batt_m_codegen_fn_new_emitter(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, bool emit_lines);
static void batt_m_codegen_Emitter_emit_func_wrapper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_FuncId fi_idx);
static void batt_m_codegen_Emitter_emit_early_decls(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b);
static void batt_m_codegen_Emitter_emit_func_def(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_FuncId fi_idx, bool is_extern);
static batt_text batt_m_codegen_Emitter_self_ctype(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncInfo fi);
static bool batt_m_codegen_fn_contains_type(batt_arena *arena, batt_slice_m_batt_lang__checker_TypeId ids, batt_m_batt_lang__checker_TypeId target);
static batt_slice_m_batt_lang__checker_TypeId batt_m_codegen_fn_private_type_ids(batt_arena *arena, batt_slice_m_batt_lang__checker_TypeId all_ids, batt_slice_m_batt_lang__checker_TypeId pub_ids);
static batt_slice_m_batt_lang__checker_ModuleId batt_m_codegen_fn_members_of(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_ModuleId home_idx);
static batt_slice_m_batt_lang__checker_FuncId batt_m_codegen_fn_sorted_ids(batt_arena *arena, batt_slice_m_batt_lang__checker_FuncId ids);
static batt_m_codegen_Includes batt_m_codegen_fn_make_includes(batt_arena *arena, const batt_m_codegen_Emitter *em);
static void batt_m_codegen_Includes_add(batt_arena *arena, batt_m_codegen_Includes *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_ModuleId id);
static void batt_m_codegen_Includes_add_all(batt_arena *arena, batt_m_codegen_Includes *self, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__checker_ModuleId ids);
static void batt_m_codegen_Emitter_emit_op_wrapper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt, batt_m_batt_lang__checker_OpInfo op);
static void batt_m_codegen_Emitter_emit_checked_opt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_OpInfo op, batt_text opt_ct, batt_m_cir_Expr call);
static void batt_m_codegen_fn_emit_opaque_decl(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt);
static void batt_m_codegen_Emitter_emit_func_proto(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_FuncInfo fi);
static void batt_m_codegen_Emitter_emit_source_body(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__checker_ModuleId members, batt_slice_m_batt_lang__checker_TypeId main_types, batt_slice_m_batt_lang__checker_FuncId main_funcs);
static batt_opt_m_cir_Stmt batt_m_codegen_Emitter_check_stmt(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrCheck check, batt_m_cir_Expr x, bool is_caller);
static void batt_m_codegen_Emitter_push_check(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrCheck check, batt_m_cir_Expr x);
static bool batt_m_codegen_Emitter_keeps_returned(batt_arena *arena, const batt_m_codegen_Emitter *self);
static batt_m_cir_Expr batt_m_codegen_Emitter_kept(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t, batt_m_cir_Expr x);
static void batt_m_codegen_Emitter_emit_body_end(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_util__diag_Pos pos);
static void batt_m_codegen_Emitter_emit_stmts(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_BlockId block);
static batt_m_cir_Block batt_m_codegen_Emitter_emit_block(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_BlockId block);
static batt_m_cir_Block batt_m_codegen_Emitter_emit_loop_body(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_cir_LoopId id, batt_m_batt_lang__checker_BlockId block);
static batt_m_cir_LoopId batt_m_codegen_Emitter_new_loop(batt_arena *arena, batt_m_codegen_Emitter *self);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_value(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ExprId id);
static bool batt_m_codegen_fn_body_leaves_block(batt_arena *arena, batt_m_batt_lang__checker_IrBody body, batt_m_batt_lang__checker_BlockId block);
static batt_m_cir_VarId batt_m_codegen_Emitter_new_local(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_LocalId id);
static batt_m_codegen_Matched batt_m_codegen_Emitter_emit_matched(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_ExprId id);
static batt_m_cir_Expr batt_m_codegen_Emitter_emit_matched_var(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_text ctype, batt_m_cir_Expr x);
static batt_m_cir_Expr batt_m_codegen_Matched_value(batt_arena *arena, const batt_m_codegen_Matched *self);
static batt_m_cir_Expr batt_m_codegen_Matched_tag(batt_arena *arena, const batt_m_codegen_Matched *self);
static batt_text batt_m_codegen_Matched_item(batt_arena *arena, const batt_m_codegen_Matched *self, int64_t i);
static batt_m_cir_Expr batt_m_codegen_Matched_payload(batt_arena *arena, const batt_m_codegen_Matched *self, int64_t i);
static batt_m_cir_Expr batt_m_codegen_Matched_is(batt_arena *arena, const batt_m_codegen_Matched *self, int64_t i);
static batt_m_cir_Expr batt_m_codegen_Matched_is_not(batt_arena *arena, const batt_m_codegen_Matched *self, int64_t i);
static batt_m_cir_Expr batt_m_codegen_Matched_is_one_of(batt_arena *arena, const batt_m_codegen_Matched *self, batt_slice_m_batt_lang__checker_IrItem items);
static void batt_m_codegen_Emitter_emit_payload(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_codegen_Matched m, batt_m_batt_lang__checker_IrItem it);
static batt_m_cir_Block batt_m_codegen_Emitter_emit_arm(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_Matched m, batt_m_batt_lang__checker_IrArm arm);
static batt_m_cir_Stmt batt_m_codegen_Emitter_if_stmt(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_cir_Expr cond, batt_m_cir_Block then);
static batt_m_cir_Expr batt_m_codegen_Emitter_emit_opt_var(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_codegen_EmittedExpr val);
static batt_m_codegen_Branch batt_m_codegen_Emitter_emit_if_branch(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrIf s);
static batt_m_codegen_Branch batt_m_codegen_Emitter_emit_if_let_branch(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrIfLet s);
static void batt_m_codegen_Emitter_emit_ifs(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_StmtId first);
static batt_slice_m_cir_Stmt batt_m_codegen_fn_with_last(batt_arena *arena, const batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *list, batt_m_cir_Stmt last);
static bool batt_m_codegen_fn_has_loop_break(batt_arena *arena, batt_m_batt_lang__checker_IrBody body, batt_m_batt_lang__checker_BlockId block);
static bool batt_m_codegen_fn_any_loop_break(batt_arena *arena, batt_m_batt_lang__checker_IrBody body, batt_slice_m_batt_lang__checker_IrArm arms);
static bool batt_m_codegen_fn_else_has_loop_break(batt_arena *arena, batt_m_batt_lang__checker_IrBody body, batt_m_batt_lang__checker_IrElse other);
static bool batt_m_codegen_fn_stmt_has_loop_break(batt_arena *arena, batt_m_batt_lang__checker_IrBody body, batt_m_batt_lang__checker_StmtId id);
static void batt_m_codegen_Emitter_push_return(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_cir_Expr x);
static void batt_m_codegen_Emitter_emit_return_val(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_cir_Expr x);
static void batt_m_codegen_Emitter_emit_return_opt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_codegen_EmittedExpr r);
static void batt_m_codegen_Emitter_emit_return_none(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out);
static void batt_m_codegen_Emitter_emit_return_item(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_codegen_Matched m, batt_m_batt_lang__checker_NamedType ret, batt_m_batt_lang__checker_IrItemPair pair);
static void batt_m_codegen_Emitter_emit_let_else(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrLetElse s, batt_m_batt_lang__checker_IrItem it);
static void batt_m_codegen_Emitter_emit_taken(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_codegen_Matched m, batt_slice_m_batt_lang__checker_IrArm arms);
static void batt_m_codegen_Emitter_emit_opt_let_else(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrLetElse s, batt_m_batt_lang__checker_IrSome some);
static bool batt_m_codegen_fn_is_plain_read(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static void batt_m_codegen_Emitter_emit_arms_in_turn(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_codegen_Matched m, batt_slice_m_batt_lang__checker_IrArm arms);
static batt_m_cir_Expr batt_m_codegen_Emitter_emit_looked_at(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ExprId id);
static void batt_m_codegen_Emitter_emit_match(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrMatch s);
static batt_m_cir_Stmt batt_m_codegen_Emitter_emit_switch(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_Matched m, batt_slice_m_batt_lang__checker_IrArm arms);
static void batt_m_codegen_Emitter_emit_let(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrLet s);
static batt_m_cir_Expr batt_m_codegen_AssignPlace_at(batt_arena *arena, const batt_m_codegen_AssignPlace *self, batt_m_cir_Expr base);
static int64_t batt_m_codegen_fn_count_fields(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static batt_m_codegen_AssignPlace batt_m_codegen_Emitter_emit_assign_place(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ExprId id);
static batt_slice_text batt_m_codegen_fn_reversed(batt_arena *arena, batt_slice_text names);
static void batt_m_codegen_Emitter_emit_assign(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrAssign s);
static batt_m_cir_Stmt batt_m_codegen_Emitter_emit_while(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrWhile s);
static void batt_m_codegen_Emitter_emit_range(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrRange s);
static batt_m_cir_VarId batt_m_codegen_Emitter_new_counter(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_LocalId local, int64_t seq);
static void batt_m_codegen_Emitter_emit_each(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrEach s);
static void batt_m_codegen_Emitter_emit_assert(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrAssert s);
static void batt_m_codegen_Emitter_emit_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_StmtId id);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_ir(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static batt_m_codegen_EmittedPlace batt_m_codegen_Emitter_emit_ir_place(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static void batt_m_codegen_Emitter_emit_ir_chain(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static batt_m_codegen_EmittedPlace batt_m_codegen_Emitter_emit_ir_place_node(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static void batt_m_codegen_Emitter_emit_operand(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_Operands *ops, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static void batt_m_codegen_Emitter_emit_operand_as(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_Operands *ops, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_Type t, batt_m_batt_lang__checker_IrCheck check);
static batt_m_cir_Expr batt_m_codegen_Emitter_emit_ir_as(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_Type t);
static void batt_m_codegen_Emitter_emit_ir_args(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_Operands *ops, batt_m_batt_lang__checker_IrExprs exprs, batt_slice_m_batt_lang__checker_ExprId args, batt_m_batt_lang__checker_ResolvedSig sig);
static batt_slice_m_cir_Expr batt_m_codegen_Emitter_with_arena(batt_arena *arena, const batt_m_codegen_Emitter *self, const batt_m_codegen_Operands *ops);
static batt_m_cir_Expr batt_m_codegen_Emitter_emit_ir_recv(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, bool arrow);
static batt_m_codegen_Operand batt_m_codegen_Emitter_emit_recv_ptr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, bool arrow, bool mutates);
static batt_m_cir_Expr batt_m_codegen_Emitter_boxed(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_cir_Expr x, batt_m_batt_lang__checker_TypeId tid);
static batt_m_cir_Expr batt_m_codegen_Emitter_call_func(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid, const batt_m_codegen_Operands *ops);
static batt_m_cir_Expr batt_m_codegen_Emitter_builtin(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_NamedType nt, batt_m_batt_lang__checker_OpInfo op, const batt_m_codegen_Operands *ops);
static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_ir_node(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id);
static batt_m_cir_Expr batt_m_codegen_Emitter_emit_push(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrPush p);
static batt_m_cir_Expr batt_m_codegen_Emitter_emit_node(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrExpr e);
static batt_m_codegen_Operands * batt_m_codegen_Emitter_emit_sub(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrSub s);
static batt_m_cir_Expr batt_m_codegen_Emitter_built_slice(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_cir_Expr x, batt_m_batt_lang__checker_Type t);
static batt_m_cir_Expr batt_m_codegen_Emitter_emit_slice_of(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrSliceOf l, batt_m_batt_lang__checker_Type t);
static batt_m_cir_Expr batt_m_codegen_Emitter_emit_to_text(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrInterpValue v);
static batt_m_cir_Expr batt_m_codegen_Emitter_emit_interp(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrInterp p);
static batt_m_cir_Expr batt_m_codegen_Emitter_emit_struct(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_NamedType nt, batt_slice_m_batt_lang__checker_IrFieldInit inits);
static batt_m_codegen_Verifier batt_m_codegen_fn_new_verifier(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog);
static void batt_m_codegen_Verifier_fail(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_util__diag_Pos pos, batt_text what);
static void batt_m_codegen_Verifier_need(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_util__diag_Pos pos, batt_text what, int64_t i, int64_t n);
static void batt_m_codegen_Verifier_need_type(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_util__diag_Pos pos, batt_text what, batt_m_batt_lang__checker_Type t);
static void batt_m_codegen_Verifier_need_sig(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_util__diag_Pos pos, batt_text what, batt_m_batt_lang__checker_ResolvedSig sig);
static void batt_m_codegen_Verifier_need_params(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_util__diag_Pos pos, batt_text what, batt_m_batt_lang__ast_Signature decl, batt_m_batt_lang__checker_ResolvedSig sig);
static void batt_m_codegen_Verifier_need_types(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_util__diag_Pos pos, batt_text what, batt_slice_m_batt_lang__checker_TypeId ids, batt_m_batt_lang__checker_ModuleId owner);
static void batt_m_codegen_Verifier_need_funcs(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_util__diag_Pos pos, batt_text what, batt_slice_m_batt_lang__checker_FuncId ids, batt_m_batt_lang__checker_ModuleId owner);
static void batt_m_codegen_Verifier_need_modules(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_util__diag_Pos pos, batt_text what, batt_slice_m_batt_lang__checker_ModuleId ids);
static void batt_m_codegen_Verifier_need_method(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_util__diag_Pos pos, const batt_m_batt_lang__checker_NamedType *nt, batt_m_batt_lang__checker_OpInfo op);
static void batt_m_codegen_Verifier_check_type(batt_arena *arena, batt_m_codegen_Verifier *self, int64_t i);
static void batt_m_codegen_Verifier_check_bases(batt_arena *arena, batt_m_codegen_Verifier *self, int64_t i);
static void batt_m_codegen_Verifier_check_func(batt_arena *arena, batt_m_codegen_Verifier *self, int64_t i);
static bool batt_m_codegen_fn_is_in_header(batt_arena *arena, batt_m_batt_lang__ast_HeaderFile h, batt_text name);
static bool batt_m_codegen_Verifier_is_loaded_home(batt_arena *arena, const batt_m_codegen_Verifier *self, const batt_m_batt_lang__checker_ModuleInfo *m);
static bool batt_m_codegen_Verifier_can_be_in_header(batt_arena *arena, const batt_m_codegen_Verifier *self, const batt_m_batt_lang__checker_ModuleInfo *m);
static void batt_m_codegen_Verifier_check_module(batt_arena *arena, batt_m_codegen_Verifier *self, int64_t i);
static void batt_m_codegen_Verifier_check_effect(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_batt_lang__checker_EffectInfo eff);
static void batt_m_codegen_Verifier_need_operation(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_batt_lang__checker_EffectInfo eff, batt_m_batt_lang__ast_OperationDecl d, batt_m_batt_lang__checker_EffectOpId id);
static bool batt_m_codegen_Verifier_is_listed(batt_arena *arena, const batt_m_codegen_Verifier *self, batt_m_batt_lang__checker_ModuleId id);
static void batt_m_codegen_Verifier_check_lists(batt_arena *arena, batt_m_codegen_Verifier *self);
static batt_opt_m_util__diag_Diag batt_m_codegen_fn_find_bad_id(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog);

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

static inline batt_m_util__chunk_chain__T_cir_Var_ChunkChain *_batt_new_m_util__chunk_chain__T_cir_Var_ChunkChain(batt_arena *arena, batt_m_util__chunk_chain__T_cir_Var_ChunkChain val) {
    batt_m_util__chunk_chain__T_cir_Var_ChunkChain *p = BATT_ARENA_NEW(arena, batt_m_util__chunk_chain__T_cir_Var_ChunkChain);
    *p = val;
    return p;
}

static inline batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *_batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(batt_arena *arena, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain val) {
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *p = BATT_ARENA_NEW(arena, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain);
    *p = val;
    return p;
}

static inline batt_m_codegen_Operands *_batt_new_m_codegen_Operands(batt_arena *arena, batt_m_codegen_Operands val) {
    batt_m_codegen_Operands *p = BATT_ARENA_NEW(arena, batt_m_codegen_Operands);
    *p = val;
    return p;
}

static inline batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain *_batt_new_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain val) {
    batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain *p = BATT_ARENA_NEW(arena, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain);
    *p = val;
    return p;
}

static inline batt_m_batt_lang__checker_IrPaths *_batt_new_m_batt_lang__checker_IrPaths(batt_arena *arena, batt_m_batt_lang__checker_IrPaths val) {
    batt_m_batt_lang__checker_IrPaths *p = BATT_ARENA_NEW(arena, batt_m_batt_lang__checker_IrPaths);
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

static inline batt_m_util__stack__T_codegen_Branch_Stack *_batt_new_m_util__stack__T_codegen_Branch_Stack(batt_arena *arena, batt_m_util__stack__T_codegen_Branch_Stack val) {
    batt_m_util__stack__T_codegen_Branch_Stack *p = BATT_ARENA_NEW(arena, batt_m_util__stack__T_codegen_Branch_Stack);
    *p = val;
    return p;
}

static inline batt_m_cir_Stmt *_batt_new_m_cir_Stmt(batt_arena *arena, batt_m_cir_Stmt val) {
    batt_m_cir_Stmt *p = BATT_ARENA_NEW(arena, batt_m_cir_Stmt);
    *p = val;
    return p;
}

static inline batt_m_util__chunk_chain__T_batt_lang__checker_ExprId_ChunkChain *_batt_new_m_util__chunk_chain__T_batt_lang__checker_ExprId_ChunkChain(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_ExprId_ChunkChain val) {
    batt_m_util__chunk_chain__T_batt_lang__checker_ExprId_ChunkChain *p = BATT_ARENA_NEW(arena, batt_m_util__chunk_chain__T_batt_lang__checker_ExprId_ChunkChain);
    *p = val;
    return p;
}

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_codegen_Operands_add(batt_arena *arena, batt_m_codegen_Operands *self, batt_m_codegen_Operand o, const char *, int) {
    batt_m_codegen_Operands_add(arena, self, o);
}
#else
static inline void _batt_call_fn_batt_m_codegen_Operands_add(batt_arena *arena, batt_m_codegen_Operands *self, batt_m_codegen_Operand o, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((self->len < (int64_t)(*(&self->list))->len), "requires failed: add", _batt_file, _batt_line);
    batt_m_codegen_Operands_add(arena, self, o);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_cir_Expr _batt_call_fn_batt_m_codegen_Operands_at(batt_arena *arena, const batt_m_codegen_Operands *self, int64_t i, const char *, int) {
    return batt_m_codegen_Operands_at(arena, self, i);
}
#else
static inline batt_m_cir_Expr _batt_call_fn_batt_m_codegen_Operands_at(batt_arena *arena, const batt_m_codegen_Operands *self, int64_t i, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((i >= INT64_C(0)) && (i < self->len)), "requires failed: at", _batt_file, _batt_line);
    return batt_m_codegen_Operands_at(arena, self, i);
}
#endif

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
static inline void _batt_call_fn_batt_m_codegen_fn_emit_op_proto(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_EffectOpId id, const char *, int) {
    batt_m_codegen_fn_emit_op_proto(arena, b, types, id);
}
#else
static inline void _batt_call_fn_batt_m_codegen_fn_emit_op_proto(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_EffectOpId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_Types_has(arena, &types, id.owner), "requires failed: emit_op_proto", _batt_file, _batt_line);
    batt_m_codegen_fn_emit_op_proto(arena, b, types, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_codegen_Emitter_need_item(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_ExprId x, batt_m_batt_lang__checker_IrItem it, const char *, int) {
    batt_m_codegen_Emitter_need_item(arena, self, pos, x, it);
}
#else
static inline void _batt_call_fn_batt_m_codegen_Emitter_need_item(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_ExprId x, batt_m_batt_lang__checker_IrItem it, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &(&self->body)->exprs, x), "requires failed: need_item", _batt_file, _batt_line);
    batt_m_codegen_Emitter_need_item(arena, self, pos, x, it);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_codegen_Emitter_need_pair(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_ExprId x, batt_m_batt_lang__checker_TypeId ret_id, batt_m_batt_lang__checker_IrItemPair pair, const char *, int) {
    batt_m_codegen_Emitter_need_pair(arena, self, pos, x, ret_id, pair);
}
#else
static inline void _batt_call_fn_batt_m_codegen_Emitter_need_pair(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_ExprId x, batt_m_batt_lang__checker_TypeId ret_id, batt_m_batt_lang__checker_IrItemPair pair, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &(&self->body)->exprs, x), "requires failed: need_pair", _batt_file, _batt_line);
    batt_m_codegen_Emitter_need_pair(arena, self, pos, x, ret_id, pair);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline bool _batt_call_fn_batt_m_codegen_Emitter_is_writable(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ExprId id, const char *, int) {
    return batt_m_codegen_Emitter_is_writable(arena, self, id);
}
#else
static inline bool _batt_call_fn_batt_m_codegen_Emitter_is_writable(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ExprId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &(&self->body)->exprs, id), "requires failed: is_writable", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_is_writable(arena, self, id);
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
static inline batt_m_codegen_Matched _batt_call_fn_batt_m_codegen_Emitter_emit_matched(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_ExprId id, const char *, int) {
    return batt_m_codegen_Emitter_emit_matched(arena, self, out, id);
}
#else
static inline batt_m_codegen_Matched _batt_call_fn_batt_m_codegen_Emitter_emit_matched(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_ExprId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &(&self->body)->exprs, id), "requires failed: emit_matched", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_matched(arena, self, out, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_cir_Expr _batt_call_fn_batt_m_codegen_Matched_is_one_of(batt_arena *arena, const batt_m_codegen_Matched *self, batt_slice_m_batt_lang__checker_IrItem items, const char *, int) {
    return batt_m_codegen_Matched_is_one_of(arena, self, items);
}
#else
static inline batt_m_cir_Expr _batt_call_fn_batt_m_codegen_Matched_is_one_of(batt_arena *arena, const batt_m_codegen_Matched *self, batt_slice_m_batt_lang__checker_IrItem items, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)items->len > INT64_C(0)), "requires failed: is_one_of", _batt_file, _batt_line);
    return batt_m_codegen_Matched_is_one_of(arena, self, items);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline bool _batt_call_fn_batt_m_codegen_fn_is_plain_read(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *, int) {
    return batt_m_codegen_fn_is_plain_read(arena, exprs, id);
}
#else
static inline bool _batt_call_fn_batt_m_codegen_fn_is_plain_read(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &exprs, id), "requires failed: is_plain_read", _batt_file, _batt_line);
    return batt_m_codegen_fn_is_plain_read(arena, exprs, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_codegen_fn_count_fields(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *, int) {
    return batt_m_codegen_fn_count_fields(arena, exprs, id);
}
#else
static inline int64_t _batt_call_fn_batt_m_codegen_fn_count_fields(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &exprs, id), "requires failed: count_fields", _batt_file, _batt_line);
    return batt_m_codegen_fn_count_fields(arena, exprs, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_codegen_AssignPlace _batt_call_fn_batt_m_codegen_Emitter_emit_assign_place(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ExprId id, const char *, int) {
    return batt_m_codegen_Emitter_emit_assign_place(arena, self, id);
}
#else
static inline batt_m_codegen_AssignPlace _batt_call_fn_batt_m_codegen_Emitter_emit_assign_place(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ExprId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &(&self->body)->exprs, id), "requires failed: emit_assign_place", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_assign_place(arena, self, id);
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
static inline batt_m_cir_Expr _batt_call_fn_batt_m_codegen_Emitter_emit_ir_as(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_Type t, const char *, int) {
    return batt_m_codegen_Emitter_emit_ir_as(arena, self, exprs, id, t);
}
#else
static inline batt_m_cir_Expr _batt_call_fn_batt_m_codegen_Emitter_emit_ir_as(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_Type t, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &exprs, id), "requires failed: emit_ir_as", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_ir_as(arena, self, exprs, id, t);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_codegen_Emitter_emit_ir_args(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_Operands *ops, batt_m_batt_lang__checker_IrExprs exprs, batt_slice_m_batt_lang__checker_ExprId args, batt_m_batt_lang__checker_ResolvedSig sig, const char *, int) {
    batt_m_codegen_Emitter_emit_ir_args(arena, self, ops, exprs, args, sig);
}
#else
static inline void _batt_call_fn_batt_m_codegen_Emitter_emit_ir_args(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_Operands *ops, batt_m_batt_lang__checker_IrExprs exprs, batt_slice_m_batt_lang__checker_ExprId args, batt_m_batt_lang__checker_ResolvedSig sig, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)args->len == batt_add_i64((int64_t)sig.effect_params->len, (int64_t)sig.pure_params->len)), "requires failed: emit_ir_args", _batt_file, _batt_line);
    batt_m_codegen_Emitter_emit_ir_args(arena, self, ops, exprs, args, sig);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_cir_Expr _batt_call_fn_batt_m_codegen_Emitter_emit_ir_recv(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, bool arrow, const char *, int) {
    return batt_m_codegen_Emitter_emit_ir_recv(arena, self, exprs, id, arrow);
}
#else
static inline batt_m_cir_Expr _batt_call_fn_batt_m_codegen_Emitter_emit_ir_recv(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, bool arrow, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &exprs, id), "requires failed: emit_ir_recv", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_ir_recv(arena, self, exprs, id, arrow);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_codegen_Operand _batt_call_fn_batt_m_codegen_Emitter_emit_recv_ptr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, bool arrow, bool mutates, const char *, int) {
    return batt_m_codegen_Emitter_emit_recv_ptr(arena, self, exprs, id, arrow, mutates);
}
#else
static inline batt_m_codegen_Operand _batt_call_fn_batt_m_codegen_Emitter_emit_recv_ptr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, bool arrow, bool mutates, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, &exprs, id), "requires failed: emit_recv_ptr", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_emit_recv_ptr(arena, self, exprs, id, arrow, mutates);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_cir_Expr _batt_call_fn_batt_m_codegen_Emitter_call_func(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid, const batt_m_codegen_Operands *ops, const char *, int) {
    return batt_m_codegen_Emitter_call_func(arena, self, fid, ops);
}
#else
static inline batt_m_cir_Expr _batt_call_fn_batt_m_codegen_Emitter_call_func(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid, const batt_m_codegen_Operands *ops, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_Funcs_has(arena, &(&self->prog)->funcs, fid), "requires failed: call_func", _batt_file, _batt_line);
    return batt_m_codegen_Emitter_call_func(arena, self, fid, ops);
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

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_codegen_Verifier_check_type(batt_arena *arena, batt_m_codegen_Verifier *self, int64_t i, const char *, int) {
    batt_m_codegen_Verifier_check_type(arena, self, i);
}
#else
static inline void _batt_call_fn_batt_m_codegen_Verifier_check_type(batt_arena *arena, batt_m_codegen_Verifier *self, int64_t i, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((((i >= INT64_C(0)) && (i < batt_m_batt_lang__checker_Types_len(arena, &(&self->prog)->types))) && (i < (int64_t)(*(&(&self->prog)->type_pos))->len)), "requires failed: check_type", _batt_file, _batt_line);
    batt_m_codegen_Verifier_check_type(arena, self, i);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_codegen_Verifier_check_bases(batt_arena *arena, batt_m_codegen_Verifier *self, int64_t i, const char *, int) {
    batt_m_codegen_Verifier_check_bases(arena, self, i);
}
#else
static inline void _batt_call_fn_batt_m_codegen_Verifier_check_bases(batt_arena *arena, batt_m_codegen_Verifier *self, int64_t i, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((((i >= INT64_C(0)) && (i < batt_m_batt_lang__checker_Types_len(arena, &(&self->prog)->types))) && (i < (int64_t)(*(&(&self->prog)->type_pos))->len)), "requires failed: check_bases", _batt_file, _batt_line);
    batt_m_codegen_Verifier_check_bases(arena, self, i);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_codegen_Verifier_check_func(batt_arena *arena, batt_m_codegen_Verifier *self, int64_t i, const char *, int) {
    batt_m_codegen_Verifier_check_func(arena, self, i);
}
#else
static inline void _batt_call_fn_batt_m_codegen_Verifier_check_func(batt_arena *arena, batt_m_codegen_Verifier *self, int64_t i, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((i >= INT64_C(0)) && (i < batt_m_batt_lang__checker_Funcs_len(arena, &(&self->prog)->funcs))), "requires failed: check_func", _batt_file, _batt_line);
    batt_m_codegen_Verifier_check_func(arena, self, i);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline bool _batt_call_fn_batt_m_codegen_Verifier_is_loaded_home(batt_arena *arena, const batt_m_codegen_Verifier *self, const batt_m_batt_lang__checker_ModuleInfo *m, const char *, int) {
    return batt_m_codegen_Verifier_is_loaded_home(arena, self, m);
}
#else
static inline bool _batt_call_fn_batt_m_codegen_Verifier_is_loaded_home(batt_arena *arena, const batt_m_codegen_Verifier *self, const batt_m_batt_lang__checker_ModuleInfo *m, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_batt_lang__checker_ModuleId_is_none(arena, &m->home) || batt_m_batt_lang__checker_Modules_has(arena, &(&self->prog)->modules, m->home)), "requires failed: is_loaded_home", _batt_file, _batt_line);
    return batt_m_codegen_Verifier_is_loaded_home(arena, self, m);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_codegen_Verifier_check_module(batt_arena *arena, batt_m_codegen_Verifier *self, int64_t i, const char *, int) {
    batt_m_codegen_Verifier_check_module(arena, self, i);
}
#else
static inline void _batt_call_fn_batt_m_codegen_Verifier_check_module(batt_arena *arena, batt_m_codegen_Verifier *self, int64_t i, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((i >= INT64_C(0)) && (i < batt_m_batt_lang__checker_Modules_len(arena, &(&self->prog)->modules))), "requires failed: check_module", _batt_file, _batt_line);
    batt_m_codegen_Verifier_check_module(arena, self, i);
}
#endif

batt_m_util__stack__T_codegen_Branch_Stack batt_m_util__stack__T_codegen_Branch_make(batt_arena *arena) {
    return (batt_m_util__stack__T_codegen_Branch_Stack){
        .data = _batt_new_slice_cap_m_codegen_Branch(arena, INT64_C(16), __FILE__, __LINE__),
        .count = INT64_C(0),
    };
}

void batt_m_util__stack__T_codegen_Branch_Stack_push(batt_arena *arena, batt_m_util__stack__T_codegen_Branch_Stack *self, batt_m_codegen_Branch v) {
    if (self->count < (int64_t)(*(&self->data))->len) {
        _batt_mut_slice_set_m_codegen_Branch(self->data, self->count, v, __FILE__, __LINE__);
        self->count = batt_add_i64(self->count, INT64_C(1));
        return;
    }
    if ((int64_t)(*(&self->data))->len == (int64_t)(*(&self->data))->cap) {
        batt_mut_slice_m_codegen_Branch next = _batt_new_slice_cap_m_codegen_Branch(arena, batt_mul_i64((int64_t)(*(&self->data))->cap, INT64_C(2)), __FILE__, __LINE__);
        {
            batt_mut_slice_m_codegen_Branch _batt_it_0 = self->data;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_codegen_Branch x = _batt_it_0->ptr[_batt_i_0];
                _batt_mut_slice_push_m_codegen_Branch(next, x, __FILE__, __LINE__);
            }
        }
        self->data = next;
    }
    _batt_mut_slice_push_m_codegen_Branch(*(&self->data), v, __FILE__, __LINE__);
    self->count = batt_add_i64(self->count, INT64_C(1));
}

batt_opt_m_codegen_Branch batt_m_util__stack__T_codegen_Branch_Stack_pop(batt_arena *, batt_m_util__stack__T_codegen_Branch_Stack *self) {
    if (self->count == INT64_C(0)) {
        return (batt_opt_m_codegen_Branch){ .ok = false };
    }
    self->count = batt_sub_i64(self->count, INT64_C(1));
    return (batt_opt_m_codegen_Branch){ .ok = true, .value = _batt_mut_slice_get_m_codegen_Branch(self->data, self->count, __FILE__, __LINE__) };
}

batt_m_codegen_NamedResult batt_m_codegen_with_c_names(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog) {
    {
        batt_opt_m_util__diag_Diag _batt_m_0 = batt_m_codegen_fn_find_bad_id(arena, prog);
        if (_batt_m_0.ok) {
            batt_m_util__diag_Diag bad = _batt_m_0.value;
            return (batt_m_codegen_NamedResult){ .tag = batt_m_codegen_NamedResult_tag_Err, .data = { .Err = bad } };
        }
    }
    batt_m_codegen_CNames *names = _batt_new_m_codegen_CNames(arena, (batt_m_codegen_CNames){
        .taken = _batt_new_m_util__text_hash_map__V_i64_TextHashMap(arena, batt_m_util__text_hash_map__V_i64_make(arena)),
    });
    batt_m_codegen_CNames_take_fixed(arena, names, prog);
    batt_mut_slice_m_batt_lang__checker_NamedType types = _batt_new_slice_cap_m_batt_lang__checker_NamedType(arena, batt_m_batt_lang__checker_Types_len(arena, &prog.types), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_NamedType _batt_it_1 = prog.types.list;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_NamedType nt = _batt_it_1->ptr[_batt_i_1];
            _batt_mut_slice_push_m_batt_lang__checker_NamedType(types, nt, __FILE__, __LINE__);
        }
    }
    batt_mut_slice_m_batt_lang__checker_FuncInfo funcs = _batt_new_slice_cap_m_batt_lang__checker_FuncInfo(arena, batt_m_batt_lang__checker_Funcs_len(arena, &prog.funcs), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_FuncInfo _batt_it_2 = prog.funcs.list;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__checker_FuncInfo fi = _batt_it_2->ptr[_batt_i_2];
            _batt_mut_slice_push_m_batt_lang__checker_FuncInfo(funcs, fi, __FILE__, __LINE__);
        }
    }
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_3 = prog.modules.list;
        for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
            batt_m_batt_lang__checker_ModuleInfo m = _batt_it_3->ptr[_batt_i_3];
            {
                batt_slice_m_batt_lang__checker_TypeId _batt_it_4 = m.all_type_ids;
                for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                    batt_m_batt_lang__checker_TypeId tid = _batt_it_4->ptr[_batt_i_4];
                    _batt_mut_slice_set_m_batt_lang__checker_NamedType(types, tid.index, batt_m_codegen_CNames_name_type(arena, names, _batt_mut_slice_get_m_batt_lang__checker_NamedType(types, tid.index, __FILE__, __LINE__)), __FILE__, __LINE__);
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_5 = prog.main_type_ids;
        for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5->len; _batt_i_5++) {
            batt_m_batt_lang__checker_TypeId tid = _batt_it_5->ptr[_batt_i_5];
            _batt_mut_slice_set_m_batt_lang__checker_NamedType(types, tid.index, batt_m_codegen_CNames_name_type(arena, names, _batt_mut_slice_get_m_batt_lang__checker_NamedType(types, tid.index, __FILE__, __LINE__)), __FILE__, __LINE__);
        }
    }
    batt_mut_slice_bool is_test = _batt_new_slice_fill_bool(arena, false, (int64_t)funcs->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_TestInfo _batt_it_6 = prog.tests;
        for (size_t _batt_i_6 = 0; _batt_i_6 < _batt_it_6->len; _batt_i_6++) {
            batt_m_batt_lang__checker_TestInfo t = _batt_it_6->ptr[_batt_i_6];
            _batt_mut_slice_set_bool(is_test, t.func_id.index, true, __FILE__, __LINE__);
        }
    }
    batt_mut_slice_m_batt_lang__checker_FuncId ids = _batt_new_slice_cap_m_batt_lang__checker_FuncId(arena, (int64_t)funcs->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_7 = prog.modules.list;
        for (size_t _batt_i_7 = 0; _batt_i_7 < _batt_it_7->len; _batt_i_7++) {
            batt_m_batt_lang__checker_ModuleInfo m = _batt_it_7->ptr[_batt_i_7];
            {
                batt_slice_m_batt_lang__checker_FuncId _batt_it_8 = m.all_func_ids;
                for (size_t _batt_i_8 = 0; _batt_i_8 < _batt_it_8->len; _batt_i_8++) {
                    batt_m_batt_lang__checker_FuncId fid = _batt_it_8->ptr[_batt_i_8];
                    _batt_mut_slice_push_m_batt_lang__checker_FuncId(ids, fid, __FILE__, __LINE__);
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_FuncId _batt_it_9 = prog.main_func_ids;
        for (size_t _batt_i_9 = 0; _batt_i_9 < _batt_it_9->len; _batt_i_9++) {
            batt_m_batt_lang__checker_FuncId fid = _batt_it_9->ptr[_batt_i_9];
            _batt_mut_slice_push_m_batt_lang__checker_FuncId(ids, fid, __FILE__, __LINE__);
        }
    }
    {
        batt_mut_slice_m_batt_lang__checker_FuncId _batt_it_10 = ids;
        for (size_t _batt_i_10 = 0; _batt_i_10 < _batt_it_10->len; _batt_i_10++) {
            batt_m_batt_lang__checker_FuncId fid = _batt_it_10->ptr[_batt_i_10];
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
    batt_m_batt_lang__checker_CheckedProgram named = prog;
    named.types = (batt_m_batt_lang__checker_Types){ .list = _batt_as_ro_slice_m_batt_lang__checker_NamedType(types) };
    named.funcs = (batt_m_batt_lang__checker_Funcs){ .list = _batt_as_ro_slice_m_batt_lang__checker_FuncInfo(funcs) };
    return (batt_m_codegen_NamedResult){ .tag = batt_m_codegen_NamedResult_tag_Ok, .data = { .Ok = named } };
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
    int64_t seen = INT64_C(0);
    {
        batt_slice_m_batt_lang__ast_EffectItem _batt_it_1 = eff.eff_ast.file.decls;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__ast_EffectItem decl = _batt_it_1->ptr[_batt_i_1];
            {
                batt_m_batt_lang__ast_EffectItem _batt_m_2 = decl;
                switch (_batt_m_2.tag) {
                case batt_m_batt_lang__ast_EffectItem_tag_Operation: {
                    _batt_call_fn_batt_m_codegen_fn_emit_op_proto(arena, b, prog.types, _batt_slice_get_m_batt_lang__checker_EffectOpId(eff.ops, seen, __FILE__, __LINE__), __FILE__, __LINE__);
                    seen = batt_add_i64(seen, INT64_C(1));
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

batt_text batt_m_codegen_emit_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, bool emit_lines) {
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(4096), __FILE__, __LINE__);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(
        "#pragma once\n"
        "#include \"_batt_runtime.h\""
    ));
    {
        batt_slice_m_batt_lang__checker_EffectInfo _batt_it_0 = prog.effects;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_EffectInfo eff = _batt_it_0->ptr[_batt_i_0];
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#include \"eff_"), eff.pkg_name, BATT_TEXT(".h\"") }, 3));
        }
    }
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    batt_m_codegen_fn_push_synthetic_line(arena, b, emit_lines, BATT_TEXT("<batt platform>"));
    {
        batt_slice_m_batt_lang__checker_EntryInfo _batt_it_1 = prog.entries;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_EntryInfo e = _batt_it_1->ptr[_batt_i_1];
            if (e.sig.can_be_none) {
                batt_m_codegen_fn_emit_opt_typedef(arena, b, prog.types, e.sig.return_type);
            }
            batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, prog.types, e.decl.sig, e.sig, BATT_TEXT("batt_arena *arena"), false, _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)));
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ batt_m_codegen_fn_c_resolved_return_type(arena, prog.types, e.sig), BATT_TEXT(" batt_"), e.decl.name, BATT_TEXT("("), fp.params_str, BATT_TEXT(");") }, 6));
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
                    if (op.has_decl) {
                        em->frame = batt_m_codegen_fn_op_frame(arena, op, batt_text_join(arena, (const batt_text[]){ nt.name, BATT_TEXT("."), op.name }, 3));
                        batt_m_codegen_Emitter_need_paths(arena, em, op.decl.pos);
                        if (em->has_err) {
                            return (batt_m_codegen_EmitResult){ .tag = batt_m_codegen_EmitResult_tag_Err, .data = { .Err = em->err } };
                        }
                    }
                    if (batt_m_codegen_fn_op_needs_wrapper(arena, op)) {
                        batt_m_codegen_Emitter_emit_op_wrapper(arena, em, body_buf, nt, op);
                        if (em->has_err) {
                            return (batt_m_codegen_EmitResult){ .tag = batt_m_codegen_EmitResult_tag_Err, .data = { .Err = em->err } };
                        }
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
            if (_batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, mi, __FILE__, __LINE__)->in_header) {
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
            batt_m_codegen_Includes_add_all(arena, &incs, b, _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, mi, __FILE__, __LINE__)->uses);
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
            if (batt_m_codegen_fn_func_needs_wrapper(arena, *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &prog.funcs, fid, __FILE__, __LINE__))) {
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
    batt_m_codegen_Includes_add(arena, &incs, b, mod_idx);
    {
        batt_slice_m_batt_lang__checker_ModuleId _batt_it_0 = members;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ModuleId mi = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Includes_add_all(arena, &incs, b, _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, mi, __FILE__, __LINE__)->uses);
            batt_m_codegen_Includes_add_all(arena, &incs, b, _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, mi, __FILE__, __LINE__)->file_uses);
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
            batt_m_codegen_Includes_add_all(arena, &incs, b, _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, mi, __FILE__, __LINE__)->uses);
            batt_m_codegen_Includes_add_all(arena, &incs, b, _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, mi, __FILE__, __LINE__)->file_uses);
        }
    }
    batt_m_codegen_Includes_add_all(arena, &incs, b, prog.main_uses);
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
                batt_m_codegen_Includes_add(arena, &incs, b, ti.module_idx);
                if (!_batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, ti.module_idx, __FILE__, __LINE__)->in_header) {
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

static batt_m_codegen_CFuncState batt_m_codegen_fn_no_func_state(batt_arena *arena) {
    return (batt_m_codegen_CFuncState){
        .vars = _batt_new_m_util__chunk_chain__T_cir_Var_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Var_make(arena)),
        .arena_var = batt_m_cir_no_var(arena),
        .receiver = batt_m_cir_no_var(arena),
        .mark = batt_m_cir_no_var(arena),
        .returned = batt_m_cir_no_var(arena),
        .params = _batt_as_ro_slice_m_cir_VarId(_batt_new_slice_empty_m_cir_VarId(arena)),
        .locals = _batt_new_slice_empty_m_cir_VarId(arena),
        .pre = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena)),
        .pre_timing = batt_m_cir_Timing_Fixed,
        .pos = batt_m_codegen_fn_no_pos(arena),
        .seq = INT64_C(0),
        .loop = (batt_m_cir_LoopId){ .index = batt_neg_i64(INT64_C(1)) },
        .loop_cnt = INT64_C(0),
        .is_lent = _batt_new_slice_empty_bool(arena),
    };
}

static batt_m_cir_VarId batt_m_codegen_Emitter_new_cvar(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text name, batt_text ctype) {
    batt_m_cir_VarId id = (batt_m_cir_VarId){
        .index = batt_m_util__chunk_chain__T_cir_Var_ChunkChain_len(arena, (&self->fun)->vars),
    };
    batt_m_util__chunk_chain__T_cir_Var_ChunkChain_push(arena, (&self->fun)->vars, (batt_m_cir_Var){ .name = name, .ctype = ctype });
    return id;
}

static int64_t batt_m_codegen_Emitter_next_seq(batt_arena *, batt_m_codegen_Emitter *self) {
    int64_t seq = (&self->fun)->seq;
    self->fun.seq = batt_add_i64(seq, INT64_C(1));
    return seq;
}

static batt_m_cir_Expr batt_m_codegen_Emitter_arena_x(batt_arena *arena, const batt_m_codegen_Emitter *self) {
    return batt_m_cir_fixed_var(arena, (&self->fun)->arena_var);
}

static batt_m_cir_Stmt batt_m_codegen_Emitter_stmt(batt_arena *, const batt_m_codegen_Emitter *self, batt_m_cir_StmtNode node) {
    return (batt_m_cir_Stmt){ .pos = (&self->fun)->pos, .node = node };
}

static batt_m_cir_Stmt batt_m_codegen_Emitter_decl(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_cir_VarId id, batt_m_cir_Expr value) {
    return batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
        .tag = batt_m_cir_StmtNode_tag_Decl,
        .data = {
            .Decl = (batt_m_cir_Decl){
                .id = id,
                .value = (batt_m_cir_OptExpr){ .tag = batt_m_cir_OptExpr_tag_Some, .data = { .Some = value } },
            },
        },
    });
}

static void batt_m_codegen_Emitter_hoist(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_cir_Stmt s, batt_m_cir_Timing timing) {
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, (&self->fun)->pre, s);
    self->fun.pre_timing = batt_m_cir_later(arena, (&self->fun)->pre_timing, timing);
}

static batt_m_cir_Expr batt_m_codegen_Emitter_hoist_value(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text name, batt_text ctype, batt_m_cir_Expr x) {
    batt_m_cir_VarId id = batt_m_codegen_Emitter_new_cvar(arena, self, name, ctype);
    batt_m_codegen_Emitter_hoist(arena, self, batt_m_codegen_Emitter_decl(arena, self, id, x), x.timing);
    return batt_m_cir_fixed_var(arena, id);
}

static batt_m_codegen_CPre batt_m_codegen_Emitter_open_pre(batt_arena *arena, batt_m_codegen_Emitter *self) {
    batt_m_codegen_CPre outer = (batt_m_codegen_CPre){ .stmts = (&self->fun)->pre, .timing = (&self->fun)->pre_timing };
    self->fun.pre = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    self->fun.pre_timing = batt_m_cir_Timing_Fixed;
    return outer;
}

static batt_m_codegen_CPre batt_m_codegen_Emitter_close_pre(batt_arena *, batt_m_codegen_Emitter *self, batt_m_codegen_CPre outer) {
    batt_m_codegen_CPre own = (batt_m_codegen_CPre){ .stmts = (&self->fun)->pre, .timing = (&self->fun)->pre_timing };
    self->fun.pre = outer.stmts;
    self->fun.pre_timing = outer.timing;
    return own;
}

static void batt_m_codegen_fn_move_stmts(batt_arena *arena, const batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *from, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *to) {
    {
        batt_slice_m_cir_Stmt _batt_it_0 = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, from);
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_cir_Stmt s = _batt_it_0->ptr[_batt_i_0];
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, to, s);
        }
    }
}

static void batt_m_codegen_Emitter_flush_pre(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out) {
    if (batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_len(arena, (&self->fun)->pre) == INT64_C(0)) {
        return;
    }
    batt_m_codegen_fn_move_stmts(arena, (&self->fun)->pre, out);
    self->fun.pre = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    self->fun.pre_timing = batt_m_cir_Timing_Fixed;
}

static batt_m_codegen_Operands * batt_m_codegen_fn_operands(batt_arena *arena, int64_t n, bool in_call) {
    batt_m_codegen_Operand none_yet = (batt_m_codegen_Operand){
        .x = batt_m_cir_named(arena, BATT_TEXT("")),
        .typ = ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }),
    };
    return _batt_new_m_codegen_Operands(arena, (batt_m_codegen_Operands){
        .list = _batt_new_slice_fill_m_codegen_Operand(arena, none_yet, n, __FILE__, __LINE__),
        .len = INT64_C(0),
        .in_call = in_call,
    });
}

static void batt_m_codegen_Operands_add(batt_arena *, batt_m_codegen_Operands *self, batt_m_codegen_Operand o) {
    _batt_mut_slice_set_m_codegen_Operand(self->list, self->len, o, __FILE__, __LINE__);
    self->len = batt_add_i64(self->len, INT64_C(1));
}

static batt_m_codegen_Operand batt_m_codegen_fn_constant(batt_arena *arena, batt_text name) {
    return (batt_m_codegen_Operand){
        .x = batt_m_cir_named(arena, name),
        .typ = ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }),
    };
}

static batt_m_cir_Expr batt_m_codegen_Operands_at(batt_arena *, const batt_m_codegen_Operands *self, int64_t i) {
    return _batt_slice_ptr_m_codegen_Operand(self->list, i, __FILE__, __LINE__)->x;
}

static batt_slice_m_cir_Expr batt_m_codegen_Operands_exprs(batt_arena *arena, const batt_m_codegen_Operands *self) {
    batt_mut_slice_m_cir_Expr xs = _batt_new_slice_cap_m_cir_Expr(arena, self->len, __FILE__, __LINE__);
    {
        batt_slice_m_codegen_Operand _batt_it_0 = _batt_slice_sub_m_codegen_Operand(arena, self->list, INT64_C(0), true, self->len, __FILE__, __LINE__);
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_codegen_Operand o = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_m_cir_Expr(xs, o.x, __FILE__, __LINE__);
        }
    }
    return _batt_as_ro_slice_m_cir_Expr(xs);
}

static bool batt_m_codegen_Emitter_is_read_late(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_codegen_Operand o) {
    batt_m_cir_Expr x = o.x;
    while (true) {
        batt_m_cir_Node _batt_m_0 = x.node;
        if (_batt_m_0.tag != batt_m_cir_Node_tag_Paren) {
            break;
        }
        const batt_m_cir_Expr *inner = _batt_m_0.data.Paren;
        x = *inner;
    }
    {
        batt_m_cir_Node _batt_m_1 = x.node;
        switch (_batt_m_1.tag) {
        case batt_m_cir_Node_tag_Var:
        case batt_m_cir_Node_tag_Prefix:
        case batt_m_cir_Node_tag_Member:
        case batt_m_cir_Node_tag_Elem: {
            break;
        }
        default: {
            return false;
        }
        }
    }
    if (!batt_m_batt_lang__checker_Type_is_value(arena, &o.typ)) {
        return false;
    }
    {
        batt_m_batt_lang__checker_TypeKind _batt_m_2 = batt_m_codegen_Emitter_base_kind(arena, self, o.typ);
        switch (_batt_m_2) {
        case batt_m_batt_lang__checker_TypeKind_Struct:
        case batt_m_batt_lang__checker_TypeKind_TaggedEnum:
        case batt_m_batt_lang__checker_TypeKind_Text: {
            return true;
        }
        default: {
            return false;
        }
        }
    }
}

static batt_m_batt_lang__checker_TypeKind batt_m_codegen_Emitter_base_kind(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t) {
    return _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__), __FILE__, __LINE__)->kind;
}

static void batt_m_codegen_Emitter_hold(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_Operands *ops, int64_t i) {
    batt_m_codegen_Operand o = _batt_mut_slice_get_m_codegen_Operand(ops->list, i, __FILE__, __LINE__);
    if (o.x.timing == batt_m_cir_Timing_Fixed) {
        return;
    }
    batt_text ctype = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, o.typ);
    batt_m_cir_Expr x = batt_m_codegen_Emitter_hoist_value(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_a_"), batt_i64_to_text(arena, batt_m_codegen_Emitter_next_seq(arena, self)) }, 2), ctype, o.x);
    _batt_mut_slice_set_m_codegen_Operand(ops->list, i, (batt_m_codegen_Operand){ .x = x, .typ = o.typ }, __FILE__, __LINE__);
}

static void batt_m_codegen_Emitter_add_operand(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_Operands *ops, batt_m_codegen_Operand next, batt_m_codegen_CPre own) {
    {
        batt_mut_slice_m_codegen_Operand _batt_it_0 = _batt_mut_slice_sub_m_codegen_Operand(arena, ops->list, INT64_C(0), true, ops->len, __FILE__, __LINE__);
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_codegen_Operand o = _batt_it_0->ptr[_batt_i_0];
            bool is_late = (((ops->in_call && (o.x.timing != batt_m_cir_Timing_Fixed)) && (next.x.timing == batt_m_cir_Timing_Changes)) && batt_m_codegen_Emitter_is_read_late(arena, self, o));
            if (batt_m_cir_order_matters(arena, o.x.timing, own.timing) || is_late) {
                {
                    int64_t _batt_s_1 = INT64_C(0);
                    int64_t _batt_e_1 = i;
                    bool _batt_go_1 = (_batt_s_1 <= _batt_e_1);
                    for (int64_t k = _batt_s_1; _batt_go_1; _batt_go_1 = (k < _batt_e_1), k = _batt_go_1 ? (k + 1) : k) {
                        if (batt_m_cir_order_matters(arena, (&_batt_mut_slice_ptr_m_codegen_Operand(ops->list, k, __FILE__, __LINE__)->x)->timing, o.x.timing) || (k == i)) {
                            batt_m_codegen_Emitter_hold(arena, self, ops, k);
                        }
                    }
                }
            }
        }
    }
    batt_m_codegen_fn_move_stmts(arena, own.stmts, (&self->fun)->pre);
    self->fun.pre_timing = batt_m_cir_later(arena, (&self->fun)->pre_timing, own.timing);
    _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, next, __FILE__, __LINE__);
}

static void batt_m_codegen_Emitter_keep_order(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_Operands *ops, batt_slice_i64 ranks) {
    {
        int64_t _batt_e_0 = ops->len;
        for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
            {
                int64_t _batt_e_1 = ops->len;
                for (int64_t k = batt_add_i64(i, INT64_C(1)); k < _batt_e_1; k++) {
                    if ((_batt_slice_get_i64(ranks, k, __FILE__, __LINE__) < _batt_slice_get_i64(ranks, i, __FILE__, __LINE__)) && batt_m_cir_order_matters(arena, (&_batt_mut_slice_ptr_m_codegen_Operand(ops->list, i, __FILE__, __LINE__)->x)->timing, (&_batt_mut_slice_ptr_m_codegen_Operand(ops->list, k, __FILE__, __LINE__)->x)->timing)) {
                        {
                            int64_t _batt_e_2 = batt_sub_i64(ops->len, INT64_C(1));
                            for (int64_t all = INT64_C(0); all < _batt_e_2; all++) {
                                batt_m_codegen_Emitter_hold(arena, self, ops, all);
                            }
                        }
                        return;
                    }
                }
            }
        }
    }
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
    batt_m_cir_push_line_directive(arena, b, self->emit_lines, pos.file, pos.line);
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
    return (!batt_m_batt_lang__checker_ModuleId_is_none(arena, &self->cur_mod_idx) && batt_m_batt_lang__checker_ModuleId_eq(arena, &self->cur_mod_idx, nt.module_id));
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

static batt_m_cir_Expr batt_m_codegen_Emitter_emit_keep(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t, batt_m_cir_Expr x) {
    {
        batt_m_codegen_KeepKind _batt_m_0 = batt_m_codegen_Emitter_keep_kind(arena, self, t);
        switch (_batt_m_0.tag) {
        case batt_m_codegen_KeepKind_tag_Plain: {
            return x;
        }
        case batt_m_codegen_KeepKind_tag_Text: {
            return batt_m_cir_call(arena, BATT_TEXT("batt_keep_root_text"), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_codegen_Emitter_arena_x(arena, self), x }, 2)));
        }
        case batt_m_codegen_KeepKind_tag_Helper: {
            break;
        }
        }
    }
    batt_m_codegen_Emitter_ensure_keep_helper(arena, self, t);
    batt_text key = batt_m_codegen_fn_type_helper_key(arena, (&self->prog)->types, t);
    batt_m_cir_Expr call = batt_m_cir_call(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_keep_root_"), key }, 2), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_codegen_Emitter_arena_x(arena, self), x }, 2)));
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
    batt_text val = batt_m_cir_fmt_decl(arena, ct, BATT_TEXT("val"));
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
                batt_m_cir_fmt_decl(arena, ct, BATT_TEXT("val")),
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
            batt_text val = batt_m_cir_fmt_decl(arena, ct, BATT_TEXT("val"));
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
                batt_m_cir_fmt_decl(arena, ct, BATT_TEXT("val")),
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
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ storage, BATT_TEXT(" batt_text "), fn_prefix, h.key, BATT_TEXT("(batt_arena *arena, "), batt_m_cir_fmt_decl(arena, ct, BATT_TEXT("val")), BATT_TEXT(");") }, 7));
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
                    batt_m_cir_fmt_decl(arena, ct, BATT_TEXT("val")),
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
                        batt_m_cir_fmt_decl(arena, ct, BATT_TEXT("val")),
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
                        batt_m_cir_fmt_decl(arena, ct, BATT_TEXT("val")),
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
                        batt_m_cir_fmt_decl(arena, ct, BATT_TEXT("val")),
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
                        batt_m_cir_fmt_decl(arena, ct, BATT_TEXT("val")),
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
                        batt_m_cir_fmt_decl(arena, ct, BATT_TEXT("val")),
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
                        batt_m_cir_fmt_decl(arena, ct, BATT_TEXT("val")),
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
                            batt_m_cir_fmt_decl(arena, ct, BATT_TEXT("val")),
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
                        batt_m_cir_fmt_decl(arena, ct, BATT_TEXT("val")),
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
                                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    "), batt_m_cir_fmt_decl(arena, batt_m_codegen_fn_c_resolved_type(arena, types, f.typ), batt_m_codegen_fn_c_name(arena, f.name)), BATT_TEXT(";") }, 3));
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
                                            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("        "), batt_m_cir_fmt_decl(arena, batt_m_codegen_fn_c_resolved_type(arena, types, v.payload), batt_m_codegen_fn_c_name(arena, v.name)), BATT_TEXT(";") }, 3));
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

static bool batt_m_codegen_fn_func_needs_wrapper(batt_arena *, batt_m_batt_lang__checker_FuncInfo fi) {
    return !((*(&fi.paths->call))->len == 0);
}

static bool batt_m_codegen_fn_op_needs_wrapper(batt_arena *, batt_m_batt_lang__checker_OpInfo op) {
    return ((!((*(&op.paths->call))->len == 0) || !((*(&op.paths->value))->len == 0)) || !((*(&op.paths->end))->len == 0));
}

static batt_m_codegen_Frame batt_m_codegen_fn_func_frame(batt_arena *, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_FuncInfo fi) {
    batt_m_codegen_Contracts contracts = (batt_m_codegen_Contracts){
        .decl = fi.decl.sig,
        .clauses = fi.decl.contracts,
        .conds = fi.conds,
        .label = fi.name,
    };
    if (fi.has_header_decl) {
        contracts.decl = fi.header_decl.sig;
        contracts.clauses = fi.header_decl.contracts;
    }
    if (fi.is_entry && (fi.entry_idx >= INT64_C(0))) {
        batt_m_batt_lang__checker_EntryInfo e = _batt_slice_get_m_batt_lang__checker_EntryInfo(prog.entries, fi.entry_idx, __FILE__, __LINE__);
        contracts = (batt_m_codegen_Contracts){
            .decl = e.decl.sig,
            .clauses = e.decl.contracts,
            .conds = e.conds,
            .label = fi.name,
        };
    }
    return (batt_m_codegen_Frame){
        .decl = fi.decl.sig,
        .sig = fi.sig,
        .paths = fi.paths,
        .contracts = contracts,
        .checks_args = fi.is_entry,
        .is_arena = fi.decl.is_arena,
    };
}

static batt_m_codegen_Frame batt_m_codegen_fn_no_frame(batt_arena *arena) {
    batt_m_batt_lang__ast_Signature decl = (batt_m_batt_lang__ast_Signature){
        .pos = _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__),
        .has_semi = false,
        .effect_params = _batt_as_ro_slice_m_batt_lang__ast_Param(_batt_new_slice_empty_m_batt_lang__ast_Param(arena)),
        .pure_params = _batt_as_ro_slice_m_batt_lang__ast_Param(_batt_new_slice_empty_m_batt_lang__ast_Param(arena)),
        .return_type = ((batt_m_batt_lang__ast_OptTypeExpr){ .tag = batt_m_batt_lang__ast_OptTypeExpr_tag_None }),
        .can_be_none = false,
    };
    batt_m_batt_lang__checker_ResolvedSig sig = (batt_m_batt_lang__checker_ResolvedSig){
        .has_semi = false,
        .effect_params = _batt_as_ro_slice_m_batt_lang__checker_Type(_batt_new_slice_empty_m_batt_lang__checker_Type(arena)),
        .pure_params = _batt_as_ro_slice_m_batt_lang__checker_Type(_batt_new_slice_empty_m_batt_lang__checker_Type(arena)),
        .pure_hash = _batt_as_ro_slice_bool(_batt_new_slice_empty_bool(arena)),
        .hash_dropped = _batt_as_ro_slice_bool(_batt_new_slice_empty_bool(arena)),
        .has_return = false,
        .can_be_none = false,
        .return_type = ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }),
        .pure_checks = _batt_as_ro_slice_m_batt_lang__checker_IrCheck(_batt_new_slice_empty_m_batt_lang__checker_IrCheck(arena)),
        .return_check = ((batt_m_batt_lang__checker_IrCheck){ .tag = batt_m_batt_lang__checker_IrCheck_tag_None }),
    };
    batt_slice_m_batt_lang__checker_IrStep steps = _batt_as_ro_slice_m_batt_lang__checker_IrStep(_batt_new_slice_empty_m_batt_lang__checker_IrStep(arena));
    const batt_m_batt_lang__checker_IrPaths *paths = _batt_new_m_batt_lang__checker_IrPaths(arena, (batt_m_batt_lang__checker_IrPaths){ .call = steps, .enter = steps, .value = steps, .no_value = steps, .end = steps });
    return (batt_m_codegen_Frame){
        .decl = decl,
        .sig = sig,
        .paths = paths,
        .contracts = (batt_m_codegen_Contracts){
            .decl = decl,
            .clauses = _batt_as_ro_slice_m_batt_lang__ast_ContractClause(_batt_new_slice_empty_m_batt_lang__ast_ContractClause(arena)),
            .conds = _batt_as_ro_slice_m_batt_lang__checker_Condition(_batt_new_slice_empty_m_batt_lang__checker_Condition(arena)),
            .label = BATT_TEXT(""),
        },
        .checks_args = false,
        .is_arena = false,
    };
}

static batt_m_codegen_Frame batt_m_codegen_fn_op_frame(batt_arena *, batt_m_batt_lang__checker_OpInfo op, batt_text label) {
    return (batt_m_codegen_Frame){
        .decl = op.decl.sig,
        .sig = op.sig,
        .paths = op.paths,
        .contracts = (batt_m_codegen_Contracts){
            .decl = op.decl.sig,
            .clauses = op.decl.contracts,
            .conds = op.conds,
            .label = label,
        },
        .checks_args = false,
        .is_arena = false,
    };
}

static batt_m_codegen_Frame batt_m_codegen_fn_anon_frame(batt_arena *arena, batt_m_batt_lang__checker_IrAnonFn f) {
    return (batt_m_codegen_Frame){
        .decl = f.decl.sig,
        .sig = f.sig,
        .paths = f.paths,
        .contracts = (batt_m_codegen_Contracts){
            .decl = f.decl.sig,
            .clauses = _batt_as_ro_slice_m_batt_lang__ast_ContractClause(_batt_new_slice_empty_m_batt_lang__ast_ContractClause(arena)),
            .conds = _batt_as_ro_slice_m_batt_lang__checker_Condition(_batt_new_slice_empty_m_batt_lang__checker_Condition(arena)),
            .label = BATT_TEXT(""),
        },
        .checks_args = true,
        .is_arena = f.decl.is_arena,
    };
}

static bool batt_m_codegen_fn_has_checked_field(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt) {
    {
        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_0 = nt.fields;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_FieldInfo f = _batt_it_0->ptr[_batt_i_0];
            if (!batt_m_batt_lang__checker_IrCheck_is_none(arena, &f.check)) {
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
                batt_m_util__strbuf_StrBuf_push_line(arena, preds, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static inline bool _batt_pred_"), nt.slice_key, BATT_TEXT("(batt_arena *arena, "), batt_m_cir_fmt_decl(arena, _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, nt.base_id, __FILE__, __LINE__)->cname, BATT_TEXT("self")), BATT_TEXT(");") }, 5));
                batt_m_util__strbuf_StrBuf_push_line(arena, makers, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static inline "), nt.cname, BATT_TEXT(" _batt_checked_"), nt.slice_key, BATT_TEXT("(batt_arena *arena, "), nt.cname, BATT_TEXT(" value, const char *file, int line);") }, 7));
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_1 = ids;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_TypeId tid = _batt_it_1->ptr[_batt_i_1];
            batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__);
            if ((nt.kind == batt_m_batt_lang__checker_TypeKind_Struct) && batt_m_codegen_fn_has_checked_field(arena, nt)) {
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
            if ((_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__)->kind == batt_m_batt_lang__checker_TypeKind_Struct) && batt_m_codegen_fn_has_checked_field(arena, *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, tid, __FILE__, __LINE__))) {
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

static void batt_m_codegen_Emitter_set_func_context(batt_arena *, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncInfo fi) {
    self->cur_mod_idx = fi.module_id;
}

static batt_m_codegen_EmittedExpr batt_m_codegen_fn_eexpr(batt_arena *, batt_m_cir_Expr x, batt_m_batt_lang__checker_Type typ) {
    return (batt_m_codegen_EmittedExpr){ .x = x, .typ = typ, .is_opt = false };
}

static batt_m_codegen_Operand batt_m_codegen_EmittedExpr_operand(batt_arena *, const batt_m_codegen_EmittedExpr *self) {
    return (batt_m_codegen_Operand){ .x = self->x, .typ = self->typ };
}

static batt_m_codegen_Operand batt_m_codegen_EmittedPlace_operand(batt_arena *arena, const batt_m_codegen_EmittedPlace *self) {
    return (batt_m_codegen_Operand){
        .x = self->ptr,
        .typ = _batt_call_fn_batt_m_batt_lang__checker_ptr_type(arena, batt_m_batt_lang__checker_Type_id(arena, &self->typ), self->is_mut, __FILE__, __LINE__),
    };
}

static batt_text batt_m_codegen_Emitter_slice_key(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t) {
    return _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__)->slice_key;
}

static batt_text batt_m_codegen_Emitter_slice_helper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_text name, batt_text macro, batt_m_batt_lang__checker_Type t) {
    if (batt_m_batt_lang__checker_Type_is_mut(arena, &t)) {
        batt_m_codegen_Emitter_use_local_slice_op(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("BATT_DEFINE_MUT_SLICE_"), macro }, 2), batt_m_batt_lang__checker_Type_id(arena, &t));
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_mut_slice_"), name, BATT_TEXT("_"), batt_m_codegen_Emitter_slice_key(arena, self, t) }, 4);
    }
    batt_m_codegen_Emitter_use_local_slice_op(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("BATT_DEFINE_SLICE_"), macro }, 2), batt_m_batt_lang__checker_Type_id(arena, &t));
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_slice_"), name, BATT_TEXT("_"), batt_m_codegen_Emitter_slice_key(arena, self, t) }, 4);
}

static batt_m_cir_Expr batt_m_codegen_Emitter_adapt_slice_ro(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_cir_Expr x, batt_m_batt_lang__checker_Type actual, batt_m_batt_lang__checker_Type target) {
    if (((batt_m_batt_lang__checker_Type_is_slice(arena, &actual) && batt_m_batt_lang__checker_Type_is_mut(arena, &actual)) && batt_m_batt_lang__checker_Type_is_slice(arena, &target)) && !batt_m_batt_lang__checker_Type_is_mut(arena, &target)) {
        batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_SLICE_AS_RO"), batt_m_batt_lang__checker_Type_id(arena, &actual));
        return batt_m_cir_call(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_as_ro_slice_"), batt_m_codegen_Emitter_slice_key(arena, self, actual) }, 2), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ x }, 1)));
    }
    return x;
}

static batt_m_cir_Expr batt_m_codegen_Emitter_checked(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_cir_Expr x, batt_m_batt_lang__checker_IrCheck check) {
    batt_m_batt_lang__checker_IrCheck _batt_m_0 = check;
    if (_batt_m_0.tag != batt_m_batt_lang__checker_IrCheck_tag_Refined) {
        return x;
    }
    batt_m_batt_lang__checker_TypeId tid = _batt_m_0.data.Refined;
    batt_m_cir_Expr call = batt_m_cir_checked_call(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_checked_"), _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, tid, __FILE__, __LINE__)->slice_key }, 2), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_codegen_Emitter_arena_x(arena, self), x }, 2)));
    return (batt_m_cir_Expr){
        .node = call.node,
        .timing = batt_m_cir_later(arena, x.timing, batt_m_cir_Timing_Runs),
    };
}

static batt_m_cir_Expr batt_m_codegen_fn_c_payload(batt_arena *arena, batt_text name, batt_m_cir_Expr x) {
    return batt_m_cir_struct_lit(arena, BATT_TEXT(""), _batt_as_ro_slice_m_cir_Init(_batt_new_slice_copy_m_cir_Init(arena, (const batt_m_cir_Init[]){ (batt_m_cir_Init){ .name = batt_m_codegen_fn_c_name(arena, name), .value = x } }, 1)), true);
}

static batt_m_cir_Expr batt_m_codegen_fn_c_variant(batt_arena *arena, batt_text cname, batt_text vname, batt_m_cir_Expr payload) {
    return batt_m_cir_struct_lit(arena, cname, _batt_as_ro_slice_m_cir_Init(_batt_new_slice_copy_m_cir_Init(arena, (const batt_m_cir_Init[]){
        (batt_m_cir_Init){
            .name = BATT_TEXT("tag"),
            .value = batt_m_cir_named(arena, batt_text_join(arena, (const batt_text[]){ cname, BATT_TEXT("_tag_"), vname }, 3)),
        },
        (batt_m_cir_Init){
            .name = BATT_TEXT("data"),
            .value = batt_m_codegen_fn_c_payload(arena, vname, payload),
        },
    }, 2)), true);
}

static batt_m_cir_Expr batt_m_codegen_fn_c_enum_value(batt_arena *arena, batt_m_batt_lang__checker_NamedType nt, int64_t i) {
    if (nt.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
        return batt_m_cir_named(arena, batt_text_join(arena, (const batt_text[]){ nt.cname, BATT_TEXT("_"), _batt_slice_ptr_m_batt_lang__checker_EnumValueInfo(nt.enum_values, i, __FILE__, __LINE__)->name }, 3));
    }
    return batt_m_cir_struct_lit(arena, nt.cname, _batt_as_ro_slice_m_cir_Init(_batt_new_slice_copy_m_cir_Init(arena, (const batt_m_cir_Init[]){
        (batt_m_cir_Init){
            .name = BATT_TEXT("tag"),
            .value = batt_m_cir_named(arena, batt_text_join(arena, (const batt_text[]){ nt.cname, BATT_TEXT("_tag_"), _batt_slice_ptr_m_batt_lang__checker_VariantInfo(nt.variants, i, __FILE__, __LINE__)->name }, 3)),
        },
    }, 1)), true);
}

static batt_m_cir_Expr batt_m_codegen_fn_c_opt_none(batt_arena *arena, batt_text opt_ct) {
    return batt_m_cir_struct_lit(arena, opt_ct, _batt_as_ro_slice_m_cir_Init(_batt_new_slice_copy_m_cir_Init(arena, (const batt_m_cir_Init[]){ (batt_m_cir_Init){ .name = BATT_TEXT("ok"), .value = batt_m_cir_named(arena, BATT_TEXT("false")) } }, 1)), true);
}

static batt_m_cir_Expr batt_m_codegen_fn_c_opt_some(batt_arena *arena, batt_text opt_ct, batt_m_cir_Expr x) {
    return batt_m_cir_struct_lit(arena, opt_ct, _batt_as_ro_slice_m_cir_Init(_batt_new_slice_copy_m_cir_Init(arena, (const batt_m_cir_Init[]){ (batt_m_cir_Init){ .name = BATT_TEXT("ok"), .value = batt_m_cir_named(arena, BATT_TEXT("true")) }, (batt_m_cir_Init){ .name = BATT_TEXT("value"), .value = x } }, 2)), true);
}

static bool batt_m_codegen_fn_sig_changes(batt_arena *arena, batt_m_batt_lang__checker_ResolvedSig sig) {
    {
        batt_slice_m_batt_lang__checker_Type _batt_it_0 = sig.effect_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_Type t = _batt_it_0->ptr[_batt_i_0];
            if (batt_m_batt_lang__checker_Type_is_ref(arena, &t) && batt_m_batt_lang__checker_Type_is_mut(arena, &t)) {
                return true;
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_Type _batt_it_1 = sig.pure_params;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_Type t = _batt_it_1->ptr[_batt_i_1];
            if (batt_m_batt_lang__checker_Type_is_ref(arena, &t) && batt_m_batt_lang__checker_Type_is_mut(arena, &t)) {
                return true;
            }
        }
    }
    {
        batt_slice_bool _batt_it_2 = sig.pure_hash;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            bool h = _batt_it_2->ptr[_batt_i_2];
            if (h) {
                return true;
            }
        }
    }
    return false;
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_or_else(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrOrElse o) {
    batt_mut_slice_m_codegen_OrLeft lefts = _batt_new_slice_cap_m_codegen_OrLeft(arena, (int64_t)o.lefts->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_ExprId _batt_it_0 = o.lefts;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ExprId l = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_EmittedExpr r = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, l, __FILE__, __LINE__);
            _batt_mut_slice_push_m_codegen_OrLeft(lefts, (batt_m_codegen_OrLeft){ .r = r, .outer = batt_m_codegen_Emitter_open_pre(arena, self) }, __FILE__, __LINE__);
        }
    }
    batt_m_codegen_EmittedExpr r = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, o.fallback, __FILE__, __LINE__);
    int64_t i = (int64_t)lefts->len;
    while (i > INT64_C(0)) {
        i = batt_sub_i64(i, INT64_C(1));
        batt_m_codegen_CPre own = batt_m_codegen_Emitter_close_pre(arena, self, _batt_mut_slice_ptr_m_codegen_OrLeft(lefts, i, __FILE__, __LINE__)->outer);
        r = batt_m_codegen_Emitter_emit_or(arena, self, _batt_mut_slice_ptr_m_codegen_OrLeft(lefts, i, __FILE__, __LINE__)->r, r, own);
    }
    return r;
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_or(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_EmittedExpr lr, batt_m_codegen_EmittedExpr rr, batt_m_codegen_CPre own) {
    batt_m_batt_lang__checker_Type res_t = lr.typ;
    if ((((batt_m_batt_lang__checker_Type_is_slice(arena, &lr.typ) && batt_m_batt_lang__checker_Type_is_mut(arena, &lr.typ)) && batt_m_batt_lang__checker_Type_is_slice(arena, &rr.typ)) && !batt_m_batt_lang__checker_Type_is_mut(arena, &rr.typ)) || (((batt_m_batt_lang__checker_Type_is_ptr(arena, &lr.typ) && batt_m_batt_lang__checker_Type_is_mut(arena, &lr.typ)) && batt_m_batt_lang__checker_Type_is_ptr(arena, &rr.typ)) && !batt_m_batt_lang__checker_Type_is_mut(arena, &rr.typ))) {
        res_t = rr.typ;
    }
    if (!batt_m_batt_lang__checker_TypeId_eq(arena, (const batt_m_batt_lang__checker_TypeId[1]){ batt_m_batt_lang__checker_Type_id(arena, &lr.typ) }, batt_m_batt_lang__checker_Type_id(arena, &rr.typ))) {
        res_t = _batt_call_fn_batt_m_batt_lang__checker_Type_with_id(arena, &res_t, _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &res_t), __FILE__, __LINE__), __FILE__, __LINE__);
    }
    batt_text lhs_opt_ct = batt_m_codegen_Emitter_register_opt_helper(arena, self, lr.typ);
    int64_t seq = batt_m_codegen_Emitter_next_seq(arena, self);
    batt_m_cir_Expr left = batt_m_codegen_Emitter_hoist_value(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_or_"), batt_i64_to_text(arena, seq) }, 2), lhs_opt_ct, lr.x);
    batt_m_cir_Expr has_left = batt_m_cir_member(arena, left, false, BATT_TEXT("ok"));
    batt_m_cir_Expr left_val = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, batt_m_cir_member(arena, left, false, BATT_TEXT("value")), lr.typ, res_t);
    batt_m_cir_Timing timing = batt_m_cir_later(arena, own.timing, rr.x.timing);
    if (!rr.is_opt && (batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_len(arena, own.stmts) == INT64_C(0))) {
        batt_m_cir_Expr right = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, rr.x, rr.typ, res_t);
        return batt_m_codegen_fn_eexpr(arena, batt_m_codegen_Emitter_hoist_value(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_orv_"), batt_i64_to_text(arena, seq) }, 2), batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, res_t), batt_m_cir_choice(arena, has_left, left_val, right)), res_t);
    }
    batt_text ctype = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, res_t);
    batt_m_cir_Expr yes = left_val;
    batt_m_cir_Expr no = rr.x;
    if (rr.is_opt) {
        ctype = batt_m_codegen_Emitter_register_opt_helper(arena, self, res_t);
        if (batt_text_eq(lhs_opt_ct, ctype)) {
            yes = left;
        } else {
            yes = batt_m_codegen_fn_c_opt_some(arena, ctype, left_val);
        }
        batt_text rhs_opt_ct = batt_m_codegen_Emitter_register_opt_helper(arena, self, rr.typ);
        if (!batt_text_eq(rhs_opt_ct, ctype)) {
            batt_m_cir_VarId id = batt_m_codegen_Emitter_new_cvar(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_orr_"), batt_i64_to_text(arena, seq) }, 2), rhs_opt_ct);
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, own.stmts, batt_m_codegen_Emitter_decl(arena, self, id, rr.x));
            batt_m_cir_Expr kept = batt_m_cir_fixed_var(arena, id);
            no = batt_m_cir_choice(arena, batt_m_cir_member(arena, kept, false, BATT_TEXT("ok")), batt_m_codegen_fn_c_opt_some(arena, ctype, batt_m_codegen_Emitter_adapt_slice_ro(arena, self, batt_m_cir_member(arena, kept, false, BATT_TEXT("value")), rr.typ, res_t)), batt_m_codegen_fn_c_opt_none(arena, ctype));
        }
    } else {
        no = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, rr.x, rr.typ, res_t);
    }
    batt_m_cir_VarId id = batt_m_codegen_Emitter_new_cvar(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_orv_"), batt_i64_to_text(arena, seq) }, 2), ctype);
    batt_m_cir_Expr val = batt_m_cir_fixed_var(arena, id);
    batt_m_codegen_Emitter_hoist(arena, self, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
        .tag = batt_m_cir_StmtNode_tag_Decl,
        .data = {
            .Decl = (batt_m_cir_Decl){
                .id = id,
                .value = ((batt_m_cir_OptExpr){ .tag = batt_m_cir_OptExpr_tag_None }),
            },
        },
    }), batt_m_cir_Timing_Fixed);
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, own.stmts, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Assign, .data = { .Assign = (batt_m_cir_Assign){ .place = val, .value = no } } }));
    batt_m_cir_Block then = (batt_m_cir_Block){
        .stmts = _batt_as_ro_slice_m_cir_Stmt(_batt_new_slice_copy_m_cir_Stmt(arena, (const batt_m_cir_Stmt[]){ batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Assign, .data = { .Assign = (batt_m_cir_Assign){ .place = val, .value = yes } } }) }, 1)),
    };
    batt_m_codegen_Emitter_hoist(arena, self, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
        .tag = batt_m_cir_StmtNode_tag_If,
        .data = {
            .If = (batt_m_cir_If){
                .cond = has_left,
                .then = then,
                .other = (batt_m_cir_Else){
                    .tag = batt_m_cir_Else_tag_Block,
                    .data = {
                        .Block = (batt_m_cir_Block){
                            .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, own.stmts),
                        },
                    },
                },
            },
        },
    }), timing);
    return (batt_m_codegen_EmittedExpr){ .x = val, .typ = res_t, .is_opt = rr.is_opt };
}

static batt_m_cir_Expr batt_m_codegen_Emitter_emit_short_circuit(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrBinary b) {
    batt_m_cir_Expr left = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, b.left, __FILE__, __LINE__).x;
    batt_m_codegen_CPre outer = batt_m_codegen_Emitter_open_pre(arena, self);
    batt_m_cir_Expr right = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, b.right, __FILE__, __LINE__).x;
    batt_m_codegen_CPre own = batt_m_codegen_Emitter_close_pre(arena, self, outer);
    if (batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_len(arena, own.stmts) == INT64_C(0)) {
        if (b.op == batt_m_batt_lang__token_Kind_And) {
            return batt_m_cir_infix(arena, BATT_TEXT("&&"), left, right);
        }
        return batt_m_cir_infix(arena, BATT_TEXT("||"), left, right);
    }
    batt_m_cir_Expr val = batt_m_codegen_Emitter_hoist_value(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_sc_"), batt_i64_to_text(arena, batt_m_codegen_Emitter_next_seq(arena, self)) }, 2), BATT_TEXT("bool"), left);
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, own.stmts, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Assign, .data = { .Assign = (batt_m_cir_Assign){ .place = val, .value = right } } }));
    batt_m_cir_Expr cond = val;
    if (b.op == batt_m_batt_lang__token_Kind_Or) {
        cond = batt_m_cir_prefix(arena, batt_m_cir_PrefixOp_Not, val);
    }
    batt_m_codegen_Emitter_hoist(arena, self, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
        .tag = batt_m_cir_StmtNode_tag_If,
        .data = {
            .If = (batt_m_cir_If){
                .cond = cond,
                .then = (batt_m_cir_Block){
                    .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, own.stmts),
                },
                .other = ((batt_m_cir_Else){ .tag = batt_m_cir_Else_tag_None }),
            },
        },
    }), batt_m_cir_later(arena, own.timing, right.timing));
    return val;
}

static batt_text batt_m_codegen_fn_arithmetic_name(batt_arena *, batt_m_batt_lang__token_Kind op) {
    if (op == batt_m_batt_lang__token_Kind_Plus) {
        return BATT_TEXT("add");
    }
    if (op == batt_m_batt_lang__token_Kind_Minus) {
        return BATT_TEXT("sub");
    }
    if (op == batt_m_batt_lang__token_Kind_Star) {
        return BATT_TEXT("mul");
    }
    if (op == batt_m_batt_lang__token_Kind_Slash) {
        return BATT_TEXT("div");
    }
    return BATT_TEXT("mod");
}

static batt_text batt_m_codegen_fn_comparison_text(batt_arena *, batt_m_batt_lang__token_Kind op) {
    if (op == batt_m_batt_lang__token_Kind_Neq) {
        return BATT_TEXT("!=");
    }
    if (op == batt_m_batt_lang__token_Kind_Lt) {
        return BATT_TEXT("<");
    }
    if (op == batt_m_batt_lang__token_Kind_Le) {
        return BATT_TEXT("<=");
    }
    if (op == batt_m_batt_lang__token_Kind_Gt) {
        return BATT_TEXT(">");
    }
    if (op == batt_m_batt_lang__token_Kind_Ge) {
        return BATT_TEXT(">=");
    }
    return BATT_TEXT("==");
}

static batt_m_cir_Expr batt_m_codegen_Emitter_binary(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__token_Kind op, batt_m_batt_lang__checker_Type t, batt_m_cir_Expr left, batt_m_cir_Expr right) {
    batt_m_batt_lang__checker_TypeKind kind = batt_m_batt_lang__checker_TypeKind_I64;
    if (batt_m_batt_lang__checker_Type_is_value(arena, &t)) {
        kind = batt_m_codegen_Emitter_base_kind(arena, self, t);
    }
    if (batt_m_codegen_fn_is_arithmetic(arena, op)) {
        if (kind == batt_m_batt_lang__checker_TypeKind_U8) {
            return batt_m_cir_call(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), batt_m_codegen_fn_arithmetic_name(arena, op), BATT_TEXT("_u8") }, 3), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ left, right }, 2)));
        }
        return batt_m_cir_call(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), batt_m_codegen_fn_arithmetic_name(arena, op), BATT_TEXT("_i64") }, 3), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ left, right }, 2)));
    }
    if (kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) {
        return batt_m_cir_infix(arena, batt_m_codegen_fn_comparison_text(arena, op), batt_m_cir_member(arena, left, false, BATT_TEXT("tag")), batt_m_cir_member(arena, right, false, BATT_TEXT("tag")));
    }
    return batt_m_cir_infix(arena, batt_m_codegen_fn_comparison_text(arena, op), left, right);
}

static batt_m_cir_Expr batt_m_codegen_Emitter_slice_op(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_SliceOp op, batt_m_cir_Expr x, batt_m_batt_lang__checker_Type t) {
    {
        batt_m_batt_lang__checker_SliceOp _batt_m_0 = op;
        switch (_batt_m_0) {
        case batt_m_batt_lang__checker_SliceOp_Len: {
            return batt_m_cir_prefix(arena, batt_m_cir_PrefixOp_ToI64, batt_m_cir_member(arena, x, true, BATT_TEXT("len")));
        }
        case batt_m_batt_lang__checker_SliceOp_Cap: {
            return batt_m_cir_prefix(arena, batt_m_cir_PrefixOp_ToI64, batt_m_cir_member(arena, x, true, BATT_TEXT("cap")));
        }
        case batt_m_batt_lang__checker_SliceOp_IsEmpty: {
            return batt_m_cir_infix(arena, BATT_TEXT("=="), batt_m_cir_member(arena, x, true, BATT_TEXT("len")), batt_m_cir_named(arena, BATT_TEXT("0")));
        }
        case batt_m_batt_lang__checker_SliceOp_First: {
            return batt_m_cir_call(arena, batt_m_codegen_Emitter_slice_helper(arena, self, BATT_TEXT("first"), BATT_TEXT("FIRST"), t), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ x }, 1)));
        }
        case batt_m_batt_lang__checker_SliceOp_Last: {
            return batt_m_cir_call(arena, batt_m_codegen_Emitter_slice_helper(arena, self, BATT_TEXT("last"), BATT_TEXT("LAST"), t), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ x }, 1)));
        }
        case batt_m_batt_lang__checker_SliceOp_Inspect: {
            return batt_m_cir_call(arena, batt_m_codegen_Emitter_register_inspect_helper(arena, self, t), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_codegen_Emitter_arena_x(arena, self), x }, 2)));
        }
        case batt_m_batt_lang__checker_SliceOp_ToText: {
            if (batt_m_batt_lang__checker_Type_is_mut(arena, &t)) {
                return batt_m_cir_call(arena, BATT_TEXT("batt_mut_u8_slice_to_text"), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_codegen_Emitter_arena_x(arena, self), x }, 2)));
            }
            return batt_m_cir_call(arena, BATT_TEXT("batt_u8_slice_to_text"), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_codegen_Emitter_arena_x(arena, self), x }, 2)));
        }
        }
    }
}

static batt_m_cir_Expr batt_m_codegen_Emitter_embedded(batt_arena *arena, batt_m_codegen_Emitter *self, int64_t idx, bool is_bytes) {
    if ((idx < INT64_C(0)) || _batt_slice_ptr_m_batt_lang__loader_EmbedAsset((&self->prog)->embeds, idx, __FILE__, __LINE__)->is_empty) {
        if (is_bytes) {
            return batt_m_cir_named(arena, BATT_TEXT("batt_empty_u8_slice()"));
        }
        return batt_m_cir_text_of(arena, BATT_TEXT(""));
    }
    if (is_bytes) {
        return batt_m_cir_named(arena, batt_m_codegen_Emitter_register_embed_bytes_helper(arena, self, idx));
    }
    batt_text sym = batt_m_codegen_Emitter_register_embed_helper(arena, self, idx);
    return batt_m_cir_named(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_text_from_bytes("), sym, BATT_TEXT(", sizeof("), sym, BATT_TEXT("))") }, 5));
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
    if (!batt_m_codegen_fn_func_needs_wrapper(arena, fi)) {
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

static bool batt_m_codegen_fn_is_arithmetic(batt_arena *, batt_m_batt_lang__token_Kind op) {
    return (((((op == batt_m_batt_lang__token_Kind_Plus) || (op == batt_m_batt_lang__token_Kind_Minus)) || (op == batt_m_batt_lang__token_Kind_Star)) || (op == batt_m_batt_lang__token_Kind_Slash)) || (op == batt_m_batt_lang__token_Kind_Percent));
}

static batt_text batt_m_codegen_Emitter_wrapper_name(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid) {
    if ((!batt_m_batt_lang__checker_FuncId_is_none(arena, &self->wrapper_fid) && (fid.index > (&self->wrapper_fid)->index)) && !batt_m_codegen_fn_func_list_contains(arena, self->early_wrappers, fid)) {
        batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_push(arena, self->early_wrappers, fid);
    }
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_call_fn_"), _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, fid, __FILE__, __LINE__)->cname }, 2);
}

static batt_text batt_m_codegen_Emitter_callee_name(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid) {
    if (batt_m_codegen_fn_func_needs_wrapper(arena, *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, fid, __FILE__, __LINE__))) {
        return _batt_call_fn_batt_m_codegen_Emitter_wrapper_name(arena, self, fid, __FILE__, __LINE__);
    }
    return _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, fid, __FILE__, __LINE__)->cname;
}

static void batt_m_codegen_Emitter_start_fun(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_Signature decl, batt_m_batt_lang__checker_ResolvedSig sig, batt_text receiver) {
    self->fun = batt_m_codegen_fn_no_func_state(arena);
    self->fun.arena_var = batt_m_codegen_Emitter_new_cvar(arena, self, BATT_TEXT("arena"), BATT_TEXT("batt_arena *"));
    if (!batt_text_is_empty(receiver)) {
        self->fun.receiver = batt_m_codegen_Emitter_new_cvar(arena, self, BATT_TEXT("self"), receiver);
    }
    batt_m_batt_lang__ast_Signature named = (&(&self->frame)->contracts)->decl;
    int64_t n = (int64_t)sig.effect_params->len;
    batt_mut_slice_m_cir_VarId params = _batt_new_slice_cap_m_cir_VarId(arena, batt_add_i64(n, (int64_t)sig.pure_params->len), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_0 = decl.effect_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__ast_Param p = _batt_it_0->ptr[_batt_i_0];
            batt_text other = BATT_TEXT("_");
            if (i < (int64_t)named.effect_params->len) {
                other = _batt_slice_ptr_m_batt_lang__ast_Param(named.effect_params, i, __FILE__, __LINE__)->name;
            }
            _batt_mut_slice_push_m_cir_VarId(params, batt_m_codegen_Emitter_new_cvar(arena, self, batt_m_codegen_fn_cvar_name(arena, p.name, other, i), batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, _batt_slice_get_m_batt_lang__checker_Type(sig.effect_params, i, __FILE__, __LINE__))), __FILE__, __LINE__);
        }
    }
    {
        batt_slice_m_batt_lang__ast_Param _batt_it_1 = decl.pure_params;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t i = (int64_t)_batt_i_1;
            batt_m_batt_lang__ast_Param p = _batt_it_1->ptr[_batt_i_1];
            batt_text other = BATT_TEXT("_");
            if (i < (int64_t)named.pure_params->len) {
                other = _batt_slice_ptr_m_batt_lang__ast_Param(named.pure_params, i, __FILE__, __LINE__)->name;
            }
            _batt_mut_slice_push_m_cir_VarId(params, batt_m_codegen_Emitter_new_cvar(arena, self, batt_m_codegen_fn_cvar_name(arena, p.name, other, batt_add_i64(n, i)), batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, _batt_slice_get_m_batt_lang__checker_Type(sig.pure_params, i, __FILE__, __LINE__))), __FILE__, __LINE__);
        }
    }
    self->fun.params = _batt_as_ro_slice_m_cir_VarId(params);
}

static batt_text batt_m_codegen_fn_cvar_name(batt_arena *arena, batt_text name, batt_text declared, int64_t i) {
    if (!batt_text_eq(name, BATT_TEXT("_"))) {
        return batt_m_codegen_fn_c_name(arena, name);
    }
    if (!batt_text_eq(declared, BATT_TEXT("_"))) {
        return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_param_"), declared }, 2);
    }
    return batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_param_"), batt_i64_to_text(arena, i) }, 2);
}

static bool batt_m_codegen_fn_is_unnamed(batt_arena *, batt_m_batt_lang__ast_Signature decl, int64_t i) {
    int64_t n = (int64_t)decl.effect_params->len;
    if (i < n) {
        return batt_text_eq(*(&_batt_slice_ptr_m_batt_lang__ast_Param(decl.effect_params, i, __FILE__, __LINE__)->name), BATT_TEXT("_"));
    }
    return batt_text_eq(*(&_batt_slice_ptr_m_batt_lang__ast_Param(decl.pure_params, batt_sub_i64(i, n), __FILE__, __LINE__)->name), BATT_TEXT("_"));
}

static batt_m_codegen_WrittenFun batt_m_codegen_Emitter_finish_fun(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__ast_Signature decl, batt_m_util__diag_Pos pos, const batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *stmts) {
    batt_mut_slice_text names = _batt_new_slice_fill_text(arena, BATT_TEXT(""), (int64_t)(*(&(&self->fun)->params))->len, __FILE__, __LINE__);
    batt_mut_slice_m_cir_VarId starts = _batt_new_slice_cap_m_cir_VarId(arena, batt_add_i64((int64_t)(*(&(&self->fun)->params))->len, INT64_C(2)), __FILE__, __LINE__);
    {
        batt_slice_m_cir_VarId _batt_it_0 = (&self->fun)->params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_cir_VarId id = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_m_cir_VarId(starts, id, __FILE__, __LINE__);
        }
    }
    _batt_mut_slice_push_m_cir_VarId(starts, (&self->fun)->arena_var, __FILE__, __LINE__);
    bool has_self = !batt_m_cir_VarId_is_none(arena, &(&self->fun)->receiver);
    if (has_self) {
        _batt_mut_slice_push_m_cir_VarId(starts, (&self->fun)->receiver, __FILE__, __LINE__);
    }
    batt_m_cir_Fun f = (batt_m_cir_Fun){
        .vars = batt_m_util__chunk_chain__T_cir_Var_ChunkChain_to_slice(arena, (&self->fun)->vars),
        .params = _batt_as_ro_slice_m_cir_VarId(starts),
        .block = (batt_m_cir_Block){
            .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, stmts),
        },
    };
    batt_m_cir_CheckResult _batt_m_1 = batt_m_cir_check(arena, f);
    if (_batt_m_1.tag != batt_m_cir_CheckResult_tag_Ok) {
        batt_text problem = _batt_m_1.data.Err;
        batt_m_codegen_Emitter_fail_ir(arena, self, pos, problem);
        return (batt_m_codegen_WrittenFun){
            .body = BATT_TEXT(""),
            .uses_arena = false,
            .uses_self = false,
            .uses_arena_unguarded = false,
            .uses_self_unguarded = false,
            .names = _batt_as_ro_slice_text(names),
            .names_unused = false,
        };
    }
    batt_m_cir_Uses uses = _batt_m_1.data.Ok;
    bool names_unused = false;
    {
        batt_slice_m_cir_VarId _batt_it_2 = (&self->fun)->params;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            int64_t i = (int64_t)_batt_i_2;
            batt_m_cir_VarId id = _batt_it_2->ptr[_batt_i_2];
            if (batt_m_codegen_fn_is_unnamed(arena, decl, i) && _batt_slice_get_bool(uses.all, id.index, __FILE__, __LINE__)) {
                names_unused = true;
            }
        }
    }
    if (names_unused) {
        batt_slice_text written = batt_m_cir_param_names(arena, f);
        {
            batt_slice_m_cir_VarId _batt_it_3 = (&self->fun)->params;
            for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                int64_t i = (int64_t)_batt_i_3;
                batt_m_cir_VarId id = _batt_it_3->ptr[_batt_i_3];
                if (batt_m_codegen_fn_is_unnamed(arena, decl, i) && _batt_slice_get_bool(uses.all, id.index, __FILE__, __LINE__)) {
                    _batt_mut_slice_set_text(names, i, _batt_slice_get_text(written, i, __FILE__, __LINE__), __FILE__, __LINE__);
                }
            }
        }
    }
    return (batt_m_codegen_WrittenFun){
        .body = batt_m_cir_write(arena, f, self->emit_lines),
        .uses_arena = _batt_slice_get_bool(uses.all, (&(&self->fun)->arena_var)->index, __FILE__, __LINE__),
        .uses_self = (has_self && _batt_slice_get_bool(uses.all, (&(&self->fun)->receiver)->index, __FILE__, __LINE__)),
        .uses_arena_unguarded = _batt_slice_get_bool(uses.unguarded, (&(&self->fun)->arena_var)->index, __FILE__, __LINE__),
        .uses_self_unguarded = (has_self && _batt_slice_get_bool(uses.unguarded, (&(&self->fun)->receiver)->index, __FILE__, __LINE__)),
        .names = _batt_as_ro_slice_text(names),
        .names_unused = names_unused,
    };
}

static batt_mut_slice_bool batt_m_codegen_fn_lent_locals(batt_arena *arena, batt_m_batt_lang__checker_IrBody body, batt_m_batt_lang__checker_CheckedProgram prog) {
    batt_mut_slice_bool is_lent = _batt_new_slice_fill_bool(arena, false, (int64_t)body.locals->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_IrExpr _batt_it_0 = body.exprs.list;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_IrExpr e = _batt_it_0->ptr[_batt_i_0];
            {
                batt_m_batt_lang__checker_IrNode _batt_m_1 = e.node;
                switch (_batt_m_1.tag) {
                case batt_m_batt_lang__checker_IrNode_tag_AddrOf: {
                    batt_m_batt_lang__checker_ExprId x = _batt_m_1.data.AddrOf;
                    batt_m_codegen_fn_mark_lent(arena, is_lent, body, x);
                    break;
                }
                case batt_m_batt_lang__checker_IrNode_tag_Method: {
                    batt_m_batt_lang__checker_IrMethod m = _batt_m_1.data.Method;
                    if (!m.arrow && _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &prog.funcs, m.func_id, __FILE__, __LINE__)->recv_mutate) {
                        batt_m_codegen_fn_mark_lent(arena, is_lent, body, m.recv);
                    }
                    break;
                }
                case batt_m_batt_lang__checker_IrNode_tag_EffectOp: {
                    batt_m_batt_lang__checker_IrOpCall c = _batt_m_1.data.EffectOp;
                    if (!c.arrow) {
                        batt_m_codegen_fn_mark_lent(arena, is_lent, body, c.recv);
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
    return is_lent;
}

static void batt_m_codegen_fn_mark_lent(batt_arena *arena, batt_mut_slice_bool is_lent, batt_m_batt_lang__checker_IrBody body, batt_m_batt_lang__checker_ExprId place) {
    batt_m_batt_lang__checker_ExprId cur = place;
    while (true) {
        {
            const batt_m_batt_lang__checker_IrNode *_batt_m_0 = &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &body.exprs, cur, __FILE__, __LINE__)->node;
            switch (_batt_m_0->tag) {
            case batt_m_batt_lang__checker_IrNode_tag_Local: {
                batt_m_batt_lang__checker_LocalId id = _batt_m_0->data.Local;
                if (_batt_call_fn_batt_m_batt_lang__checker_IrBody_local(arena, &body, id, __FILE__, __LINE__)->is_mut) {
                    _batt_mut_slice_set_bool(is_lent, id.index, true, __FILE__, __LINE__);
                }
                return;
            }
            case batt_m_batt_lang__checker_IrNode_tag_Paren: {
                batt_m_batt_lang__checker_ExprId x = _batt_m_0->data.Paren;
                cur = x;
                break;
            }
            case batt_m_batt_lang__checker_IrNode_tag_Field: {
                batt_m_batt_lang__checker_IrField f = _batt_m_0->data.Field;
                if (f.arrow) {
                    return;
                }
                cur = f.x;
                break;
            }
            default: {
                return;
            }
            }
        }
    }
}

static void batt_m_codegen_Emitter_emit_body(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_util__diag_Pos pos) {
    self->fun.locals = _batt_new_slice_fill_m_cir_VarId(arena, batt_m_cir_no_var(arena), (int64_t)(*(&(&self->body)->locals))->len, __FILE__, __LINE__);
    self->fun.is_lent = batt_m_codegen_fn_lent_locals(arena, self->body, self->prog);
    batt_m_codegen_Emitter_emit_stmts(arena, self, out, (&self->body)->root);
    batt_m_codegen_Emitter_emit_body_end(arena, self, out, pos);
}

static void batt_m_codegen_Emitter_emit_steps(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_slice_m_batt_lang__checker_IrStep steps, bool is_caller) {
    {
        batt_slice_m_batt_lang__checker_IrStep _batt_it_0 = steps;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_IrStep s = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Emitter_emit_step(arena, self, out, s, is_caller);
        }
    }
}

static void batt_m_codegen_Emitter_emit_step(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrStep step, bool is_caller) {
    batt_m_util__diag_Pos pos = (&self->fun)->pos;
    {
        batt_m_batt_lang__checker_IrStep _batt_m_0 = step;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_IrStep_tag_CheckParam: {
            batt_m_batt_lang__checker_ParamId id = _batt_m_0.data.CheckParam;
            int64_t i = batt_sub_i64(id.index, (int64_t)(*(&(&(&self->frame)->decl)->effect_params))->len);
            self->fun.pos = _batt_slice_ptr_m_batt_lang__ast_Param((&(&self->frame)->decl)->pure_params, i, __FILE__, __LINE__)->pos;
            batt_m_codegen_Emitter_emit_value_check(arena, self, out, _batt_slice_get_m_batt_lang__checker_IrCheck((&(&self->frame)->sig)->pure_checks, i, __FILE__, __LINE__), batt_m_cir_fixed_var(arena, _batt_slice_get_m_cir_VarId((&self->fun)->params, id.index, __FILE__, __LINE__)), is_caller);
            break;
        }
        case batt_m_batt_lang__checker_IrStep_tag_Requires: {
            int64_t i = _batt_m_0.data.Requires;
            batt_m_codegen_Emitter_emit_contract(arena, self, out, i, BATT_TEXT("requires"), is_caller);
            break;
        }
        case batt_m_batt_lang__checker_IrStep_tag_EnterArena: {
            batt_m_cir_VarId v = batt_m_codegen_Emitter_new_cvar(arena, self, BATT_TEXT("_batt_am"), BATT_TEXT("batt_arena_mark"));
            self->fun.mark = v;
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_decl(arena, self, v, batt_m_cir_call(arena, BATT_TEXT("batt_arena_enter"), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_codegen_Emitter_arena_x(arena, self) }, 1)))));
            break;
        }
        case batt_m_batt_lang__checker_IrStep_tag_KeepResult: {
            break;
        }
        case batt_m_batt_lang__checker_IrStep_tag_CheckResult: {
            batt_m_codegen_Emitter_emit_value_check(arena, self, out, (&(&self->frame)->sig)->return_check, batt_m_cir_fixed_var(arena, (&self->fun)->returned), is_caller);
            break;
        }
        case batt_m_batt_lang__checker_IrStep_tag_Ensures: {
            int64_t i = _batt_m_0.data.Ensures;
            batt_m_codegen_Emitter_emit_contract(arena, self, out, i, BATT_TEXT("ensures"), is_caller);
            break;
        }
        case batt_m_batt_lang__checker_IrStep_tag_LeaveArena: {
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Run, .data = { .Run = batt_m_cir_call(arena, BATT_TEXT("batt_arena_leave"), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_codegen_Emitter_arena_x(arena, self), batt_m_cir_fixed_var(arena, (&self->fun)->mark) }, 2))) } }));
            break;
        }
        }
    }
    self->fun.pos = pos;
}

static void batt_m_codegen_Emitter_emit_value_check(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrCheck check, batt_m_cir_Expr x, bool is_caller) {
    if (!is_caller) {
        batt_m_codegen_Emitter_push_check(arena, self, out, check, x);
        return;
    }
    self->fun.pos = batt_m_codegen_fn_no_pos(arena);
    batt_opt_m_cir_Stmt _batt_m_0 = batt_m_codegen_Emitter_check_stmt(arena, self, check, x, true);
    if (!_batt_m_0.ok) {
        return;
    }
    batt_m_cir_Stmt s = _batt_m_0.value;
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, s);
}

static void batt_m_codegen_Emitter_emit_contract(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, int64_t i, batt_text kind, bool is_caller) {
    batt_m_codegen_Contracts c = (&self->frame)->contracts;
    batt_m_util__diag_Pos pos = (&self->fun)->pos;
    self->fun.pos = _batt_slice_ptr_m_batt_lang__ast_ContractClause(c.clauses, i, __FILE__, __LINE__)->pos;
    batt_m_batt_lang__checker_Condition checked = ((batt_m_batt_lang__checker_Condition){ .tag = batt_m_batt_lang__checker_Condition_tag_None });
    if (i < (int64_t)c.conds->len) {
        checked = _batt_slice_get_m_batt_lang__checker_Condition(c.conds, i, __FILE__, __LINE__);
    }
    batt_m_codegen_CPre outer = batt_m_codegen_Emitter_open_pre(arena, self);
    batt_m_cir_Expr cond = batt_m_codegen_Emitter_emit_condition(arena, self, checked, (&self->fun)->pos, BATT_TEXT("the contract"));
    batt_m_codegen_CPre own = batt_m_codegen_Emitter_close_pre(arena, self, outer);
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, own.stmts, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
        .tag = batt_m_cir_StmtNode_tag_Contract,
        .data = {
            .Contract = (batt_m_cir_Contract){
                .cond = cond,
                .message = batt_text_join(arena, (const batt_text[]){ kind, BATT_TEXT(" failed: "), c.label }, 3),
                .is_caller = is_caller,
            },
        },
    }));
    if (is_caller) {
        batt_m_codegen_fn_move_stmts(arena, own.stmts, out);
    } else {
        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
            .tag = batt_m_cir_StmtNode_tag_Guarded,
            .data = {
                .Guarded = (batt_m_cir_Block){
                    .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, own.stmts),
                },
            },
        }));
    }
    self->fun.pos = pos;
}

static batt_text batt_m_codegen_Emitter_emit_anon_fn(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrAnonFn f) {
    batt_m_batt_lang__ast_AnonFnExpr af = f.decl;
    batt_text aname = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_anon_"), batt_i64_to_text(arena, self->anon_fn_seq) }, 2);
    self->anon_fn_seq = batt_add_i64(self->anon_fn_seq, INT64_C(1));
    if (f.sig.can_be_none) {
        batt_m_codegen_Emitter_register_opt_helper(arena, self, f.sig.return_type);
    }
    batt_m_batt_lang__checker_IrBody outer_body = self->body;
    batt_m_codegen_Frame outer_frame = self->frame;
    batt_m_codegen_CFuncState outer_fun = self->fun;
    self->frame = batt_m_codegen_fn_anon_frame(arena, f);
    batt_m_codegen_Emitter_start_fun(arena, self, af.sig, f.sig, BATT_TEXT(""));
    batt_m_codegen_Emitter_need_paths(arena, self, af.pos);
    if (self->has_err) {
        return BATT_TEXT("");
    }
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    self->fun.pos = af.pos;
    batt_m_codegen_Emitter_emit_steps(arena, self, out, f.paths->enter, false);
    batt_m_codegen_Emitter_start_body(arena, self, *f.body, af.pos);
    if (self->has_err) {
        return BATT_TEXT("");
    }
    batt_m_codegen_Emitter_emit_body(arena, self, out, af.pos);
    if (self->has_err) {
        return BATT_TEXT("");
    }
    batt_m_codegen_WrittenFun w = batt_m_codegen_Emitter_finish_fun(arena, self, af.sig, af.pos, out);
    self->body = outer_body;
    self->frame = outer_frame;
    self->fun = outer_fun;
    batt_m_cir_push_line_directive(arena, self->anon_fns, self->emit_lines, af.pos.file, af.pos.line);
    batt_m_codegen_Emitter_push_fun(arena, self, self->anon_fns, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static "), batt_m_codegen_fn_c_resolved_return_type(arena, (&self->prog)->types, f.sig), BATT_TEXT(" "), aname }, 4), af.sig, f.sig, w, batt_m_codegen_fn_anon_lead(arena, w.uses_arena), batt_m_codegen_fn_anon_lead(arena, w.uses_arena_unguarded));
    batt_m_util__strbuf_StrBuf_push_byte(arena, self->anon_fns, (uint8_t)10);
    return aname;
}

static batt_text batt_m_codegen_fn_anon_lead(batt_arena *, bool uses_arena) {
    if (uses_arena) {
        return BATT_TEXT("batt_arena *arena");
    }
    return BATT_TEXT("batt_arena *");
}

static void batt_m_codegen_Emitter_push_fun(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_text head, batt_m_batt_lang__ast_Signature decl, batt_m_batt_lang__checker_ResolvedSig sig, batt_m_codegen_WrittenFun w, batt_text lead, batt_text lead_nc) {
    batt_text with_checks = batt_m_codegen_fn_format_resolved_params(arena, (&self->prog)->types, decl, sig, lead, true, w.names).params_str;
    if (w.names_unused || !batt_text_eq(lead, lead_nc)) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
            BATT_TEXT("#ifdef BATT_NO_CONTRACTS\n"),
            head,
            BATT_TEXT("("),
            batt_m_codegen_fn_format_resolved_params(arena, (&self->prog)->types, decl, sig, lead_nc, true, _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena))).params_str,
            BATT_TEXT(
                ") {\n"
                "#else\n"
            ),
            head,
            BATT_TEXT("("),
            with_checks,
            BATT_TEXT(
                ") {\n"
                "#endif"
            ),
        }, 9));
    } else {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ head, BATT_TEXT("("), with_checks, BATT_TEXT(") {") }, 4));
    }
    batt_m_util__strbuf_StrBuf_push_text(arena, b, w.body);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("}"));
}

static void batt_m_codegen_Emitter_emit_refined_pred(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt) {
    if (!nt.has_refined_decl) {
        return;
    }
    const batt_m_batt_lang__checker_NamedType *base = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, nt.base_id, __FILE__, __LINE__);
    batt_m_codegen_CFuncState outer_fun = self->fun;
    self->fun = batt_m_codegen_fn_no_func_state(arena);
    self->fun.arena_var = batt_m_codegen_Emitter_new_cvar(arena, self, BATT_TEXT("arena"), BATT_TEXT("batt_arena *"));
    self->fun.receiver = batt_m_codegen_Emitter_new_cvar(arena, self, BATT_TEXT("self"), base->cname);
    self->fun.pos = nt.refined_decl.pos;
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    if (base->kind == batt_m_batt_lang__checker_TypeKind_Refined) {
        batt_m_cir_Expr meets = batt_m_cir_call(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_pred_"), base->slice_key }, 2), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_codegen_Emitter_arena_x(arena, self), batt_m_cir_fixed_var(arena, (&self->fun)->receiver) }, 2)));
        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_if_stmt(arena, self, batt_m_cir_prefix(arena, batt_m_cir_PrefixOp_Not, meets), (batt_m_cir_Block){
            .stmts = _batt_as_ro_slice_m_cir_Stmt(_batt_new_slice_copy_m_cir_Stmt(arena, (const batt_m_cir_Stmt[]){ batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Return, .data = { .Return = (batt_m_cir_Return){ .tag = batt_m_cir_Return_tag_Value, .data = { .Value = batt_m_cir_named(arena, BATT_TEXT("false")) } } } }) }, 1)),
        }));
    }
    batt_m_cir_Expr cond = batt_m_codegen_Emitter_emit_predicate(arena, self, nt);
    batt_m_codegen_Emitter_flush_pre(arena, self, out);
    batt_m_codegen_Emitter_push_return(arena, self, out, cond);
    batt_m_codegen_WrittenFun w = batt_m_codegen_Emitter_finish_fun(arena, self, batt_m_codegen_fn_no_frame(arena).decl, nt.refined_decl.pos, out);
    self->fun = outer_fun;
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
    batt_m_cir_push_line_directive(arena, b, self->emit_lines, nt.refined_decl.pos.file, nt.refined_decl.pos.line);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("static inline bool _batt_pred_"), nt.slice_key, BATT_TEXT("("), batt_m_codegen_fn_anon_lead(arena, w.uses_arena), BATT_TEXT(", "), batt_m_cir_fmt_decl(arena, base->cname, BATT_TEXT("self")), BATT_TEXT(") {") }, 7));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, w.body);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(
        "}\n"
        "#endif"
    ));
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
    batt_m_codegen_fn_emit_refined_checked(arena, b, nt.slice_key, nt.cname);
}

static void batt_m_codegen_Emitter_emit_struct_ctor(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt) {
    batt_text params_str = batt_m_codegen_fn_struct_ctor_params(arena, (&self->prog)->types, nt);
    batt_m_util__strbuf_StrBuf *inits = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(128), __FILE__, __LINE__);
    batt_m_util__strbuf_StrBuf *checks = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(128), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_0 = nt.fields;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_FieldInfo f = _batt_it_0->ptr[_batt_i_0];
            if (i > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, inits, BATT_TEXT(", "));
            }
            batt_m_util__strbuf_StrBuf_push_text(arena, inits, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("."), batt_m_codegen_fn_c_name(arena, f.name), BATT_TEXT(" = "), batt_m_codegen_fn_c_name(arena, f.name) }, 4));
            {
                batt_m_batt_lang__checker_IrCheck _batt_m_1 = f.check;
                if (_batt_m_1.tag == batt_m_batt_lang__checker_IrCheck_tag_Refined) {
                    batt_m_batt_lang__checker_TypeId tid = _batt_m_1.data.Refined;
                    batt_text rkey = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, tid, __FILE__, __LINE__)->slice_key;
                    batt_m_util__strbuf_StrBuf_push_line(arena, checks, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("    _BATT_CONTRACT_AT(_batt_pred_"), rkey, BATT_TEXT("(arena, "), batt_m_codegen_fn_c_name(arena, f.name), BATT_TEXT("), \"refinement failed: "), rkey, BATT_TEXT("\", _batt_file, _batt_line);") }, 7));
                }
            }
        }
    }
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
        batt_m_util__strbuf_StrBuf_to_text(arena, inits),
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
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_util__strbuf_StrBuf_to_text(arena, checks));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT("    return ("),
        nt.cname,
        BATT_TEXT("){ "),
        batt_m_util__strbuf_StrBuf_to_text(arena, inits),
        BATT_TEXT(
            " };\n"
            "}\n"
            "#endif"
        ),
    }, 5));
    batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)10);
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
        batt_m_cir_fmt_decl(arena, ct, BATT_TEXT("value")),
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

static void batt_m_codegen_fn_push_param_decl(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_text ctype, batt_text name) {
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_cir_fmt_decl(arena, ctype, name));
}

static void batt_m_codegen_fn_push_synthetic_line(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, bool emit_lines, batt_text tag) {
    if (!emit_lines) {
        return;
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#line 1 \""), tag, BATT_TEXT("\"") }, 3));
}

static void batt_m_codegen_fn_emit_op_proto(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_Types types, batt_m_batt_lang__checker_EffectOpId id) {
    const batt_m_batt_lang__checker_NamedType *owner = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &types, id.owner, __FILE__, __LINE__);
    batt_m_batt_lang__checker_OpInfo op = _batt_slice_get_m_batt_lang__checker_OpInfo(owner->ops, id.op, __FILE__, __LINE__);
    batt_text recv = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, const "), owner->cname, BATT_TEXT(" *self") }, 3);
    if (op.mutate) {
        recv = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, "), owner->cname, BATT_TEXT(" *self") }, 3);
    }
    if (op.sig.can_be_none) {
        batt_m_codegen_fn_emit_opt_typedef(arena, b, types, op.sig.return_type);
    }
    batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, types, op.decl.sig, op.sig, recv, false, _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)));
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ batt_m_codegen_fn_c_resolved_return_type(arena, types, op.sig), BATT_TEXT(" "), owner->cname, BATT_TEXT("_"), op.name, BATT_TEXT("("), fp.params_str, BATT_TEXT(");") }, 8));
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

static batt_m_cir_Expr batt_m_codegen_Emitter_emit_predicate(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_NamedType nt) {
    batt_m_batt_lang__checker_Condition cond = ((batt_m_batt_lang__checker_Condition){ .tag = batt_m_batt_lang__checker_Condition_tag_None });
    if (batt_m_batt_lang__checker_Types_has(arena, &(&self->prog)->types, nt.id)) {
        cond = _batt_call_fn_batt_m_batt_lang__checker_CheckedProgram_predicate(arena, &self->prog, nt.id, __FILE__, __LINE__);
    }
    return batt_m_codegen_Emitter_emit_condition(arena, self, cond, nt.refined_decl.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'"), nt.name, BATT_TEXT("'") }, 3));
}

static batt_m_cir_Expr batt_m_codegen_Emitter_emit_condition(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Condition cond, batt_m_util__diag_Pos pos, batt_text what) {
    batt_m_batt_lang__checker_Condition _batt_m_0 = cond;
    if (_batt_m_0.tag != batt_m_batt_lang__checker_Condition_tag_Typed) {
        batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("no condition for "), what }, 2));
        return batt_m_cir_named(arena, BATT_TEXT(""));
    }
    batt_m_batt_lang__checker_IrCond c = _batt_m_0.data.Typed;
    bool was_in = self->in_condition;
    self->in_condition = true;
    batt_m_codegen_Emitter_need_index(arena, self, pos, BATT_TEXT("expression"), c.root.index, batt_m_batt_lang__checker_IrExprs_len(arena, &c.exprs));
    batt_m_codegen_Emitter_check_ir(arena, self, c.exprs);
    batt_m_cir_Expr x = batt_m_cir_named(arena, BATT_TEXT(""));
    if (!self->has_err) {
        x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, c.exprs, c.root, __FILE__, __LINE__).x;
    }
    self->in_condition = was_in;
    return x;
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
            if (batt_m_batt_lang__checker_Type_is_void(arena, &e.typ)) {
                has_type = batt_m_codegen_fn_is_ir_call(arena, e.node);
            }
            if (!has_type) {
                batt_m_codegen_Emitter_fail_ir(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("expression "), batt_i64_to_text(arena, i), BATT_TEXT(" has no type") }, 3));
                return;
            }
            batt_m_codegen_Emitter_check_ir_expr(arena, self, exprs, (batt_m_batt_lang__checker_ExprId){ .index = i });
        }
    }
}

static bool batt_m_codegen_fn_is_ir_call(batt_arena *, batt_m_batt_lang__checker_IrNode node) {
    {
        batt_m_batt_lang__checker_IrNode _batt_m_0 = node;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_IrNode_tag_DirectCall:
        case batt_m_batt_lang__checker_IrNode_tag_ValueCall:
        case batt_m_batt_lang__checker_IrNode_tag_Method:
        case batt_m_batt_lang__checker_IrNode_tag_EffectOp:
        case batt_m_batt_lang__checker_IrNode_tag_Push: {
            return true;
        }
        default: {
            return false;
        }
        }
    }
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

static void batt_m_codegen_Emitter_need_pattern(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_ExprId x, batt_m_batt_lang__checker_IrPattern pattern) {
    batt_m_codegen_Emitter_need_value(arena, self, pos, x);
    if (self->has_err) {
        return;
    }
    {
        batt_m_batt_lang__checker_IrPattern _batt_m_0 = pattern;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_IrPattern_tag_Item: {
            batt_m_batt_lang__checker_IrItem it = _batt_m_0.data.Item;
            _batt_call_fn_batt_m_codegen_Emitter_need_item(arena, self, pos, x, it, __FILE__, __LINE__);
            break;
        }
        case batt_m_batt_lang__checker_IrPattern_tag_Some: {
            batt_m_batt_lang__checker_IrSome some = _batt_m_0.data.Some;
            batt_m_codegen_Emitter_need_local(arena, self, pos, some.local);
            if (!batt_m_batt_lang__checker_Types_has(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &some.typ))) {
                batt_m_codegen_Emitter_fail_ir(arena, self, pos, BATT_TEXT("a pattern has no type"));
            }
            if (!_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &(&self->body)->exprs, x, __FILE__, __LINE__)->is_opt) {
                batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("expression "), batt_i64_to_text(arena, x.index), BATT_TEXT(" is never none") }, 3));
            }
            break;
        }
        }
    }
}

static void batt_m_codegen_Emitter_need_item(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_ExprId x, batt_m_batt_lang__checker_IrItem it) {
    batt_m_batt_lang__checker_NamedType nt = batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &(&self->body)->exprs, x, __FILE__, __LINE__));
    batt_m_codegen_Emitter_need_index(arena, self, pos, BATT_TEXT("enumerator"), it.item, batt_m_codegen_fn_item_count(arena, nt));
    batt_m_codegen_Emitter_need_local(arena, self, pos, it.local);
    if (self->has_err || batt_m_batt_lang__checker_LocalId_is_none(arena, &it.local)) {
        return;
    }
    if (!batt_m_codegen_fn_item_payload(arena, nt, it.item)) {
        batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("enumerator "), batt_i64_to_text(arena, it.item), BATT_TEXT(" has no payload") }, 3));
    }
    if (it.by_ptr && !batt_m_batt_lang__checker_Type_is_ptr(arena, &_batt_call_fn_batt_m_batt_lang__checker_IrBody_local(arena, &self->body, it.local, __FILE__, __LINE__)->typ)) {
        batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("variable "), batt_i64_to_text(arena, it.local.index), BATT_TEXT(" is no pointer") }, 3));
    }
}

static int64_t batt_m_codegen_fn_item_count(batt_arena *, batt_m_batt_lang__checker_NamedType nt) {
    if (nt.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
        return (int64_t)nt.enum_values->len;
    }
    return (int64_t)nt.variants->len;
}

static bool batt_m_codegen_fn_item_payload(batt_arena *, batt_m_batt_lang__checker_NamedType nt, int64_t i) {
    return ((nt.kind == batt_m_batt_lang__checker_TypeKind_TaggedEnum) && _batt_slice_ptr_m_batt_lang__checker_VariantInfo(nt.variants, i, __FILE__, __LINE__)->has_payload);
}

static void batt_m_codegen_Emitter_need_arms(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_ExprId x, batt_slice_m_batt_lang__checker_IrArm arms, int64_t user) {
    {
        batt_slice_m_batt_lang__checker_IrArm _batt_it_0 = arms;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_IrArm arm = _batt_it_0->ptr[_batt_i_0];
            if (self->has_err) {
                return;
            }
            {
                batt_slice_m_batt_lang__checker_IrItem _batt_it_1 = arm.items;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_batt_lang__checker_IrItem it = _batt_it_1->ptr[_batt_i_1];
                    _batt_call_fn_batt_m_codegen_Emitter_need_item(arena, self, pos, x, it, __FILE__, __LINE__);
                }
            }
            if ((arm.items->len == 0) && (i < batt_sub_i64((int64_t)arms->len, INT64_C(1)))) {
                batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("arm "), batt_i64_to_text(arena, i), BATT_TEXT(" for '_' is not the last one") }, 3));
            }
            batt_m_codegen_Emitter_need_block(arena, self, pos, arm.body, user);
        }
    }
}

static void batt_m_codegen_Emitter_need_rest(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_IrLetElse s) {
    if (self->has_err) {
        return;
    }
    {
        batt_m_batt_lang__checker_IrRest _batt_m_0 = s.rest;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_IrRest_tag_Covered: {
            if (s.arms->len == 0) {
                batt_m_codegen_Emitter_fail_ir(arena, self, pos, BATT_TEXT("no arm for what the pattern does not take"));
            }
            break;
        }
        case batt_m_batt_lang__checker_IrRest_tag_ReturnNone: {
            {
                batt_m_batt_lang__checker_IrPattern _batt_m_1 = s.pattern;
                if (_batt_m_1.tag == batt_m_batt_lang__checker_IrPattern_tag_Item) {
                    batt_m_codegen_Emitter_fail_ir(arena, self, pos, BATT_TEXT("'none' for an enumerator"));
                }
            }
            break;
        }
        case batt_m_batt_lang__checker_IrRest_tag_ReturnSame: {
            {
                batt_m_batt_lang__checker_IrPattern _batt_m_2 = s.pattern;
                if (_batt_m_2.tag == batt_m_batt_lang__checker_IrPattern_tag_Some) {
                    batt_m_codegen_Emitter_fail_ir(arena, self, pos, BATT_TEXT("an enumerator for 'none'"));
                }
            }
            break;
        }
        case batt_m_batt_lang__checker_IrRest_tag_ReturnAs: {
            batt_m_batt_lang__checker_IrReturnAs r = _batt_m_0.data.ReturnAs;
            batt_m_codegen_Emitter_need_index(arena, self, pos, BATT_TEXT("type"), r.typ.index, batt_m_batt_lang__checker_Types_len(arena, &(&self->prog)->types));
            if (r.items->len == 0) {
                batt_m_codegen_Emitter_fail_ir(arena, self, pos, BATT_TEXT("no enumerator to return"));
            }
            {
                batt_slice_m_batt_lang__checker_IrItemPair _batt_it_3 = r.items;
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                    batt_m_batt_lang__checker_IrItemPair pair = _batt_it_3->ptr[_batt_i_3];
                    _batt_call_fn_batt_m_codegen_Emitter_need_pair(arena, self, pos, s.x, r.typ, pair, __FILE__, __LINE__);
                }
            }
            break;
        }
        }
    }
}

static void batt_m_codegen_Emitter_need_pair(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_ExprId x, batt_m_batt_lang__checker_TypeId ret_id, batt_m_batt_lang__checker_IrItemPair pair) {
    if (self->has_err) {
        return;
    }
    batt_m_batt_lang__checker_NamedType from = batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &(&self->body)->exprs, x, __FILE__, __LINE__));
    batt_m_batt_lang__checker_NamedType to = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, ret_id, __FILE__, __LINE__);
    batt_m_codegen_Emitter_need_index(arena, self, pos, BATT_TEXT("enumerator"), pair.from, batt_m_codegen_fn_item_count(arena, from));
    batt_m_codegen_Emitter_need_index(arena, self, pos, BATT_TEXT("enumerator"), pair.to, batt_m_codegen_fn_item_count(arena, to));
    if (self->has_err) {
        return;
    }
    if ((from.kind != to.kind) || (batt_m_codegen_fn_item_payload(arena, from, pair.from) != batt_m_codegen_fn_item_payload(arena, to, pair.to))) {
        batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("enumerator "), batt_i64_to_text(arena, pair.from), BATT_TEXT(" cannot be returned as "), batt_i64_to_text(arena, pair.to) }, 4));
    }
    if (self->has_err || !batt_m_codegen_fn_item_payload(arena, to, pair.to)) {
        return;
    }
    batt_m_batt_lang__checker_Type payload = _batt_slice_ptr_m_batt_lang__checker_VariantInfo(to.variants, pair.to, __FILE__, __LINE__)->payload;
    if (batt_m_batt_lang__checker_IrCheck_is_none(arena, &pair.check) && batt_m_batt_lang__checker_TypeId_eq(arena, (const batt_m_batt_lang__checker_TypeId[1]){ batt_m_batt_lang__checker_Type_id(arena, &payload) }, batt_m_batt_lang__checker_Type_id(arena, &_batt_slice_ptr_m_batt_lang__checker_VariantInfo(from.variants, pair.from, __FILE__, __LINE__)->payload))) {
        return;
    }
    batt_m_codegen_Emitter_need_check(arena, self, pos, pair.check, payload);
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
        case batt_m_batt_lang__checker_IrStmtNode_tag_Continue: {
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Assign: {
            batt_m_batt_lang__checker_IrAssign s = _batt_m_0.data.Assign;
            batt_m_codegen_Emitter_need_value(arena, self, pos, s.place);
            batt_m_codegen_Emitter_need_value(arena, self, pos, s.value);
            if (!self->has_err && !_batt_call_fn_batt_m_codegen_Emitter_is_writable(arena, self, s.place, __FILE__, __LINE__)) {
                batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("expression "), batt_i64_to_text(arena, s.place.index), BATT_TEXT(" cannot be assigned to") }, 3));
            }
            if (!self->has_err) {
                batt_m_codegen_Emitter_need_check(arena, self, pos, s.check, _batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &(&self->body)->exprs, s.place, __FILE__, __LINE__)->typ);
            }
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Let: {
            batt_m_batt_lang__checker_IrLet s = _batt_m_0.data.Let;
            batt_m_codegen_Emitter_need_local(arena, self, pos, s.local);
            batt_m_codegen_Emitter_need_value(arena, self, pos, s.value);
            if (!batt_m_batt_lang__checker_Types_has(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &s.typ))) {
                batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("statement "), batt_i64_to_text(arena, user), BATT_TEXT(" has no type") }, 3));
            }
            batt_m_codegen_Emitter_need_check(arena, self, pos, s.check, s.typ);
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
            batt_m_codegen_Emitter_need_pattern(arena, self, pos, s.x, s.pattern);
            batt_m_codegen_Emitter_need_block(arena, self, pos, s.then, user);
            batt_m_codegen_Emitter_need_else(arena, self, pos, s.other, user);
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_LetElse: {
            batt_m_batt_lang__checker_IrLetElse s = _batt_m_0.data.LetElse;
            batt_m_codegen_Emitter_need_pattern(arena, self, pos, s.x, s.pattern);
            {
                batt_m_batt_lang__checker_IrPattern _batt_m_3 = s.pattern;
                if (_batt_m_3.tag == batt_m_batt_lang__checker_IrPattern_tag_Some) {
                    batt_m_batt_lang__checker_IrSome some = _batt_m_3.data.Some;
                    batt_m_codegen_Emitter_need_check(arena, self, pos, some.check, some.typ);
                }
            }
            batt_m_codegen_Emitter_need_arms(arena, self, pos, s.x, s.arms, user);
            batt_m_codegen_Emitter_need_rest(arena, self, pos, s);
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Match: {
            batt_m_batt_lang__checker_IrMatch s = _batt_m_0.data.Match;
            batt_m_codegen_Emitter_need_value(arena, self, pos, s.x);
            batt_m_codegen_Emitter_need_arms(arena, self, pos, s.x, s.arms, user);
            break;
        }
        }
    }
}

static bool batt_m_codegen_Emitter_is_writable(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ExprId id) {
    batt_m_batt_lang__checker_IrExprs exprs = (&self->body)->exprs;
    batt_m_batt_lang__checker_ExprId cur = id;
    while (true) {
        {
            const batt_m_batt_lang__checker_IrNode *_batt_m_0 = &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, cur, __FILE__, __LINE__)->node;
            if (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Local) {
                batt_m_batt_lang__checker_LocalId i = _batt_m_0->data.Local;
                return _batt_call_fn_batt_m_batt_lang__checker_IrBody_local(arena, &self->body, i, __FILE__, __LINE__)->is_mut;
            }
            if (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Deref) {
                batt_m_batt_lang__checker_ExprId x = _batt_m_0->data.Deref;
                return (batt_m_batt_lang__checker_Type_is_ptr(arena, &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, x, __FILE__, __LINE__)->typ) && batt_m_batt_lang__checker_Type_is_mut(arena, &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, x, __FILE__, __LINE__)->typ));
            }
            if (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Index) {
                batt_m_batt_lang__checker_IrIndex i = _batt_m_0->data.Index;
                return (batt_m_batt_lang__checker_Type_is_slice(arena, &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, i.x, __FILE__, __LINE__)->typ) && batt_m_batt_lang__checker_Type_is_mut(arena, &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, i.x, __FILE__, __LINE__)->typ));
            }
            if (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Field) {
                batt_m_batt_lang__checker_IrField f = _batt_m_0->data.Field;
                if (f.arrow) {
                    return (batt_m_batt_lang__checker_Type_is_ptr(arena, &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, f.x, __FILE__, __LINE__)->typ) && batt_m_batt_lang__checker_Type_is_mut(arena, &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, f.x, __FILE__, __LINE__)->typ));
                }
                cur = f.x;
            } else if (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Paren) {
                batt_m_batt_lang__checker_ExprId x = _batt_m_0->data.Paren;
                cur = x;
            } else {
                break;
            }
        }
    }
    return false;
}

static void batt_m_codegen_Emitter_need_paths(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos) {
    batt_m_codegen_Frame f = self->frame;
    batt_m_batt_lang__checker_ResolvedSig sig = f.sig;
    if ((int64_t)sig.pure_checks->len != (int64_t)sig.pure_params->len) {
        batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ batt_i64_to_text(arena, (int64_t)sig.pure_checks->len), BATT_TEXT(" checks for the "), batt_i64_to_text(arena, (int64_t)sig.pure_params->len), BATT_TEXT(" parameters") }, 4));
        return;
    }
    {
        batt_slice_m_batt_lang__checker_Type _batt_it_0 = sig.pure_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_Type t = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Emitter_need_check(arena, self, pos, _batt_slice_get_m_batt_lang__checker_IrCheck(sig.pure_checks, i, __FILE__, __LINE__), t);
        }
    }
    batt_m_codegen_Emitter_need_check(arena, self, pos, sig.return_check, sig.return_type);
    int64_t first = batt_add_i64((int64_t)sig.effect_params->len, (int64_t)sig.pure_params->len);
    batt_mut_slice_i64 args = _batt_new_slice_fill_i64(arena, INT64_C(0), batt_add_i64(first, (int64_t)f.contracts.clauses->len), __FILE__, __LINE__);
    batt_mut_slice_i64 leave = _batt_new_slice_fill_i64(arena, INT64_C(0), batt_add_i64(first, (int64_t)f.contracts.clauses->len), __FILE__, __LINE__);
    if (batt_m_codegen_Emitter_count_args(arena, self, pos, args, f.paths->call, first, !f.checks_args) > INT64_C(0)) {
        batt_m_codegen_Emitter_fail_ir(arena, self, pos, BATT_TEXT("the caller enters the arena"));
    }
    int64_t enters = batt_m_codegen_Emitter_count_args(arena, self, pos, args, f.paths->enter, first, f.checks_args);
    batt_slice_m_batt_lang__checker_IrStep path = f.paths->end;
    batt_slice_m_batt_lang__checker_IrStep other = f.paths->value;
    if (sig.has_return) {
        path = f.paths->value;
        other = f.paths->end;
    }
    if (!(other->len == 0)) {
        batt_m_codegen_Emitter_fail_ir(arena, self, pos, BATT_TEXT("steps for a path that the function does not have"));
    }
    int64_t keeps = INT64_C(0);
    int64_t leaves = INT64_C(0);
    int64_t results = INT64_C(0);
    {
        batt_slice_m_batt_lang__checker_IrStep _batt_it_1 = path;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_IrStep s = _batt_it_1->ptr[_batt_i_1];
            {
                batt_m_batt_lang__checker_IrStep _batt_m_2 = s;
                switch (_batt_m_2.tag) {
                case batt_m_batt_lang__checker_IrStep_tag_KeepResult: {
                    keeps = batt_add_i64(keeps, INT64_C(1));
                    break;
                }
                case batt_m_batt_lang__checker_IrStep_tag_CheckResult: {
                    results = batt_add_i64(results, INT64_C(1));
                    break;
                }
                case batt_m_batt_lang__checker_IrStep_tag_Ensures: {
                    int64_t k = _batt_m_2.data.Ensures;
                    batt_m_codegen_Emitter_count_step(arena, self, pos, leave, batt_add_i64(first, k));
                    break;
                }
                case batt_m_batt_lang__checker_IrStep_tag_LeaveArena: {
                    leaves = batt_add_i64(leaves, INT64_C(1));
                    break;
                }
                default: {
                    batt_m_codegen_Emitter_fail_ir(arena, self, pos, BATT_TEXT("a step for the arguments after the body"));
                    break;
                }
                }
            }
        }
    }
    int64_t none_leaves = INT64_C(0);
    {
        batt_slice_m_batt_lang__checker_IrStep _batt_it_3 = f.paths->no_value;
        for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
            batt_m_batt_lang__checker_IrStep s = _batt_it_3->ptr[_batt_i_3];
            {
                batt_m_batt_lang__checker_IrStep _batt_m_4 = s;
                if (_batt_m_4.tag == batt_m_batt_lang__checker_IrStep_tag_LeaveArena) {
                    none_leaves = batt_add_i64(none_leaves, INT64_C(1));
                } else {
                    batt_m_codegen_Emitter_fail_ir(arena, self, pos, BATT_TEXT("a check of 'none'"));
                }
            }
        }
    }
    if (self->has_err) {
        return;
    }
    batt_m_codegen_Emitter_need_steps(arena, self, pos, BATT_TEXT("copies of the result"), keeps, (sig.has_return && f.is_arena));
    batt_m_codegen_Emitter_need_steps(arena, self, pos, BATT_TEXT("starts of the arena"), enters, f.is_arena);
    batt_m_codegen_Emitter_need_steps(arena, self, pos, BATT_TEXT("ends of the arena"), leaves, f.is_arena);
    batt_m_codegen_Emitter_need_steps(arena, self, pos, BATT_TEXT("ends of the arena for 'none'"), none_leaves, (sig.can_be_none && f.is_arena));
    batt_m_codegen_Emitter_need_steps(arena, self, pos, BATT_TEXT("checks of the result"), results, !batt_m_batt_lang__checker_IrCheck_is_none(arena, &sig.return_check));
    {
        batt_slice_m_batt_lang__checker_IrCheck _batt_it_5 = sig.pure_checks;
        for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5->len; _batt_i_5++) {
            int64_t i = (int64_t)_batt_i_5;
            batt_m_batt_lang__checker_IrCheck c = _batt_it_5->ptr[_batt_i_5];
            batt_m_codegen_Emitter_need_steps(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("checks of parameter "), batt_i64_to_text(arena, i) }, 2), _batt_mut_slice_get_i64(args, batt_add_i64((int64_t)sig.effect_params->len, i), __FILE__, __LINE__), !batt_m_batt_lang__checker_IrCheck_is_none(arena, &c));
        }
    }
    {
        batt_slice_m_batt_lang__ast_ContractClause _batt_it_6 = f.contracts.clauses;
        for (size_t _batt_i_6 = 0; _batt_i_6 < _batt_it_6->len; _batt_i_6++) {
            int64_t i = (int64_t)_batt_i_6;
            batt_m_batt_lang__ast_ContractClause cl = _batt_it_6->ptr[_batt_i_6];
            batt_m_codegen_Emitter_need_steps(arena, self, cl.pos, BATT_TEXT("checks before the body"), _batt_mut_slice_get_i64(args, batt_add_i64(first, i), __FILE__, __LINE__), !cl.is_ensures);
            batt_m_codegen_Emitter_need_steps(arena, self, cl.pos, BATT_TEXT("checks after the body"), _batt_mut_slice_get_i64(leave, batt_add_i64(first, i), __FILE__, __LINE__), cl.is_ensures);
        }
    }
    batt_m_codegen_Emitter_need_order(arena, self, pos, f.paths->call, (int64_t)args->len);
    batt_m_codegen_Emitter_need_order(arena, self, pos, f.paths->enter, (int64_t)args->len);
    batt_m_codegen_Emitter_need_order(arena, self, pos, path, (int64_t)args->len);
}

static void batt_m_codegen_Emitter_need_order(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_slice_m_batt_lang__checker_IrStep steps, int64_t limit) {
    int64_t last = batt_neg_i64(INT64_C(1));
    {
        batt_slice_m_batt_lang__checker_IrStep _batt_it_0 = steps;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_IrStep s = _batt_it_0->ptr[_batt_i_0];
            int64_t at = INT64_C(0);
            {
                batt_m_batt_lang__checker_IrStep _batt_m_1 = s;
                switch (_batt_m_1.tag) {
                case batt_m_batt_lang__checker_IrStep_tag_CheckParam: {
                    batt_m_batt_lang__checker_ParamId id = _batt_m_1.data.CheckParam;
                    at = id.index;
                    break;
                }
                case batt_m_batt_lang__checker_IrStep_tag_Requires: {
                    int64_t i = _batt_m_1.data.Requires;
                    at = batt_add_i64(limit, i);
                    break;
                }
                case batt_m_batt_lang__checker_IrStep_tag_EnterArena: {
                    at = batt_mul_i64(limit, INT64_C(2));
                    break;
                }
                case batt_m_batt_lang__checker_IrStep_tag_KeepResult: {
                    at = batt_add_i64(batt_mul_i64(limit, INT64_C(2)), INT64_C(1));
                    break;
                }
                case batt_m_batt_lang__checker_IrStep_tag_CheckResult: {
                    at = batt_add_i64(batt_mul_i64(limit, INT64_C(2)), INT64_C(2));
                    break;
                }
                case batt_m_batt_lang__checker_IrStep_tag_Ensures: {
                    int64_t i = _batt_m_1.data.Ensures;
                    at = batt_add_i64(batt_add_i64(batt_mul_i64(limit, INT64_C(2)), INT64_C(3)), i);
                    break;
                }
                case batt_m_batt_lang__checker_IrStep_tag_LeaveArena: {
                    at = batt_add_i64(batt_mul_i64(limit, INT64_C(3)), INT64_C(3));
                    break;
                }
                }
            }
            if (at <= last) {
                batt_m_codegen_Emitter_fail_ir(arena, self, pos, BATT_TEXT("steps out of order"));
            }
            last = at;
        }
    }
}

static int64_t batt_m_codegen_Emitter_count_args(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_mut_slice_i64 counts, batt_slice_m_batt_lang__checker_IrStep steps, int64_t first, bool is_here) {
    int64_t enters = INT64_C(0);
    int64_t checks = INT64_C(0);
    {
        batt_slice_m_batt_lang__checker_IrStep _batt_it_0 = steps;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_IrStep s = _batt_it_0->ptr[_batt_i_0];
            {
                batt_m_batt_lang__checker_IrStep _batt_m_1 = s;
                switch (_batt_m_1.tag) {
                case batt_m_batt_lang__checker_IrStep_tag_CheckParam: {
                    batt_m_batt_lang__checker_ParamId id = _batt_m_1.data.CheckParam;
                    checks = batt_add_i64(checks, INT64_C(1));
                    batt_m_codegen_Emitter_count_step(arena, self, pos, counts, id.index);
                    break;
                }
                case batt_m_batt_lang__checker_IrStep_tag_Requires: {
                    int64_t i = _batt_m_1.data.Requires;
                    checks = batt_add_i64(checks, INT64_C(1));
                    batt_m_codegen_Emitter_count_step(arena, self, pos, counts, batt_add_i64(first, i));
                    break;
                }
                case batt_m_batt_lang__checker_IrStep_tag_EnterArena: {
                    enters = batt_add_i64(enters, INT64_C(1));
                    break;
                }
                default: {
                    batt_m_codegen_Emitter_fail_ir(arena, self, pos, BATT_TEXT("a step for leaving the function before its body"));
                    break;
                }
                }
            }
        }
    }
    if ((checks > INT64_C(0)) && !is_here) {
        batt_m_codegen_Emitter_fail_ir(arena, self, pos, BATT_TEXT("the arguments are checked on the wrong side of the call"));
    }
    return enters;
}

static void batt_m_codegen_Emitter_count_step(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_mut_slice_i64 counts, int64_t i) {
    if ((i < INT64_C(0)) || (i >= (int64_t)counts->len)) {
        batt_m_codegen_Emitter_fail_ir(arena, self, pos, BATT_TEXT("a step for something that the function does not have"));
        return;
    }
    _batt_mut_slice_set_i64(counts, i, batt_add_i64(_batt_mut_slice_get_i64(counts, i, __FILE__, __LINE__), INT64_C(1)), __FILE__, __LINE__);
}

static void batt_m_codegen_Emitter_need_steps(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_text what, int64_t count, bool is_needed) {
    int64_t want = INT64_C(0);
    if (is_needed) {
        want = INT64_C(1);
    }
    if (count != want) {
        batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ batt_i64_to_text(arena, count), BATT_TEXT(" "), what, BATT_TEXT(", want "), batt_i64_to_text(arena, want) }, 5));
    }
}

static void batt_m_codegen_Emitter_need_check(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__diag_Pos pos, batt_m_batt_lang__checker_IrCheck check, batt_m_batt_lang__checker_Type t) {
    if (self->has_err || !batt_m_batt_lang__checker_Types_has(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t))) {
        return;
    }
    {
        batt_m_batt_lang__checker_IrCheck _batt_m_0 = check;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_IrCheck_tag_None: {
            if (batt_m_codegen_fn_is_refined_type(arena, (&self->prog)->types, t)) {
                batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("no check for '"), _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__)->name, BATT_TEXT("'") }, 3));
            }
            break;
        }
        case batt_m_batt_lang__checker_IrCheck_tag_Refined: {
            batt_m_batt_lang__checker_TypeId tid = _batt_m_0.data.Refined;
            if ((!batt_m_batt_lang__checker_Type_is_value(arena, &t) || !batt_m_batt_lang__checker_TypeId_eq(arena, &tid, batt_m_batt_lang__checker_Type_id(arena, &t))) || !batt_m_codegen_fn_is_refined_type(arena, (&self->prog)->types, t)) {
                batt_m_codegen_Emitter_fail_ir(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("a check of type "), batt_i64_to_text(arena, tid.index), BATT_TEXT(" for a place of type "), batt_i64_to_text(arena, batt_m_batt_lang__checker_Type_id(arena, &t).index) }, 4));
            }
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

static void batt_m_codegen_Emitter_need_args(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_slice_m_batt_lang__checker_ExprId args, batt_m_batt_lang__checker_ResolvedSig sig, batt_text callee) {
    int64_t want = batt_add_i64((int64_t)sig.effect_params->len, (int64_t)sig.pure_params->len);
    if ((int64_t)args->len != want) {
        batt_m_codegen_Emitter_fail_ir(arena, self, _batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, id, __FILE__, __LINE__)->pos, batt_text_join(arena, (const batt_text[]){ batt_i64_to_text(arena, (int64_t)args->len), BATT_TEXT(" arguments for the "), batt_i64_to_text(arena, want), BATT_TEXT(" parameters of "), callee }, 5));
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

static void batt_m_codegen_Emitter_check_ir_op(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_IrOpCall c) {
    batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, c.recv);
    if (self->has_err) {
        return;
    }
    batt_slice_m_batt_lang__checker_OpInfo ops = batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, c.recv, __FILE__, __LINE__)).ops;
    batt_m_codegen_Emitter_need_index(arena, self, _batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, id, __FILE__, __LINE__)->pos, BATT_TEXT("operation"), c.op, (int64_t)ops->len);
    if (self->has_err) {
        return;
    }
    batt_m_codegen_Emitter_need_args(arena, self, exprs, id, c.args, _batt_slice_ptr_m_batt_lang__checker_OpInfo(ops, c.op, __FILE__, __LINE__)->sig, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'"), _batt_slice_ptr_m_batt_lang__checker_OpInfo(ops, c.op, __FILE__, __LINE__)->name, BATT_TEXT("'") }, 3));
}

static void batt_m_codegen_Emitter_check_ir_sub(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_IrSub s) {
    batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, s.x);
    {
        batt_m_batt_lang__checker_IrBound _batt_m_0 = s.low;
        if (_batt_m_0.tag == batt_m_batt_lang__checker_IrBound_tag_At) {
            batt_m_batt_lang__checker_ExprId low = _batt_m_0.data.At;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, low);
        }
    }
    {
        batt_m_batt_lang__checker_IrBound _batt_m_1 = s.high;
        if (_batt_m_1.tag == batt_m_batt_lang__checker_IrBound_tag_At) {
            batt_m_batt_lang__checker_ExprId high = _batt_m_1.data.At;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, high);
        }
    }
}

static void batt_m_codegen_Emitter_check_ir_interp(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_IrInterpValue v) {
    batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, v.x);
    if (self->has_err) {
        return;
    }
    {
        batt_m_batt_lang__checker_IrToText _batt_m_0 = v.to_text;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_IrToText_tag_Bytes: {
            batt_m_codegen_Emitter_need_slice(arena, self, exprs, id, v.x);
            break;
        }
        case batt_m_batt_lang__checker_IrToText_tag_Op: {
            int64_t op = _batt_m_0.data.Op;
            batt_m_codegen_Emitter_need_index(arena, self, _batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, id, __FILE__, __LINE__)->pos, BATT_TEXT("operation"), op, (int64_t)batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, v.x, __FILE__, __LINE__)).ops->len);
            break;
        }
        }
    }
}

static void batt_m_codegen_Emitter_need_slice(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_ExprId x) {
    if (self->has_err) {
        return;
    }
    if (!batt_m_batt_lang__checker_Type_is_slice(arena, &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, x, __FILE__, __LINE__)->typ)) {
        batt_m_codegen_Emitter_fail_ir(arena, self, _batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, id, __FILE__, __LINE__)->pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("expression "), batt_i64_to_text(arena, x.index), BATT_TEXT(" is no slice") }, 3));
    }
}

static void batt_m_codegen_Emitter_need_anon_sig(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrAnonFn f) {
    batt_m_codegen_Verifier v = batt_m_codegen_fn_new_verifier(arena, self->prog);
    batt_m_codegen_Verifier_need_params(arena, &v, f.decl.pos, BATT_TEXT("an anonymous function"), f.decl.sig, f.sig);
    if (v.has_err && !self->has_err) {
        self->has_err = true;
        self->err = v.err;
    }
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
        case batt_m_batt_lang__checker_IrNode_tag_Param: {
            batt_m_batt_lang__checker_ParamId i = _batt_m_0.data.Param;
            batt_m_codegen_Emitter_need_index(arena, self, e.pos, BATT_TEXT("parameter"), i.index, (int64_t)(*(&(&self->fun)->params))->len);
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
            if (self->has_err) {
                return;
            }
            batt_m_batt_lang__checker_VariantInfo info = _batt_slice_get_m_batt_lang__checker_VariantInfo(_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &e.typ), __FILE__, __LINE__)->variants, v.variant, __FILE__, __LINE__);
            batt_m_codegen_Emitter_need_check(arena, self, e.pos, info.check, info.payload);
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Struct: {
            batt_slice_m_batt_lang__checker_IrFieldInit inits = _batt_m_0.data.Struct;
            int64_t n = (int64_t)batt_m_codegen_Emitter_base_type(arena, self, e).fields->len;
            if ((int64_t)inits->len != n) {
                batt_m_codegen_Emitter_fail_ir(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ batt_i64_to_text(arena, (int64_t)inits->len), BATT_TEXT(" values for the "), batt_i64_to_text(arena, n), BATT_TEXT(" fields") }, 4));
            }
            {
                batt_slice_m_batt_lang__checker_FieldInfo _batt_it_1 = batt_m_codegen_Emitter_base_type(arena, self, e).fields;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_batt_lang__checker_FieldInfo f = _batt_it_1->ptr[_batt_i_1];
                    batt_m_codegen_Emitter_need_check(arena, self, e.pos, f.check, f.typ);
                }
            }
            {
                batt_slice_m_batt_lang__checker_IrFieldInit _batt_it_2 = inits;
                for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                    batt_m_batt_lang__checker_IrFieldInit f = _batt_it_2->ptr[_batt_i_2];
                    batt_m_codegen_Emitter_need_index(arena, self, e.pos, BATT_TEXT("field"), f.field, n);
                    batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, f.value);
                }
            }
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Interp: {
            batt_m_batt_lang__checker_IrInterp p = _batt_m_0.data.Interp;
            if ((int64_t)p.parts->len != batt_add_i64((int64_t)p.values->len, INT64_C(1))) {
                batt_m_codegen_Emitter_fail_ir(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ batt_i64_to_text(arena, (int64_t)p.parts->len), BATT_TEXT(" parts of a text around "), batt_i64_to_text(arena, (int64_t)p.values->len), BATT_TEXT(" values") }, 4));
            }
            {
                batt_slice_m_batt_lang__checker_IrInterpValue _batt_it_3 = p.values;
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                    batt_m_batt_lang__checker_IrInterpValue v = _batt_it_3->ptr[_batt_i_3];
                    batt_m_codegen_Emitter_check_ir_interp(arena, self, exprs, id, v);
                }
            }
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_AnonFn: {
            int64_t i = _batt_m_0.data.AnonFn;
            int64_t n = (int64_t)(*(&(&self->body)->anon_fns))->len;
            if (self->in_condition) {
                n = INT64_C(0);
            }
            batt_m_codegen_Emitter_need_index(arena, self, e.pos, BATT_TEXT("anonymous function"), i, n);
            if (!self->has_err) {
                batt_m_codegen_Emitter_need_anon_sig(arena, self, _batt_slice_get_m_batt_lang__checker_IrAnonFn((&self->body)->anon_fns, i, __FILE__, __LINE__));
            }
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_New: {
            batt_m_batt_lang__checker_IrNew n = _batt_m_0.data.New;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, n.value);
            if (!batt_m_batt_lang__checker_Type_is_ptr(arena, &e.typ)) {
                batt_m_codegen_Emitter_fail_ir(arena, self, e.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("expression "), batt_i64_to_text(arena, id.index), BATT_TEXT(" makes no pointer") }, 3));
            }
            batt_m_codegen_Emitter_need_check(arena, self, e.pos, n.check, _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &e.typ), __FILE__, __LINE__));
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_SliceOf: {
            batt_m_batt_lang__checker_IrSliceOf l = _batt_m_0.data.SliceOf;
            {
                batt_slice_m_batt_lang__checker_ExprId _batt_it_4 = l.elems;
                for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                    batt_m_batt_lang__checker_ExprId x = _batt_it_4->ptr[_batt_i_4];
                    batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, x);
                }
            }
            batt_m_codegen_Emitter_need_slice(arena, self, exprs, id, id);
            batt_m_codegen_Emitter_need_check(arena, self, e.pos, l.check, _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &e.typ), __FILE__, __LINE__));
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_SliceFill: {
            batt_m_batt_lang__checker_IrSliceFill f = _batt_m_0.data.SliceFill;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, f.value);
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, f.len);
            batt_m_codegen_Emitter_need_slice(arena, self, exprs, id, id);
            batt_m_codegen_Emitter_need_check(arena, self, e.pos, f.check, _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &e.typ), __FILE__, __LINE__));
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_SliceCap: {
            batt_m_batt_lang__checker_ExprId n = _batt_m_0.data.SliceCap;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, n);
            batt_m_codegen_Emitter_need_slice(arena, self, exprs, id, id);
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
                batt_slice_m_batt_lang__checker_ExprId _batt_it_5 = o.lefts;
                for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5->len; _batt_i_5++) {
                    batt_m_batt_lang__checker_ExprId l = _batt_it_5->ptr[_batt_i_5];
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
            batt_m_codegen_Emitter_need_slice(arena, self, exprs, id, i.x);
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_TextSub: {
            batt_m_batt_lang__checker_IrSub s = _batt_m_0.data.TextSub;
            batt_m_codegen_Emitter_check_ir_sub(arena, self, exprs, id, s);
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_SliceSub: {
            batt_m_batt_lang__checker_IrSub s = _batt_m_0.data.SliceSub;
            batt_m_codegen_Emitter_check_ir_sub(arena, self, exprs, id, s);
            batt_m_codegen_Emitter_need_slice(arena, self, exprs, id, s.x);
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
            batt_m_codegen_Emitter_need_args(arena, self, exprs, id, c.args, _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, c.func_id, __FILE__, __LINE__)->sig, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("function "), batt_i64_to_text(arena, c.func_id.index) }, 2));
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
            batt_m_codegen_Emitter_need_args(arena, self, exprs, id, c.args, shape.fn_sig, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'"), shape.name, BATT_TEXT("'") }, 3));
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Method: {
            batt_m_batt_lang__checker_IrMethod m = _batt_m_0.data.Method;
            batt_m_codegen_Emitter_need_index(arena, self, e.pos, BATT_TEXT("function"), m.func_id.index, batt_m_batt_lang__checker_Funcs_len(arena, &(&self->prog)->funcs));
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, m.recv);
            if (self->has_err) {
                return;
            }
            batt_m_codegen_Emitter_need_args(arena, self, exprs, id, m.args, _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, m.func_id, __FILE__, __LINE__)->sig, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("function "), batt_i64_to_text(arena, m.func_id.index) }, 2));
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Builtin: {
            batt_m_batt_lang__checker_IrOpCall c = _batt_m_0.data.Builtin;
            batt_m_codegen_Emitter_check_ir_op(arena, self, exprs, id, c);
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_EffectOp: {
            batt_m_batt_lang__checker_IrOpCall c = _batt_m_0.data.EffectOp;
            batt_m_codegen_Emitter_check_ir_op(arena, self, exprs, id, c);
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_SliceOp: {
            batt_m_batt_lang__checker_IrSliceCall s = _batt_m_0.data.SliceOp;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, s.x);
            break;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Push: {
            batt_m_batt_lang__checker_IrPush p = _batt_m_0.data.Push;
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, p.x);
            batt_m_codegen_Emitter_need_expr(arena, self, exprs, id, p.value);
            batt_m_codegen_Emitter_need_slice(arena, self, exprs, id, p.x);
            if (!self->has_err) {
                batt_m_codegen_Emitter_need_check(arena, self, e.pos, p.check, _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, p.x, __FILE__, __LINE__)->typ), __FILE__, __LINE__));
            }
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
        case batt_m_batt_lang__checker_IrNode_tag_SliceSub: {
            batt_m_batt_lang__checker_IrSub s = _batt_m_0->data.SliceSub;
            return (batt_opt_m_batt_lang__checker_ExprId){ .ok = true, .value = s.x };
        }
        case batt_m_batt_lang__checker_IrNode_tag_Binary: {
            batt_m_batt_lang__checker_IrBinary b = _batt_m_0->data.Binary;
            return (batt_opt_m_batt_lang__checker_ExprId){ .ok = true, .value = b.left };
        }
        case batt_m_batt_lang__checker_IrNode_tag_Index: {
            batt_m_batt_lang__checker_IrIndex i = _batt_m_0->data.Index;
            return (batt_opt_m_batt_lang__checker_ExprId){ .ok = true, .value = i.x };
        }
        case batt_m_batt_lang__checker_IrNode_tag_TextSub: {
            batt_m_batt_lang__checker_IrSub t = _batt_m_0->data.TextSub;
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
            batt_m_batt_lang__checker_IrOpCall c = _batt_m_0->data.Builtin;
            return (batt_opt_m_batt_lang__checker_ExprId){ .ok = true, .value = c.recv };
        }
        case batt_m_batt_lang__checker_IrNode_tag_EffectOp: {
            batt_m_batt_lang__checker_IrOpCall c = _batt_m_0->data.EffectOp;
            return (batt_opt_m_batt_lang__checker_ExprId){ .ok = true, .value = c.recv };
        }
        case batt_m_batt_lang__checker_IrNode_tag_Push: {
            batt_m_batt_lang__checker_IrPush p = _batt_m_0->data.Push;
            return (batt_opt_m_batt_lang__checker_ExprId){ .ok = true, .value = p.x };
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
            if ((_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Deref) || (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Index)) {
                return true;
            }
            if (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Field) {
                batt_m_batt_lang__checker_IrField f = _batt_m_0->data.Field;
                if (f.arrow) {
                    return true;
                }
                cur = f.x;
            } else if (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Paren) {
                batt_m_batt_lang__checker_ExprId x = _batt_m_0->data.Paren;
                cur = x;
            } else {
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
            if (((((_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Param) || (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Local)) || (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_SelfValue)) || (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Receiver)) || (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Deref)) {
                return true;
            }
            if (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Field) {
                batt_m_batt_lang__checker_IrField f = _batt_m_0->data.Field;
                if (f.arrow) {
                    return true;
                }
                cur = f.x;
            } else {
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
            batt_m_batt_lang__checker_IrOpCall c = _batt_m_0.data.Builtin;
            return !c.arrow;
        }
        case batt_m_batt_lang__checker_IrNode_tag_EffectOp: {
            batt_m_batt_lang__checker_IrOpCall c = _batt_m_0.data.EffectOp;
            return !c.arrow;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Inspect: {
            batt_m_batt_lang__checker_IrInspect i = _batt_m_0.data.Inspect;
            return !i.arrow;
        }
        case batt_m_batt_lang__checker_IrNode_tag_SliceOp:
        case batt_m_batt_lang__checker_IrNode_tag_Push: {
            return true;
        }
        default: {
            return false;
        }
        }
    }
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
        .module_id = nt.module_id,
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
        .module_id = fi.module_id,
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
        .paths = fi.paths,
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

static batt_m_codegen_Emitter * batt_m_codegen_fn_new_emitter(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, bool emit_lines) {
    return _batt_new_m_codegen_Emitter(arena, (batt_m_codegen_Emitter){
        .prog = prog,
        .has_err = false,
        .err = batt_m_util__diag_make(arena, batt_m_codegen_fn_no_pos(arena), BATT_TEXT("")),
        .emit_lines = emit_lines,
        .cur_mod_idx = batt_m_batt_lang__checker_no_module(arena),
        .home_idx = batt_m_batt_lang__checker_no_module(arena),
        .frame = batt_m_codegen_fn_no_frame(arena),
        .header_name = BATT_TEXT(""),
        .has_chain_code = false,
        .chain_code = batt_m_codegen_fn_eexpr(arena, batt_m_cir_named(arena, BATT_TEXT("")), ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void })),
        .chain_place = (batt_m_codegen_EmittedPlace){
            .ptr = batt_m_cir_named(arena, BATT_TEXT("")),
            .typ = ((batt_m_batt_lang__checker_Type){ .tag = batt_m_batt_lang__checker_Type_tag_Void }),
            .is_mut = false,
        },
        .in_condition = false,
        .body = batt_m_codegen_fn_no_body(arena),
        .fun = batt_m_codegen_fn_no_func_state(arena),
        .new_helpers = _batt_new_slice_cap_m_codegen_HelperEntry(arena, INT64_C(32), __FILE__, __LINE__),
        .keep_helpers = _batt_new_slice_cap_m_codegen_HelperEntry(arena, INT64_C(32), __FILE__, __LINE__),
        .keep_roots = _batt_new_slice_cap_m_codegen_HelperEntry(arena, INT64_C(8), __FILE__, __LINE__),
        .inspect_helpers = _batt_new_slice_cap_m_codegen_InspectHelper(arena, INT64_C(32), __FILE__, __LINE__),
        .opt_helpers = _batt_new_slice_cap_m_codegen_HelperEntry(arena, INT64_C(16), __FILE__, __LINE__),
        .local_type_ids = _batt_as_ro_slice_m_batt_lang__checker_TypeId(_batt_new_slice_empty_m_batt_lang__checker_TypeId(arena)),
        .local_slice_ops = _batt_new_slice_cap_m_codegen_LocalSliceOp(arena, INT64_C(32), __FILE__, __LINE__),
        .embed_helpers = _batt_new_m_util__chunk_chain__T_i64_ChunkChain(arena, batt_m_util__chunk_chain__T_i64_make(arena)),
        .embed_bytes_helpers = _batt_new_m_util__chunk_chain__T_i64_ChunkChain(arena, batt_m_util__chunk_chain__T_i64_make(arena)),
        .anon_fn_seq = INT64_C(0),
        .anon_fns = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(256), __FILE__, __LINE__),
        .fnval_thunks = _batt_new_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain(arena, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_make(arena)),
        .early_fnvals = _batt_new_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain(arena, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_make(arena)),
        .wrapper_fid = batt_m_batt_lang__checker_no_func(arena),
        .early_wrappers = _batt_new_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain(arena, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_make(arena)),
    });
}

static void batt_m_codegen_Emitter_emit_func_wrapper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_FuncId fi_idx) {
    batt_m_batt_lang__checker_FuncInfo fi = *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, fi_idx, __FILE__, __LINE__);
    self->frame = batt_m_codegen_fn_func_frame(arena, self->prog, fi);
    batt_m_codegen_Emitter_set_func_context(arena, self, fi);
    batt_m_codegen_Emitter_start_fun(arena, self, fi.decl.sig, fi.sig, batt_m_codegen_Emitter_self_ctype(arena, self, fi));
    batt_m_codegen_FormattedParams fp = batt_m_codegen_fn_format_resolved_params(arena, (&self->prog)->types, fi.decl.sig, fi.sig, batt_m_codegen_fn_func_leading_param(arena, (&self->prog)->types, fi), false, _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)));
    batt_text arg_names = batt_m_codegen_fn_format_arg_names(arena, fi.decl.sig, batt_m_codegen_fn_func_leading_args(arena, fi), _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)));
    batt_text ret_ct = batt_m_codegen_fn_c_resolved_return_type(arena, (&self->prog)->types, fi.sig);
    batt_m_codegen_Emitter_need_paths(arena, self, fi.decl.pos);
    if (self->has_err) {
        return;
    }
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *checks = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    self->wrapper_fid = fi_idx;
    batt_m_codegen_Emitter_emit_steps(arena, self, checks, fi.paths->call, true);
    self->wrapper_fid = batt_m_batt_lang__checker_no_func(arena);
    batt_m_codegen_WrittenFun w = batt_m_codegen_Emitter_finish_fun(arena, self, fi.decl.sig, fi.decl.pos, checks);
    if (self->has_err) {
        return;
    }
    batt_m_codegen_FormattedParams checked_fp = batt_m_codegen_fn_format_resolved_params(arena, (&self->prog)->types, fi.decl.sig, fi.sig, batt_m_codegen_fn_func_leading_param(arena, (&self->prog)->types, fi), false, w.names);
    batt_text checked_args = batt_m_codegen_fn_format_arg_names(arena, fi.decl.sig, batt_m_codegen_fn_func_leading_args(arena, fi), w.names);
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
    batt_m_util__strbuf_StrBuf_push_text(arena, b, w.body);
    if (!batt_text_is_empty(w.body)) {
        batt_m_codegen_fn_push_synthetic_line(arena, b, self->emit_lines, BATT_TEXT("<batt generated>"));
    }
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

static void batt_m_codegen_Emitter_emit_func_def(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_FuncId fi_idx, bool is_extern) {
    batt_m_batt_lang__checker_FuncInfo fi = *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, fi_idx, __FILE__, __LINE__);
    self->frame = batt_m_codegen_fn_func_frame(arena, self->prog, fi);
    batt_m_codegen_Emitter_set_func_context(arena, self, fi);
    batt_m_codegen_Emitter_start_fun(arena, self, fi.decl.sig, fi.sig, batt_m_codegen_Emitter_self_ctype(arena, self, fi));
    batt_m_codegen_Emitter_need_paths(arena, self, fi.decl.pos);
    if (self->has_err) {
        return;
    }
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    self->fun.pos = fi.decl.pos;
    batt_m_codegen_Emitter_emit_steps(arena, self, out, fi.paths->enter, false);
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
    batt_m_codegen_Emitter_emit_body(arena, self, out, fi.decl.pos);
    if (self->has_err) {
        return;
    }
    batt_m_codegen_WrittenFun w = batt_m_codegen_Emitter_finish_fun(arena, self, fi.decl.sig, fi.decl.pos, out);
    if (self->has_err) {
        return;
    }
    batt_m_cir_push_line_directive(arena, b, self->emit_lines, fi.decl.pos.file, fi.decl.pos.line);
    batt_text storage = BATT_TEXT("");
    if (!is_extern) {
        storage = BATT_TEXT("static ");
    }
    batt_text lead = batt_m_codegen_fn_func_leading_param_used(arena, (&self->prog)->types, fi, w.uses_arena, w.uses_self);
    batt_text lead_nc = batt_m_codegen_fn_func_leading_param_used(arena, (&self->prog)->types, fi, w.uses_arena_unguarded, w.uses_self_unguarded);
    batt_m_codegen_Emitter_push_fun(arena, self, b, batt_text_join(arena, (const batt_text[]){ storage, batt_m_codegen_fn_c_resolved_return_type(arena, (&self->prog)->types, fi.sig), BATT_TEXT(" "), fi.cname }, 4), fi.decl.sig, fi.sig, w, lead, lead_nc);
}

static batt_text batt_m_codegen_Emitter_self_ctype(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncInfo fi) {
    if (batt_m_batt_lang__checker_TypeId_is_none(arena, &fi.recv_type_id)) {
        return BATT_TEXT("");
    }
    return batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, _batt_call_fn_batt_m_batt_lang__checker_ptr_type(arena, fi.recv_type_id, fi.recv_mutate, __FILE__, __LINE__));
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
            if (batt_m_batt_lang__checker_ModuleId_eq(arena, &m.home, home_idx) && !batt_m_batt_lang__checker_ModuleInfo_has_files(arena, &m)) {
                _batt_mut_slice_push_m_batt_lang__checker_ModuleId(out, m.id, __FILE__, __LINE__);
            }
        }
    }
    if (!batt_m_batt_lang__checker_ModuleId_is_none(arena, &home_idx)) {
        _batt_mut_slice_push_m_batt_lang__checker_ModuleId(out, home_idx, __FILE__, __LINE__);
    }
    return _batt_as_ro_slice_m_batt_lang__checker_ModuleId(out);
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
        .modules = (&em->prog)->modules,
        .done = _batt_new_slice_fill_bool(arena, false, batt_m_batt_lang__checker_Modules_len(arena, &(&em->prog)->modules), __FILE__, __LINE__),
    };
}

static void batt_m_codegen_Includes_add(batt_arena *arena, batt_m_codegen_Includes *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_ModuleId id) {
    if (_batt_mut_slice_get_bool(self->done, id.index, __FILE__, __LINE__)) {
        return;
    }
    _batt_mut_slice_set_bool(self->done, id.index, true, __FILE__, __LINE__);
    const batt_m_batt_lang__checker_ModuleInfo *m = _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &self->modules, id, __FILE__, __LINE__);
    if (batt_m_batt_lang__checker_ModuleInfo_has_files(arena, m)) {
        batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#include \"mod_"), m->name, BATT_TEXT(".h\"") }, 3));
    } else if (!batt_m_batt_lang__checker_ModuleId_is_none(arena, &m->home)) {
        batt_m_codegen_Includes_add(arena, self, b, m->home);
    }
}

static void batt_m_codegen_Includes_add_all(batt_arena *arena, batt_m_codegen_Includes *self, batt_m_util__strbuf_StrBuf *b, batt_slice_m_batt_lang__checker_ModuleId ids) {
    {
        batt_slice_m_batt_lang__checker_ModuleId _batt_it_0 = ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ModuleId id = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Includes_add(arena, self, b, id);
        }
    }
}

static void batt_m_codegen_Emitter_emit_op_wrapper(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__strbuf_StrBuf *b, batt_m_batt_lang__checker_NamedType nt, batt_m_batt_lang__checker_OpInfo op) {
    self->cur_mod_idx = batt_m_batt_lang__checker_no_module(arena);
    batt_text self_ct = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("const "), nt.cname, BATT_TEXT(" *") }, 3);
    if (op.mutate) {
        self_ct = batt_text_join(arena, (const batt_text[]){ nt.cname, BATT_TEXT(" *") }, 2);
    }
    batt_m_codegen_Emitter_start_fun(arena, self, op.decl.sig, op.sig, self_ct);
    batt_text recv = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_arena *arena, "), self_ct, BATT_TEXT("self") }, 3);
    batt_text ret_ct = batt_m_codegen_fn_c_resolved_return_type(arena, (&self->prog)->types, op.sig);
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    batt_m_codegen_Emitter_emit_steps(arena, self, out, op.paths->call, true);
    batt_mut_slice_m_cir_Expr args = _batt_new_slice_cap_m_cir_Expr(arena, batt_add_i64((int64_t)(*(&(&self->fun)->params))->len, INT64_C(2)), __FILE__, __LINE__);
    _batt_mut_slice_push_m_cir_Expr(args, batt_m_codegen_Emitter_arena_x(arena, self), __FILE__, __LINE__);
    _batt_mut_slice_push_m_cir_Expr(args, batt_m_cir_fixed_var(arena, (&self->fun)->receiver), __FILE__, __LINE__);
    {
        batt_slice_m_cir_VarId _batt_it_0 = (&self->fun)->params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_cir_VarId id = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_m_cir_Expr(args, batt_m_cir_fixed_var(arena, id), __FILE__, __LINE__);
        }
    }
    batt_m_cir_Expr call = batt_m_cir_program_call(arena, batt_m_cir_named(arena, batt_text_join(arena, (const batt_text[]){ nt.cname, BATT_TEXT("_"), op.name }, 3)), _batt_as_ro_slice_m_cir_Expr(args), false, true);
    self->fun.pos = batt_m_codegen_fn_no_pos(arena);
    if (!op.sig.has_return) {
        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Run, .data = { .Run = call } }));
        batt_m_codegen_Emitter_emit_steps(arena, self, out, op.paths->end, true);
    } else if (op.sig.can_be_none) {
        batt_m_codegen_Emitter_emit_checked_opt(arena, self, out, op, ret_ct, call);
    } else {
        batt_m_cir_VarId v = batt_m_codegen_Emitter_new_cvar(arena, self, BATT_TEXT("_batt_result"), ret_ct);
        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_decl(arena, self, v, call));
        self->fun.returned = v;
        batt_m_codegen_Emitter_emit_steps(arena, self, out, op.paths->value, true);
        batt_m_codegen_Emitter_push_return(arena, self, out, batt_m_cir_fixed_var(arena, v));
    }
    batt_m_codegen_WrittenFun w = batt_m_codegen_Emitter_finish_fun(arena, self, op.decl.sig, op.decl.pos, out);
    if (self->has_err) {
        return;
    }
    batt_text name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_call_"), nt.slice_key, BATT_TEXT("_"), op.name }, 4);
    batt_text ret = BATT_TEXT("return ");
    if (!op.sig.has_return) {
        ret = BATT_TEXT("");
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){
        BATT_TEXT(
            "#ifdef BATT_NO_CONTRACTS\n"
            "static inline "
        ),
        ret_ct,
        BATT_TEXT(" "),
        name,
        BATT_TEXT("("),
        batt_m_codegen_fn_format_resolved_params(arena, (&self->prog)->types, op.decl.sig, op.sig, recv, false, _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena))).params_str,
        BATT_TEXT(
            ", const char *, int) {\n"
            "    "
        ),
        ret,
        nt.cname,
        BATT_TEXT("_"),
        op.name,
        BATT_TEXT("("),
        batt_m_codegen_fn_format_arg_names(arena, op.decl.sig, BATT_TEXT("arena, self"), _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena))),
        BATT_TEXT(
            ");\n"
            "}\n"
            "#else\n"
            "static inline "
        ),
        ret_ct,
        BATT_TEXT(" "),
        name,
        BATT_TEXT("("),
        batt_m_codegen_fn_format_resolved_params(arena, (&self->prog)->types, op.decl.sig, op.sig, recv, true, w.names).params_str,
        BATT_TEXT(", const char *_batt_file, int _batt_line) {"),
    }, 20));
    batt_m_util__strbuf_StrBuf_push_text(arena, b, w.body);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(
        "}\n"
        "#endif\n"
    ));
}

static void batt_m_codegen_Emitter_emit_checked_opt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_OpInfo op, batt_text opt_ct, batt_m_cir_Expr call) {
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *checks = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    batt_m_cir_VarId returned = batt_m_codegen_Emitter_new_cvar(arena, self, BATT_TEXT("_batt_result"), batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, op.sig.return_type));
    self->fun.returned = returned;
    batt_m_codegen_Emitter_emit_steps(arena, self, checks, op.paths->value, true);
    if (batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_len(arena, checks) == INT64_C(0)) {
        batt_m_codegen_Emitter_push_return(arena, self, out, call);
        return;
    }
    batt_m_cir_VarId v = batt_m_codegen_Emitter_new_cvar(arena, self, BATT_TEXT("_batt_opt"), opt_ct);
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_decl(arena, self, v, call));
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *then = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    if (batt_m_cir_uses_var(arena, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, checks), returned)) {
        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, then, batt_m_codegen_Emitter_decl(arena, self, returned, batt_m_cir_member(arena, batt_m_cir_fixed_var(arena, v), false, BATT_TEXT("value"))));
    }
    batt_m_codegen_fn_move_stmts(arena, checks, then);
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_if_stmt(arena, self, batt_m_cir_member(arena, batt_m_cir_fixed_var(arena, v), false, BATT_TEXT("ok")), (batt_m_cir_Block){ .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, then) }));
    batt_m_codegen_Emitter_push_return(arena, self, out, batt_m_cir_fixed_var(arena, v));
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
            bool declared = _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, mi, __FILE__, __LINE__)->in_header;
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
            if (batt_m_codegen_fn_func_needs_wrapper(arena, *_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &prog.funcs, fid, __FILE__, __LINE__))) {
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

static batt_opt_m_cir_Stmt batt_m_codegen_Emitter_check_stmt(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrCheck check, batt_m_cir_Expr x, bool is_caller) {
    batt_m_batt_lang__checker_IrCheck _batt_m_0 = check;
    if (_batt_m_0.tag != batt_m_batt_lang__checker_IrCheck_tag_Refined) {
        return (batt_opt_m_cir_Stmt){ .ok = false };
    }
    batt_m_batt_lang__checker_TypeId tid = _batt_m_0.data.Refined;
    batt_text rkey = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, tid, __FILE__, __LINE__)->slice_key;
    batt_m_cir_Expr pred = batt_m_cir_call(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_pred_"), rkey }, 2), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_codegen_Emitter_arena_x(arena, self), x }, 2)));
    return (batt_opt_m_cir_Stmt){
        .ok = true,
        .value = batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
            .tag = batt_m_cir_StmtNode_tag_Contract,
            .data = {
                .Contract = (batt_m_cir_Contract){
                    .cond = pred,
                    .message = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("refinement failed: "), rkey }, 2),
                    .is_caller = is_caller,
                },
            },
        }),
    };
}

static void batt_m_codegen_Emitter_push_check(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrCheck check, batt_m_cir_Expr x) {
    batt_opt_m_cir_Stmt _batt_m_0 = batt_m_codegen_Emitter_check_stmt(arena, self, check, x, false);
    if (!_batt_m_0.ok) {
        return;
    }
    batt_m_cir_Stmt s = _batt_m_0.value;
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
        .tag = batt_m_cir_StmtNode_tag_Guarded,
        .data = {
            .Guarded = (batt_m_cir_Block){
                .stmts = _batt_as_ro_slice_m_cir_Stmt(_batt_new_slice_copy_m_cir_Stmt(arena, (const batt_m_cir_Stmt[]){ s }, 1)),
            },
        },
    }));
}

static bool batt_m_codegen_Emitter_keeps_returned(batt_arena *, const batt_m_codegen_Emitter *self) {
    {
        batt_opt_m_batt_lang__checker_IrStep _batt_or_0 = _batt_slice_first_m_batt_lang__checker_IrStep(*(&(&self->frame)->paths->value));
        batt_m_batt_lang__checker_IrStep _batt_orv_0 = _batt_or_0.ok ? _batt_or_0.value : ((batt_m_batt_lang__checker_IrStep){ .tag = batt_m_batt_lang__checker_IrStep_tag_LeaveArena });
        batt_m_batt_lang__checker_IrStep _batt_m_1 = _batt_orv_0;
        if (_batt_m_1.tag == batt_m_batt_lang__checker_IrStep_tag_KeepResult) {
            return true;
        }
    }
    return false;
}

static batt_m_cir_Expr batt_m_codegen_Emitter_kept(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_Type t, batt_m_cir_Expr x) {
    if (batt_m_codegen_Emitter_keeps_returned(arena, self)) {
        return batt_m_codegen_Emitter_emit_keep(arena, self, t, x);
    }
    return x;
}

static void batt_m_codegen_Emitter_emit_body_end(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_util__diag_Pos pos) {
    if ((&(&self->frame)->sig)->has_return || batt_m_codegen_fn_body_leaves_block(arena, self->body, (&self->body)->root)) {
        return;
    }
    self->fun.pos = pos;
    batt_m_codegen_Emitter_emit_steps(arena, self, out, (&self->frame)->paths->end, false);
}

static void batt_m_codegen_Emitter_emit_stmts(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_BlockId block) {
    {
        batt_slice_m_batt_lang__checker_StmtId _batt_it_0 = _batt_call_fn_batt_m_batt_lang__checker_IrBody_block(arena, &self->body, block, __FILE__, __LINE__);
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_StmtId id = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Emitter_emit_stmt(arena, self, out, id);
        }
    }
}

static batt_m_cir_Block batt_m_codegen_Emitter_emit_block(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_BlockId block) {
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    batt_m_codegen_Emitter_emit_stmts(arena, self, out, block);
    return (batt_m_cir_Block){ .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, out) };
}

static batt_m_cir_Block batt_m_codegen_Emitter_emit_loop_body(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_cir_LoopId id, batt_m_batt_lang__checker_BlockId block) {
    batt_m_cir_LoopId outer = (&self->fun)->loop;
    self->fun.loop = id;
    batt_m_cir_Block body = batt_m_codegen_Emitter_emit_block(arena, self, block);
    self->fun.loop = outer;
    return body;
}

static batt_m_cir_LoopId batt_m_codegen_Emitter_new_loop(batt_arena *, batt_m_codegen_Emitter *self) {
    batt_m_cir_LoopId id = (batt_m_cir_LoopId){ .index = (&self->fun)->loop_cnt };
    self->fun.loop_cnt = batt_add_i64(id.index, INT64_C(1));
    return id;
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
        case batt_m_batt_lang__checker_IrStmtNode_tag_Break:
        case batt_m_batt_lang__checker_IrStmtNode_tag_Continue: {
            return true;
        }
        default: {
            return false;
        }
        }
    }
}

static batt_m_cir_VarId batt_m_codegen_Emitter_new_local(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_LocalId id) {
    batt_m_batt_lang__checker_IrLocal l = *_batt_call_fn_batt_m_batt_lang__checker_IrBody_local(arena, &self->body, id, __FILE__, __LINE__);
    batt_m_cir_VarId v = batt_m_codegen_Emitter_new_cvar(arena, self, batt_m_codegen_fn_c_name(arena, l.name), batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, l.typ));
    _batt_mut_slice_set_m_cir_VarId((&self->fun)->locals, id.index, v, __FILE__, __LINE__);
    return v;
}

static batt_m_codegen_Matched batt_m_codegen_Emitter_emit_matched(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_ExprId id) {
    batt_m_batt_lang__checker_TypeId enum_id = _batt_call_fn_batt_m_codegen_fn_underlying_tid(arena, (&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &(&self->body)->exprs, id, __FILE__, __LINE__)->typ), __FILE__, __LINE__);
    batt_m_batt_lang__checker_NamedType typ = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, enum_id, __FILE__, __LINE__);
    if (!_batt_call_fn_batt_m_codegen_fn_is_ir_place(arena, (&self->body)->exprs, id, __FILE__, __LINE__)) {
        batt_m_cir_Expr val = batt_m_codegen_Emitter_emit_value(arena, self, id).x;
        return (batt_m_codegen_Matched){
            .typ = typ,
            .x = batt_m_codegen_Emitter_emit_matched_var(arena, self, out, typ.cname, val),
            .is_ptr = false,
        };
    }
    batt_m_codegen_EmittedPlace pl = _batt_call_fn_batt_m_codegen_Emitter_emit_ir_place(arena, self, (&self->body)->exprs, id, __FILE__, __LINE__);
    batt_text ctype = batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, _batt_call_fn_batt_m_batt_lang__checker_ptr_type(arena, enum_id, pl.is_mut, __FILE__, __LINE__));
    return (batt_m_codegen_Matched){
        .typ = typ,
        .x = batt_m_codegen_Emitter_emit_matched_var(arena, self, out, ctype, pl.ptr),
        .is_ptr = true,
    };
}

static batt_m_cir_Expr batt_m_codegen_Emitter_emit_matched_var(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_text ctype, batt_m_cir_Expr x) {
    batt_m_codegen_Emitter_flush_pre(arena, self, out);
    batt_m_cir_VarId v = batt_m_codegen_Emitter_new_cvar(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_m_"), batt_i64_to_text(arena, batt_m_codegen_Emitter_next_seq(arena, self)) }, 2), ctype);
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_decl(arena, self, v, x));
    return batt_m_cir_fixed_var(arena, v);
}

static batt_m_cir_Expr batt_m_codegen_Matched_value(batt_arena *arena, const batt_m_codegen_Matched *self) {
    if (self->is_ptr) {
        return batt_m_cir_prefix(arena, batt_m_cir_PrefixOp_Deref, self->x);
    }
    return self->x;
}

static batt_m_cir_Expr batt_m_codegen_Matched_tag(batt_arena *arena, const batt_m_codegen_Matched *self) {
    if ((&self->typ)->kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
        return batt_m_codegen_Matched_value(arena, self);
    }
    return batt_m_cir_member(arena, self->x, self->is_ptr, BATT_TEXT("tag"));
}

static batt_text batt_m_codegen_Matched_item(batt_arena *arena, const batt_m_codegen_Matched *self, int64_t i) {
    if ((&self->typ)->kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
        return batt_text_join(arena, (const batt_text[]){ (&self->typ)->cname, BATT_TEXT("_"), _batt_slice_ptr_m_batt_lang__checker_EnumValueInfo((&self->typ)->enum_values, i, __FILE__, __LINE__)->name }, 3);
    }
    return batt_text_join(arena, (const batt_text[]){ (&self->typ)->cname, BATT_TEXT("_tag_"), _batt_slice_ptr_m_batt_lang__checker_VariantInfo((&self->typ)->variants, i, __FILE__, __LINE__)->name }, 3);
}

static batt_m_cir_Expr batt_m_codegen_Matched_payload(batt_arena *arena, const batt_m_codegen_Matched *self, int64_t i) {
    return batt_m_cir_member(arena, batt_m_cir_member(arena, self->x, self->is_ptr, BATT_TEXT("data")), false, batt_m_codegen_fn_c_name(arena, _batt_slice_ptr_m_batt_lang__checker_VariantInfo((&self->typ)->variants, i, __FILE__, __LINE__)->name));
}

static batt_m_cir_Expr batt_m_codegen_Matched_is(batt_arena *arena, const batt_m_codegen_Matched *self, int64_t i) {
    return batt_m_cir_infix(arena, BATT_TEXT("=="), batt_m_codegen_Matched_tag(arena, self), batt_m_cir_named(arena, batt_m_codegen_Matched_item(arena, self, i)));
}

static batt_m_cir_Expr batt_m_codegen_Matched_is_not(batt_arena *arena, const batt_m_codegen_Matched *self, int64_t i) {
    return batt_m_cir_infix(arena, BATT_TEXT("!="), batt_m_codegen_Matched_tag(arena, self), batt_m_cir_named(arena, batt_m_codegen_Matched_item(arena, self, i)));
}

static batt_m_cir_Expr batt_m_codegen_Matched_is_one_of(batt_arena *arena, const batt_m_codegen_Matched *self, batt_slice_m_batt_lang__checker_IrItem items) {
    batt_m_cir_Expr cond = batt_m_codegen_Matched_is(arena, self, _batt_slice_ptr_m_batt_lang__checker_IrItem(items, INT64_C(0), __FILE__, __LINE__)->item);
    {
        batt_slice_m_batt_lang__checker_IrItem _batt_it_0 = _batt_slice_sub_m_batt_lang__checker_IrItem(arena, items, INT64_C(1), false, INT64_C(0), __FILE__, __LINE__);
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_IrItem it = _batt_it_0->ptr[_batt_i_0];
            cond = batt_m_cir_infix(arena, BATT_TEXT("||"), cond, batt_m_codegen_Matched_is(arena, self, it.item));
        }
    }
    return cond;
}

static void batt_m_codegen_Emitter_emit_payload(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_codegen_Matched m, batt_m_batt_lang__checker_IrItem it) {
    if (batt_m_batt_lang__checker_LocalId_is_none(arena, &it.local)) {
        return;
    }
    batt_m_cir_Expr x = batt_m_codegen_Matched_payload(arena, &m, it.item);
    if (it.by_ptr) {
        x = batt_m_cir_addr(arena, x);
    }
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_decl(arena, self, batt_m_codegen_Emitter_new_local(arena, self, it.local), x));
}

static batt_m_cir_Block batt_m_codegen_Emitter_emit_arm(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_Matched m, batt_m_batt_lang__checker_IrArm arm) {
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    if ((int64_t)arm.items->len == INT64_C(1)) {
        batt_m_codegen_Emitter_emit_payload(arena, self, out, m, _batt_slice_get_m_batt_lang__checker_IrItem(arm.items, INT64_C(0), __FILE__, __LINE__));
    }
    batt_m_codegen_Emitter_emit_stmts(arena, self, out, arm.body);
    return (batt_m_cir_Block){ .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, out) };
}

static batt_m_cir_Stmt batt_m_codegen_Emitter_if_stmt(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_cir_Expr cond, batt_m_cir_Block then) {
    return batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
        .tag = batt_m_cir_StmtNode_tag_If,
        .data = {
            .If = (batt_m_cir_If){
                .cond = cond,
                .then = then,
                .other = ((batt_m_cir_Else){ .tag = batt_m_cir_Else_tag_None }),
            },
        },
    });
}

static batt_m_cir_Expr batt_m_codegen_Emitter_emit_opt_var(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_codegen_EmittedExpr val) {
    return batt_m_codegen_Emitter_emit_matched_var(arena, self, out, batt_m_codegen_Emitter_register_opt_helper(arena, self, val.typ), val.x);
}

static batt_m_codegen_Branch batt_m_codegen_Emitter_emit_if_branch(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrIf s) {
    batt_m_util__diag_Pos pos = (&self->fun)->pos;
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *before = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    batt_m_cir_Expr cond = batt_m_codegen_Emitter_emit_value(arena, self, s.cond).x;
    batt_m_codegen_Emitter_flush_pre(arena, self, before);
    return (batt_m_codegen_Branch){
        .pos = pos,
        .before = before,
        .cond = cond,
        .then = batt_m_codegen_Emitter_emit_block(arena, self, s.then),
        .is_let = false,
    };
}

static batt_m_codegen_Branch batt_m_codegen_Emitter_emit_if_let_branch(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrIfLet s) {
    batt_m_util__diag_Pos pos = (&self->fun)->pos;
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *before = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *then = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    {
        batt_m_batt_lang__checker_IrPattern _batt_m_0 = s.pattern;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_IrPattern_tag_Some: {
            batt_m_batt_lang__checker_IrSome some = _batt_m_0.data.Some;
            batt_m_codegen_EmittedExpr val = batt_m_codegen_Emitter_emit_value(arena, self, s.x);
            batt_m_cir_Expr m = batt_m_codegen_Emitter_emit_opt_var(arena, self, before, val);
            if (!batt_m_batt_lang__checker_LocalId_is_none(arena, &some.local)) {
                batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, then, batt_m_codegen_Emitter_decl(arena, self, batt_m_codegen_Emitter_new_local(arena, self, some.local), batt_m_cir_member(arena, m, false, BATT_TEXT("value"))));
            }
            batt_m_codegen_Emitter_emit_stmts(arena, self, then, s.then);
            return (batt_m_codegen_Branch){
                .pos = pos,
                .before = before,
                .cond = batt_m_cir_member(arena, m, false, BATT_TEXT("ok")),
                .then = (batt_m_cir_Block){ .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, then) },
                .is_let = true,
            };
        }
        case batt_m_batt_lang__checker_IrPattern_tag_Item: {
            batt_m_batt_lang__checker_IrItem it = _batt_m_0.data.Item;
            batt_m_codegen_Matched m = _batt_call_fn_batt_m_codegen_Emitter_emit_matched(arena, self, before, s.x, __FILE__, __LINE__);
            batt_m_codegen_Emitter_emit_payload(arena, self, then, m, it);
            batt_m_codegen_Emitter_emit_stmts(arena, self, then, s.then);
            return (batt_m_codegen_Branch){
                .pos = pos,
                .before = before,
                .cond = batt_m_codegen_Matched_is(arena, &m, it.item),
                .then = (batt_m_cir_Block){ .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, then) },
                .is_let = true,
            };
        }
        }
    }
}

static void batt_m_codegen_Emitter_emit_ifs(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_StmtId first) {
    batt_m_util__stack__T_codegen_Branch_Stack *branches = _batt_new_m_util__stack__T_codegen_Branch_Stack(arena, batt_m_util__stack__T_codegen_Branch_make(arena));
    batt_m_cir_Else other = ((batt_m_cir_Else){ .tag = batt_m_cir_Else_tag_None });
    batt_m_batt_lang__checker_IrElse next = (batt_m_batt_lang__checker_IrElse){ .tag = batt_m_batt_lang__checker_IrElse_tag_If, .data = { .If = first } };
    while (true) {
        {
            batt_m_batt_lang__checker_IrElse _batt_m_0 = next;
            if (_batt_m_0.tag == batt_m_batt_lang__checker_IrElse_tag_None) {
                break;
            }
            if (_batt_m_0.tag == batt_m_batt_lang__checker_IrElse_tag_Block) {
                batt_m_batt_lang__checker_BlockId block = _batt_m_0.data.Block;
                other = (batt_m_cir_Else){ .tag = batt_m_cir_Else_tag_Block, .data = { .Block = batt_m_codegen_Emitter_emit_block(arena, self, block) } };
                break;
            }
            if (_batt_m_0.tag == batt_m_batt_lang__checker_IrElse_tag_If) {
                batt_m_batt_lang__checker_StmtId id = _batt_m_0.data.If;
                batt_m_batt_lang__checker_IrStmt st = *_batt_call_fn_batt_m_batt_lang__checker_IrBody_stmt(arena, &self->body, id, __FILE__, __LINE__);
                self->fun.pos = st.pos;
                next = ((batt_m_batt_lang__checker_IrElse){ .tag = batt_m_batt_lang__checker_IrElse_tag_None });
                {
                    batt_m_batt_lang__checker_IrStmtNode _batt_m_1 = st.node;
                    if (_batt_m_1.tag == batt_m_batt_lang__checker_IrStmtNode_tag_If) {
                        batt_m_batt_lang__checker_IrIf s = _batt_m_1.data.If;
                        batt_m_util__stack__T_codegen_Branch_Stack_push(arena, branches, batt_m_codegen_Emitter_emit_if_branch(arena, self, s));
                        next = s.other;
                    } else {
                        {
                            batt_m_batt_lang__checker_IrStmtNode _batt_m_2 = st.node;
                            if (_batt_m_2.tag == batt_m_batt_lang__checker_IrStmtNode_tag_IfLet) {
                                batt_m_batt_lang__checker_IrIfLet s = _batt_m_2.data.IfLet;
                                batt_m_util__stack__T_codegen_Branch_Stack_push(arena, branches, batt_m_codegen_Emitter_emit_if_let_branch(arena, self, s));
                                next = s.other;
                            }
                        }
                    }
                }
            }
        }
    }
    batt_slice_m_cir_Stmt made = _batt_as_ro_slice_m_cir_Stmt(_batt_new_slice_empty_m_cir_Stmt(arena));
    while (true) {
        batt_opt_m_codegen_Branch _batt_m_3 = batt_m_util__stack__T_codegen_Branch_Stack_pop(arena, branches);
        if (!_batt_m_3.ok) {
            break;
        }
        batt_m_codegen_Branch b = _batt_m_3.value;
        self->fun.pos = b.pos;
        batt_m_cir_Stmt own = batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_If, .data = { .If = (batt_m_cir_If){ .cond = b.cond, .then = b.then, .other = other } } });
        if (!b.is_let && (batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_len(arena, b.before) == INT64_C(0))) {
            other = (batt_m_cir_Else){ .tag = batt_m_cir_Else_tag_If, .data = { .If = _batt_new_m_cir_Stmt(arena, own) } };
            made = _batt_as_ro_slice_m_cir_Stmt(_batt_new_slice_copy_m_cir_Stmt(arena, (const batt_m_cir_Stmt[]){ own }, 1));
            continue;
        }
        batt_m_cir_Block all = (batt_m_cir_Block){ .stmts = batt_m_codegen_fn_with_last(arena, b.before, own) };
        if (b.is_let) {
            all = (batt_m_cir_Block){
                .stmts = _batt_as_ro_slice_m_cir_Stmt(_batt_new_slice_copy_m_cir_Stmt(arena, (const batt_m_cir_Stmt[]){ batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Block, .data = { .Block = all } }) }, 1)),
            };
        }
        other = (batt_m_cir_Else){ .tag = batt_m_cir_Else_tag_Block, .data = { .Block = all } };
        made = all.stmts;
    }
    {
        batt_slice_m_cir_Stmt _batt_it_4 = made;
        for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
            batt_m_cir_Stmt st = _batt_it_4->ptr[_batt_i_4];
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, st);
        }
    }
}

static batt_slice_m_cir_Stmt batt_m_codegen_fn_with_last(batt_arena *arena, const batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *list, batt_m_cir_Stmt last) {
    batt_mut_slice_m_cir_Stmt all = _batt_new_slice_cap_m_cir_Stmt(arena, batt_add_i64(batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_len(arena, list), INT64_C(1)), __FILE__, __LINE__);
    {
        batt_slice_m_cir_Stmt _batt_it_0 = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, list);
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_cir_Stmt s = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_m_cir_Stmt(all, s, __FILE__, __LINE__);
        }
    }
    _batt_mut_slice_push_m_cir_Stmt(all, last, __FILE__, __LINE__);
    return _batt_as_ro_slice_m_cir_Stmt(all);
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

static bool batt_m_codegen_fn_any_loop_break(batt_arena *arena, batt_m_batt_lang__checker_IrBody body, batt_slice_m_batt_lang__checker_IrArm arms) {
    {
        batt_slice_m_batt_lang__checker_IrArm _batt_it_0 = arms;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_IrArm arm = _batt_it_0->ptr[_batt_i_0];
            if (batt_m_codegen_fn_has_loop_break(arena, body, arm.body)) {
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
            return batt_m_codegen_fn_any_loop_break(arena, body, s.arms);
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Match: {
            batt_m_batt_lang__checker_IrMatch s = _batt_m_0->data.Match;
            return batt_m_codegen_fn_any_loop_break(arena, body, s.arms);
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_While:
        case batt_m_batt_lang__checker_IrStmtNode_tag_Range:
        case batt_m_batt_lang__checker_IrStmtNode_tag_Each:
        case batt_m_batt_lang__checker_IrStmtNode_tag_Let:
        case batt_m_batt_lang__checker_IrStmtNode_tag_Assign:
        case batt_m_batt_lang__checker_IrStmtNode_tag_Call:
        case batt_m_batt_lang__checker_IrStmtNode_tag_Assert:
        case batt_m_batt_lang__checker_IrStmtNode_tag_Return:
        case batt_m_batt_lang__checker_IrStmtNode_tag_Continue: {
            return false;
        }
        }
    }
}

static void batt_m_codegen_Emitter_push_return(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_cir_Expr x) {
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Return, .data = { .Return = (batt_m_cir_Return){ .tag = batt_m_cir_Return_tag_Value, .data = { .Value = x } } } }));
}

static void batt_m_codegen_Emitter_emit_return_val(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_cir_Expr x) {
    batt_slice_m_batt_lang__checker_IrStep steps = (&self->frame)->paths->value;
    batt_m_batt_lang__checker_Type ret_t = (&(&self->frame)->sig)->return_type;
    batt_text opt_ct = BATT_TEXT("");
    if ((&(&self->frame)->sig)->can_be_none) {
        opt_ct = batt_m_codegen_Emitter_register_opt_helper(arena, self, ret_t);
    }
    batt_m_cir_Expr val = x;
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *inner = out;
    if (!(steps->len == 0)) {
        inner = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
        batt_m_cir_VarId v = batt_m_codegen_Emitter_new_cvar(arena, self, BATT_TEXT("_batt_result"), batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, ret_t));
        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_decl(arena, self, v, batt_m_codegen_Emitter_kept(arena, self, ret_t, x)));
        self->fun.returned = v;
        batt_m_codegen_Emitter_emit_steps(arena, self, inner, steps, false);
        val = batt_m_cir_fixed_var(arena, v);
    }
    if (!batt_text_is_empty(opt_ct)) {
        val = batt_m_codegen_fn_c_opt_some(arena, opt_ct, val);
    }
    batt_m_codegen_Emitter_push_return(arena, self, inner, val);
    if (!(steps->len == 0)) {
        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
            .tag = batt_m_cir_StmtNode_tag_Block,
            .data = {
                .Block = (batt_m_cir_Block){
                    .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, inner),
                },
            },
        }));
    }
}

static void batt_m_codegen_Emitter_emit_return_opt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_codegen_EmittedExpr r) {
    batt_m_batt_lang__checker_Type ret_t = (&(&self->frame)->sig)->return_type;
    batt_slice_m_batt_lang__checker_IrStep steps = (&self->frame)->paths->value;
    batt_text opt_ct = batt_m_codegen_Emitter_register_opt_helper(arena, self, ret_t);
    batt_text own_ct = batt_m_codegen_Emitter_register_opt_helper(arena, self, r.typ);
    if (batt_text_eq(own_ct, opt_ct) && (steps->len == 0)) {
        batt_m_codegen_Emitter_push_return(arena, self, out, r.x);
        return;
    }
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *inner = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    batt_m_cir_VarId v = batt_m_codegen_Emitter_new_cvar(arena, self, BATT_TEXT("_batt_opt"), own_ct);
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_decl(arena, self, v, r.x));
    batt_m_cir_Expr opt = batt_m_cir_fixed_var(arena, v);
    batt_m_cir_Expr has_value = batt_m_cir_member(arena, opt, false, BATT_TEXT("ok"));
    batt_m_cir_Expr value = batt_m_cir_member(arena, opt, false, BATT_TEXT("value"));
    if (batt_m_codegen_Emitter_keeps_returned(arena, self) && !batt_m_codegen_Emitter_is_keep_plain(arena, self, r.typ)) {
        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_if_stmt(arena, self, has_value, (batt_m_cir_Block){
            .stmts = _batt_as_ro_slice_m_cir_Stmt(_batt_new_slice_copy_m_cir_Stmt(arena, (const batt_m_cir_Stmt[]){
                batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
                    .tag = batt_m_cir_StmtNode_tag_Assign,
                    .data = {
                        .Assign = (batt_m_cir_Assign){
                            .place = value,
                            .value = batt_m_codegen_Emitter_kept(arena, self, r.typ, value),
                        },
                    },
                }),
            }, 1)),
        }));
    }
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *checks = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *leave = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    batt_m_cir_VarId returned = batt_m_codegen_Emitter_new_cvar(arena, self, BATT_TEXT("_batt_result"), batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, ret_t));
    self->fun.returned = returned;
    {
        batt_slice_m_batt_lang__checker_IrStep _batt_it_0 = steps;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_IrStep s = _batt_it_0->ptr[_batt_i_0];
            {
                batt_m_batt_lang__checker_IrStep _batt_m_1 = s;
                if (_batt_m_1.tag == batt_m_batt_lang__checker_IrStep_tag_LeaveArena) {
                    batt_m_codegen_Emitter_emit_step(arena, self, leave, s, false);
                } else {
                    batt_m_codegen_Emitter_emit_step(arena, self, checks, s, false);
                }
            }
        }
    }
    if (batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_len(arena, checks) > INT64_C(0)) {
        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *looked_at = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
        if (batt_m_cir_uses_var(arena, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, checks), returned)) {
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, looked_at, batt_m_codegen_Emitter_decl(arena, self, returned, batt_m_codegen_Emitter_adapt_slice_ro(arena, self, value, r.typ, ret_t)));
        }
        batt_m_codegen_fn_move_stmts(arena, checks, looked_at);
        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
            .tag = batt_m_cir_StmtNode_tag_Guarded,
            .data = {
                .Guarded = (batt_m_cir_Block){
                    .stmts = _batt_as_ro_slice_m_cir_Stmt(_batt_new_slice_copy_m_cir_Stmt(arena, (const batt_m_cir_Stmt[]){
                        batt_m_codegen_Emitter_if_stmt(arena, self, has_value, (batt_m_cir_Block){
                            .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, looked_at),
                        }),
                    }, 1)),
                },
            },
        }));
    }
    batt_m_codegen_fn_move_stmts(arena, leave, inner);
    if (batt_text_eq(own_ct, opt_ct)) {
        batt_m_codegen_Emitter_push_return(arena, self, inner, opt);
    } else {
        batt_m_codegen_Emitter_push_return(arena, self, inner, batt_m_cir_choice(arena, has_value, batt_m_codegen_fn_c_opt_some(arena, opt_ct, batt_m_codegen_Emitter_adapt_slice_ro(arena, self, value, r.typ, ret_t)), batt_m_codegen_fn_c_opt_none(arena, opt_ct)));
    }
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
        .tag = batt_m_cir_StmtNode_tag_Block,
        .data = {
            .Block = (batt_m_cir_Block){
                .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, inner),
            },
        },
    }));
}

static void batt_m_codegen_Emitter_emit_return_none(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out) {
    batt_text opt_ct = batt_m_codegen_Emitter_register_opt_helper(arena, self, (&(&self->frame)->sig)->return_type);
    batt_m_codegen_Emitter_emit_steps(arena, self, out, (&self->frame)->paths->no_value, false);
    batt_m_codegen_Emitter_push_return(arena, self, out, batt_m_codegen_fn_c_opt_none(arena, opt_ct));
}

static void batt_m_codegen_Emitter_emit_return_item(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_codegen_Matched m, batt_m_batt_lang__checker_NamedType ret, batt_m_batt_lang__checker_IrItemPair pair) {
    bool has_payload = ((ret.kind != batt_m_batt_lang__checker_TypeKind_IntEnum) && _batt_slice_ptr_m_batt_lang__checker_VariantInfo(ret.variants, pair.to, __FILE__, __LINE__)->has_payload);
    if (!has_payload) {
        batt_m_codegen_Emitter_emit_return_val(arena, self, out, batt_m_codegen_fn_c_enum_value(arena, ret, pair.to));
        return;
    }
    batt_m_batt_lang__checker_VariantInfo to = _batt_slice_get_m_batt_lang__checker_VariantInfo(ret.variants, pair.to, __FILE__, __LINE__);
    batt_m_cir_Expr x = batt_m_codegen_Matched_payload(arena, &m, pair.from);
    batt_m_codegen_Emitter_push_check(arena, self, out, pair.check, x);
    batt_m_codegen_Emitter_emit_return_val(arena, self, out, batt_m_codegen_fn_c_variant(arena, ret.cname, to.name, batt_m_codegen_Emitter_adapt_slice_ro(arena, self, x, _batt_slice_ptr_m_batt_lang__checker_VariantInfo(m.typ.variants, pair.from, __FILE__, __LINE__)->payload, to.payload)));
}

static void batt_m_codegen_Emitter_emit_let_else(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrLetElse s, batt_m_batt_lang__checker_IrItem it) {
    batt_m_util__diag_Pos pos = (&self->fun)->pos;
    batt_m_codegen_Matched m = _batt_call_fn_batt_m_codegen_Emitter_emit_matched(arena, self, out, s.x, __FILE__, __LINE__);
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *rest = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    {
        batt_m_batt_lang__checker_IrRest _batt_m_0 = s.rest;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_IrRest_tag_Covered:
        case batt_m_batt_lang__checker_IrRest_tag_ReturnNone: {
            int64_t last = batt_sub_i64((int64_t)s.arms->len, INT64_C(1));
            batt_m_codegen_Emitter_emit_taken(arena, self, rest, m, _batt_slice_sub_m_batt_lang__checker_IrArm(arena, s.arms, INT64_C(0), true, last, __FILE__, __LINE__));
            {
                batt_slice_m_cir_Stmt _batt_it_1 = batt_m_codegen_Emitter_emit_arm(arena, self, m, _batt_slice_get_m_batt_lang__checker_IrArm(s.arms, last, __FILE__, __LINE__)).stmts;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_cir_Stmt st = _batt_it_1->ptr[_batt_i_1];
                    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, rest, st);
                }
            }
            break;
        }
        case batt_m_batt_lang__checker_IrRest_tag_ReturnSame: {
            batt_m_codegen_Emitter_emit_taken(arena, self, rest, m, s.arms);
            self->fun.pos = pos;
            batt_m_codegen_Emitter_emit_return_val(arena, self, rest, batt_m_codegen_Matched_value(arena, &m));
            break;
        }
        case batt_m_batt_lang__checker_IrRest_tag_ReturnAs: {
            batt_m_batt_lang__checker_IrReturnAs r = _batt_m_0.data.ReturnAs;
            batt_m_codegen_Emitter_emit_taken(arena, self, rest, m, s.arms);
            self->fun.pos = pos;
            batt_m_batt_lang__checker_NamedType ret = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, r.typ, __FILE__, __LINE__);
            {
                batt_slice_m_batt_lang__checker_IrItemPair _batt_it_2 = r.items;
                for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                    int64_t i = (int64_t)_batt_i_2;
                    batt_m_batt_lang__checker_IrItemPair pair = _batt_it_2->ptr[_batt_i_2];
                    if (i == batt_sub_i64((int64_t)r.items->len, INT64_C(1))) {
                        batt_m_codegen_Emitter_emit_return_item(arena, self, rest, m, ret, pair);
                    } else {
                        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *one = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
                        batt_m_codegen_Emitter_emit_return_item(arena, self, one, m, ret, pair);
                        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, rest, batt_m_codegen_Emitter_if_stmt(arena, self, batt_m_codegen_Matched_is(arena, &m, pair.from), (batt_m_cir_Block){ .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, one) }));
                    }
                }
            }
            break;
        }
        }
    }
    self->fun.pos = pos;
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_if_stmt(arena, self, batt_m_codegen_Matched_is_not(arena, &m, it.item), (batt_m_cir_Block){ .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, rest) }));
    batt_m_codegen_Emitter_emit_payload(arena, self, out, m, it);
}

static void batt_m_codegen_Emitter_emit_taken(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_codegen_Matched m, batt_slice_m_batt_lang__checker_IrArm arms) {
    {
        batt_slice_m_batt_lang__checker_IrArm _batt_it_0 = arms;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_IrArm arm = _batt_it_0->ptr[_batt_i_0];
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_if_stmt(arena, self, _batt_call_fn_batt_m_codegen_Matched_is_one_of(arena, &m, arm.items, __FILE__, __LINE__), batt_m_codegen_Emitter_emit_arm(arena, self, m, arm)));
        }
    }
}

static void batt_m_codegen_Emitter_emit_opt_let_else(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrLetElse s, batt_m_batt_lang__checker_IrSome some) {
    batt_m_util__diag_Pos pos = (&self->fun)->pos;
    batt_m_codegen_EmittedExpr val = batt_m_codegen_Emitter_emit_value(arena, self, s.x);
    batt_m_cir_Expr m = batt_m_codegen_Emitter_emit_opt_var(arena, self, out, val);
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *rest = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    if (s.arms->len == 0) {
        batt_m_codegen_Emitter_emit_return_none(arena, self, rest);
    } else {
        batt_m_codegen_Emitter_emit_stmts(arena, self, rest, _batt_slice_ptr_m_batt_lang__checker_IrArm(s.arms, INT64_C(0), __FILE__, __LINE__)->body);
    }
    self->fun.pos = pos;
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_if_stmt(arena, self, batt_m_cir_prefix(arena, batt_m_cir_PrefixOp_Not, batt_m_cir_member(arena, m, false, BATT_TEXT("ok"))), (batt_m_cir_Block){ .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, rest) }));
    batt_m_cir_Expr x = batt_m_codegen_Emitter_adapt_slice_ro(arena, self, batt_m_cir_member(arena, m, false, BATT_TEXT("value")), val.typ, some.typ);
    if (batt_m_batt_lang__checker_LocalId_is_none(arena, &some.local)) {
        batt_m_codegen_Emitter_push_check(arena, self, out, some.check, x);
        return;
    }
    batt_m_cir_VarId v = batt_m_codegen_Emitter_new_local(arena, self, some.local);
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_decl(arena, self, v, x));
    batt_m_codegen_Emitter_push_check(arena, self, out, some.check, batt_m_cir_fixed_var(arena, v));
}

static bool batt_m_codegen_fn_is_plain_read(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id) {
    batt_m_batt_lang__checker_ExprId cur = id;
    while (true) {
        {
            const batt_m_batt_lang__checker_IrNode *_batt_m_0 = &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, cur, __FILE__, __LINE__)->node;
            switch (_batt_m_0->tag) {
            case batt_m_batt_lang__checker_IrNode_tag_Param:
            case batt_m_batt_lang__checker_IrNode_tag_Local:
            case batt_m_batt_lang__checker_IrNode_tag_Receiver: {
                return true;
            }
            case batt_m_batt_lang__checker_IrNode_tag_Field: {
                batt_m_batt_lang__checker_IrField f = _batt_m_0->data.Field;
                cur = f.x;
                break;
            }
            case batt_m_batt_lang__checker_IrNode_tag_Paren: {
                batt_m_batt_lang__checker_ExprId x = _batt_m_0->data.Paren;
                cur = x;
                break;
            }
            case batt_m_batt_lang__checker_IrNode_tag_Deref: {
                batt_m_batt_lang__checker_ExprId x = _batt_m_0->data.Deref;
                cur = x;
                break;
            }
            default: {
                return false;
            }
            }
        }
    }
    return false;
}

static void batt_m_codegen_Emitter_emit_arms_in_turn(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_codegen_Matched m, batt_slice_m_batt_lang__checker_IrArm arms) {
    batt_mut_slice_m_cir_Block blocks = _batt_new_slice_cap_m_cir_Block(arena, (int64_t)arms->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_IrArm _batt_it_0 = arms;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_IrArm arm = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_m_cir_Block(blocks, batt_m_codegen_Emitter_emit_arm(arena, self, m, arm), __FILE__, __LINE__);
        }
    }
    int64_t alone = INT64_C(0);
    while (((alone < (int64_t)arms->len) && !((*(&_batt_slice_ptr_m_batt_lang__checker_IrArm(arms, alone, __FILE__, __LINE__)->items))->len == 0)) && batt_m_codegen_fn_body_leaves_block(arena, self->body, _batt_slice_ptr_m_batt_lang__checker_IrArm(arms, alone, __FILE__, __LINE__)->body)) {
        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_if_stmt(arena, self, _batt_call_fn_batt_m_codegen_Matched_is_one_of(arena, &m, _batt_slice_ptr_m_batt_lang__checker_IrArm(arms, alone, __FILE__, __LINE__)->items, __FILE__, __LINE__), _batt_mut_slice_get_m_cir_Block(blocks, alone, __FILE__, __LINE__)));
        alone = batt_add_i64(alone, INT64_C(1));
    }
    batt_slice_m_cir_Stmt rest = _batt_as_ro_slice_m_cir_Stmt(_batt_new_slice_empty_m_cir_Stmt(arena));
    batt_m_cir_Else other = ((batt_m_cir_Else){ .tag = batt_m_cir_Else_tag_None });
    int64_t i = (int64_t)arms->len;
    while (i > alone) {
        i = batt_sub_i64(i, INT64_C(1));
        if ((*(&_batt_slice_ptr_m_batt_lang__checker_IrArm(arms, i, __FILE__, __LINE__)->items))->len == 0) {
            rest = _batt_as_ro_slice_m_cir_Stmt(_batt_new_slice_copy_m_cir_Stmt(arena, (const batt_m_cir_Stmt[]){ batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Block, .data = { .Block = _batt_mut_slice_get_m_cir_Block(blocks, i, __FILE__, __LINE__) } }) }, 1));
            other = (batt_m_cir_Else){ .tag = batt_m_cir_Else_tag_Block, .data = { .Block = _batt_mut_slice_get_m_cir_Block(blocks, i, __FILE__, __LINE__) } };
            continue;
        }
        batt_m_cir_Stmt one = batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
            .tag = batt_m_cir_StmtNode_tag_If,
            .data = {
                .If = (batt_m_cir_If){
                    .cond = _batt_call_fn_batt_m_codegen_Matched_is_one_of(arena, &m, _batt_slice_ptr_m_batt_lang__checker_IrArm(arms, i, __FILE__, __LINE__)->items, __FILE__, __LINE__),
                    .then = _batt_mut_slice_get_m_cir_Block(blocks, i, __FILE__, __LINE__),
                    .other = other,
                },
            },
        });
        rest = _batt_as_ro_slice_m_cir_Stmt(_batt_new_slice_copy_m_cir_Stmt(arena, (const batt_m_cir_Stmt[]){ one }, 1));
        other = (batt_m_cir_Else){ .tag = batt_m_cir_Else_tag_If, .data = { .If = _batt_new_m_cir_Stmt(arena, one) } };
    }
    {
        batt_slice_m_cir_Stmt _batt_it_1 = rest;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_cir_Stmt s = _batt_it_1->ptr[_batt_i_1];
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, s);
        }
    }
}

static batt_m_cir_Expr batt_m_codegen_Emitter_emit_looked_at(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ExprId id) {
    if (_batt_call_fn_batt_m_codegen_fn_is_ir_place(arena, (&self->body)->exprs, id, __FILE__, __LINE__)) {
        return _batt_call_fn_batt_m_codegen_Emitter_emit_ir_place(arena, self, (&self->body)->exprs, id, __FILE__, __LINE__).ptr;
    }
    return batt_m_codegen_Emitter_emit_value(arena, self, id).x;
}

static void batt_m_codegen_Emitter_emit_match(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrMatch s) {
    batt_m_util__diag_Pos pos = (&self->fun)->pos;
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *inner = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    if ((*(&_batt_slice_ptr_m_batt_lang__checker_IrArm(s.arms, INT64_C(0), __FILE__, __LINE__)->items))->len == 0) {
        if (!_batt_call_fn_batt_m_codegen_fn_is_plain_read(arena, (&self->body)->exprs, s.x, __FILE__, __LINE__)) {
            batt_m_cir_Expr x = batt_m_codegen_Emitter_emit_looked_at(arena, self, s.x);
            batt_m_codegen_Emitter_flush_pre(arena, self, inner);
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Run, .data = { .Run = x } }));
        }
        batt_m_codegen_Emitter_emit_stmts(arena, self, inner, _batt_slice_ptr_m_batt_lang__checker_IrArm(s.arms, INT64_C(0), __FILE__, __LINE__)->body);
    } else {
        batt_m_codegen_Matched m = _batt_call_fn_batt_m_codegen_Emitter_emit_matched(arena, self, inner, s.x, __FILE__, __LINE__);
        if ((((int64_t)s.arms->len == INT64_C(2)) && ((int64_t)(*(&_batt_slice_ptr_m_batt_lang__checker_IrArm(s.arms, INT64_C(0), __FILE__, __LINE__)->items))->len == INT64_C(1))) && ((*(&_batt_slice_ptr_m_batt_lang__checker_IrArm(s.arms, INT64_C(1), __FILE__, __LINE__)->items))->len == 0)) {
            batt_m_cir_Block then = batt_m_codegen_Emitter_emit_arm(arena, self, m, _batt_slice_get_m_batt_lang__checker_IrArm(s.arms, INT64_C(0), __FILE__, __LINE__));
            batt_m_cir_Else other = ((batt_m_cir_Else){ .tag = batt_m_cir_Else_tag_None });
            if (!(_batt_call_fn_batt_m_batt_lang__checker_IrBody_block(arena, &self->body, _batt_slice_ptr_m_batt_lang__checker_IrArm(s.arms, INT64_C(1), __FILE__, __LINE__)->body, __FILE__, __LINE__)->len == 0)) {
                other = (batt_m_cir_Else){ .tag = batt_m_cir_Else_tag_Block, .data = { .Block = batt_m_codegen_Emitter_emit_arm(arena, self, m, _batt_slice_get_m_batt_lang__checker_IrArm(s.arms, INT64_C(1), __FILE__, __LINE__)) } };
            }
            self->fun.pos = pos;
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
                .tag = batt_m_cir_StmtNode_tag_If,
                .data = {
                    .If = (batt_m_cir_If){
                        .cond = batt_m_codegen_Matched_is(arena, &m, _batt_slice_ptr_m_batt_lang__checker_IrItem(_batt_slice_ptr_m_batt_lang__checker_IrArm(s.arms, INT64_C(0), __FILE__, __LINE__)->items, INT64_C(0), __FILE__, __LINE__)->item),
                        .then = then,
                        .other = other,
                    },
                },
            }));
        } else if (batt_m_codegen_fn_any_loop_break(arena, self->body, s.arms)) {
            batt_m_codegen_Emitter_emit_arms_in_turn(arena, self, inner, m, s.arms);
        } else {
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_emit_switch(arena, self, m, s.arms));
        }
    }
    self->fun.pos = pos;
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
        .tag = batt_m_cir_StmtNode_tag_Block,
        .data = {
            .Block = (batt_m_cir_Block){
                .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, inner),
            },
        },
    }));
}

static batt_m_cir_Stmt batt_m_codegen_Emitter_emit_switch(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_Matched m, batt_slice_m_batt_lang__checker_IrArm arms) {
    batt_m_util__diag_Pos pos = (&self->fun)->pos;
    batt_mut_slice_m_cir_Case cases = _batt_new_slice_cap_m_cir_Case(arena, (int64_t)arms->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_IrArm _batt_it_0 = arms;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_IrArm arm = _batt_it_0->ptr[_batt_i_0];
            batt_mut_slice_text items = _batt_new_slice_cap_text(arena, (int64_t)arm.items->len, __FILE__, __LINE__);
            {
                batt_slice_m_batt_lang__checker_IrItem _batt_it_1 = arm.items;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_batt_lang__checker_IrItem it = _batt_it_1->ptr[_batt_i_1];
                    _batt_mut_slice_push_text(items, batt_m_codegen_Matched_item(arena, &m, it.item), __FILE__, __LINE__);
                }
            }
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *body = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
            {
                batt_slice_m_cir_Stmt _batt_it_2 = batt_m_codegen_Emitter_emit_arm(arena, self, m, arm).stmts;
                for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                    batt_m_cir_Stmt st = _batt_it_2->ptr[_batt_i_2];
                    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, body, st);
                }
            }
            self->fun.pos = pos;
            if (!batt_m_codegen_fn_body_leaves_block(arena, self->body, arm.body)) {
                batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, body, (batt_m_cir_Stmt){
                    .pos = batt_m_codegen_fn_no_pos(arena),
                    .node = ((batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_EndCase }),
                });
            }
            _batt_mut_slice_push_m_cir_Case(cases, (batt_m_cir_Case){
                .items = _batt_as_ro_slice_text(items),
                .body = (batt_m_cir_Block){ .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, body) },
            }, __FILE__, __LINE__);
        }
    }
    return batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
        .tag = batt_m_cir_StmtNode_tag_Switch,
        .data = {
            .Switch = (batt_m_cir_Switch){
                .x = batt_m_codegen_Matched_tag(arena, &m),
                .cases = _batt_as_ro_slice_m_cir_Case(cases),
            },
        },
    });
}

static void batt_m_codegen_Emitter_emit_let(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrLet s) {
    batt_m_cir_Expr x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir_as(arena, self, (&self->body)->exprs, s.value, s.typ, __FILE__, __LINE__);
    batt_m_codegen_Emitter_flush_pre(arena, self, out);
    if (!batt_m_batt_lang__checker_LocalId_is_none(arena, &s.local)) {
        batt_m_cir_VarId v = batt_m_codegen_Emitter_new_local(arena, self, s.local);
        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_decl(arena, self, v, x));
        batt_m_codegen_Emitter_push_check(arena, self, out, s.check, batt_m_cir_fixed_var(arena, v));
        return;
    }
    if (batt_m_batt_lang__checker_IrCheck_is_none(arena, &s.check)) {
        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Run, .data = { .Run = x } }));
        return;
    }
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *inner = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    batt_m_cir_VarId v = batt_m_codegen_Emitter_new_cvar(arena, self, BATT_TEXT("_batt_discard"), batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, s.typ));
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_decl(arena, self, v, x));
    batt_m_codegen_Emitter_push_check(arena, self, inner, s.check, batt_m_cir_fixed_var(arena, v));
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
        .tag = batt_m_cir_StmtNode_tag_Block,
        .data = {
            .Block = (batt_m_cir_Block){
                .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, inner),
            },
        },
    }));
}

static batt_m_cir_Expr batt_m_codegen_AssignPlace_at(batt_arena *arena, const batt_m_codegen_AssignPlace *self, batt_m_cir_Expr base) {
    batt_m_cir_Expr x = base;
    if (self->through == batt_m_codegen_PlaceStep_Deref) {
        x = batt_m_cir_prefix(arena, batt_m_cir_PrefixOp_Deref, base);
    }
    {
        batt_slice_text _batt_it_0 = self->fields;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_text f = _batt_it_0->ptr[_batt_i_0];
            x = batt_m_cir_member(arena, x, ((self->through == batt_m_codegen_PlaceStep_Arrow) && (i == INT64_C(0))), f);
        }
    }
    return x;
}

static int64_t batt_m_codegen_fn_count_fields(batt_arena *arena, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id) {
    int64_t n = INT64_C(0);
    batt_m_batt_lang__checker_ExprId cur = id;
    while (true) {
        {
            const batt_m_batt_lang__checker_IrNode *_batt_m_0 = &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, cur, __FILE__, __LINE__)->node;
            switch (_batt_m_0->tag) {
            case batt_m_batt_lang__checker_IrNode_tag_Paren: {
                batt_m_batt_lang__checker_ExprId x = _batt_m_0->data.Paren;
                cur = x;
                break;
            }
            case batt_m_batt_lang__checker_IrNode_tag_Field: {
                batt_m_batt_lang__checker_IrField f = _batt_m_0->data.Field;
                n = batt_add_i64(n, INT64_C(1));
                if (f.arrow) {
                    return n;
                }
                cur = f.x;
                break;
            }
            default: {
                return n;
            }
            }
        }
    }
    return n;
}

static batt_m_codegen_AssignPlace batt_m_codegen_Emitter_emit_assign_place(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_ExprId id) {
    batt_m_batt_lang__checker_IrExprs exprs = (&self->body)->exprs;
    batt_mut_slice_text from_end = _batt_new_slice_cap_text(arena, _batt_call_fn_batt_m_codegen_fn_count_fields(arena, exprs, id, __FILE__, __LINE__), __FILE__, __LINE__);
    batt_m_batt_lang__checker_ExprId cur = id;
    while (true) {
        {
            const batt_m_batt_lang__checker_IrNode *_batt_m_0 = &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, cur, __FILE__, __LINE__)->node;
            if (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Paren) {
                batt_m_batt_lang__checker_ExprId x = _batt_m_0->data.Paren;
                cur = x;
            } else if (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Field) {
                batt_m_batt_lang__checker_IrField f = _batt_m_0->data.Field;
                _batt_mut_slice_push_text(from_end, batt_m_codegen_fn_c_name(arena, _batt_slice_ptr_m_batt_lang__checker_FieldInfo(batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, f.x, __FILE__, __LINE__)).fields, f.field, __FILE__, __LINE__)->name), __FILE__, __LINE__);
                cur = f.x;
                if (f.arrow) {
                    return (batt_m_codegen_AssignPlace){
                        .base = batt_m_codegen_EmittedExpr_operand(arena, (const batt_m_codegen_EmittedExpr[1]){ _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, cur, __FILE__, __LINE__) }),
                        .through = batt_m_codegen_PlaceStep_Arrow,
                        .fields = batt_m_codegen_fn_reversed(arena, _batt_as_ro_slice_text(from_end)),
                    };
                }
            } else if (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Index) {
                batt_m_codegen_PlaceStep through = batt_m_codegen_PlaceStep_Deref;
                if ((int64_t)from_end->len > INT64_C(0)) {
                    through = batt_m_codegen_PlaceStep_Arrow;
                }
                return (batt_m_codegen_AssignPlace){
                    .base = batt_m_codegen_EmittedPlace_operand(arena, (const batt_m_codegen_EmittedPlace[1]){ _batt_call_fn_batt_m_codegen_Emitter_emit_ir_place(arena, self, exprs, cur, __FILE__, __LINE__) }),
                    .through = through,
                    .fields = batt_m_codegen_fn_reversed(arena, _batt_as_ro_slice_text(from_end)),
                };
            } else if (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Deref) {
                batt_m_batt_lang__checker_ExprId x = _batt_m_0->data.Deref;
                return (batt_m_codegen_AssignPlace){
                    .base = batt_m_codegen_EmittedExpr_operand(arena, (const batt_m_codegen_EmittedExpr[1]){ _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, x, __FILE__, __LINE__) }),
                    .through = batt_m_codegen_PlaceStep_Deref,
                    .fields = batt_m_codegen_fn_reversed(arena, _batt_as_ro_slice_text(from_end)),
                };
            } else {
                break;
            }
        }
    }
    batt_m_codegen_EmittedExpr v = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, cur, __FILE__, __LINE__);
    batt_m_codegen_Operand base = (batt_m_codegen_Operand){
        .x = (batt_m_cir_Expr){ .node = v.x.node, .timing = batt_m_cir_Timing_Fixed },
        .typ = v.typ,
    };
    return (batt_m_codegen_AssignPlace){
        .base = base,
        .through = batt_m_codegen_PlaceStep_None,
        .fields = batt_m_codegen_fn_reversed(arena, _batt_as_ro_slice_text(from_end)),
    };
}

static batt_slice_text batt_m_codegen_fn_reversed(batt_arena *arena, batt_slice_text names) {
    batt_mut_slice_text out = _batt_new_slice_cap_text(arena, (int64_t)names->len, __FILE__, __LINE__);
    int64_t i = (int64_t)names->len;
    while (i > INT64_C(0)) {
        i = batt_sub_i64(i, INT64_C(1));
        _batt_mut_slice_push_text(out, _batt_slice_get_text(names, i, __FILE__, __LINE__), __FILE__, __LINE__);
    }
    return _batt_as_ro_slice_text(out);
}

static void batt_m_codegen_Emitter_emit_assign(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrAssign s) {
    batt_m_batt_lang__checker_IrExprs exprs = (&self->body)->exprs;
    batt_m_batt_lang__checker_Type t = _batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, s.place, __FILE__, __LINE__)->typ;
    {
        const batt_m_batt_lang__checker_IrNode *_batt_m_0 = &_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, s.place, __FILE__, __LINE__)->node;
        if (_batt_m_0->tag == batt_m_batt_lang__checker_IrNode_tag_Index) {
            batt_m_batt_lang__checker_IrIndex i = _batt_m_0->data.Index;
            batt_m_codegen_EmittedExpr x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, i.x, __FILE__, __LINE__);
            batt_m_codegen_Operands *ops = batt_m_codegen_fn_operands(arena, INT64_C(3), true);
            _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, batt_m_codegen_EmittedExpr_operand(arena, &x), __FILE__, __LINE__);
            batt_m_codegen_Emitter_emit_operand(arena, self, ops, exprs, i.index);
            batt_m_codegen_Emitter_emit_operand_as(arena, self, ops, exprs, s.value, t, ((batt_m_batt_lang__checker_IrCheck){ .tag = batt_m_batt_lang__checker_IrCheck_tag_None }));
            batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_MUT_SLICE_SET"), batt_m_batt_lang__checker_Type_id(arena, &x.typ));
            batt_text name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_mut_slice_set_"), batt_m_codegen_Emitter_slice_key(arena, self, x.typ) }, 2);
            batt_m_codegen_Emitter_flush_pre(arena, self, out);
            if (batt_m_batt_lang__checker_IrCheck_is_none(arena, &s.check)) {
                batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Run, .data = { .Run = batt_m_cir_checked_call(arena, name, batt_m_codegen_Operands_exprs(arena, ops)) } }));
                return;
            }
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *inner = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
            batt_m_cir_VarId v = batt_m_codegen_Emitter_new_cvar(arena, self, BATT_TEXT("_batt_v"), batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, t));
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_decl(arena, self, v, _batt_call_fn_batt_m_codegen_Operands_at(arena, ops, INT64_C(2), __FILE__, __LINE__)));
            batt_m_codegen_Emitter_push_check(arena, self, inner, s.check, batt_m_cir_fixed_var(arena, v));
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Run, .data = { .Run = batt_m_cir_checked_call(arena, name, _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ _batt_call_fn_batt_m_codegen_Operands_at(arena, ops, INT64_C(0), __FILE__, __LINE__), _batt_call_fn_batt_m_codegen_Operands_at(arena, ops, INT64_C(1), __FILE__, __LINE__), batt_m_cir_fixed_var(arena, v) }, 3))) } }));
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
                .tag = batt_m_cir_StmtNode_tag_Block,
                .data = {
                    .Block = (batt_m_cir_Block){
                        .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, inner),
                    },
                },
            }));
            return;
        }
    }
    batt_m_codegen_AssignPlace place = _batt_call_fn_batt_m_codegen_Emitter_emit_assign_place(arena, self, s.place, __FILE__, __LINE__);
    batt_m_codegen_Operands *ops = batt_m_codegen_fn_operands(arena, INT64_C(2), false);
    _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, place.base, __FILE__, __LINE__);
    batt_m_codegen_Emitter_emit_operand_as(arena, self, ops, exprs, s.value, t, ((batt_m_batt_lang__checker_IrCheck){ .tag = batt_m_batt_lang__checker_IrCheck_tag_None }));
    batt_m_codegen_Emitter_keep_order(arena, self, ops, _batt_as_ro_slice_i64(_batt_new_slice_copy_i64(arena, (const int64_t[]){ INT64_C(1), INT64_C(0) }, 2)));
    batt_m_codegen_Emitter_flush_pre(arena, self, out);
    batt_m_cir_Expr to = batt_m_codegen_AssignPlace_at(arena, &place, _batt_call_fn_batt_m_codegen_Operands_at(arena, ops, INT64_C(0), __FILE__, __LINE__));
    if (batt_m_batt_lang__checker_IrCheck_is_none(arena, &s.check) || (_batt_call_fn_batt_m_codegen_Operands_at(arena, ops, INT64_C(0), __FILE__, __LINE__).timing == batt_m_cir_Timing_Fixed)) {
        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
            .tag = batt_m_cir_StmtNode_tag_Assign,
            .data = {
                .Assign = (batt_m_cir_Assign){
                    .place = to,
                    .value = _batt_call_fn_batt_m_codegen_Operands_at(arena, ops, INT64_C(1), __FILE__, __LINE__),
                },
            },
        }));
        batt_m_codegen_Emitter_push_check(arena, self, out, s.check, to);
        return;
    }
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *inner = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    batt_m_cir_VarId v = batt_m_codegen_Emitter_new_cvar(arena, self, BATT_TEXT("_batt_v"), batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, t));
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_decl(arena, self, v, _batt_call_fn_batt_m_codegen_Operands_at(arena, ops, INT64_C(1), __FILE__, __LINE__)));
    batt_m_codegen_Emitter_push_check(arena, self, inner, s.check, batt_m_cir_fixed_var(arena, v));
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Assign, .data = { .Assign = (batt_m_cir_Assign){ .place = to, .value = batt_m_cir_fixed_var(arena, v) } } }));
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
        .tag = batt_m_cir_StmtNode_tag_Block,
        .data = {
            .Block = (batt_m_cir_Block){
                .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, inner),
            },
        },
    }));
}

static batt_m_cir_Stmt batt_m_codegen_Emitter_emit_while(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrWhile s) {
    batt_m_util__diag_Pos pos = (&self->fun)->pos;
    batt_m_cir_LoopId id = batt_m_codegen_Emitter_new_loop(arena, self);
    batt_m_codegen_CPre outer = batt_m_codegen_Emitter_open_pre(arena, self);
    batt_m_cir_Expr cond = batt_m_codegen_Emitter_emit_value(arena, self, s.cond).x;
    batt_m_codegen_CPre own = batt_m_codegen_Emitter_close_pre(arena, self, outer);
    if (batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_len(arena, own.stmts) == INT64_C(0)) {
        batt_m_cir_Block body = batt_m_codegen_Emitter_emit_loop_body(arena, self, id, s.body);
        self->fun.pos = pos;
        return batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_While, .data = { .While = (batt_m_cir_While){ .id = id, .cond = cond, .body = body } } });
    }
    batt_m_cir_Expr done = batt_m_cir_prefix(arena, batt_m_cir_PrefixOp_Not, batt_m_cir_paren(arena, cond));
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, own.stmts, batt_m_codegen_Emitter_if_stmt(arena, self, done, (batt_m_cir_Block){
        .stmts = _batt_as_ro_slice_m_cir_Stmt(_batt_new_slice_copy_m_cir_Stmt(arena, (const batt_m_cir_Stmt[]){ batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Break, .data = { .Break = id } }) }, 1)),
    }));
    {
        batt_slice_m_cir_Stmt _batt_it_0 = batt_m_codegen_Emitter_emit_loop_body(arena, self, id, s.body).stmts;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_cir_Stmt st = _batt_it_0->ptr[_batt_i_0];
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, own.stmts, st);
        }
    }
    self->fun.pos = pos;
    return batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
        .tag = batt_m_cir_StmtNode_tag_While,
        .data = {
            .While = (batt_m_cir_While){
                .id = id,
                .cond = batt_m_cir_named(arena, BATT_TEXT("true")),
                .body = (batt_m_cir_Block){
                    .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, own.stmts),
                },
            },
        },
    });
}

static void batt_m_codegen_Emitter_emit_range(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrRange s) {
    batt_m_util__diag_Pos pos = (&self->fun)->pos;
    int64_t seq = batt_m_codegen_Emitter_next_seq(arena, self);
    batt_m_cir_LoopId id = batt_m_codegen_Emitter_new_loop(arena, self);
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *inner = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    batt_m_codegen_EmittedExpr low = batt_m_codegen_Emitter_emit_value(arena, self, s.low);
    batt_m_codegen_Operands *ops = batt_m_codegen_fn_operands(arena, INT64_C(2), false);
    _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, batt_m_codegen_EmittedExpr_operand(arena, &low), __FILE__, __LINE__);
    batt_m_codegen_Emitter_emit_operand(arena, self, ops, (&self->body)->exprs, s.high);
    batt_m_codegen_Emitter_flush_pre(arena, self, inner);
    batt_m_cir_Expr start = _batt_call_fn_batt_m_codegen_Operands_at(arena, ops, INT64_C(0), __FILE__, __LINE__);
    if (s.is_inclusive || batt_m_cir_order_matters(arena, start.timing, _batt_call_fn_batt_m_codegen_Operands_at(arena, ops, INT64_C(1), __FILE__, __LINE__).timing)) {
        batt_m_cir_VarId v = batt_m_codegen_Emitter_new_cvar(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_s_"), batt_i64_to_text(arena, seq) }, 2), BATT_TEXT("int64_t"));
        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_decl(arena, self, v, start));
        start = batt_m_cir_fixed_var(arena, v);
    }
    batt_m_cir_VarId end_v = batt_m_codegen_Emitter_new_cvar(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_e_"), batt_i64_to_text(arena, seq) }, 2), BATT_TEXT("int64_t"));
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_decl(arena, self, end_v, _batt_call_fn_batt_m_codegen_Operands_at(arena, ops, INT64_C(1), __FILE__, __LINE__)));
    batt_m_cir_Expr end = batt_m_cir_fixed_var(arena, end_v);
    if (!s.is_inclusive) {
        batt_m_cir_VarId counter = batt_m_codegen_Emitter_new_counter(arena, self, s.local, seq);
        batt_m_cir_Expr i = batt_m_cir_mut_var(arena, counter);
        batt_m_cir_Block body = batt_m_codegen_Emitter_emit_loop_body(arena, self, id, s.body);
        self->fun.pos = pos;
        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
            .tag = batt_m_cir_StmtNode_tag_For,
            .data = {
                .For = (batt_m_cir_For){
                    .id = id,
                    .counter = counter,
                    .start = start,
                    .cond = batt_m_cir_infix(arena, BATT_TEXT("<"), i, end),
                    .steps = _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_cir_next(arena, i) }, 1)),
                    .body = body,
                },
            },
        }));
        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
            .tag = batt_m_cir_StmtNode_tag_Block,
            .data = {
                .Block = (batt_m_cir_Block){
                    .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, inner),
                },
            },
        }));
        return;
    }
    batt_m_cir_VarId go_v = batt_m_codegen_Emitter_new_cvar(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_go_"), batt_i64_to_text(arena, seq) }, 2), BATT_TEXT("bool"));
    batt_m_cir_Expr go = batt_m_cir_mut_var(arena, go_v);
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_decl(arena, self, go_v, batt_m_cir_infix(arena, BATT_TEXT("<="), start, end)));
    batt_m_cir_VarId counter = batt_m_codegen_Emitter_new_counter(arena, self, s.local, seq);
    batt_m_cir_Expr i = batt_m_cir_mut_var(arena, counter);
    batt_slice_m_cir_Expr steps = _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_cir_infix(arena, BATT_TEXT("="), go, batt_m_cir_infix(arena, BATT_TEXT("<"), i, end)), batt_m_cir_infix(arena, BATT_TEXT("="), i, batt_m_cir_choice(arena, go, batt_m_cir_infix(arena, BATT_TEXT("+"), i, batt_m_cir_named(arena, BATT_TEXT("1"))), i)) }, 2));
    batt_m_cir_Block body = batt_m_codegen_Emitter_emit_loop_body(arena, self, id, s.body);
    self->fun.pos = pos;
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
        .tag = batt_m_cir_StmtNode_tag_For,
        .data = {
            .For = (batt_m_cir_For){
                .id = id,
                .counter = counter,
                .start = start,
                .cond = go,
                .steps = steps,
                .body = body,
            },
        },
    }));
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
        .tag = batt_m_cir_StmtNode_tag_Block,
        .data = {
            .Block = (batt_m_cir_Block){
                .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, inner),
            },
        },
    }));
}

static batt_m_cir_VarId batt_m_codegen_Emitter_new_counter(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_LocalId local, int64_t seq) {
    if (batt_m_batt_lang__checker_LocalId_is_none(arena, &local)) {
        return batt_m_codegen_Emitter_new_cvar(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_i_"), batt_i64_to_text(arena, seq) }, 2), BATT_TEXT("int64_t"));
    }
    return batt_m_codegen_Emitter_new_local(arena, self, local);
}

static void batt_m_codegen_Emitter_emit_each(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrEach s) {
    batt_m_util__diag_Pos pos = (&self->fun)->pos;
    int64_t seq = batt_m_codegen_Emitter_next_seq(arena, self);
    batt_m_cir_LoopId id = batt_m_codegen_Emitter_new_loop(arena, self);
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *inner = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    batt_m_codegen_EmittedExpr x = batt_m_codegen_Emitter_emit_value(arena, self, s.x);
    batt_m_codegen_Emitter_flush_pre(arena, self, inner);
    batt_m_cir_VarId all_v = batt_m_codegen_Emitter_new_cvar(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_it_"), batt_i64_to_text(arena, seq) }, 2), batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, x.typ));
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_decl(arena, self, all_v, x.x));
    batt_m_cir_Expr all = batt_m_cir_fixed_var(arena, all_v);
    batt_m_cir_VarId counter = batt_m_codegen_Emitter_new_cvar(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_i_"), batt_i64_to_text(arena, seq) }, 2), BATT_TEXT("size_t"));
    batt_m_cir_Expr i = batt_m_cir_mut_var(arena, counter);
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *body = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    if (!batt_m_batt_lang__checker_LocalId_is_none(arena, &s.index)) {
        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, body, batt_m_codegen_Emitter_decl(arena, self, batt_m_codegen_Emitter_new_local(arena, self, s.index), batt_m_cir_prefix(arena, batt_m_cir_PrefixOp_ToI64, i)));
    }
    if (!batt_m_batt_lang__checker_LocalId_is_none(arena, &s.item)) {
        batt_m_cir_Expr item = batt_m_cir_elem(arena, batt_m_cir_member(arena, all, batt_m_batt_lang__checker_Type_is_slice(arena, &x.typ), BATT_TEXT("ptr")), i);
        if (s.by_ptr) {
            item = batt_m_cir_addr(arena, item);
        }
        batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, body, batt_m_codegen_Emitter_decl(arena, self, batt_m_codegen_Emitter_new_local(arena, self, s.item), item));
    }
    {
        batt_slice_m_cir_Stmt _batt_it_0 = batt_m_codegen_Emitter_emit_loop_body(arena, self, id, s.body).stmts;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_cir_Stmt st = _batt_it_0->ptr[_batt_i_0];
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, body, st);
        }
    }
    self->fun.pos = pos;
    batt_m_cir_Expr cond = batt_m_cir_infix(arena, BATT_TEXT("<"), i, batt_m_cir_member(arena, all, batt_m_batt_lang__checker_Type_is_slice(arena, &x.typ), BATT_TEXT("len")));
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
        .tag = batt_m_cir_StmtNode_tag_For,
        .data = {
            .For = (batt_m_cir_For){
                .id = id,
                .counter = counter,
                .start = batt_m_cir_named(arena, BATT_TEXT("0")),
                .cond = cond,
                .steps = _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_cir_next(arena, i) }, 1)),
                .body = (batt_m_cir_Block){ .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, body) },
            },
        },
    }));
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
        .tag = batt_m_cir_StmtNode_tag_Block,
        .data = {
            .Block = (batt_m_cir_Block){
                .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, inner),
            },
        },
    }));
}

static void batt_m_codegen_Emitter_emit_assert(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_IrAssert s) {
    batt_m_util__diag_Pos pos = (&self->fun)->pos;
    batt_m_cir_Expr cond = batt_m_codegen_Emitter_emit_value(arena, self, s.cond).x;
    batt_m_codegen_Emitter_flush_pre(arena, self, out);
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *inner = _batt_new_m_util__chunk_chain__T_cir_Stmt_ChunkChain(arena, batt_m_util__chunk_chain__T_cir_Stmt_make(arena));
    batt_m_cir_Expr msg = batt_m_cir_named(arena, BATT_TEXT("\"\""));
    batt_m_cir_Expr msg_len = batt_m_cir_named(arena, BATT_TEXT("0"));
    {
        batt_m_batt_lang__checker_IrBound _batt_m_0 = s.message;
        if (_batt_m_0.tag == batt_m_batt_lang__checker_IrBound_tag_At) {
            batt_m_batt_lang__checker_ExprId m = _batt_m_0.data.At;
            batt_m_cir_Expr x = batt_m_codegen_Emitter_emit_value(arena, self, m).x;
            batt_m_codegen_Emitter_flush_pre(arena, self, inner);
            batt_m_cir_VarId v = batt_m_codegen_Emitter_new_cvar(arena, self, BATT_TEXT("_batt_amsg"), BATT_TEXT("batt_text"));
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_decl(arena, self, v, x));
            msg = batt_m_cir_prefix(arena, batt_m_cir_PrefixOp_ToChars, batt_m_cir_member(arena, batt_m_cir_fixed_var(arena, v), false, BATT_TEXT("ptr")));
            msg_len = batt_m_cir_member(arena, batt_m_cir_fixed_var(arena, v), false, BATT_TEXT("len"));
        }
    }
    batt_slice_m_cir_Expr args = _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){
        (batt_m_cir_Expr){
            .node = (batt_m_cir_Node){ .tag = batt_m_cir_Node_tag_Chars, .data = { .Chars = pos.file } },
            .timing = batt_m_cir_Timing_Fixed,
        },
        batt_m_cir_named(arena, batt_i64_to_text(arena, pos.line)),
        msg,
        msg_len,
    }, 4));
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, inner, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Run, .data = { .Run = batt_m_cir_call(arena, BATT_TEXT("batt_assert_fail"), args) } }));
    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_if_stmt(arena, self, batt_m_cir_prefix(arena, batt_m_cir_PrefixOp_Not, batt_m_cir_paren(arena, cond)), (batt_m_cir_Block){
        .stmts = batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_to_slice(arena, inner),
    }));
}

static void batt_m_codegen_Emitter_emit_stmt(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain *out, batt_m_batt_lang__checker_StmtId id) {
    batt_m_batt_lang__checker_IrStmtNode node = _batt_call_fn_batt_m_batt_lang__checker_IrBody_stmt(arena, &self->body, id, __FILE__, __LINE__)->node;
    self->fun.pos = _batt_call_fn_batt_m_batt_lang__checker_IrBody_stmt(arena, &self->body, id, __FILE__, __LINE__)->pos;
    {
        batt_m_batt_lang__checker_IrStmtNode _batt_m_0 = node;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_IrStmtNode_tag_Let: {
            batt_m_batt_lang__checker_IrLet s = _batt_m_0.data.Let;
            batt_m_codegen_Emitter_emit_let(arena, self, out, s);
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Assign: {
            batt_m_batt_lang__checker_IrAssign s = _batt_m_0.data.Assign;
            batt_m_codegen_Emitter_emit_assign(arena, self, out, s);
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_LetElse: {
            batt_m_batt_lang__checker_IrLetElse s = _batt_m_0.data.LetElse;
            {
                batt_m_batt_lang__checker_IrPattern _batt_m_1 = s.pattern;
                switch (_batt_m_1.tag) {
                case batt_m_batt_lang__checker_IrPattern_tag_Some: {
                    batt_m_batt_lang__checker_IrSome some = _batt_m_1.data.Some;
                    batt_m_codegen_Emitter_emit_opt_let_else(arena, self, out, s, some);
                    break;
                }
                case batt_m_batt_lang__checker_IrPattern_tag_Item: {
                    batt_m_batt_lang__checker_IrItem it = _batt_m_1.data.Item;
                    batt_m_codegen_Emitter_emit_let_else(arena, self, out, s, it);
                    break;
                }
                }
            }
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_If:
        case batt_m_batt_lang__checker_IrStmtNode_tag_IfLet: {
            batt_m_codegen_Emitter_emit_ifs(arena, self, out, id);
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_While: {
            batt_m_batt_lang__checker_IrWhile s = _batt_m_0.data.While;
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_emit_while(arena, self, s));
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Range: {
            batt_m_batt_lang__checker_IrRange s = _batt_m_0.data.Range;
            batt_m_codegen_Emitter_emit_range(arena, self, out, s);
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Each: {
            batt_m_batt_lang__checker_IrEach s = _batt_m_0.data.Each;
            batt_m_codegen_Emitter_emit_each(arena, self, out, s);
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Break: {
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Break, .data = { .Break = (&self->fun)->loop } }));
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Continue: {
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Continue, .data = { .Continue = (&self->fun)->loop } }));
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Match: {
            batt_m_batt_lang__checker_IrMatch s = _batt_m_0.data.Match;
            batt_m_codegen_Emitter_emit_match(arena, self, out, s);
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Call: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.Call;
            batt_m_cir_Expr r = batt_m_codegen_Emitter_emit_value(arena, self, x).x;
            batt_m_codegen_Emitter_flush_pre(arena, self, out);
            batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Run, .data = { .Run = r } }));
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Assert: {
            batt_m_batt_lang__checker_IrAssert s = _batt_m_0.data.Assert;
            batt_m_codegen_Emitter_emit_assert(arena, self, out, s);
            break;
        }
        case batt_m_batt_lang__checker_IrStmtNode_tag_Return: {
            batt_m_batt_lang__checker_IrReturn r = _batt_m_0.data.Return;
            {
                batt_m_batt_lang__checker_IrReturn _batt_m_2 = r;
                switch (_batt_m_2.tag) {
                case batt_m_batt_lang__checker_IrReturn_tag_Nothing: {
                    batt_m_codegen_Emitter_emit_steps(arena, self, out, (&self->frame)->paths->end, false);
                    batt_m_util__chunk_chain__T_cir_Stmt_ChunkChain_push(arena, out, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){ .tag = batt_m_cir_StmtNode_tag_Return, .data = { .Return = ((batt_m_cir_Return){ .tag = batt_m_cir_Return_tag_Nothing }) } }));
                    break;
                }
                case batt_m_batt_lang__checker_IrReturn_tag_None: {
                    batt_m_codegen_Emitter_emit_return_none(arena, self, out);
                    break;
                }
                case batt_m_batt_lang__checker_IrReturn_tag_Value: {
                    batt_m_batt_lang__checker_ExprId v = _batt_m_2.data.Value;
                    batt_m_codegen_EmittedExpr x = batt_m_codegen_Emitter_emit_value(arena, self, v);
                    batt_m_codegen_Emitter_flush_pre(arena, self, out);
                    if (x.is_opt) {
                        batt_m_codegen_Emitter_emit_return_opt(arena, self, out, x);
                    } else {
                        batt_m_codegen_Emitter_emit_return_val(arena, self, out, batt_m_codegen_Emitter_adapt_slice_ro(arena, self, x.x, x.typ, (&(&self->frame)->sig)->return_type));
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
                .ptr = p.x,
                .typ = e.typ,
                .is_mut = batt_m_batt_lang__checker_Type_is_mut(arena, &p.typ),
            };
        }
        case batt_m_batt_lang__checker_IrNode_tag_Index: {
            batt_m_batt_lang__checker_IrIndex i = _batt_m_0.data.Index;
            batt_m_codegen_EmittedExpr x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, i.x, __FILE__, __LINE__);
            batt_m_codegen_Operands *ops = batt_m_codegen_fn_operands(arena, INT64_C(2), true);
            _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, batt_m_codegen_EmittedExpr_operand(arena, &x), __FILE__, __LINE__);
            batt_m_codegen_Emitter_emit_operand(arena, self, ops, exprs, i.index);
            batt_m_cir_Expr ptr = batt_m_cir_checked_call(arena, batt_m_codegen_Emitter_slice_helper(arena, self, BATT_TEXT("ptr"), BATT_TEXT("PTR"), x.typ), batt_m_codegen_Operands_exprs(arena, ops));
            return (batt_m_codegen_EmittedPlace){
                .ptr = ptr,
                .typ = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &x.typ), __FILE__, __LINE__),
                .is_mut = batt_m_batt_lang__checker_Type_is_mut(arena, &x.typ),
            };
        }
        case batt_m_batt_lang__checker_IrNode_tag_Field: {
            batt_m_batt_lang__checker_IrField f = _batt_m_0.data.Field;
            batt_text name = batt_m_codegen_fn_c_name(arena, _batt_slice_ptr_m_batt_lang__checker_FieldInfo(batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, f.x, __FILE__, __LINE__)).fields, f.field, __FILE__, __LINE__)->name);
            if (f.arrow) {
                batt_m_codegen_EmittedExpr x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, f.x, __FILE__, __LINE__);
                return (batt_m_codegen_EmittedPlace){
                    .ptr = batt_m_cir_addr(arena, batt_m_cir_member(arena, x.x, true, name)),
                    .typ = e.typ,
                    .is_mut = batt_m_batt_lang__checker_Type_is_mut(arena, &x.typ),
                };
            }
            batt_m_codegen_EmittedPlace x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir_place(arena, self, exprs, f.x, __FILE__, __LINE__);
            return (batt_m_codegen_EmittedPlace){
                .ptr = batt_m_cir_addr(arena, batt_m_cir_member(arena, x.ptr, true, name)),
                .typ = e.typ,
                .is_mut = x.is_mut,
            };
        }
        default: {
            return (batt_m_codegen_EmittedPlace){
                .ptr = batt_m_cir_addr(arena, _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, id, __FILE__, __LINE__).x),
                .typ = e.typ,
                .is_mut = false,
            };
        }
        }
    }
}

static void batt_m_codegen_Emitter_emit_operand(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_Operands *ops, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id) {
    batt_m_codegen_Emitter_emit_operand_as(arena, self, ops, exprs, id, _batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, id, __FILE__, __LINE__)->typ, ((batt_m_batt_lang__checker_IrCheck){ .tag = batt_m_batt_lang__checker_IrCheck_tag_None }));
}

static void batt_m_codegen_Emitter_emit_operand_as(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_Operands *ops, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_Type t, batt_m_batt_lang__checker_IrCheck check) {
    batt_m_codegen_CPre outer = batt_m_codegen_Emitter_open_pre(arena, self);
    batt_m_cir_Expr x = batt_m_codegen_Emitter_checked(arena, self, _batt_call_fn_batt_m_codegen_Emitter_emit_ir_as(arena, self, exprs, id, t, __FILE__, __LINE__), check);
    batt_m_codegen_CPre own = batt_m_codegen_Emitter_close_pre(arena, self, outer);
    batt_m_codegen_Emitter_add_operand(arena, self, ops, (batt_m_codegen_Operand){ .x = x, .typ = t }, own);
}

static batt_m_cir_Expr batt_m_codegen_Emitter_emit_ir_as(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, batt_m_batt_lang__checker_Type t) {
    batt_m_codegen_EmittedExpr x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, id, __FILE__, __LINE__);
    return batt_m_codegen_Emitter_adapt_slice_ro(arena, self, x.x, x.typ, t);
}

static void batt_m_codegen_Emitter_emit_ir_args(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_codegen_Operands *ops, batt_m_batt_lang__checker_IrExprs exprs, batt_slice_m_batt_lang__checker_ExprId args, batt_m_batt_lang__checker_ResolvedSig sig) {
    int64_t n = (int64_t)sig.effect_params->len;
    {
        batt_slice_m_batt_lang__checker_Type _batt_it_0 = sig.effect_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_Type t = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Emitter_emit_operand_as(arena, self, ops, exprs, _batt_slice_get_m_batt_lang__checker_ExprId(args, i, __FILE__, __LINE__), t, ((batt_m_batt_lang__checker_IrCheck){ .tag = batt_m_batt_lang__checker_IrCheck_tag_None }));
        }
    }
    {
        batt_slice_m_batt_lang__checker_Type _batt_it_1 = sig.pure_params;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t i = (int64_t)_batt_i_1;
            batt_m_batt_lang__checker_Type t = _batt_it_1->ptr[_batt_i_1];
            batt_m_codegen_Emitter_emit_operand_as(arena, self, ops, exprs, _batt_slice_get_m_batt_lang__checker_ExprId(args, batt_add_i64(n, i), __FILE__, __LINE__), t, ((batt_m_batt_lang__checker_IrCheck){ .tag = batt_m_batt_lang__checker_IrCheck_tag_None }));
        }
    }
}

static batt_slice_m_cir_Expr batt_m_codegen_Emitter_with_arena(batt_arena *arena, const batt_m_codegen_Emitter *self, const batt_m_codegen_Operands *ops) {
    batt_mut_slice_m_cir_Expr xs = _batt_new_slice_cap_m_cir_Expr(arena, batt_add_i64(ops->len, INT64_C(1)), __FILE__, __LINE__);
    _batt_mut_slice_push_m_cir_Expr(xs, batt_m_codegen_Emitter_arena_x(arena, self), __FILE__, __LINE__);
    {
        batt_slice_m_cir_Expr _batt_it_0 = batt_m_codegen_Operands_exprs(arena, ops);
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_cir_Expr x = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_m_cir_Expr(xs, x, __FILE__, __LINE__);
        }
    }
    return _batt_as_ro_slice_m_cir_Expr(xs);
}

static batt_m_cir_Expr batt_m_codegen_Emitter_emit_ir_recv(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, bool arrow) {
    if (arrow) {
        batt_m_cir_Expr x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, id, __FILE__, __LINE__).x;
        {
            batt_m_cir_Node _batt_m_0 = x.node;
            if (_batt_m_0.tag == batt_m_cir_Node_tag_Call) {
                return batt_m_cir_prefix(arena, batt_m_cir_PrefixOp_Deref, batt_m_cir_paren(arena, x));
            }
        }
        return batt_m_cir_prefix(arena, batt_m_cir_PrefixOp_Deref, x);
    }
    if (_batt_call_fn_batt_m_codegen_fn_is_ir_place(arena, exprs, id, __FILE__, __LINE__)) {
        return batt_m_cir_prefix(arena, batt_m_cir_PrefixOp_Deref, _batt_call_fn_batt_m_codegen_Emitter_emit_ir_place(arena, self, exprs, id, __FILE__, __LINE__).ptr);
    }
    return _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, id, __FILE__, __LINE__).x;
}

static batt_m_codegen_Operand batt_m_codegen_Emitter_emit_recv_ptr(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id, bool arrow, bool mutates) {
    batt_m_batt_lang__checker_Type t = _batt_call_fn_batt_m_batt_lang__checker_ptr_type(arena, batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, id, __FILE__, __LINE__)).id, mutates, __FILE__, __LINE__);
    if (arrow) {
        return (batt_m_codegen_Operand){
            .x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, id, __FILE__, __LINE__).x,
            .typ = t,
        };
    }
    if (_batt_call_fn_batt_m_codegen_fn_is_ir_place(arena, exprs, id, __FILE__, __LINE__)) {
        return (batt_m_codegen_Operand){
            .x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir_place(arena, self, exprs, id, __FILE__, __LINE__).ptr,
            .typ = t,
        };
    }
    batt_m_cir_Expr x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, id, __FILE__, __LINE__).x;
    if (_batt_call_fn_batt_m_codegen_fn_is_ir_lvalue(arena, exprs, id, __FILE__, __LINE__)) {
        return (batt_m_codegen_Operand){ .x = batt_m_cir_addr(arena, x), .typ = t };
    }
    return (batt_m_codegen_Operand){
        .x = batt_m_codegen_Emitter_boxed(arena, self, x, batt_m_batt_lang__checker_Type_id(arena, &t)),
        .typ = t,
    };
}

static batt_m_cir_Expr batt_m_codegen_Emitter_boxed(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_cir_Expr x, batt_m_batt_lang__checker_TypeId tid) {
    return batt_m_cir_array_lit(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("const "), batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, tid, __FILE__, __LINE__)), BATT_TEXT("[1]") }, 3), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ x }, 1)));
}

static batt_m_cir_Expr batt_m_codegen_Emitter_call_func(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_FuncId fid, const batt_m_codegen_Operands *ops) {
    const batt_m_batt_lang__checker_FuncInfo *fi = _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, fid, __FILE__, __LINE__);
    bool changes = (batt_m_codegen_fn_sig_changes(arena, fi->sig) || (!batt_m_batt_lang__checker_TypeId_is_none(arena, &fi->recv_type_id) && fi->recv_mutate));
    return batt_m_cir_program_call(arena, batt_m_cir_named(arena, _batt_call_fn_batt_m_codegen_Emitter_callee_name(arena, self, fid, __FILE__, __LINE__)), batt_m_codegen_Emitter_with_arena(arena, self, ops), batt_m_codegen_fn_func_needs_wrapper(arena, *fi), changes);
}

static batt_m_cir_Expr batt_m_codegen_Emitter_builtin(batt_arena *arena, const batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_NamedType nt, batt_m_batt_lang__checker_OpInfo op, const batt_m_codegen_Operands *ops) {
    batt_text name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("batt_"), nt.name, BATT_TEXT("_"), op.name }, 4);
    if (op.needs_arena) {
        return batt_m_cir_call(arena, name, batt_m_codegen_Emitter_with_arena(arena, self, ops));
    }
    return batt_m_cir_call(arena, name, batt_m_codegen_Operands_exprs(arena, ops));
}

static batt_m_codegen_EmittedExpr batt_m_codegen_Emitter_emit_ir_node(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_ExprId id) {
    batt_m_batt_lang__checker_IrExpr e = *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, id, __FILE__, __LINE__);
    return (batt_m_codegen_EmittedExpr){
        .x = batt_m_codegen_Emitter_emit_node(arena, self, exprs, e),
        .typ = e.typ,
        .is_opt = e.is_opt,
    };
}

static batt_m_cir_Expr batt_m_codegen_Emitter_emit_push(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrPush p) {
    batt_m_batt_lang__checker_Type t = _batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, p.x, __FILE__, __LINE__)->typ;
    batt_m_batt_lang__checker_Type elem_t = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__);
    batt_m_codegen_Operands *ops = batt_m_codegen_fn_operands(arena, INT64_C(2), true);
    _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, (batt_m_codegen_Operand){
        .x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir_recv(arena, self, exprs, p.x, false, __FILE__, __LINE__),
        .typ = t,
    }, __FILE__, __LINE__);
    {
        batt_m_batt_lang__checker_IrCheck _batt_m_0 = p.check;
        if (_batt_m_0.tag == batt_m_batt_lang__checker_IrCheck_tag_Refined) {
            batt_m_batt_lang__checker_TypeId tid = _batt_m_0.data.Refined;
            batt_m_codegen_CPre outer = batt_m_codegen_Emitter_open_pre(arena, self);
            batt_m_cir_Expr val = _batt_call_fn_batt_m_codegen_Emitter_emit_ir_as(arena, self, exprs, p.value, elem_t, __FILE__, __LINE__);
            batt_m_cir_Expr kept = batt_m_codegen_Emitter_hoist_value(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_pv_"), batt_i64_to_text(arena, batt_m_codegen_Emitter_next_seq(arena, self)) }, 2), batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, elem_t), val);
            const batt_m_batt_lang__checker_NamedType *nt = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, tid, __FILE__, __LINE__);
            batt_m_cir_Expr pred = batt_m_cir_call(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_pred_"), nt->slice_key }, 2), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_codegen_Emitter_arena_x(arena, self), kept }, 2)));
            batt_m_cir_Stmt check = batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
                .tag = batt_m_cir_StmtNode_tag_Contract,
                .data = {
                    .Contract = (batt_m_cir_Contract){
                        .cond = pred,
                        .message = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("refinement check failed for "), nt->name }, 2),
                        .is_caller = false,
                    },
                },
            });
            batt_m_codegen_Emitter_hoist(arena, self, batt_m_codegen_Emitter_stmt(arena, self, (batt_m_cir_StmtNode){
                .tag = batt_m_cir_StmtNode_tag_Guarded,
                .data = {
                    .Guarded = (batt_m_cir_Block){
                        .stmts = _batt_as_ro_slice_m_cir_Stmt(_batt_new_slice_copy_m_cir_Stmt(arena, (const batt_m_cir_Stmt[]){ check }, 1)),
                    },
                },
            }), batt_m_cir_Timing_Runs);
            batt_m_codegen_CPre own = batt_m_codegen_Emitter_close_pre(arena, self, outer);
            batt_m_codegen_Emitter_add_operand(arena, self, ops, (batt_m_codegen_Operand){ .x = kept, .typ = elem_t }, own);
        } else {
            batt_m_codegen_Emitter_emit_operand_as(arena, self, ops, exprs, p.value, elem_t, ((batt_m_batt_lang__checker_IrCheck){ .tag = batt_m_batt_lang__checker_IrCheck_tag_None }));
        }
    }
    batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_MUT_SLICE_PUSH"), batt_m_batt_lang__checker_Type_id(arena, &t));
    return batt_m_cir_program_call(arena, batt_m_cir_named(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_mut_slice_push_"), batt_m_codegen_Emitter_slice_key(arena, self, t) }, 2)), batt_m_codegen_Operands_exprs(arena, ops), true, true);
}

static batt_m_cir_Expr batt_m_codegen_Emitter_emit_node(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrExpr e) {
    {
        batt_m_batt_lang__checker_IrNode _batt_m_0 = e.node;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__checker_IrNode_tag_SelfValue:
        case batt_m_batt_lang__checker_IrNode_tag_Receiver: {
            return batt_m_cir_fixed_var(arena, (&self->fun)->receiver);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Result: {
            return batt_m_cir_fixed_var(arena, (&self->fun)->returned);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Param: {
            batt_m_batt_lang__checker_ParamId i = _batt_m_0.data.Param;
            return batt_m_cir_fixed_var(arena, _batt_slice_get_m_cir_VarId((&self->fun)->params, i.index, __FILE__, __LINE__));
        }
        case batt_m_batt_lang__checker_IrNode_tag_Local: {
            batt_m_batt_lang__checker_LocalId i = _batt_m_0.data.Local;
            if (_batt_mut_slice_get_bool((&self->fun)->is_lent, i.index, __FILE__, __LINE__)) {
                return batt_m_cir_mut_var(arena, _batt_mut_slice_get_m_cir_VarId((&self->fun)->locals, i.index, __FILE__, __LINE__));
            }
            return batt_m_cir_fixed_var(arena, _batt_mut_slice_get_m_cir_VarId((&self->fun)->locals, i.index, __FILE__, __LINE__));
        }
        case batt_m_batt_lang__checker_IrNode_tag_FuncValue: {
            batt_m_batt_lang__checker_FuncId fid = _batt_m_0.data.FuncValue;
            return batt_m_cir_named(arena, _batt_call_fn_batt_m_codegen_Emitter_emit_fnval_ref(arena, self, fid, __FILE__, __LINE__));
        }
        case batt_m_batt_lang__checker_IrNode_tag_Int: {
            batt_text v = _batt_m_0.data.Int;
            if (batt_m_codegen_Emitter_base_type(arena, self, e).kind == batt_m_batt_lang__checker_TypeKind_U8) {
                return batt_m_cir_named(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("(uint8_t)"), v }, 2));
            }
            return batt_m_cir_named(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("INT64_C("), v, BATT_TEXT(")") }, 3));
        }
        case batt_m_batt_lang__checker_IrNode_tag_Bool: {
            bool v = _batt_m_0.data.Bool;
            if (v) {
                return batt_m_cir_named(arena, BATT_TEXT("true"));
            }
            return batt_m_cir_named(arena, BATT_TEXT("false"));
        }
        case batt_m_batt_lang__checker_IrNode_tag_Text: {
            batt_text v = _batt_m_0.data.Text;
            return batt_m_cir_text_of(arena, v);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Embed: {
            int64_t i = _batt_m_0.data.Embed;
            return batt_m_codegen_Emitter_embedded(arena, self, i, batt_m_batt_lang__checker_Type_is_slice(arena, &e.typ));
        }
        case batt_m_batt_lang__checker_IrNode_tag_EnumValue: {
            int64_t i = _batt_m_0.data.EnumValue;
            batt_m_batt_lang__checker_NamedType nt = *_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &e.typ), __FILE__, __LINE__);
            if (nt.kind == batt_m_batt_lang__checker_TypeKind_IntEnum) {
                return batt_m_codegen_fn_c_enum_value(arena, nt, i);
            }
            return batt_m_cir_paren(arena, batt_m_codegen_fn_c_enum_value(arena, nt, i));
        }
        case batt_m_batt_lang__checker_IrNode_tag_Variant: {
            batt_m_batt_lang__checker_IrVariant v = _batt_m_0.data.Variant;
            const batt_m_batt_lang__checker_NamedType *nt = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, batt_m_batt_lang__checker_Type_id(arena, &e.typ), __FILE__, __LINE__);
            batt_m_batt_lang__checker_VariantInfo info = _batt_slice_get_m_batt_lang__checker_VariantInfo(nt->variants, v.variant, __FILE__, __LINE__);
            batt_text _batt_a_1 = nt->cname;
            return batt_m_codegen_fn_c_variant(arena, _batt_a_1, info.name, batt_m_codegen_Emitter_checked(arena, self, _batt_call_fn_batt_m_codegen_Emitter_emit_ir_as(arena, self, exprs, v.payload, info.payload, __FILE__, __LINE__), info.check));
        }
        case batt_m_batt_lang__checker_IrNode_tag_Struct: {
            batt_slice_m_batt_lang__checker_IrFieldInit inits = _batt_m_0.data.Struct;
            return batt_m_codegen_Emitter_emit_struct(arena, self, exprs, batt_m_codegen_Emitter_base_type(arena, self, e), inits);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Interp: {
            batt_m_batt_lang__checker_IrInterp p = _batt_m_0.data.Interp;
            return batt_m_codegen_Emitter_emit_interp(arena, self, exprs, p);
        }
        case batt_m_batt_lang__checker_IrNode_tag_AnonFn: {
            int64_t i = _batt_m_0.data.AnonFn;
            return batt_m_cir_named(arena, batt_m_codegen_Emitter_emit_anon_fn(arena, self, _batt_slice_get_m_batt_lang__checker_IrAnonFn((&self->body)->anon_fns, i, __FILE__, __LINE__)));
        }
        case batt_m_batt_lang__checker_IrNode_tag_New: {
            batt_m_batt_lang__checker_IrNew n = _batt_m_0.data.New;
            batt_m_batt_lang__checker_Type t = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &e.typ), __FILE__, __LINE__);
            batt_m_cir_Expr val = batt_m_codegen_Emitter_checked(arena, self, _batt_call_fn_batt_m_codegen_Emitter_emit_ir_as(arena, self, exprs, n.value, t, __FILE__, __LINE__), n.check);
            return batt_m_cir_call(arena, batt_m_codegen_Emitter_register_new_helper(arena, self, t), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_codegen_Emitter_arena_x(arena, self), val }, 2)));
        }
        case batt_m_batt_lang__checker_IrNode_tag_SliceOf: {
            batt_m_batt_lang__checker_IrSliceOf l = _batt_m_0.data.SliceOf;
            return batt_m_codegen_Emitter_emit_slice_of(arena, self, exprs, l, e.typ);
        }
        case batt_m_batt_lang__checker_IrNode_tag_SliceFill: {
            batt_m_batt_lang__checker_IrSliceFill f = _batt_m_0.data.SliceFill;
            batt_m_batt_lang__checker_Type t = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &e.typ), __FILE__, __LINE__);
            batt_m_codegen_Operands *ops = batt_m_codegen_fn_operands(arena, INT64_C(2), true);
            batt_m_codegen_Emitter_emit_operand_as(arena, self, ops, exprs, f.value, t, f.check);
            batt_m_codegen_Emitter_emit_operand(arena, self, ops, exprs, f.len);
            batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_NEW_SLICE_FILL"), batt_m_batt_lang__checker_Type_id(arena, &t));
            return batt_m_codegen_Emitter_built_slice(arena, self, batt_m_cir_checked_call(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_slice_fill_"), batt_m_codegen_Emitter_slice_key(arena, self, t) }, 2), batt_m_codegen_Emitter_with_arena(arena, self, ops)), e.typ);
        }
        case batt_m_batt_lang__checker_IrNode_tag_SliceCap: {
            batt_m_batt_lang__checker_ExprId n = _batt_m_0.data.SliceCap;
            batt_m_cir_Expr cap = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, n, __FILE__, __LINE__).x;
            batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_NEW_SLICE_CAP"), batt_m_batt_lang__checker_Type_id(arena, &e.typ));
            return batt_m_codegen_Emitter_built_slice(arena, self, batt_m_cir_checked_call(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_slice_cap_"), batt_m_codegen_Emitter_slice_key(arena, self, e.typ) }, 2), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_codegen_Emitter_arena_x(arena, self), cap }, 2))), e.typ);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Paren: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.Paren;
            return batt_m_cir_paren(arena, _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, x, __FILE__, __LINE__).x);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Not: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.Not;
            return batt_m_cir_prefix(arena, batt_m_cir_PrefixOp_Not, _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, x, __FILE__, __LINE__).x);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Neg: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.Neg;
            return batt_m_cir_call(arena, BATT_TEXT("batt_neg_i64"), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, x, __FILE__, __LINE__).x }, 1)));
        }
        case batt_m_batt_lang__checker_IrNode_tag_Deref: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.Deref;
            return batt_m_cir_prefix(arena, batt_m_cir_PrefixOp_Deref, _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, x, __FILE__, __LINE__).x);
        }
        case batt_m_batt_lang__checker_IrNode_tag_AddrOf: {
            batt_m_batt_lang__checker_ExprId x = _batt_m_0.data.AddrOf;
            return _batt_call_fn_batt_m_codegen_Emitter_emit_ir_place(arena, self, exprs, x, __FILE__, __LINE__).ptr;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Binary: {
            batt_m_batt_lang__checker_IrBinary b = _batt_m_0.data.Binary;
            if ((b.op == batt_m_batt_lang__token_Kind_And) || (b.op == batt_m_batt_lang__token_Kind_Or)) {
                return batt_m_codegen_Emitter_emit_short_circuit(arena, self, exprs, b);
            }
            batt_m_codegen_EmittedExpr left = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, b.left, __FILE__, __LINE__);
            batt_m_codegen_Operands *ops = batt_m_codegen_fn_operands(arena, INT64_C(2), true);
            _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, batt_m_codegen_EmittedExpr_operand(arena, &left), __FILE__, __LINE__);
            batt_m_codegen_Emitter_emit_operand(arena, self, ops, exprs, b.right);
            return batt_m_codegen_Emitter_binary(arena, self, b.op, left.typ, _batt_call_fn_batt_m_codegen_Operands_at(arena, ops, INT64_C(0), __FILE__, __LINE__), _batt_call_fn_batt_m_codegen_Operands_at(arena, ops, INT64_C(1), __FILE__, __LINE__));
        }
        case batt_m_batt_lang__checker_IrNode_tag_OrElse: {
            batt_m_batt_lang__checker_IrOrElse o = _batt_m_0.data.OrElse;
            return batt_m_codegen_Emitter_emit_or_else(arena, self, exprs, o).x;
        }
        case batt_m_batt_lang__checker_IrNode_tag_Index: {
            batt_m_batt_lang__checker_IrIndex i = _batt_m_0.data.Index;
            batt_m_codegen_EmittedExpr x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, i.x, __FILE__, __LINE__);
            batt_m_codegen_Operands *ops = batt_m_codegen_fn_operands(arena, INT64_C(2), true);
            _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, batt_m_codegen_EmittedExpr_operand(arena, &x), __FILE__, __LINE__);
            batt_m_codegen_Emitter_emit_operand(arena, self, ops, exprs, i.index);
            return batt_m_cir_checked_call(arena, batt_m_codegen_Emitter_slice_helper(arena, self, BATT_TEXT("get"), BATT_TEXT("GET"), x.typ), batt_m_codegen_Operands_exprs(arena, ops));
        }
        case batt_m_batt_lang__checker_IrNode_tag_TextSub: {
            batt_m_batt_lang__checker_IrSub t = _batt_m_0.data.TextSub;
            return batt_m_cir_call(arena, BATT_TEXT("batt_text_sub"), batt_m_codegen_Operands_exprs(arena, batt_m_codegen_Emitter_emit_sub(arena, self, exprs, t)));
        }
        case batt_m_batt_lang__checker_IrNode_tag_SliceSub: {
            batt_m_batt_lang__checker_IrSub s = _batt_m_0.data.SliceSub;
            batt_m_codegen_Operands *ops = batt_m_codegen_Emitter_emit_sub(arena, self, exprs, s);
            return batt_m_cir_checked_call(arena, batt_m_codegen_Emitter_slice_helper(arena, self, BATT_TEXT("sub"), BATT_TEXT("SUB"), _batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, s.x, __FILE__, __LINE__)->typ), batt_m_codegen_Emitter_with_arena(arena, self, ops));
        }
        case batt_m_batt_lang__checker_IrNode_tag_Field: {
            batt_m_batt_lang__checker_IrField f = _batt_m_0.data.Field;
            batt_text name = batt_m_codegen_fn_c_name(arena, _batt_slice_ptr_m_batt_lang__checker_FieldInfo(batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, f.x, __FILE__, __LINE__)).fields, f.field, __FILE__, __LINE__)->name);
            if (!f.arrow && _batt_call_fn_batt_m_codegen_fn_is_ir_place(arena, exprs, f.x, __FILE__, __LINE__)) {
                return batt_m_cir_member(arena, _batt_call_fn_batt_m_codegen_Emitter_emit_ir_place(arena, self, exprs, f.x, __FILE__, __LINE__).ptr, true, name);
            }
            return batt_m_cir_member(arena, _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, f.x, __FILE__, __LINE__).x, f.arrow, name);
        }
        case batt_m_batt_lang__checker_IrNode_tag_DirectCall: {
            batt_m_batt_lang__checker_IrCall c = _batt_m_0.data.DirectCall;
            batt_m_codegen_Operands *ops = batt_m_codegen_fn_operands(arena, (int64_t)c.args->len, true);
            _batt_call_fn_batt_m_codegen_Emitter_emit_ir_args(arena, self, ops, exprs, c.args, _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, c.func_id, __FILE__, __LINE__)->sig, __FILE__, __LINE__);
            return _batt_call_fn_batt_m_codegen_Emitter_call_func(arena, self, c.func_id, ops, __FILE__, __LINE__);
        }
        case batt_m_batt_lang__checker_IrNode_tag_ValueCall: {
            batt_m_batt_lang__checker_IrValueCall c = _batt_m_0.data.ValueCall;
            batt_m_codegen_EmittedExpr callee = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, c.callee, __FILE__, __LINE__);
            batt_m_batt_lang__checker_ResolvedSig sig = batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, c.callee, __FILE__, __LINE__)).fn_sig;
            batt_m_codegen_Operands *ops = batt_m_codegen_fn_operands(arena, batt_add_i64((int64_t)c.args->len, INT64_C(1)), true);
            _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, batt_m_codegen_EmittedExpr_operand(arena, &callee), __FILE__, __LINE__);
            _batt_call_fn_batt_m_codegen_Emitter_emit_ir_args(arena, self, ops, exprs, c.args, sig, __FILE__, __LINE__);
            batt_mut_slice_m_cir_Expr args = _batt_new_slice_cap_m_cir_Expr(arena, ops->len, __FILE__, __LINE__);
            _batt_mut_slice_push_m_cir_Expr(args, batt_m_codegen_Emitter_arena_x(arena, self), __FILE__, __LINE__);
            {
                int64_t _batt_e_2 = ops->len;
                for (int64_t i = INT64_C(1); i < _batt_e_2; i++) {
                    _batt_mut_slice_push_m_cir_Expr(args, _batt_call_fn_batt_m_codegen_Operands_at(arena, ops, i, __FILE__, __LINE__), __FILE__, __LINE__);
                }
            }
            return batt_m_cir_program_call(arena, _batt_call_fn_batt_m_codegen_Operands_at(arena, ops, INT64_C(0), __FILE__, __LINE__), _batt_as_ro_slice_m_cir_Expr(args), false, batt_m_codegen_fn_sig_changes(arena, sig));
        }
        case batt_m_batt_lang__checker_IrNode_tag_Method: {
            batt_m_batt_lang__checker_IrMethod m = _batt_m_0.data.Method;
            const batt_m_batt_lang__checker_FuncInfo *fi = _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, m.func_id, __FILE__, __LINE__);
            batt_m_codegen_Operands *ops = batt_m_codegen_fn_operands(arena, batt_add_i64((int64_t)m.args->len, INT64_C(1)), true);
            _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, _batt_call_fn_batt_m_codegen_Emitter_emit_recv_ptr(arena, self, exprs, m.recv, m.arrow, fi->recv_mutate, __FILE__, __LINE__), __FILE__, __LINE__);
            _batt_call_fn_batt_m_codegen_Emitter_emit_ir_args(arena, self, ops, exprs, m.args, fi->sig, __FILE__, __LINE__);
            return _batt_call_fn_batt_m_codegen_Emitter_call_func(arena, self, m.func_id, ops, __FILE__, __LINE__);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Builtin: {
            batt_m_batt_lang__checker_IrOpCall c = _batt_m_0.data.Builtin;
            batt_m_batt_lang__checker_NamedType nt = batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, c.recv, __FILE__, __LINE__));
            batt_m_batt_lang__checker_OpInfo op = _batt_slice_get_m_batt_lang__checker_OpInfo(nt.ops, c.op, __FILE__, __LINE__);
            batt_m_codegen_Operands *ops = batt_m_codegen_fn_operands(arena, batt_add_i64((int64_t)c.args->len, INT64_C(1)), true);
            _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, (batt_m_codegen_Operand){
                .x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir_recv(arena, self, exprs, c.recv, c.arrow, __FILE__, __LINE__),
                .typ = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, nt.id, __FILE__, __LINE__),
            }, __FILE__, __LINE__);
            _batt_call_fn_batt_m_codegen_Emitter_emit_ir_args(arena, self, ops, exprs, c.args, op.sig, __FILE__, __LINE__);
            return batt_m_codegen_Emitter_builtin(arena, self, nt, op, ops);
        }
        case batt_m_batt_lang__checker_IrNode_tag_EffectOp: {
            batt_m_batt_lang__checker_IrOpCall c = _batt_m_0.data.EffectOp;
            batt_m_batt_lang__checker_NamedType nt = batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, c.recv, __FILE__, __LINE__));
            batt_m_batt_lang__checker_OpInfo op = _batt_slice_get_m_batt_lang__checker_OpInfo(nt.ops, c.op, __FILE__, __LINE__);
            batt_m_codegen_Operands *ops = batt_m_codegen_fn_operands(arena, batt_add_i64((int64_t)c.args->len, INT64_C(1)), true);
            _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, _batt_call_fn_batt_m_codegen_Emitter_emit_recv_ptr(arena, self, exprs, c.recv, c.arrow, op.mutate, __FILE__, __LINE__), __FILE__, __LINE__);
            _batt_call_fn_batt_m_codegen_Emitter_emit_ir_args(arena, self, ops, exprs, c.args, op.sig, __FILE__, __LINE__);
            bool changes = (op.mutate || batt_m_codegen_fn_sig_changes(arena, op.sig));
            if (batt_m_codegen_fn_op_needs_wrapper(arena, op)) {
                return batt_m_cir_program_call(arena, batt_m_cir_named(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_call_"), nt.slice_key, BATT_TEXT("_"), op.name }, 4)), batt_m_codegen_Emitter_with_arena(arena, self, ops), true, changes);
            }
            return batt_m_cir_program_call(arena, batt_m_cir_named(arena, batt_text_join(arena, (const batt_text[]){ nt.cname, BATT_TEXT("_"), op.name }, 3)), batt_m_codegen_Emitter_with_arena(arena, self, ops), false, changes);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Push: {
            batt_m_batt_lang__checker_IrPush p = _batt_m_0.data.Push;
            return batt_m_codegen_Emitter_emit_push(arena, self, exprs, p);
        }
        case batt_m_batt_lang__checker_IrNode_tag_SliceOp: {
            batt_m_batt_lang__checker_IrSliceCall s = _batt_m_0.data.SliceOp;
            batt_m_cir_Expr x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir_recv(arena, self, exprs, s.x, false, __FILE__, __LINE__);
            return batt_m_codegen_Emitter_slice_op(arena, self, s.op, x, _batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, s.x, __FILE__, __LINE__)->typ);
        }
        case batt_m_batt_lang__checker_IrNode_tag_Inspect: {
            batt_m_batt_lang__checker_IrInspect i = _batt_m_0.data.Inspect;
            batt_m_cir_Expr x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir_recv(arena, self, exprs, i.x, i.arrow, __FILE__, __LINE__);
            batt_text helper = batt_m_codegen_Emitter_register_inspect_helper(arena, self, _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, i.x, __FILE__, __LINE__)).id, __FILE__, __LINE__));
            return batt_m_cir_call(arena, helper, _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_codegen_Emitter_arena_x(arena, self), x }, 2)));
        }
        }
    }
}

static batt_m_codegen_Operands * batt_m_codegen_Emitter_emit_sub(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrSub s) {
    batt_m_codegen_Operands *ops = batt_m_codegen_fn_operands(arena, INT64_C(4), true);
    _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, batt_m_codegen_EmittedExpr_operand(arena, (const batt_m_codegen_EmittedExpr[1]){ _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, s.x, __FILE__, __LINE__) }), __FILE__, __LINE__);
    {
        batt_m_batt_lang__checker_IrBound _batt_m_0 = s.low;
        if (_batt_m_0.tag == batt_m_batt_lang__checker_IrBound_tag_At) {
            batt_m_batt_lang__checker_ExprId b = _batt_m_0.data.At;
            batt_m_codegen_Emitter_emit_operand(arena, self, ops, exprs, b);
        } else {
            _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, batt_m_codegen_fn_constant(arena, BATT_TEXT("INT64_C(0)")), __FILE__, __LINE__);
        }
    }
    {
        batt_m_batt_lang__checker_IrBound _batt_m_1 = s.high;
        if (_batt_m_1.tag == batt_m_batt_lang__checker_IrBound_tag_At) {
            batt_m_batt_lang__checker_ExprId b = _batt_m_1.data.At;
            _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, batt_m_codegen_fn_constant(arena, BATT_TEXT("true")), __FILE__, __LINE__);
            batt_m_codegen_Emitter_emit_operand(arena, self, ops, exprs, b);
        } else {
            _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, batt_m_codegen_fn_constant(arena, BATT_TEXT("false")), __FILE__, __LINE__);
            _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, batt_m_codegen_fn_constant(arena, BATT_TEXT("INT64_C(0)")), __FILE__, __LINE__);
        }
    }
    return ops;
}

static batt_m_cir_Expr batt_m_codegen_Emitter_built_slice(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_cir_Expr x, batt_m_batt_lang__checker_Type t) {
    return batt_m_codegen_Emitter_adapt_slice_ro(arena, self, x, _batt_call_fn_batt_m_batt_lang__checker_slice_type(arena, batt_m_batt_lang__checker_Type_id(arena, &t), true, __FILE__, __LINE__), t);
}

static batt_m_cir_Expr batt_m_codegen_Emitter_emit_slice_of(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrSliceOf l, batt_m_batt_lang__checker_Type t) {
    batt_text sk = batt_m_codegen_Emitter_slice_key(arena, self, t);
    if (l.elems->len == 0) {
        batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_NEW_SLICE_EMPTY"), batt_m_batt_lang__checker_Type_id(arena, &t));
        return batt_m_codegen_Emitter_built_slice(arena, self, batt_m_cir_call(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_slice_empty_"), sk }, 2), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_codegen_Emitter_arena_x(arena, self) }, 1))), t);
    }
    batt_m_batt_lang__checker_Type elem_t = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_Type_id(arena, &t), __FILE__, __LINE__);
    batt_m_codegen_Operands *ops = batt_m_codegen_fn_operands(arena, (int64_t)l.elems->len, false);
    {
        batt_slice_m_batt_lang__checker_ExprId _batt_it_0 = l.elems;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ExprId x = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Emitter_emit_operand_as(arena, self, ops, exprs, x, elem_t, l.check);
        }
    }
    batt_m_codegen_Emitter_use_local_slice_op(arena, self, BATT_TEXT("BATT_DEFINE_NEW_SLICE_COPY"), batt_m_batt_lang__checker_Type_id(arena, &t));
    batt_m_cir_Expr items = batt_m_cir_array_lit(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("const "), batt_m_codegen_fn_c_resolved_type(arena, (&self->prog)->types, elem_t), BATT_TEXT("[]") }, 3), batt_m_codegen_Operands_exprs(arena, ops));
    return batt_m_codegen_Emitter_built_slice(arena, self, batt_m_cir_call(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_new_slice_copy_"), sk }, 2), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_codegen_Emitter_arena_x(arena, self), items, batt_m_cir_named(arena, batt_i64_to_text(arena, (int64_t)l.elems->len)) }, 3))), t);
}

static batt_m_cir_Expr batt_m_codegen_Emitter_emit_to_text(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrInterpValue v) {
    batt_m_codegen_EmittedExpr x = _batt_call_fn_batt_m_codegen_Emitter_emit_ir(arena, self, exprs, v.x, __FILE__, __LINE__);
    batt_m_batt_lang__checker_IrToText _batt_m_0 = v.to_text;
    if (_batt_m_0.tag != batt_m_batt_lang__checker_IrToText_tag_Op) {
        return batt_m_codegen_Emitter_slice_op(arena, self, batt_m_batt_lang__checker_SliceOp_ToText, x.x, x.typ);
    }
    int64_t i = _batt_m_0.data.Op;
    batt_m_batt_lang__checker_NamedType nt = batt_m_codegen_Emitter_base_type(arena, self, *_batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(arena, &exprs, v.x, __FILE__, __LINE__));
    batt_m_batt_lang__checker_OpInfo op = _batt_slice_get_m_batt_lang__checker_OpInfo(nt.ops, i, __FILE__, __LINE__);
    if (nt.kind == batt_m_batt_lang__checker_TypeKind_Text) {
        return x.x;
    }
    batt_m_codegen_Operands *ops = batt_m_codegen_fn_operands(arena, INT64_C(1), true);
    if (op.is_builtin) {
        _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, batt_m_codegen_EmittedExpr_operand(arena, &x), __FILE__, __LINE__);
        return batt_m_codegen_Emitter_builtin(arena, self, nt, op, ops);
    }
    _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, (batt_m_codegen_Operand){
        .x = batt_m_cir_paren(arena, batt_m_codegen_Emitter_boxed(arena, self, batt_m_cir_paren(arena, x.x), nt.id)),
        .typ = _batt_call_fn_batt_m_batt_lang__checker_ptr_type(arena, nt.id, false, __FILE__, __LINE__),
    }, __FILE__, __LINE__);
    return _batt_call_fn_batt_m_codegen_Emitter_call_func(arena, self, op.func_id, ops, __FILE__, __LINE__);
}

static batt_m_cir_Expr batt_m_codegen_Emitter_emit_interp(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_IrInterp p) {
    batt_m_batt_lang__checker_Type text_t = _batt_call_fn_batt_m_batt_lang__checker_value_type(arena, batt_m_batt_lang__checker_text_id(arena), __FILE__, __LINE__);
    batt_m_codegen_Operands *ops = batt_m_codegen_fn_operands(arena, batt_add_i64((int64_t)p.parts->len, (int64_t)p.values->len), false);
    {
        batt_slice_text _batt_it_0 = p.parts;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_text part = _batt_it_0->ptr[_batt_i_0];
            if (!batt_text_is_empty(part)) {
                _batt_call_fn_batt_m_codegen_Operands_add(arena, ops, (batt_m_codegen_Operand){ .x = batt_m_cir_text_of(arena, part), .typ = text_t }, __FILE__, __LINE__);
            }
            if (i < (int64_t)p.values->len) {
                batt_m_codegen_CPre outer = batt_m_codegen_Emitter_open_pre(arena, self);
                batt_m_cir_Expr x = batt_m_codegen_Emitter_emit_to_text(arena, self, exprs, _batt_slice_get_m_batt_lang__checker_IrInterpValue(p.values, i, __FILE__, __LINE__));
                batt_m_codegen_CPre own = batt_m_codegen_Emitter_close_pre(arena, self, outer);
                batt_m_codegen_Emitter_add_operand(arena, self, ops, (batt_m_codegen_Operand){ .x = x, .typ = text_t }, own);
            }
        }
    }
    if (ops->len == INT64_C(0)) {
        return batt_m_cir_text_of(arena, BATT_TEXT(""));
    }
    if (ops->len == INT64_C(1)) {
        return _batt_call_fn_batt_m_codegen_Operands_at(arena, ops, INT64_C(0), __FILE__, __LINE__);
    }
    return batt_m_cir_call(arena, BATT_TEXT("batt_text_join"), _batt_as_ro_slice_m_cir_Expr(_batt_new_slice_copy_m_cir_Expr(arena, (const batt_m_cir_Expr[]){ batt_m_codegen_Emitter_arena_x(arena, self), batt_m_cir_array_lit(arena, BATT_TEXT("const batt_text[]"), batt_m_codegen_Operands_exprs(arena, ops)), batt_m_cir_named(arena, batt_i64_to_text(arena, ops->len)) }, 3)));
}

static batt_m_cir_Expr batt_m_codegen_Emitter_emit_struct(batt_arena *arena, batt_m_codegen_Emitter *self, batt_m_batt_lang__checker_IrExprs exprs, batt_m_batt_lang__checker_NamedType nt, batt_slice_m_batt_lang__checker_IrFieldInit inits) {
    batt_m_codegen_Operands *ops = batt_m_codegen_fn_operands(arena, (int64_t)inits->len, batt_m_codegen_fn_has_checked_field(arena, nt));
    batt_mut_slice_i64 ranks = _batt_new_slice_cap_i64(arena, (int64_t)inits->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_IrFieldInit _batt_it_0 = inits;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_IrFieldInit f = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Emitter_emit_operand_as(arena, self, ops, exprs, f.value, _batt_slice_ptr_m_batt_lang__checker_FieldInfo(nt.fields, f.field, __FILE__, __LINE__)->typ, ((batt_m_batt_lang__checker_IrCheck){ .tag = batt_m_batt_lang__checker_IrCheck_tag_None }));
            _batt_mut_slice_push_i64(ranks, f.field, __FILE__, __LINE__);
        }
    }
    batt_m_codegen_Emitter_keep_order(arena, self, ops, _batt_as_ro_slice_i64(ranks));
    if (!batt_m_codegen_fn_has_checked_field(arena, nt)) {
        batt_mut_slice_m_cir_Init vals = _batt_new_slice_cap_m_cir_Init(arena, (int64_t)inits->len, __FILE__, __LINE__);
        {
            batt_slice_m_batt_lang__checker_IrFieldInit _batt_it_1 = inits;
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                int64_t i = (int64_t)_batt_i_1;
                batt_m_batt_lang__checker_IrFieldInit f = _batt_it_1->ptr[_batt_i_1];
                _batt_mut_slice_push_m_cir_Init(vals, (batt_m_cir_Init){
                    .name = batt_m_codegen_fn_c_name(arena, _batt_slice_ptr_m_batt_lang__checker_FieldInfo(nt.fields, f.field, __FILE__, __LINE__)->name),
                    .value = _batt_call_fn_batt_m_codegen_Operands_at(arena, ops, i, __FILE__, __LINE__),
                }, __FILE__, __LINE__);
            }
        }
        return batt_m_cir_struct_lit(arena, nt.cname, _batt_as_ro_slice_m_cir_Init(vals), false);
    }
    batt_mut_slice_m_cir_Expr args = _batt_new_slice_cap_m_cir_Expr(arena, batt_add_i64((int64_t)inits->len, INT64_C(1)), __FILE__, __LINE__);
    _batt_mut_slice_push_m_cir_Expr(args, batt_m_codegen_Emitter_arena_x(arena, self), __FILE__, __LINE__);
    {
        int64_t _batt_e_2 = (int64_t)nt.fields->len;
        for (int64_t i = INT64_C(0); i < _batt_e_2; i++) {
            {
                batt_slice_m_batt_lang__checker_IrFieldInit _batt_it_3 = inits;
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                    int64_t k = (int64_t)_batt_i_3;
                    batt_m_batt_lang__checker_IrFieldInit f = _batt_it_3->ptr[_batt_i_3];
                    if (f.field == i) {
                        _batt_mut_slice_push_m_cir_Expr(args, _batt_call_fn_batt_m_codegen_Operands_at(arena, ops, k, __FILE__, __LINE__), __FILE__, __LINE__);
                    }
                }
            }
        }
    }
    batt_m_cir_Expr call = batt_m_cir_checked_call(arena, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_ctor_"), nt.slice_key }, 2), _batt_as_ro_slice_m_cir_Expr(args));
    return (batt_m_cir_Expr){
        .node = call.node,
        .timing = batt_m_cir_later(arena, call.timing, batt_m_cir_Timing_Runs),
    };
}

static batt_m_codegen_Verifier batt_m_codegen_fn_new_verifier(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog) {
    return (batt_m_codegen_Verifier){
        .prog = prog,
        .has_err = false,
        .err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("")),
    };
}

static void batt_m_codegen_Verifier_fail(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_util__diag_Pos pos, batt_text what) {
    if (self->has_err) {
        return;
    }
    self->has_err = true;
    self->err = batt_m_util__diag_make(arena, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("internal error: typed IR: "), what }, 2));
}

static void batt_m_codegen_Verifier_need(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_util__diag_Pos pos, batt_text what, int64_t i, int64_t n) {
    if ((i < INT64_C(0)) || (i >= n)) {
        batt_m_codegen_Verifier_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ what, BATT_TEXT(" is number "), batt_i64_to_text(arena, i), BATT_TEXT(" (there are "), batt_i64_to_text(arena, n), BATT_TEXT(")") }, 6));
    }
}

static void batt_m_codegen_Verifier_need_type(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_util__diag_Pos pos, batt_text what, batt_m_batt_lang__checker_Type t) {
    batt_m_codegen_Verifier_need(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("the type of "), what }, 2), batt_m_batt_lang__checker_Type_id(arena, &t).index, batt_m_batt_lang__checker_Types_len(arena, &(&self->prog)->types));
}

static void batt_m_codegen_Verifier_need_sig(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_util__diag_Pos pos, batt_text what, batt_m_batt_lang__checker_ResolvedSig sig) {
    {
        batt_slice_m_batt_lang__checker_Type _batt_it_0 = sig.effect_params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_Type t = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Verifier_need_type(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("parameter "), batt_i64_to_text(arena, i), BATT_TEXT(" of "), what }, 4), t);
        }
    }
    {
        batt_slice_m_batt_lang__checker_Type _batt_it_1 = sig.pure_params;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t i = (int64_t)_batt_i_1;
            batt_m_batt_lang__checker_Type t = _batt_it_1->ptr[_batt_i_1];
            batt_m_codegen_Verifier_need_type(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("parameter "), batt_i64_to_text(arena, batt_add_i64((int64_t)sig.effect_params->len, i)), BATT_TEXT(" of "), what }, 4), t);
        }
    }
    if (sig.has_return) {
        batt_m_codegen_Verifier_need_type(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("the result of "), what }, 2), sig.return_type);
    }
}

static void batt_m_codegen_Verifier_need_params(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_util__diag_Pos pos, batt_text what, batt_m_batt_lang__ast_Signature decl, batt_m_batt_lang__checker_ResolvedSig sig) {
    if (((int64_t)decl.effect_params->len != (int64_t)sig.effect_params->len) || ((int64_t)decl.pure_params->len != (int64_t)sig.pure_params->len)) {
        batt_m_codegen_Verifier_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ what, BATT_TEXT(" has "), batt_i64_to_text(arena, (int64_t)sig.effect_params->len), BATT_TEXT("; "), batt_i64_to_text(arena, (int64_t)sig.pure_params->len), BATT_TEXT(" types for the "), batt_i64_to_text(arena, (int64_t)decl.effect_params->len), BATT_TEXT("; "), batt_i64_to_text(arena, (int64_t)decl.pure_params->len), BATT_TEXT(" parameters") }, 10));
    }
    batt_m_codegen_Verifier_need_sig(arena, self, pos, what, sig);
}

static void batt_m_codegen_Verifier_need_types(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_util__diag_Pos pos, batt_text what, batt_slice_m_batt_lang__checker_TypeId ids, batt_m_batt_lang__checker_ModuleId owner) {
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_0 = ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_TypeId id = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Verifier_need(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("a type of "), what }, 2), id.index, batt_m_batt_lang__checker_Types_len(arena, &(&self->prog)->types));
            if (self->has_err) {
                return;
            }
            if (!batt_m_batt_lang__checker_ModuleId_eq(arena, &_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, id, __FILE__, __LINE__)->module_id, owner)) {
                batt_m_codegen_Verifier_fail(arena, self, _batt_slice_get_m_util__diag_Pos((&self->prog)->type_pos, id.index, __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("type '"), _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, id, __FILE__, __LINE__)->name, BATT_TEXT("' is not of "), what }, 4));
            }
        }
    }
}

static void batt_m_codegen_Verifier_need_funcs(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_util__diag_Pos pos, batt_text what, batt_slice_m_batt_lang__checker_FuncId ids, batt_m_batt_lang__checker_ModuleId owner) {
    {
        batt_slice_m_batt_lang__checker_FuncId _batt_it_0 = ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_FuncId id = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Verifier_need(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("a function of "), what }, 2), id.index, batt_m_batt_lang__checker_Funcs_len(arena, &(&self->prog)->funcs));
            if (self->has_err) {
                return;
            }
            const batt_m_batt_lang__checker_FuncInfo *fi = _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, id, __FILE__, __LINE__);
            if (!batt_m_batt_lang__checker_ModuleId_eq(arena, &fi->module_id, owner)) {
                batt_m_codegen_Verifier_fail(arena, self, (&fi->decl)->pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("function '"), fi->name, BATT_TEXT("' is not of "), what }, 4));
            }
        }
    }
}

static void batt_m_codegen_Verifier_need_modules(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_util__diag_Pos pos, batt_text what, batt_slice_m_batt_lang__checker_ModuleId ids) {
    {
        batt_slice_m_batt_lang__checker_ModuleId _batt_it_0 = ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ModuleId id = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Verifier_need(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("a module that "), what, BATT_TEXT(" uses") }, 3), id.index, batt_m_batt_lang__checker_Modules_len(arena, &(&self->prog)->modules));
        }
    }
}

static void batt_m_codegen_Verifier_need_method(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_util__diag_Pos pos, const batt_m_batt_lang__checker_NamedType *nt, batt_m_batt_lang__checker_OpInfo op) {
    batt_m_codegen_Verifier_need(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("the function of '"), op.name, BATT_TEXT("' of type '"), nt->name, BATT_TEXT("'") }, 5), op.func_id.index, batt_m_batt_lang__checker_Funcs_len(arena, &(&self->prog)->funcs));
    if (self->has_err) {
        return;
    }
    const batt_m_batt_lang__checker_FuncInfo *fi = _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &(&self->prog)->funcs, op.func_id, __FILE__, __LINE__);
    if ((!batt_m_batt_lang__checker_TypeId_eq(arena, &fi->recv_type_id, nt->id) || !batt_text_eq(*(&fi->name), op.name)) || (fi->recv_mutate != op.mutate)) {
        batt_m_codegen_Verifier_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("the function of '"), op.name, BATT_TEXT("' of type '"), nt->name, BATT_TEXT("' is another one, '"), fi->name, BATT_TEXT("' at "), (&(&fi->decl)->pos)->file, BATT_TEXT(":"), batt_i64_to_text(arena, (&(&fi->decl)->pos)->line) }, 10));
    }
}

static void batt_m_codegen_Verifier_check_type(batt_arena *arena, batt_m_codegen_Verifier *self, int64_t i) {
    const batt_m_batt_lang__checker_NamedType *nt = _batt_slice_ptr_m_batt_lang__checker_NamedType((&(&self->prog)->types)->list, i, __FILE__, __LINE__);
    batt_m_util__diag_Pos pos = _batt_slice_get_m_util__diag_Pos((&self->prog)->type_pos, i, __FILE__, __LINE__);
    batt_text what = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("type '"), nt->name, BATT_TEXT("'") }, 3);
    if ((&nt->id)->index != i) {
        batt_m_codegen_Verifier_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ what, BATT_TEXT(" is number "), batt_i64_to_text(arena, (&nt->id)->index), BATT_TEXT(", want "), batt_i64_to_text(arena, i) }, 5));
    }
    if (nt->kind == batt_m_batt_lang__checker_TypeKind_Refined) {
        batt_m_codegen_Verifier_need(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("the base of "), what }, 2), (&nt->base_id)->index, batt_m_batt_lang__checker_Types_len(arena, &(&self->prog)->types));
    }
    {
        batt_slice_m_batt_lang__checker_FieldInfo _batt_it_0 = nt->fields;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_FieldInfo f = _batt_it_0->ptr[_batt_i_0];
            batt_m_codegen_Verifier_need_type(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("field '"), f.name, BATT_TEXT("' of "), what }, 4), f.typ);
        }
    }
    {
        batt_slice_m_batt_lang__checker_VariantInfo _batt_it_1 = nt->variants;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_VariantInfo v = _batt_it_1->ptr[_batt_i_1];
            if (v.has_payload) {
                batt_m_codegen_Verifier_need_type(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("the payload of '"), v.name, BATT_TEXT("' of "), what }, 4), v.payload);
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_OpInfo _batt_it_2 = nt->ops;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__checker_OpInfo op = _batt_it_2->ptr[_batt_i_2];
            if (!batt_m_batt_lang__checker_TypeId_eq(arena, &op.owner_id, nt->id)) {
                batt_m_codegen_Verifier_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("the owner of '"), op.name, BATT_TEXT("' of "), what, BATT_TEXT(" is number "), batt_i64_to_text(arena, op.owner_id.index), BATT_TEXT(", want "), batt_i64_to_text(arena, i) }, 8));
            }
            if (op.has_decl) {
                batt_m_codegen_Verifier_need_params(arena, self, op.decl.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'"), op.name, BATT_TEXT("' of "), what }, 4), op.decl.sig, op.sig);
            } else {
                batt_m_codegen_Verifier_need_sig(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'"), op.name, BATT_TEXT("' of "), what }, 4), op.sig);
            }
            if (!op.is_builtin && !op.has_decl) {
                batt_m_codegen_Verifier_need_method(arena, self, pos, nt, op);
            }
        }
    }
    if (nt->kind == batt_m_batt_lang__checker_TypeKind_FnShape) {
        batt_m_codegen_Verifier_need_sig(arena, self, pos, what, nt->fn_sig);
    }
}

static void batt_m_codegen_Verifier_check_bases(batt_arena *arena, batt_m_codegen_Verifier *self, int64_t i) {
    batt_m_batt_lang__checker_TypeId cur = (batt_m_batt_lang__checker_TypeId){ .index = i };
    {
        int64_t _batt_e_0 = batt_m_batt_lang__checker_Types_len(arena, &(&self->prog)->types);
        for (int64_t _batt_i_0 = INT64_C(0); _batt_i_0 < _batt_e_0; _batt_i_0++) {
            if (_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, cur, __FILE__, __LINE__)->kind != batt_m_batt_lang__checker_TypeKind_Refined) {
                return;
            }
            cur = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, cur, __FILE__, __LINE__)->base_id;
        }
    }
    batt_m_codegen_Verifier_fail(arena, self, _batt_slice_get_m_util__diag_Pos((&self->prog)->type_pos, i, __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("type '"), _batt_slice_ptr_m_batt_lang__checker_NamedType((&(&self->prog)->types)->list, i, __FILE__, __LINE__)->name, BATT_TEXT("' is based on itself") }, 3));
}

static void batt_m_codegen_Verifier_check_func(batt_arena *arena, batt_m_codegen_Verifier *self, int64_t i) {
    const batt_m_batt_lang__checker_FuncInfo *fi = _batt_slice_ptr_m_batt_lang__checker_FuncInfo((&(&self->prog)->funcs)->list, i, __FILE__, __LINE__);
    batt_m_util__diag_Pos pos = (&fi->decl)->pos;
    batt_text what = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("function '"), fi->name, BATT_TEXT("'") }, 3);
    if ((&fi->id)->index != i) {
        batt_m_codegen_Verifier_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ what, BATT_TEXT(" is number "), batt_i64_to_text(arena, (&fi->id)->index), BATT_TEXT(", want "), batt_i64_to_text(arena, i) }, 5));
    }
    if (!batt_m_batt_lang__checker_TypeId_is_none(arena, &fi->recv_type_id)) {
        batt_m_codegen_Verifier_need(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("the receiver of "), what }, 2), (&fi->recv_type_id)->index, batt_m_batt_lang__checker_Types_len(arena, &(&self->prog)->types));
    }
    if (batt_m_batt_lang__checker_TypeId_is_none(arena, &fi->recv_type_id) != batt_text_is_empty(*(&(&fi->decl)->recv_type))) {
        batt_m_codegen_Verifier_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ what, BATT_TEXT(" is declared on '"), (&fi->decl)->recv_type, BATT_TEXT("', but its receiver is number "), batt_i64_to_text(arena, (&fi->recv_type_id)->index) }, 5));
    }
    if (fi->is_entry) {
        batt_m_codegen_Verifier_need(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("the entry of "), what }, 2), fi->entry_idx, (int64_t)(*(&(&self->prog)->entries))->len);
        if (self->has_err) {
            return;
        }
        batt_m_batt_lang__ast_EntryDecl e = _batt_slice_ptr_m_batt_lang__checker_EntryInfo((&self->prog)->entries, fi->entry_idx, __FILE__, __LINE__)->decl;
        if (!batt_text_eq(e.name, fi->name)) {
            batt_m_codegen_Verifier_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("the entry of "), what, BATT_TEXT(" is '"), e.name, BATT_TEXT("'") }, 5));
        }
    }
    batt_m_codegen_Verifier_need_params(arena, self, pos, what, (&fi->decl)->sig, fi->sig);
}

static bool batt_m_codegen_fn_is_in_header(batt_arena *, batt_m_batt_lang__ast_HeaderFile h, batt_text name) {
    {
        batt_slice_m_batt_lang__ast_RefinedTypeDecl _batt_it_0 = h.types;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_RefinedTypeDecl d = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(d.name, name)) {
                return true;
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_FnShapeDecl _batt_it_1 = h.fn_shapes;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__ast_FnShapeDecl d = _batt_it_1->ptr[_batt_i_1];
            if (batt_text_eq(d.name, name)) {
                return true;
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_StructDecl _batt_it_2 = h.structs;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__ast_StructDecl d = _batt_it_2->ptr[_batt_i_2];
            if (batt_text_eq(d.name, name)) {
                return true;
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_EnumDecl _batt_it_3 = h.enums;
        for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
            batt_m_batt_lang__ast_EnumDecl d = _batt_it_3->ptr[_batt_i_3];
            if (batt_text_eq(d.name, name)) {
                return true;
            }
        }
    }
    return false;
}

static bool batt_m_codegen_Verifier_is_loaded_home(batt_arena *arena, const batt_m_codegen_Verifier *self, const batt_m_batt_lang__checker_ModuleInfo *m) {
    {
        const batt_m_batt_lang__loader_Home *_batt_m_0 = &(&m->mod_ast)->home;
        switch (_batt_m_0->tag) {
        case batt_m_batt_lang__loader_Home_tag_Own: {
            return batt_m_batt_lang__checker_ModuleInfo_has_files(arena, m);
        }
        case batt_m_batt_lang__loader_Home_tag_Main: {
            return batt_m_batt_lang__checker_ModuleId_is_none(arena, &m->home);
        }
        case batt_m_batt_lang__loader_Home_tag_Module: {
            batt_text name = _batt_m_0->data.Module;
            return ((!batt_m_batt_lang__checker_ModuleId_is_none(arena, &m->home) && !batt_m_batt_lang__checker_ModuleInfo_has_files(arena, m)) && batt_text_eq(*(&_batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &(&self->prog)->modules, m->home, __FILE__, __LINE__)->name), name));
        }
        }
    }
}

static bool batt_m_codegen_Verifier_can_be_in_header(batt_arena *arena, const batt_m_codegen_Verifier *self, const batt_m_batt_lang__checker_ModuleInfo *m) {
    if (batt_m_batt_lang__checker_ModuleId_is_none(arena, &m->home)) {
        return false;
    }
    if (batt_m_batt_lang__checker_ModuleInfo_has_files(arena, m)) {
        return true;
    }
    {
        batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_0 = (&m->mod_ast)->type_binds;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__loader_TypeParamBind b = _batt_it_0->ptr[_batt_i_0];
            {
                batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_1 = (&(&self->prog)->modules)->list;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_batt_lang__checker_ModuleInfo t = _batt_it_1->ptr[_batt_i_1];
                    if (batt_text_eq(t.name, b.target_mod) && (!t.in_header || !batt_m_codegen_fn_is_in_header(arena, t.mod_ast.header, b.target_type.name))) {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

static void batt_m_codegen_Verifier_check_module(batt_arena *arena, batt_m_codegen_Verifier *self, int64_t i) {
    const batt_m_batt_lang__checker_ModuleInfo *m = _batt_slice_ptr_m_batt_lang__checker_ModuleInfo((&(&self->prog)->modules)->list, i, __FILE__, __LINE__);
    batt_m_util__diag_Pos pos = _batt_call_fn_batt_m_util__diag_make_pos(arena, (&(&m->mod_ast)->header)->filename, INT64_C(0), INT64_C(0), __FILE__, __LINE__);
    batt_text what = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), m->name, BATT_TEXT("'") }, 3);
    if ((&m->id)->index != i) {
        batt_m_codegen_Verifier_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ what, BATT_TEXT(" is number "), batt_i64_to_text(arena, (&m->id)->index), BATT_TEXT(", want "), batt_i64_to_text(arena, i) }, 5));
    }
    if (!batt_m_batt_lang__checker_ModuleId_is_none(arena, &m->home)) {
        batt_m_codegen_Verifier_need(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("the home of "), what }, 2), (&m->home)->index, batt_m_batt_lang__checker_Modules_len(arena, &(&self->prog)->modules));
        if (self->has_err) {
            return;
        }
    }
    if (!_batt_call_fn_batt_m_codegen_Verifier_is_loaded_home(arena, self, m, __FILE__, __LINE__)) {
        batt_m_codegen_Verifier_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ what, BATT_TEXT(" is written to another file than it was loaded for") }, 2));
    }
    if (m->in_header != batt_m_codegen_Verifier_can_be_in_header(arena, self, m)) {
        batt_m_codegen_Verifier_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("whether "), what, BATT_TEXT(" is in a header is "), batt_bool_to_text(m->in_header), BATT_TEXT(", want "), batt_bool_to_text(!m->in_header) }, 6));
    }
    batt_m_codegen_Verifier_need_modules(arena, self, pos, what, m->uses);
    batt_m_codegen_Verifier_need_modules(arena, self, pos, what, m->file_uses);
    batt_m_codegen_Verifier_need_types(arena, self, pos, what, m->all_type_ids, m->id);
    batt_m_codegen_Verifier_need_types(arena, self, pos, what, m->pub_type_ids, m->id);
    batt_m_batt_lang__ast_HeaderFile h = (&m->mod_ast)->header;
    int64_t n = batt_add_i64(batt_add_i64(batt_add_i64((int64_t)h.types->len, (int64_t)h.fn_shapes->len), (int64_t)h.structs->len), (int64_t)h.enums->len);
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_0 = m->pub_type_ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_TypeId id = _batt_it_0->ptr[_batt_i_0];
            if (self->has_err) {
                return;
            }
            const batt_m_batt_lang__checker_NamedType *nt = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, id, __FILE__, __LINE__);
            if (!batt_m_codegen_fn_is_in_header(arena, h, nt->name)) {
                batt_m_codegen_Verifier_fail(arena, self, _batt_slice_get_m_util__diag_Pos((&self->prog)->type_pos, id.index, __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("type '"), nt->name, BATT_TEXT("' is public, but not in the header of "), what }, 4));
            }
        }
    }
    if ((int64_t)(*(&m->pub_type_ids))->len != n) {
        batt_m_codegen_Verifier_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ batt_i64_to_text(arena, (int64_t)(*(&m->pub_type_ids))->len), BATT_TEXT(" public types for the "), batt_i64_to_text(arena, n), BATT_TEXT(" in the header of "), what }, 5));
    }
    batt_m_codegen_Verifier_need_funcs(arena, self, pos, what, m->all_func_ids, m->id);
    batt_m_codegen_Verifier_need_funcs(arena, self, pos, what, m->pub_func_ids, m->id);
}

static void batt_m_codegen_Verifier_check_effect(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_batt_lang__checker_EffectInfo eff) {
    batt_m_util__diag_Pos pos = _batt_call_fn_batt_m_util__diag_make_pos(arena, eff.eff_ast.file.filename, INT64_C(0), INT64_C(0), __FILE__, __LINE__);
    batt_text what = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("effect '"), eff.pkg_name, BATT_TEXT("'") }, 3);
    batt_m_codegen_Verifier_need_types(arena, self, pos, what, eff.type_ids, batt_m_batt_lang__checker_no_module(arena));
    if (self->has_err) {
        return;
    }
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_0 = eff.type_ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_TypeId id = _batt_it_0->ptr[_batt_i_0];
            if (!batt_text_eq(*(&_batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, id, __FILE__, __LINE__)->module_name), eff.alias)) {
                batt_m_codegen_Verifier_fail(arena, self, _batt_slice_get_m_util__diag_Pos((&self->prog)->type_pos, id.index, __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("type '"), _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, id, __FILE__, __LINE__)->name, BATT_TEXT("' is not of "), what }, 4));
            }
        }
    }
    int64_t n = INT64_C(0);
    {
        batt_slice_m_batt_lang__ast_EffectItem _batt_it_1 = eff.eff_ast.file.decls;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__ast_EffectItem item = _batt_it_1->ptr[_batt_i_1];
            {
                batt_m_batt_lang__ast_EffectItem _batt_m_2 = item;
                if (_batt_m_2.tag == batt_m_batt_lang__ast_EffectItem_tag_Operation) {
                    batt_m_batt_lang__ast_OperationDecl d = _batt_m_2.data.Operation;
                    if (n < (int64_t)eff.ops->len) {
                        batt_m_codegen_Verifier_need_operation(arena, self, eff, d, _batt_slice_get_m_batt_lang__checker_EffectOpId(eff.ops, n, __FILE__, __LINE__));
                    }
                    n = batt_add_i64(n, INT64_C(1));
                }
            }
        }
    }
    if ((int64_t)eff.ops->len != n) {
        batt_m_codegen_Verifier_fail(arena, self, pos, batt_text_join(arena, (const batt_text[]){ batt_i64_to_text(arena, (int64_t)eff.ops->len), BATT_TEXT(" ids for the "), batt_i64_to_text(arena, n), BATT_TEXT(" operations of "), what }, 5));
    }
}

static void batt_m_codegen_Verifier_need_operation(batt_arena *arena, batt_m_codegen_Verifier *self, batt_m_batt_lang__checker_EffectInfo eff, batt_m_batt_lang__ast_OperationDecl d, batt_m_batt_lang__checker_EffectOpId id) {
    batt_text what = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("operation '"), d.type_name, BATT_TEXT("~>"), d.name, BATT_TEXT("'") }, 5);
    batt_m_codegen_Verifier_need(arena, self, d.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("the type of "), what }, 2), id.owner.index, batt_m_batt_lang__checker_Types_len(arena, &(&self->prog)->types));
    if (self->has_err) {
        return;
    }
    const batt_m_batt_lang__checker_NamedType *nt = _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, id.owner, __FILE__, __LINE__);
    batt_m_codegen_Verifier_need(arena, self, d.pos, what, id.op, (int64_t)(*(&nt->ops))->len);
    if (self->has_err) {
        return;
    }
    if ((!batt_text_eq(*(&nt->module_name), eff.alias) || !batt_text_eq(*(&nt->name), d.type_name)) || !batt_text_eq(*(&_batt_slice_ptr_m_batt_lang__checker_OpInfo(nt->ops, id.op, __FILE__, __LINE__)->name), d.name)) {
        batt_m_codegen_Verifier_fail(arena, self, d.pos, batt_text_join(arena, (const batt_text[]){ what, BATT_TEXT(" is another one, '"), nt->name, BATT_TEXT("~>"), _batt_slice_ptr_m_batt_lang__checker_OpInfo(nt->ops, id.op, __FILE__, __LINE__)->name, BATT_TEXT("' of '"), nt->module_name, BATT_TEXT("'") }, 8));
    }
}

static bool batt_m_codegen_Verifier_is_listed(batt_arena *arena, const batt_m_codegen_Verifier *self, batt_m_batt_lang__checker_ModuleId id) {
    return (batt_m_batt_lang__checker_ModuleId_is_none(arena, &id) || batt_m_batt_lang__checker_Modules_has(arena, &(&self->prog)->modules, id));
}

static void batt_m_codegen_Verifier_check_lists(batt_arena *arena, batt_m_codegen_Verifier *self) {
    batt_mut_slice_i64 types = _batt_new_slice_fill_i64(arena, INT64_C(0), batt_m_batt_lang__checker_Types_len(arena, &(&self->prog)->types), __FILE__, __LINE__);
    batt_mut_slice_i64 of_effects = _batt_new_slice_fill_i64(arena, INT64_C(0), batt_m_batt_lang__checker_Types_len(arena, &(&self->prog)->types), __FILE__, __LINE__);
    batt_mut_slice_i64 public_types = _batt_new_slice_fill_i64(arena, INT64_C(0), batt_m_batt_lang__checker_Types_len(arena, &(&self->prog)->types), __FILE__, __LINE__);
    batt_mut_slice_i64 funcs = _batt_new_slice_fill_i64(arena, INT64_C(0), batt_m_batt_lang__checker_Funcs_len(arena, &(&self->prog)->funcs), __FILE__, __LINE__);
    batt_mut_slice_i64 public = _batt_new_slice_fill_i64(arena, INT64_C(0), batt_m_batt_lang__checker_Funcs_len(arena, &(&self->prog)->funcs), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_0 = (&self->prog)->platform_type_ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_TypeId id = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_set_i64(types, id.index, batt_add_i64(_batt_mut_slice_get_i64(types, id.index, __FILE__, __LINE__), INT64_C(1)), __FILE__, __LINE__);
        }
    }
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_1 = (&self->prog)->main_type_ids;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__checker_TypeId id = _batt_it_1->ptr[_batt_i_1];
            _batt_mut_slice_set_i64(types, id.index, batt_add_i64(_batt_mut_slice_get_i64(types, id.index, __FILE__, __LINE__), INT64_C(1)), __FILE__, __LINE__);
        }
    }
    {
        batt_slice_m_batt_lang__checker_FuncId _batt_it_2 = (&self->prog)->main_func_ids;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__checker_FuncId id = _batt_it_2->ptr[_batt_i_2];
            _batt_mut_slice_set_i64(funcs, id.index, batt_add_i64(_batt_mut_slice_get_i64(funcs, id.index, __FILE__, __LINE__), INT64_C(1)), __FILE__, __LINE__);
        }
    }
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_3 = (&(&self->prog)->modules)->list;
        for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
            batt_m_batt_lang__checker_ModuleInfo m = _batt_it_3->ptr[_batt_i_3];
            {
                batt_slice_m_batt_lang__checker_TypeId _batt_it_4 = m.all_type_ids;
                for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                    batt_m_batt_lang__checker_TypeId id = _batt_it_4->ptr[_batt_i_4];
                    _batt_mut_slice_set_i64(types, id.index, batt_add_i64(_batt_mut_slice_get_i64(types, id.index, __FILE__, __LINE__), INT64_C(1)), __FILE__, __LINE__);
                }
            }
            {
                batt_slice_m_batt_lang__checker_FuncId _batt_it_5 = m.all_func_ids;
                for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5->len; _batt_i_5++) {
                    batt_m_batt_lang__checker_FuncId id = _batt_it_5->ptr[_batt_i_5];
                    _batt_mut_slice_set_i64(funcs, id.index, batt_add_i64(_batt_mut_slice_get_i64(funcs, id.index, __FILE__, __LINE__), INT64_C(1)), __FILE__, __LINE__);
                }
            }
            {
                batt_slice_m_batt_lang__checker_TypeId _batt_it_6 = m.pub_type_ids;
                for (size_t _batt_i_6 = 0; _batt_i_6 < _batt_it_6->len; _batt_i_6++) {
                    batt_m_batt_lang__checker_TypeId id = _batt_it_6->ptr[_batt_i_6];
                    _batt_mut_slice_set_i64(public_types, id.index, batt_add_i64(_batt_mut_slice_get_i64(public_types, id.index, __FILE__, __LINE__), INT64_C(1)), __FILE__, __LINE__);
                }
            }
            {
                batt_slice_m_batt_lang__checker_FuncId _batt_it_7 = m.pub_func_ids;
                for (size_t _batt_i_7 = 0; _batt_i_7 < _batt_it_7->len; _batt_i_7++) {
                    batt_m_batt_lang__checker_FuncId id = _batt_it_7->ptr[_batt_i_7];
                    _batt_mut_slice_set_i64(public, id.index, batt_add_i64(_batt_mut_slice_get_i64(public, id.index, __FILE__, __LINE__), INT64_C(1)), __FILE__, __LINE__);
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_EffectInfo _batt_it_8 = (&self->prog)->effects;
        for (size_t _batt_i_8 = 0; _batt_i_8 < _batt_it_8->len; _batt_i_8++) {
            batt_m_batt_lang__checker_EffectInfo eff = _batt_it_8->ptr[_batt_i_8];
            {
                batt_slice_m_batt_lang__checker_TypeId _batt_it_9 = eff.type_ids;
                for (size_t _batt_i_9 = 0; _batt_i_9 < _batt_it_9->len; _batt_i_9++) {
                    batt_m_batt_lang__checker_TypeId id = _batt_it_9->ptr[_batt_i_9];
                    _batt_mut_slice_set_i64(of_effects, id.index, batt_add_i64(_batt_mut_slice_get_i64(of_effects, id.index, __FILE__, __LINE__), INT64_C(1)), __FILE__, __LINE__);
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_TypeId _batt_it_10 = (&self->prog)->platform_type_ids;
        for (size_t _batt_i_10 = 0; _batt_i_10 < _batt_it_10->len; _batt_i_10++) {
            batt_m_batt_lang__checker_TypeId id = _batt_it_10->ptr[_batt_i_10];
            if (_batt_mut_slice_get_i64(of_effects, id.index, __FILE__, __LINE__) != INT64_C(1)) {
                batt_m_codegen_Verifier_fail(arena, self, _batt_slice_get_m_util__diag_Pos((&self->prog)->type_pos, id.index, __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("type '"), _batt_call_fn_batt_m_batt_lang__checker_Types_at(arena, &(&self->prog)->types, id, __FILE__, __LINE__)->name, BATT_TEXT("' is in "), batt_i64_to_text(arena, _batt_mut_slice_get_i64(of_effects, id.index, __FILE__, __LINE__)), BATT_TEXT(" lists of the effects, want 1") }, 5));
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_NamedType _batt_it_11 = (&(&self->prog)->types)->list;
        for (size_t _batt_i_11 = 0; _batt_i_11 < _batt_it_11->len; _batt_i_11++) {
            int64_t i = (int64_t)_batt_i_11;
            batt_m_batt_lang__checker_NamedType nt = _batt_it_11->ptr[_batt_i_11];
            int64_t want = INT64_C(1);
            if ((i <= batt_m_batt_lang__checker_text_id(arena).index) || (nt.assume != batt_m_batt_lang__checker_TypeAssume_None)) {
                want = INT64_C(0);
            }
            if (batt_m_codegen_Verifier_is_listed(arena, self, nt.module_id) && (_batt_mut_slice_get_i64(types, i, __FILE__, __LINE__) != want)) {
                batt_m_codegen_Verifier_fail(arena, self, _batt_slice_get_m_util__diag_Pos((&self->prog)->type_pos, i, __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("type '"), nt.name, BATT_TEXT("' is in "), batt_i64_to_text(arena, _batt_mut_slice_get_i64(types, i, __FILE__, __LINE__)), BATT_TEXT(" lists, want "), batt_i64_to_text(arena, want) }, 6));
            }
            if (_batt_mut_slice_get_i64(public_types, i, __FILE__, __LINE__) > INT64_C(1)) {
                batt_m_codegen_Verifier_fail(arena, self, _batt_slice_get_m_util__diag_Pos((&self->prog)->type_pos, i, __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("type '"), nt.name, BATT_TEXT("' is in "), batt_i64_to_text(arena, _batt_mut_slice_get_i64(public_types, i, __FILE__, __LINE__)), BATT_TEXT(" lists of public types, want 1") }, 5));
            }
        }
    }
    {
        batt_slice_m_batt_lang__checker_FuncInfo _batt_it_12 = (&(&self->prog)->funcs)->list;
        for (size_t _batt_i_12 = 0; _batt_i_12 < _batt_it_12->len; _batt_i_12++) {
            int64_t i = (int64_t)_batt_i_12;
            batt_m_batt_lang__checker_FuncInfo fi = _batt_it_12->ptr[_batt_i_12];
            if (!batt_m_codegen_Verifier_is_listed(arena, self, fi.module_id)) {
                continue;
            }
            if (_batt_mut_slice_get_i64(funcs, i, __FILE__, __LINE__) != INT64_C(1)) {
                batt_m_codegen_Verifier_fail(arena, self, fi.decl.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("function '"), fi.name, BATT_TEXT("' is in "), batt_i64_to_text(arena, _batt_mut_slice_get_i64(funcs, i, __FILE__, __LINE__)), BATT_TEXT(" lists, want 1") }, 5));
            }
            int64_t want = INT64_C(0);
            if (fi.is_public && !batt_m_batt_lang__checker_ModuleId_is_none(arena, &fi.module_id)) {
                want = INT64_C(1);
            }
            if (_batt_mut_slice_get_i64(public, i, __FILE__, __LINE__) != want) {
                batt_m_codegen_Verifier_fail(arena, self, fi.decl.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("function '"), fi.name, BATT_TEXT("' is in "), batt_i64_to_text(arena, _batt_mut_slice_get_i64(public, i, __FILE__, __LINE__)), BATT_TEXT(" lists of public functions, want "), batt_i64_to_text(arena, want) }, 6));
            }
        }
    }
}

static batt_opt_m_util__diag_Diag batt_m_codegen_fn_find_bad_id(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog) {
    batt_m_util__diag_Pos nowhere = _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__);
    batt_m_codegen_Verifier v = batt_m_codegen_fn_new_verifier(arena, prog);
    int64_t types = batt_m_batt_lang__checker_Types_len(arena, &prog.types);
    if ((int64_t)prog.type_pos->len != types) {
        batt_m_codegen_Verifier_fail(arena, &v, nowhere, batt_text_join(arena, (const batt_text[]){ batt_i64_to_text(arena, (int64_t)prog.type_pos->len), BATT_TEXT(" places for the "), batt_i64_to_text(arena, types), BATT_TEXT(" types") }, 4));
    }
    if ((int64_t)prog.predicates->len != types) {
        batt_m_codegen_Verifier_fail(arena, &v, nowhere, batt_text_join(arena, (const batt_text[]){ batt_i64_to_text(arena, (int64_t)prog.predicates->len), BATT_TEXT(" conditions for the "), batt_i64_to_text(arena, types), BATT_TEXT(" types") }, 4));
    }
    if ((int64_t)prog.bodies->len != batt_m_batt_lang__checker_Funcs_len(arena, &prog.funcs)) {
        batt_m_codegen_Verifier_fail(arena, &v, nowhere, batt_text_join(arena, (const batt_text[]){ batt_i64_to_text(arena, (int64_t)prog.bodies->len), BATT_TEXT(" bodies for the "), batt_i64_to_text(arena, batt_m_batt_lang__checker_Funcs_len(arena, &prog.funcs)), BATT_TEXT(" functions") }, 4));
    }
    if (v.has_err) {
        return (batt_opt_m_util__diag_Diag){ .ok = true, .value = v.err };
    }
    {
        int64_t _batt_e_0 = batt_m_batt_lang__checker_Funcs_len(arena, &prog.funcs);
        for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
            _batt_call_fn_batt_m_codegen_Verifier_check_func(arena, &v, i, __FILE__, __LINE__);
        }
    }
    {
        int64_t _batt_e_1 = types;
        for (int64_t i = INT64_C(0); i < _batt_e_1; i++) {
            _batt_call_fn_batt_m_codegen_Verifier_check_type(arena, &v, i, __FILE__, __LINE__);
        }
    }
    if (v.has_err) {
        return (batt_opt_m_util__diag_Diag){ .ok = true, .value = v.err };
    }
    {
        int64_t _batt_e_2 = types;
        for (int64_t i = INT64_C(0); i < _batt_e_2; i++) {
            _batt_call_fn_batt_m_codegen_Verifier_check_bases(arena, &v, i, __FILE__, __LINE__);
        }
    }
    {
        int64_t _batt_e_3 = batt_m_batt_lang__checker_Modules_len(arena, &prog.modules);
        for (int64_t i = INT64_C(0); i < _batt_e_3; i++) {
            _batt_call_fn_batt_m_codegen_Verifier_check_module(arena, &v, i, __FILE__, __LINE__);
        }
    }
    {
        batt_slice_m_batt_lang__checker_EffectInfo _batt_it_4 = prog.effects;
        for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
            batt_m_batt_lang__checker_EffectInfo eff = _batt_it_4->ptr[_batt_i_4];
            batt_m_codegen_Verifier_check_effect(arena, &v, eff);
        }
    }
    batt_m_codegen_Verifier_need_types(arena, &v, nowhere, BATT_TEXT("the platform"), prog.platform_type_ids, batt_m_batt_lang__checker_no_module(arena));
    batt_m_codegen_Verifier_need_types(arena, &v, nowhere, BATT_TEXT("the main file"), prog.main_type_ids, batt_m_batt_lang__checker_no_module(arena));
    batt_m_codegen_Verifier_need_funcs(arena, &v, nowhere, BATT_TEXT("the main file"), prog.main_func_ids, batt_m_batt_lang__checker_no_module(arena));
    batt_m_codegen_Verifier_need_modules(arena, &v, nowhere, BATT_TEXT("the main file"), prog.main_uses);
    {
        batt_slice_m_batt_lang__checker_EntryInfo _batt_it_5 = prog.entries;
        for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5->len; _batt_i_5++) {
            batt_m_batt_lang__checker_EntryInfo e = _batt_it_5->ptr[_batt_i_5];
            batt_m_codegen_Verifier_need_params(arena, &v, e.decl.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("entry '"), e.decl.name, BATT_TEXT("'") }, 3), e.decl.sig, e.sig);
        }
    }
    {
        batt_slice_m_batt_lang__checker_TestInfo _batt_it_6 = prog.tests;
        for (size_t _batt_i_6 = 0; _batt_i_6 < _batt_it_6->len; _batt_i_6++) {
            batt_m_batt_lang__checker_TestInfo t = _batt_it_6->ptr[_batt_i_6];
            batt_m_util__diag_Pos pos = _batt_call_fn_batt_m_util__diag_make_pos(arena, t.file, t.line, INT64_C(0), __FILE__, __LINE__);
            batt_m_codegen_Verifier_need(arena, &v, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("the function of test '"), t.name, BATT_TEXT("'") }, 3), t.func_id.index, batt_m_batt_lang__checker_Funcs_len(arena, &prog.funcs));
            if (v.has_err) {
                return (batt_opt_m_util__diag_Diag){ .ok = true, .value = v.err };
            }
            if (!batt_text_eq(*(&_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &prog.funcs, t.func_id, __FILE__, __LINE__)->cname), t.cname)) {
                batt_m_codegen_Verifier_fail(arena, &v, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("the function of test '"), t.name, BATT_TEXT("' is '"), _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &prog.funcs, t.func_id, __FILE__, __LINE__)->name, BATT_TEXT("'") }, 5));
            }
            if (!batt_m_batt_lang__checker_ModuleId_is_none(arena, &t.module_idx)) {
                batt_m_codegen_Verifier_need(arena, &v, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("the module of test '"), t.name, BATT_TEXT("'") }, 3), t.module_idx.index, batt_m_batt_lang__checker_Modules_len(arena, &prog.modules));
            }
            if (v.has_err) {
                return (batt_opt_m_util__diag_Diag){ .ok = true, .value = v.err };
            }
            if (!batt_m_batt_lang__checker_ModuleId_eq(arena, &_batt_call_fn_batt_m_batt_lang__checker_Funcs_at(arena, &prog.funcs, t.func_id, __FILE__, __LINE__)->module_id, t.module_idx)) {
                batt_m_codegen_Verifier_fail(arena, &v, pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("test '"), t.name, BATT_TEXT("' is not of the module of its function") }, 3));
            }
        }
    }
    if (v.has_err) {
        return (batt_opt_m_util__diag_Diag){ .ok = true, .value = v.err };
    }
    batt_m_codegen_Verifier_check_lists(arena, &v);
    if (v.has_err) {
        return (batt_opt_m_util__diag_Diag){ .ok = true, .value = v.err };
    }
    return (batt_opt_m_util__diag_Diag){ .ok = false };
}
