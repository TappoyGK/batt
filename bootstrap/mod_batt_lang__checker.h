#pragma once
#include "_batt_plat.h"
#include "mod_batt_lang__ast.h"
#include "mod_util__diag.h"
#include "mod_batt_lang__loader.h"
#include "mod_batt_lang__token.h"

typedef struct batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap;
typedef struct batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_Entry batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_Entry;
typedef struct batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap;
typedef struct batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_Entry batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_Entry;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_Chunk;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_OptChunk batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_OptChunk;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_OptChunk batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_OptChunk;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_Chunk;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_OptChunk batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_OptChunk;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_Chunk;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_OptChunk batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_OptChunk;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_Chunk;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_OptChunk batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_OptChunk;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_Chunk;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_OptChunk batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_OptChunk;
typedef struct batt_m_batt_lang__checker_TypeId batt_m_batt_lang__checker_TypeId;
typedef struct batt_m_batt_lang__checker_FuncId batt_m_batt_lang__checker_FuncId;
typedef struct batt_m_batt_lang__checker_ModuleId batt_m_batt_lang__checker_ModuleId;
typedef struct batt_m_batt_lang__checker_ExprId batt_m_batt_lang__checker_ExprId;
typedef struct batt_m_batt_lang__checker_StmtId batt_m_batt_lang__checker_StmtId;
typedef struct batt_m_batt_lang__checker_BlockId batt_m_batt_lang__checker_BlockId;
typedef struct batt_m_batt_lang__checker_LocalId batt_m_batt_lang__checker_LocalId;
typedef struct batt_m_batt_lang__checker_ParamId batt_m_batt_lang__checker_ParamId;
typedef struct batt_m_batt_lang__checker_VarId batt_m_batt_lang__checker_VarId;
typedef struct batt_m_batt_lang__checker_Ref batt_m_batt_lang__checker_Ref;
typedef struct batt_m_batt_lang__checker_FieldInfo batt_m_batt_lang__checker_FieldInfo;
typedef struct batt_m_batt_lang__checker_EnumValueInfo batt_m_batt_lang__checker_EnumValueInfo;
typedef struct batt_m_batt_lang__checker_VariantInfo batt_m_batt_lang__checker_VariantInfo;
typedef struct batt_m_batt_lang__checker_ResolvedSig batt_m_batt_lang__checker_ResolvedSig;
typedef struct batt_m_batt_lang__checker_OpInfo batt_m_batt_lang__checker_OpInfo;
typedef struct batt_m_batt_lang__checker_NamedType batt_m_batt_lang__checker_NamedType;
typedef struct batt_m_batt_lang__checker_IrExpr batt_m_batt_lang__checker_IrExpr;
typedef struct batt_m_batt_lang__checker_IrVariant batt_m_batt_lang__checker_IrVariant;
typedef struct batt_m_batt_lang__checker_IrFieldInit batt_m_batt_lang__checker_IrFieldInit;
typedef struct batt_m_batt_lang__checker_IrInterp batt_m_batt_lang__checker_IrInterp;
typedef struct batt_m_batt_lang__checker_IrInterpValue batt_m_batt_lang__checker_IrInterpValue;
typedef struct batt_m_batt_lang__checker_IrNew batt_m_batt_lang__checker_IrNew;
typedef struct batt_m_batt_lang__checker_IrSliceOf batt_m_batt_lang__checker_IrSliceOf;
typedef struct batt_m_batt_lang__checker_IrSliceFill batt_m_batt_lang__checker_IrSliceFill;
typedef struct batt_m_batt_lang__checker_IrBinary batt_m_batt_lang__checker_IrBinary;
typedef struct batt_m_batt_lang__checker_IrOrElse batt_m_batt_lang__checker_IrOrElse;
typedef struct batt_m_batt_lang__checker_IrIndex batt_m_batt_lang__checker_IrIndex;
typedef struct batt_m_batt_lang__checker_IrSub batt_m_batt_lang__checker_IrSub;
typedef struct batt_m_batt_lang__checker_IrField batt_m_batt_lang__checker_IrField;
typedef struct batt_m_batt_lang__checker_IrCall batt_m_batt_lang__checker_IrCall;
typedef struct batt_m_batt_lang__checker_IrValueCall batt_m_batt_lang__checker_IrValueCall;
typedef struct batt_m_batt_lang__checker_IrMethod batt_m_batt_lang__checker_IrMethod;
typedef struct batt_m_batt_lang__checker_IrOpCall batt_m_batt_lang__checker_IrOpCall;
typedef struct batt_m_batt_lang__checker_IrSliceCall batt_m_batt_lang__checker_IrSliceCall;
typedef struct batt_m_batt_lang__checker_IrPush batt_m_batt_lang__checker_IrPush;
typedef struct batt_m_batt_lang__checker_IrInspect batt_m_batt_lang__checker_IrInspect;
typedef struct batt_m_batt_lang__checker_IrCond batt_m_batt_lang__checker_IrCond;
typedef struct batt_m_batt_lang__checker_IrPaths batt_m_batt_lang__checker_IrPaths;
typedef struct batt_m_batt_lang__checker_IrBody batt_m_batt_lang__checker_IrBody;
typedef struct batt_m_batt_lang__checker_IrBlock batt_m_batt_lang__checker_IrBlock;
typedef struct batt_m_batt_lang__checker_IrLocal batt_m_batt_lang__checker_IrLocal;
typedef struct batt_m_batt_lang__checker_IrAnonFn batt_m_batt_lang__checker_IrAnonFn;
typedef struct batt_m_batt_lang__checker_IrStmt batt_m_batt_lang__checker_IrStmt;
typedef struct batt_m_batt_lang__checker_IrLet batt_m_batt_lang__checker_IrLet;
typedef struct batt_m_batt_lang__checker_IrAssign batt_m_batt_lang__checker_IrAssign;
typedef struct batt_m_batt_lang__checker_IrAssert batt_m_batt_lang__checker_IrAssert;
typedef struct batt_m_batt_lang__checker_IrIf batt_m_batt_lang__checker_IrIf;
typedef struct batt_m_batt_lang__checker_IrWhile batt_m_batt_lang__checker_IrWhile;
typedef struct batt_m_batt_lang__checker_IrRange batt_m_batt_lang__checker_IrRange;
typedef struct batt_m_batt_lang__checker_IrEach batt_m_batt_lang__checker_IrEach;
typedef struct batt_m_batt_lang__checker_IrSome batt_m_batt_lang__checker_IrSome;
typedef struct batt_m_batt_lang__checker_IrItem batt_m_batt_lang__checker_IrItem;
typedef struct batt_m_batt_lang__checker_IrArm batt_m_batt_lang__checker_IrArm;
typedef struct batt_m_batt_lang__checker_IrIfLet batt_m_batt_lang__checker_IrIfLet;
typedef struct batt_m_batt_lang__checker_IrLetElse batt_m_batt_lang__checker_IrLetElse;
typedef struct batt_m_batt_lang__checker_IrReturnAs batt_m_batt_lang__checker_IrReturnAs;
typedef struct batt_m_batt_lang__checker_IrItemPair batt_m_batt_lang__checker_IrItemPair;
typedef struct batt_m_batt_lang__checker_IrMatch batt_m_batt_lang__checker_IrMatch;
typedef struct batt_m_batt_lang__checker_EntryInfo batt_m_batt_lang__checker_EntryInfo;
typedef struct batt_m_batt_lang__checker_FuncInfo batt_m_batt_lang__checker_FuncInfo;
typedef struct batt_m_batt_lang__checker_EffectInfo batt_m_batt_lang__checker_EffectInfo;
typedef struct batt_m_batt_lang__checker_ModuleInfo batt_m_batt_lang__checker_ModuleInfo;
typedef struct batt_m_batt_lang__checker_ModuleNames batt_m_batt_lang__checker_ModuleNames;
typedef struct batt_m_batt_lang__checker_TestInfo batt_m_batt_lang__checker_TestInfo;
typedef struct batt_m_batt_lang__checker_Types batt_m_batt_lang__checker_Types;
typedef struct batt_m_batt_lang__checker_Funcs batt_m_batt_lang__checker_Funcs;
typedef struct batt_m_batt_lang__checker_Modules batt_m_batt_lang__checker_Modules;
typedef struct batt_m_batt_lang__checker_IrExprs batt_m_batt_lang__checker_IrExprs;
typedef struct batt_m_batt_lang__checker_CheckedProgram batt_m_batt_lang__checker_CheckedProgram;
typedef enum batt_m_batt_lang__checker_TypeKind : int32_t {
    batt_m_batt_lang__checker_TypeKind_Bool = 0,
    batt_m_batt_lang__checker_TypeKind_U8 = 1,
    batt_m_batt_lang__checker_TypeKind_I64 = 2,
    batt_m_batt_lang__checker_TypeKind_Text = 3,
    batt_m_batt_lang__checker_TypeKind_Effect = 5,
    batt_m_batt_lang__checker_TypeKind_Struct = 6,
    batt_m_batt_lang__checker_TypeKind_IntEnum = 7,
    batt_m_batt_lang__checker_TypeKind_TaggedEnum = 8,
    batt_m_batt_lang__checker_TypeKind_Refined = 9,
    batt_m_batt_lang__checker_TypeKind_FnShape = 10,
} batt_m_batt_lang__checker_TypeKind;
typedef struct batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_Type;
typedef struct batt_m_batt_lang__checker_Expected batt_m_batt_lang__checker_Expected;
typedef struct batt_m_batt_lang__checker_IrCheck batt_m_batt_lang__checker_IrCheck;
typedef enum batt_m_batt_lang__checker_TypeAssume : int32_t {
    batt_m_batt_lang__checker_TypeAssume_None = 0,
    batt_m_batt_lang__checker_TypeAssume_Unmut = 1,
    batt_m_batt_lang__checker_TypeAssume_Mut = 2,
    batt_m_batt_lang__checker_TypeAssume_UnmutRef = 3,
    batt_m_batt_lang__checker_TypeAssume_MutRef = 4,
} batt_m_batt_lang__checker_TypeAssume;
typedef struct batt_m_batt_lang__checker_IrNode batt_m_batt_lang__checker_IrNode;
typedef struct batt_m_batt_lang__checker_IrToText batt_m_batt_lang__checker_IrToText;
typedef struct batt_m_batt_lang__checker_IrBound batt_m_batt_lang__checker_IrBound;
typedef enum batt_m_batt_lang__checker_SliceOp : int32_t {
    batt_m_batt_lang__checker_SliceOp_Len = 0,
    batt_m_batt_lang__checker_SliceOp_Cap = 1,
    batt_m_batt_lang__checker_SliceOp_IsEmpty = 2,
    batt_m_batt_lang__checker_SliceOp_First = 3,
    batt_m_batt_lang__checker_SliceOp_Last = 4,
    batt_m_batt_lang__checker_SliceOp_ToText = 5,
    batt_m_batt_lang__checker_SliceOp_Inspect = 6,
} batt_m_batt_lang__checker_SliceOp;
typedef struct batt_m_batt_lang__checker_Condition batt_m_batt_lang__checker_Condition;
typedef struct batt_m_batt_lang__checker_IrStep batt_m_batt_lang__checker_IrStep;
typedef struct batt_m_batt_lang__checker_IrStmtNode batt_m_batt_lang__checker_IrStmtNode;
typedef struct batt_m_batt_lang__checker_IrElse batt_m_batt_lang__checker_IrElse;
typedef struct batt_m_batt_lang__checker_IrReturn batt_m_batt_lang__checker_IrReturn;
typedef struct batt_m_batt_lang__checker_IrPattern batt_m_batt_lang__checker_IrPattern;
typedef struct batt_m_batt_lang__checker_IrRest batt_m_batt_lang__checker_IrRest;
typedef struct batt_m_batt_lang__checker_FuncBody batt_m_batt_lang__checker_FuncBody;
typedef struct batt_m_batt_lang__checker_CheckResult batt_m_batt_lang__checker_CheckResult;
BATT_DECLARE_SLICE(m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap, batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap)
BATT_DECLARE_SLICE(m_util__text_hash_map__V_batt_lang__checker_TypeId_Entry, batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_Entry)
BATT_DECLARE_SLICE(m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap, batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap)
BATT_DECLARE_SLICE(m_util__text_hash_map__V_batt_lang__checker_FuncId_Entry, batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_Entry)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_TypeId_Chunk, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_Chunk)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_TypeId_OptChunk, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_OptChunk)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_FuncId_OptChunk, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_OptChunk)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain, batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_IrStmt_Chunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_Chunk)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain, batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_IrStmt_OptChunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_OptChunk)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_IrBlock_Chunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_Chunk)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain, batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_IrBlock_OptChunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_OptChunk)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_IrLocal_Chunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_Chunk)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain, batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_IrLocal_OptChunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_OptChunk)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_Chunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_Chunk)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain, batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_OptChunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_OptChunk)
BATT_DECLARE_SLICE(m_batt_lang__checker_TypeId, batt_m_batt_lang__checker_TypeId)
BATT_DECLARE_SLICE(m_batt_lang__checker_FuncId, batt_m_batt_lang__checker_FuncId)
BATT_DECLARE_SLICE(m_batt_lang__checker_ModuleId, batt_m_batt_lang__checker_ModuleId)
BATT_DECLARE_SLICE(m_batt_lang__checker_ExprId, batt_m_batt_lang__checker_ExprId)
BATT_DECLARE_SLICE(m_batt_lang__checker_StmtId, batt_m_batt_lang__checker_StmtId)
BATT_DECLARE_SLICE(m_batt_lang__checker_BlockId, batt_m_batt_lang__checker_BlockId)
BATT_DECLARE_SLICE(m_batt_lang__checker_LocalId, batt_m_batt_lang__checker_LocalId)
BATT_DECLARE_SLICE(m_batt_lang__checker_ParamId, batt_m_batt_lang__checker_ParamId)
BATT_DECLARE_SLICE(m_batt_lang__checker_VarId, batt_m_batt_lang__checker_VarId)
BATT_DECLARE_SLICE(m_batt_lang__checker_Ref, batt_m_batt_lang__checker_Ref)
BATT_DECLARE_SLICE(m_batt_lang__checker_FieldInfo, batt_m_batt_lang__checker_FieldInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_EnumValueInfo, batt_m_batt_lang__checker_EnumValueInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_VariantInfo, batt_m_batt_lang__checker_VariantInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_ResolvedSig, batt_m_batt_lang__checker_ResolvedSig)
BATT_DECLARE_SLICE(m_batt_lang__checker_OpInfo, batt_m_batt_lang__checker_OpInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_NamedType, batt_m_batt_lang__checker_NamedType)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrExpr, batt_m_batt_lang__checker_IrExpr)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrVariant, batt_m_batt_lang__checker_IrVariant)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrFieldInit, batt_m_batt_lang__checker_IrFieldInit)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrInterp, batt_m_batt_lang__checker_IrInterp)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrInterpValue, batt_m_batt_lang__checker_IrInterpValue)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrNew, batt_m_batt_lang__checker_IrNew)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrSliceOf, batt_m_batt_lang__checker_IrSliceOf)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrSliceFill, batt_m_batt_lang__checker_IrSliceFill)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrBinary, batt_m_batt_lang__checker_IrBinary)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrOrElse, batt_m_batt_lang__checker_IrOrElse)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrIndex, batt_m_batt_lang__checker_IrIndex)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrSub, batt_m_batt_lang__checker_IrSub)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrField, batt_m_batt_lang__checker_IrField)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrCall, batt_m_batt_lang__checker_IrCall)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrValueCall, batt_m_batt_lang__checker_IrValueCall)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrMethod, batt_m_batt_lang__checker_IrMethod)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrOpCall, batt_m_batt_lang__checker_IrOpCall)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrSliceCall, batt_m_batt_lang__checker_IrSliceCall)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrPush, batt_m_batt_lang__checker_IrPush)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrInspect, batt_m_batt_lang__checker_IrInspect)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrCond, batt_m_batt_lang__checker_IrCond)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrPaths, batt_m_batt_lang__checker_IrPaths)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrBody, batt_m_batt_lang__checker_IrBody)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrBlock, batt_m_batt_lang__checker_IrBlock)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrLocal, batt_m_batt_lang__checker_IrLocal)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrAnonFn, batt_m_batt_lang__checker_IrAnonFn)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrStmt, batt_m_batt_lang__checker_IrStmt)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrLet, batt_m_batt_lang__checker_IrLet)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrAssign, batt_m_batt_lang__checker_IrAssign)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrAssert, batt_m_batt_lang__checker_IrAssert)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrIf, batt_m_batt_lang__checker_IrIf)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrWhile, batt_m_batt_lang__checker_IrWhile)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrRange, batt_m_batt_lang__checker_IrRange)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrEach, batt_m_batt_lang__checker_IrEach)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrSome, batt_m_batt_lang__checker_IrSome)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrItem, batt_m_batt_lang__checker_IrItem)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrArm, batt_m_batt_lang__checker_IrArm)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrIfLet, batt_m_batt_lang__checker_IrIfLet)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrLetElse, batt_m_batt_lang__checker_IrLetElse)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrReturnAs, batt_m_batt_lang__checker_IrReturnAs)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrItemPair, batt_m_batt_lang__checker_IrItemPair)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrMatch, batt_m_batt_lang__checker_IrMatch)
BATT_DECLARE_SLICE(m_batt_lang__checker_EntryInfo, batt_m_batt_lang__checker_EntryInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_FuncInfo, batt_m_batt_lang__checker_FuncInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_EffectInfo, batt_m_batt_lang__checker_EffectInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_ModuleInfo, batt_m_batt_lang__checker_ModuleInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_ModuleNames, batt_m_batt_lang__checker_ModuleNames)
BATT_DECLARE_SLICE(m_batt_lang__checker_TestInfo, batt_m_batt_lang__checker_TestInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_Types, batt_m_batt_lang__checker_Types)
BATT_DECLARE_SLICE(m_batt_lang__checker_Funcs, batt_m_batt_lang__checker_Funcs)
BATT_DECLARE_SLICE(m_batt_lang__checker_Modules, batt_m_batt_lang__checker_Modules)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrExprs, batt_m_batt_lang__checker_IrExprs)
BATT_DECLARE_SLICE(m_batt_lang__checker_CheckedProgram, batt_m_batt_lang__checker_CheckedProgram)
BATT_DECLARE_SLICE(m_batt_lang__checker_TypeKind, batt_m_batt_lang__checker_TypeKind)
BATT_DECLARE_SLICE(m_batt_lang__checker_Type, batt_m_batt_lang__checker_Type)
BATT_DECLARE_SLICE(m_batt_lang__checker_Expected, batt_m_batt_lang__checker_Expected)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrCheck, batt_m_batt_lang__checker_IrCheck)
BATT_DECLARE_SLICE(m_batt_lang__checker_TypeAssume, batt_m_batt_lang__checker_TypeAssume)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrNode, batt_m_batt_lang__checker_IrNode)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrToText, batt_m_batt_lang__checker_IrToText)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrBound, batt_m_batt_lang__checker_IrBound)
BATT_DECLARE_SLICE(m_batt_lang__checker_SliceOp, batt_m_batt_lang__checker_SliceOp)
BATT_DECLARE_SLICE(m_batt_lang__checker_Condition, batt_m_batt_lang__checker_Condition)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrStep, batt_m_batt_lang__checker_IrStep)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrStmtNode, batt_m_batt_lang__checker_IrStmtNode)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrElse, batt_m_batt_lang__checker_IrElse)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrReturn, batt_m_batt_lang__checker_IrReturn)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrPattern, batt_m_batt_lang__checker_IrPattern)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrRest, batt_m_batt_lang__checker_IrRest)
BATT_DECLARE_SLICE(m_batt_lang__checker_FuncBody, batt_m_batt_lang__checker_FuncBody)
BATT_DECLARE_SLICE(m_batt_lang__checker_CheckResult, batt_m_batt_lang__checker_CheckResult)
struct batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap {
    batt_mut_slice_m_util__text_hash_map__V_batt_lang__checker_TypeId_Entry entries;
    batt_mut_slice_i64 buckets;
};
struct batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap {
    batt_mut_slice_m_util__text_hash_map__V_batt_lang__checker_FuncId_Entry entries;
    batt_mut_slice_i64 buckets;
};
typedef enum batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_OptChunk_tag : int32_t {
    batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_OptChunk_tag_None = 0,
    batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_OptChunk_tag_Some = 1,
} batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_OptChunk_tag;
struct batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_OptChunk {
    batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_OptChunk_tag tag;
    union {
        batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_Chunk *Some;
    } data;
};
typedef enum batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_OptChunk_tag : int32_t {
    batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_OptChunk_tag_None = 0,
    batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_OptChunk_tag_Some = 1,
} batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_OptChunk_tag;
struct batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_OptChunk {
    batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_OptChunk_tag tag;
    union {
        batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk *Some;
    } data;
};
typedef enum batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk_tag : int32_t {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk_tag_None = 0,
    batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk_tag_Some = 1,
} batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk_tag;
struct batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk_tag tag;
    union {
        batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk *Some;
    } data;
};
typedef enum batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_OptChunk_tag : int32_t {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_OptChunk_tag_None = 0,
    batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_OptChunk_tag_Some = 1,
} batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_OptChunk_tag;
struct batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_OptChunk {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_OptChunk_tag tag;
    union {
        batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_Chunk *Some;
    } data;
};
typedef enum batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_OptChunk_tag : int32_t {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_OptChunk_tag_None = 0,
    batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_OptChunk_tag_Some = 1,
} batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_OptChunk_tag;
struct batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_OptChunk {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_OptChunk_tag tag;
    union {
        batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_Chunk *Some;
    } data;
};
typedef enum batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_OptChunk_tag : int32_t {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_OptChunk_tag_None = 0,
    batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_OptChunk_tag_Some = 1,
} batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_OptChunk_tag;
struct batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_OptChunk {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_OptChunk_tag tag;
    union {
        batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_Chunk *Some;
    } data;
};
typedef enum batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_OptChunk_tag : int32_t {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_OptChunk_tag_None = 0,
    batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_OptChunk_tag_Some = 1,
} batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_OptChunk_tag;
struct batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_OptChunk {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_OptChunk_tag tag;
    union {
        batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_Chunk *Some;
    } data;
};
struct batt_m_batt_lang__checker_TypeId {
    int64_t index;
};
struct batt_m_batt_lang__checker_FuncId {
    int64_t index;
};
struct batt_m_batt_lang__checker_ModuleId {
    int64_t index;
};
struct batt_m_batt_lang__checker_ExprId {
    int64_t index;
};
struct batt_m_batt_lang__checker_StmtId {
    int64_t index;
};
struct batt_m_batt_lang__checker_BlockId {
    int64_t index;
};
struct batt_m_batt_lang__checker_LocalId {
    int64_t index;
};
struct batt_m_batt_lang__checker_ParamId {
    int64_t index;
};
struct batt_m_batt_lang__checker_VarId {
    int64_t index;
};
struct batt_m_batt_lang__checker_Ref {
    batt_m_batt_lang__checker_TypeId id;
    bool is_mut;
};
struct batt_m_batt_lang__checker_EnumValueInfo {
    batt_text name;
    int64_t value;
};
struct batt_m_batt_lang__checker_IrVariant {
    int64_t variant;
    batt_m_batt_lang__checker_ExprId payload;
};
struct batt_m_batt_lang__checker_IrFieldInit {
    int64_t field;
    batt_m_batt_lang__checker_ExprId value;
};
struct batt_m_batt_lang__checker_IrInterp {
    batt_slice_text parts;
    batt_slice_m_batt_lang__checker_IrInterpValue values;
};
struct batt_m_batt_lang__checker_IrBinary {
    batt_m_batt_lang__token_Kind op;
    batt_m_batt_lang__checker_ExprId left;
    batt_m_batt_lang__checker_ExprId right;
};
struct batt_m_batt_lang__checker_IrOrElse {
    batt_slice_m_batt_lang__checker_ExprId lefts;
    batt_m_batt_lang__checker_ExprId fallback;
};
struct batt_m_batt_lang__checker_IrIndex {
    batt_m_batt_lang__checker_ExprId x;
    batt_m_batt_lang__checker_ExprId index;
};
struct batt_m_batt_lang__checker_IrField {
    batt_m_batt_lang__checker_ExprId x;
    bool arrow;
    int64_t field;
};
struct batt_m_batt_lang__checker_IrCall {
    batt_m_batt_lang__checker_FuncId func_id;
    batt_slice_m_batt_lang__checker_ExprId args;
};
struct batt_m_batt_lang__checker_IrValueCall {
    batt_m_batt_lang__checker_ExprId callee;
    batt_slice_m_batt_lang__checker_ExprId args;
};
struct batt_m_batt_lang__checker_IrMethod {
    batt_m_batt_lang__checker_FuncId func_id;
    batt_m_batt_lang__checker_ExprId recv;
    bool arrow;
    batt_slice_m_batt_lang__checker_ExprId args;
};
struct batt_m_batt_lang__checker_IrOpCall {
    int64_t op;
    batt_m_batt_lang__checker_ExprId recv;
    bool arrow;
    batt_slice_m_batt_lang__checker_ExprId args;
};
struct batt_m_batt_lang__checker_IrSliceCall {
    batt_m_batt_lang__checker_SliceOp op;
    batt_m_batt_lang__checker_ExprId x;
};
struct batt_m_batt_lang__checker_IrInspect {
    batt_m_batt_lang__checker_ExprId x;
    bool arrow;
};
struct batt_m_batt_lang__checker_IrPaths {
    batt_slice_m_batt_lang__checker_IrStep call;
    batt_slice_m_batt_lang__checker_IrStep enter;
    batt_slice_m_batt_lang__checker_IrStep value;
    batt_slice_m_batt_lang__checker_IrStep no_value;
    batt_slice_m_batt_lang__checker_IrStep end;
};
struct batt_m_batt_lang__checker_IrBlock {
    batt_slice_m_batt_lang__checker_StmtId stmts;
};
struct batt_m_batt_lang__checker_IrWhile {
    batt_m_batt_lang__checker_ExprId cond;
    batt_m_batt_lang__checker_BlockId body;
};
struct batt_m_batt_lang__checker_IrRange {
    batt_m_batt_lang__checker_LocalId local;
    batt_m_batt_lang__checker_ExprId low;
    batt_m_batt_lang__checker_ExprId high;
    bool is_inclusive;
    batt_m_batt_lang__checker_BlockId body;
};
struct batt_m_batt_lang__checker_IrEach {
    batt_m_batt_lang__checker_LocalId index;
    batt_m_batt_lang__checker_LocalId item;
    bool by_ptr;
    batt_m_batt_lang__checker_ExprId x;
    batt_m_batt_lang__checker_BlockId body;
};
struct batt_m_batt_lang__checker_IrItem {
    int64_t item;
    batt_m_batt_lang__checker_LocalId local;
    bool by_ptr;
};
struct batt_m_batt_lang__checker_IrArm {
    batt_slice_m_batt_lang__checker_IrItem items;
    batt_m_batt_lang__checker_BlockId body;
};
struct batt_m_batt_lang__checker_IrReturnAs {
    batt_m_batt_lang__checker_TypeId typ;
    batt_slice_m_batt_lang__checker_IrItemPair items;
};
struct batt_m_batt_lang__checker_IrMatch {
    batt_m_batt_lang__checker_ExprId x;
    batt_slice_m_batt_lang__checker_IrArm arms;
};
struct batt_m_batt_lang__checker_EffectInfo {
    batt_text pkg_name;
    batt_text alias;
    batt_m_batt_lang__loader_LoadedEffect eff_ast;
    batt_slice_m_batt_lang__checker_TypeId type_ids;
};
struct batt_m_batt_lang__checker_ModuleInfo {
    batt_m_batt_lang__checker_ModuleId id;
    batt_text name;
    batt_m_batt_lang__loader_Module mod_ast;
    batt_slice_m_batt_lang__checker_TypeId pub_type_ids;
    batt_slice_m_batt_lang__checker_TypeId all_type_ids;
    batt_slice_m_batt_lang__checker_FuncId pub_func_ids;
    batt_slice_m_batt_lang__checker_FuncId all_func_ids;
};
struct batt_m_batt_lang__checker_ModuleNames {
    batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap pub_types;
    batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap all_types;
    batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap pub_funcs;
    batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap all_funcs;
};
struct batt_m_batt_lang__checker_TestInfo {
    int64_t id;
    batt_m_batt_lang__checker_FuncId func_id;
    batt_m_batt_lang__checker_ModuleId module_idx;
    batt_m_batt_lang__ast_TestKind kind;
    batt_text name;
    batt_text expect_msg;
    batt_text file;
    int64_t line;
    batt_text cname;
};
struct batt_m_batt_lang__checker_Types {
    batt_slice_m_batt_lang__checker_NamedType list;
};
struct batt_m_batt_lang__checker_Funcs {
    batt_slice_m_batt_lang__checker_FuncInfo list;
};
struct batt_m_batt_lang__checker_Modules {
    batt_slice_m_batt_lang__checker_ModuleInfo list;
};
struct batt_m_batt_lang__checker_IrExprs {
    batt_slice_m_batt_lang__checker_IrExpr list;
};
struct batt_m_batt_lang__checker_CheckedProgram {
    batt_m_batt_lang__ast_PlatformFile platform_file;
    batt_slice_m_batt_lang__checker_EffectInfo effects;
    batt_m_batt_lang__ast_SourceFile source_file;
    batt_m_batt_lang__checker_Types types;
    batt_slice_m_batt_lang__checker_Condition predicates;
    batt_slice_m_batt_lang__checker_FuncBody bodies;
    batt_slice_m_batt_lang__checker_TypeId platform_type_ids;
    batt_slice_m_batt_lang__checker_TypeId main_type_ids;
    const batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap *platform_type_names;
    const batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap *main_type_names;
    batt_m_batt_lang__checker_Modules modules;
    batt_slice_m_batt_lang__checker_ModuleNames module_names;
    batt_slice_m_batt_lang__checker_EntryInfo entries;
    batt_m_batt_lang__checker_Funcs funcs;
    batt_slice_m_batt_lang__checker_FuncId main_func_ids;
    const batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap *main_func_names;
    batt_slice_m_batt_lang__loader_EmbedAsset embeds;
    batt_slice_m_batt_lang__checker_TestInfo tests;
};
typedef enum batt_m_batt_lang__checker_Type_tag : int32_t {
    batt_m_batt_lang__checker_Type_tag_Void = 0,
    batt_m_batt_lang__checker_Type_tag_Value = 1,
    batt_m_batt_lang__checker_Type_tag_Ptr = 2,
    batt_m_batt_lang__checker_Type_tag_Slice = 3,
} batt_m_batt_lang__checker_Type_tag;
struct batt_m_batt_lang__checker_Type {
    batt_m_batt_lang__checker_Type_tag tag;
    union {
        batt_m_batt_lang__checker_TypeId Value;
        batt_m_batt_lang__checker_Ref Ptr;
        batt_m_batt_lang__checker_Ref Slice;
    } data;
};
typedef enum batt_m_batt_lang__checker_Expected_tag : int32_t {
    batt_m_batt_lang__checker_Expected_tag_Any = 0,
    batt_m_batt_lang__checker_Expected_tag_Of = 1,
} batt_m_batt_lang__checker_Expected_tag;
struct batt_m_batt_lang__checker_Expected {
    batt_m_batt_lang__checker_Expected_tag tag;
    union {
        batt_m_batt_lang__checker_Type Of;
    } data;
};
typedef enum batt_m_batt_lang__checker_IrCheck_tag : int32_t {
    batt_m_batt_lang__checker_IrCheck_tag_None = 0,
    batt_m_batt_lang__checker_IrCheck_tag_Refined = 1,
} batt_m_batt_lang__checker_IrCheck_tag;
struct batt_m_batt_lang__checker_IrCheck {
    batt_m_batt_lang__checker_IrCheck_tag tag;
    union {
        batt_m_batt_lang__checker_TypeId Refined;
    } data;
};
typedef enum batt_m_batt_lang__checker_IrToText_tag : int32_t {
    batt_m_batt_lang__checker_IrToText_tag_Bytes = 0,
    batt_m_batt_lang__checker_IrToText_tag_Op = 1,
} batt_m_batt_lang__checker_IrToText_tag;
struct batt_m_batt_lang__checker_IrToText {
    batt_m_batt_lang__checker_IrToText_tag tag;
    union {
        int64_t Op;
    } data;
};
typedef enum batt_m_batt_lang__checker_IrBound_tag : int32_t {
    batt_m_batt_lang__checker_IrBound_tag_None = 0,
    batt_m_batt_lang__checker_IrBound_tag_At = 1,
} batt_m_batt_lang__checker_IrBound_tag;
struct batt_m_batt_lang__checker_IrBound {
    batt_m_batt_lang__checker_IrBound_tag tag;
    union {
        batt_m_batt_lang__checker_ExprId At;
    } data;
};
typedef enum batt_m_batt_lang__checker_IrStep_tag : int32_t {
    batt_m_batt_lang__checker_IrStep_tag_CheckParam = 0,
    batt_m_batt_lang__checker_IrStep_tag_Requires = 1,
    batt_m_batt_lang__checker_IrStep_tag_EnterArena = 2,
    batt_m_batt_lang__checker_IrStep_tag_KeepResult = 3,
    batt_m_batt_lang__checker_IrStep_tag_CheckResult = 4,
    batt_m_batt_lang__checker_IrStep_tag_Ensures = 5,
    batt_m_batt_lang__checker_IrStep_tag_LeaveArena = 6,
} batt_m_batt_lang__checker_IrStep_tag;
struct batt_m_batt_lang__checker_IrStep {
    batt_m_batt_lang__checker_IrStep_tag tag;
    union {
        batt_m_batt_lang__checker_ParamId CheckParam;
        int64_t Requires;
        int64_t Ensures;
    } data;
};
typedef enum batt_m_batt_lang__checker_IrElse_tag : int32_t {
    batt_m_batt_lang__checker_IrElse_tag_None = 0,
    batt_m_batt_lang__checker_IrElse_tag_If = 1,
    batt_m_batt_lang__checker_IrElse_tag_Block = 2,
} batt_m_batt_lang__checker_IrElse_tag;
struct batt_m_batt_lang__checker_IrElse {
    batt_m_batt_lang__checker_IrElse_tag tag;
    union {
        batt_m_batt_lang__checker_StmtId If;
        batt_m_batt_lang__checker_BlockId Block;
    } data;
};
typedef enum batt_m_batt_lang__checker_IrReturn_tag : int32_t {
    batt_m_batt_lang__checker_IrReturn_tag_Nothing = 0,
    batt_m_batt_lang__checker_IrReturn_tag_None = 1,
    batt_m_batt_lang__checker_IrReturn_tag_Value = 2,
} batt_m_batt_lang__checker_IrReturn_tag;
struct batt_m_batt_lang__checker_IrReturn {
    batt_m_batt_lang__checker_IrReturn_tag tag;
    union {
        batt_m_batt_lang__checker_ExprId Value;
    } data;
};
typedef enum batt_m_batt_lang__checker_IrRest_tag : int32_t {
    batt_m_batt_lang__checker_IrRest_tag_Covered = 0,
    batt_m_batt_lang__checker_IrRest_tag_ReturnNone = 1,
    batt_m_batt_lang__checker_IrRest_tag_ReturnSame = 2,
    batt_m_batt_lang__checker_IrRest_tag_ReturnAs = 3,
} batt_m_batt_lang__checker_IrRest_tag;
struct batt_m_batt_lang__checker_IrRest {
    batt_m_batt_lang__checker_IrRest_tag tag;
    union {
        batt_m_batt_lang__checker_IrReturnAs ReturnAs;
    } data;
};
typedef enum batt_m_batt_lang__checker_CheckResult_tag : int32_t {
    batt_m_batt_lang__checker_CheckResult_tag_Ok = 0,
    batt_m_batt_lang__checker_CheckResult_tag_Err = 1,
} batt_m_batt_lang__checker_CheckResult_tag;
struct batt_m_batt_lang__checker_CheckResult {
    batt_m_batt_lang__checker_CheckResult_tag tag;
    union {
        batt_m_batt_lang__checker_CheckedProgram Ok;
        batt_m_util__diag_Diag Err;
    } data;
};
struct batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_Entry {
    int64_t hash;
    batt_text key;
    batt_m_batt_lang__checker_TypeId value;
};
struct batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_Entry {
    int64_t hash;
    batt_text key;
    batt_m_batt_lang__checker_FuncId value;
};
struct batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_Chunk {
    batt_mut_slice_m_batt_lang__checker_TypeId data;
    int64_t used;
    batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_OptChunk prev_chunk;
    batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_OptChunk next_chunk;
};
struct batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain {
    batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_OptChunk head;
    batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_OptChunk tail;
    int64_t count;
};
struct batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk {
    batt_mut_slice_m_batt_lang__checker_FuncId data;
    int64_t used;
    batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_OptChunk prev_chunk;
    batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_OptChunk next_chunk;
};
struct batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain {
    batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_OptChunk head;
    batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_OptChunk tail;
    int64_t count;
};
struct batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk {
    batt_mut_slice_m_batt_lang__checker_IrExpr data;
    int64_t used;
    batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk prev_chunk;
    batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk next_chunk;
};
struct batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk head;
    batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk tail;
    int64_t count;
};
struct batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_Chunk {
    batt_mut_slice_m_batt_lang__checker_IrStmt data;
    int64_t used;
    batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_OptChunk prev_chunk;
    batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_OptChunk next_chunk;
};
struct batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_OptChunk head;
    batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_OptChunk tail;
    int64_t count;
};
struct batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_Chunk {
    batt_mut_slice_m_batt_lang__checker_IrBlock data;
    int64_t used;
    batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_OptChunk prev_chunk;
    batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_OptChunk next_chunk;
};
struct batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_OptChunk head;
    batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_OptChunk tail;
    int64_t count;
};
struct batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_Chunk {
    batt_mut_slice_m_batt_lang__checker_IrLocal data;
    int64_t used;
    batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_OptChunk prev_chunk;
    batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_OptChunk next_chunk;
};
struct batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_OptChunk head;
    batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_OptChunk tail;
    int64_t count;
};
struct batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_Chunk {
    batt_mut_slice_m_batt_lang__checker_IrAnonFn data;
    int64_t used;
    batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_OptChunk prev_chunk;
    batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_OptChunk next_chunk;
};
struct batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_OptChunk head;
    batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_OptChunk tail;
    int64_t count;
};
struct batt_m_batt_lang__checker_FieldInfo {
    batt_text name;
    batt_m_batt_lang__checker_Type typ;
    batt_m_batt_lang__checker_IrCheck check;
};
struct batt_m_batt_lang__checker_VariantInfo {
    batt_text name;
    int64_t tag;
    bool has_payload;
    batt_m_batt_lang__checker_Type payload;
    batt_m_batt_lang__checker_IrCheck check;
};
struct batt_m_batt_lang__checker_ResolvedSig {
    bool has_semi;
    batt_slice_m_batt_lang__checker_Type effect_params;
    batt_slice_m_batt_lang__checker_Type pure_params;
    batt_slice_bool pure_hash;
    batt_slice_bool hash_dropped;
    bool has_return;
    bool can_be_none;
    batt_m_batt_lang__checker_Type return_type;
    batt_slice_m_batt_lang__checker_IrCheck pure_checks;
    batt_m_batt_lang__checker_IrCheck return_check;
};
struct batt_m_batt_lang__checker_OpInfo {
    bool is_builtin;
    bool needs_arena;
    bool has_decl;
    batt_m_batt_lang__ast_OperationDecl decl;
    batt_m_batt_lang__checker_FuncId func_id;
    batt_m_batt_lang__checker_TypeId owner_id;
    bool mutate;
    batt_text name;
    batt_m_batt_lang__checker_ResolvedSig sig;
    batt_slice_m_batt_lang__checker_Condition conds;
    const batt_m_batt_lang__checker_IrPaths *paths;
};
struct batt_m_batt_lang__checker_NamedType {
    batt_m_batt_lang__checker_TypeId id;
    batt_text name;
    batt_text module_name;
    batt_text cname;
    batt_text slice_key;
    batt_m_batt_lang__checker_TypeKind kind;
    bool is_opaque;
    bool is_sealed;
    batt_m_batt_lang__checker_TypeId base_id;
    batt_m_batt_lang__checker_TypeAssume assume;
    bool has_refined_decl;
    batt_m_batt_lang__ast_RefinedTypeDecl refined_decl;
    batt_slice_m_batt_lang__checker_FieldInfo fields;
    batt_slice_m_batt_lang__checker_EnumValueInfo enum_values;
    batt_slice_m_batt_lang__checker_VariantInfo variants;
    batt_slice_m_batt_lang__checker_OpInfo ops;
    batt_m_batt_lang__checker_ResolvedSig fn_sig;
};
struct batt_m_batt_lang__checker_IrInterpValue {
    batt_m_batt_lang__checker_ExprId x;
    batt_m_batt_lang__checker_IrToText to_text;
};
struct batt_m_batt_lang__checker_IrNew {
    batt_m_batt_lang__checker_ExprId value;
    batt_m_batt_lang__checker_IrCheck check;
};
struct batt_m_batt_lang__checker_IrSliceOf {
    batt_slice_m_batt_lang__checker_ExprId elems;
    batt_m_batt_lang__checker_IrCheck check;
};
struct batt_m_batt_lang__checker_IrSliceFill {
    batt_m_batt_lang__checker_ExprId value;
    batt_m_batt_lang__checker_ExprId len;
    batt_m_batt_lang__checker_IrCheck check;
};
struct batt_m_batt_lang__checker_IrSub {
    batt_m_batt_lang__checker_ExprId x;
    batt_m_batt_lang__checker_IrBound low;
    batt_m_batt_lang__checker_IrBound high;
};
struct batt_m_batt_lang__checker_IrPush {
    batt_m_batt_lang__checker_ExprId x;
    batt_m_batt_lang__checker_ExprId value;
    batt_m_batt_lang__checker_IrCheck check;
};
struct batt_m_batt_lang__checker_IrCond {
    batt_m_batt_lang__checker_IrExprs exprs;
    batt_m_batt_lang__checker_ExprId root;
};
struct batt_m_batt_lang__checker_IrBody {
    batt_m_batt_lang__checker_IrExprs exprs;
    batt_slice_m_batt_lang__checker_IrStmt stmts;
    batt_slice_m_batt_lang__checker_IrBlock blocks;
    batt_slice_m_batt_lang__checker_IrLocal locals;
    batt_slice_m_batt_lang__checker_IrAnonFn anon_fns;
    batt_m_batt_lang__checker_BlockId root;
};
struct batt_m_batt_lang__checker_IrLocal {
    batt_text name;
    batt_m_batt_lang__checker_Type typ;
    bool is_mut;
};
struct batt_m_batt_lang__checker_IrAnonFn {
    batt_m_batt_lang__ast_AnonFnExpr decl;
    batt_m_batt_lang__checker_ResolvedSig sig;
    const batt_m_batt_lang__checker_IrPaths *paths;
    const batt_m_batt_lang__checker_IrBody *body;
};
struct batt_m_batt_lang__checker_IrLet {
    batt_m_batt_lang__checker_LocalId local;
    batt_m_batt_lang__checker_Type typ;
    batt_m_batt_lang__checker_ExprId value;
    batt_m_batt_lang__checker_IrCheck check;
};
struct batt_m_batt_lang__checker_IrAssign {
    batt_m_batt_lang__checker_ExprId place;
    batt_m_batt_lang__checker_ExprId value;
    batt_m_batt_lang__checker_IrCheck check;
};
struct batt_m_batt_lang__checker_IrAssert {
    batt_m_batt_lang__checker_ExprId cond;
    batt_m_batt_lang__checker_IrBound message;
};
struct batt_m_batt_lang__checker_IrIf {
    batt_m_batt_lang__checker_ExprId cond;
    batt_m_batt_lang__checker_BlockId then;
    batt_m_batt_lang__checker_IrElse other;
};
struct batt_m_batt_lang__checker_IrSome {
    batt_m_batt_lang__checker_LocalId local;
    batt_m_batt_lang__checker_Type typ;
    batt_m_batt_lang__checker_IrCheck check;
};
struct batt_m_batt_lang__checker_IrItemPair {
    int64_t from;
    int64_t to;
    batt_m_batt_lang__checker_IrCheck check;
};
struct batt_m_batt_lang__checker_EntryInfo {
    batt_m_batt_lang__ast_EntryDecl decl;
    batt_m_batt_lang__checker_ResolvedSig sig;
    batt_slice_m_batt_lang__checker_Condition conds;
};
struct batt_m_batt_lang__checker_FuncInfo {
    batt_m_batt_lang__checker_FuncId id;
    batt_text module_name;
    batt_m_batt_lang__checker_TypeId recv_type_id;
    bool recv_mutate;
    batt_text name;
    batt_text cname;
    batt_m_batt_lang__ast_FuncDecl decl;
    bool has_header_decl;
    batt_m_batt_lang__ast_FuncSigDecl header_decl;
    batt_m_batt_lang__checker_ResolvedSig sig;
    bool is_entry;
    bool is_public;
    int64_t entry_idx;
    batt_text blocked_by;
    batt_slice_m_batt_lang__checker_Condition conds;
    const batt_m_batt_lang__checker_IrPaths *paths;
};
typedef enum batt_m_batt_lang__checker_IrNode_tag : int32_t {
    batt_m_batt_lang__checker_IrNode_tag_SelfValue = 0,
    batt_m_batt_lang__checker_IrNode_tag_Receiver = 1,
    batt_m_batt_lang__checker_IrNode_tag_Param = 2,
    batt_m_batt_lang__checker_IrNode_tag_Local = 3,
    batt_m_batt_lang__checker_IrNode_tag_Result = 4,
    batt_m_batt_lang__checker_IrNode_tag_FuncValue = 5,
    batt_m_batt_lang__checker_IrNode_tag_Int = 6,
    batt_m_batt_lang__checker_IrNode_tag_Bool = 7,
    batt_m_batt_lang__checker_IrNode_tag_Text = 8,
    batt_m_batt_lang__checker_IrNode_tag_Embed = 9,
    batt_m_batt_lang__checker_IrNode_tag_EnumValue = 10,
    batt_m_batt_lang__checker_IrNode_tag_Variant = 11,
    batt_m_batt_lang__checker_IrNode_tag_Struct = 12,
    batt_m_batt_lang__checker_IrNode_tag_Interp = 13,
    batt_m_batt_lang__checker_IrNode_tag_AnonFn = 14,
    batt_m_batt_lang__checker_IrNode_tag_New = 15,
    batt_m_batt_lang__checker_IrNode_tag_SliceOf = 16,
    batt_m_batt_lang__checker_IrNode_tag_SliceFill = 17,
    batt_m_batt_lang__checker_IrNode_tag_SliceCap = 18,
    batt_m_batt_lang__checker_IrNode_tag_Paren = 19,
    batt_m_batt_lang__checker_IrNode_tag_Not = 20,
    batt_m_batt_lang__checker_IrNode_tag_Neg = 21,
    batt_m_batt_lang__checker_IrNode_tag_Deref = 22,
    batt_m_batt_lang__checker_IrNode_tag_AddrOf = 23,
    batt_m_batt_lang__checker_IrNode_tag_Binary = 24,
    batt_m_batt_lang__checker_IrNode_tag_OrElse = 25,
    batt_m_batt_lang__checker_IrNode_tag_Index = 26,
    batt_m_batt_lang__checker_IrNode_tag_TextSub = 27,
    batt_m_batt_lang__checker_IrNode_tag_SliceSub = 28,
    batt_m_batt_lang__checker_IrNode_tag_Field = 29,
    batt_m_batt_lang__checker_IrNode_tag_DirectCall = 30,
    batt_m_batt_lang__checker_IrNode_tag_ValueCall = 31,
    batt_m_batt_lang__checker_IrNode_tag_Method = 32,
    batt_m_batt_lang__checker_IrNode_tag_Builtin = 33,
    batt_m_batt_lang__checker_IrNode_tag_EffectOp = 34,
    batt_m_batt_lang__checker_IrNode_tag_SliceOp = 35,
    batt_m_batt_lang__checker_IrNode_tag_Push = 36,
    batt_m_batt_lang__checker_IrNode_tag_Inspect = 37,
} batt_m_batt_lang__checker_IrNode_tag;
struct batt_m_batt_lang__checker_IrNode {
    batt_m_batt_lang__checker_IrNode_tag tag;
    union {
        batt_m_batt_lang__checker_ParamId Param;
        batt_m_batt_lang__checker_LocalId Local;
        batt_m_batt_lang__checker_FuncId FuncValue;
        batt_text Int;
        bool Bool;
        batt_text Text;
        int64_t Embed;
        int64_t EnumValue;
        batt_m_batt_lang__checker_IrVariant Variant;
        batt_slice_m_batt_lang__checker_IrFieldInit Struct;
        batt_m_batt_lang__checker_IrInterp Interp;
        int64_t AnonFn;
        batt_m_batt_lang__checker_IrNew New;
        batt_m_batt_lang__checker_IrSliceOf SliceOf;
        batt_m_batt_lang__checker_IrSliceFill SliceFill;
        batt_m_batt_lang__checker_ExprId SliceCap;
        batt_m_batt_lang__checker_ExprId Paren;
        batt_m_batt_lang__checker_ExprId Not;
        batt_m_batt_lang__checker_ExprId Neg;
        batt_m_batt_lang__checker_ExprId Deref;
        batt_m_batt_lang__checker_ExprId AddrOf;
        batt_m_batt_lang__checker_IrBinary Binary;
        batt_m_batt_lang__checker_IrOrElse OrElse;
        batt_m_batt_lang__checker_IrIndex Index;
        batt_m_batt_lang__checker_IrSub TextSub;
        batt_m_batt_lang__checker_IrSub SliceSub;
        batt_m_batt_lang__checker_IrField Field;
        batt_m_batt_lang__checker_IrCall DirectCall;
        batt_m_batt_lang__checker_IrValueCall ValueCall;
        batt_m_batt_lang__checker_IrMethod Method;
        batt_m_batt_lang__checker_IrOpCall Builtin;
        batt_m_batt_lang__checker_IrOpCall EffectOp;
        batt_m_batt_lang__checker_IrSliceCall SliceOp;
        batt_m_batt_lang__checker_IrPush Push;
        batt_m_batt_lang__checker_IrInspect Inspect;
    } data;
};
typedef enum batt_m_batt_lang__checker_Condition_tag : int32_t {
    batt_m_batt_lang__checker_Condition_tag_None = 0,
    batt_m_batt_lang__checker_Condition_tag_Typed = 1,
} batt_m_batt_lang__checker_Condition_tag;
struct batt_m_batt_lang__checker_Condition {
    batt_m_batt_lang__checker_Condition_tag tag;
    union {
        batt_m_batt_lang__checker_IrCond Typed;
    } data;
};
typedef enum batt_m_batt_lang__checker_IrPattern_tag : int32_t {
    batt_m_batt_lang__checker_IrPattern_tag_Some = 0,
    batt_m_batt_lang__checker_IrPattern_tag_Item = 1,
} batt_m_batt_lang__checker_IrPattern_tag;
struct batt_m_batt_lang__checker_IrPattern {
    batt_m_batt_lang__checker_IrPattern_tag tag;
    union {
        batt_m_batt_lang__checker_IrSome Some;
        batt_m_batt_lang__checker_IrItem Item;
    } data;
};
typedef enum batt_m_batt_lang__checker_FuncBody_tag : int32_t {
    batt_m_batt_lang__checker_FuncBody_tag_None = 0,
    batt_m_batt_lang__checker_FuncBody_tag_Typed = 1,
} batt_m_batt_lang__checker_FuncBody_tag;
struct batt_m_batt_lang__checker_FuncBody {
    batt_m_batt_lang__checker_FuncBody_tag tag;
    union {
        batt_m_batt_lang__checker_IrBody Typed;
    } data;
};
struct batt_m_batt_lang__checker_IrExpr {
    batt_m_util__diag_Pos pos;
    batt_m_batt_lang__checker_Type typ;
    bool is_opt;
    batt_m_batt_lang__checker_IrNode node;
};
struct batt_m_batt_lang__checker_IrIfLet {
    batt_m_batt_lang__checker_ExprId x;
    batt_m_batt_lang__checker_IrPattern pattern;
    batt_m_batt_lang__checker_BlockId then;
    batt_m_batt_lang__checker_IrElse other;
};
struct batt_m_batt_lang__checker_IrLetElse {
    batt_m_batt_lang__checker_ExprId x;
    batt_m_batt_lang__checker_IrPattern pattern;
    batt_slice_m_batt_lang__checker_IrArm arms;
    batt_m_batt_lang__checker_IrRest rest;
};
typedef enum batt_m_batt_lang__checker_IrStmtNode_tag : int32_t {
    batt_m_batt_lang__checker_IrStmtNode_tag_Let = 0,
    batt_m_batt_lang__checker_IrStmtNode_tag_Call = 1,
    batt_m_batt_lang__checker_IrStmtNode_tag_Assert = 2,
    batt_m_batt_lang__checker_IrStmtNode_tag_If = 3,
    batt_m_batt_lang__checker_IrStmtNode_tag_While = 4,
    batt_m_batt_lang__checker_IrStmtNode_tag_Range = 5,
    batt_m_batt_lang__checker_IrStmtNode_tag_Each = 6,
    batt_m_batt_lang__checker_IrStmtNode_tag_Break = 7,
    batt_m_batt_lang__checker_IrStmtNode_tag_Continue = 8,
    batt_m_batt_lang__checker_IrStmtNode_tag_Return = 9,
    batt_m_batt_lang__checker_IrStmtNode_tag_Assign = 10,
    batt_m_batt_lang__checker_IrStmtNode_tag_IfLet = 11,
    batt_m_batt_lang__checker_IrStmtNode_tag_LetElse = 12,
    batt_m_batt_lang__checker_IrStmtNode_tag_Match = 13,
} batt_m_batt_lang__checker_IrStmtNode_tag;
struct batt_m_batt_lang__checker_IrStmtNode {
    batt_m_batt_lang__checker_IrStmtNode_tag tag;
    union {
        batt_m_batt_lang__checker_IrLet Let;
        batt_m_batt_lang__checker_ExprId Call;
        batt_m_batt_lang__checker_IrAssert Assert;
        batt_m_batt_lang__checker_IrIf If;
        batt_m_batt_lang__checker_IrWhile While;
        batt_m_batt_lang__checker_IrRange Range;
        batt_m_batt_lang__checker_IrEach Each;
        batt_m_batt_lang__checker_IrReturn Return;
        batt_m_batt_lang__checker_IrAssign Assign;
        batt_m_batt_lang__checker_IrIfLet IfLet;
        batt_m_batt_lang__checker_IrLetElse LetElse;
        batt_m_batt_lang__checker_IrMatch Match;
    } data;
};
struct batt_m_batt_lang__checker_IrStmt {
    batt_m_util__diag_Pos pos;
    batt_m_batt_lang__checker_IrStmtNode node;
};
BATT_DEFINE_SLICE_OPS(m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap, batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap)
BATT_DEFINE_SLICE_OPS(m_util__text_hash_map__V_batt_lang__checker_TypeId_Entry, batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_Entry)
BATT_DEFINE_SLICE_OPS(m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap, batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap)
BATT_DEFINE_SLICE_OPS(m_util__text_hash_map__V_batt_lang__checker_FuncId_Entry, batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_Entry)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_TypeId_Chunk, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_Chunk)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_TypeId_OptChunk, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_OptChunk)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_FuncId_OptChunk, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_OptChunk)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain, batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_IrStmt_Chunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_Chunk)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain, batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_IrStmt_OptChunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_OptChunk)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_IrBlock_Chunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_Chunk)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain, batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_IrBlock_OptChunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_OptChunk)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_IrLocal_Chunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_Chunk)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain, batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_IrLocal_OptChunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_OptChunk)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_Chunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_Chunk)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain, batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_OptChunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_OptChunk)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_TypeId, batt_m_batt_lang__checker_TypeId)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_FuncId, batt_m_batt_lang__checker_FuncId)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_ModuleId, batt_m_batt_lang__checker_ModuleId)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_ExprId, batt_m_batt_lang__checker_ExprId)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_StmtId, batt_m_batt_lang__checker_StmtId)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_BlockId, batt_m_batt_lang__checker_BlockId)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_LocalId, batt_m_batt_lang__checker_LocalId)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_ParamId, batt_m_batt_lang__checker_ParamId)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_VarId, batt_m_batt_lang__checker_VarId)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_Ref, batt_m_batt_lang__checker_Ref)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_FieldInfo, batt_m_batt_lang__checker_FieldInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_EnumValueInfo, batt_m_batt_lang__checker_EnumValueInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_VariantInfo, batt_m_batt_lang__checker_VariantInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_ResolvedSig, batt_m_batt_lang__checker_ResolvedSig)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_OpInfo, batt_m_batt_lang__checker_OpInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_NamedType, batt_m_batt_lang__checker_NamedType)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrExpr, batt_m_batt_lang__checker_IrExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrVariant, batt_m_batt_lang__checker_IrVariant)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrFieldInit, batt_m_batt_lang__checker_IrFieldInit)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrInterp, batt_m_batt_lang__checker_IrInterp)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrInterpValue, batt_m_batt_lang__checker_IrInterpValue)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrNew, batt_m_batt_lang__checker_IrNew)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrSliceOf, batt_m_batt_lang__checker_IrSliceOf)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrSliceFill, batt_m_batt_lang__checker_IrSliceFill)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrBinary, batt_m_batt_lang__checker_IrBinary)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrOrElse, batt_m_batt_lang__checker_IrOrElse)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrIndex, batt_m_batt_lang__checker_IrIndex)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrSub, batt_m_batt_lang__checker_IrSub)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrField, batt_m_batt_lang__checker_IrField)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrCall, batt_m_batt_lang__checker_IrCall)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrValueCall, batt_m_batt_lang__checker_IrValueCall)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrMethod, batt_m_batt_lang__checker_IrMethod)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrOpCall, batt_m_batt_lang__checker_IrOpCall)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrSliceCall, batt_m_batt_lang__checker_IrSliceCall)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrPush, batt_m_batt_lang__checker_IrPush)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrInspect, batt_m_batt_lang__checker_IrInspect)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrCond, batt_m_batt_lang__checker_IrCond)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrPaths, batt_m_batt_lang__checker_IrPaths)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrBody, batt_m_batt_lang__checker_IrBody)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrBlock, batt_m_batt_lang__checker_IrBlock)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrLocal, batt_m_batt_lang__checker_IrLocal)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrAnonFn, batt_m_batt_lang__checker_IrAnonFn)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrStmt, batt_m_batt_lang__checker_IrStmt)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrLet, batt_m_batt_lang__checker_IrLet)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrAssign, batt_m_batt_lang__checker_IrAssign)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrAssert, batt_m_batt_lang__checker_IrAssert)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrIf, batt_m_batt_lang__checker_IrIf)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrWhile, batt_m_batt_lang__checker_IrWhile)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrRange, batt_m_batt_lang__checker_IrRange)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrEach, batt_m_batt_lang__checker_IrEach)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrSome, batt_m_batt_lang__checker_IrSome)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrItem, batt_m_batt_lang__checker_IrItem)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrArm, batt_m_batt_lang__checker_IrArm)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrIfLet, batt_m_batt_lang__checker_IrIfLet)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrLetElse, batt_m_batt_lang__checker_IrLetElse)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrReturnAs, batt_m_batt_lang__checker_IrReturnAs)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrItemPair, batt_m_batt_lang__checker_IrItemPair)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrMatch, batt_m_batt_lang__checker_IrMatch)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_EntryInfo, batt_m_batt_lang__checker_EntryInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_FuncInfo, batt_m_batt_lang__checker_FuncInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_EffectInfo, batt_m_batt_lang__checker_EffectInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_ModuleInfo, batt_m_batt_lang__checker_ModuleInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_ModuleNames, batt_m_batt_lang__checker_ModuleNames)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_TestInfo, batt_m_batt_lang__checker_TestInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_Types, batt_m_batt_lang__checker_Types)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_Funcs, batt_m_batt_lang__checker_Funcs)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_Modules, batt_m_batt_lang__checker_Modules)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrExprs, batt_m_batt_lang__checker_IrExprs)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_CheckedProgram, batt_m_batt_lang__checker_CheckedProgram)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_TypeKind, batt_m_batt_lang__checker_TypeKind)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_Type, batt_m_batt_lang__checker_Type)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_Expected, batt_m_batt_lang__checker_Expected)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrCheck, batt_m_batt_lang__checker_IrCheck)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_TypeAssume, batt_m_batt_lang__checker_TypeAssume)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrNode, batt_m_batt_lang__checker_IrNode)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrToText, batt_m_batt_lang__checker_IrToText)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrBound, batt_m_batt_lang__checker_IrBound)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_SliceOp, batt_m_batt_lang__checker_SliceOp)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_Condition, batt_m_batt_lang__checker_Condition)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrStep, batt_m_batt_lang__checker_IrStep)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrStmtNode, batt_m_batt_lang__checker_IrStmtNode)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrElse, batt_m_batt_lang__checker_IrElse)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrReturn, batt_m_batt_lang__checker_IrReturn)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrPattern, batt_m_batt_lang__checker_IrPattern)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrRest, batt_m_batt_lang__checker_IrRest)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_FuncBody, batt_m_batt_lang__checker_FuncBody)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_CheckResult, batt_m_batt_lang__checker_CheckResult)

