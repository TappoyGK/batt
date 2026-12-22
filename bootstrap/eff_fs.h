#pragma once
#include "_batt_runtime.h"

typedef struct batt_fs_Fs batt_fs_Fs;
typedef enum batt_fs_PathKind : int32_t {
    batt_fs_PathKind_Missing = 0,
    batt_fs_PathKind_File = 1,
    batt_fs_PathKind_Dir = 2,
    batt_fs_PathKind_Other = 3,
} batt_fs_PathKind;
typedef enum batt_fs_IoStatus : int32_t {
    batt_fs_IoStatus_Ok = 0,
    batt_fs_IoStatus_Err = 1,
} batt_fs_IoStatus;
typedef struct batt_fs_ReadResult batt_fs_ReadResult;
typedef struct batt_fs_DirListResult batt_fs_DirListResult;
typedef struct batt_fs_PathResult batt_fs_PathResult;
BATT_DECLARE_SLICE(e_fs_PathKind, batt_fs_PathKind)
BATT_DECLARE_SLICE(e_fs_IoStatus, batt_fs_IoStatus)
BATT_DECLARE_SLICE(e_fs_ReadResult, batt_fs_ReadResult)
BATT_DECLARE_SLICE(e_fs_DirListResult, batt_fs_DirListResult)
BATT_DECLARE_SLICE(e_fs_PathResult, batt_fs_PathResult)
typedef enum batt_fs_ReadResult_tag : int32_t {
    batt_fs_ReadResult_tag_Ok = 0,
    batt_fs_ReadResult_tag_NotFound = 1,
    batt_fs_ReadResult_tag_IoError = 2,
} batt_fs_ReadResult_tag;
struct batt_fs_ReadResult {
    batt_fs_ReadResult_tag tag;
    union {
        batt_text Ok;
    } data;
};
typedef enum batt_fs_DirListResult_tag : int32_t {
    batt_fs_DirListResult_tag_Ok = 0,
    batt_fs_DirListResult_tag_NotFound = 1,
    batt_fs_DirListResult_tag_IoError = 2,
} batt_fs_DirListResult_tag;
struct batt_fs_DirListResult {
    batt_fs_DirListResult_tag tag;
    union {
        batt_slice_text Ok;
    } data;
};
typedef enum batt_fs_PathResult_tag : int32_t {
    batt_fs_PathResult_tag_Ok = 0,
    batt_fs_PathResult_tag_IoError = 1,
} batt_fs_PathResult_tag;
struct batt_fs_PathResult {
    batt_fs_PathResult_tag tag;
    union {
        batt_text Ok;
    } data;
};
BATT_DEFINE_SLICE_OPS(e_fs_PathKind, batt_fs_PathKind)
BATT_DEFINE_SLICE_OPS(e_fs_IoStatus, batt_fs_IoStatus)
BATT_DEFINE_SLICE_OPS(e_fs_ReadResult, batt_fs_ReadResult)
BATT_DEFINE_SLICE_OPS(e_fs_DirListResult, batt_fs_DirListResult)
BATT_DEFINE_SLICE_OPS(e_fs_PathResult, batt_fs_PathResult)

batt_fs_PathKind batt_fs_Fs_stat(batt_arena *arena, batt_fs_Fs *self, batt_text path);
batt_fs_ReadResult batt_fs_Fs_read_file(batt_arena *arena, batt_fs_Fs *self, batt_text path);
batt_fs_IoStatus batt_fs_Fs_write_file(batt_arena *arena, batt_fs_Fs *self, batt_text path, batt_text content);
batt_fs_DirListResult batt_fs_Fs_list_dir(batt_arena *arena, batt_fs_Fs *self, batt_text path);
batt_fs_IoStatus batt_fs_Fs_mkdir_all(batt_arena *arena, batt_fs_Fs *self, batt_text path);
batt_fs_PathResult batt_fs_Fs_mkdir_temp(batt_arena *arena, batt_fs_Fs *self, batt_text prefix);
batt_fs_IoStatus batt_fs_Fs_remove_all(batt_arena *arena, batt_fs_Fs *self, batt_text path);
batt_fs_IoStatus batt_fs_Fs_rename(batt_arena *arena, batt_fs_Fs *self, batt_text src, batt_text dst);
batt_fs_PathResult batt_fs_Fs_cwd(batt_arena *arena, batt_fs_Fs *self);
batt_fs_PathResult batt_fs_Fs_abs_path(batt_arena *arena, batt_fs_Fs *self, batt_text path);

batt_fs_Fs *batt_fs_create();
    void batt_fs_destroy(batt_fs_Fs *fs);
