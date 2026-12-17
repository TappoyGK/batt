#include "_batt_plat.h"
#include "mod_manifest.h"
#include "mod_diag.h"
#include "mod_strbuf.h"
#include "mod_toml.h"

typedef struct batt_m_manifest_GraphBuilder batt_m_manifest_GraphBuilder;
BATT_DECLARE_SLICE(m_manifest_GraphBuilder, batt_m_manifest_GraphBuilder)
struct batt_m_manifest_GraphBuilder {
    batt_mut_slice_text visiting;
    int64_t visiting_cnt;
    batt_mut_slice_m_manifest_Manifest pkgs;
    int64_t pkg_cnt;
    bool has_err;
    batt_m_diag_Diag err;
};

static batt_m_manifest_BuildConfig batt_m_manifest_fn_empty_build_config(batt_arena *arena);
static batt_m_manifest_Manifest batt_m_manifest_fn_empty_manifest(batt_arena *arena);
static batt_slice_text batt_m_manifest_fn_concat_text_slices(batt_arena *arena, batt_slice_text a, batt_slice_text b);
static batt_slice_text batt_m_manifest_fn_split_fields(batt_arena *arena, batt_text s);
static batt_m_diag_Diag batt_m_manifest_BuildConfig_apply_key(batt_arena *arena, batt_m_manifest_BuildConfig *self, batt_text filename, int64_t line, batt_text key, batt_m_toml_Value val);
static bool batt_m_manifest_fn_contains_str(batt_arena *arena, batt_slice_text arr, int64_t cnt, batt_text s);
static int64_t batt_m_manifest_fn_find_pkg_idx(batt_arena *arena, batt_slice_m_manifest_Manifest pkgs, int64_t cnt, batt_text name);
static void batt_m_manifest_fn_load_dep_rec(batt_arena *arena, batt_Fs *fs, batt_m_manifest_GraphBuilder *gb, batt_text dep_name, batt_text dep_dir);

#ifndef _BATT_OP_new_fill_m_manifest_DepEntry
#define _BATT_OP_new_fill_m_manifest_DepEntry
BATT_DEFINE_NEW_SLICE_FILL(m_manifest_DepEntry, batt_m_manifest_DepEntry)
#endif
#ifndef _BATT_OP_new_fill_m_manifest_OsBuildEntry
#define _BATT_OP_new_fill_m_manifest_OsBuildEntry
BATT_DEFINE_NEW_SLICE_FILL(m_manifest_OsBuildEntry, batt_m_manifest_OsBuildEntry)
#endif
#ifndef _BATT_OP_get_m_toml_Entry
#define _BATT_OP_get_m_toml_Entry
BATT_DEFINE_SLICE_GET(m_toml_Entry, batt_m_toml_Entry)
#endif
#ifndef _BATT_OP_mut_get_m_manifest_DepEntry
#define _BATT_OP_mut_get_m_manifest_DepEntry
BATT_DEFINE_MUT_SLICE_GET(m_manifest_DepEntry, batt_m_manifest_DepEntry)
#endif
#ifndef _BATT_OP_mut_set_m_manifest_DepEntry
#define _BATT_OP_mut_set_m_manifest_DepEntry
BATT_DEFINE_MUT_SLICE_SET(m_manifest_DepEntry, batt_m_manifest_DepEntry)
#endif
#ifndef _BATT_OP_mut_get_m_manifest_OsBuildEntry
#define _BATT_OP_mut_get_m_manifest_OsBuildEntry
BATT_DEFINE_MUT_SLICE_GET(m_manifest_OsBuildEntry, batt_m_manifest_OsBuildEntry)
#endif
#ifndef _BATT_OP_mut_set_m_manifest_OsBuildEntry
#define _BATT_OP_mut_set_m_manifest_OsBuildEntry
BATT_DEFINE_MUT_SLICE_SET(m_manifest_OsBuildEntry, batt_m_manifest_OsBuildEntry)
#endif
#ifndef _BATT_OP_mut_sub_m_manifest_DepEntry
#define _BATT_OP_mut_sub_m_manifest_DepEntry
BATT_DEFINE_MUT_SLICE_SUB(m_manifest_DepEntry, batt_m_manifest_DepEntry)
#endif
#ifndef _BATT_OP_as_ro_m_manifest_DepEntry
#define _BATT_OP_as_ro_m_manifest_DepEntry
BATT_DEFINE_SLICE_AS_RO(m_manifest_DepEntry, batt_m_manifest_DepEntry)
#endif
#ifndef _BATT_OP_mut_sub_m_manifest_OsBuildEntry
#define _BATT_OP_mut_sub_m_manifest_OsBuildEntry
BATT_DEFINE_MUT_SLICE_SUB(m_manifest_OsBuildEntry, batt_m_manifest_OsBuildEntry)
#endif
#ifndef _BATT_OP_as_ro_m_manifest_OsBuildEntry
#define _BATT_OP_as_ro_m_manifest_OsBuildEntry
BATT_DEFINE_SLICE_AS_RO(m_manifest_OsBuildEntry, batt_m_manifest_OsBuildEntry)
#endif
#ifndef _BATT_OP_new_fill_m_manifest_Manifest
#define _BATT_OP_new_fill_m_manifest_Manifest
BATT_DEFINE_NEW_SLICE_FILL(m_manifest_Manifest, batt_m_manifest_Manifest)
#endif
#ifndef _BATT_OP_get_m_manifest_DepEntry
#define _BATT_OP_get_m_manifest_DepEntry
BATT_DEFINE_SLICE_GET(m_manifest_DepEntry, batt_m_manifest_DepEntry)
#endif
#ifndef _BATT_OP_mut_sub_m_manifest_Manifest
#define _BATT_OP_mut_sub_m_manifest_Manifest
BATT_DEFINE_MUT_SLICE_SUB(m_manifest_Manifest, batt_m_manifest_Manifest)
#endif
#ifndef _BATT_OP_as_ro_m_manifest_Manifest
#define _BATT_OP_as_ro_m_manifest_Manifest
BATT_DEFINE_SLICE_AS_RO(m_manifest_Manifest, batt_m_manifest_Manifest)
#endif
#ifndef _BATT_OP_get_m_manifest_Manifest
#define _BATT_OP_get_m_manifest_Manifest
BATT_DEFINE_SLICE_GET(m_manifest_Manifest, batt_m_manifest_Manifest)
#endif
#ifndef _BATT_OP_sub_m_manifest_Manifest
#define _BATT_OP_sub_m_manifest_Manifest
BATT_DEFINE_SLICE_SUB(m_manifest_Manifest, batt_m_manifest_Manifest)
#endif
#ifndef _BATT_OP_mut_get_m_manifest_Manifest
#define _BATT_OP_mut_get_m_manifest_Manifest
BATT_DEFINE_MUT_SLICE_GET(m_manifest_Manifest, batt_m_manifest_Manifest)
#endif
#ifndef _BATT_OP_mut_set_m_manifest_Manifest
#define _BATT_OP_mut_set_m_manifest_Manifest
BATT_DEFINE_MUT_SLICE_SET(m_manifest_Manifest, batt_m_manifest_Manifest)
#endif

