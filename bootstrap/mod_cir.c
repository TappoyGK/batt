#include "_batt_plat.h"
#include "mod_cir.h"
#include "mod_util__diag.h"
#include "mod_util__strbuf.h"
#include "mod_util__text_hash_map__V_i64.h"

typedef struct batt_m_util__stack__T_cir_Job_Stack batt_m_util__stack__T_cir_Job_Stack;
typedef struct batt_m_util__stack__T_cir_OpenLiteral_Stack batt_m_util__stack__T_cir_OpenLiteral_Stack;
typedef struct batt_m_util__stack__T_cir_Piece_Stack batt_m_util__stack__T_cir_Piece_Stack;
typedef struct batt_m_util__stack__T_cir_CheckJob_Stack batt_m_util__stack__T_cir_CheckJob_Stack;
typedef struct batt_m_cir_Printer batt_m_cir_Printer;
typedef struct batt_m_cir_ItemsStyle batt_m_cir_ItemsStyle;
typedef struct batt_m_cir_OpenLiteral batt_m_cir_OpenLiteral;
typedef struct batt_m_cir_StmtJob batt_m_cir_StmtJob;
typedef struct batt_m_cir_Piece batt_m_cir_Piece;
typedef struct batt_m_cir_Job batt_m_cir_Job;
typedef struct batt_m_cir_Checker batt_m_cir_Checker;
typedef struct batt_m_cir_Around batt_m_cir_Around;
typedef struct batt_m_cir_CheckJob batt_m_cir_CheckJob;
BATT_DECLARE_SLICE(m_util__stack__T_cir_Job_Stack, batt_m_util__stack__T_cir_Job_Stack)
BATT_DECLARE_SLICE(m_util__stack__T_cir_OpenLiteral_Stack, batt_m_util__stack__T_cir_OpenLiteral_Stack)
BATT_DECLARE_SLICE(m_util__stack__T_cir_Piece_Stack, batt_m_util__stack__T_cir_Piece_Stack)
BATT_DECLARE_SLICE(m_util__stack__T_cir_CheckJob_Stack, batt_m_util__stack__T_cir_CheckJob_Stack)
BATT_DECLARE_SLICE(m_cir_Printer, batt_m_cir_Printer)
BATT_DECLARE_SLICE(m_cir_ItemsStyle, batt_m_cir_ItemsStyle)
BATT_DECLARE_SLICE(m_cir_OpenLiteral, batt_m_cir_OpenLiteral)
BATT_DECLARE_SLICE(m_cir_StmtJob, batt_m_cir_StmtJob)
BATT_DECLARE_SLICE(m_cir_Piece, batt_m_cir_Piece)
BATT_DECLARE_SLICE(m_cir_Job, batt_m_cir_Job)
BATT_DECLARE_SLICE(m_cir_Checker, batt_m_cir_Checker)
BATT_DECLARE_SLICE(m_cir_Around, batt_m_cir_Around)
BATT_DECLARE_SLICE(m_cir_CheckJob, batt_m_cir_CheckJob)
struct batt_m_util__stack__T_cir_Job_Stack {
    batt_mut_slice_m_cir_Job data;
    int64_t count;
};
struct batt_m_util__stack__T_cir_OpenLiteral_Stack {
    batt_mut_slice_m_cir_OpenLiteral data;
    int64_t count;
};
struct batt_m_util__stack__T_cir_Piece_Stack {
    batt_mut_slice_m_cir_Piece data;
    int64_t count;
};
struct batt_m_util__stack__T_cir_CheckJob_Stack {
    batt_mut_slice_m_cir_CheckJob data;
    int64_t count;
};
struct batt_m_cir_Printer {
    batt_slice_m_cir_Var vars;
    batt_mut_slice_text names;
    batt_mut_slice_m_cir_VarId in_scope;
    int64_t scope_len;
    batt_m_util__text_hash_map__V_i64_TextHashMap *name_ids;
    batt_mut_slice_i64 name_counts;
    bool emit_lines;
    bool is_guarded;
};
struct batt_m_cir_ItemsStyle {
    batt_text ctype;
    int64_t max;
};
struct batt_m_cir_OpenLiteral {
    batt_m_util__strbuf_StrBuf *outer;
    batt_mut_slice_text items;
};
struct batt_m_cir_StmtJob {
    batt_m_cir_Stmt s;
    batt_text ind;
};
typedef enum batt_m_cir_Piece_tag : int32_t {
    batt_m_cir_Piece_tag_Code = 0,
    batt_m_cir_Piece_tag_Whole = 1,
    batt_m_cir_Piece_tag_Operand = 2,
    batt_m_cir_Piece_tag_Bare = 3,
    batt_m_cir_Piece_tag_EndItem = 4,
    batt_m_cir_Piece_tag_EndLiteral = 5,
} batt_m_cir_Piece_tag;
struct batt_m_cir_Piece {
    batt_m_cir_Piece_tag tag;
    union {
        batt_text Code;
        batt_m_cir_Expr Whole;
        batt_m_cir_Expr Operand;
        batt_m_cir_Expr Bare;
        batt_m_cir_ItemsStyle EndLiteral;
    } data;
};
typedef enum batt_m_cir_Job_tag : int32_t {
    batt_m_cir_Job_tag_Stmt = 0,
    batt_m_cir_Job_tag_ElseIf = 1,
    batt_m_cir_Job_tag_Line = 2,
    batt_m_cir_Job_tag_EndScope = 3,
    batt_m_cir_Job_tag_EndGuard = 4,
} batt_m_cir_Job_tag;
struct batt_m_cir_Job {
    batt_m_cir_Job_tag tag;
    union {
        batt_m_cir_StmtJob Stmt;
        batt_m_cir_StmtJob ElseIf;
        batt_text Line;
        int64_t EndScope;
    } data;
};
struct batt_m_cir_Checker {
    batt_slice_m_cir_Var vars;
    batt_mut_slice_bool is_seen;
    batt_mut_slice_m_cir_VarId in_scope;
    int64_t scope_len;
    batt_mut_slice_bool used;
    batt_mut_slice_bool used_unguarded;
    bool is_guarded;
    batt_m_cir_LoopId loop;
    bool in_switch;
    batt_text problem;
};
struct batt_m_cir_Around {
    batt_m_cir_LoopId loop;
    bool in_switch;
};
typedef enum batt_m_cir_CheckJob_tag : int32_t {
    batt_m_cir_CheckJob_tag_Stmt = 0,
    batt_m_cir_CheckJob_tag_EndScope = 1,
    batt_m_cir_CheckJob_tag_EndLoop = 2,
    batt_m_cir_CheckJob_tag_EndSwitch = 3,
    batt_m_cir_CheckJob_tag_EndGuard = 4,
} batt_m_cir_CheckJob_tag;
struct batt_m_cir_CheckJob {
    batt_m_cir_CheckJob_tag tag;
    union {
        batt_m_cir_Stmt Stmt;
        int64_t EndScope;
        batt_m_cir_Around EndLoop;
        bool EndSwitch;
    } data;
};
BATT_DEFINE_OPT(m_util__stack__T_cir_Job_Stack, batt_m_util__stack__T_cir_Job_Stack)
BATT_DEFINE_OPT(m_util__stack__T_cir_OpenLiteral_Stack, batt_m_util__stack__T_cir_OpenLiteral_Stack)
BATT_DEFINE_OPT(m_util__stack__T_cir_Piece_Stack, batt_m_util__stack__T_cir_Piece_Stack)
BATT_DEFINE_OPT(m_util__stack__T_cir_CheckJob_Stack, batt_m_util__stack__T_cir_CheckJob_Stack)
BATT_DEFINE_OPT(m_cir_Printer, batt_m_cir_Printer)
BATT_DEFINE_OPT(m_cir_ItemsStyle, batt_m_cir_ItemsStyle)
BATT_DEFINE_OPT(m_cir_OpenLiteral, batt_m_cir_OpenLiteral)
BATT_DEFINE_OPT(m_cir_StmtJob, batt_m_cir_StmtJob)
BATT_DEFINE_OPT(m_cir_Piece, batt_m_cir_Piece)
BATT_DEFINE_OPT(m_cir_Job, batt_m_cir_Job)
BATT_DEFINE_OPT(m_cir_Checker, batt_m_cir_Checker)
BATT_DEFINE_OPT(m_cir_Around, batt_m_cir_Around)
BATT_DEFINE_OPT(m_cir_CheckJob, batt_m_cir_CheckJob)

BATT_DEFINE_NEW_SLICE_CAP(m_cir_Job, batt_m_cir_Job)
BATT_DEFINE_MUT_SLICE_SET(m_cir_Job, batt_m_cir_Job)
BATT_DEFINE_MUT_SLICE_PUSH(m_cir_Job, batt_m_cir_Job)
BATT_DEFINE_MUT_SLICE_GET(m_cir_Job, batt_m_cir_Job)
BATT_DEFINE_NEW_SLICE_CAP(m_cir_OpenLiteral, batt_m_cir_OpenLiteral)
BATT_DEFINE_MUT_SLICE_SET(m_cir_OpenLiteral, batt_m_cir_OpenLiteral)
BATT_DEFINE_MUT_SLICE_PUSH(m_cir_OpenLiteral, batt_m_cir_OpenLiteral)
BATT_DEFINE_MUT_SLICE_GET(m_cir_OpenLiteral, batt_m_cir_OpenLiteral)
BATT_DEFINE_NEW_SLICE_CAP(m_cir_Piece, batt_m_cir_Piece)
BATT_DEFINE_MUT_SLICE_SET(m_cir_Piece, batt_m_cir_Piece)
BATT_DEFINE_MUT_SLICE_PUSH(m_cir_Piece, batt_m_cir_Piece)
BATT_DEFINE_MUT_SLICE_GET(m_cir_Piece, batt_m_cir_Piece)
BATT_DEFINE_NEW_SLICE_CAP(m_cir_CheckJob, batt_m_cir_CheckJob)
BATT_DEFINE_MUT_SLICE_SET(m_cir_CheckJob, batt_m_cir_CheckJob)
BATT_DEFINE_MUT_SLICE_PUSH(m_cir_CheckJob, batt_m_cir_CheckJob)
BATT_DEFINE_MUT_SLICE_GET(m_cir_CheckJob, batt_m_cir_CheckJob)
BATT_DEFINE_NEW_SLICE_COPY(m_cir_Piece, batt_m_cir_Piece)
BATT_DEFINE_SLICE_AS_RO(m_cir_Piece, batt_m_cir_Piece)
BATT_DEFINE_SLICE_GET(m_cir_Piece, batt_m_cir_Piece)

extern batt_m_util__stack__T_cir_Job_Stack batt_m_util__stack__T_cir_Job_make(batt_arena *arena);
extern void batt_m_util__stack__T_cir_Job_Stack_push(batt_arena *arena, batt_m_util__stack__T_cir_Job_Stack *self, batt_m_cir_Job v);
extern batt_opt_m_cir_Job batt_m_util__stack__T_cir_Job_Stack_pop(batt_arena *arena, batt_m_util__stack__T_cir_Job_Stack *self);
extern batt_m_util__stack__T_cir_OpenLiteral_Stack batt_m_util__stack__T_cir_OpenLiteral_make(batt_arena *arena);
extern void batt_m_util__stack__T_cir_OpenLiteral_Stack_push(batt_arena *arena, batt_m_util__stack__T_cir_OpenLiteral_Stack *self, batt_m_cir_OpenLiteral v);
extern batt_opt_m_cir_OpenLiteral batt_m_util__stack__T_cir_OpenLiteral_Stack_pop(batt_arena *arena, batt_m_util__stack__T_cir_OpenLiteral_Stack *self);
extern batt_m_util__stack__T_cir_Piece_Stack batt_m_util__stack__T_cir_Piece_make(batt_arena *arena);
extern void batt_m_util__stack__T_cir_Piece_Stack_push(batt_arena *arena, batt_m_util__stack__T_cir_Piece_Stack *self, batt_m_cir_Piece v);
extern batt_opt_m_cir_Piece batt_m_util__stack__T_cir_Piece_Stack_pop(batt_arena *arena, batt_m_util__stack__T_cir_Piece_Stack *self);
extern batt_m_util__stack__T_cir_CheckJob_Stack batt_m_util__stack__T_cir_CheckJob_make(batt_arena *arena);
extern void batt_m_util__stack__T_cir_CheckJob_Stack_push(batt_arena *arena, batt_m_util__stack__T_cir_CheckJob_Stack *self, batt_m_cir_CheckJob v);
extern batt_opt_m_cir_CheckJob batt_m_util__stack__T_cir_CheckJob_Stack_pop(batt_arena *arena, batt_m_util__stack__T_cir_CheckJob_Stack *self);
static int64_t batt_m_cir_Timing_rank(batt_arena *arena, const batt_m_cir_Timing *self);
static batt_m_cir_Timing batt_m_cir_fn_all_timing(batt_arena *arena, batt_slice_m_cir_Expr xs);
static batt_m_cir_Printer * batt_m_cir_fn_make_printer(batt_arena *arena, batt_slice_m_cir_Var vars, bool emit_lines);
static batt_text batt_m_cir_Printer_declare(batt_arena *arena, batt_m_cir_Printer *self, batt_m_cir_VarId id);
static int64_t batt_m_cir_Printer_count(batt_arena *arena, const batt_m_cir_Printer *self, batt_text name);
static void batt_m_cir_Printer_add_count(batt_arena *arena, batt_m_cir_Printer *self, batt_text name, int64_t n);
static void batt_m_cir_Printer_end_scope(batt_arena *arena, batt_m_cir_Printer *self, int64_t scope_len);
static bool batt_m_cir_Printer_wraps(batt_arena *arena, const batt_m_cir_Printer *self);
static batt_text batt_m_cir_fn_prefix_text(batt_arena *arena, batt_m_cir_PrefixOp op);
static bool batt_m_cir_fn_is_prefix(batt_arena *arena, batt_m_cir_Expr x);
static void batt_m_cir_Printer_push_expr(batt_arena *arena, const batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *b, batt_m_cir_Expr x, batt_text ind);
static void batt_m_cir_Printer_push_bare(batt_arena *arena, const batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *b, batt_m_cir_Expr x, batt_text ind);
static void batt_m_cir_Printer_push_pieces(batt_arena *arena, const batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *to, batt_m_cir_Piece first, batt_text ind);
static int64_t batt_m_cir_fn_literal_len(batt_arena *arena, batt_m_cir_Expr x);
static void batt_m_cir_fn_push_all(batt_arena *arena, batt_m_util__stack__T_cir_Piece_Stack *left, batt_slice_m_cir_Piece pieces);
static void batt_m_cir_Printer_push_parts(batt_arena *arena, const batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__stack__T_cir_Piece_Stack *left, batt_m_cir_Expr x, batt_text ind);
static batt_text batt_m_cir_Printer_expr_text(batt_arena *arena, const batt_m_cir_Printer *self, batt_m_cir_Expr x, batt_text ind);
static batt_text batt_m_cir_Printer_text_lit(batt_arena *arena, const batt_m_cir_Printer *self, batt_text s, batt_text ind);
static void batt_m_cir_Printer_push_items(batt_arena *arena, const batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *b, batt_text ctype, batt_slice_text items, int64_t max, batt_text ind);
static bool batt_m_cir_fn_has_inner_newline(batt_arena *arena, batt_text s);
static int64_t batt_m_cir_fn_struct_lit_inline_max(batt_arena *arena);
static batt_text batt_m_cir_fn_indent_continuation(batt_arena *arena, batt_text code, batt_text extra);
static void batt_m_cir_fn_add_block(batt_arena *arena, batt_m_util__stack__T_cir_Job_Stack *left, int64_t scope_len, batt_m_cir_Block block, batt_text ind);
static void batt_m_cir_fn_add_stmts(batt_arena *arena, batt_m_util__stack__T_cir_Job_Stack *left, batt_m_cir_Block block, batt_text ind);
static void batt_m_cir_Printer_push_stmts(batt_arena *arena, batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *b, batt_m_cir_Block block, batt_text ind);
static void batt_m_cir_Printer_push_if(batt_arena *arena, const batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__stack__T_cir_Job_Stack *left, batt_m_cir_If s, batt_text ind);
static void batt_m_cir_Printer_push_switch(batt_arena *arena, const batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__stack__T_cir_Job_Stack *left, batt_m_cir_Switch s, batt_text ind);
static void batt_m_cir_Printer_push_for(batt_arena *arena, batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__stack__T_cir_Job_Stack *left, batt_m_cir_For s, batt_text ind);
static void batt_m_cir_Printer_push_stmt(batt_arena *arena, batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__stack__T_cir_Job_Stack *left, batt_m_cir_Stmt s, batt_text ind);
static batt_slice_text batt_m_cir_Printer_declare_params(batt_arena *arena, batt_m_cir_Printer *self, batt_m_cir_Fun f);
static batt_m_cir_Checker * batt_m_cir_fn_make_checker(batt_arena *arena, batt_slice_m_cir_Var vars);
static void batt_m_cir_Checker_fail(batt_arena *arena, batt_m_cir_Checker *self, batt_text what);
static void batt_m_cir_Checker_declare(batt_arena *arena, batt_m_cir_Checker *self, batt_m_cir_VarId id);
static void batt_m_cir_Checker_check_expr(batt_arena *arena, batt_m_cir_Checker *self, batt_m_cir_Expr x);
static void batt_m_cir_Checker_add_block(batt_arena *arena, const batt_m_cir_Checker *self, batt_m_util__stack__T_cir_CheckJob_Stack *left, batt_m_cir_Block block);
static void batt_m_cir_Checker_add_loop(batt_arena *arena, batt_m_cir_Checker *self, batt_m_util__stack__T_cir_CheckJob_Stack *left, batt_m_cir_LoopId id, batt_m_cir_Block body);
static void batt_m_cir_Checker_check_block(batt_arena *arena, batt_m_cir_Checker *self, batt_m_cir_Block block);
static void batt_m_cir_Checker_check_stmt(batt_arena *arena, batt_m_cir_Checker *self, batt_m_util__stack__T_cir_CheckJob_Stack *left, batt_m_cir_Stmt s);
static bool batt_m_cir_fn_is_if(batt_arena *arena, batt_m_cir_Stmt s);

