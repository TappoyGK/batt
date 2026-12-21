#include "_batt_plat.h"
#include "mod_batt_lang__ast.h"
#include "mod_util__diag.h"
#include "mod_batt_lang__token.h"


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
        case batt_m_batt_lang__ast_Expr_tag_Keep: {
            batt_m_batt_lang__ast_KeepExpr x = _batt_m_0.data.Keep;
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
        case batt_m_batt_lang__ast_Stmt_tag_Arena: {
            batt_m_batt_lang__ast_ArenaStmt x = _batt_m_0.data.Arena;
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