static inline batt_m_manifest_GraphBuilder *_batt_new_m_manifest_GraphBuilder(batt_arena *arena, batt_m_manifest_GraphBuilder val) {
    batt_m_manifest_GraphBuilder *p = BATT_ARENA_NEW(arena, batt_m_manifest_GraphBuilder);
    *p = val;
    return p;
}

batt_m_manifest_ManifestResult batt_m_manifest_parse_manifest(batt_arena *arena, batt_text filename, batt_text content) {
    (void)arena;
    batt_m_toml_ParseResult _batt_m_0 = batt_m_toml_parse(arena, filename, content);
    switch (_batt_m_0.tag) {
    case batt_m_toml_ParseResult_tag_Ok: break;
    case batt_m_toml_ParseResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_0.data.Err;
        return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = d } });
    }
    }
    batt_m_toml_Document doc = _batt_m_0.data.Ok;
    batt_text name = BATT_TEXT("");
    batt_text version = BATT_TEXT("");
    batt_text kind_str = BATT_TEXT("");
    batt_text entry_file = BATT_TEXT("");
    batt_text platform_name = BATT_TEXT("");
    batt_text bp = BATT_TEXT("");
    batt_slice_text impl_files = ((batt_slice_text){ .ptr = NULL, .len = 0 });
    batt_slice_text mock_files = ((batt_slice_text){ .ptr = NULL, .len = 0 });
    batt_m_manifest_BuildConfig build = batt_m_manifest_fn_empty_build_config(arena);
    batt_m_manifest_DepEntry dummy_dep = ((batt_m_manifest_DepEntry){ .name = BATT_TEXT(""), .path = BATT_TEXT("") });
    int64_t dep_cap = INT64_C(4);
    batt_mut_slice_m_manifest_DepEntry deps = _batt_new_slice_fill_m_manifest_DepEntry(arena, dummy_dep, dep_cap, __FILE__, __LINE__);
    int64_t dep_cnt = INT64_C(0);
    batt_m_manifest_OsBuildEntry dummy_os = ((batt_m_manifest_OsBuildEntry){ .os_name = BATT_TEXT(""), .config = batt_m_manifest_fn_empty_build_config(arena) });
    int64_t os_cap = INT64_C(4);
    batt_mut_slice_m_manifest_OsBuildEntry os_entries = _batt_new_slice_fill_m_manifest_OsBuildEntry(arena, dummy_os, os_cap, __FILE__, __LINE__);
    int64_t os_cnt = INT64_C(0);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((doc.entries)).len)) {
        batt_m_toml_Entry e = _batt_slice_get_m_toml_Entry((doc.entries), i, __FILE__, __LINE__);
        if (batt_text_eq((e.section), BATT_TEXT("package"))) {
            if (batt_text_eq((e.key), BATT_TEXT("name"))) {
                {
                    batt_m_toml_Value _batt_m_1 = (e.value);
                    switch (_batt_m_1.tag) {
                    case batt_m_toml_Value_tag_Str: {
                        batt_text s = _batt_m_1.data.Str;
                        name = s;
                        break;
                    }
                    case batt_m_toml_Value_tag_StrList: {
                        return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), BATT_TEXT("package.name: expected string")) } });
                    }
                    }
                }
            } else if (batt_text_eq((e.key), BATT_TEXT("version"))) {
                {
                    batt_m_toml_Value _batt_m_2 = (e.value);
                    switch (_batt_m_2.tag) {
                    case batt_m_toml_Value_tag_Str: {
                        batt_text s = _batt_m_2.data.Str;
                        version = s;
                        break;
                    }
                    case batt_m_toml_Value_tag_StrList: {
                        return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), BATT_TEXT("package.version: expected string")) } });
                    }
                    }
                }
            } else if (batt_text_eq((e.key), BATT_TEXT("kind"))) {
                {
                    batt_m_toml_Value _batt_m_3 = (e.value);
                    switch (_batt_m_3.tag) {
                    case batt_m_toml_Value_tag_Str: {
                        batt_text s = _batt_m_3.data.Str;
                        kind_str = s;
                        break;
                    }
                    case batt_m_toml_Value_tag_StrList: {
                        return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), BATT_TEXT("package.kind: expected string")) } });
                    }
                    }
                }
            } else {
                return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unknown key '"), (e.key), BATT_TEXT("' in [package]") }, 3)) } });
            }
        } else if (batt_text_eq((e.section), BATT_TEXT("app"))) {
            if (batt_text_eq((e.key), BATT_TEXT("entry"))) {
                {
                    batt_m_toml_Value _batt_m_4 = (e.value);
                    switch (_batt_m_4.tag) {
                    case batt_m_toml_Value_tag_Str: {
                        batt_text s = _batt_m_4.data.Str;
                        entry_file = s;
                        break;
                    }
                    case batt_m_toml_Value_tag_StrList: {
                        return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), BATT_TEXT("app.entry: expected string")) } });
                    }
                    }
                }
            } else if (batt_text_eq((e.key), BATT_TEXT("platform"))) {
                {
                    batt_m_toml_Value _batt_m_5 = (e.value);
                    switch (_batt_m_5.tag) {
                    case batt_m_toml_Value_tag_Str: {
                        batt_text s = _batt_m_5.data.Str;
                        platform_name = s;
                        break;
                    }
                    case batt_m_toml_Value_tag_StrList: {
                        return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), BATT_TEXT("app.platform: expected string")) } });
                    }
                    }
                }
            } else {
                return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unknown key '"), (e.key), BATT_TEXT("' in [app]") }, 3)) } });
            }
        } else if (batt_text_eq((e.section), BATT_TEXT("platform"))) {
            if (batt_text_eq((e.key), BATT_TEXT("bp"))) {
                {
                    batt_m_toml_Value _batt_m_6 = (e.value);
                    switch (_batt_m_6.tag) {
                    case batt_m_toml_Value_tag_Str: {
                        batt_text s = _batt_m_6.data.Str;
                        bp = s;
                        break;
                    }
                    case batt_m_toml_Value_tag_StrList: {
                        return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), BATT_TEXT("platform.bp: expected string")) } });
                    }
                    }
                }
            } else if (batt_text_eq((e.key), BATT_TEXT("impl"))) {
                {
                    batt_m_toml_Value _batt_m_7 = (e.value);
                    switch (_batt_m_7.tag) {
                    case batt_m_toml_Value_tag_StrList: {
                        batt_slice_text arr = _batt_m_7.data.StrList;
                        impl_files = arr;
                        break;
                    }
                    case batt_m_toml_Value_tag_Str: {
                        return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), BATT_TEXT("platform.impl: expected string array")) } });
                    }
                    }
                }
            } else if (batt_text_eq((e.key), BATT_TEXT("mock"))) {
                {
                    batt_m_toml_Value _batt_m_8 = (e.value);
                    switch (_batt_m_8.tag) {
                    case batt_m_toml_Value_tag_StrList: {
                        batt_slice_text arr = _batt_m_8.data.StrList;
                        mock_files = arr;
                        break;
                    }
                    case batt_m_toml_Value_tag_Str: {
                        return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), BATT_TEXT("platform.mock: expected string array")) } });
                    }
                    }
                }
            } else {
                return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unknown key '"), (e.key), BATT_TEXT("' in [platform]") }, 3)) } });
            }
        } else if (batt_text_starts_with((e.section), BATT_TEXT("dependencies."))) {
            batt_text dep_name = batt_text_sub((e.section), INT64_C(13), false, INT64_C(0));
            if (batt_text_len(dep_name) == INT64_C(0)) {
                return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), BATT_TEXT("empty dependency name")) } });
            }
            if (!(batt_text_eq((e.key), BATT_TEXT("path")))) {
                return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unknown key '"), (e.key), BATT_TEXT("' in ["), (e.section), BATT_TEXT("] (expected 'path')") }, 5)) } });
            }
            batt_text dep_path = BATT_TEXT("");
            {
                batt_m_toml_Value _batt_m_9 = (e.value);
                switch (_batt_m_9.tag) {
                case batt_m_toml_Value_tag_Str: {
                    batt_text s = _batt_m_9.data.Str;
                    dep_path = s;
                    break;
                }
                case batt_m_toml_Value_tag_StrList: {
                    return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ (e.section), BATT_TEXT(".path: expected string") }, 2)) } });
                }
                }
            }
            int64_t found = batt_neg_i64(INT64_C(1));
            int64_t dj = INT64_C(0);
            while (dj < dep_cnt) {
                if (batt_text_eq((_batt_mut_slice_get_m_manifest_DepEntry(deps, dj, __FILE__, __LINE__).name), dep_name)) {
                    found = dj;
                    break;
                }
                dj = batt_add_i64(dj, INT64_C(1));
            }
            if (found >= INT64_C(0)) {
                return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate dependency '"), dep_name, BATT_TEXT("'") }, 3)) } });
            }
            if (dep_cnt == dep_cap) {
                int64_t nc = batt_mul_i64(dep_cap, INT64_C(2));
                batt_mut_slice_m_manifest_DepEntry nd = _batt_new_slice_fill_m_manifest_DepEntry(arena, dummy_dep, nc, __FILE__, __LINE__);
                int64_t dk = INT64_C(0);
                while (dk < dep_cnt) {
                    _batt_mut_slice_set_m_manifest_DepEntry(nd, dk, _batt_mut_slice_get_m_manifest_DepEntry(deps, dk, __FILE__, __LINE__), __FILE__, __LINE__);
                    dk = batt_add_i64(dk, INT64_C(1));
                }
                deps = nd;
                dep_cap = nc;
            }
            _batt_mut_slice_set_m_manifest_DepEntry(deps, dep_cnt, ((batt_m_manifest_DepEntry){ .name = dep_name, .path = dep_path }), __FILE__, __LINE__);
            dep_cnt = batt_add_i64(dep_cnt, INT64_C(1));
        } else if (batt_text_eq((e.section), BATT_TEXT("build"))) {
            batt_m_diag_Diag err = batt_m_manifest_BuildConfig_apply_key(arena, &(build), filename, (e.line), (e.key), (e.value));
            if (batt_text_len((err.message)) > INT64_C(0)) {
                return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = err } });
            }
        } else if (batt_text_starts_with((e.section), BATT_TEXT("build."))) {
            batt_text os_key = batt_text_sub((e.section), INT64_C(6), false, INT64_C(0));
            int64_t found = batt_neg_i64(INT64_C(1));
            int64_t j = INT64_C(0);
            while (j < os_cnt) {
                if (batt_text_eq((_batt_mut_slice_get_m_manifest_OsBuildEntry(os_entries, j, __FILE__, __LINE__).os_name), os_key)) {
                    found = j;
                    break;
                }
                j = batt_add_i64(j, INT64_C(1));
            }
            if (found < INT64_C(0)) {
                if (os_cnt == os_cap) {
                    int64_t nc = batt_mul_i64(os_cap, INT64_C(2));
                    batt_mut_slice_m_manifest_OsBuildEntry ne = _batt_new_slice_fill_m_manifest_OsBuildEntry(arena, dummy_os, nc, __FILE__, __LINE__);
                    int64_t k = INT64_C(0);
                    while (k < os_cnt) {
                        _batt_mut_slice_set_m_manifest_OsBuildEntry(ne, k, _batt_mut_slice_get_m_manifest_OsBuildEntry(os_entries, k, __FILE__, __LINE__), __FILE__, __LINE__);
                        k = batt_add_i64(k, INT64_C(1));
                    }
                    os_entries = ne;
                    os_cap = nc;
                }
                _batt_mut_slice_set_m_manifest_OsBuildEntry(os_entries, os_cnt, ((batt_m_manifest_OsBuildEntry){ .os_name = os_key, .config = batt_m_manifest_fn_empty_build_config(arena) }), __FILE__, __LINE__);
                found = os_cnt;
                os_cnt = batt_add_i64(os_cnt, INT64_C(1));
            }
            batt_m_manifest_BuildConfig cfg = (_batt_mut_slice_get_m_manifest_OsBuildEntry(os_entries, found, __FILE__, __LINE__).config);
            batt_m_diag_Diag err = batt_m_manifest_BuildConfig_apply_key(arena, &(cfg), filename, (e.line), (e.key), (e.value));
            if (batt_text_len((err.message)) > INT64_C(0)) {
                return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = err } });
            }
            _batt_mut_slice_set_m_manifest_OsBuildEntry(os_entries, found, ((batt_m_manifest_OsBuildEntry){ .os_name = os_key, .config = cfg }), __FILE__, __LINE__);
        } else {
            return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unknown section ["), (e.section), BATT_TEXT("]") }, 3)) } });
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    if (batt_text_len(name) == INT64_C(0)) {
        return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0)), BATT_TEXT("missing required field 'package.name'")) } });
    }
    if (batt_text_len(version) == INT64_C(0)) {
        return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0)), BATT_TEXT("missing required field 'package.version'")) } });
    }
    if (batt_text_len(kind_str) == INT64_C(0)) {
        return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0)), BATT_TEXT("missing required field 'package.kind'")) } });
    }
    batt_m_manifest_PackageKind kind = ((batt_m_manifest_PackageKind){ .tag = batt_m_manifest_PackageKind_tag_Lib });
    if (batt_text_eq(kind_str, BATT_TEXT("app"))) {
        kind = ((batt_m_manifest_PackageKind){ .tag = batt_m_manifest_PackageKind_tag_App });
        if (batt_text_len(entry_file) == INT64_C(0)) {
            return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0)), BATT_TEXT("missing required field 'app.entry'")) } });
        }
        if (batt_text_len(platform_name) == INT64_C(0)) {
            return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0)), BATT_TEXT("missing required field 'app.platform'")) } });
        }
    } else if (batt_text_eq(kind_str, BATT_TEXT("platform"))) {
        kind = ((batt_m_manifest_PackageKind){ .tag = batt_m_manifest_PackageKind_tag_Platform });
        if (batt_text_len(bp) == INT64_C(0)) {
            return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0)), BATT_TEXT("missing required field 'platform.bp'")) } });
        }
        if (((int64_t)(impl_files).len) == INT64_C(0)) {
            return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0)), BATT_TEXT("'platform.impl' must contain at least one file")) } });
        }
    } else if (batt_text_eq(kind_str, BATT_TEXT("lib"))) {
        kind = ((batt_m_manifest_PackageKind){ .tag = batt_m_manifest_PackageKind_tag_Lib });
    } else {
        return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("invalid package.kind '"), kind_str, BATT_TEXT("' (expected 'app', 'lib', or 'platform')") }, 3)) } });
    }
    return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Ok, .data = { .Ok = ((batt_m_manifest_Manifest){ .dir = BATT_TEXT(""), .name = name, .version = version, .kind = kind, .entry_file = entry_file, .platform_name = platform_name, .bp = bp, .impl_files = impl_files, .mock_files = mock_files, .deps = _batt_as_ro_slice_m_manifest_DepEntry(_batt_mut_slice_sub_m_manifest_DepEntry(deps, INT64_C(0), true, dep_cnt, __FILE__, __LINE__)), .build = build, .build_os = _batt_as_ro_slice_m_manifest_OsBuildEntry(_batt_mut_slice_sub_m_manifest_OsBuildEntry(os_entries, INT64_C(0), true, os_cnt, __FILE__, __LINE__)) }) } });
}

