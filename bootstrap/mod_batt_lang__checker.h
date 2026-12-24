#pragma once
#include "_batt_plat.h"
#include "mod_batt_lang__ast.h"
#include "mod_util__diag.h"
#include "mod_batt_lang__loader.h"
#include "mod_batt_lang__token.h"
#include "mod_util__text_hash_map__V_i64.h"

typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain;
typedef struct batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk;
typedef struct batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_Type;
typedef struct batt_m_batt_lang__checker_FieldInfo batt_m_batt_lang__checker_FieldInfo;
typedef struct batt_m_batt_lang__checker_EnumValueInfo batt_m_batt_lang__checker_EnumValueInfo;
typedef struct batt_m_batt_lang__checker_VariantInfo batt_m_batt_lang__checker_VariantInfo;
typedef struct batt_m_batt_lang__checker_ResolvedSig batt_m_batt_lang__checker_ResolvedSig;
typedef struct batt_m_batt_lang__checker_OpInfo batt_m_batt_lang__checker_OpInfo;
typedef struct batt_m_batt_lang__checker_NamedType batt_m_batt_lang__checker_NamedType;
typedef struct batt_m_batt_lang__checker_IrExpr batt_m_batt_lang__checker_IrExpr;
typedef struct batt_m_batt_lang__checker_IrVariant batt_m_batt_lang__checker_IrVariant;
typedef struct batt_m_batt_lang__checker_IrFieldInit batt_m_batt_lang__checker_IrFieldInit;
typedef struct batt_m_batt_lang__checker_IrBinary batt_m_batt_lang__checker_IrBinary;
typedef struct batt_m_batt_lang__checker_IrOrElse batt_m_batt_lang__checker_IrOrElse;
typedef struct batt_m_batt_lang__checker_IrIndex batt_m_batt_lang__checker_IrIndex;
typedef struct batt_m_batt_lang__checker_IrTextSub batt_m_batt_lang__checker_IrTextSub;
typedef struct batt_m_batt_lang__checker_IrField batt_m_batt_lang__checker_IrField;
typedef struct batt_m_batt_lang__checker_IrCall batt_m_batt_lang__checker_IrCall;
typedef struct batt_m_batt_lang__checker_IrValueCall batt_m_batt_lang__checker_IrValueCall;
typedef struct batt_m_batt_lang__checker_IrMethod batt_m_batt_lang__checker_IrMethod;
typedef struct batt_m_batt_lang__checker_IrBuiltin batt_m_batt_lang__checker_IrBuiltin;
typedef struct batt_m_batt_lang__checker_IrSliceCall batt_m_batt_lang__checker_IrSliceCall;
typedef struct batt_m_batt_lang__checker_IrInspect batt_m_batt_lang__checker_IrInspect;
typedef struct batt_m_batt_lang__checker_IrBody batt_m_batt_lang__checker_IrBody;
typedef struct batt_m_batt_lang__checker_EntryInfo batt_m_batt_lang__checker_EntryInfo;
typedef struct batt_m_batt_lang__checker_FuncInfo batt_m_batt_lang__checker_FuncInfo;
typedef struct batt_m_batt_lang__checker_EffectInfo batt_m_batt_lang__checker_EffectInfo;
typedef struct batt_m_batt_lang__checker_ModuleInfo batt_m_batt_lang__checker_ModuleInfo;
typedef struct batt_m_batt_lang__checker_ModuleNames batt_m_batt_lang__checker_ModuleNames;
typedef struct batt_m_batt_lang__checker_TestInfo batt_m_batt_lang__checker_TestInfo;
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
typedef enum batt_m_batt_lang__checker_TypeAssume : int32_t {
    batt_m_batt_lang__checker_TypeAssume_None = 0,
    batt_m_batt_lang__checker_TypeAssume_Unmut = 1,
    batt_m_batt_lang__checker_TypeAssume_Mut = 2,
    batt_m_batt_lang__checker_TypeAssume_UnmutRef = 3,
    batt_m_batt_lang__checker_TypeAssume_MutRef = 4,
} batt_m_batt_lang__checker_TypeAssume;
typedef struct batt_m_batt_lang__checker_IrNode batt_m_batt_lang__checker_IrNode;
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
typedef struct batt_m_batt_lang__checker_CheckResult batt_m_batt_lang__checker_CheckResult;
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain, batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain)
BATT_DECLARE_SLICE(m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk)
BATT_DECLARE_SLICE(m_batt_lang__checker_Type, batt_m_batt_lang__checker_Type)
BATT_DECLARE_SLICE(m_batt_lang__checker_FieldInfo, batt_m_batt_lang__checker_FieldInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_EnumValueInfo, batt_m_batt_lang__checker_EnumValueInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_VariantInfo, batt_m_batt_lang__checker_VariantInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_ResolvedSig, batt_m_batt_lang__checker_ResolvedSig)
BATT_DECLARE_SLICE(m_batt_lang__checker_OpInfo, batt_m_batt_lang__checker_OpInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_NamedType, batt_m_batt_lang__checker_NamedType)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrExpr, batt_m_batt_lang__checker_IrExpr)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrVariant, batt_m_batt_lang__checker_IrVariant)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrFieldInit, batt_m_batt_lang__checker_IrFieldInit)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrBinary, batt_m_batt_lang__checker_IrBinary)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrOrElse, batt_m_batt_lang__checker_IrOrElse)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrIndex, batt_m_batt_lang__checker_IrIndex)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrTextSub, batt_m_batt_lang__checker_IrTextSub)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrField, batt_m_batt_lang__checker_IrField)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrCall, batt_m_batt_lang__checker_IrCall)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrValueCall, batt_m_batt_lang__checker_IrValueCall)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrMethod, batt_m_batt_lang__checker_IrMethod)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrBuiltin, batt_m_batt_lang__checker_IrBuiltin)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrSliceCall, batt_m_batt_lang__checker_IrSliceCall)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrInspect, batt_m_batt_lang__checker_IrInspect)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrBody, batt_m_batt_lang__checker_IrBody)
BATT_DECLARE_SLICE(m_batt_lang__checker_EntryInfo, batt_m_batt_lang__checker_EntryInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_FuncInfo, batt_m_batt_lang__checker_FuncInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_EffectInfo, batt_m_batt_lang__checker_EffectInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_ModuleInfo, batt_m_batt_lang__checker_ModuleInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_ModuleNames, batt_m_batt_lang__checker_ModuleNames)
BATT_DECLARE_SLICE(m_batt_lang__checker_TestInfo, batt_m_batt_lang__checker_TestInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_CheckedProgram, batt_m_batt_lang__checker_CheckedProgram)
BATT_DECLARE_SLICE(m_batt_lang__checker_TypeKind, batt_m_batt_lang__checker_TypeKind)
BATT_DECLARE_SLICE(m_batt_lang__checker_TypeAssume, batt_m_batt_lang__checker_TypeAssume)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrNode, batt_m_batt_lang__checker_IrNode)
BATT_DECLARE_SLICE(m_batt_lang__checker_IrBound, batt_m_batt_lang__checker_IrBound)
BATT_DECLARE_SLICE(m_batt_lang__checker_SliceOp, batt_m_batt_lang__checker_SliceOp)
BATT_DECLARE_SLICE(m_batt_lang__checker_Condition, batt_m_batt_lang__checker_Condition)
BATT_DECLARE_SLICE(m_batt_lang__checker_CheckResult, batt_m_batt_lang__checker_CheckResult)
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
struct batt_m_batt_lang__checker_Type {
    bool is_ptr;
    bool is_slice;
    bool is_mut;
    int64_t type_id;
};
struct batt_m_batt_lang__checker_FieldInfo {
    batt_text name;
    batt_m_batt_lang__checker_Type typ;
};
struct batt_m_batt_lang__checker_EnumValueInfo {
    batt_text name;
    int64_t value;
};
struct batt_m_batt_lang__checker_VariantInfo {
    batt_text name;
    int64_t tag;
    bool has_payload;
    batt_m_batt_lang__checker_Type payload;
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
};
struct batt_m_batt_lang__checker_OpInfo {
    bool is_builtin;
    bool needs_arena;
    bool has_decl;
    batt_m_batt_lang__ast_OperationDecl decl;
    int64_t func_id;
    int64_t owner_id;
    bool mutate;
    batt_text name;
    batt_m_batt_lang__checker_ResolvedSig sig;
    batt_slice_m_batt_lang__checker_Condition conds;
};
struct batt_m_batt_lang__checker_NamedType {
    int64_t id;
    batt_text name;
    batt_text module_name;
    batt_text cname;
    batt_text slice_key;
    batt_m_batt_lang__checker_TypeKind kind;
    bool is_opaque;
    bool is_sealed;
    int64_t base_id;
    batt_m_batt_lang__checker_TypeAssume assume;
    bool has_refined_decl;
    batt_m_batt_lang__ast_RefinedTypeDecl refined_decl;
    batt_slice_m_batt_lang__checker_FieldInfo fields;
    batt_slice_m_batt_lang__checker_EnumValueInfo enum_values;
    batt_slice_m_batt_lang__checker_VariantInfo variants;
    batt_slice_m_batt_lang__checker_OpInfo ops;
    batt_m_batt_lang__checker_ResolvedSig fn_sig;
};
struct batt_m_batt_lang__checker_IrVariant {
    int64_t variant;
    int64_t payload;
};
struct batt_m_batt_lang__checker_IrFieldInit {
    int64_t field;
    int64_t value;
};
struct batt_m_batt_lang__checker_IrBinary {
    batt_m_batt_lang__token_Kind op;
    int64_t left;
    int64_t right;
};
struct batt_m_batt_lang__checker_IrOrElse {
    batt_slice_i64 lefts;
    int64_t fallback;
};
struct batt_m_batt_lang__checker_IrIndex {
    int64_t x;
    int64_t index;
};
struct batt_m_batt_lang__checker_IrField {
    int64_t x;
    bool arrow;
    int64_t field;
};
struct batt_m_batt_lang__checker_IrCall {
    int64_t func_id;
    batt_slice_i64 args;
};
struct batt_m_batt_lang__checker_IrValueCall {
    int64_t callee;
    batt_slice_i64 args;
};
struct batt_m_batt_lang__checker_IrMethod {
    int64_t func_id;
    int64_t recv;
    bool arrow;
    batt_slice_i64 args;
};
struct batt_m_batt_lang__checker_IrBuiltin {
    int64_t op;
    int64_t recv;
    bool arrow;
    batt_slice_i64 args;
};
struct batt_m_batt_lang__checker_IrSliceCall {
    batt_m_batt_lang__checker_SliceOp op;
    int64_t x;
};
struct batt_m_batt_lang__checker_IrInspect {
    int64_t x;
    bool arrow;
};
struct batt_m_batt_lang__checker_IrBody {
    batt_slice_m_batt_lang__checker_IrExpr exprs;
    int64_t root;
};
struct batt_m_batt_lang__checker_EntryInfo {
    batt_m_batt_lang__ast_EntryDecl decl;
    batt_m_batt_lang__checker_ResolvedSig sig;
    batt_slice_m_batt_lang__checker_Condition conds;
};
struct batt_m_batt_lang__checker_FuncInfo {
    int64_t id;
    batt_text module_name;
    int64_t recv_type_id;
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
};
struct batt_m_batt_lang__checker_EffectInfo {
    batt_text pkg_name;
    batt_text alias;
    batt_m_batt_lang__loader_LoadedEffect eff_ast;
    batt_slice_i64 type_ids;
};
struct batt_m_batt_lang__checker_ModuleInfo {
    batt_text name;
    batt_m_batt_lang__loader_Module mod_ast;
    batt_slice_i64 pub_type_ids;
    batt_slice_i64 all_type_ids;
    batt_slice_i64 pub_func_ids;
    batt_slice_i64 all_func_ids;
};
struct batt_m_batt_lang__checker_ModuleNames {
    batt_m_util__text_hash_map__V_i64_TextHashMap pub_types;
    batt_m_util__text_hash_map__V_i64_TextHashMap all_types;
    batt_m_util__text_hash_map__V_i64_TextHashMap pub_funcs;
    batt_m_util__text_hash_map__V_i64_TextHashMap all_funcs;
};
struct batt_m_batt_lang__checker_TestInfo {
    int64_t id;
    int64_t func_id;
    int64_t module_idx;
    batt_m_batt_lang__ast_TestKind kind;
    batt_text name;
    batt_text expect_msg;
    batt_text file;
    int64_t line;
    batt_text cname;
};
struct batt_m_batt_lang__checker_CheckedProgram {
    batt_m_batt_lang__ast_PlatformFile platform_file;
    batt_slice_m_batt_lang__checker_EffectInfo effects;
    batt_m_batt_lang__ast_SourceFile source_file;
    batt_slice_m_batt_lang__checker_NamedType types;
    batt_slice_m_batt_lang__checker_Condition predicates;
    batt_slice_i64 platform_type_ids;
    batt_slice_i64 main_type_ids;
    const batt_m_util__text_hash_map__V_i64_TextHashMap *platform_type_names;
    const batt_m_util__text_hash_map__V_i64_TextHashMap *main_type_names;
    batt_slice_m_batt_lang__checker_ModuleInfo modules;
    batt_slice_m_batt_lang__checker_ModuleNames module_names;
    batt_slice_m_batt_lang__checker_EntryInfo entries;
    batt_slice_m_batt_lang__checker_FuncInfo funcs;
    batt_slice_i64 main_func_ids;
    const batt_m_util__text_hash_map__V_i64_TextHashMap *main_func_names;
    batt_slice_m_batt_lang__loader_EmbedAsset embeds;
    batt_slice_m_batt_lang__checker_TestInfo tests;
};
typedef enum batt_m_batt_lang__checker_IrBound_tag : int32_t {
    batt_m_batt_lang__checker_IrBound_tag_None = 0,
    batt_m_batt_lang__checker_IrBound_tag_At = 1,
} batt_m_batt_lang__checker_IrBound_tag;
struct batt_m_batt_lang__checker_IrBound {
    batt_m_batt_lang__checker_IrBound_tag tag;
    union {
        int64_t At;
    } data;
};
typedef enum batt_m_batt_lang__checker_Condition_tag : int32_t {
    batt_m_batt_lang__checker_Condition_tag_None = 0,
    batt_m_batt_lang__checker_Condition_tag_Typed = 1,
} batt_m_batt_lang__checker_Condition_tag;
struct batt_m_batt_lang__checker_Condition {
    batt_m_batt_lang__checker_Condition_tag tag;
    union {
        batt_m_batt_lang__checker_IrBody Typed;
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
struct batt_m_batt_lang__checker_IrTextSub {
    int64_t x;
    batt_m_batt_lang__checker_IrBound low;
    batt_m_batt_lang__checker_IrBound high;
};
typedef enum batt_m_batt_lang__checker_IrNode_tag : int32_t {
    batt_m_batt_lang__checker_IrNode_tag_SelfValue = 0,
    batt_m_batt_lang__checker_IrNode_tag_Receiver = 1,
    batt_m_batt_lang__checker_IrNode_tag_Param = 2,
    batt_m_batt_lang__checker_IrNode_tag_Result = 3,
    batt_m_batt_lang__checker_IrNode_tag_FuncValue = 4,
    batt_m_batt_lang__checker_IrNode_tag_Int = 5,
    batt_m_batt_lang__checker_IrNode_tag_Bool = 6,
    batt_m_batt_lang__checker_IrNode_tag_Text = 7,
    batt_m_batt_lang__checker_IrNode_tag_Embed = 8,
    batt_m_batt_lang__checker_IrNode_tag_EnumValue = 9,
    batt_m_batt_lang__checker_IrNode_tag_Variant = 10,
    batt_m_batt_lang__checker_IrNode_tag_Struct = 11,
    batt_m_batt_lang__checker_IrNode_tag_Paren = 12,
    batt_m_batt_lang__checker_IrNode_tag_Not = 13,
    batt_m_batt_lang__checker_IrNode_tag_Neg = 14,
    batt_m_batt_lang__checker_IrNode_tag_Deref = 15,
    batt_m_batt_lang__checker_IrNode_tag_AddrOf = 16,
    batt_m_batt_lang__checker_IrNode_tag_Binary = 17,
    batt_m_batt_lang__checker_IrNode_tag_OrElse = 18,
    batt_m_batt_lang__checker_IrNode_tag_Index = 19,
    batt_m_batt_lang__checker_IrNode_tag_TextSub = 20,
    batt_m_batt_lang__checker_IrNode_tag_Field = 21,
    batt_m_batt_lang__checker_IrNode_tag_DirectCall = 22,
    batt_m_batt_lang__checker_IrNode_tag_ValueCall = 23,
    batt_m_batt_lang__checker_IrNode_tag_Method = 24,
    batt_m_batt_lang__checker_IrNode_tag_Builtin = 25,
    batt_m_batt_lang__checker_IrNode_tag_SliceOp = 26,
    batt_m_batt_lang__checker_IrNode_tag_Inspect = 27,
} batt_m_batt_lang__checker_IrNode_tag;
struct batt_m_batt_lang__checker_IrNode {
    batt_m_batt_lang__checker_IrNode_tag tag;
    union {
        int64_t Param;
        int64_t FuncValue;
        batt_text Int;
        bool Bool;
        batt_text Text;
        int64_t Embed;
        int64_t EnumValue;
        batt_m_batt_lang__checker_IrVariant Variant;
        batt_slice_m_batt_lang__checker_IrFieldInit Struct;
        int64_t Paren;
        int64_t Not;
        int64_t Neg;
        int64_t Deref;
        int64_t AddrOf;
        batt_m_batt_lang__checker_IrBinary Binary;
        batt_m_batt_lang__checker_IrOrElse OrElse;
        batt_m_batt_lang__checker_IrIndex Index;
        batt_m_batt_lang__checker_IrTextSub TextSub;
        batt_m_batt_lang__checker_IrField Field;
        batt_m_batt_lang__checker_IrCall DirectCall;
        batt_m_batt_lang__checker_IrValueCall ValueCall;
        batt_m_batt_lang__checker_IrMethod Method;
        batt_m_batt_lang__checker_IrBuiltin Builtin;
        batt_m_batt_lang__checker_IrSliceCall SliceOp;
        batt_m_batt_lang__checker_IrInspect Inspect;
    } data;
};
struct batt_m_batt_lang__checker_IrExpr {
    batt_m_util__diag_Pos pos;
    batt_m_batt_lang__checker_Type typ;
    bool is_opt;
    batt_m_batt_lang__checker_IrNode node;
};
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain, batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_ChunkChain)
BATT_DEFINE_SLICE_OPS(m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk, batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_OptChunk)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_Type, batt_m_batt_lang__checker_Type)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_FieldInfo, batt_m_batt_lang__checker_FieldInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_EnumValueInfo, batt_m_batt_lang__checker_EnumValueInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_VariantInfo, batt_m_batt_lang__checker_VariantInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_ResolvedSig, batt_m_batt_lang__checker_ResolvedSig)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_OpInfo, batt_m_batt_lang__checker_OpInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_NamedType, batt_m_batt_lang__checker_NamedType)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrExpr, batt_m_batt_lang__checker_IrExpr)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrVariant, batt_m_batt_lang__checker_IrVariant)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrFieldInit, batt_m_batt_lang__checker_IrFieldInit)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrBinary, batt_m_batt_lang__checker_IrBinary)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrOrElse, batt_m_batt_lang__checker_IrOrElse)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrIndex, batt_m_batt_lang__checker_IrIndex)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrTextSub, batt_m_batt_lang__checker_IrTextSub)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrField, batt_m_batt_lang__checker_IrField)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrCall, batt_m_batt_lang__checker_IrCall)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrValueCall, batt_m_batt_lang__checker_IrValueCall)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrMethod, batt_m_batt_lang__checker_IrMethod)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrBuiltin, batt_m_batt_lang__checker_IrBuiltin)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrSliceCall, batt_m_batt_lang__checker_IrSliceCall)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrInspect, batt_m_batt_lang__checker_IrInspect)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrBody, batt_m_batt_lang__checker_IrBody)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_EntryInfo, batt_m_batt_lang__checker_EntryInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_FuncInfo, batt_m_batt_lang__checker_FuncInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_EffectInfo, batt_m_batt_lang__checker_EffectInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_ModuleInfo, batt_m_batt_lang__checker_ModuleInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_ModuleNames, batt_m_batt_lang__checker_ModuleNames)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_TestInfo, batt_m_batt_lang__checker_TestInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_CheckedProgram, batt_m_batt_lang__checker_CheckedProgram)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_TypeKind, batt_m_batt_lang__checker_TypeKind)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_TypeAssume, batt_m_batt_lang__checker_TypeAssume)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrNode, batt_m_batt_lang__checker_IrNode)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_IrBound, batt_m_batt_lang__checker_IrBound)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_SliceOp, batt_m_batt_lang__checker_SliceOp)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_Condition, batt_m_batt_lang__checker_Condition)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_CheckResult, batt_m_batt_lang__checker_CheckResult)

#ifndef _BATT_OPT_ptr_m_batt_lang__checker_IrExpr
#define _BATT_OPT_ptr_m_batt_lang__checker_IrExpr
typedef struct batt_opt_ptr_m_batt_lang__checker_IrExpr { bool ok; const batt_m_batt_lang__checker_IrExpr *value; } batt_opt_ptr_m_batt_lang__checker_IrExpr;
#endif
#ifndef _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk
#define _BATT_OPT_ptr_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk
typedef struct batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk { bool ok; const batt_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk *value; } batt_opt_ptr_m_util__chunk_chain__T_batt_lang__checker_IrExpr_Chunk;
#endif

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
extern batt_opt_m_batt_lang__checker_SliceOp batt_m_batt_lang__checker_slice_op_named(batt_arena *arena, batt_text name);
extern batt_m_batt_lang__checker_CheckResult batt_m_batt_lang__checker_check_program(batt_arena *arena, batt_m_batt_lang__ast_PlatformFile pf, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_slice_m_batt_lang__loader_Module mods, batt_m_batt_lang__ast_SourceFile sf, batt_slice_m_batt_lang__loader_EmbedAsset embeds);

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