static inline batt_m_cir_Expr *_batt_new_m_cir_Expr(batt_arena *arena, batt_m_cir_Expr val) {
    batt_m_cir_Expr *p = BATT_ARENA_NEW(arena, batt_m_cir_Expr);
    *p = val;
    return p;
}

static inline batt_m_util__text_hash_map__V_i64_TextHashMap *_batt_new_m_util__text_hash_map__V_i64_TextHashMap(batt_arena *arena, batt_m_util__text_hash_map__V_i64_TextHashMap val) {
    batt_m_util__text_hash_map__V_i64_TextHashMap *p = BATT_ARENA_NEW(arena, batt_m_util__text_hash_map__V_i64_TextHashMap);
    *p = val;
    return p;
}

static inline batt_m_cir_Printer *_batt_new_m_cir_Printer(batt_arena *arena, batt_m_cir_Printer val) {
    batt_m_cir_Printer *p = BATT_ARENA_NEW(arena, batt_m_cir_Printer);
    *p = val;
    return p;
}

static inline batt_m_util__stack__T_cir_Piece_Stack *_batt_new_m_util__stack__T_cir_Piece_Stack(batt_arena *arena, batt_m_util__stack__T_cir_Piece_Stack val) {
    batt_m_util__stack__T_cir_Piece_Stack *p = BATT_ARENA_NEW(arena, batt_m_util__stack__T_cir_Piece_Stack);
    *p = val;
    return p;
}

static inline batt_m_util__stack__T_cir_OpenLiteral_Stack *_batt_new_m_util__stack__T_cir_OpenLiteral_Stack(batt_arena *arena, batt_m_util__stack__T_cir_OpenLiteral_Stack val) {
    batt_m_util__stack__T_cir_OpenLiteral_Stack *p = BATT_ARENA_NEW(arena, batt_m_util__stack__T_cir_OpenLiteral_Stack);
    *p = val;
    return p;
}

static inline batt_m_util__stack__T_cir_Job_Stack *_batt_new_m_util__stack__T_cir_Job_Stack(batt_arena *arena, batt_m_util__stack__T_cir_Job_Stack val) {
    batt_m_util__stack__T_cir_Job_Stack *p = BATT_ARENA_NEW(arena, batt_m_util__stack__T_cir_Job_Stack);
    *p = val;
    return p;
}

static inline batt_m_cir_Checker *_batt_new_m_cir_Checker(batt_arena *arena, batt_m_cir_Checker val) {
    batt_m_cir_Checker *p = BATT_ARENA_NEW(arena, batt_m_cir_Checker);
    *p = val;
    return p;
}

static inline batt_m_util__stack__T_cir_Expr_Stack *_batt_new_m_util__stack__T_cir_Expr_Stack(batt_arena *arena, batt_m_util__stack__T_cir_Expr_Stack val) {
    batt_m_util__stack__T_cir_Expr_Stack *p = BATT_ARENA_NEW(arena, batt_m_util__stack__T_cir_Expr_Stack);
    *p = val;
    return p;
}

static inline batt_m_util__stack__T_cir_CheckJob_Stack *_batt_new_m_util__stack__T_cir_CheckJob_Stack(batt_arena *arena, batt_m_util__stack__T_cir_CheckJob_Stack val) {
    batt_m_util__stack__T_cir_CheckJob_Stack *p = BATT_ARENA_NEW(arena, batt_m_util__stack__T_cir_CheckJob_Stack);
    *p = val;
    return p;
}

static void _batt_keep_scan_m_cir_CheckResult(batt_arena *arena, batt_keep_plan *plan, batt_keep_map *map, batt_m_cir_CheckResult val);
static batt_m_cir_CheckResult _batt_keep_m_cir_CheckResult(const batt_keep_plan *plan, batt_keep_map *map, batt_m_cir_CheckResult val);
static void _batt_keep_scan_m_cir_Uses(batt_arena *arena, batt_keep_plan *plan, batt_keep_map *map, batt_m_cir_Uses val);
static batt_m_cir_Uses _batt_keep_m_cir_Uses(const batt_keep_plan *plan, batt_keep_map *map, batt_m_cir_Uses val);
static void _batt_keep_scan_slice_bool(batt_arena *arena, batt_keep_plan *plan, batt_keep_map *map, batt_slice_bool val);
static batt_slice_bool _batt_keep_slice_bool(const batt_keep_plan *plan, batt_keep_map *map, batt_slice_bool val);
static void _batt_keep_scan_slice_text(batt_arena *arena, batt_keep_plan *plan, batt_keep_map *map, batt_slice_text val);
static batt_slice_text _batt_keep_slice_text(const batt_keep_plan *plan, batt_keep_map *map, batt_slice_text val);

static void _batt_keep_scan_m_cir_CheckResult(batt_arena *arena, batt_keep_plan *plan, batt_keep_map *map, batt_m_cir_CheckResult val) {
    switch (val.tag) {
    case batt_m_cir_CheckResult_tag_Ok:
        _batt_keep_scan_m_cir_Uses(arena, plan, map, val.data.Ok);
        break;
    case batt_m_cir_CheckResult_tag_Err:
        batt_keep_note_text(arena, plan, val.data.Err);
        break;
    default: break;
    }
}

static batt_m_cir_CheckResult _batt_keep_m_cir_CheckResult(const batt_keep_plan *plan, batt_keep_map *map, batt_m_cir_CheckResult val) {
    switch (val.tag) {
    case batt_m_cir_CheckResult_tag_Ok:
        val.data.Ok = _batt_keep_m_cir_Uses(plan, map, val.data.Ok);
        break;
    case batt_m_cir_CheckResult_tag_Err:
        val.data.Err = batt_keep_text(plan, val.data.Err);
        break;
    default: break;
    }
    return val;
}

static void _batt_keep_scan_m_cir_Uses(batt_arena *arena, batt_keep_plan *plan, batt_keep_map *map, batt_m_cir_Uses val) {
    _batt_keep_scan_slice_bool(arena, plan, map, val.all);
    _batt_keep_scan_slice_bool(arena, plan, map, val.unguarded);
}

static batt_m_cir_Uses _batt_keep_m_cir_Uses(const batt_keep_plan *plan, batt_keep_map *map, batt_m_cir_Uses val) {
    val.all = _batt_keep_slice_bool(plan, map, val.all);
    val.unguarded = _batt_keep_slice_bool(plan, map, val.unguarded);
    return val;
}

static void _batt_keep_scan_slice_bool(batt_arena *arena, batt_keep_plan *plan, batt_keep_map *, batt_slice_bool val) {
    if (!batt_arena_in_active_lane(arena, val)) { return; }
    batt_keep_note(arena, plan, val, sizeof(batt_slice_hdr_bool), alignof(batt_slice_hdr_bool));
    if (val->cap == 0 || !batt_arena_in_active_lane(arena, val->ptr)) { return; }
    batt_keep_note_bytes(arena, plan, val->ptr, val->len * sizeof(bool), val->cap * sizeof(bool), alignof(bool));
}

static batt_slice_bool _batt_keep_slice_bool(const batt_keep_plan *plan, batt_keep_map *, batt_slice_bool val) {
    batt_slice_hdr_bool *h = (batt_slice_hdr_bool *)batt_keep_addr(plan, val);
    if (h == nullptr) { return val; }
    if (val->cap == 0) {
        *h = (batt_slice_hdr_bool){ .ptr = nullptr, .len = 0, .cap = 0 };
        return h;
    }
    bool *p = (bool *)batt_keep_addr(plan, val->ptr);
    *h = (batt_slice_hdr_bool){ .ptr = p == nullptr ? val->ptr : p, .len = val->len, .cap = val->cap };
    return h;
}

static void _batt_keep_scan_slice_text(batt_arena *arena, batt_keep_plan *plan, batt_keep_map *map, batt_slice_text val) {
    if (!batt_arena_in_active_lane(arena, val)) { return; }
    if (!batt_keep_scan_once(arena, map, val, 0)) { return; }
    batt_keep_note(arena, plan, val, sizeof(batt_slice_hdr_text), alignof(batt_slice_hdr_text));
    if (val->cap == 0 || !batt_arena_in_active_lane(arena, val->ptr)) { return; }
    batt_keep_note(arena, plan, val->ptr, val->cap * sizeof(batt_text), alignof(batt_text));
    if (!batt_keep_scan_once(arena, map, val->ptr, batt_keep_elems_tag(3, val->len))) { return; }
    for (size_t i = 0; i < val->len; i++) {
        batt_keep_note_text(arena, plan, val->ptr[i]);
    }
}

static batt_slice_text _batt_keep_slice_text(const batt_keep_plan *plan, batt_keep_map *map, batt_slice_text val) {
    batt_slice_hdr_text *h = (batt_slice_hdr_text *)batt_keep_addr(plan, val);
    if (h == nullptr) { return val; }
    if (!batt_keep_write_once(map, val, 0)) { return h; }
    if (val->cap == 0) {
        *h = (batt_slice_hdr_text){ .ptr = nullptr, .len = 0, .cap = 0 };
        return h;
    }
    batt_text *p = (batt_text *)batt_keep_addr(plan, val->ptr);
    *h = (batt_slice_hdr_text){ .ptr = p == nullptr ? val->ptr : p, .len = val->len, .cap = val->cap };
    if (p == nullptr || !batt_keep_write_once(map, val->ptr, batt_keep_elems_tag(3, val->len))) { return h; }
    for (size_t i = 0; i < val->len; i++) {
        p[i] = batt_keep_text(plan, val->ptr[i]);
    }
    return h;
}

static batt_m_cir_CheckResult _batt_keep_root_m_cir_CheckResult(batt_arena *arena, batt_m_cir_CheckResult val) {
    batt_keep_plan plan = {0};
    batt_keep_map map = {0};
    _batt_keep_scan_m_cir_CheckResult(arena, &plan, &map, val);
    batt_keep_place(arena, &plan);
    return _batt_keep_m_cir_CheckResult(&plan, &map, val);
}

static batt_slice_text _batt_keep_root_slice_text(batt_arena *arena, batt_slice_text val) {
    batt_keep_plan plan = {0};
    batt_keep_map map = {0};
    _batt_keep_scan_slice_text(arena, &plan, &map, val);
    batt_keep_place(arena, &plan);
    return _batt_keep_slice_text(&plan, &map, val);
}