batt_m_manifest_ManifestResult batt_m_manifest_load_manifest(batt_arena *arena, batt_Fs *fs, batt_text target) {
    (void)arena;
    batt_text t = target;
    if (batt_text_len(t) == INT64_C(0)) {
        t = BATT_TEXT(".");
    }
    batt_text manifest_path = BATT_TEXT("");
    batt_text dir = BATT_TEXT("");
    {
        batt_PathKind _batt_m_10 = batt_Fs_stat(arena, fs, t);
        switch (_batt_m_10) {
        case batt_PathKind_Dir: {
            dir = t;
            manifest_path = batt_m_strbuf_path_join(arena, t, BATT_TEXT("batt.toml"));
            break;
        }
        case batt_PathKind_File: {
            manifest_path = t;
            dir = batt_m_strbuf_path_dir(arena, t);
            break;
        }
        case batt_PathKind_Missing:
        case batt_PathKind_Other: {
            return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, t, INT64_C(0), INT64_C(0)), BATT_TEXT("package path not found (expected directory containing batt.toml)")) } });
        }
        }
    }
    batt_ReadResult _batt_m_11 = batt_Fs_read_file(arena, fs, manifest_path);
    switch (_batt_m_11.tag) {
    case batt_ReadResult_tag_Ok: break;
    case batt_ReadResult_tag_NotFound: {
        return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, manifest_path, INT64_C(0), INT64_C(0)), BATT_TEXT("batt.toml not found")) } });
    }
    case batt_ReadResult_tag_IoError: {
        return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, manifest_path, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read batt.toml")) } });
    }
    }
    batt_text content = _batt_m_11.data.Ok;
    batt_m_manifest_ManifestResult _batt_m_12 = batt_m_manifest_parse_manifest(arena, manifest_path, content);
    switch (_batt_m_12.tag) {
    case batt_m_manifest_ManifestResult_tag_Ok: break;
    case batt_m_manifest_ManifestResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_12.data.Err;
        return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Err, .data = { .Err = d } });
    }
    }
    batt_m_manifest_Manifest m = _batt_m_12.data.Ok;
    return ((batt_m_manifest_ManifestResult){ .tag = batt_m_manifest_ManifestResult_tag_Ok, .data = { .Ok = ((batt_m_manifest_Manifest){ .dir = dir, .name = (m.name), .version = (m.version), .kind = (m.kind), .entry_file = (m.entry_file), .platform_name = (m.platform_name), .bp = (m.bp), .impl_files = (m.impl_files), .mock_files = (m.mock_files), .deps = (m.deps), .build = (m.build), .build_os = (m.build_os) }) } });
}

