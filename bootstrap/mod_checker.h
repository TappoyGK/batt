#pragma once
#include "_batt_plat.h"
#include "mod_ast.h"
#include "mod_diag.h"
#include "mod_loader.h"

typedef struct batt_m_checker_Type batt_m_checker_Type;
typedef struct batt_m_checker_FieldInfo batt_m_checker_FieldInfo;
typedef struct batt_m_checker_EnumValueInfo batt_m_checker_EnumValueInfo;
typedef struct batt_m_checker_VariantInfo batt_m_checker_VariantInfo;
typedef struct batt_m_checker_ResolvedSig batt_m_checker_ResolvedSig;
typedef struct batt_m_checker_OpInfo batt_m_checker_OpInfo;
typedef struct batt_m_checker_NamedType batt_m_checker_NamedType;
typedef struct batt_m_checker_EntryInfo batt_m_checker_EntryInfo;
typedef struct batt_m_checker_FuncInfo batt_m_checker_FuncInfo;
typedef struct batt_m_checker_ModuleInfo batt_m_checker_ModuleInfo;
typedef struct batt_m_checker_CheckedProgram batt_m_checker_CheckedProgram;
typedef enum batt_m_checker_TypeKind : int32_t {
    batt_m_checker_TypeKind_Bool = 0,
    batt_m_checker_TypeKind_U8 = 1,
    batt_m_checker_TypeKind_I64 = 2,
    batt_m_checker_TypeKind_Text = 3,
    batt_m_checker_TypeKind_Opaque = 4,
    batt_m_checker_TypeKind_Effect = 5,
    batt_m_checker_TypeKind_Struct = 6,
    batt_m_checker_TypeKind_IntEnum = 7,
    batt_m_checker_TypeKind_TaggedEnum = 8,
    batt_m_checker_TypeKind_Refined = 9,
} batt_m_checker_TypeKind;
typedef struct batt_m_checker_CheckResult batt_m_checker_CheckResult;
BATT_DECLARE_SLICE(m_checker_Type, batt_m_checker_Type)
BATT_DECLARE_SLICE(m_checker_FieldInfo, batt_m_checker_FieldInfo)
BATT_DECLARE_SLICE(m_checker_EnumValueInfo, batt_m_checker_EnumValueInfo)
BATT_DECLARE_SLICE(m_checker_VariantInfo, batt_m_checker_VariantInfo)
BATT_DECLARE_SLICE(m_checker_ResolvedSig, batt_m_checker_ResolvedSig)
BATT_DECLARE_SLICE(m_checker_OpInfo, batt_m_checker_OpInfo)
BATT_DECLARE_SLICE(m_checker_NamedType, batt_m_checker_NamedType)
BATT_DECLARE_SLICE(m_checker_EntryInfo, batt_m_checker_EntryInfo)
BATT_DECLARE_SLICE(m_checker_FuncInfo, batt_m_checker_FuncInfo)
BATT_DECLARE_SLICE(m_checker_ModuleInfo, batt_m_checker_ModuleInfo)
BATT_DECLARE_SLICE(m_checker_CheckedProgram, batt_m_checker_CheckedProgram)
BATT_DECLARE_SLICE(m_checker_TypeKind, batt_m_checker_TypeKind)
BATT_DECLARE_SLICE(m_checker_CheckResult, batt_m_checker_CheckResult)
struct batt_m_checker_Type {
    bool is_ptr;
    bool is_slice;
    bool is_mut;
    int64_t type_id;
};
struct batt_m_checker_FieldInfo {
    batt_text name;
    batt_m_checker_Type typ;
};
struct batt_m_checker_EnumValueInfo {
    batt_text name;
    int64_t value;
};
struct batt_m_checker_VariantInfo {
    batt_text name;
    int64_t tag;
    bool has_payload;
    batt_m_checker_Type payload;
};
struct batt_m_checker_ResolvedSig {
    bool has_semi;
    batt_slice_m_checker_Type effect_params;
    batt_slice_m_checker_Type pure_params;
    bool has_return;
    batt_m_checker_Type return_type;
};
struct batt_m_checker_OpInfo {
    bool is_builtin;
    bool needs_arena;
    bool has_decl;
    batt_m_ast_OperationDecl decl;
    int64_t func_id;
    int64_t owner_id;
    bool mutate;
    batt_text name;
    batt_m_checker_ResolvedSig sig;
};
struct batt_m_checker_NamedType {
    int64_t id;
    batt_text name;
    batt_text module_name;
    batt_text cname;
    batt_text slice_key;
    batt_m_checker_TypeKind kind;
    int64_t base_id;
    bool has_refined_decl;
    batt_m_ast_RefinedTypeDecl refined_decl;
    batt_slice_m_checker_FieldInfo fields;
    batt_slice_m_checker_EnumValueInfo enum_values;
    batt_slice_m_checker_VariantInfo variants;
    batt_slice_m_checker_OpInfo ops;
};
struct batt_m_checker_EntryInfo {
    batt_m_ast_EntryDecl decl;
    batt_m_checker_ResolvedSig sig;
};
struct batt_m_checker_FuncInfo {
    int64_t id;
    batt_text module_name;
    int64_t recv_type_id;
    bool recv_mutate;
    batt_text name;
    batt_text cname;
    batt_m_ast_FuncDecl decl;
    bool has_header_decl;
    batt_m_ast_FuncSigDecl header_decl;
    batt_m_checker_ResolvedSig sig;
    bool is_entry;
    bool is_public;
    int64_t entry_idx;
};
struct batt_m_checker_ModuleInfo {
    batt_text name;
    batt_m_loader_Module mod_ast;
    batt_slice_i64 pub_type_ids;
    batt_slice_i64 all_type_ids;
    batt_slice_i64 pub_func_ids;
    batt_slice_i64 all_func_ids;
};
struct batt_m_checker_CheckedProgram {
    batt_m_ast_PlatformFile platform_file;
    batt_m_ast_SourceFile source_file;
    batt_slice_m_checker_NamedType types;
    batt_slice_i64 platform_type_ids;
    batt_slice_i64 main_type_ids;
    batt_slice_m_checker_ModuleInfo modules;
    batt_slice_m_checker_EntryInfo entries;
    batt_slice_m_checker_FuncInfo funcs;
    batt_slice_i64 main_func_ids;
};
typedef enum batt_m_checker_CheckResult_tag : int32_t {
    batt_m_checker_CheckResult_tag_Ok = 0,
    batt_m_checker_CheckResult_tag_Err = 1,
} batt_m_checker_CheckResult_tag;
struct batt_m_checker_CheckResult {
    batt_m_checker_CheckResult_tag tag;
    union {
        batt_m_checker_CheckedProgram Ok;
        batt_m_diag_Diag Err;
    } data;
};
BATT_DEFINE_SLICE_OPS(m_checker_Type, batt_m_checker_Type)
BATT_DEFINE_SLICE_OPS(m_checker_FieldInfo, batt_m_checker_FieldInfo)
BATT_DEFINE_SLICE_OPS(m_checker_EnumValueInfo, batt_m_checker_EnumValueInfo)
BATT_DEFINE_SLICE_OPS(m_checker_VariantInfo, batt_m_checker_VariantInfo)
BATT_DEFINE_SLICE_OPS(m_checker_ResolvedSig, batt_m_checker_ResolvedSig)
BATT_DEFINE_SLICE_OPS(m_checker_OpInfo, batt_m_checker_OpInfo)
BATT_DEFINE_SLICE_OPS(m_checker_NamedType, batt_m_checker_NamedType)
BATT_DEFINE_SLICE_OPS(m_checker_EntryInfo, batt_m_checker_EntryInfo)
BATT_DEFINE_SLICE_OPS(m_checker_FuncInfo, batt_m_checker_FuncInfo)
BATT_DEFINE_SLICE_OPS(m_checker_ModuleInfo, batt_m_checker_ModuleInfo)
BATT_DEFINE_SLICE_OPS(m_checker_CheckedProgram, batt_m_checker_CheckedProgram)
BATT_DEFINE_SLICE_OPS(m_checker_TypeKind, batt_m_checker_TypeKind)
BATT_DEFINE_SLICE_OPS(m_checker_CheckResult, batt_m_checker_CheckResult)

extern batt_m_checker_CheckResult batt_m_checker_check_program(batt_arena *arena, batt_m_ast_PlatformFile pf, batt_slice_m_loader_Module mods, batt_m_ast_SourceFile sf);