#ifdef BATT_NO_CONTRACTS
static inline batt_text _batt_call_fn_batt_m_cir_Printer_declare(batt_arena *arena, batt_m_cir_Printer *self, batt_m_cir_VarId id, const char *, int) {
    return batt_m_cir_Printer_declare(arena, self, id);
}
#else
static inline batt_text _batt_call_fn_batt_m_cir_Printer_declare(batt_arena *arena, batt_m_cir_Printer *self, batt_m_cir_VarId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((((id.index >= INT64_C(0)) && (id.index < (int64_t)(*(&self->vars))->len)) && (self->scope_len < (int64_t)(*(&self->in_scope))->len)), "requires failed: declare", _batt_file, _batt_line);
    return batt_m_cir_Printer_declare(arena, self, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_cir_Printer_end_scope(batt_arena *arena, batt_m_cir_Printer *self, int64_t scope_len, const char *, int) {
    batt_m_cir_Printer_end_scope(arena, self, scope_len);
}
#else
static inline void _batt_call_fn_batt_m_cir_Printer_end_scope(batt_arena *arena, batt_m_cir_Printer *self, int64_t scope_len, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((scope_len >= INT64_C(0)) && (scope_len <= self->scope_len)), "requires failed: end_scope", _batt_file, _batt_line);
    batt_m_cir_Printer_end_scope(arena, self, scope_len);
}
#endif

batt_m_util__stack__T_cir_Job_Stack batt_m_util__stack__T_cir_Job_make(batt_arena *arena) {
    return (batt_m_util__stack__T_cir_Job_Stack){
        .data = _batt_new_slice_cap_m_cir_Job(arena, INT64_C(16), __FILE__, __LINE__),
        .count = INT64_C(0),
    };
}

void batt_m_util__stack__T_cir_Job_Stack_push(batt_arena *arena, batt_m_util__stack__T_cir_Job_Stack *self, batt_m_cir_Job v) {
    if (self->count < (int64_t)(*(&self->data))->len) {
        _batt_mut_slice_set_m_cir_Job(self->data, self->count, v, __FILE__, __LINE__);
        self->count = batt_add_i64(self->count, INT64_C(1));
        return;
    }
    if ((int64_t)(*(&self->data))->len == (int64_t)(*(&self->data))->cap) {
        batt_mut_slice_m_cir_Job next = _batt_new_slice_cap_m_cir_Job(arena, batt_mul_i64((int64_t)(*(&self->data))->cap, INT64_C(2)), __FILE__, __LINE__);
        {
            batt_mut_slice_m_cir_Job _batt_it_0 = self->data;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_cir_Job x = _batt_it_0->ptr[_batt_i_0];
                _batt_mut_slice_push_m_cir_Job(next, x, __FILE__, __LINE__);
            }
        }
        self->data = next;
    }
    _batt_mut_slice_push_m_cir_Job(*(&self->data), v, __FILE__, __LINE__);
    self->count = batt_add_i64(self->count, INT64_C(1));
}

batt_opt_m_cir_Job batt_m_util__stack__T_cir_Job_Stack_pop(batt_arena *, batt_m_util__stack__T_cir_Job_Stack *self) {
    if (self->count == INT64_C(0)) {
        return (batt_opt_m_cir_Job){ .ok = false };
    }
    self->count = batt_sub_i64(self->count, INT64_C(1));
    return (batt_opt_m_cir_Job){ .ok = true, .value = _batt_mut_slice_get_m_cir_Job(self->data, self->count, __FILE__, __LINE__) };
}

batt_m_util__stack__T_cir_OpenLiteral_Stack batt_m_util__stack__T_cir_OpenLiteral_make(batt_arena *arena) {
    return (batt_m_util__stack__T_cir_OpenLiteral_Stack){
        .data = _batt_new_slice_cap_m_cir_OpenLiteral(arena, INT64_C(16), __FILE__, __LINE__),
        .count = INT64_C(0),
    };
}

void batt_m_util__stack__T_cir_OpenLiteral_Stack_push(batt_arena *arena, batt_m_util__stack__T_cir_OpenLiteral_Stack *self, batt_m_cir_OpenLiteral v) {
    if (self->count < (int64_t)(*(&self->data))->len) {
        _batt_mut_slice_set_m_cir_OpenLiteral(self->data, self->count, v, __FILE__, __LINE__);
        self->count = batt_add_i64(self->count, INT64_C(1));
        return;
    }
    if ((int64_t)(*(&self->data))->len == (int64_t)(*(&self->data))->cap) {
        batt_mut_slice_m_cir_OpenLiteral next = _batt_new_slice_cap_m_cir_OpenLiteral(arena, batt_mul_i64((int64_t)(*(&self->data))->cap, INT64_C(2)), __FILE__, __LINE__);
        {
            batt_mut_slice_m_cir_OpenLiteral _batt_it_0 = self->data;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_cir_OpenLiteral x = _batt_it_0->ptr[_batt_i_0];
                _batt_mut_slice_push_m_cir_OpenLiteral(next, x, __FILE__, __LINE__);
            }
        }
        self->data = next;
    }
    _batt_mut_slice_push_m_cir_OpenLiteral(*(&self->data), v, __FILE__, __LINE__);
    self->count = batt_add_i64(self->count, INT64_C(1));
}

batt_opt_m_cir_OpenLiteral batt_m_util__stack__T_cir_OpenLiteral_Stack_pop(batt_arena *, batt_m_util__stack__T_cir_OpenLiteral_Stack *self) {
    if (self->count == INT64_C(0)) {
        return (batt_opt_m_cir_OpenLiteral){ .ok = false };
    }
    self->count = batt_sub_i64(self->count, INT64_C(1));
    return (batt_opt_m_cir_OpenLiteral){ .ok = true, .value = _batt_mut_slice_get_m_cir_OpenLiteral(self->data, self->count, __FILE__, __LINE__) };
}

batt_m_util__stack__T_cir_Piece_Stack batt_m_util__stack__T_cir_Piece_make(batt_arena *arena) {
    return (batt_m_util__stack__T_cir_Piece_Stack){
        .data = _batt_new_slice_cap_m_cir_Piece(arena, INT64_C(16), __FILE__, __LINE__),
        .count = INT64_C(0),
    };
}

void batt_m_util__stack__T_cir_Piece_Stack_push(batt_arena *arena, batt_m_util__stack__T_cir_Piece_Stack *self, batt_m_cir_Piece v) {
    if (self->count < (int64_t)(*(&self->data))->len) {
        _batt_mut_slice_set_m_cir_Piece(self->data, self->count, v, __FILE__, __LINE__);
        self->count = batt_add_i64(self->count, INT64_C(1));
        return;
    }
    if ((int64_t)(*(&self->data))->len == (int64_t)(*(&self->data))->cap) {
        batt_mut_slice_m_cir_Piece next = _batt_new_slice_cap_m_cir_Piece(arena, batt_mul_i64((int64_t)(*(&self->data))->cap, INT64_C(2)), __FILE__, __LINE__);
        {
            batt_mut_slice_m_cir_Piece _batt_it_0 = self->data;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_cir_Piece x = _batt_it_0->ptr[_batt_i_0];
                _batt_mut_slice_push_m_cir_Piece(next, x, __FILE__, __LINE__);
            }
        }
        self->data = next;
    }
    _batt_mut_slice_push_m_cir_Piece(*(&self->data), v, __FILE__, __LINE__);
    self->count = batt_add_i64(self->count, INT64_C(1));
}

batt_opt_m_cir_Piece batt_m_util__stack__T_cir_Piece_Stack_pop(batt_arena *, batt_m_util__stack__T_cir_Piece_Stack *self) {
    if (self->count == INT64_C(0)) {
        return (batt_opt_m_cir_Piece){ .ok = false };
    }
    self->count = batt_sub_i64(self->count, INT64_C(1));
    return (batt_opt_m_cir_Piece){ .ok = true, .value = _batt_mut_slice_get_m_cir_Piece(self->data, self->count, __FILE__, __LINE__) };
}

batt_m_util__stack__T_cir_CheckJob_Stack batt_m_util__stack__T_cir_CheckJob_make(batt_arena *arena) {
    return (batt_m_util__stack__T_cir_CheckJob_Stack){
        .data = _batt_new_slice_cap_m_cir_CheckJob(arena, INT64_C(16), __FILE__, __LINE__),
        .count = INT64_C(0),
    };
}

void batt_m_util__stack__T_cir_CheckJob_Stack_push(batt_arena *arena, batt_m_util__stack__T_cir_CheckJob_Stack *self, batt_m_cir_CheckJob v) {
    if (self->count < (int64_t)(*(&self->data))->len) {
        _batt_mut_slice_set_m_cir_CheckJob(self->data, self->count, v, __FILE__, __LINE__);
        self->count = batt_add_i64(self->count, INT64_C(1));
        return;
    }
    if ((int64_t)(*(&self->data))->len == (int64_t)(*(&self->data))->cap) {
        batt_mut_slice_m_cir_CheckJob next = _batt_new_slice_cap_m_cir_CheckJob(arena, batt_mul_i64((int64_t)(*(&self->data))->cap, INT64_C(2)), __FILE__, __LINE__);
        {
            batt_mut_slice_m_cir_CheckJob _batt_it_0 = self->data;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_cir_CheckJob x = _batt_it_0->ptr[_batt_i_0];
                _batt_mut_slice_push_m_cir_CheckJob(next, x, __FILE__, __LINE__);
            }
        }
        self->data = next;
    }
    _batt_mut_slice_push_m_cir_CheckJob(*(&self->data), v, __FILE__, __LINE__);
    self->count = batt_add_i64(self->count, INT64_C(1));
}

batt_opt_m_cir_CheckJob batt_m_util__stack__T_cir_CheckJob_Stack_pop(batt_arena *, batt_m_util__stack__T_cir_CheckJob_Stack *self) {
    if (self->count == INT64_C(0)) {
        return (batt_opt_m_cir_CheckJob){ .ok = false };
    }
    self->count = batt_sub_i64(self->count, INT64_C(1));
    return (batt_opt_m_cir_CheckJob){ .ok = true, .value = _batt_mut_slice_get_m_cir_CheckJob(self->data, self->count, __FILE__, __LINE__) };
}

batt_m_util__stack__T_cir_Expr_Stack batt_m_util__stack__T_cir_Expr_make(batt_arena *arena) {
    return (batt_m_util__stack__T_cir_Expr_Stack){
        .data = _batt_new_slice_cap_m_cir_Expr(arena, INT64_C(16), __FILE__, __LINE__),
        .count = INT64_C(0),
    };
}

void batt_m_util__stack__T_cir_Expr_Stack_push(batt_arena *arena, batt_m_util__stack__T_cir_Expr_Stack *self, batt_m_cir_Expr v) {
    if (self->count < (int64_t)(*(&self->data))->len) {
        _batt_mut_slice_set_m_cir_Expr(self->data, self->count, v, __FILE__, __LINE__);
        self->count = batt_add_i64(self->count, INT64_C(1));
        return;
    }
    if ((int64_t)(*(&self->data))->len == (int64_t)(*(&self->data))->cap) {
        batt_mut_slice_m_cir_Expr next = _batt_new_slice_cap_m_cir_Expr(arena, batt_mul_i64((int64_t)(*(&self->data))->cap, INT64_C(2)), __FILE__, __LINE__);
        {
            batt_mut_slice_m_cir_Expr _batt_it_0 = self->data;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_cir_Expr x = _batt_it_0->ptr[_batt_i_0];
                _batt_mut_slice_push_m_cir_Expr(next, x, __FILE__, __LINE__);
            }
        }
        self->data = next;
    }
    _batt_mut_slice_push_m_cir_Expr(*(&self->data), v, __FILE__, __LINE__);
    self->count = batt_add_i64(self->count, INT64_C(1));
}

batt_opt_m_cir_Expr batt_m_util__stack__T_cir_Expr_Stack_pop(batt_arena *, batt_m_util__stack__T_cir_Expr_Stack *self) {
    if (self->count == INT64_C(0)) {
        return (batt_opt_m_cir_Expr){ .ok = false };
    }
    self->count = batt_sub_i64(self->count, INT64_C(1));
    return (batt_opt_m_cir_Expr){ .ok = true, .value = _batt_mut_slice_get_m_cir_Expr(self->data, self->count, __FILE__, __LINE__) };
}

bool batt_m_cir_VarId_is_none(batt_arena *, const batt_m_cir_VarId *self) {
    return (self->index < INT64_C(0));
}

batt_m_cir_VarId batt_m_cir_no_var(batt_arena *) {
    return (batt_m_cir_VarId){ .index = batt_neg_i64(INT64_C(1)) };
}

batt_m_cir_Timing batt_m_cir_later(batt_arena *arena, batt_m_cir_Timing a, batt_m_cir_Timing b) {
    if (batt_m_cir_Timing_rank(arena, &a) > batt_m_cir_Timing_rank(arena, &b)) {
        return a;
    }
    return b;
}

bool batt_m_cir_order_matters(batt_arena *, batt_m_cir_Timing first, batt_m_cir_Timing second) {
    if ((first == batt_m_cir_Timing_Fixed) || (second == batt_m_cir_Timing_Fixed)) {
        return false;
    }
    if ((first == batt_m_cir_Timing_Changes) || (second == batt_m_cir_Timing_Changes)) {
        return true;
    }
    return ((first == batt_m_cir_Timing_Runs) && (second == batt_m_cir_Timing_Runs));
}

batt_m_cir_Expr batt_m_cir_named(batt_arena *, batt_text name) {
    return (batt_m_cir_Expr){
        .node = (batt_m_cir_Node){ .tag = batt_m_cir_Node_tag_Name, .data = { .Name = name } },
        .timing = batt_m_cir_Timing_Fixed,
    };
}

batt_m_cir_Expr batt_m_cir_text_of(batt_arena *, batt_text s) {
    return (batt_m_cir_Expr){
        .node = (batt_m_cir_Node){ .tag = batt_m_cir_Node_tag_Text, .data = { .Text = s } },
        .timing = batt_m_cir_Timing_Fixed,
    };
}

batt_m_cir_Expr batt_m_cir_call(batt_arena *arena, batt_text name, batt_slice_m_cir_Expr args) {
    return (batt_m_cir_Expr){
        .node = (batt_m_cir_Node){
            .tag = batt_m_cir_Node_tag_Call,
            .data = {
                .Call = (batt_m_cir_Call){
                    .callee = _batt_new_m_cir_Expr(arena, batt_m_cir_named(arena, name)),
                    .args = args,
                    .has_place = false,
                },
            },
        },
        .timing = batt_m_cir_later(arena, batt_m_cir_fn_all_timing(arena, args), batt_m_cir_Timing_Reads),
    };
}

batt_m_cir_Expr batt_m_cir_checked_call(batt_arena *arena, batt_text name, batt_slice_m_cir_Expr args) {
    return (batt_m_cir_Expr){
        .node = (batt_m_cir_Node){
            .tag = batt_m_cir_Node_tag_Call,
            .data = {
                .Call = (batt_m_cir_Call){
                    .callee = _batt_new_m_cir_Expr(arena, batt_m_cir_named(arena, name)),
                    .args = args,
                    .has_place = true,
                },
            },
        },
        .timing = batt_m_cir_later(arena, batt_m_cir_fn_all_timing(arena, args), batt_m_cir_Timing_Reads),
    };
}

