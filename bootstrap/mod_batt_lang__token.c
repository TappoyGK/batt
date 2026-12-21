#include "_batt_plat.h"
#include "mod_batt_lang__token.h"
#include "mod_util__diag.h"


batt_text batt_m_batt_lang__token_kind_name(batt_arena *, batt_m_batt_lang__token_Kind k) {
    {
        batt_m_batt_lang__token_Kind _batt_m_0 = k;
        switch (_batt_m_0) {
        case batt_m_batt_lang__token_Kind_Illegal: {
            return BATT_TEXT("ILLEGAL");
        }
        case batt_m_batt_lang__token_Kind_Eof: {
            return BATT_TEXT("EOF");
        }
        case batt_m_batt_lang__token_Kind_Newline: {
            return BATT_TEXT("newline");
        }
        case batt_m_batt_lang__token_Kind_Ident: {
            return BATT_TEXT("identifier");
        }
        case batt_m_batt_lang__token_Kind_Decimal: {
            return BATT_TEXT("decimal_lit");
        }
        case batt_m_batt_lang__token_Kind_Byte: {
            return BATT_TEXT("byte_lit");
        }
        case batt_m_batt_lang__token_Kind_String: {
            return BATT_TEXT("string_lit");
        }
        case batt_m_batt_lang__token_Kind_InterpStart: {
            return BATT_TEXT("interp_start");
        }
        case batt_m_batt_lang__token_Kind_InterpMid: {
            return BATT_TEXT("interp_mid");
        }
        case batt_m_batt_lang__token_Kind_InterpEnd: {
            return BATT_TEXT("interp_end");
        }
        case batt_m_batt_lang__token_Kind_Arena: {
            return BATT_TEXT("arena");
        }
        case batt_m_batt_lang__token_Kind_As: {
            return BATT_TEXT("as");
        }
        case batt_m_batt_lang__token_Kind_Break: {
            return BATT_TEXT("break");
        }
        case batt_m_batt_lang__token_Kind_Continue: {
            return BATT_TEXT("continue");
        }
        case batt_m_batt_lang__token_Kind_Effect: {
            return BATT_TEXT("effect");
        }
        case batt_m_batt_lang__token_Kind_Else: {
            return BATT_TEXT("else");
        }
        case batt_m_batt_lang__token_Kind_Ensures: {
            return BATT_TEXT("ensures");
        }
        case batt_m_batt_lang__token_Kind_Entry: {
            return BATT_TEXT("entry");
        }
        case batt_m_batt_lang__token_Kind_Enum: {
            return BATT_TEXT("enum");
        }
        case batt_m_batt_lang__token_Kind_False: {
            return BATT_TEXT("false");
        }
        case batt_m_batt_lang__token_Kind_Fn: {
            return BATT_TEXT("fn");
        }
        case batt_m_batt_lang__token_Kind_If: {
            return BATT_TEXT("if");
        }
        case batt_m_batt_lang__token_Kind_Keep: {
            return BATT_TEXT("keep");
        }
        case batt_m_batt_lang__token_Kind_Let: {
            return BATT_TEXT("let");
        }
        case batt_m_batt_lang__token_Kind_Match: {
            return BATT_TEXT("match");
        }
        case batt_m_batt_lang__token_Kind_Mut: {
            return BATT_TEXT("mut");
        }
        case batt_m_batt_lang__token_Kind_New: {
            return BATT_TEXT("new");
        }
        case batt_m_batt_lang__token_Kind_Platform: {
            return BATT_TEXT("platform");
        }
        case batt_m_batt_lang__token_Kind_Requires: {
            return BATT_TEXT("requires");
        }
        case batt_m_batt_lang__token_Kind_Result: {
            return BATT_TEXT("result");
        }
        case batt_m_batt_lang__token_Kind_Return: {
            return BATT_TEXT("return");
        }
        case batt_m_batt_lang__token_Kind_Self: {
            return BATT_TEXT("self");
        }
        case batt_m_batt_lang__token_Kind_Struct: {
            return BATT_TEXT("struct");
        }
        case batt_m_batt_lang__token_Kind_True: {
            return BATT_TEXT("true");
        }
        case batt_m_batt_lang__token_Kind_Type: {
            return BATT_TEXT("type");
        }
        case batt_m_batt_lang__token_Kind_Use: {
            return BATT_TEXT("use");
        }
        case batt_m_batt_lang__token_Kind_Where: {
            return BATT_TEXT("where");
        }
        case batt_m_batt_lang__token_Kind_While: {
            return BATT_TEXT("while");
        }
        case batt_m_batt_lang__token_Kind_Embed: {
            return BATT_TEXT("embed");
        }
        case batt_m_batt_lang__token_Kind_For: {
            return BATT_TEXT("for");
        }
        case batt_m_batt_lang__token_Kind_In: {
            return BATT_TEXT("in");
        }
        case batt_m_batt_lang__token_Kind_Param: {
            return BATT_TEXT("param");
        }
        case batt_m_batt_lang__token_Kind_ExternC: {
            return BATT_TEXT("extern C");
        }
        case batt_m_batt_lang__token_Kind_Impl: {
            return BATT_TEXT("impl");
        }
        case batt_m_batt_lang__token_Kind_Opaque: {
            return BATT_TEXT("opaque");
        }
        case batt_m_batt_lang__token_Kind_Sealed: {
            return BATT_TEXT("sealed");
        }
        case batt_m_batt_lang__token_Kind_FnShape: {
            return BATT_TEXT("fnshape");
        }
        case batt_m_batt_lang__token_Kind_Test: {
            return BATT_TEXT("test");
        }
        case batt_m_batt_lang__token_Kind_Smoke: {
            return BATT_TEXT("smoke");
        }
        case batt_m_batt_lang__token_Kind_Trap: {
            return BATT_TEXT("trap");
        }
        case batt_m_batt_lang__token_Kind_OrKw: {
            return BATT_TEXT("or");
        }
        case batt_m_batt_lang__token_Kind_None: {
            return BATT_TEXT("none");
        }
        case batt_m_batt_lang__token_Kind_Assert: {
            return BATT_TEXT("assert");
        }
        case batt_m_batt_lang__token_Kind_Plus: {
            return BATT_TEXT("+");
        }
        case batt_m_batt_lang__token_Kind_Minus: {
            return BATT_TEXT("-");
        }
        case batt_m_batt_lang__token_Kind_Star: {
            return BATT_TEXT("*");
        }
        case batt_m_batt_lang__token_Kind_Slash: {
            return BATT_TEXT("/");
        }
        case batt_m_batt_lang__token_Kind_Percent: {
            return BATT_TEXT("%");
        }
        case batt_m_batt_lang__token_Kind_Bang: {
            return BATT_TEXT("!");
        }
        case batt_m_batt_lang__token_Kind_Eq: {
            return BATT_TEXT("==");
        }
        case batt_m_batt_lang__token_Kind_Neq: {
            return BATT_TEXT("!=");
        }
        case batt_m_batt_lang__token_Kind_Lt: {
            return BATT_TEXT("<");
        }
        case batt_m_batt_lang__token_Kind_Le: {
            return BATT_TEXT("<=");
        }
        case batt_m_batt_lang__token_Kind_Gt: {
            return BATT_TEXT(">");
        }
        case batt_m_batt_lang__token_Kind_Ge: {
            return BATT_TEXT(">=");
        }
        case batt_m_batt_lang__token_Kind_And: {
            return BATT_TEXT("&&");
        }
        case batt_m_batt_lang__token_Kind_Amp: {
            return BATT_TEXT("&");
        }
        case batt_m_batt_lang__token_Kind_TildeArrow: {
            return BATT_TEXT("~>");
        }
        case batt_m_batt_lang__token_Kind_Or: {
            return BATT_TEXT("||");
        }
        case batt_m_batt_lang__token_Kind_Dot: {
            return BATT_TEXT(".");
        }
        case batt_m_batt_lang__token_Kind_Arrow: {
            return BATT_TEXT("->");
        }
        case batt_m_batt_lang__token_Kind_FatArrow: {
            return BATT_TEXT("=>");
        }
        case batt_m_batt_lang__token_Kind_Hash: {
            return BATT_TEXT("#");
        }
        case batt_m_batt_lang__token_Kind_Assign: {
            return BATT_TEXT("=");
        }
        case batt_m_batt_lang__token_Kind_Colon: {
            return BATT_TEXT(":");
        }
        case batt_m_batt_lang__token_Kind_Semi: {
            return BATT_TEXT(";");
        }
        case batt_m_batt_lang__token_Kind_Comma: {
            return BATT_TEXT(",");
        }
        case batt_m_batt_lang__token_Kind_LParen: {
            return BATT_TEXT("(");
        }
        case batt_m_batt_lang__token_Kind_RParen: {
            return BATT_TEXT(")");
        }
        case batt_m_batt_lang__token_Kind_LBrace: {
            return BATT_TEXT("{");
        }
        case batt_m_batt_lang__token_Kind_RBrace: {
            return BATT_TEXT("}");
        }
        case batt_m_batt_lang__token_Kind_LBrack: {
            return BATT_TEXT("[");
        }
        case batt_m_batt_lang__token_Kind_RBrack: {
            return BATT_TEXT("]");
        }
        case batt_m_batt_lang__token_Kind_Pipe: {
            return BATT_TEXT("|");
        }
        case batt_m_batt_lang__token_Kind_DotDotLt: {
            return BATT_TEXT("..<");
        }
        case batt_m_batt_lang__token_Kind_DotDotEq: {
            return BATT_TEXT("..=");
        }
        case batt_m_batt_lang__token_Kind_Question: {
            return BATT_TEXT("?");
        }
        }
    }
}

