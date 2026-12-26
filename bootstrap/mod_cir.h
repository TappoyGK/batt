#pragma once
#include "_batt_plat.h"
#include "mod_util__diag.h"
#include "mod_util__strbuf.h"

typedef struct batt_m_util__stack__T_cir_Expr_Stack batt_m_util__stack__T_cir_Expr_Stack;
typedef struct batt_m_cir_VarId batt_m_cir_VarId;
typedef struct batt_m_cir_LoopId batt_m_cir_LoopId;
typedef struct batt_m_cir_Var batt_m_cir_Var;
typedef struct batt_m_cir_Expr batt_m_cir_Expr;
typedef struct batt_m_cir_Call batt_m_cir_Call;
typedef struct batt_m_cir_Prefix batt_m_cir_Prefix;
typedef struct batt_m_cir_Infix batt_m_cir_Infix;
typedef struct batt_m_cir_Choice batt_m_cir_Choice;
typedef struct batt_m_cir_Member batt_m_cir_Member;
typedef struct batt_m_cir_Elem batt_m_cir_Elem;
typedef struct batt_m_cir_Init batt_m_cir_Init;
typedef struct batt_m_cir_StructLit batt_m_cir_StructLit;
typedef struct batt_m_cir_ArrayLit batt_m_cir_ArrayLit;
typedef struct batt_m_cir_Stmt batt_m_cir_Stmt;
typedef struct batt_m_cir_Block batt_m_cir_Block;
typedef struct batt_m_cir_Decl batt_m_cir_Decl;
typedef struct batt_m_cir_Assign batt_m_cir_Assign;
typedef struct batt_m_cir_If batt_m_cir_If;
typedef struct batt_m_cir_Switch batt_m_cir_Switch;
typedef struct batt_m_cir_Case batt_m_cir_Case;
typedef struct batt_m_cir_While batt_m_cir_While;
typedef struct batt_m_cir_For batt_m_cir_For;
typedef struct batt_m_cir_Contract batt_m_cir_Contract;
typedef struct batt_m_cir_Fun batt_m_cir_Fun;
typedef struct batt_m_cir_Uses batt_m_cir_Uses;
typedef enum batt_m_cir_Timing : int32_t {
    batt_m_cir_Timing_Fixed = 0,
    batt_m_cir_Timing_Reads = 1,
    batt_m_cir_Timing_Runs = 2,
    batt_m_cir_Timing_Changes = 3,
} batt_m_cir_Timing;
typedef struct batt_m_cir_Node batt_m_cir_Node;
typedef enum batt_m_cir_PrefixOp : int32_t {
    batt_m_cir_PrefixOp_Deref = 0,
    batt_m_cir_PrefixOp_Addr = 1,
    batt_m_cir_PrefixOp_Not = 2,
    batt_m_cir_PrefixOp_ToI64 = 3,
    batt_m_cir_PrefixOp_ToChars = 4,
    batt_m_cir_PrefixOp_Next = 5,
} batt_m_cir_PrefixOp;
typedef struct batt_m_cir_StmtNode batt_m_cir_StmtNode;
typedef struct batt_m_cir_OptExpr batt_m_cir_OptExpr;
typedef struct batt_m_cir_Else batt_m_cir_Else;
typedef struct batt_m_cir_Return batt_m_cir_Return;
typedef struct batt_m_cir_CheckResult batt_m_cir_CheckResult;
BATT_DECLARE_SLICE(m_util__stack__T_cir_Expr_Stack, batt_m_util__stack__T_cir_Expr_Stack)
BATT_DECLARE_SLICE(m_cir_VarId, batt_m_cir_VarId)
BATT_DECLARE_SLICE(m_cir_LoopId, batt_m_cir_LoopId)
BATT_DECLARE_SLICE(m_cir_Var, batt_m_cir_Var)
BATT_DECLARE_SLICE(m_cir_Expr, batt_m_cir_Expr)
BATT_DECLARE_SLICE(m_cir_Call, batt_m_cir_Call)
BATT_DECLARE_SLICE(m_cir_Prefix, batt_m_cir_Prefix)
BATT_DECLARE_SLICE(m_cir_Infix, batt_m_cir_Infix)
BATT_DECLARE_SLICE(m_cir_Choice, batt_m_cir_Choice)
BATT_DECLARE_SLICE(m_cir_Member, batt_m_cir_Member)
BATT_DECLARE_SLICE(m_cir_Elem, batt_m_cir_Elem)
BATT_DECLARE_SLICE(m_cir_Init, batt_m_cir_Init)
BATT_DECLARE_SLICE(m_cir_StructLit, batt_m_cir_StructLit)
BATT_DECLARE_SLICE(m_cir_ArrayLit, batt_m_cir_ArrayLit)
BATT_DECLARE_SLICE(m_cir_Stmt, batt_m_cir_Stmt)
BATT_DECLARE_SLICE(m_cir_Block, batt_m_cir_Block)
BATT_DECLARE_SLICE(m_cir_Decl, batt_m_cir_Decl)
BATT_DECLARE_SLICE(m_cir_Assign, batt_m_cir_Assign)
BATT_DECLARE_SLICE(m_cir_If, batt_m_cir_If)
BATT_DECLARE_SLICE(m_cir_Switch, batt_m_cir_Switch)
BATT_DECLARE_SLICE(m_cir_Case, batt_m_cir_Case)
BATT_DECLARE_SLICE(m_cir_While, batt_m_cir_While)
BATT_DECLARE_SLICE(m_cir_For, batt_m_cir_For)
BATT_DECLARE_SLICE(m_cir_Contract, batt_m_cir_Contract)
BATT_DECLARE_SLICE(m_cir_Fun, batt_m_cir_Fun)
BATT_DECLARE_SLICE(m_cir_Uses, batt_m_cir_Uses)
BATT_DECLARE_SLICE(m_cir_Timing, batt_m_cir_Timing)
BATT_DECLARE_SLICE(m_cir_Node, batt_m_cir_Node)
BATT_DECLARE_SLICE(m_cir_PrefixOp, batt_m_cir_PrefixOp)
BATT_DECLARE_SLICE(m_cir_StmtNode, batt_m_cir_StmtNode)
BATT_DECLARE_SLICE(m_cir_OptExpr, batt_m_cir_OptExpr)
BATT_DECLARE_SLICE(m_cir_Else, batt_m_cir_Else)
BATT_DECLARE_SLICE(m_cir_Return, batt_m_cir_Return)
BATT_DECLARE_SLICE(m_cir_CheckResult, batt_m_cir_CheckResult)
struct batt_m_util__stack__T_cir_Expr_Stack {
    batt_mut_slice_m_cir_Expr data;
    int64_t count;
};
struct batt_m_cir_VarId {
    int64_t index;
};
struct batt_m_cir_LoopId {
    int64_t index;
};
struct batt_m_cir_Var {
    batt_text name;
    batt_text ctype;
};
struct batt_m_cir_Call {
    const batt_m_cir_Expr *callee;
    batt_slice_m_cir_Expr args;
    bool has_place;
};
struct batt_m_cir_Prefix {
    batt_m_cir_PrefixOp op;
    const batt_m_cir_Expr *x;
};
struct batt_m_cir_Infix {
    batt_text op;
    const batt_m_cir_Expr *left;
    const batt_m_cir_Expr *right;
};
struct batt_m_cir_Choice {
    const batt_m_cir_Expr *cond;
    const batt_m_cir_Expr *yes;
    const batt_m_cir_Expr *no;
};
struct batt_m_cir_Member {
    const batt_m_cir_Expr *x;
    bool arrow;
    batt_text name;
};
struct batt_m_cir_Elem {
    const batt_m_cir_Expr *x;
    const batt_m_cir_Expr *index;
};
struct batt_m_cir_StructLit {
    batt_text ctype;
    batt_slice_m_cir_Init inits;
    bool is_short;
};
struct batt_m_cir_ArrayLit {
    batt_text ctype;
    batt_slice_m_cir_Expr items;
};
struct batt_m_cir_Block {
    batt_slice_m_cir_Stmt stmts;
};
struct batt_m_cir_Case {
    batt_slice_text items;
    batt_m_cir_Block body;
};
struct batt_m_cir_Fun {
    batt_slice_m_cir_Var vars;
    batt_slice_m_cir_VarId params;
    batt_m_cir_Block block;
};
struct batt_m_cir_Uses {
    batt_slice_bool all;
    batt_slice_bool unguarded;
};
typedef enum batt_m_cir_Node_tag : int32_t {
    batt_m_cir_Node_tag_Var = 0,
    batt_m_cir_Node_tag_Name = 1,
    batt_m_cir_Node_tag_Text = 2,
    batt_m_cir_Node_tag_Chars = 3,
    batt_m_cir_Node_tag_Call = 4,
    batt_m_cir_Node_tag_Prefix = 5,
    batt_m_cir_Node_tag_Infix = 6,
    batt_m_cir_Node_tag_Choice = 7,
    batt_m_cir_Node_tag_Member = 8,
    batt_m_cir_Node_tag_Elem = 9,
    batt_m_cir_Node_tag_Paren = 10,
    batt_m_cir_Node_tag_StructLit = 11,
    batt_m_cir_Node_tag_ArrayLit = 12,
} batt_m_cir_Node_tag;
struct batt_m_cir_Node {
    batt_m_cir_Node_tag tag;
    union {
        batt_m_cir_VarId Var;
        batt_text Name;
        batt_text Text;
        batt_text Chars;
        batt_m_cir_Call Call;
        batt_m_cir_Prefix Prefix;
        batt_m_cir_Infix Infix;
        batt_m_cir_Choice Choice;
        batt_m_cir_Member Member;
        batt_m_cir_Elem Elem;
        const batt_m_cir_Expr *Paren;
        batt_m_cir_StructLit StructLit;
        batt_m_cir_ArrayLit ArrayLit;
    } data;
};
typedef enum batt_m_cir_Else_tag : int32_t {
    batt_m_cir_Else_tag_None = 0,
    batt_m_cir_Else_tag_If = 1,
    batt_m_cir_Else_tag_Block = 2,
} batt_m_cir_Else_tag;
struct batt_m_cir_Else {
    batt_m_cir_Else_tag tag;
    union {
        const batt_m_cir_Stmt *If;
        batt_m_cir_Block Block;
    } data;
};
typedef enum batt_m_cir_CheckResult_tag : int32_t {
    batt_m_cir_CheckResult_tag_Ok = 0,
    batt_m_cir_CheckResult_tag_Err = 1,
} batt_m_cir_CheckResult_tag;
struct batt_m_cir_CheckResult {
    batt_m_cir_CheckResult_tag tag;
    union {
        batt_m_cir_Uses Ok;
        batt_text Err;
    } data;
};
struct batt_m_cir_Expr {
    batt_m_cir_Node node;
    batt_m_cir_Timing timing;
};
struct batt_m_cir_Init {
    batt_text name;
    batt_m_cir_Expr value;
};
struct batt_m_cir_Assign {
    batt_m_cir_Expr place;
    batt_m_cir_Expr value;
};
struct batt_m_cir_If {
    batt_m_cir_Expr cond;
    batt_m_cir_Block then;
    batt_m_cir_Else other;
};
struct batt_m_cir_Switch {
    batt_m_cir_Expr x;
    batt_slice_m_cir_Case cases;
};
struct batt_m_cir_While {
    batt_m_cir_LoopId id;
    batt_m_cir_Expr cond;
    batt_m_cir_Block body;
};
struct batt_m_cir_For {
    batt_m_cir_LoopId id;
    batt_m_cir_VarId counter;
    batt_m_cir_Expr start;
    batt_m_cir_Expr cond;
    batt_slice_m_cir_Expr steps;
    batt_m_cir_Block body;
};
struct batt_m_cir_Contract {
    batt_m_cir_Expr cond;
    batt_text message;
    bool is_caller;
};
typedef enum batt_m_cir_OptExpr_tag : int32_t {
    batt_m_cir_OptExpr_tag_None = 0,
    batt_m_cir_OptExpr_tag_Some = 1,
} batt_m_cir_OptExpr_tag;
struct batt_m_cir_OptExpr {
    batt_m_cir_OptExpr_tag tag;
    union {
        batt_m_cir_Expr Some;
    } data;
};
typedef enum batt_m_cir_Return_tag : int32_t {
    batt_m_cir_Return_tag_Nothing = 0,
    batt_m_cir_Return_tag_Value = 1,
} batt_m_cir_Return_tag;
struct batt_m_cir_Return {
    batt_m_cir_Return_tag tag;
    union {
        batt_m_cir_Expr Value;
    } data;
};
struct batt_m_cir_Decl {
    batt_m_cir_VarId id;
    batt_m_cir_OptExpr value;
};
typedef enum batt_m_cir_StmtNode_tag : int32_t {
    batt_m_cir_StmtNode_tag_Decl = 0,
    batt_m_cir_StmtNode_tag_Assign = 1,
    batt_m_cir_StmtNode_tag_Run = 2,
    batt_m_cir_StmtNode_tag_If = 3,
    batt_m_cir_StmtNode_tag_Switch = 4,
    batt_m_cir_StmtNode_tag_While = 5,
    batt_m_cir_StmtNode_tag_For = 6,
    batt_m_cir_StmtNode_tag_Block = 7,
    batt_m_cir_StmtNode_tag_Break = 8,
    batt_m_cir_StmtNode_tag_EndCase = 9,
    batt_m_cir_StmtNode_tag_Continue = 10,
    batt_m_cir_StmtNode_tag_Return = 11,
    batt_m_cir_StmtNode_tag_Contract = 12,
    batt_m_cir_StmtNode_tag_Guarded = 13,
} batt_m_cir_StmtNode_tag;
struct batt_m_cir_StmtNode {
    batt_m_cir_StmtNode_tag tag;
    union {
        batt_m_cir_Decl Decl;
        batt_m_cir_Assign Assign;
        batt_m_cir_Expr Run;
        batt_m_cir_If If;
        batt_m_cir_Switch Switch;
        batt_m_cir_While While;
        batt_m_cir_For For;
        batt_m_cir_Block Block;
        batt_m_cir_LoopId Break;
        batt_m_cir_LoopId Continue;
        batt_m_cir_Return Return;
        batt_m_cir_Contract Contract;
        batt_m_cir_Block Guarded;
    } data;
};
struct batt_m_cir_Stmt {
    batt_m_util__diag_Pos pos;
    batt_m_cir_StmtNode node;
};
BATT_DEFINE_SLICE_OPS(m_util__stack__T_cir_Expr_Stack, batt_m_util__stack__T_cir_Expr_Stack)
BATT_DEFINE_SLICE_OPS(m_cir_VarId, batt_m_cir_VarId)
BATT_DEFINE_SLICE_OPS(m_cir_LoopId, batt_m_cir_LoopId)
BATT_DEFINE_SLICE_OPS(m_cir_Var, batt_m_cir_Var)
BATT_DEFINE_SLICE_OPS(m_cir_Expr, batt_m_cir_Expr)
BATT_DEFINE_SLICE_OPS(m_cir_Call, batt_m_cir_Call)
BATT_DEFINE_SLICE_OPS(m_cir_Prefix, batt_m_cir_Prefix)
BATT_DEFINE_SLICE_OPS(m_cir_Infix, batt_m_cir_Infix)
BATT_DEFINE_SLICE_OPS(m_cir_Choice, batt_m_cir_Choice)
BATT_DEFINE_SLICE_OPS(m_cir_Member, batt_m_cir_Member)
BATT_DEFINE_SLICE_OPS(m_cir_Elem, batt_m_cir_Elem)
BATT_DEFINE_SLICE_OPS(m_cir_Init, batt_m_cir_Init)
BATT_DEFINE_SLICE_OPS(m_cir_StructLit, batt_m_cir_StructLit)
BATT_DEFINE_SLICE_OPS(m_cir_ArrayLit, batt_m_cir_ArrayLit)
BATT_DEFINE_SLICE_OPS(m_cir_Stmt, batt_m_cir_Stmt)
BATT_DEFINE_SLICE_OPS(m_cir_Block, batt_m_cir_Block)
BATT_DEFINE_SLICE_OPS(m_cir_Decl, batt_m_cir_Decl)
BATT_DEFINE_SLICE_OPS(m_cir_Assign, batt_m_cir_Assign)
BATT_DEFINE_SLICE_OPS(m_cir_If, batt_m_cir_If)
BATT_DEFINE_SLICE_OPS(m_cir_Switch, batt_m_cir_Switch)
BATT_DEFINE_SLICE_OPS(m_cir_Case, batt_m_cir_Case)
BATT_DEFINE_SLICE_OPS(m_cir_While, batt_m_cir_While)
BATT_DEFINE_SLICE_OPS(m_cir_For, batt_m_cir_For)
BATT_DEFINE_SLICE_OPS(m_cir_Contract, batt_m_cir_Contract)
BATT_DEFINE_SLICE_OPS(m_cir_Fun, batt_m_cir_Fun)
BATT_DEFINE_SLICE_OPS(m_cir_Uses, batt_m_cir_Uses)
BATT_DEFINE_SLICE_OPS(m_cir_Timing, batt_m_cir_Timing)
BATT_DEFINE_SLICE_OPS(m_cir_Node, batt_m_cir_Node)
BATT_DEFINE_SLICE_OPS(m_cir_PrefixOp, batt_m_cir_PrefixOp)
BATT_DEFINE_SLICE_OPS(m_cir_StmtNode, batt_m_cir_StmtNode)
BATT_DEFINE_SLICE_OPS(m_cir_OptExpr, batt_m_cir_OptExpr)
BATT_DEFINE_SLICE_OPS(m_cir_Else, batt_m_cir_Else)
BATT_DEFINE_SLICE_OPS(m_cir_Return, batt_m_cir_Return)
BATT_DEFINE_SLICE_OPS(m_cir_CheckResult, batt_m_cir_CheckResult)