batt_m_cir_Expr batt_m_cir_program_call(batt_arena *arena, batt_m_cir_Expr callee, batt_slice_m_cir_Expr args, bool has_place, bool changes) {
    batt_m_cir_Timing timing = batt_m_cir_later(arena, batt_m_cir_fn_all_timing(arena, args), batt_m_cir_Timing_Runs);
    if (changes) {
        timing = batt_m_cir_Timing_Changes;
    }
    return (batt_m_cir_Expr){
        .node = (batt_m_cir_Node){
            .tag = batt_m_cir_Node_tag_Call,
            .data = {
                .Call = (batt_m_cir_Call){
                    .callee = _batt_new_m_cir_Expr(arena, callee),
                    .args = args,
                    .has_place = has_place,
                },
            },
        },
        .timing = timing,
    };
}

batt_m_cir_Expr batt_m_cir_prefix(batt_arena *arena, batt_m_cir_PrefixOp op, batt_m_cir_Expr x) {
    batt_m_cir_Timing timing = x.timing;
    if (op == batt_m_cir_PrefixOp_Deref) {
        timing = batt_m_cir_later(arena, timing, batt_m_cir_Timing_Reads);
    }
    return (batt_m_cir_Expr){
        .node = (batt_m_cir_Node){ .tag = batt_m_cir_Node_tag_Prefix, .data = { .Prefix = (batt_m_cir_Prefix){ .op = op, .x = _batt_new_m_cir_Expr(arena, x) } } },
        .timing = timing,
    };
}

batt_m_cir_Expr batt_m_cir_next(batt_arena *arena, batt_m_cir_Expr x) {
    return batt_m_cir_prefix(arena, batt_m_cir_PrefixOp_Next, x);
}

batt_m_cir_Expr batt_m_cir_infix(batt_arena *arena, batt_text op, batt_m_cir_Expr left, batt_m_cir_Expr right) {
    return (batt_m_cir_Expr){
        .node = (batt_m_cir_Node){
            .tag = batt_m_cir_Node_tag_Infix,
            .data = {
                .Infix = (batt_m_cir_Infix){
                    .op = op,
                    .left = _batt_new_m_cir_Expr(arena, left),
                    .right = _batt_new_m_cir_Expr(arena, right),
                },
            },
        },
        .timing = batt_m_cir_later(arena, left.timing, right.timing),
    };
}

batt_m_cir_Expr batt_m_cir_choice(batt_arena *arena, batt_m_cir_Expr cond, batt_m_cir_Expr yes, batt_m_cir_Expr no) {
    return (batt_m_cir_Expr){
        .node = (batt_m_cir_Node){
            .tag = batt_m_cir_Node_tag_Choice,
            .data = {
                .Choice = (batt_m_cir_Choice){
                    .cond = _batt_new_m_cir_Expr(arena, cond),
                    .yes = _batt_new_m_cir_Expr(arena, yes),
                    .no = _batt_new_m_cir_Expr(arena, no),
                },
            },
        },
        .timing = batt_m_cir_later(arena, cond.timing, batt_m_cir_later(arena, yes.timing, no.timing)),
    };
}

batt_m_cir_Expr batt_m_cir_member(batt_arena *arena, batt_m_cir_Expr x, bool arrow, batt_text name) {
    batt_m_cir_Timing timing = x.timing;
    if (arrow) {
        timing = batt_m_cir_later(arena, timing, batt_m_cir_Timing_Reads);
    }
    return (batt_m_cir_Expr){
        .node = (batt_m_cir_Node){ .tag = batt_m_cir_Node_tag_Member, .data = { .Member = (batt_m_cir_Member){ .x = _batt_new_m_cir_Expr(arena, x), .arrow = arrow, .name = name } } },
        .timing = timing,
    };
}

batt_m_cir_Expr batt_m_cir_elem(batt_arena *arena, batt_m_cir_Expr x, batt_m_cir_Expr index) {
    return (batt_m_cir_Expr){
        .node = (batt_m_cir_Node){
            .tag = batt_m_cir_Node_tag_Elem,
            .data = {
                .Elem = (batt_m_cir_Elem){
                    .x = _batt_new_m_cir_Expr(arena, x),
                    .index = _batt_new_m_cir_Expr(arena, index),
                },
            },
        },
        .timing = batt_m_cir_later(arena, batt_m_cir_Timing_Reads, batt_m_cir_later(arena, x.timing, index.timing)),
    };
}

batt_m_cir_Expr batt_m_cir_addr(batt_arena *arena, batt_m_cir_Expr x) {
    batt_m_cir_Timing timing = x.timing;
    {
        batt_m_cir_Node _batt_m_0 = x.node;
        switch (_batt_m_0.tag) {
        case batt_m_cir_Node_tag_Var: {
            timing = batt_m_cir_Timing_Fixed;
            break;
        }
        case batt_m_cir_Node_tag_Member: {
            batt_m_cir_Member m = _batt_m_0.data.Member;
            if (m.arrow) {
                timing = m.x->timing;
            }
            break;
        }
        default: {
            break;
        }
        }
    }
    return (batt_m_cir_Expr){
        .node = (batt_m_cir_Node){ .tag = batt_m_cir_Node_tag_Prefix, .data = { .Prefix = (batt_m_cir_Prefix){ .op = batt_m_cir_PrefixOp_Addr, .x = _batt_new_m_cir_Expr(arena, x) } } },
        .timing = timing,
    };
}

batt_m_cir_Expr batt_m_cir_paren(batt_arena *arena, batt_m_cir_Expr x) {
    {
        batt_m_cir_Node _batt_m_0 = x.node;
        switch (_batt_m_0.tag) {
        case batt_m_cir_Node_tag_Paren:
        case batt_m_cir_Node_tag_Infix: {
            return x;
        }
        default: {
            return (batt_m_cir_Expr){
                .node = (batt_m_cir_Node){ .tag = batt_m_cir_Node_tag_Paren, .data = { .Paren = _batt_new_m_cir_Expr(arena, x) } },
                .timing = x.timing,
            };
        }
        }
    }
}

batt_m_cir_Expr batt_m_cir_struct_lit(batt_arena *arena, batt_text ctype, batt_slice_m_cir_Init inits, bool is_short) {
    batt_m_cir_Timing timing = batt_m_cir_Timing_Fixed;
    {
        batt_slice_m_cir_Init _batt_it_0 = inits;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_cir_Init i = _batt_it_0->ptr[_batt_i_0];
            timing = batt_m_cir_later(arena, timing, i.value.timing);
        }
    }
    return (batt_m_cir_Expr){
        .node = (batt_m_cir_Node){ .tag = batt_m_cir_Node_tag_StructLit, .data = { .StructLit = (batt_m_cir_StructLit){ .ctype = ctype, .inits = inits, .is_short = is_short } } },
        .timing = timing,
    };
}

batt_m_cir_Expr batt_m_cir_array_lit(batt_arena *arena, batt_text ctype, batt_slice_m_cir_Expr items) {
    return (batt_m_cir_Expr){
        .node = (batt_m_cir_Node){ .tag = batt_m_cir_Node_tag_ArrayLit, .data = { .ArrayLit = (batt_m_cir_ArrayLit){ .ctype = ctype, .items = items } } },
        .timing = batt_m_cir_fn_all_timing(arena, items),
    };
}

batt_m_cir_Expr batt_m_cir_fixed_var(batt_arena *, batt_m_cir_VarId id) {
    return (batt_m_cir_Expr){
        .node = (batt_m_cir_Node){ .tag = batt_m_cir_Node_tag_Var, .data = { .Var = id } },
        .timing = batt_m_cir_Timing_Fixed,
    };
}

batt_m_cir_Expr batt_m_cir_mut_var(batt_arena *, batt_m_cir_VarId id) {
    return (batt_m_cir_Expr){
        .node = (batt_m_cir_Node){ .tag = batt_m_cir_Node_tag_Var, .data = { .Var = id } },
        .timing = batt_m_cir_Timing_Reads,
    };
}

void batt_m_cir_push_line_directive(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, bool emit_lines, batt_text file, int64_t line) {
    if ((!emit_lines || batt_text_is_empty(file)) || (line <= INT64_C(0))) {
        return;
    }
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("#line "), batt_i64_to_text(arena, line), BATT_TEXT(" \"") }, 3));
    batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, file);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("\""));
}

batt_text batt_m_cir_fmt_decl(batt_arena *arena, batt_text ctype, batt_text name) {
    if (batt_text_is_empty(ctype) || (batt_text_byte(ctype, batt_sub_i64(batt_text_len(ctype), INT64_C(1))) != (uint8_t)42)) {
        return batt_text_join(arena, (const batt_text[]){ ctype, BATT_TEXT(" "), name }, 3);
    }
    return batt_text_join(arena, (const batt_text[]){ ctype, name }, 2);
}

bool batt_m_cir_uses_var(batt_arena *arena, batt_slice_m_cir_Stmt stmts, batt_m_cir_VarId id) {
    batt_arena_mark _batt_am = batt_arena_enter(arena);
    batt_m_cir_Checker *ck = batt_m_cir_fn_make_checker(arena, _batt_as_ro_slice_m_cir_Var(_batt_new_slice_fill_m_cir_Var(arena, (batt_m_cir_Var){ .name = BATT_TEXT(""), .ctype = BATT_TEXT("") }, batt_add_i64(id.index, INT64_C(1)), __FILE__, __LINE__)));
    batt_m_cir_Checker_check_block(arena, ck, (batt_m_cir_Block){ .stmts = stmts });
    {
        bool _batt_result = _batt_mut_slice_get_bool(ck->used, id.index, __FILE__, __LINE__);
        batt_arena_leave(arena, _batt_am);
        return _batt_result;
    }
}

batt_m_cir_CheckResult batt_m_cir_check(batt_arena *arena, batt_m_cir_Fun f) {
    batt_arena_mark _batt_am = batt_arena_enter(arena);
    batt_m_cir_Checker *ck = batt_m_cir_fn_make_checker(arena, f.vars);
    {
        batt_slice_m_cir_VarId _batt_it_0 = f.params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_cir_VarId id = _batt_it_0->ptr[_batt_i_0];
            batt_m_cir_Checker_declare(arena, ck, id);
        }
    }
    batt_m_cir_Checker_check_block(arena, ck, f.block);
    if (!batt_text_is_empty(*(&ck->problem))) {
        {
            batt_m_cir_CheckResult _batt_result = _batt_keep_root_m_cir_CheckResult(arena, (batt_m_cir_CheckResult){ .tag = batt_m_cir_CheckResult_tag_Err, .data = { .Err = ck->problem } });
            batt_arena_leave(arena, _batt_am);
            return _batt_result;
        }
    }
    {
        batt_m_cir_CheckResult _batt_result = _batt_keep_root_m_cir_CheckResult(arena, (batt_m_cir_CheckResult){
            .tag = batt_m_cir_CheckResult_tag_Ok,
            .data = {
                .Ok = (batt_m_cir_Uses){
                    .all = _batt_as_ro_slice_bool(ck->used),
                    .unguarded = _batt_as_ro_slice_bool(ck->used_unguarded),
                },
            },
        });
        batt_arena_leave(arena, _batt_am);
        return _batt_result;
    }
}

batt_text batt_m_cir_write(batt_arena *arena, batt_m_cir_Fun f, bool emit_lines) {
    batt_arena_mark _batt_am = batt_arena_enter(arena);
    batt_m_cir_Printer *p = batt_m_cir_fn_make_printer(arena, f.vars, emit_lines);
    batt_m_cir_Printer_declare_params(arena, p, f);
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, INT64_C(512), __FILE__, __LINE__);
    batt_m_cir_Printer_push_stmts(arena, p, b, f.block, BATT_TEXT("    "));
    {
        batt_text _batt_result = batt_keep_root_text(arena, batt_m_util__strbuf_StrBuf_to_text(arena, b));
        batt_arena_leave(arena, _batt_am);
        return _batt_result;
    }
}

batt_slice_text batt_m_cir_param_names(batt_arena *arena, batt_m_cir_Fun f) {
    batt_arena_mark _batt_am = batt_arena_enter(arena);
    {
        batt_slice_text _batt_result = _batt_keep_root_slice_text(arena, batt_m_cir_Printer_declare_params(arena, batt_m_cir_fn_make_printer(arena, f.vars, false), f));
        batt_arena_leave(arena, _batt_am);
        return _batt_result;
    }
}

static int64_t batt_m_cir_Timing_rank(batt_arena *, const batt_m_cir_Timing *self) {
    if (*self == batt_m_cir_Timing_Changes) {
        return INT64_C(3);
    }
    if (*self == batt_m_cir_Timing_Runs) {
        return INT64_C(2);
    }
    if (*self == batt_m_cir_Timing_Reads) {
        return INT64_C(1);
    }
    return INT64_C(0);
}

static batt_m_cir_Timing batt_m_cir_fn_all_timing(batt_arena *arena, batt_slice_m_cir_Expr xs) {
    batt_m_cir_Timing timing = batt_m_cir_Timing_Fixed;
    {
        batt_slice_m_cir_Expr _batt_it_0 = xs;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_cir_Expr x = _batt_it_0->ptr[_batt_i_0];
            timing = batt_m_cir_later(arena, timing, x.timing);
        }
    }
    return timing;
}

static batt_m_cir_Printer * batt_m_cir_fn_make_printer(batt_arena *arena, batt_slice_m_cir_Var vars, bool emit_lines) {
    return _batt_new_m_cir_Printer(arena, (batt_m_cir_Printer){
        .vars = vars,
        .names = _batt_new_slice_fill_text(arena, BATT_TEXT(""), (int64_t)vars->len, __FILE__, __LINE__),
        .in_scope = _batt_new_slice_fill_m_cir_VarId(arena, batt_m_cir_no_var(arena), (int64_t)vars->len, __FILE__, __LINE__),
        .scope_len = INT64_C(0),
        .name_ids = _batt_new_m_util__text_hash_map__V_i64_TextHashMap(arena, batt_m_util__text_hash_map__V_i64_make(arena)),
        .name_counts = _batt_new_slice_cap_i64(arena, (int64_t)vars->len, __FILE__, __LINE__),
        .emit_lines = emit_lines,
        .is_guarded = false,
    });
}

static batt_text batt_m_cir_Printer_declare(batt_arena *arena, batt_m_cir_Printer *self, batt_m_cir_VarId id) {
    batt_text name = _batt_slice_ptr_m_cir_Var(self->vars, id.index, __FILE__, __LINE__)->name;
    if (batt_m_cir_Printer_count(arena, self, name) > INT64_C(0)) {
        name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_l_"), batt_i64_to_text(arena, id.index), BATT_TEXT("_"), name }, 4);
    }
    batt_m_cir_Printer_add_count(arena, self, name, INT64_C(1));
    _batt_mut_slice_set_text(self->names, id.index, name, __FILE__, __LINE__);
    _batt_mut_slice_set_m_cir_VarId(self->in_scope, self->scope_len, id, __FILE__, __LINE__);
    self->scope_len = batt_add_i64(self->scope_len, INT64_C(1));
    return name;
}