batt_m_batt_lang__token_Kind batt_m_batt_lang__token_lookup_ident(batt_arena *, batt_text s) {
    if (batt_text_eq(s, BATT_TEXT("arena"))) {
        return batt_m_batt_lang__token_Kind_Arena;
    }
    if (batt_text_eq(s, BATT_TEXT("as"))) {
        return batt_m_batt_lang__token_Kind_As;
    }
    if (batt_text_eq(s, BATT_TEXT("assert"))) {
        return batt_m_batt_lang__token_Kind_Assert;
    }
    if (batt_text_eq(s, BATT_TEXT("break"))) {
        return batt_m_batt_lang__token_Kind_Break;
    }
    if (batt_text_eq(s, BATT_TEXT("continue"))) {
        return batt_m_batt_lang__token_Kind_Continue;
    }
    if (batt_text_eq(s, BATT_TEXT("effect"))) {
        return batt_m_batt_lang__token_Kind_Effect;
    }
    if (batt_text_eq(s, BATT_TEXT("else"))) {
        return batt_m_batt_lang__token_Kind_Else;
    }
    if (batt_text_eq(s, BATT_TEXT("ensures"))) {
        return batt_m_batt_lang__token_Kind_Ensures;
    }
    if (batt_text_eq(s, BATT_TEXT("entry"))) {
        return batt_m_batt_lang__token_Kind_Entry;
    }
    if (batt_text_eq(s, BATT_TEXT("enum"))) {
        return batt_m_batt_lang__token_Kind_Enum;
    }
    if (batt_text_eq(s, BATT_TEXT("false"))) {
        return batt_m_batt_lang__token_Kind_False;
    }
    if (batt_text_eq(s, BATT_TEXT("fn"))) {
        return batt_m_batt_lang__token_Kind_Fn;
    }
    if (batt_text_eq(s, BATT_TEXT("fnshape"))) {
        return batt_m_batt_lang__token_Kind_FnShape;
    }
    if (batt_text_eq(s, BATT_TEXT("if"))) {
        return batt_m_batt_lang__token_Kind_If;
    }
    if (batt_text_eq(s, BATT_TEXT("impl"))) {
        return batt_m_batt_lang__token_Kind_Impl;
    }
    if (batt_text_eq(s, BATT_TEXT("keep"))) {
        return batt_m_batt_lang__token_Kind_Keep;
    }
    if (batt_text_eq(s, BATT_TEXT("let"))) {
        return batt_m_batt_lang__token_Kind_Let;
    }
    if (batt_text_eq(s, BATT_TEXT("match"))) {
        return batt_m_batt_lang__token_Kind_Match;
    }
    if (batt_text_eq(s, BATT_TEXT("mut"))) {
        return batt_m_batt_lang__token_Kind_Mut;
    }
    if (batt_text_eq(s, BATT_TEXT("new"))) {
        return batt_m_batt_lang__token_Kind_New;
    }
    if (batt_text_eq(s, BATT_TEXT("none"))) {
        return batt_m_batt_lang__token_Kind_None;
    }
    if (batt_text_eq(s, BATT_TEXT("opaque"))) {
        return batt_m_batt_lang__token_Kind_Opaque;
    }
    if (batt_text_eq(s, BATT_TEXT("or"))) {
        return batt_m_batt_lang__token_Kind_OrKw;
    }
    if (batt_text_eq(s, BATT_TEXT("platform"))) {
        return batt_m_batt_lang__token_Kind_Platform;
    }
    if (batt_text_eq(s, BATT_TEXT("requires"))) {
        return batt_m_batt_lang__token_Kind_Requires;
    }
    if (batt_text_eq(s, BATT_TEXT("result"))) {
        return batt_m_batt_lang__token_Kind_Result;
    }
    if (batt_text_eq(s, BATT_TEXT("return"))) {
        return batt_m_batt_lang__token_Kind_Return;
    }
    if (batt_text_eq(s, BATT_TEXT("sealed"))) {
        return batt_m_batt_lang__token_Kind_Sealed;
    }
    if (batt_text_eq(s, BATT_TEXT("self"))) {
        return batt_m_batt_lang__token_Kind_Self;
    }
    if (batt_text_eq(s, BATT_TEXT("smoke"))) {
        return batt_m_batt_lang__token_Kind_Smoke;
    }
    if (batt_text_eq(s, BATT_TEXT("struct"))) {
        return batt_m_batt_lang__token_Kind_Struct;
    }
    if (batt_text_eq(s, BATT_TEXT("test"))) {
        return batt_m_batt_lang__token_Kind_Test;
    }
    if (batt_text_eq(s, BATT_TEXT("trap"))) {
        return batt_m_batt_lang__token_Kind_Trap;
    }
    if (batt_text_eq(s, BATT_TEXT("true"))) {
        return batt_m_batt_lang__token_Kind_True;
    }
    if (batt_text_eq(s, BATT_TEXT("type"))) {
        return batt_m_batt_lang__token_Kind_Type;
    }
    if (batt_text_eq(s, BATT_TEXT("use"))) {
        return batt_m_batt_lang__token_Kind_Use;
    }
    if (batt_text_eq(s, BATT_TEXT("where"))) {
        return batt_m_batt_lang__token_Kind_Where;
    }
    if (batt_text_eq(s, BATT_TEXT("while"))) {
        return batt_m_batt_lang__token_Kind_While;
    }
    if (batt_text_eq(s, BATT_TEXT("embed"))) {
        return batt_m_batt_lang__token_Kind_Embed;
    }
    if (batt_text_eq(s, BATT_TEXT("for"))) {
        return batt_m_batt_lang__token_Kind_For;
    }
    if (batt_text_eq(s, BATT_TEXT("in"))) {
        return batt_m_batt_lang__token_Kind_In;
    }
    if (batt_text_eq(s, BATT_TEXT("param"))) {
        return batt_m_batt_lang__token_Kind_Param;
    }
    return batt_m_batt_lang__token_Kind_Ident;
}
