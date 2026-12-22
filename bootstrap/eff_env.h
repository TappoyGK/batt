#pragma once
#include "_batt_runtime.h"

typedef struct batt_env_Env batt_env_Env;
typedef struct batt_env_EnvResult batt_env_EnvResult;
BATT_DECLARE_SLICE(e_env_EnvResult, batt_env_EnvResult)
typedef enum batt_env_EnvResult_tag : int32_t {
    batt_env_EnvResult_tag_Found = 0,
    batt_env_EnvResult_tag_NotFound = 1,
} batt_env_EnvResult_tag;
struct batt_env_EnvResult {
    batt_env_EnvResult_tag tag;
    union {
        batt_text Found;
    } data;
};
BATT_DEFINE_SLICE_OPS(e_env_EnvResult, batt_env_EnvResult)

batt_env_EnvResult batt_env_Env_get(batt_arena *arena, batt_env_Env *self, batt_text name);
batt_text batt_env_Env_os_name(batt_arena *arena, batt_env_Env *self);

batt_env_Env *batt_env_create();
    void batt_env_destroy(batt_env_Env *env);