batt_m_manifest_GraphResult batt_m_manifest_load_graph(batt_arena *arena, batt_Fs *fs, batt_text target) {
    (void)arena;
    batt_m_manifest_ManifestResult _batt_m_13 = batt_m_manifest_load_manifest(arena, fs, target);
    switch (_batt_m_13.tag) {
    case batt_m_manifest_ManifestResult_tag_Ok: break;
    case batt_m_manifest_ManifestResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_13.data.Err;
        return ((batt_m_manifest_GraphResult){ .tag = batt_m_manifest_GraphResult_tag_Err, .data = { .Err = d } });
    }
    }
    batt_m_manifest_Manifest root = _batt_m_13.data.Ok;
    batt_m_manifest_GraphBuilder *gb = _batt_new_m_manifest_GraphBuilder(arena, ((batt_m_manifest_GraphBuilder){ .visiting = _batt_new_slice_fill_text(arena, BATT_TEXT(""), INT64_C(16), __FILE__, __LINE__), .visiting_cnt = INT64_C(0), .pkgs = _batt_new_slice_fill_m_manifest_Manifest(arena, batt_m_manifest_fn_empty_manifest(arena), INT64_C(16), __FILE__, __LINE__), .pkg_cnt = INT64_C(0), .has_err = false, .err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), BATT_TEXT("")) }));
    _batt_mut_slice_set_text(gb->visiting, INT64_C(0), (root.name), __FILE__, __LINE__);
    gb->visiting_cnt = INT64_C(1);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((root.deps)).len)) {
        batt_m_manifest_DepEntry d = _batt_slice_get_m_manifest_DepEntry((root.deps), i, __FILE__, __LINE__);
        batt_m_manifest_fn_load_dep_rec(arena, fs, gb, (d.name), batt_m_strbuf_path_join(arena, (root.dir), (d.path)));
        if (gb->has_err) {
            return ((batt_m_manifest_GraphResult){ .tag = batt_m_manifest_GraphResult_tag_Err, .data = { .Err = (gb->err) } });
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    batt_slice_m_manifest_Manifest pkgs = _batt_as_ro_slice_m_manifest_Manifest(_batt_mut_slice_sub_m_manifest_Manifest((gb->pkgs), INT64_C(0), true, (gb->pkg_cnt), __FILE__, __LINE__));
    {
        batt_m_manifest_PackageKind _batt_m_14 = (root.kind);
        switch (_batt_m_14.tag) {
        case batt_m_manifest_PackageKind_tag_App: {
            bool found_direct = false;
            int64_t di = INT64_C(0);
            while (di < ((int64_t)((root.deps)).len)) {
                if (batt_text_eq((_batt_slice_get_m_manifest_DepEntry((root.deps), di, __FILE__, __LINE__).name), (root.platform_name))) {
                    found_direct = true;
                    break;
                }
                di = batt_add_i64(di, INT64_C(1));
            }
            if (!(found_direct)) {
                return ((batt_m_manifest_GraphResult){ .tag = batt_m_manifest_GraphResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, batt_m_strbuf_path_join(arena, (root.dir), BATT_TEXT("batt.toml")), INT64_C(0), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("app platform '"), (root.platform_name), BATT_TEXT("' must be declared in [dependencies."), (root.platform_name), BATT_TEXT("]") }, 5)) } });
            }
            int64_t pidx = batt_m_manifest_fn_find_pkg_idx(arena, pkgs, ((int64_t)(pkgs).len), (root.platform_name));
            batt_m_manifest_Manifest plat = _batt_slice_get_m_manifest_Manifest(pkgs, pidx, __FILE__, __LINE__);
            {
                batt_m_manifest_PackageKind _batt_m_15 = (plat.kind);
                switch (_batt_m_15.tag) {
                case batt_m_manifest_PackageKind_tag_Platform: {
                    break;
                }
                default: {
                    return ((batt_m_manifest_GraphResult){ .tag = batt_m_manifest_GraphResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, batt_m_strbuf_path_join(arena, (plat.dir), BATT_TEXT("batt.toml")), INT64_C(0), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("dependency '"), (root.platform_name), BATT_TEXT("' is not a platform package") }, 3)) } });
                }
                }
            }
            return ((batt_m_manifest_GraphResult){ .tag = batt_m_manifest_GraphResult_tag_Ok, .data = { .Ok = ((batt_m_manifest_PackageGraph){ .root = root, .has_platform = true, .plat = plat, .packages = pkgs }) } });
        }
        case batt_m_manifest_PackageKind_tag_Platform: {
            return ((batt_m_manifest_GraphResult){ .tag = batt_m_manifest_GraphResult_tag_Ok, .data = { .Ok = ((batt_m_manifest_PackageGraph){ .root = root, .has_platform = true, .plat = root, .packages = pkgs }) } });
        }
        case batt_m_manifest_PackageKind_tag_Lib: {
            return ((batt_m_manifest_GraphResult){ .tag = batt_m_manifest_GraphResult_tag_Ok, .data = { .Ok = ((batt_m_manifest_PackageGraph){ .root = root, .has_platform = false, .plat = batt_m_manifest_fn_empty_manifest(arena), .packages = pkgs }) } });
        }
        }
    }
}

