#pragma once
#include "_batt_plat.h"
#include "mod_batt_lang__ast.h"
#include "mod_util__diag.h"
#include "mod_batt_lang__loader.h"
#include "mod_util__text_hash_map__V_i64.h"

typedef struct batt_m_batt_lang__checker_Type batt_m_batt_lang__checker_Type;
typedef struct batt_m_batt_lang__checker_FieldInfo batt_m_batt_lang__checker_FieldInfo;
typedef struct batt_m_batt_lang__checker_EnumValueInfo batt_m_batt_lang__checker_EnumValueInfo;
typedef struct batt_m_batt_lang__checker_VariantInfo batt_m_batt_lang__checker_VariantInfo;
typedef struct batt_m_batt_lang__checker_ResolvedSig batt_m_batt_lang__checker_ResolvedSig;
typedef struct batt_m_batt_lang__checker_OpInfo batt_m_batt_lang__checker_OpInfo;
typedef struct batt_m_batt_lang__checker_NamedType batt_m_batt_lang__checker_NamedType;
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
typedef struct batt_m_batt_lang__checker_CheckResult batt_m_batt_lang__checker_CheckResult;
BATT_DECLARE_SLICE(m_batt_lang__checker_Type, batt_m_batt_lang__checker_Type)
BATT_DECLARE_SLICE(m_batt_lang__checker_FieldInfo, batt_m_batt_lang__checker_FieldInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_EnumValueInfo, batt_m_batt_lang__checker_EnumValueInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_VariantInfo, batt_m_batt_lang__checker_VariantInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_ResolvedSig, batt_m_batt_lang__checker_ResolvedSig)
BATT_DECLARE_SLICE(m_batt_lang__checker_OpInfo, batt_m_batt_lang__checker_OpInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_NamedType, batt_m_batt_lang__checker_NamedType)
BATT_DECLARE_SLICE(m_batt_lang__checker_EntryInfo, batt_m_batt_lang__checker_EntryInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_FuncInfo, batt_m_batt_lang__checker_FuncInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_EffectInfo, batt_m_batt_lang__checker_EffectInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_ModuleInfo, batt_m_batt_lang__checker_ModuleInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_ModuleNames, batt_m_batt_lang__checker_ModuleNames)
BATT_DECLARE_SLICE(m_batt_lang__checker_TestInfo, batt_m_batt_lang__checker_TestInfo)
BATT_DECLARE_SLICE(m_batt_lang__checker_CheckedProgram, batt_m_batt_lang__checker_CheckedProgram)
BATT_DECLARE_SLICE(m_batt_lang__checker_TypeKind, batt_m_batt_lang__checker_TypeKind)
BATT_DECLARE_SLICE(m_batt_lang__checker_TypeAssume, batt_m_batt_lang__checker_TypeAssume)
BATT_DECLARE_SLICE(m_batt_lang__checker_CheckResult, batt_m_batt_lang__checker_CheckResult)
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
struct batt_m_batt_lang__checker_EntryInfo {
    batt_m_batt_lang__ast_EntryDecl decl;
    batt_m_batt_lang__checker_ResolvedSig sig;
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
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_Type, batt_m_batt_lang__checker_Type)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_FieldInfo, batt_m_batt_lang__checker_FieldInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_EnumValueInfo, batt_m_batt_lang__checker_EnumValueInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_VariantInfo, batt_m_batt_lang__checker_VariantInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_ResolvedSig, batt_m_batt_lang__checker_ResolvedSig)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_OpInfo, batt_m_batt_lang__checker_OpInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_NamedType, batt_m_batt_lang__checker_NamedType)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_EntryInfo, batt_m_batt_lang__checker_EntryInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_FuncInfo, batt_m_batt_lang__checker_FuncInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_EffectInfo, batt_m_batt_lang__checker_EffectInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_ModuleInfo, batt_m_batt_lang__checker_ModuleInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_ModuleNames, batt_m_batt_lang__checker_ModuleNames)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_TestInfo, batt_m_batt_lang__checker_TestInfo)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_CheckedProgram, batt_m_batt_lang__checker_CheckedProgram)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_TypeKind, batt_m_batt_lang__checker_TypeKind)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_TypeAssume, batt_m_batt_lang__checker_TypeAssume)
BATT_DEFINE_SLICE_OPS(m_batt_lang__checker_CheckResult, batt_m_batt_lang__checker_CheckResult)

extern batt_m_batt_lang__checker_CheckResult batt_m_batt_lang__checker_check_program(batt_arena *arena, batt_m_batt_lang__ast_PlatformFile pf, batt_slice_m_batt_lang__loader_LoadedEffect effects, batt_slice_m_batt_lang__loader_Module mods, batt_m_batt_lang__ast_SourceFile sf, batt_slice_m_batt_lang__loader_EmbedAsset embeds);

