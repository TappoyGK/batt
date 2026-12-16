#include "_batt_plat.h"
#include "mod_token.h"
#include "mod_diag.h"


batt_text batt_m_token_kind_name(batt_arena *arena, batt_m_token_Kind k) {
    (void)arena;
    {
        batt_m_token_Kind _batt_m_0 = k;
        switch (_batt_m_0) {
        case batt_m_token_Kind_Illegal: {
            return BATT_TEXT("ILLEGAL");
            break;
        }
        case batt_m_token_Kind_Eof: {
            return BATT_TEXT("EOF");
            break;
        }
        case batt_m_token_Kind_Newline: {
            return BATT_TEXT("newline");
            break;
        }
        case batt_m_token_Kind_Ident: {
            return BATT_TEXT("identifier");
            break;
        }
        case batt_m_token_Kind_Decimal: {
            return BATT_TEXT("decimal_lit");
            break;
        }
        case batt_m_token_Kind_Byte: {
            return BATT_TEXT("byte_lit");
            break;
        }
        case batt_m_token_Kind_String: {
            return BATT_TEXT("string_lit");
            break;
        }
        case batt_m_token_Kind_InterpStart: {
            return BATT_TEXT("interp_start");
            break;
        }
        case batt_m_token_Kind_InterpMid: {
            return BATT_TEXT("interp_mid");
            break;
        }
        case batt_m_token_Kind_InterpEnd: {
            return BATT_TEXT("interp_end");
            break;
        }
        case batt_m_token_Kind_Arena: {
            return BATT_TEXT("arena");
            break;
        }
        case batt_m_token_Kind_As: {
            return BATT_TEXT("as");
            break;
        }
        case batt_m_token_Kind_Break: {
            return BATT_TEXT("break");
            break;
        }
        case batt_m_token_Kind_Continue: {
            return BATT_TEXT("continue");
            break;
        }
        case batt_m_token_Kind_Effect: {
            return BATT_TEXT("effect");
            break;
        }
        case batt_m_token_Kind_Else: {
            return BATT_TEXT("else");
            break;
        }
        case batt_m_token_Kind_Ensures: {
            return BATT_TEXT("ensures");
            break;
        }
        case batt_m_token_Kind_Entry: {
            return BATT_TEXT("entry");
            break;
        }
        case batt_m_token_Kind_Enum: {
            return BATT_TEXT("enum");
            break;
        }
        case batt_m_token_Kind_False: {
            return BATT_TEXT("false");
            break;
        }
        case batt_m_token_Kind_Fn: {
            return BATT_TEXT("fn");
            break;
        }
        case batt_m_token_Kind_If: {
            return BATT_TEXT("if");
            break;
        }
        case batt_m_token_Kind_Keep: {
            return BATT_TEXT("keep");
            break;
        }
        case batt_m_token_Kind_Let: {
            return BATT_TEXT("let");
            break;
        }
        case batt_m_token_Kind_Match: {
            return BATT_TEXT("match");
            break;
        }
        case batt_m_token_Kind_Mut: {
            return BATT_TEXT("mut");
            break;
        }
        case batt_m_token_Kind_New: {
            return BATT_TEXT("new");
            break;
        }
        case batt_m_token_Kind_Platform: {
            return BATT_TEXT("platform");
            break;
        }
        case batt_m_token_Kind_Requires: {
            return BATT_TEXT("requires");
            break;
        }
        case batt_m_token_Kind_Result: {
            return BATT_TEXT("result");
            break;
        }
        case batt_m_token_Kind_Return: {
            return BATT_TEXT("return");
            break;
        }
        case batt_m_token_Kind_Self: {
            return BATT_TEXT("self");
            break;
        }
        case batt_m_token_Kind_Struct: {
            return BATT_TEXT("struct");
            break;
        }
        case batt_m_token_Kind_True: {
            return BATT_TEXT("true");
            break;
        }
        case batt_m_token_Kind_Type: {
            return BATT_TEXT("type");
            break;
        }
        case batt_m_token_Kind_Use: {
            return BATT_TEXT("use");
            break;
        }
        case batt_m_token_Kind_Where: {
            return BATT_TEXT("where");
            break;
        }
        case batt_m_token_Kind_While: {
            return BATT_TEXT("while");
            break;
        }
        case batt_m_token_Kind_Plus: {
            return BATT_TEXT("+");
            break;
        }
        case batt_m_token_Kind_Minus: {
            return BATT_TEXT("-");
            break;
        }
        case batt_m_token_Kind_Star: {
            return BATT_TEXT("*");
            break;
        }
        case batt_m_token_Kind_Slash: {
            return BATT_TEXT("/");
            break;
        }
        case batt_m_token_Kind_Percent: {
            return BATT_TEXT("%");
            break;
        }
        case batt_m_token_Kind_Bang: {
            return BATT_TEXT("!");
            break;
        }
        case batt_m_token_Kind_Eq: {
            return BATT_TEXT("==");
            break;
        }
        case batt_m_token_Kind_Neq: {
            return BATT_TEXT("!=");
            break;
        }
        case batt_m_token_Kind_Lt: {
            return BATT_TEXT("<");
            break;
        }
        case batt_m_token_Kind_Le: {
            return BATT_TEXT("<=");
            break;
        }
        case batt_m_token_Kind_Gt: {
            return BATT_TEXT(">");
            break;
        }
        case batt_m_token_Kind_Ge: {
            return BATT_TEXT(">=");
            break;
        }
        case batt_m_token_Kind_And: {
            return BATT_TEXT("&&");
            break;
        }
        case batt_m_token_Kind_Or: {
            return BATT_TEXT("||");
            break;
        }
        case batt_m_token_Kind_Dot: {
            return BATT_TEXT(".");
            break;
        }
        case batt_m_token_Kind_Arrow: {
            return BATT_TEXT("->");
            break;
        }
        case batt_m_token_Kind_FatArrow: {
            return BATT_TEXT("=>");
            break;
        }
        case batt_m_token_Kind_Hash: {
            return BATT_TEXT("#");
            break;
        }
        case batt_m_token_Kind_Assign: {
            return BATT_TEXT("=");
            break;
        }
        case batt_m_token_Kind_Colon: {
            return BATT_TEXT(":");
            break;
        }
        case batt_m_token_Kind_Semi: {
            return BATT_TEXT(";");
            break;
        }
        case batt_m_token_Kind_Comma: {
            return BATT_TEXT(",");
            break;
        }
        case batt_m_token_Kind_LParen: {
            return BATT_TEXT("(");
            break;
        }
        case batt_m_token_Kind_RParen: {
            return BATT_TEXT(")");
            break;
        }
        case batt_m_token_Kind_LBrace: {
            return BATT_TEXT("{");
            break;
        }
        case batt_m_token_Kind_RBrace: {
            return BATT_TEXT("}");
            break;
        }
        case batt_m_token_Kind_LBrack: {
            return BATT_TEXT("[");
            break;
        }
        case batt_m_token_Kind_RBrack: {
            return BATT_TEXT("]");
            break;
        }
        case batt_m_token_Kind_Pipe: {
            return BATT_TEXT("|");
            break;
        }
        }
    }
}