batt_m_manifest_BuildConfig batt_m_manifest_effective_build(batt_arena *arena, batt_m_manifest_Manifest m, batt_text os_name) {
    (void)arena;
    batt_text os_key = os_name;
    if (batt_text_eq(os_name, BATT_TEXT("darwin"))) {
        os_key = BATT_TEXT("macos");
    }
    batt_slice_text pkg = ((m.build).pkg_config);
    batt_slice_text cflags = ((m.build).cflags);
    batt_slice_text ldflags = ((m.build).ldflags);
    {
        batt_slice_m_manifest_OsBuildEntry _batt_it_16 = (m.build_os);
        for (size_t _batt_i_16 = 0; _batt_i_16 < _batt_it_16.len; _batt_i_16++) {
            batt_m_manifest_OsBuildEntry os_entry = _batt_it_16.ptr[_batt_i_16];
            if (batt_text_eq((os_entry.os_name), os_key)) {
                pkg = batt_m_manifest_fn_concat_text_slices(arena, pkg, ((os_entry.config).pkg_config));
                cflags = batt_m_manifest_fn_concat_text_slices(arena, cflags, ((os_entry.config).cflags));
                ldflags = batt_m_manifest_fn_concat_text_slices(arena, ldflags, ((os_entry.config).ldflags));
            }
        }
    }
    return ((batt_m_manifest_BuildConfig){ .pkg_config = pkg, .cflags = cflags, .ldflags = ldflags });
}