extern batt_m_util__stack__T_cir_Expr_Stack batt_m_util__stack__T_cir_Expr_make(batt_arena *arena);
extern void batt_m_util__stack__T_cir_Expr_Stack_push(batt_arena *arena, batt_m_util__stack__T_cir_Expr_Stack *self, batt_m_cir_Expr v);
extern batt_opt_m_cir_Expr batt_m_util__stack__T_cir_Expr_Stack_pop(batt_arena *arena, batt_m_util__stack__T_cir_Expr_Stack *self);
extern bool batt_m_cir_VarId_is_none(batt_arena *arena, const batt_m_cir_VarId *self);
extern batt_m_cir_VarId batt_m_cir_no_var(batt_arena *arena);
extern batt_m_cir_Timing batt_m_cir_later(batt_arena *arena, batt_m_cir_Timing a, batt_m_cir_Timing b);
extern bool batt_m_cir_order_matters(batt_arena *arena, batt_m_cir_Timing first, batt_m_cir_Timing second);
extern batt_m_cir_Expr batt_m_cir_named(batt_arena *arena, batt_text name);
extern batt_m_cir_Expr batt_m_cir_text_of(batt_arena *arena, batt_text s);
extern batt_m_cir_Expr batt_m_cir_call(batt_arena *arena, batt_text name, batt_slice_m_cir_Expr args);
extern batt_m_cir_Expr batt_m_cir_checked_call(batt_arena *arena, batt_text name, batt_slice_m_cir_Expr args);
extern batt_m_cir_Expr batt_m_cir_program_call(batt_arena *arena, batt_m_cir_Expr callee, batt_slice_m_cir_Expr args, bool has_place, bool changes);
extern batt_m_cir_Expr batt_m_cir_prefix(batt_arena *arena, batt_m_cir_PrefixOp op, batt_m_cir_Expr x);
extern batt_m_cir_Expr batt_m_cir_next(batt_arena *arena, batt_m_cir_Expr x);
extern batt_m_cir_Expr batt_m_cir_infix(batt_arena *arena, batt_text op, batt_m_cir_Expr left, batt_m_cir_Expr right);
extern batt_m_cir_Expr batt_m_cir_choice(batt_arena *arena, batt_m_cir_Expr cond, batt_m_cir_Expr yes, batt_m_cir_Expr no);
extern batt_m_cir_Expr batt_m_cir_member(batt_arena *arena, batt_m_cir_Expr x, bool arrow, batt_text name);
extern batt_m_cir_Expr batt_m_cir_elem(batt_arena *arena, batt_m_cir_Expr x, batt_m_cir_Expr index);
extern batt_m_cir_Expr batt_m_cir_addr(batt_arena *arena, batt_m_cir_Expr x);
extern batt_m_cir_Expr batt_m_cir_paren(batt_arena *arena, batt_m_cir_Expr x);
extern batt_m_cir_Expr batt_m_cir_struct_lit(batt_arena *arena, batt_text ctype, batt_slice_m_cir_Init inits, bool is_short);
extern batt_m_cir_Expr batt_m_cir_array_lit(batt_arena *arena, batt_text ctype, batt_slice_m_cir_Expr items);
extern batt_m_cir_Expr batt_m_cir_fixed_var(batt_arena *arena, batt_m_cir_VarId id);
extern batt_m_cir_Expr batt_m_cir_mut_var(batt_arena *arena, batt_m_cir_VarId id);
extern void batt_m_cir_push_line_directive(batt_arena *arena, batt_m_util__strbuf_StrBuf *b, bool emit_lines, batt_text file, int64_t line);
extern batt_text batt_m_cir_fmt_decl(batt_arena *arena, batt_text ctype, batt_text name);
extern bool batt_m_cir_uses_var(batt_arena *arena, batt_slice_m_cir_Stmt stmts, batt_m_cir_VarId id);
extern batt_m_cir_CheckResult batt_m_cir_check(batt_arena *arena, batt_m_cir_Fun f);
extern batt_text batt_m_cir_write(batt_arena *arena, batt_m_cir_Fun f, bool emit_lines);
extern batt_slice_text batt_m_cir_param_names(batt_arena *arena, batt_m_cir_Fun f);