static int64_t batt_m_cir_Printer_count(batt_arena *arena, const batt_m_cir_Printer *self, batt_text name) {
    batt_opt_i64 _batt_m_0 = batt_m_util__text_hash_map__V_i64_TextHashMap_get(arena, self->name_ids, name);
    if (!_batt_m_0.ok) {
        return INT64_C(0);
    }
    int64_t i = _batt_m_0.value;
    return _batt_slice_get_i64(self->name_counts, i, __FILE__, __LINE__);
}

static void batt_m_cir_Printer_add_count(batt_arena *arena, batt_m_cir_Printer *self, batt_text name, int64_t n) {
    {
        batt_opt_i64 _batt_m_0 = batt_m_util__text_hash_map__V_i64_TextHashMap_get(arena, self->name_ids, name);
        if (_batt_m_0.ok) {
            int64_t i = _batt_m_0.value;
            _batt_mut_slice_set_i64(self->name_counts, i, batt_add_i64(_batt_mut_slice_get_i64(self->name_counts, i, __FILE__, __LINE__), n), __FILE__, __LINE__);
            return;
        }
    }
    batt_m_util__text_hash_map__V_i64_TextHashMap_insert(arena, self->name_ids, name, (int64_t)(*(&self->name_counts))->len);
    _batt_mut_slice_push_i64(*(&self->name_counts), n, __FILE__, __LINE__);
}

static void batt_m_cir_Printer_end_scope(batt_arena *arena, batt_m_cir_Printer *self, int64_t scope_len) {
    {
        batt_mut_slice_m_cir_VarId _batt_it_0 = _batt_mut_slice_sub_m_cir_VarId(arena, self->in_scope, scope_len, true, self->scope_len, __FILE__, __LINE__);
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_cir_VarId id = _batt_it_0->ptr[_batt_i_0];
            batt_m_cir_Printer_add_count(arena, self, _batt_mut_slice_get_text(self->names, id.index, __FILE__, __LINE__), batt_neg_i64(INT64_C(1)));
        }
    }
    self->scope_len = scope_len;
}

static bool batt_m_cir_Printer_wraps(batt_arena *, const batt_m_cir_Printer *self) {
    return !self->emit_lines;
}

static batt_text batt_m_cir_fn_prefix_text(batt_arena *, batt_m_cir_PrefixOp op) {
    {
        batt_m_cir_PrefixOp _batt_m_0 = op;
        switch (_batt_m_0) {
        case batt_m_cir_PrefixOp_Deref: {
            return BATT_TEXT("*");
        }
        case batt_m_cir_PrefixOp_Addr: {
            return BATT_TEXT("&");
        }
        case batt_m_cir_PrefixOp_Not: {
            return BATT_TEXT("!");
        }
        case batt_m_cir_PrefixOp_ToI64: {
            return BATT_TEXT("(int64_t)");
        }
        case batt_m_cir_PrefixOp_ToChars: {
            return BATT_TEXT("(const char *)");
        }
        case batt_m_cir_PrefixOp_Next: {
            return BATT_TEXT("");
        }
        }
    }
}

static bool batt_m_cir_fn_is_prefix(batt_arena *, batt_m_cir_Expr x) {
    {
        batt_m_cir_Node _batt_m_0 = x.node;
        if (_batt_m_0.tag == batt_m_cir_Node_tag_Prefix) {
            return true;
        }
    }
    return false;
}

static void batt_m_cir_Printer_push_expr(batt_arena *arena, const batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *b, batt_m_cir_Expr x, batt_text ind) {
    batt_m_cir_Printer_push_pieces(arena, self, b, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Whole, .data = { .Whole = x } }, ind);
}

static void batt_m_cir_Printer_push_bare(batt_arena *arena, const batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *b, batt_m_cir_Expr x, batt_text ind) {
    batt_m_cir_Printer_push_pieces(arena, self, b, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Bare, .data = { .Bare = x } }, ind);
}

static void batt_m_cir_Printer_push_pieces(batt_arena *arena, const batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *to, batt_m_cir_Piece first, batt_text ind) {
    batt_m_util__stack__T_cir_Piece_Stack *left = _batt_new_m_util__stack__T_cir_Piece_Stack(arena, batt_m_util__stack__T_cir_Piece_make(arena));
    batt_m_util__stack__T_cir_OpenLiteral_Stack *literals = _batt_new_m_util__stack__T_cir_OpenLiteral_Stack(arena, batt_m_util__stack__T_cir_OpenLiteral_make(arena));
    batt_m_util__strbuf_StrBuf *b = to;
    batt_m_util__stack__T_cir_Piece_Stack_push(arena, left, first);
    while (true) {
        batt_opt_m_cir_Piece _batt_m_0 = batt_m_util__stack__T_cir_Piece_Stack_pop(arena, left);
        if (!_batt_m_0.ok) {
            break;
        }
        batt_m_cir_Piece next = _batt_m_0.value;
        {
            batt_m_cir_Piece _batt_m_1 = next;
            if (_batt_m_1.tag == batt_m_cir_Piece_tag_Code) {
                batt_text s = _batt_m_1.data.Code;
                batt_m_util__strbuf_StrBuf_push_text(arena, b, s);
            } else if (_batt_m_1.tag == batt_m_cir_Piece_tag_Whole) {
                batt_m_cir_Expr x = _batt_m_1.data.Whole;
                int64_t n = batt_m_cir_fn_literal_len(arena, x);
                if (n > INT64_C(0)) {
                    batt_m_util__stack__T_cir_OpenLiteral_Stack_push(arena, literals, (batt_m_cir_OpenLiteral){ .outer = b, .items = _batt_new_slice_cap_text(arena, n, __FILE__, __LINE__) });
                    b = batt_m_util__strbuf_make(arena);
                }
                batt_m_cir_Printer_push_parts(arena, self, b, left, x, ind);
            } else if (_batt_m_1.tag == batt_m_cir_Piece_tag_Operand) {
                batt_m_cir_Expr x = _batt_m_1.data.Operand;
                if (batt_m_cir_fn_is_prefix(arena, x)) {
                    batt_m_cir_fn_push_all(arena, left, _batt_as_ro_slice_m_cir_Piece(_batt_new_slice_copy_m_cir_Piece(arena, (const batt_m_cir_Piece[]){ (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Code, .data = { .Code = BATT_TEXT("(") } }, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Whole, .data = { .Whole = x } }, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Code, .data = { .Code = BATT_TEXT(")") } } }, 3)));
                } else {
                    batt_m_util__stack__T_cir_Piece_Stack_push(arena, left, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Whole, .data = { .Whole = x } });
                }
            } else if (_batt_m_1.tag == batt_m_cir_Piece_tag_Bare) {
                batt_m_cir_Expr x = _batt_m_1.data.Bare;
                {
                    batt_m_cir_Node _batt_m_2 = x.node;
                    switch (_batt_m_2.tag) {
                    case batt_m_cir_Node_tag_Infix: {
                        batt_m_cir_Infix i = _batt_m_2.data.Infix;
                        batt_m_cir_fn_push_all(arena, left, _batt_as_ro_slice_m_cir_Piece(_batt_new_slice_copy_m_cir_Piece(arena, (const batt_m_cir_Piece[]){ (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Whole, .data = { .Whole = *i.left } }, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Code, .data = { .Code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" "), i.op, BATT_TEXT(" ") }, 3) } }, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Whole, .data = { .Whole = *i.right } } }, 3)));
                        break;
                    }
                    case batt_m_cir_Node_tag_Paren: {
                        const batt_m_cir_Expr *p = _batt_m_2.data.Paren;
                        batt_m_util__stack__T_cir_Piece_Stack_push(arena, left, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Whole, .data = { .Whole = *p } });
                        break;
                    }
                    default: {
                        batt_m_util__stack__T_cir_Piece_Stack_push(arena, left, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Whole, .data = { .Whole = x } });
                        break;
                    }
                    }
                }
            } else if (_batt_m_1.tag == batt_m_cir_Piece_tag_EndItem) {
                batt_opt_m_cir_OpenLiteral _batt_m_3 = batt_m_util__stack__T_cir_OpenLiteral_Stack_pop(arena, literals);
                if (!_batt_m_3.ok) {
                    break;
                }
                batt_m_cir_OpenLiteral l = _batt_m_3.value;
                _batt_mut_slice_push_text(l.items, batt_m_util__strbuf_StrBuf_to_text(arena, b), __FILE__, __LINE__);
                batt_m_util__stack__T_cir_OpenLiteral_Stack_push(arena, literals, l);
                b = batt_m_util__strbuf_make(arena);
            } else if (_batt_m_1.tag == batt_m_cir_Piece_tag_EndLiteral) {
                batt_m_cir_ItemsStyle style = _batt_m_1.data.EndLiteral;
                batt_opt_m_cir_OpenLiteral _batt_m_4 = batt_m_util__stack__T_cir_OpenLiteral_Stack_pop(arena, literals);
                if (!_batt_m_4.ok) {
                    break;
                }
                batt_m_cir_OpenLiteral l = _batt_m_4.value;
                b = l.outer;
                batt_m_cir_Printer_push_items(arena, self, b, style.ctype, _batt_as_ro_slice_text(l.items), style.max, ind);
            }
        }
    }
}

static int64_t batt_m_cir_fn_literal_len(batt_arena *, batt_m_cir_Expr x) {
    {
        batt_m_cir_Node _batt_m_0 = x.node;
        switch (_batt_m_0.tag) {
        case batt_m_cir_Node_tag_StructLit: {
            batt_m_cir_StructLit l = _batt_m_0.data.StructLit;
            return (int64_t)l.inits->len;
        }
        case batt_m_cir_Node_tag_ArrayLit: {
            batt_m_cir_ArrayLit l = _batt_m_0.data.ArrayLit;
            return (int64_t)l.items->len;
        }
        default: {
            return INT64_C(0);
        }
        }
    }
}

static void batt_m_cir_fn_push_all(batt_arena *arena, batt_m_util__stack__T_cir_Piece_Stack *left, batt_slice_m_cir_Piece pieces) {
    int64_t i = (int64_t)pieces->len;
    while (i > INT64_C(0)) {
        i = batt_sub_i64(i, INT64_C(1));
        batt_m_util__stack__T_cir_Piece_Stack_push(arena, left, _batt_slice_get_m_cir_Piece(pieces, i, __FILE__, __LINE__));
    }
}

