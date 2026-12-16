#pragma once
#include "_batt_plat.h"
#include "mod_ast.h"
#include "mod_diag.h"

typedef struct batt_m_loader_Module batt_m_loader_Module;
typedef struct batt_m_loader_LoadResult batt_m_loader_LoadResult;
BATT_DECLARE_SLICE(m_loader_Module, batt_m_loader_Module)
BATT_DECLARE_SLICE(m_loader_LoadResult, batt_m_loader_LoadResult)
struct batt_m_loader_Module {
    batt_text name;
    batt_m_ast_HeaderFile header;
    batt_slice_m_ast_SourceFile files;
};
typedef enum batt_m_loader_LoadResult_tag : int32_t {
    batt_m_loader_LoadResult_tag_Ok = 0,
    batt_m_loader_LoadResult_tag_Err = 1,
} batt_m_loader_LoadResult_tag;
struct batt_m_loader_LoadResult {
    batt_m_loader_LoadResult_tag tag;
    union {
        batt_slice_m_loader_Module Ok;
        batt_m_diag_Diag Err;
    } data;
};
BATT_DEFINE_SLICE_OPS(m_loader_Module, batt_m_loader_Module)
BATT_DEFINE_SLICE_OPS(m_loader_LoadResult, batt_m_loader_LoadResult)

extern batt_m_loader_LoadResult batt_m_loader_load(batt_arena *arena, batt_Fs *fs, batt_m_ast_SourceFile main_sf, batt_text main_dir, batt_text platform_modules_dir);