batt_m_manifest_FlagsResult batt_m_manifest_resolve_build_flags(batt_arena *arena, batt_Proc *proc, batt_m_manifest_Manifest m, batt_text os_name) {
    (void)arena;
    batt_m_manifest_BuildConfig cfg = batt_m_manifest_effective_build(arena, m, os_name);
    batt_slice_text cflags = ((batt_slice_text){ .ptr = NULL, .len = 0 });
    batt_slice_text ldflags = ((batt_slice_text){ .ptr = NULL, .len = 0 });
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((cfg.pkg_config)).len)) {
        batt_text pkg = _batt_slice_get_text((cfg.pkg_config), i, __FILE__, __LINE__);
        batt_slice_text c_argv = _batt_as_ro_slice_text(_batt_new_slice_copy_text(arena, (const batt_text[]){ BATT_TEXT("pkg-config"), BATT_TEXT("--cflags"), pkg }, 3));
        batt_ProcOutput c_out = _batt_call_Proc_exec(arena, proc, c_argv, __FILE__, __LINE__);
        if ((c_out.exit_code) != INT64_C(0)) {
            return ((batt_m_manifest_FlagsResult){ .tag = batt_m_manifest_FlagsResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("pkg-config --cflags "), pkg, BATT_TEXT(" failed: "), batt_m_strbuf_text_trim(arena, (c_out.err)) }, 4)) } });
        }
        cflags = batt_m_manifest_fn_concat_text_slices(arena, cflags, batt_m_manifest_fn_split_fields(arena, (c_out.out)));
        batt_slice_text l_argv = _batt_as_ro_slice_text(_batt_new_slice_copy_text(arena, (const batt_text[]){ BATT_TEXT("pkg-config"), BATT_TEXT("--libs"), pkg }, 3));
        batt_ProcOutput l_out = _batt_call_Proc_exec(arena, proc, l_argv, __FILE__, __LINE__);
        if ((l_out.exit_code) != INT64_C(0)) {
            return ((batt_m_manifest_FlagsResult){ .tag = batt_m_manifest_FlagsResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("pkg-config --libs "), pkg, BATT_TEXT(" failed: "), batt_m_strbuf_text_trim(arena, (l_out.err)) }, 4)) } });
        }
        ldflags = batt_m_manifest_fn_concat_text_slices(arena, ldflags, batt_m_manifest_fn_split_fields(arena, (l_out.out)));
        i = batt_add_i64(i, INT64_C(1));
    }
    cflags = batt_m_manifest_fn_concat_text_slices(arena, cflags, (cfg.cflags));
    ldflags = batt_m_manifest_fn_concat_text_slices(arena, ldflags, (cfg.ldflags));
    return ((batt_m_manifest_FlagsResult){ .tag = batt_m_manifest_FlagsResult_tag_Ok, .data = { .Ok = ((batt_m_manifest_ResolvedFlags){ .cflags = cflags, .ldflags = ldflags }) } });
}

batt_m_manifest_FlagsResult batt_m_manifest_resolve_graph_build_flags(batt_arena *arena, batt_Proc *proc, batt_m_manifest_PackageGraph g, batt_text os_name) {
    (void)arena;
    batt_slice_text cflags = ((batt_slice_text){ .ptr = NULL, .len = 0 });
    batt_slice_text ldflags = ((batt_slice_text){ .ptr = NULL, .len = 0 });
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((g.packages)).len)) {
        batt_m_manifest_FlagsResult _batt_m_17 = batt_m_manifest_resolve_build_flags(arena, proc, _batt_slice_get_m_manifest_Manifest((g.packages), i, __FILE__, __LINE__), os_name);
        switch (_batt_m_17.tag) {
        case batt_m_manifest_FlagsResult_tag_Ok: break;
        case batt_m_manifest_FlagsResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_17.data.Err;
            return ((batt_m_manifest_FlagsResult){ .tag = batt_m_manifest_FlagsResult_tag_Err, .data = { .Err = d } });
        }
        }
        batt_m_manifest_ResolvedFlags rf = _batt_m_17.data.Ok;
        cflags = batt_m_manifest_fn_concat_text_slices(arena, cflags, (rf.cflags));
        ldflags = batt_m_manifest_fn_concat_text_slices(arena, ldflags, (rf.ldflags));
        i = batt_add_i64(i, INT64_C(1));
    }
    batt_m_manifest_FlagsResult _batt_m_18 = batt_m_manifest_resolve_build_flags(arena, proc, (g.root), os_name);
    switch (_batt_m_18.tag) {
    case batt_m_manifest_FlagsResult_tag_Ok: break;
    case batt_m_manifest_FlagsResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_18.data.Err;
        return ((batt_m_manifest_FlagsResult){ .tag = batt_m_manifest_FlagsResult_tag_Err, .data = { .Err = d } });
    }
    }
    batt_m_manifest_ResolvedFlags rf_root = _batt_m_18.data.Ok;
    cflags = batt_m_manifest_fn_concat_text_slices(arena, cflags, (rf_root.cflags));
    ldflags = batt_m_manifest_fn_concat_text_slices(arena, ldflags, (rf_root.ldflags));
    return ((batt_m_manifest_FlagsResult){ .tag = batt_m_manifest_FlagsResult_tag_Ok, .data = { .Ok = ((batt_m_manifest_ResolvedFlags){ .cflags = cflags, .ldflags = ldflags }) } });
}

batt_text batt_m_manifest_entry_path(batt_arena *arena, batt_m_manifest_Manifest m) {
    (void)arena;
    return batt_m_strbuf_path_join(arena, (m.dir), (m.entry_file));
}

batt_text batt_m_manifest_bp_path(batt_arena *arena, batt_m_manifest_Manifest m) {
    (void)arena;
    return batt_m_strbuf_path_join(arena, (m.dir), (m.bp));
}

batt_slice_text batt_m_manifest_impl_paths(batt_arena *arena, batt_m_manifest_Manifest m) {
    (void)arena;
    int64_t n = ((int64_t)((m.impl_files)).len);
    if (n == INT64_C(0)) {
        batt_slice_text empty = ((batt_slice_text){ .ptr = NULL, .len = 0 });
        return empty;
    }
    batt_mut_slice_text out = _batt_new_slice_fill_text(arena, BATT_TEXT(""), n, __FILE__, __LINE__);
    {
        batt_slice_text _batt_it_19 = (m.impl_files);
        for (size_t _batt_i_19 = 0; _batt_i_19 < _batt_it_19.len; _batt_i_19++) {
            int64_t i = (int64_t)_batt_i_19;
            batt_text f = _batt_it_19.ptr[_batt_i_19];
            _batt_mut_slice_set_text(out, i, batt_m_strbuf_path_join(arena, (m.dir), f), __FILE__, __LINE__);
        }
    }
    return _batt_as_ro_slice_text(_batt_mut_slice_sub_text(out, INT64_C(0), true, n, __FILE__, __LINE__));
}