#ifndef _BATT_OPT_ptr_m_batt_lang__checker_TypeId
#define _BATT_OPT_ptr_m_batt_lang__checker_TypeId
typedef struct batt_opt_ptr_m_batt_lang__checker_TypeId { bool ok; const batt_m_batt_lang__checker_TypeId *value; } batt_opt_ptr_m_batt_lang__checker_TypeId;
#endif
#ifndef _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_TypeId_Chunk
#define _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_TypeId_Chunk
typedef struct batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_TypeId_Chunk { bool ok; const batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_Chunk *value; } batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_TypeId_Chunk;
#endif
#ifndef _BATT_OPT_ptr_m_batt_lang__checker_FuncId
#define _BATT_OPT_ptr_m_batt_lang__checker_FuncId
typedef struct batt_opt_ptr_m_batt_lang__checker_FuncId { bool ok; const batt_m_batt_lang__checker_FuncId *value; } batt_opt_ptr_m_batt_lang__checker_FuncId;
#endif
#ifndef _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk
#define _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk
typedef struct batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk { bool ok; const batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk *value; } batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk;
#endif
#ifndef _BATT_OPT_ptr_m_batt_lang__checker_IrExpr
#define _BATT_OPT_ptr_m_batt_lang__checker_IrExpr
typedef struct batt_opt_ptr_m_batt_lang__checker_IrExpr { bool ok; const batt_m_batt_lang__checker_IrExpr *value; } batt_opt_ptr_m_batt_lang__checker_IrExpr;
#endif
#ifndef _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk
#define _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk
typedef struct batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk { bool ok; const batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk *value; } batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk;
#endif
#ifndef _BATT_OPT_ptr_m_batt_lang__checker_IrStmt
#define _BATT_OPT_ptr_m_batt_lang__checker_IrStmt
typedef struct batt_opt_ptr_m_batt_lang__checker_IrStmt { bool ok; const batt_m_batt_lang__checker_IrStmt *value; } batt_opt_ptr_m_batt_lang__checker_IrStmt;
#endif
#ifndef _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_IrStmt_Chunk
#define _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_IrStmt_Chunk
typedef struct batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrStmt_Chunk { bool ok; const batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_Chunk *value; } batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrStmt_Chunk;
#endif
#ifndef _BATT_OPT_ptr_m_batt_lang__checker_IrBlock
#define _BATT_OPT_ptr_m_batt_lang__checker_IrBlock
typedef struct batt_opt_ptr_m_batt_lang__checker_IrBlock { bool ok; const batt_m_batt_lang__checker_IrBlock *value; } batt_opt_ptr_m_batt_lang__checker_IrBlock;
#endif
#ifndef _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_IrBlock_Chunk
#define _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_IrBlock_Chunk
typedef struct batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrBlock_Chunk { bool ok; const batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_Chunk *value; } batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrBlock_Chunk;
#endif
#ifndef _BATT_OPT_ptr_m_batt_lang__checker_IrLocal
#define _BATT_OPT_ptr_m_batt_lang__checker_IrLocal
typedef struct batt_opt_ptr_m_batt_lang__checker_IrLocal { bool ok; const batt_m_batt_lang__checker_IrLocal *value; } batt_opt_ptr_m_batt_lang__checker_IrLocal;
#endif
#ifndef _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_IrLocal_Chunk
#define _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_IrLocal_Chunk
typedef struct batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrLocal_Chunk { bool ok; const batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_Chunk *value; } batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrLocal_Chunk;
#endif
#ifndef _BATT_OPT_ptr_m_batt_lang__checker_IrAnonFn
#define _BATT_OPT_ptr_m_batt_lang__checker_IrAnonFn
typedef struct batt_opt_ptr_m_batt_lang__checker_IrAnonFn { bool ok; const batt_m_batt_lang__checker_IrAnonFn *value; } batt_opt_ptr_m_batt_lang__checker_IrAnonFn;
#endif
#ifndef _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_Chunk
#define _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_Chunk
typedef struct batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_Chunk { bool ok; const batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_Chunk *value; } batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_Chunk;
#endif