batt_m_token_Kind batt_m_token_lookup_ident(batt_arena *arena, batt_text s) {
    (void)arena;
    if (batt_text_eq(s, BATT_TEXT("arena"))) {
        return batt_m_token_Kind_Arena;
    }
    if (batt_text_eq(s, BATT_TEXT("as"))) {
        return batt_m_token_Kind_As;
    }
    if (batt_text_eq(s, BATT_TEXT("break"))) {
        return batt_m_token_Kind_Break;
    }
    if (batt_text_eq(s, BATT_TEXT("continue"))) {
        return batt_m_token_Kind_Continue;
    }
    if (batt_text_eq(s, BATT_TEXT("effect"))) {
        return batt_m_token_Kind_Effect;
    }
    if (batt_text_eq(s, BATT_TEXT("else"))) {
        return batt_m_token_Kind_Else;
    }
    if (batt_text_eq(s, BATT_TEXT("ensures"))) {
        return batt_m_token_Kind_Ensures;
    }
    if (batt_text_eq(s, BATT_TEXT("entry"))) {
        return batt_m_token_Kind_Entry;
    }
    if (batt_text_eq(s, BATT_TEXT("enum"))) {
        return batt_m_token_Kind_Enum;
    }
    if (batt_text_eq(s, BATT_TEXT("false"))) {
        return batt_m_token_Kind_False;
    }
    if (batt_text_eq(s, BATT_TEXT("fn"))) {
        return batt_m_token_Kind_Fn;
    }
    if (batt_text_eq(s, BATT_TEXT("if"))) {
        return batt_m_token_Kind_If;
    }
    if (batt_text_eq(s, BATT_TEXT("keep"))) {
        return batt_m_token_Kind_Keep;
    }
    if (batt_text_eq(s, BATT_TEXT("let"))) {
        return batt_m_token_Kind_Let;
    }
    if (batt_text_eq(s, BATT_TEXT("match"))) {
        return batt_m_token_Kind_Match;
    }
    if (batt_text_eq(s, BATT_TEXT("mut"))) {
        return batt_m_token_Kind_Mut;
    }
    if (batt_text_eq(s, BATT_TEXT("new"))) {
        return batt_m_token_Kind_New;
    }
    if (batt_text_eq(s, BATT_TEXT("platform"))) {
        return batt_m_token_Kind_Platform;
    }
    if (batt_text_eq(s, BATT_TEXT("requires"))) {
        return batt_m_token_Kind_Requires;
    }
    if (batt_text_eq(s, BATT_TEXT("result"))) {
        return batt_m_token_Kind_Result;
    }
    if (batt_text_eq(s, BATT_TEXT("return"))) {
        return batt_m_token_Kind_Return;
    }
    if (batt_text_eq(s, BATT_TEXT("self"))) {
        return batt_m_token_Kind_Self;
    }
    if (batt_text_eq(s, BATT_TEXT("struct"))) {
        return batt_m_token_Kind_Struct;
    }
    if (batt_text_eq(s, BATT_TEXT("true"))) {
        return batt_m_token_Kind_True;
    }
    if (batt_text_eq(s, BATT_TEXT("type"))) {
        return batt_m_token_Kind_Type;
    }
    if (batt_text_eq(s, BATT_TEXT("use"))) {
        return batt_m_token_Kind_Use;
    }
    if (batt_text_eq(s, BATT_TEXT("where"))) {
        return batt_m_token_Kind_Where;
    }
    if (batt_text_eq(s, BATT_TEXT("while"))) {
        return batt_m_token_Kind_While;
    }
    return batt_m_token_Kind_Ident;
}
