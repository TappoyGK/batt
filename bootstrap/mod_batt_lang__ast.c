#include "_batt_plat.h"
#include "mod_batt_lang__ast.h"
#include "mod_util__diag.h"
#include "mod_batt_lang__token.h"

#ifndef _BATT_OPT_ptr_m_batt_lang__ast_Expr
#define _BATT_OPT_ptr_m_batt_lang__ast_Expr
typedef struct batt_opt_ptr_m_batt_lang__ast_Expr { bool ok; const batt_m_batt_lang__ast_Expr *value; } batt_opt_ptr_m_batt_lang__ast_Expr;
#endif

static bool batt_m_batt_lang__ast_fn_is_chain_part(batt_arena *arena, const batt_m_batt_lang__ast_Expr *e);
static batt_opt_ptr_m_batt_lang__ast_Expr batt_m_batt_lang__ast_fn_chain_next(batt_arena *arena, const batt_m_batt_lang__ast_Expr *e);

batt_m_util__diag_Pos batt_m_batt_lang__ast_expr_pos(batt_arena *, batt_m_batt_lang__ast_Expr e) {
    {
        batt_m_batt_lang__ast_Expr _batt_m_0 = e;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__ast_Expr_tag_Ident: {
            batt_m_batt_lang__ast_IdentExpr x = _batt_m_0.data.Ident;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Expr_tag_Result: {
            batt_m_util__diag_Pos p = _batt_m_0.data.Result;
            return p;
        }
        case batt_m_batt_lang__ast_Expr_tag_SelfExpr: {
            batt_m_util__diag_Pos p = _batt_m_0.data.SelfExpr;
            return p;
        }
        case batt_m_batt_lang__ast_Expr_tag_NoneLit: {
            batt_m_util__diag_Pos p = _batt_m_0.data.NoneLit;
            return p;
        }
        case batt_m_batt_lang__ast_Expr_tag_Int: {
            batt_m_batt_lang__ast_IntLit x = _batt_m_0.data.Int;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Expr_tag_Byte: {
            batt_m_batt_lang__ast_ByteLit x = _batt_m_0.data.Byte;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Expr_tag_Bool: {
            batt_m_batt_lang__ast_BoolLit x = _batt_m_0.data.Bool;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Expr_tag_String: {
            batt_m_batt_lang__ast_StringLit x = _batt_m_0.data.String;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Expr_tag_Interp: {
            batt_m_batt_lang__ast_InterpExpr x = _batt_m_0.data.Interp;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Expr_tag_Embed: {
            batt_m_batt_lang__ast_EmbedExpr x = _batt_m_0.data.Embed;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Expr_tag_StructLit: {
            batt_m_batt_lang__ast_StructLit x = _batt_m_0.data.StructLit;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Expr_tag_Paren: {
            batt_m_batt_lang__ast_ParenExpr x = _batt_m_0.data.Paren;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Expr_tag_Deref: {
            batt_m_batt_lang__ast_DerefExpr x = _batt_m_0.data.Deref;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Expr_tag_Unary: {
            batt_m_batt_lang__ast_UnaryExpr x = _batt_m_0.data.Unary;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Expr_tag_New: {
            batt_m_batt_lang__ast_NewExpr x = _batt_m_0.data.New;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Expr_tag_NewSlice: {
            batt_m_batt_lang__ast_NewSliceExpr x = _batt_m_0.data.NewSlice;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Expr_tag_Index: {
            batt_m_batt_lang__ast_IndexExpr x = _batt_m_0.data.Index;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Expr_tag_Slice: {
            batt_m_batt_lang__ast_SliceExpr x = _batt_m_0.data.Slice;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Expr_tag_Binary: {
            batt_m_batt_lang__ast_BinaryExpr x = _batt_m_0.data.Binary;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Expr_tag_OrElse: {
            batt_m_batt_lang__ast_OrElseExpr x = _batt_m_0.data.OrElse;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Expr_tag_Selector: {
            batt_m_batt_lang__ast_SelectorExpr x = _batt_m_0.data.Selector;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Expr_tag_Call: {
            batt_m_batt_lang__ast_CallExpr x = _batt_m_0.data.Call;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Expr_tag_AnonFn: {
            batt_m_batt_lang__ast_AnonFnExpr x = _batt_m_0.data.AnonFn;
            return x.pos;
        }
        }
    }
}

int64_t batt_m_batt_lang__ast_chain_len(batt_arena *arena, const batt_m_batt_lang__ast_Expr *e) {
    int64_t n = INT64_C(0);
    const batt_m_batt_lang__ast_Expr *cur = e;
    while (true) {
        batt_opt_ptr_m_batt_lang__ast_Expr _batt_m_0 = batt_m_batt_lang__ast_fn_chain_next(arena, cur);
        if (!_batt_m_0.ok) {
            break;
        }
        const batt_m_batt_lang__ast_Expr *x = _batt_m_0.value;
        cur = x;
        n = batt_add_i64(n, INT64_C(1));
    }
    {
        int64_t _batt_result = n;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((_batt_result >= INT64_C(0)), "ensures failed: chain_len");
#endif
        return _batt_result;
    }
}

const batt_m_batt_lang__ast_Expr * batt_m_batt_lang__ast_chain_at(batt_arena *arena, const batt_m_batt_lang__ast_Expr *e, int64_t n) {
    const batt_m_batt_lang__ast_Expr *cur = e;
    {
        int64_t _batt_e_0 = n;
        for (int64_t _batt_i_0 = INT64_C(0); _batt_i_0 < _batt_e_0; _batt_i_0++) {
            batt_opt_ptr_m_batt_lang__ast_Expr _batt_or_1 = batt_m_batt_lang__ast_fn_chain_next(arena, cur);
            const batt_m_batt_lang__ast_Expr *_batt_orv_1 = _batt_or_1.ok ? _batt_or_1.value : cur;
            cur = _batt_orv_1;
        }
    }
    return cur;
}

batt_opt_ptr_m_batt_lang__ast_Expr batt_m_batt_lang__ast_field_owner(batt_arena *, const batt_m_batt_lang__ast_Expr *e) {
    {
        const batt_m_batt_lang__ast_Expr *_batt_m_0 = e;
        if (_batt_m_0->tag == batt_m_batt_lang__ast_Expr_tag_Selector) {
            batt_m_batt_lang__ast_SelectorExpr s = _batt_m_0->data.Selector;
            if ((!s.arrow && !s.mutate) && !s.effect_op) {
                return (batt_opt_ptr_m_batt_lang__ast_Expr){ .ok = true, .value = s.x };
            }
        }
    }
    return (batt_opt_ptr_m_batt_lang__ast_Expr){ .ok = false };
}

batt_slice_m_batt_lang__ast_OrElseExpr batt_m_batt_lang__ast_or_chain(batt_arena *arena, batt_m_batt_lang__ast_OrElseExpr e) {
    int64_t n = INT64_C(1);
    batt_m_batt_lang__ast_OrElseExpr last = e;
    while (true) {
        const batt_m_batt_lang__ast_Expr *_batt_m_0 = last.fallback;
        if (_batt_m_0->tag != batt_m_batt_lang__ast_Expr_tag_OrElse) {
            break;
        }
        batt_m_batt_lang__ast_OrElseExpr next = _batt_m_0->data.OrElse;
        last = next;
        n = batt_add_i64(n, INT64_C(1));
    }
    batt_mut_slice_m_batt_lang__ast_OrElseExpr parts = _batt_new_slice_fill_m_batt_lang__ast_OrElseExpr(arena, e, n, __FILE__, __LINE__);
    {
        int64_t _batt_e_1 = n;
        for (int64_t i = INT64_C(1); i < _batt_e_1; i++) {
            {
                const batt_m_batt_lang__ast_Expr *_batt_m_2 = _batt_mut_slice_ptr_m_batt_lang__ast_OrElseExpr(parts, batt_sub_i64(i, INT64_C(1)), __FILE__, __LINE__)->fallback;
                if (_batt_m_2->tag == batt_m_batt_lang__ast_Expr_tag_OrElse) {
                    batt_m_batt_lang__ast_OrElseExpr next = _batt_m_2->data.OrElse;
                    _batt_mut_slice_set_m_batt_lang__ast_OrElseExpr(parts, i, next, __FILE__, __LINE__);
                }
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_OrElseExpr _batt_result = _batt_as_ro_slice_m_batt_lang__ast_OrElseExpr(parts);
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((int64_t)_batt_result->len > INT64_C(0)), "ensures failed: or_chain");
#endif
        return _batt_result;
    }
}

batt_m_util__diag_Pos batt_m_batt_lang__ast_stmt_pos(batt_arena *, batt_m_batt_lang__ast_Stmt s) {
    {
        batt_m_batt_lang__ast_Stmt _batt_m_0 = s;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__ast_Stmt_tag_Let: {
            batt_m_batt_lang__ast_LetStmt x = _batt_m_0.data.Let;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Stmt_tag_LetElse: {
            batt_m_batt_lang__ast_LetElseStmt x = _batt_m_0.data.LetElse;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Assign: {
            batt_m_batt_lang__ast_AssignStmt x = _batt_m_0.data.Assign;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Stmt_tag_If: {
            batt_m_batt_lang__ast_IfStmt x = _batt_m_0.data.If;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Stmt_tag_IfLet: {
            batt_m_batt_lang__ast_IfLetStmt x = _batt_m_0.data.IfLet;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Stmt_tag_While: {
            batt_m_batt_lang__ast_WhileStmt x = _batt_m_0.data.While;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Stmt_tag_For: {
            batt_m_batt_lang__ast_ForStmt x = _batt_m_0.data.For;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Match: {
            batt_m_batt_lang__ast_MatchStmt x = _batt_m_0.data.Match;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Break: {
            batt_m_util__diag_Pos p = _batt_m_0.data.Break;
            return p;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Continue: {
            batt_m_util__diag_Pos p = _batt_m_0.data.Continue;
            return p;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Call: {
            batt_m_batt_lang__ast_CallStmt x = _batt_m_0.data.Call;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Return: {
            batt_m_batt_lang__ast_ReturnStmt x = _batt_m_0.data.Return;
            return x.pos;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Assert: {
            batt_m_batt_lang__ast_AssertStmt x = _batt_m_0.data.Assert;
            return x.pos;
        }
        }
    }
}

static bool batt_m_batt_lang__ast_fn_is_chain_part(batt_arena *, const batt_m_batt_lang__ast_Expr *e) {
    {
        const batt_m_batt_lang__ast_Expr *_batt_m_0 = e;
        switch (_batt_m_0->tag) {
        case batt_m_batt_lang__ast_Expr_tag_Binary:
        case batt_m_batt_lang__ast_Expr_tag_Index:
        case batt_m_batt_lang__ast_Expr_tag_Slice:
        case batt_m_batt_lang__ast_Expr_tag_Call: {
            return true;
        }
        case batt_m_batt_lang__ast_Expr_tag_Selector: {
            batt_m_batt_lang__ast_SelectorExpr s = _batt_m_0->data.Selector;
            {
                const batt_m_batt_lang__ast_Expr *_batt_m_1 = s.x;
                if (_batt_m_1->tag == batt_m_batt_lang__ast_Expr_tag_Ident) {
                    return s.arrow;
                }
            }
            return true;
        }
        default: {
            return false;
        }
        }
    }
}

static batt_opt_ptr_m_batt_lang__ast_Expr batt_m_batt_lang__ast_fn_chain_next(batt_arena *arena, const batt_m_batt_lang__ast_Expr *e) {
    const batt_m_batt_lang__ast_Expr *x = e;
    {
        const batt_m_batt_lang__ast_Expr *_batt_m_0 = e;
        switch (_batt_m_0->tag) {
        case batt_m_batt_lang__ast_Expr_tag_Binary: {
            batt_m_batt_lang__ast_BinaryExpr b = _batt_m_0->data.Binary;
            x = b.left;
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_Index: {
            batt_m_batt_lang__ast_IndexExpr i = _batt_m_0->data.Index;
            x = i.x;
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_Slice: {
            batt_m_batt_lang__ast_SliceExpr s = _batt_m_0->data.Slice;
            x = s.x;
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_Selector: {
            batt_m_batt_lang__ast_SelectorExpr s = _batt_m_0->data.Selector;
            if (s.mutate || s.effect_op) {
                return (batt_opt_ptr_m_batt_lang__ast_Expr){ .ok = false };
            }
            x = s.x;
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_Call: {
            batt_m_batt_lang__ast_CallExpr c = _batt_m_0->data.Call;
            x = c.callee;
            {
                const batt_m_batt_lang__ast_Expr *_batt_m_1 = c.callee;
                if (_batt_m_1->tag == batt_m_batt_lang__ast_Expr_tag_Selector) {
                    batt_m_batt_lang__ast_SelectorExpr s = _batt_m_1->data.Selector;
                    x = s.x;
                }
            }
            break;
        }
        default: {
            return (batt_opt_ptr_m_batt_lang__ast_Expr){ .ok = false };
        }
        }
    }
    if (!batt_m_batt_lang__ast_fn_is_chain_part(arena, x)) {
        return (batt_opt_ptr_m_batt_lang__ast_Expr){ .ok = false };
    }
    return (batt_opt_ptr_m_batt_lang__ast_Expr){ .ok = true, .value = x };
}