static void batt_m_cir_Printer_push_parts(batt_arena *arena, const batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__stack__T_cir_Piece_Stack *left, batt_m_cir_Expr x, batt_text ind) {
    {
        batt_m_cir_Node _batt_m_0 = x.node;
        switch (_batt_m_0.tag) {
        case batt_m_cir_Node_tag_Var: {
            batt_m_cir_VarId id = _batt_m_0.data.Var;
            batt_m_util__strbuf_StrBuf_push_text(arena, b, _batt_slice_get_text(self->names, id.index, __FILE__, __LINE__));
            break;
        }
        case batt_m_cir_Node_tag_Name: {
            batt_text s = _batt_m_0.data.Name;
            batt_m_util__strbuf_StrBuf_push_text(arena, b, s);
            break;
        }
        case batt_m_cir_Node_tag_Text: {
            batt_text s = _batt_m_0.data.Text;
            batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_cir_Printer_text_lit(arena, self, s, ind));
            break;
        }
        case batt_m_cir_Node_tag_Chars: {
            batt_text s = _batt_m_0.data.Chars;
            batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)34);
            batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, s);
            batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)34);
            break;
        }
        case batt_m_cir_Node_tag_Call: {
            batt_m_cir_Call c = _batt_m_0.data.Call;
            batt_mut_slice_m_cir_Piece parts = _batt_new_slice_cap_m_cir_Piece(arena, batt_add_i64(batt_mul_i64((int64_t)c.args->len, INT64_C(2)), INT64_C(4)), __FILE__, __LINE__);
            _batt_mut_slice_push_m_cir_Piece(parts, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Operand, .data = { .Operand = *c.callee } }, __FILE__, __LINE__);
            _batt_mut_slice_push_m_cir_Piece(parts, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Code, .data = { .Code = BATT_TEXT("(") } }, __FILE__, __LINE__);
            {
                batt_slice_m_cir_Expr _batt_it_1 = c.args;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    int64_t i = (int64_t)_batt_i_1;
                    batt_m_cir_Expr a = _batt_it_1->ptr[_batt_i_1];
                    if (i > INT64_C(0)) {
                        _batt_mut_slice_push_m_cir_Piece(parts, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Code, .data = { .Code = BATT_TEXT(", ") } }, __FILE__, __LINE__);
                    }
                    _batt_mut_slice_push_m_cir_Piece(parts, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Whole, .data = { .Whole = a } }, __FILE__, __LINE__);
                }
            }
            if (c.has_place) {
                if (!(c.args->len == 0)) {
                    _batt_mut_slice_push_m_cir_Piece(parts, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Code, .data = { .Code = BATT_TEXT(", ") } }, __FILE__, __LINE__);
                }
                _batt_mut_slice_push_m_cir_Piece(parts, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Code, .data = { .Code = BATT_TEXT("__FILE__, __LINE__") } }, __FILE__, __LINE__);
            }
            _batt_mut_slice_push_m_cir_Piece(parts, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Code, .data = { .Code = BATT_TEXT(")") } }, __FILE__, __LINE__);
            batt_m_cir_fn_push_all(arena, left, _batt_as_ro_slice_m_cir_Piece(parts));
            break;
        }
        case batt_m_cir_Node_tag_Prefix: {
            batt_m_cir_Prefix p = _batt_m_0.data.Prefix;
            batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_m_cir_fn_prefix_text(arena, p.op));
            if (p.op == batt_m_cir_PrefixOp_Next) {
                batt_m_util__stack__T_cir_Piece_Stack_push(arena, left, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Code, .data = { .Code = BATT_TEXT("++") } });
            }
            if (p.op == batt_m_cir_PrefixOp_Deref) {
                batt_m_util__stack__T_cir_Piece_Stack_push(arena, left, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Operand, .data = { .Operand = *p.x } });
            } else {
                batt_m_util__stack__T_cir_Piece_Stack_push(arena, left, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Whole, .data = { .Whole = *p.x } });
            }
            break;
        }
        case batt_m_cir_Node_tag_Infix: {
            batt_m_cir_fn_push_all(arena, left, _batt_as_ro_slice_m_cir_Piece(_batt_new_slice_copy_m_cir_Piece(arena, (const batt_m_cir_Piece[]){ (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Code, .data = { .Code = BATT_TEXT("(") } }, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Bare, .data = { .Bare = x } }, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Code, .data = { .Code = BATT_TEXT(")") } } }, 3)));
            break;
        }
        case batt_m_cir_Node_tag_Choice: {
            batt_m_cir_Choice c = _batt_m_0.data.Choice;
            batt_m_cir_fn_push_all(arena, left, _batt_as_ro_slice_m_cir_Piece(_batt_new_slice_copy_m_cir_Piece(arena, (const batt_m_cir_Piece[]){ (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Whole, .data = { .Whole = *c.cond } }, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Code, .data = { .Code = BATT_TEXT(" ? ") } }, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Whole, .data = { .Whole = *c.yes } }, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Code, .data = { .Code = BATT_TEXT(" : ") } }, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Whole, .data = { .Whole = *c.no } } }, 5)));
            break;
        }
        case batt_m_cir_Node_tag_Member: {
            batt_m_cir_Member m = _batt_m_0.data.Member;
            batt_text dot = BATT_TEXT(".");
            if (m.arrow) {
                dot = BATT_TEXT("->");
            }
            batt_m_cir_fn_push_all(arena, left, _batt_as_ro_slice_m_cir_Piece(_batt_new_slice_copy_m_cir_Piece(arena, (const batt_m_cir_Piece[]){ (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Operand, .data = { .Operand = *m.x } }, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Code, .data = { .Code = batt_text_join(arena, (const batt_text[]){ dot, m.name }, 2) } } }, 2)));
            break;
        }
        case batt_m_cir_Node_tag_Elem: {
            batt_m_cir_Elem e = _batt_m_0.data.Elem;
            batt_m_cir_fn_push_all(arena, left, _batt_as_ro_slice_m_cir_Piece(_batt_new_slice_copy_m_cir_Piece(arena, (const batt_m_cir_Piece[]){ (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Operand, .data = { .Operand = *e.x } }, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Code, .data = { .Code = BATT_TEXT("[") } }, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Bare, .data = { .Bare = *e.index } }, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Code, .data = { .Code = BATT_TEXT("]") } } }, 4)));
            break;
        }
        case batt_m_cir_Node_tag_Paren: {
            const batt_m_cir_Expr *p = _batt_m_0.data.Paren;
            batt_m_cir_fn_push_all(arena, left, _batt_as_ro_slice_m_cir_Piece(_batt_new_slice_copy_m_cir_Piece(arena, (const batt_m_cir_Piece[]){ (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Code, .data = { .Code = BATT_TEXT("(") } }, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Whole, .data = { .Whole = *p } }, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Code, .data = { .Code = BATT_TEXT(")") } } }, 3)));
            break;
        }
        case batt_m_cir_Node_tag_StructLit: {
            batt_m_cir_StructLit l = _batt_m_0.data.StructLit;
            batt_mut_slice_m_cir_Piece parts = _batt_new_slice_cap_m_cir_Piece(arena, batt_add_i64(batt_mul_i64((int64_t)l.inits->len, INT64_C(3)), INT64_C(1)), __FILE__, __LINE__);
            {
                batt_slice_m_cir_Init _batt_it_2 = l.inits;
                for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                    batt_m_cir_Init i = _batt_it_2->ptr[_batt_i_2];
                    _batt_mut_slice_push_m_cir_Piece(parts, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Code, .data = { .Code = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("."), i.name, BATT_TEXT(" = ") }, 3) } }, __FILE__, __LINE__);
                    _batt_mut_slice_push_m_cir_Piece(parts, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Whole, .data = { .Whole = i.value } }, __FILE__, __LINE__);
                    _batt_mut_slice_push_m_cir_Piece(parts, ((batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_EndItem }), __FILE__, __LINE__);
                }
            }
            int64_t max = batt_m_cir_fn_struct_lit_inline_max(arena);
            if (l.is_short) {
                max = INT64_C(0);
            }
            _batt_mut_slice_push_m_cir_Piece(parts, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_EndLiteral, .data = { .EndLiteral = (batt_m_cir_ItemsStyle){ .ctype = l.ctype, .max = max } } }, __FILE__, __LINE__);
            batt_m_cir_fn_push_all(arena, left, _batt_as_ro_slice_m_cir_Piece(parts));
            break;
        }
        case batt_m_cir_Node_tag_ArrayLit: {
            batt_m_cir_ArrayLit l = _batt_m_0.data.ArrayLit;
            batt_mut_slice_m_cir_Piece parts = _batt_new_slice_cap_m_cir_Piece(arena, batt_add_i64(batt_mul_i64((int64_t)l.items->len, INT64_C(2)), INT64_C(1)), __FILE__, __LINE__);
            {
                batt_slice_m_cir_Expr _batt_it_3 = l.items;
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                    batt_m_cir_Expr i = _batt_it_3->ptr[_batt_i_3];
                    _batt_mut_slice_push_m_cir_Piece(parts, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_Whole, .data = { .Whole = i } }, __FILE__, __LINE__);
                    _batt_mut_slice_push_m_cir_Piece(parts, ((batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_EndItem }), __FILE__, __LINE__);
                }
            }
            _batt_mut_slice_push_m_cir_Piece(parts, (batt_m_cir_Piece){ .tag = batt_m_cir_Piece_tag_EndLiteral, .data = { .EndLiteral = (batt_m_cir_ItemsStyle){ .ctype = l.ctype, .max = INT64_C(0) } } }, __FILE__, __LINE__);
            batt_m_cir_fn_push_all(arena, left, _batt_as_ro_slice_m_cir_Piece(parts));
            break;
        }
        }
    }
}

static batt_text batt_m_cir_Printer_expr_text(batt_arena *arena, const batt_m_cir_Printer *self, batt_m_cir_Expr x, batt_text ind) {
    batt_m_util__strbuf_StrBuf *b = batt_m_util__strbuf_make(arena);
    batt_m_cir_Printer_push_expr(arena, self, b, x, ind);
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

static batt_text batt_m_cir_Printer_text_lit(batt_arena *arena, const batt_m_cir_Printer *self, batt_text s, batt_text ind) {
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, batt_add_i64(batt_text_len(s), INT64_C(32)), __FILE__, __LINE__);
    if (!batt_m_cir_Printer_wraps(arena, self) || !batt_m_cir_fn_has_inner_newline(arena, s)) {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("BATT_TEXT(\""));
        batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, s);
        batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("\")"));
        return batt_m_util__strbuf_StrBuf_to_text(arena, b);
    }
    batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("BATT_TEXT(\n"));
    int64_t start = INT64_C(0);
    while (start < batt_text_len(s)) {
        int64_t end = batt_text_len(s);
        {
            batt_opt_i64 _batt_m_0 = batt_text_index_byte(batt_text_sub(s, start, false, INT64_C(0)), (uint8_t)10);
            if (_batt_m_0.ok) {
                int64_t off = _batt_m_0.value;
                end = batt_add_i64(batt_add_i64(start, off), INT64_C(1));
            }
        }
        batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("    \"") }, 2));
        batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, batt_text_sub(s, start, true, end));
        batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("\"\n"));
        start = end;
    }
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT(")") }, 2));
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

static void batt_m_cir_Printer_push_items(batt_arena *arena, const batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *b, batt_text ctype, batt_slice_text items, int64_t max, batt_text ind) {
    int64_t total = INT64_C(0);
    bool is_tall = false;
    {
        batt_slice_text _batt_it_0 = items;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_text it = _batt_it_0->ptr[_batt_i_0];
            total = batt_add_i64(batt_add_i64(total, batt_text_len(it)), INT64_C(2));
            if (batt_text_contains(it, BATT_TEXT("\n"))) {
                is_tall = true;
            }
        }
    }
    if (((max > INT64_C(0)) && batt_m_cir_Printer_wraps(arena, self)) && (total > max)) {
        is_tall = true;
    }
    batt_text head = BATT_TEXT("");
    if (!batt_text_is_empty(ctype)) {
        head = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("("), ctype, BATT_TEXT(")") }, 3);
    }
    if (is_tall) {
        batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ head, BATT_TEXT("{\n") }, 2));
        {
            batt_slice_text _batt_it_1 = items;
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                batt_text it = _batt_it_1->ptr[_batt_i_1];
                batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("    "), batt_m_cir_fn_indent_continuation(arena, it, BATT_TEXT("    ")), BATT_TEXT(",\n") }, 4));
            }
        }
        batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("}") }, 2));
        return;
    }
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ head, BATT_TEXT("{ ") }, 2));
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
}

static bool batt_m_cir_fn_has_inner_newline(batt_arena *, batt_text s) {
    return ((batt_text_len(s) > INT64_C(1)) && batt_text_contains(batt_text_sub(s, INT64_C(0), true, batt_sub_i64(batt_text_len(s), INT64_C(1))), BATT_TEXT("\n")));
}

static int64_t batt_m_cir_fn_struct_lit_inline_max(batt_arena *) {
    return INT64_C(80);
}

static batt_text batt_m_cir_fn_indent_continuation(batt_arena *arena, batt_text code, batt_text extra) {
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

static void batt_m_cir_fn_add_block(batt_arena *arena, batt_m_util__stack__T_cir_Job_Stack *left, int64_t scope_len, batt_m_cir_Block block, batt_text ind) {
    batt_m_util__stack__T_cir_Job_Stack_push(arena, left, (batt_m_cir_Job){ .tag = batt_m_cir_Job_tag_EndScope, .data = { .EndScope = scope_len } });
    batt_m_cir_fn_add_stmts(arena, left, block, ind);
}

static void batt_m_cir_fn_add_stmts(batt_arena *arena, batt_m_util__stack__T_cir_Job_Stack *left, batt_m_cir_Block block, batt_text ind) {
    int64_t i = (int64_t)block.stmts->len;
    while (i > INT64_C(0)) {
        i = batt_sub_i64(i, INT64_C(1));
        batt_m_util__stack__T_cir_Job_Stack_push(arena, left, (batt_m_cir_Job){
            .tag = batt_m_cir_Job_tag_Stmt,
            .data = {
                .Stmt = (batt_m_cir_StmtJob){
                    .s = _batt_slice_get_m_cir_Stmt(block.stmts, i, __FILE__, __LINE__),
                    .ind = ind,
                },
            },
        });
    }
}

static void batt_m_cir_Printer_push_stmts(batt_arena *arena, batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *b, batt_m_cir_Block block, batt_text ind) {
    batt_m_util__stack__T_cir_Job_Stack *left = _batt_new_m_util__stack__T_cir_Job_Stack(arena, batt_m_util__stack__T_cir_Job_make(arena));
    batt_m_cir_fn_add_stmts(arena, left, block, ind);
    while (true) {
        batt_opt_m_cir_Job _batt_m_0 = batt_m_util__stack__T_cir_Job_Stack_pop(arena, left);
        if (!_batt_m_0.ok) {
            break;
        }
        batt_m_cir_Job next = _batt_m_0.value;
        {
            batt_m_cir_Job _batt_m_1 = next;
            switch (_batt_m_1.tag) {
            case batt_m_cir_Job_tag_Stmt: {
                batt_m_cir_StmtJob j = _batt_m_1.data.Stmt;
                batt_m_cir_Printer_push_stmt(arena, self, b, left, j.s, j.ind);
                break;
            }
            case batt_m_cir_Job_tag_ElseIf: {
                batt_m_cir_StmtJob j = _batt_m_1.data.ElseIf;
                batt_m_cir_push_line_directive(arena, b, self->emit_lines, j.s.pos.file, j.s.pos.line);
                batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ j.ind, BATT_TEXT("} else ") }, 2));
                {
                    batt_m_cir_StmtNode _batt_m_2 = j.s.node;
                    if (_batt_m_2.tag == batt_m_cir_StmtNode_tag_If) {
                        batt_m_cir_If i = _batt_m_2.data.If;
                        batt_m_cir_Printer_push_if(arena, self, b, left, i, j.ind);
                    }
                }
                break;
            }
            case batt_m_cir_Job_tag_Line: {
                batt_text s = _batt_m_1.data.Line;
                batt_m_util__strbuf_StrBuf_push_line(arena, b, s);
                break;
            }
            case batt_m_cir_Job_tag_EndScope: {
                int64_t n = _batt_m_1.data.EndScope;
                _batt_call_fn_batt_m_cir_Printer_end_scope(arena, self, n, __FILE__, __LINE__);
                break;
            }
            case batt_m_cir_Job_tag_EndGuard: {
                self->is_guarded = false;
                batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#endif"));
                break;
            }
            }
        }
    }
}

static void batt_m_cir_Printer_push_if(batt_arena *arena, const batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__stack__T_cir_Job_Stack *left, batt_m_cir_If s, batt_text ind) {
    batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("if ("));
    batt_m_cir_Printer_push_bare(arena, self, b, s.cond, ind);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(") {"));
    batt_text inner = batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("    ") }, 2);
    {
        batt_m_cir_Else _batt_m_0 = s.other;
        switch (_batt_m_0.tag) {
        case batt_m_cir_Else_tag_None: {
            batt_m_util__stack__T_cir_Job_Stack_push(arena, left, (batt_m_cir_Job){ .tag = batt_m_cir_Job_tag_Line, .data = { .Line = batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("}") }, 2) } });
            break;
        }
        case batt_m_cir_Else_tag_If: {
            const batt_m_cir_Stmt *st = _batt_m_0.data.If;
            batt_m_util__stack__T_cir_Job_Stack_push(arena, left, (batt_m_cir_Job){ .tag = batt_m_cir_Job_tag_ElseIf, .data = { .ElseIf = (batt_m_cir_StmtJob){ .s = *st, .ind = ind } } });
            break;
        }
        case batt_m_cir_Else_tag_Block: {
            batt_m_cir_Block block = _batt_m_0.data.Block;
            batt_m_util__stack__T_cir_Job_Stack_push(arena, left, (batt_m_cir_Job){ .tag = batt_m_cir_Job_tag_Line, .data = { .Line = batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("}") }, 2) } });
            batt_m_cir_fn_add_block(arena, left, self->scope_len, block, inner);
            batt_m_util__stack__T_cir_Job_Stack_push(arena, left, (batt_m_cir_Job){ .tag = batt_m_cir_Job_tag_Line, .data = { .Line = batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("} else {") }, 2) } });
            break;
        }
        }
    }
    batt_m_cir_fn_add_block(arena, left, self->scope_len, s.then, inner);
}