extern int64_t batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap_len(batt_arena *arena, const batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap *self);
extern batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_make(batt_arena *arena);
extern batt_opt_m_batt_lang__checker_TypeId batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap_get(batt_arena *arena, const batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap *self, batt_text key);
extern bool batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap_insert(batt_arena *arena, batt_m_util__text_hash_map__V_batt_lang__checker_TypeId_TextHashMap *self, batt_text key, batt_m_batt_lang__checker_TypeId v);
extern int64_t batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap_len(batt_arena *arena, const batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap *self);
extern batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_make(batt_arena *arena);
extern batt_opt_m_batt_lang__checker_FuncId batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap_get(batt_arena *arena, const batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap *self, batt_text key);
extern bool batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap_insert(batt_arena *arena, batt_m_util__text_hash_map__V_batt_lang__checker_FuncId_TextHashMap *self, batt_text key, batt_m_batt_lang__checker_FuncId v);
extern int64_t batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_len(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain *self);
extern batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_make(batt_arena *arena);
extern void batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_push(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain *self, batt_m_batt_lang__checker_TypeId v);
extern batt_m_batt_lang__checker_TypeId batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain *self);
extern void batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain *self);
extern batt_opt_ptr_m_batt_lang__checker_TypeId batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_last(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain *self);
extern batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_TypeId_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_first_chunk(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain *self);
extern batt_slice_m_batt_lang__checker_TypeId batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_Chunk_as_slice(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_Chunk *self);
extern batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_TypeId_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_Chunk_next(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_Chunk *self);
extern batt_slice_m_batt_lang__checker_TypeId batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_to_slice(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain *self);
extern int64_t batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_len(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain *self);
extern batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_make(batt_arena *arena);
extern void batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_push(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain *self, batt_m_batt_lang__checker_FuncId v);
extern batt_m_batt_lang__checker_FuncId batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain *self);
extern void batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain *self);
extern batt_opt_ptr_m_batt_lang__checker_FuncId batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_last(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain *self);
extern batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_first_chunk(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain *self);
extern batt_slice_m_batt_lang__checker_FuncId batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk_as_slice(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk *self);
extern batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk_next(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_Chunk *self);
extern batt_slice_m_batt_lang__checker_FuncId batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_to_slice(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain *self);
extern int64_t batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain_len(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain *self);
extern batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_make(batt_arena *arena);
extern void batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain_push(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain *self, batt_m_batt_lang__checker_IrExpr v);
extern batt_m_batt_lang__checker_IrExpr batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain *self);
extern void batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain *self);
extern batt_opt_ptr_m_batt_lang__checker_IrExpr batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain_last(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain *self);
extern batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain_first_chunk(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain *self);
extern batt_slice_m_batt_lang__checker_IrExpr batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk_as_slice(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk *self);
extern batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk_next(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk *self);
extern batt_slice_m_batt_lang__checker_IrExpr batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain_to_slice(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain *self);
extern int64_t batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain_len(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain *self);
extern batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_make(batt_arena *arena);
extern void batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain_push(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain *self, batt_m_batt_lang__checker_IrStmt v);
extern batt_m_batt_lang__checker_IrStmt batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain *self);
extern void batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain *self);
extern batt_opt_ptr_m_batt_lang__checker_IrStmt batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain_last(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain *self);
extern batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrStmt_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain_first_chunk(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain *self);
extern batt_slice_m_batt_lang__checker_IrStmt batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_Chunk_as_slice(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_Chunk *self);
extern batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrStmt_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_Chunk_next(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_Chunk *self);
extern batt_slice_m_batt_lang__checker_IrStmt batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain_to_slice(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain *self);
extern int64_t batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain_len(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain *self);
extern batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_make(batt_arena *arena);
extern void batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain_push(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain *self, batt_m_batt_lang__checker_IrBlock v);
extern batt_m_batt_lang__checker_IrBlock batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain *self);
extern void batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain *self);
extern batt_opt_ptr_m_batt_lang__checker_IrBlock batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain_last(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain *self);
extern batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrBlock_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain_first_chunk(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain *self);
extern batt_slice_m_batt_lang__checker_IrBlock batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_Chunk_as_slice(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_Chunk *self);
extern batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrBlock_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_Chunk_next(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_Chunk *self);
extern batt_slice_m_batt_lang__checker_IrBlock batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain_to_slice(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain *self);
extern int64_t batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain_len(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain *self);
extern batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_make(batt_arena *arena);
extern void batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain_push(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain *self, batt_m_batt_lang__checker_IrLocal v);
extern batt_m_batt_lang__checker_IrLocal batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain *self);
extern void batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain *self);
extern batt_opt_ptr_m_batt_lang__checker_IrLocal batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain_last(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain *self);
extern batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrLocal_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain_first_chunk(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain *self);
extern batt_slice_m_batt_lang__checker_IrLocal batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_Chunk_as_slice(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_Chunk *self);
extern batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrLocal_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_Chunk_next(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_Chunk *self);
extern batt_slice_m_batt_lang__checker_IrLocal batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain_to_slice(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain *self);
extern int64_t batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain_len(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain *self);
extern batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_make(batt_arena *arena);
extern void batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain_push(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain *self, batt_m_batt_lang__checker_IrAnonFn v);
extern batt_m_batt_lang__checker_IrAnonFn batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain *self);
extern void batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain *self);
extern batt_opt_ptr_m_batt_lang__checker_IrAnonFn batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain_last(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain *self);
extern batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain_first_chunk(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain *self);
extern batt_slice_m_batt_lang__checker_IrAnonFn batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_Chunk_as_slice(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_Chunk *self);
extern batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_Chunk_next(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_Chunk *self);
extern batt_slice_m_batt_lang__checker_IrAnonFn batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain_to_slice(batt_arena *arena, const batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain *self);
extern batt_m_batt_lang__checker_TypeId batt_m_batt_lang__checker_no_type(batt_arena *arena);
extern batt_m_batt_lang__checker_TypeId batt_m_batt_lang__checker_bool_id(batt_arena *arena);
extern batt_m_batt_lang__checker_TypeId batt_m_batt_lang__checker_u8_id(batt_arena *arena);
extern batt_m_batt_lang__checker_TypeId batt_m_batt_lang__checker_i64_id(batt_arena *arena);
extern batt_m_batt_lang__checker_TypeId batt_m_batt_lang__checker_text_id(batt_arena *arena);
extern batt_m_batt_lang__checker_FuncId batt_m_batt_lang__checker_no_func(batt_arena *arena);
extern batt_m_batt_lang__checker_ModuleId batt_m_batt_lang__checker_no_module(batt_arena *arena);
extern batt_m_batt_lang__checker_ExprId batt_m_batt_lang__checker_no_expr(batt_arena *arena);
extern batt_m_batt_lang__checker_LocalId batt_m_batt_lang__checker_no_local(batt_arena *arena);
extern bool batt_m_batt_lang__checker_TypeId_eq(batt_arena *arena, const batt_m_batt_lang__checker_TypeId *self, batt_m_batt_lang__checker_TypeId o);
extern bool batt_m_batt_lang__checker_FuncId_eq(batt_arena *arena, const batt_m_batt_lang__checker_FuncId *self, batt_m_batt_lang__checker_FuncId o);
extern bool batt_m_batt_lang__checker_ModuleId_eq(batt_arena *arena, const batt_m_batt_lang__checker_ModuleId *self, batt_m_batt_lang__checker_ModuleId o);
extern bool batt_m_batt_lang__checker_TypeId_is_none(batt_arena *arena, const batt_m_batt_lang__checker_TypeId *self);
extern bool batt_m_batt_lang__checker_FuncId_is_none(batt_arena *arena, const batt_m_batt_lang__checker_FuncId *self);
extern bool batt_m_batt_lang__checker_ModuleId_is_none(batt_arena *arena, const batt_m_batt_lang__checker_ModuleId *self);
extern bool batt_m_batt_lang__checker_LocalId_is_none(batt_arena *arena, const batt_m_batt_lang__checker_LocalId *self);
extern bool batt_m_batt_lang__checker_IrCheck_is_none(batt_arena *arena, const batt_m_batt_lang__checker_IrCheck *self);
extern bool batt_m_batt_lang__checker_IrCheck_eq(batt_arena *arena, const batt_m_batt_lang__checker_IrCheck *self, batt_m_batt_lang__checker_IrCheck o);
extern int64_t batt_m_batt_lang__checker_Types_len(batt_arena *arena, const batt_m_batt_lang__checker_Types *self);
extern int64_t batt_m_batt_lang__checker_Funcs_len(batt_arena *arena, const batt_m_batt_lang__checker_Funcs *self);
extern int64_t batt_m_batt_lang__checker_Modules_len(batt_arena *arena, const batt_m_batt_lang__checker_Modules *self);
extern bool batt_m_batt_lang__checker_Types_has(batt_arena *arena, const batt_m_batt_lang__checker_Types *self, batt_m_batt_lang__checker_TypeId id);
extern bool batt_m_batt_lang__checker_Funcs_has(batt_arena *arena, const batt_m_batt_lang__checker_Funcs *self, batt_m_batt_lang__checker_FuncId id);
extern bool batt_m_batt_lang__checker_Modules_has(batt_arena *arena, const batt_m_batt_lang__checker_Modules *self, batt_m_batt_lang__checker_ModuleId id);
extern int64_t batt_m_batt_lang__checker_IrExprs_len(batt_arena *arena, const batt_m_batt_lang__checker_IrExprs *self);
extern bool batt_m_batt_lang__checker_IrExprs_has(batt_arena *arena, const batt_m_batt_lang__checker_IrExprs *self, batt_m_batt_lang__checker_ExprId id);
extern bool batt_m_batt_lang__checker_IrBody_has_stmt(batt_arena *arena, const batt_m_batt_lang__checker_IrBody *self, batt_m_batt_lang__checker_StmtId id);
extern bool batt_m_batt_lang__checker_IrBody_has_block(batt_arena *arena, const batt_m_batt_lang__checker_IrBody *self, batt_m_batt_lang__checker_BlockId id);
extern bool batt_m_batt_lang__checker_IrBody_has_local(batt_arena *arena, const batt_m_batt_lang__checker_IrBody *self, batt_m_batt_lang__checker_LocalId id);
extern const batt_m_batt_lang__checker_NamedType * batt_m_batt_lang__checker_Types_at(batt_arena *arena, const batt_m_batt_lang__checker_Types *self, batt_m_batt_lang__checker_TypeId id);
extern const batt_m_batt_lang__checker_FuncInfo * batt_m_batt_lang__checker_Funcs_at(batt_arena *arena, const batt_m_batt_lang__checker_Funcs *self, batt_m_batt_lang__checker_FuncId id);
extern const batt_m_batt_lang__checker_ModuleInfo * batt_m_batt_lang__checker_Modules_at(batt_arena *arena, const batt_m_batt_lang__checker_Modules *self, batt_m_batt_lang__checker_ModuleId id);
extern const batt_m_batt_lang__checker_IrExpr * batt_m_batt_lang__checker_IrExprs_at(batt_arena *arena, const batt_m_batt_lang__checker_IrExprs *self, batt_m_batt_lang__checker_ExprId id);
extern batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_value_type(batt_arena *arena, batt_m_batt_lang__checker_TypeId id);
extern batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_ptr_type(batt_arena *arena, batt_m_batt_lang__checker_TypeId id, bool is_mut);
extern batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_slice_type(batt_arena *arena, batt_m_batt_lang__checker_TypeId id, bool is_mut);
extern batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_written_type(batt_arena *arena, batt_m_batt_lang__ast_TypeExpr te, batt_m_batt_lang__checker_TypeId id);
extern batt_m_batt_lang__checker_TypeId batt_m_batt_lang__checker_Type_id(batt_arena *arena, const batt_m_batt_lang__checker_Type *self);
extern bool batt_m_batt_lang__checker_Type_is_void(batt_arena *arena, const batt_m_batt_lang__checker_Type *self);
extern bool batt_m_batt_lang__checker_Type_is_value(batt_arena *arena, const batt_m_batt_lang__checker_Type *self);
extern bool batt_m_batt_lang__checker_Type_is_ptr(batt_arena *arena, const batt_m_batt_lang__checker_Type *self);
extern bool batt_m_batt_lang__checker_Type_is_slice(batt_arena *arena, const batt_m_batt_lang__checker_Type *self);
extern bool batt_m_batt_lang__checker_Type_is_ref(batt_arena *arena, const batt_m_batt_lang__checker_Type *self);
extern bool batt_m_batt_lang__checker_Type_is_mut(batt_arena *arena, const batt_m_batt_lang__checker_Type *self);
extern batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_Type_read_only(batt_arena *arena, const batt_m_batt_lang__checker_Type *self);
extern batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_Type_with_id(batt_arena *arena, const batt_m_batt_lang__checker_Type *self, batt_m_batt_lang__checker_TypeId id);
extern bool batt_m_batt_lang__checker_Type_eq(batt_arena *arena, const batt_m_batt_lang__checker_Type *self, batt_m_batt_lang__checker_Type o);
extern batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_Expected_or_else(batt_arena *arena, const batt_m_batt_lang__checker_Expected *self, batt_m_batt_lang__checker_Type t);
extern batt_opt_m_batt_lang__checker_Ref batt_m_batt_lang__checker_Expected_pointee(batt_arena *arena, const batt_m_batt_lang__checker_Expected *self);
extern batt_opt_m_batt_lang__checker_Ref batt_m_batt_lang__checker_Expected_slice_of(batt_arena *arena, const batt_m_batt_lang__checker_Expected *self);
extern const batt_m_batt_lang__checker_IrStmt * batt_m_batt_lang__checker_IrBody_stmt(batt_arena *arena, const batt_m_batt_lang__checker_IrBody *self, batt_m_batt_lang__checker_StmtId id);
extern batt_slice_m_batt_lang__checker_StmtId batt_m_batt_lang__checker_IrBody_block(batt_arena *arena, const batt_m_batt_lang__checker_IrBody *self, batt_m_batt_lang__checker_BlockId id);
extern const batt_m_batt_lang__checker_IrLocal * batt_m_batt_lang__checker_IrBody_local(batt_arena *arena, const batt_m_batt_lang__checker_IrBody *self, batt_m_batt_lang__checker_LocalId id);
extern const batt_m_batt_lang__checker_FuncBody * batt_m_batt_lang__checker_CheckedProgram_body(batt_arena *arena, const batt_m_batt_lang__checker_CheckedProgram *self, batt_m_batt_lang__checker_FuncId id);
extern batt_m_batt_lang__checker_Condition batt_m_batt_lang__checker_CheckedProgram_predicate(batt_arena *arena, const batt_m_batt_lang__checker_CheckedProgram *self, batt_m_batt_lang__checker_TypeId id);
extern const batt_m_batt_lang__checker_ModuleNames * batt_m_batt_lang__checker_CheckedProgram_names(batt_arena *arena, const batt_m_batt_lang__checker_CheckedProgram *self, batt_m_batt_lang__checker_ModuleId id);
extern batt_m_batt_lang__checker_CheckResult batt_m_batt_lang__checker_check_program(batt_arena *arena, batt_m_batt_lang__ast_PlatformFile pf, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_slice_m_batt_lang__loader_Module mods, batt_m_batt_lang__ast_SourceFile sf, batt_slice_m_batt_lang__loader_EmbedAsset embeds);

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__checker_TypeId _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain *self, const char *, int) {
    return batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_pop(arena, self);
}
#else
static inline batt_m_batt_lang__checker_TypeId _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_len(arena, self) > INT64_C(0)), "requires failed: pop", _batt_file, _batt_line);
    return batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_pop(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain *self, const char *, int) {
    batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_drop(arena, self);
}
#else
static inline void _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_len(arena, self) > INT64_C(0)), "requires failed: drop", _batt_file, _batt_line);
    batt_m_util__chunk_chain__T_batt_lang__checker_TypeId_ChunkChain_drop(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__checker_FuncId _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain *self, const char *, int) {
    return batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_pop(arena, self);
}
#else
static inline batt_m_batt_lang__checker_FuncId _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_len(arena, self) > INT64_C(0)), "requires failed: pop", _batt_file, _batt_line);
    return batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_pop(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain *self, const char *, int) {
    batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_drop(arena, self);
}
#else
static inline void _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_len(arena, self) > INT64_C(0)), "requires failed: drop", _batt_file, _batt_line);
    batt_m_util__chunk_chain__T_batt_lang__checker_FuncId_ChunkChain_drop(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__checker_IrExpr _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain *self, const char *, int) {
    return batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain_pop(arena, self);
}
#else
static inline batt_m_batt_lang__checker_IrExpr _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain_len(arena, self) > INT64_C(0)), "requires failed: pop", _batt_file, _batt_line);
    return batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain_pop(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain *self, const char *, int) {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain_drop(arena, self);
}
#else
static inline void _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain_len(arena, self) > INT64_C(0)), "requires failed: drop", _batt_file, _batt_line);
    batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain_drop(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__checker_IrStmt _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain *self, const char *, int) {
    return batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain_pop(arena, self);
}
#else
static inline batt_m_batt_lang__checker_IrStmt _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain_len(arena, self) > INT64_C(0)), "requires failed: pop", _batt_file, _batt_line);
    return batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain_pop(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain *self, const char *, int) {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain_drop(arena, self);
}
#else
static inline void _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain_len(arena, self) > INT64_C(0)), "requires failed: drop", _batt_file, _batt_line);
    batt_m_util__chunk_chain__T_batt_lang__checker_IrStmt_ChunkChain_drop(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__checker_IrBlock _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain *self, const char *, int) {
    return batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain_pop(arena, self);
}
#else
static inline batt_m_batt_lang__checker_IrBlock _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain_len(arena, self) > INT64_C(0)), "requires failed: pop", _batt_file, _batt_line);
    return batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain_pop(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain *self, const char *, int) {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain_drop(arena, self);
}
#else
static inline void _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain_len(arena, self) > INT64_C(0)), "requires failed: drop", _batt_file, _batt_line);
    batt_m_util__chunk_chain__T_batt_lang__checker_IrBlock_ChunkChain_drop(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__checker_IrLocal _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain *self, const char *, int) {
    return batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain_pop(arena, self);
}
#else
static inline batt_m_batt_lang__checker_IrLocal _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain_len(arena, self) > INT64_C(0)), "requires failed: pop", _batt_file, _batt_line);
    return batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain_pop(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain *self, const char *, int) {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain_drop(arena, self);
}
#else
static inline void _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain_len(arena, self) > INT64_C(0)), "requires failed: drop", _batt_file, _batt_line);
    batt_m_util__chunk_chain__T_batt_lang__checker_IrLocal_ChunkChain_drop(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__checker_IrAnonFn _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain *self, const char *, int) {
    return batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain_pop(arena, self);
}
#else
static inline batt_m_batt_lang__checker_IrAnonFn _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain_pop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain_len(arena, self) > INT64_C(0)), "requires failed: pop", _batt_file, _batt_line);
    return batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain_pop(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain *self, const char *, int) {
    batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain_drop(arena, self);
}
#else
static inline void _batt_call_fn_batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain_drop(batt_arena *arena, batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain_len(arena, self) > INT64_C(0)), "requires failed: drop", _batt_file, _batt_line);
    batt_m_util__chunk_chain__T_batt_lang__checker_IrAnonFn_ChunkChain_drop(arena, self);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline const batt_m_batt_lang__checker_NamedType * _batt_call_fn_batt_m_batt_lang__checker_Types_at(batt_arena *arena, const batt_m_batt_lang__checker_Types *self, batt_m_batt_lang__checker_TypeId id, const char *, int) {
    return batt_m_batt_lang__checker_Types_at(arena, self, id);
}
#else
static inline const batt_m_batt_lang__checker_NamedType * _batt_call_fn_batt_m_batt_lang__checker_Types_at(batt_arena *arena, const batt_m_batt_lang__checker_Types *self, batt_m_batt_lang__checker_TypeId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_Types_has(arena, self, id), "requires failed: at", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_Types_at(arena, self, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline const batt_m_batt_lang__checker_FuncInfo * _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(batt_arena *arena, const batt_m_batt_lang__checker_Funcs *self, batt_m_batt_lang__checker_FuncId id, const char *, int) {
    return batt_m_batt_lang__checker_Funcs_at(arena, self, id);
}
#else
static inline const batt_m_batt_lang__checker_FuncInfo * _batt_call_fn_batt_m_batt_lang__checker_Funcs_at(batt_arena *arena, const batt_m_batt_lang__checker_Funcs *self, batt_m_batt_lang__checker_FuncId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_Funcs_has(arena, self, id), "requires failed: at", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_Funcs_at(arena, self, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline const batt_m_batt_lang__checker_ModuleInfo * _batt_call_fn_batt_m_batt_lang__checker_Modules_at(batt_arena *arena, const batt_m_batt_lang__checker_Modules *self, batt_m_batt_lang__checker_ModuleId id, const char *, int) {
    return batt_m_batt_lang__checker_Modules_at(arena, self, id);
}
#else
static inline const batt_m_batt_lang__checker_ModuleInfo * _batt_call_fn_batt_m_batt_lang__checker_Modules_at(batt_arena *arena, const batt_m_batt_lang__checker_Modules *self, batt_m_batt_lang__checker_ModuleId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_Modules_has(arena, self, id), "requires failed: at", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_Modules_at(arena, self, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline const batt_m_batt_lang__checker_IrExpr * _batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(batt_arena *arena, const batt_m_batt_lang__checker_IrExprs *self, batt_m_batt_lang__checker_ExprId id, const char *, int) {
    return batt_m_batt_lang__checker_IrExprs_at(arena, self, id);
}
#else
static inline const batt_m_batt_lang__checker_IrExpr * _batt_call_fn_batt_m_batt_lang__checker_IrExprs_at(batt_arena *arena, const batt_m_batt_lang__checker_IrExprs *self, batt_m_batt_lang__checker_ExprId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrExprs_has(arena, self, id), "requires failed: at", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_IrExprs_at(arena, self, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__checker_Type _batt_call_fn_batt_m_batt_lang__checker_value_type(batt_arena *arena, batt_m_batt_lang__checker_TypeId id, const char *, int) {
    return batt_m_batt_lang__checker_value_type(arena, id);
}
#else
static inline batt_m_batt_lang__checker_Type _batt_call_fn_batt_m_batt_lang__checker_value_type(batt_arena *arena, batt_m_batt_lang__checker_TypeId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(!batt_m_batt_lang__checker_TypeId_is_none(arena, &id), "requires failed: value_type", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_value_type(arena, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__checker_Type _batt_call_fn_batt_m_batt_lang__checker_ptr_type(batt_arena *arena, batt_m_batt_lang__checker_TypeId id, bool is_mut, const char *, int) {
    return batt_m_batt_lang__checker_ptr_type(arena, id, is_mut);
}
#else
static inline batt_m_batt_lang__checker_Type _batt_call_fn_batt_m_batt_lang__checker_ptr_type(batt_arena *arena, batt_m_batt_lang__checker_TypeId id, bool is_mut, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(!batt_m_batt_lang__checker_TypeId_is_none(arena, &id), "requires failed: ptr_type", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_ptr_type(arena, id, is_mut);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__checker_Type _batt_call_fn_batt_m_batt_lang__checker_slice_type(batt_arena *arena, batt_m_batt_lang__checker_TypeId id, bool is_mut, const char *, int) {
    return batt_m_batt_lang__checker_slice_type(arena, id, is_mut);
}
#else
static inline batt_m_batt_lang__checker_Type _batt_call_fn_batt_m_batt_lang__checker_slice_type(batt_arena *arena, batt_m_batt_lang__checker_TypeId id, bool is_mut, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(!batt_m_batt_lang__checker_TypeId_is_none(arena, &id), "requires failed: slice_type", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_slice_type(arena, id, is_mut);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__checker_Type _batt_call_fn_batt_m_batt_lang__checker_written_type(batt_arena *arena, batt_m_batt_lang__ast_TypeExpr te, batt_m_batt_lang__checker_TypeId id, const char *, int) {
    return batt_m_batt_lang__checker_written_type(arena, te, id);
}
#else
static inline batt_m_batt_lang__checker_Type _batt_call_fn_batt_m_batt_lang__checker_written_type(batt_arena *arena, batt_m_batt_lang__ast_TypeExpr te, batt_m_batt_lang__checker_TypeId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(!batt_m_batt_lang__checker_TypeId_is_none(arena, &id), "requires failed: written_type", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_written_type(arena, te, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__checker_Type _batt_call_fn_batt_m_batt_lang__checker_Type_with_id(batt_arena *arena, const batt_m_batt_lang__checker_Type *self, batt_m_batt_lang__checker_TypeId id, const char *, int) {
    return batt_m_batt_lang__checker_Type_with_id(arena, self, id);
}
#else
static inline batt_m_batt_lang__checker_Type _batt_call_fn_batt_m_batt_lang__checker_Type_with_id(batt_arena *arena, const batt_m_batt_lang__checker_Type *self, batt_m_batt_lang__checker_TypeId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(!batt_m_batt_lang__checker_TypeId_is_none(arena, &id), "requires failed: with_id", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_Type_with_id(arena, self, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline const batt_m_batt_lang__checker_IrStmt * _batt_call_fn_batt_m_batt_lang__checker_IrBody_stmt(batt_arena *arena, const batt_m_batt_lang__checker_IrBody *self, batt_m_batt_lang__checker_StmtId id, const char *, int) {
    return batt_m_batt_lang__checker_IrBody_stmt(arena, self, id);
}
#else
static inline const batt_m_batt_lang__checker_IrStmt * _batt_call_fn_batt_m_batt_lang__checker_IrBody_stmt(batt_arena *arena, const batt_m_batt_lang__checker_IrBody *self, batt_m_batt_lang__checker_StmtId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrBody_has_stmt(arena, self, id), "requires failed: stmt", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_IrBody_stmt(arena, self, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_slice_m_batt_lang__checker_StmtId _batt_call_fn_batt_m_batt_lang__checker_IrBody_block(batt_arena *arena, const batt_m_batt_lang__checker_IrBody *self, batt_m_batt_lang__checker_BlockId id, const char *, int) {
    return batt_m_batt_lang__checker_IrBody_block(arena, self, id);
}
#else
static inline batt_slice_m_batt_lang__checker_StmtId _batt_call_fn_batt_m_batt_lang__checker_IrBody_block(batt_arena *arena, const batt_m_batt_lang__checker_IrBody *self, batt_m_batt_lang__checker_BlockId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrBody_has_block(arena, self, id), "requires failed: block", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_IrBody_block(arena, self, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline const batt_m_batt_lang__checker_IrLocal * _batt_call_fn_batt_m_batt_lang__checker_IrBody_local(batt_arena *arena, const batt_m_batt_lang__checker_IrBody *self, batt_m_batt_lang__checker_LocalId id, const char *, int) {
    return batt_m_batt_lang__checker_IrBody_local(arena, self, id);
}
#else
static inline const batt_m_batt_lang__checker_IrLocal * _batt_call_fn_batt_m_batt_lang__checker_IrBody_local(batt_arena *arena, const batt_m_batt_lang__checker_IrBody *self, batt_m_batt_lang__checker_LocalId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_IrBody_has_local(arena, self, id), "requires failed: local", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_IrBody_local(arena, self, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline const batt_m_batt_lang__checker_FuncBody * _batt_call_fn_batt_m_batt_lang__checker_CheckedProgram_body(batt_arena *arena, const batt_m_batt_lang__checker_CheckedProgram *self, batt_m_batt_lang__checker_FuncId id, const char *, int) {
    return batt_m_batt_lang__checker_CheckedProgram_body(arena, self, id);
}
#else
static inline const batt_m_batt_lang__checker_FuncBody * _batt_call_fn_batt_m_batt_lang__checker_CheckedProgram_body(batt_arena *arena, const batt_m_batt_lang__checker_CheckedProgram *self, batt_m_batt_lang__checker_FuncId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_Funcs_has(arena, &self->funcs, id), "requires failed: body", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_CheckedProgram_body(arena, self, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__checker_Condition _batt_call_fn_batt_m_batt_lang__checker_CheckedProgram_predicate(batt_arena *arena, const batt_m_batt_lang__checker_CheckedProgram *self, batt_m_batt_lang__checker_TypeId id, const char *, int) {
    return batt_m_batt_lang__checker_CheckedProgram_predicate(arena, self, id);
}
#else
static inline batt_m_batt_lang__checker_Condition _batt_call_fn_batt_m_batt_lang__checker_CheckedProgram_predicate(batt_arena *arena, const batt_m_batt_lang__checker_CheckedProgram *self, batt_m_batt_lang__checker_TypeId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_Types_has(arena, &self->types, id), "requires failed: predicate", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_CheckedProgram_predicate(arena, self, id);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline const batt_m_batt_lang__checker_ModuleNames * _batt_call_fn_batt_m_batt_lang__checker_CheckedProgram_names(batt_arena *arena, const batt_m_batt_lang__checker_CheckedProgram *self, batt_m_batt_lang__checker_ModuleId id, const char *, int) {
    return batt_m_batt_lang__checker_CheckedProgram_names(arena, self, id);
}
#else
static inline const batt_m_batt_lang__checker_ModuleNames * _batt_call_fn_batt_m_batt_lang__checker_CheckedProgram_names(batt_arena *arena, const batt_m_batt_lang__checker_CheckedProgram *self, batt_m_batt_lang__checker_ModuleId id, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_Modules_has(arena, &self->modules, id), "requires failed: names", _batt_file, _batt_line);
    return batt_m_batt_lang__checker_CheckedProgram_names(arena, self, id);
}
#endif