batt_text batt_m_manifest_modules_dir(batt_arena *arena, batt_m_manifest_Manifest m) {
    (void)arena;
    return batt_m_strbuf_path_join(arena, (m.dir), BATT_TEXT("modules"));
}

static batt_m_manifest_BuildConfig batt_m_manifest_fn_empty_build_config(batt_arena *arena) {
    (void)arena;
    batt_slice_text empty = ((batt_slice_text){ .ptr = NULL, .len = 0 });
    return ((batt_m_manifest_BuildConfig){ .pkg_config = empty, .cflags = empty, .ldflags = empty });
}

static batt_m_manifest_Manifest batt_m_manifest_fn_empty_manifest(batt_arena *arena) {
    (void)arena;
    batt_slice_text empty_s = ((batt_slice_text){ .ptr = NULL, .len = 0 });
    batt_slice_m_manifest_DepEntry empty_d = ((batt_slice_m_manifest_DepEntry){ .ptr = NULL, .len = 0 });
    batt_slice_m_manifest_OsBuildEntry empty_o = ((batt_slice_m_manifest_OsBuildEntry){ .ptr = NULL, .len = 0 });
    return ((batt_m_manifest_Manifest){ .dir = BATT_TEXT(""), .name = BATT_TEXT(""), .version = BATT_TEXT(""), .kind = ((batt_m_manifest_PackageKind){ .tag = batt_m_manifest_PackageKind_tag_Lib }), .entry_file = BATT_TEXT(""), .platform_name = BATT_TEXT(""), .bp = BATT_TEXT(""), .impl_files = empty_s, .mock_files = empty_s, .deps = empty_d, .build = batt_m_manifest_fn_empty_build_config(arena), .build_os = empty_o });
}

static batt_slice_text batt_m_manifest_fn_concat_text_slices(batt_arena *arena, batt_slice_text a, batt_slice_text b) {
    (void)arena;
    int64_t total = batt_add_i64(((int64_t)(a).len), ((int64_t)(b).len));
    if (total == INT64_C(0)) {
        batt_slice_text empty = ((batt_slice_text){ .ptr = NULL, .len = 0 });
        return empty;
    }
    batt_mut_slice_text out = _batt_new_slice_fill_text(arena, BATT_TEXT(""), total, __FILE__, __LINE__);
    {
        batt_slice_text _batt_it_20 = a;
        for (size_t _batt_i_20 = 0; _batt_i_20 < _batt_it_20.len; _batt_i_20++) {
            int64_t i = (int64_t)_batt_i_20;
            batt_text s = _batt_it_20.ptr[_batt_i_20];
            _batt_mut_slice_set_text(out, i, s, __FILE__, __LINE__);
        }
    }
    {
        batt_slice_text _batt_it_21 = b;
        for (size_t _batt_i_21 = 0; _batt_i_21 < _batt_it_21.len; _batt_i_21++) {
            int64_t j = (int64_t)_batt_i_21;
            batt_text s = _batt_it_21.ptr[_batt_i_21];
            _batt_mut_slice_set_text(out, batt_add_i64(((int64_t)(a).len), j), s, __FILE__, __LINE__);
        }
    }
    return _batt_as_ro_slice_text(_batt_mut_slice_sub_text(out, INT64_C(0), true, total, __FILE__, __LINE__));
}

static batt_slice_text batt_m_manifest_fn_split_fields(batt_arena *arena, batt_text s) {
    (void)arena;
    int64_t n = batt_text_len(s);
    int64_t cap = INT64_C(8);
    batt_mut_slice_text items = _batt_new_slice_fill_text(arena, BATT_TEXT(""), cap, __FILE__, __LINE__);
    int64_t count = INT64_C(0);
    int64_t i = INT64_C(0);
    while (i < n) {
        while ((i < n) && (((((batt_text_byte(s, i) == ((uint8_t)32)) || (batt_text_byte(s, i) == ((uint8_t)9))) || (batt_text_byte(s, i) == ((uint8_t)13))) || (batt_text_byte(s, i) == ((uint8_t)10))))) {
            i = batt_add_i64(i, INT64_C(1));
        }
        if (i >= n) {
            break;
        }
        int64_t start = i;
        while (((((i < n) && (batt_text_byte(s, i) != ((uint8_t)32))) && (batt_text_byte(s, i) != ((uint8_t)9))) && (batt_text_byte(s, i) != ((uint8_t)13))) && (batt_text_byte(s, i) != ((uint8_t)10))) {
            i = batt_add_i64(i, INT64_C(1));
        }
        if (count == cap) {
            int64_t nc = batt_mul_i64(cap, INT64_C(2));
            batt_mut_slice_text ni = _batt_new_slice_fill_text(arena, BATT_TEXT(""), nc, __FILE__, __LINE__);
            int64_t k = INT64_C(0);
            while (k < count) {
                _batt_mut_slice_set_text(ni, k, _batt_mut_slice_get_text(items, k, __FILE__, __LINE__), __FILE__, __LINE__);
                k = batt_add_i64(k, INT64_C(1));
            }
            items = ni;
            cap = nc;
        }
        _batt_mut_slice_set_text(items, count, batt_text_sub(s, start, true, i), __FILE__, __LINE__);
        count = batt_add_i64(count, INT64_C(1));
    }
    return _batt_as_ro_slice_text(_batt_mut_slice_sub_text(items, INT64_C(0), true, count, __FILE__, __LINE__));
}