static void batt_m_cir_Printer_push_switch(batt_arena *arena, const batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__stack__T_cir_Job_Stack *left, batt_m_cir_Switch s, batt_text ind) {
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("switch (") }, 2));
    batt_m_cir_Printer_push_bare(arena, self, b, s.x, ind);
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(") {"));
    batt_m_util__stack__T_cir_Job_Stack_push(arena, left, (batt_m_cir_Job){ .tag = batt_m_cir_Job_tag_Line, .data = { .Line = batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("}") }, 2) } });
    int64_t i = (int64_t)s.cases->len;
    while (i > INT64_C(0)) {
        i = batt_sub_i64(i, INT64_C(1));
        batt_m_cir_Case c = _batt_slice_get_m_cir_Case(s.cases, i, __FILE__, __LINE__);
        batt_m_util__stack__T_cir_Job_Stack_push(arena, left, (batt_m_cir_Job){ .tag = batt_m_cir_Job_tag_Line, .data = { .Line = batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("}") }, 2) } });
        batt_m_cir_fn_add_block(arena, left, self->scope_len, c.body, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("    ") }, 2));
        batt_m_util__strbuf_StrBuf *head = batt_m_util__strbuf_make(arena);
        {
            batt_slice_text _batt_it_0 = c.items;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                int64_t k = (int64_t)_batt_i_0;
                batt_text item = _batt_it_0->ptr[_batt_i_0];
                if (k > INT64_C(0)) {
                    batt_m_util__strbuf_StrBuf_push_text(arena, head, BATT_TEXT("\n"));
                }
                batt_m_util__strbuf_StrBuf_push_text(arena, head, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("case "), item, BATT_TEXT(":") }, 4));
            }
        }
        if (c.items->len == 0) {
            batt_m_util__strbuf_StrBuf_push_text(arena, head, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("default:") }, 2));
        }
        batt_m_util__stack__T_cir_Job_Stack_push(arena, left, (batt_m_cir_Job){ .tag = batt_m_cir_Job_tag_Line, .data = { .Line = batt_text_join(arena, (const batt_text[]){ batt_m_util__strbuf_StrBuf_to_text(arena, head), BATT_TEXT(" {") }, 2) } });
    }
}

static void batt_m_cir_Printer_push_for(batt_arena *arena, batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__stack__T_cir_Job_Stack *left, batt_m_cir_For s, batt_text ind) {
    batt_m_util__stack__T_cir_Job_Stack_push(arena, left, (batt_m_cir_Job){ .tag = batt_m_cir_Job_tag_EndScope, .data = { .EndScope = self->scope_len } });
    batt_text start = batt_m_cir_Printer_expr_text(arena, self, s.start, ind);
    batt_text ctype = _batt_slice_ptr_m_cir_Var(self->vars, s.counter.index, __FILE__, __LINE__)->ctype;
    batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("for ("), batt_m_cir_fmt_decl(arena, ctype, _batt_call_fn_batt_m_cir_Printer_declare(arena, self, s.counter, __FILE__, __LINE__)), BATT_TEXT(" = "), start, BATT_TEXT("; ") }, 6));
    batt_m_cir_Printer_push_bare(arena, self, b, s.cond, ind);
    batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT("; "));
    {
        batt_slice_m_cir_Expr _batt_it_0 = s.steps;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_cir_Expr step = _batt_it_0->ptr[_batt_i_0];
            if (i > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, b, BATT_TEXT(", "));
            }
            batt_m_cir_Printer_push_bare(arena, self, b, step, ind);
        }
    }
    batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(") {"));
    batt_m_util__stack__T_cir_Job_Stack_push(arena, left, (batt_m_cir_Job){ .tag = batt_m_cir_Job_tag_Line, .data = { .Line = batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("}") }, 2) } });
    batt_m_cir_fn_add_block(arena, left, self->scope_len, s.body, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("    ") }, 2));
}

static void batt_m_cir_Printer_push_stmt(batt_arena *arena, batt_m_cir_Printer *self, batt_m_util__strbuf_StrBuf *b, batt_m_util__stack__T_cir_Job_Stack *left, batt_m_cir_Stmt s, batt_text ind) {
    {
        batt_m_cir_StmtNode _batt_m_0 = s.node;
        if (_batt_m_0.tag == batt_m_cir_StmtNode_tag_Guarded) {
            batt_m_cir_Block block = _batt_m_0.data.Guarded;
            if (!self->is_guarded) {
                batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT("#ifndef BATT_NO_CONTRACTS"));
                self->is_guarded = true;
                batt_m_util__stack__T_cir_Job_Stack_push(arena, left, ((batt_m_cir_Job){ .tag = batt_m_cir_Job_tag_EndGuard }));
            }
            batt_m_cir_fn_add_stmts(arena, left, block, ind);
            return;
        }
    }
    batt_m_cir_push_line_directive(arena, b, self->emit_lines, s.pos.file, s.pos.line);
    {
        batt_m_cir_StmtNode _batt_m_1 = s.node;
        switch (_batt_m_1.tag) {
        case batt_m_cir_StmtNode_tag_Decl: {
            batt_m_cir_Decl d = _batt_m_1.data.Decl;
            batt_text ctype = _batt_slice_ptr_m_cir_Var(self->vars, d.id.index, __FILE__, __LINE__)->ctype;
            batt_text value = BATT_TEXT("");
            {
                batt_m_cir_OptExpr _batt_m_2 = d.value;
                if (_batt_m_2.tag == batt_m_cir_OptExpr_tag_Some) {
                    batt_m_cir_Expr x = _batt_m_2.data.Some;
                    value = batt_text_join(arena, (const batt_text[]){ BATT_TEXT(" = "), batt_m_cir_Printer_expr_text(arena, self, x, ind) }, 2);
                }
            }
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ ind, batt_m_cir_fmt_decl(arena, ctype, _batt_call_fn_batt_m_cir_Printer_declare(arena, self, d.id, __FILE__, __LINE__)), value, BATT_TEXT(";") }, 4));
            break;
        }
        case batt_m_cir_StmtNode_tag_Assign: {
            batt_m_cir_Assign a = _batt_m_1.data.Assign;
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ ind, batt_m_cir_Printer_expr_text(arena, self, a.place, ind), BATT_TEXT(" = "), batt_m_cir_Printer_expr_text(arena, self, a.value, ind), BATT_TEXT(";") }, 5));
            break;
        }
        case batt_m_cir_StmtNode_tag_Run: {
            batt_m_cir_Expr x = _batt_m_1.data.Run;
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ ind, batt_m_cir_Printer_expr_text(arena, self, x, ind), BATT_TEXT(";") }, 3));
            break;
        }
        case batt_m_cir_StmtNode_tag_If: {
            batt_m_cir_If i = _batt_m_1.data.If;
            batt_m_util__strbuf_StrBuf_push_text(arena, b, ind);
            batt_m_cir_Printer_push_if(arena, self, b, left, i, ind);
            break;
        }
        case batt_m_cir_StmtNode_tag_Switch: {
            batt_m_cir_Switch w = _batt_m_1.data.Switch;
            batt_m_cir_Printer_push_switch(arena, self, b, left, w, ind);
            break;
        }
        case batt_m_cir_StmtNode_tag_While: {
            batt_m_cir_While w = _batt_m_1.data.While;
            batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("while (") }, 2));
            batt_m_cir_Printer_push_bare(arena, self, b, w.cond, ind);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, BATT_TEXT(") {"));
            batt_m_util__stack__T_cir_Job_Stack_push(arena, left, (batt_m_cir_Job){ .tag = batt_m_cir_Job_tag_Line, .data = { .Line = batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("}") }, 2) } });
            batt_m_cir_fn_add_block(arena, left, self->scope_len, w.body, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("    ") }, 2));
            break;
        }
        case batt_m_cir_StmtNode_tag_For: {
            batt_m_cir_For f = _batt_m_1.data.For;
            batt_m_cir_Printer_push_for(arena, self, b, left, f, ind);
            break;
        }
        case batt_m_cir_StmtNode_tag_Block: {
            batt_m_cir_Block block = _batt_m_1.data.Block;
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("{") }, 2));
            batt_m_util__stack__T_cir_Job_Stack_push(arena, left, (batt_m_cir_Job){ .tag = batt_m_cir_Job_tag_Line, .data = { .Line = batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("}") }, 2) } });
            batt_m_cir_fn_add_block(arena, left, self->scope_len, block, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("    ") }, 2));
            break;
        }
        case batt_m_cir_StmtNode_tag_Break:
        case batt_m_cir_StmtNode_tag_EndCase: {
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("break;") }, 2));
            break;
        }
        case batt_m_cir_StmtNode_tag_Continue: {
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("continue;") }, 2));
            break;
        }
        case batt_m_cir_StmtNode_tag_Return: {
            batt_m_cir_Return r = _batt_m_1.data.Return;
            {
                batt_m_cir_Return _batt_m_3 = r;
                switch (_batt_m_3.tag) {
                case batt_m_cir_Return_tag_Nothing: {
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("return;") }, 2));
                    break;
                }
                case batt_m_cir_Return_tag_Value: {
                    batt_m_cir_Expr x = _batt_m_3.data.Value;
                    batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ ind, BATT_TEXT("return "), batt_m_cir_Printer_expr_text(arena, self, x, ind), BATT_TEXT(";") }, 4));
                    break;
                }
                }
            }
            break;
        }
        case batt_m_cir_StmtNode_tag_Contract: {
            batt_m_cir_Contract c = _batt_m_1.data.Contract;
            batt_text name = BATT_TEXT("_BATT_CONTRACT");
            batt_text place = BATT_TEXT("");
            if (c.is_caller) {
                name = BATT_TEXT("_BATT_CONTRACT_AT");
                place = BATT_TEXT(", _batt_file, _batt_line");
            }
            batt_m_util__strbuf_StrBuf_push_text(arena, b, batt_text_join(arena, (const batt_text[]){ ind, name, BATT_TEXT("("), batt_m_cir_Printer_expr_text(arena, self, c.cond, ind), BATT_TEXT(", \"") }, 5));
            batt_m_util__strbuf_StrBuf_push_c_escaped(arena, b, c.message);
            batt_m_util__strbuf_StrBuf_push_line(arena, b, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("\""), place, BATT_TEXT(");") }, 3));
            break;
        }
        case batt_m_cir_StmtNode_tag_Guarded: {
            break;
        }
        }
    }
}

static batt_slice_text batt_m_cir_Printer_declare_params(batt_arena *arena, batt_m_cir_Printer *self, batt_m_cir_Fun f) {
    batt_mut_slice_text names = _batt_new_slice_cap_text(arena, (int64_t)f.params->len, __FILE__, __LINE__);
    {
        batt_slice_m_cir_VarId _batt_it_0 = f.params;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_cir_VarId id = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_text(names, _batt_call_fn_batt_m_cir_Printer_declare(arena, self, id, __FILE__, __LINE__), __FILE__, __LINE__);
        }
    }
    return _batt_as_ro_slice_text(names);
}

static batt_m_cir_Checker * batt_m_cir_fn_make_checker(batt_arena *arena, batt_slice_m_cir_Var vars) {
    int64_t n = (int64_t)vars->len;
    return _batt_new_m_cir_Checker(arena, (batt_m_cir_Checker){
        .vars = vars,
        .is_seen = _batt_new_slice_fill_bool(arena, false, n, __FILE__, __LINE__),
        .in_scope = _batt_new_slice_fill_m_cir_VarId(arena, batt_m_cir_no_var(arena), n, __FILE__, __LINE__),
        .scope_len = INT64_C(0),
        .used = _batt_new_slice_fill_bool(arena, false, n, __FILE__, __LINE__),
        .used_unguarded = _batt_new_slice_fill_bool(arena, false, n, __FILE__, __LINE__),
        .is_guarded = false,
        .loop = (batt_m_cir_LoopId){ .index = batt_neg_i64(INT64_C(1)) },
        .in_switch = false,
        .problem = BATT_TEXT(""),
    });
}

static void batt_m_cir_Checker_fail(batt_arena *, batt_m_cir_Checker *self, batt_text what) {
    if (batt_text_is_empty(*(&self->problem))) {
        self->problem = what;
    }
}

static void batt_m_cir_Checker_declare(batt_arena *arena, batt_m_cir_Checker *self, batt_m_cir_VarId id) {
    if ((id.index < INT64_C(0)) || (id.index >= (int64_t)(*(&self->vars))->len)) {
        batt_m_cir_Checker_fail(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("variable "), batt_i64_to_text(arena, id.index), BATT_TEXT(" of the C (there are "), batt_i64_to_text(arena, (int64_t)(*(&self->vars))->len), BATT_TEXT(")") }, 5));
        return;
    }
    if (_batt_mut_slice_get_bool(self->is_seen, id.index, __FILE__, __LINE__)) {
        batt_m_cir_Checker_fail(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'"), _batt_slice_ptr_m_cir_Var(self->vars, id.index, __FILE__, __LINE__)->name, BATT_TEXT("' is declared twice in the C") }, 3));
        return;
    }
    _batt_mut_slice_set_bool(self->is_seen, id.index, true, __FILE__, __LINE__);
    _batt_mut_slice_set_m_cir_VarId(self->in_scope, self->scope_len, id, __FILE__, __LINE__);
    self->scope_len = batt_add_i64(self->scope_len, INT64_C(1));
}