static batt_m_diag_Diag batt_m_manifest_BuildConfig_apply_key(batt_arena *arena, batt_m_manifest_BuildConfig *self, batt_text filename, int64_t line, batt_text key, batt_m_toml_Value val) {
    (void)arena;
    (void)self;
    {
        batt_m_toml_Value _batt_m_22 = val;
        switch (_batt_m_22.tag) {
        case batt_m_toml_Value_tag_Str: {
            return batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, line, INT64_C(0)), batt_text_join(arena, (const batt_text[]){ key, BATT_TEXT(": expected string array") }, 2));
        }
        case batt_m_toml_Value_tag_StrList: {
            batt_slice_text arr = _batt_m_22.data.StrList;
            if (batt_text_eq(key, BATT_TEXT("pkg_config"))) {
                self->pkg_config = arr;
                return batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), BATT_TEXT(""));
            }
            if (batt_text_eq(key, BATT_TEXT("cflags"))) {
                self->cflags = arr;
                return batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), BATT_TEXT(""));
            }
            if (batt_text_eq(key, BATT_TEXT("ldflags"))) {
                self->ldflags = arr;
                return batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), BATT_TEXT(""));
            }
            return batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, line, INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unknown key '"), key, BATT_TEXT("'") }, 3));
        }
        }
    }
}

static bool batt_m_manifest_fn_contains_str(batt_arena *arena, batt_slice_text arr, int64_t cnt, batt_text s) {
    (void)arena;
    {
        batt_slice_text _batt_it_23 = _batt_slice_sub_text(arr, INT64_C(0), true, cnt, __FILE__, __LINE__);
        for (size_t _batt_i_23 = 0; _batt_i_23 < _batt_it_23.len; _batt_i_23++) {
            batt_text x = _batt_it_23.ptr[_batt_i_23];
            if (batt_text_eq(x, s)) {
                return true;
            }
        }
    }
    return false;
}

static int64_t batt_m_manifest_fn_find_pkg_idx(batt_arena *arena, batt_slice_m_manifest_Manifest pkgs, int64_t cnt, batt_text name) {
    (void)arena;
    {
        batt_slice_m_manifest_Manifest _batt_it_24 = _batt_slice_sub_m_manifest_Manifest(pkgs, INT64_C(0), true, cnt, __FILE__, __LINE__);
        for (size_t _batt_i_24 = 0; _batt_i_24 < _batt_it_24.len; _batt_i_24++) {
            int64_t i = (int64_t)_batt_i_24;
            batt_m_manifest_Manifest p = _batt_it_24.ptr[_batt_i_24];
            if (batt_text_eq((p.name), name)) {
                return i;
            }
        }
    }
    return batt_neg_i64(INT64_C(1));
}

static void batt_m_manifest_fn_load_dep_rec(batt_arena *arena, batt_Fs *fs, batt_m_manifest_GraphBuilder *gb, batt_text dep_name, batt_text dep_dir) {
    (void)arena;
    if (gb->has_err) {
        return;
    }
    if (batt_m_manifest_fn_contains_str(arena, _batt_as_ro_slice_text(_batt_mut_slice_sub_text((gb->visiting), INT64_C(0), true, (gb->visiting_cnt), __FILE__, __LINE__)), (gb->visiting_cnt), dep_name)) {
        gb->has_err = true;
        gb->err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, dep_dir, INT64_C(0), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cyclic package dependency involving '"), dep_name, BATT_TEXT("'") }, 3));
        return;
    }
    if (batt_m_manifest_fn_find_pkg_idx(arena, _batt_as_ro_slice_m_manifest_Manifest(_batt_mut_slice_sub_m_manifest_Manifest((gb->pkgs), INT64_C(0), true, (gb->pkg_cnt), __FILE__, __LINE__)), (gb->pkg_cnt), dep_name) >= INT64_C(0)) {
        return;
    }
    batt_m_manifest_ManifestResult _batt_m_25 = batt_m_manifest_load_manifest(arena, fs, dep_dir);
    switch (_batt_m_25.tag) {
    case batt_m_manifest_ManifestResult_tag_Ok: break;
    case batt_m_manifest_ManifestResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_25.data.Err;
        gb->has_err = true;
        gb->err = d;
        return;
    }
    }
    batt_m_manifest_Manifest m = _batt_m_25.data.Ok;
    if (!(batt_text_eq((m.name), dep_name))) {
        gb->has_err = true;
        gb->err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, batt_m_strbuf_path_join(arena, dep_dir, BATT_TEXT("batt.toml")), INT64_C(0), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("dependency '"), dep_name, BATT_TEXT("' points to package named '"), (m.name), BATT_TEXT("'") }, 5));
        return;
    }
    if ((gb->visiting_cnt) == ((int64_t)((gb->visiting)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((gb->visiting)).len), INT64_C(2));
        batt_mut_slice_text nv = _batt_new_slice_fill_text(arena, BATT_TEXT(""), nc, __FILE__, __LINE__);
        int64_t k = INT64_C(0);
        while (k < (gb->visiting_cnt)) {
            _batt_mut_slice_set_text(nv, k, _batt_mut_slice_get_text((gb->visiting), k, __FILE__, __LINE__), __FILE__, __LINE__);
            k = batt_add_i64(k, INT64_C(1));
        }
        gb->visiting = nv;
    }
    _batt_mut_slice_set_text(gb->visiting, (gb->visiting_cnt), dep_name, __FILE__, __LINE__);
    gb->visiting_cnt = batt_add_i64((gb->visiting_cnt), INT64_C(1));
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((m.deps)).len)) {
        batt_m_manifest_DepEntry d = _batt_slice_get_m_manifest_DepEntry((m.deps), i, __FILE__, __LINE__);
        batt_m_manifest_fn_load_dep_rec(arena, fs, gb, (d.name), batt_m_strbuf_path_join(arena, (m.dir), (d.path)));
        if (gb->has_err) {
            return;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    gb->visiting_cnt = batt_sub_i64((gb->visiting_cnt), INT64_C(1));
    if ((gb->pkg_cnt) == ((int64_t)((gb->pkgs)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((gb->pkgs)).len), INT64_C(2));
        batt_mut_slice_m_manifest_Manifest np = _batt_new_slice_fill_m_manifest_Manifest(arena, batt_m_manifest_fn_empty_manifest(arena), nc, __FILE__, __LINE__);
        int64_t k = INT64_C(0);
        while (k < (gb->pkg_cnt)) {
            _batt_mut_slice_set_m_manifest_Manifest(np, k, _batt_mut_slice_get_m_manifest_Manifest((gb->pkgs), k, __FILE__, __LINE__), __FILE__, __LINE__);
            k = batt_add_i64(k, INT64_C(1));
        }
        gb->pkgs = np;
    }
    _batt_mut_slice_set_m_manifest_Manifest(gb->pkgs, (gb->pkg_cnt), m, __FILE__, __LINE__);
    gb->pkg_cnt = batt_add_i64((gb->pkg_cnt), INT64_C(1));
}