static void batt_m_cir_Checker_check_expr(batt_arena *arena, batt_m_cir_Checker *self, batt_m_cir_Expr x) {
    batt_m_util__stack__T_cir_Expr_Stack *left = _batt_new_m_util__stack__T_cir_Expr_Stack(arena, batt_m_util__stack__T_cir_Expr_make(arena));
    batt_m_util__stack__T_cir_Expr_Stack_push(arena, left, x);
    while (true) {
        batt_opt_m_cir_Expr _batt_m_0 = batt_m_util__stack__T_cir_Expr_Stack_pop(arena, left);
        if (!_batt_m_0.ok) {
            break;
        }
        batt_m_cir_Expr e = _batt_m_0.value;
        {
            batt_m_cir_Node _batt_m_1 = e.node;
            switch (_batt_m_1.tag) {
            case batt_m_cir_Node_tag_Var: {
                batt_m_cir_VarId id = _batt_m_1.data.Var;
                if ((id.index < INT64_C(0)) || (id.index >= (int64_t)(*(&self->vars))->len)) {
                    batt_m_cir_Checker_fail(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("variable "), batt_i64_to_text(arena, id.index), BATT_TEXT(" of the C (there are "), batt_i64_to_text(arena, (int64_t)(*(&self->vars))->len), BATT_TEXT(")") }, 5));
                    return;
                }
                if (!_batt_mut_slice_get_bool(self->is_seen, id.index, __FILE__, __LINE__)) {
                    batt_m_cir_Checker_fail(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("'"), _batt_slice_ptr_m_cir_Var(self->vars, id.index, __FILE__, __LINE__)->name, BATT_TEXT("' is used in the C where it is not declared") }, 3));
                }
                _batt_mut_slice_set_bool(self->used, id.index, true, __FILE__, __LINE__);
                if (!self->is_guarded) {
                    _batt_mut_slice_set_bool(self->used_unguarded, id.index, true, __FILE__, __LINE__);
                }
                break;
            }
            case batt_m_cir_Node_tag_Name:
            case batt_m_cir_Node_tag_Text:
            case batt_m_cir_Node_tag_Chars: {
                break;
            }
            case batt_m_cir_Node_tag_Call: {
                batt_m_cir_Call c = _batt_m_1.data.Call;
                batt_m_util__stack__T_cir_Expr_Stack_push(arena, left, *c.callee);
                {
                    batt_slice_m_cir_Expr _batt_it_2 = c.args;
                    for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                        batt_m_cir_Expr a = _batt_it_2->ptr[_batt_i_2];
                        batt_m_util__stack__T_cir_Expr_Stack_push(arena, left, a);
                    }
                }
                break;
            }
            case batt_m_cir_Node_tag_Prefix: {
                batt_m_cir_Prefix p = _batt_m_1.data.Prefix;
                batt_m_util__stack__T_cir_Expr_Stack_push(arena, left, *p.x);
                break;
            }
            case batt_m_cir_Node_tag_Infix: {
                batt_m_cir_Infix i = _batt_m_1.data.Infix;
                batt_m_util__stack__T_cir_Expr_Stack_push(arena, left, *i.left);
                batt_m_util__stack__T_cir_Expr_Stack_push(arena, left, *i.right);
                break;
            }
            case batt_m_cir_Node_tag_Choice: {
                batt_m_cir_Choice c = _batt_m_1.data.Choice;
                batt_m_util__stack__T_cir_Expr_Stack_push(arena, left, *c.cond);
                batt_m_util__stack__T_cir_Expr_Stack_push(arena, left, *c.yes);
                batt_m_util__stack__T_cir_Expr_Stack_push(arena, left, *c.no);
                break;
            }
            case batt_m_cir_Node_tag_Member: {
                batt_m_cir_Member m = _batt_m_1.data.Member;
                batt_m_util__stack__T_cir_Expr_Stack_push(arena, left, *m.x);
                break;
            }
            case batt_m_cir_Node_tag_Elem: {
                batt_m_cir_Elem i = _batt_m_1.data.Elem;
                batt_m_util__stack__T_cir_Expr_Stack_push(arena, left, *i.x);
                batt_m_util__stack__T_cir_Expr_Stack_push(arena, left, *i.index);
                break;
            }
            case batt_m_cir_Node_tag_Paren: {
                const batt_m_cir_Expr *p = _batt_m_1.data.Paren;
                batt_m_util__stack__T_cir_Expr_Stack_push(arena, left, *p);
                break;
            }
            case batt_m_cir_Node_tag_StructLit: {
                batt_m_cir_StructLit l = _batt_m_1.data.StructLit;
                {
                    batt_slice_m_cir_Init _batt_it_3 = l.inits;
                    for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                        batt_m_cir_Init i = _batt_it_3->ptr[_batt_i_3];
                        batt_m_util__stack__T_cir_Expr_Stack_push(arena, left, i.value);
                    }
                }
                break;
            }
            case batt_m_cir_Node_tag_ArrayLit: {
                batt_m_cir_ArrayLit l = _batt_m_1.data.ArrayLit;
                {
                    batt_slice_m_cir_Expr _batt_it_4 = l.items;
                    for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                        batt_m_cir_Expr i = _batt_it_4->ptr[_batt_i_4];
                        batt_m_util__stack__T_cir_Expr_Stack_push(arena, left, i);
                    }
                }
                break;
            }
            }
        }
    }
}

static void batt_m_cir_Checker_add_block(batt_arena *arena, const batt_m_cir_Checker *self, batt_m_util__stack__T_cir_CheckJob_Stack *left, batt_m_cir_Block block) {
    batt_m_util__stack__T_cir_CheckJob_Stack_push(arena, left, (batt_m_cir_CheckJob){ .tag = batt_m_cir_CheckJob_tag_EndScope, .data = { .EndScope = self->scope_len } });
    {
        int64_t _batt_e_0 = (int64_t)block.stmts->len;
        for (int64_t i = INT64_C(0); i < _batt_e_0; i++) {
            batt_m_util__stack__T_cir_CheckJob_Stack_push(arena, left, (batt_m_cir_CheckJob){ .tag = batt_m_cir_CheckJob_tag_Stmt, .data = { .Stmt = _batt_slice_get_m_cir_Stmt(block.stmts, batt_sub_i64(batt_sub_i64((int64_t)block.stmts->len, INT64_C(1)), i), __FILE__, __LINE__) } });
        }
    }
}

static void batt_m_cir_Checker_add_loop(batt_arena *arena, batt_m_cir_Checker *self, batt_m_util__stack__T_cir_CheckJob_Stack *left, batt_m_cir_LoopId id, batt_m_cir_Block body) {
    batt_m_util__stack__T_cir_CheckJob_Stack_push(arena, left, (batt_m_cir_CheckJob){ .tag = batt_m_cir_CheckJob_tag_EndLoop, .data = { .EndLoop = (batt_m_cir_Around){ .loop = self->loop, .in_switch = self->in_switch } } });
    self->loop = id;
    self->in_switch = false;
    batt_m_cir_Checker_add_block(arena, self, left, body);
}

static void batt_m_cir_Checker_check_block(batt_arena *arena, batt_m_cir_Checker *self, batt_m_cir_Block block) {
    batt_m_util__stack__T_cir_CheckJob_Stack *left = _batt_new_m_util__stack__T_cir_CheckJob_Stack(arena, batt_m_util__stack__T_cir_CheckJob_make(arena));
    batt_m_cir_Checker_add_block(arena, self, left, block);
    while (true) {
        batt_opt_m_cir_CheckJob _batt_m_0 = batt_m_util__stack__T_cir_CheckJob_Stack_pop(arena, left);
        if (!_batt_m_0.ok) {
            break;
        }
        batt_m_cir_CheckJob next = _batt_m_0.value;
        {
            batt_m_cir_CheckJob _batt_m_1 = next;
            switch (_batt_m_1.tag) {
            case batt_m_cir_CheckJob_tag_Stmt: {
                batt_m_cir_Stmt s = _batt_m_1.data.Stmt;
                batt_m_cir_Checker_check_stmt(arena, self, left, s);
                break;
            }
            case batt_m_cir_CheckJob_tag_EndScope: {
                int64_t n = _batt_m_1.data.EndScope;
                {
                    batt_mut_slice_m_cir_VarId _batt_it_2 = _batt_mut_slice_sub_m_cir_VarId(arena, self->in_scope, n, true, self->scope_len, __FILE__, __LINE__);
                    for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                        batt_m_cir_VarId id = _batt_it_2->ptr[_batt_i_2];
                        _batt_mut_slice_set_bool(self->is_seen, id.index, false, __FILE__, __LINE__);
                    }
                }
                self->scope_len = n;
                break;
            }
            case batt_m_cir_CheckJob_tag_EndLoop: {
                batt_m_cir_Around around = _batt_m_1.data.EndLoop;
                self->loop = around.loop;
                self->in_switch = around.in_switch;
                break;
            }
            case batt_m_cir_CheckJob_tag_EndSwitch: {
                bool was_in = _batt_m_1.data.EndSwitch;
                self->in_switch = was_in;
                break;
            }
            case batt_m_cir_CheckJob_tag_EndGuard: {
                self->is_guarded = false;
                break;
            }
            }
        }
    }
}

static void batt_m_cir_Checker_check_stmt(batt_arena *arena, batt_m_cir_Checker *self, batt_m_util__stack__T_cir_CheckJob_Stack *left, batt_m_cir_Stmt s) {
    {
        batt_m_cir_StmtNode _batt_m_0 = s.node;
        switch (_batt_m_0.tag) {
        case batt_m_cir_StmtNode_tag_Decl: {
            batt_m_cir_Decl d = _batt_m_0.data.Decl;
            {
                batt_m_cir_OptExpr _batt_m_1 = d.value;
                if (_batt_m_1.tag == batt_m_cir_OptExpr_tag_Some) {
                    batt_m_cir_Expr x = _batt_m_1.data.Some;
                    batt_m_cir_Checker_check_expr(arena, self, x);
                }
            }
            batt_m_cir_Checker_declare(arena, self, d.id);
            break;
        }
        case batt_m_cir_StmtNode_tag_Assign: {
            batt_m_cir_Assign a = _batt_m_0.data.Assign;
            batt_m_cir_Checker_check_expr(arena, self, a.place);
            batt_m_cir_Checker_check_expr(arena, self, a.value);
            break;
        }
        case batt_m_cir_StmtNode_tag_Run: {
            batt_m_cir_Expr x = _batt_m_0.data.Run;
            batt_m_cir_Checker_check_expr(arena, self, x);
            break;
        }
        case batt_m_cir_StmtNode_tag_If: {
            batt_m_cir_If i = _batt_m_0.data.If;
            batt_m_cir_Checker_check_expr(arena, self, i.cond);
            {
                batt_m_cir_Else _batt_m_2 = i.other;
                switch (_batt_m_2.tag) {
                case batt_m_cir_Else_tag_None: {
                    break;
                }
                case batt_m_cir_Else_tag_If: {
                    const batt_m_cir_Stmt *st = _batt_m_2.data.If;
                    if (!batt_m_cir_fn_is_if(arena, *st)) {
                        batt_m_cir_Checker_fail(arena, self, BATT_TEXT("an 'else if' without an 'if' in the C"));
                    }
                    batt_m_util__stack__T_cir_CheckJob_Stack_push(arena, left, (batt_m_cir_CheckJob){ .tag = batt_m_cir_CheckJob_tag_Stmt, .data = { .Stmt = *st } });
                    break;
                }
                case batt_m_cir_Else_tag_Block: {
                    batt_m_cir_Block block = _batt_m_2.data.Block;
                    batt_m_cir_Checker_add_block(arena, self, left, block);
                    break;
                }
                }
            }
            batt_m_cir_Checker_add_block(arena, self, left, i.then);
            break;
        }
        case batt_m_cir_StmtNode_tag_Switch: {
            batt_m_cir_Switch w = _batt_m_0.data.Switch;
            batt_m_cir_Checker_check_expr(arena, self, w.x);
            batt_m_util__stack__T_cir_CheckJob_Stack_push(arena, left, (batt_m_cir_CheckJob){ .tag = batt_m_cir_CheckJob_tag_EndSwitch, .data = { .EndSwitch = self->in_switch } });
            self->in_switch = true;
            {
                batt_slice_m_cir_Case _batt_it_3 = w.cases;
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                    batt_m_cir_Case c = _batt_it_3->ptr[_batt_i_3];
                    batt_m_cir_Checker_add_block(arena, self, left, c.body);
                }
            }
            break;
        }
        case batt_m_cir_StmtNode_tag_While: {
            batt_m_cir_While w = _batt_m_0.data.While;
            batt_m_cir_Checker_check_expr(arena, self, w.cond);
            batt_m_cir_Checker_add_loop(arena, self, left, w.id, w.body);
            break;
        }
        case batt_m_cir_StmtNode_tag_For: {
            batt_m_cir_For f = _batt_m_0.data.For;
            batt_m_cir_Checker_check_expr(arena, self, f.start);
            batt_m_util__stack__T_cir_CheckJob_Stack_push(arena, left, (batt_m_cir_CheckJob){ .tag = batt_m_cir_CheckJob_tag_EndScope, .data = { .EndScope = self->scope_len } });
            batt_m_cir_Checker_declare(arena, self, f.counter);
            batt_m_cir_Checker_check_expr(arena, self, f.cond);
            {
                batt_slice_m_cir_Expr _batt_it_4 = f.steps;
                for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                    batt_m_cir_Expr x = _batt_it_4->ptr[_batt_i_4];
                    batt_m_cir_Checker_check_expr(arena, self, x);
                }
            }
            batt_m_cir_Checker_add_loop(arena, self, left, f.id, f.body);
            break;
        }
        case batt_m_cir_StmtNode_tag_Block: {
            batt_m_cir_Block block = _batt_m_0.data.Block;
            batt_m_cir_Checker_add_block(arena, self, left, block);
            break;
        }
        case batt_m_cir_StmtNode_tag_Break: {
            batt_m_cir_LoopId id = _batt_m_0.data.Break;
            if ((self->in_switch || (id.index != (&self->loop)->index)) || (id.index < INT64_C(0))) {
                batt_m_cir_Checker_fail(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("a 'break' in the C does not leave loop "), batt_i64_to_text(arena, id.index) }, 2));
            }
            break;
        }
        case batt_m_cir_StmtNode_tag_EndCase: {
            if (!self->in_switch) {
                batt_m_cir_Checker_fail(arena, self, BATT_TEXT("the end of a 'case' in the C is in no 'switch'"));
            }
            break;
        }
        case batt_m_cir_StmtNode_tag_Continue: {
            batt_m_cir_LoopId id = _batt_m_0.data.Continue;
            if ((id.index != (&self->loop)->index) || (id.index < INT64_C(0))) {
                batt_m_cir_Checker_fail(arena, self, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("a 'continue' in the C is not for loop "), batt_i64_to_text(arena, id.index) }, 2));
            }
            break;
        }
        case batt_m_cir_StmtNode_tag_Return: {
            batt_m_cir_Return v = _batt_m_0.data.Return;
            {
                batt_m_cir_Return _batt_m_5 = v;
                if (_batt_m_5.tag == batt_m_cir_Return_tag_Value) {
                    batt_m_cir_Expr x = _batt_m_5.data.Value;
                    batt_m_cir_Checker_check_expr(arena, self, x);
                }
            }
            break;
        }
        case batt_m_cir_StmtNode_tag_Contract: {
            batt_m_cir_Contract c = _batt_m_0.data.Contract;
            batt_m_cir_Checker_check_expr(arena, self, c.cond);
            break;
        }
        case batt_m_cir_StmtNode_tag_Guarded: {
            batt_m_cir_Block block = _batt_m_0.data.Guarded;
            if (!self->is_guarded) {
                batt_m_util__stack__T_cir_CheckJob_Stack_push(arena, left, ((batt_m_cir_CheckJob){ .tag = batt_m_cir_CheckJob_tag_EndGuard }));
            }
            self->is_guarded = true;
            {
                int64_t _batt_e_6 = (int64_t)block.stmts->len;
                for (int64_t i = INT64_C(0); i < _batt_e_6; i++) {
                    batt_m_util__stack__T_cir_CheckJob_Stack_push(arena, left, (batt_m_cir_CheckJob){ .tag = batt_m_cir_CheckJob_tag_Stmt, .data = { .Stmt = _batt_slice_get_m_cir_Stmt(block.stmts, batt_sub_i64(batt_sub_i64((int64_t)block.stmts->len, INT64_C(1)), i), __FILE__, __LINE__) } });
                }
            }
            break;
        }
        }
    }
}

static bool batt_m_cir_fn_is_if(batt_arena *, batt_m_cir_Stmt s) {
    {
        batt_m_cir_StmtNode _batt_m_0 = s.node;
        if (_batt_m_0.tag == batt_m_cir_StmtNode_tag_If) {
            return true;
        }
    }
    return false;
}
