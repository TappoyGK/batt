#include "_batt_plat.h"
#include "mod_manifest.h"
#include "mod_diag.h"
#include "mod_strbuf.h"
#include "mod_toml.h"

static batt_m_manifest_BuildConfig batt_m_manifest_fn_empty_build_config(batt_arena *arena);
static batt_slice_text batt_m_manifest_fn_concat_text_slices(batt_arena *arena, batt_slice_text a, batt_slice_text b);
static batt_slice_text batt_m_manifest_fn_split_byte(batt_arena *arena, batt_text s, uint8_t sep);
static batt_slice_text batt_m_manifest_fn_split_fields(batt_arena *arena, batt_text s);
static batt_m_diag_Diag batt_m_manifest_BuildConfig_apply_key(batt_arena *arena, batt_m_manifest_BuildConfig *self, batt_text filename, int64_t line, batt_text key, batt_m_toml_Value val);

#ifndef _BATT_OP_new_fill_m_manifest_OsBuildEntry
#define _BATT_OP_new_fill_m_manifest_OsBuildEntry
BATT_DEFINE_NEW_SLICE_FILL(m_manifest_OsBuildEntry, batt_m_manifest_OsBuildEntry)
#endif
#ifndef _BATT_OP_get_m_toml_Entry
#define _BATT_OP_get_m_toml_Entry
BATT_DEFINE_SLICE_GET(m_toml_Entry, batt_m_toml_Entry)
#endif
#ifndef _BATT_OP_mut_get_m_manifest_OsBuildEntry
#define _BATT_OP_mut_get_m_manifest_OsBuildEntry
BATT_DEFINE_MUT_SLICE_GET(m_manifest_OsBuildEntry, batt_m_manifest_OsBuildEntry)
#endif
#ifndef _BATT_OP_mut_set_m_manifest_OsBuildEntry
#define _BATT_OP_mut_set_m_manifest_OsBuildEntry
BATT_DEFINE_MUT_SLICE_SET(m_manifest_OsBuildEntry, batt_m_manifest_OsBuildEntry)
#endif
#ifndef _BATT_OP_mut_sub_m_manifest_OsBuildEntry
#define _BATT_OP_mut_sub_m_manifest_OsBuildEntry
BATT_DEFINE_MUT_SLICE_SUB(m_manifest_OsBuildEntry, batt_m_manifest_OsBuildEntry)
#endif
#ifndef _BATT_OP_as_ro_m_manifest_OsBuildEntry
#define _BATT_OP_as_ro_m_manifest_OsBuildEntry
BATT_DEFINE_SLICE_AS_RO(m_manifest_OsBuildEntry, batt_m_manifest_OsBuildEntry)
#endif
#ifndef _BATT_OP_get_m_manifest_OsBuildEntry
#define _BATT_OP_get_m_manifest_OsBuildEntry
BATT_DEFINE_SLICE_GET(m_manifest_OsBuildEntry, batt_m_manifest_OsBuildEntry)
#endif

batt_m_manifest_ResolveResult batt_m_manifest_parse_manifest(batt_arena *arena, batt_text filename, batt_text content) {
    (void)arena;
    batt_m_toml_ParseResult _batt_m_0 = batt_m_toml_parse(arena, filename, content);
    switch (_batt_m_0.tag) {
    case batt_m_toml_ParseResult_tag_Ok: break;
    case batt_m_toml_ParseResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_0.data.Err;
        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = d } });
    }
    }
    batt_m_toml_Document doc = _batt_m_0.data.Ok;
    batt_text name = BATT_TEXT("");
    batt_text version = BATT_TEXT("");
    batt_text bp = BATT_TEXT("");
    batt_slice_text impl_files = ((batt_slice_text){ .ptr = NULL, .len = 0 });
    batt_slice_text mock_files = ((batt_slice_text){ .ptr = NULL, .len = 0 });
    batt_m_manifest_BuildConfig build = batt_m_manifest_fn_empty_build_config(arena);
    batt_m_manifest_OsBuildEntry dummy_os = ((batt_m_manifest_OsBuildEntry){ .os_name = BATT_TEXT(""), .config = batt_m_manifest_fn_empty_build_config(arena) });
    int64_t os_cap = INT64_C(4);
    batt_mut_slice_m_manifest_OsBuildEntry os_entries = _batt_new_slice_fill_m_manifest_OsBuildEntry(arena, dummy_os, os_cap, __FILE__, __LINE__);
    int64_t os_cnt = INT64_C(0);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((doc.entries)).len)) {
        batt_m_toml_Entry e = _batt_slice_get_m_toml_Entry((doc.entries), i, __FILE__, __LINE__);
        if (batt_text_len((e.section)) == INT64_C(0)) {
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
                        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), BATT_TEXT("name: expected string")) } });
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
                        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), BATT_TEXT("version: expected string")) } });
                    }
                    }
                }
            } else if (batt_text_eq((e.key), BATT_TEXT("bp"))) {
                {
                    batt_m_toml_Value _batt_m_3 = (e.value);
                    switch (_batt_m_3.tag) {
                    case batt_m_toml_Value_tag_Str: {
                        batt_text s = _batt_m_3.data.Str;
                        bp = s;
                        break;
                    }
                    case batt_m_toml_Value_tag_StrList: {
                        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), BATT_TEXT("bp: expected string")) } });
                    }
                    }
                }
            } else if (batt_text_eq((e.key), BATT_TEXT("impl"))) {
                {
                    batt_m_toml_Value _batt_m_4 = (e.value);
                    switch (_batt_m_4.tag) {
                    case batt_m_toml_Value_tag_StrList: {
                        batt_slice_text arr = _batt_m_4.data.StrList;
                        impl_files = arr;
                        break;
                    }
                    case batt_m_toml_Value_tag_Str: {
                        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), BATT_TEXT("impl: expected string array")) } });
                    }
                    }
                }
            } else if (batt_text_eq((e.key), BATT_TEXT("mock"))) {
                {
                    batt_m_toml_Value _batt_m_5 = (e.value);
                    switch (_batt_m_5.tag) {
                    case batt_m_toml_Value_tag_StrList: {
                        batt_slice_text arr = _batt_m_5.data.StrList;
                        mock_files = arr;
                        break;
                    }
                    case batt_m_toml_Value_tag_Str: {
                        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), BATT_TEXT("mock: expected string array")) } });
                    }
                    }
                }
            } else {
                return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unknown key '"), (e.key), BATT_TEXT("'") }, 3)) } });
            }
        } else if (batt_text_eq((e.section), BATT_TEXT("build"))) {
            batt_m_diag_Diag err = batt_m_manifest_BuildConfig_apply_key(arena, &(build), filename, (e.line), (e.key), (e.value));
            if (batt_text_len((err.message)) > INT64_C(0)) {
                return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = err } });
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
                return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = err } });
            }
            _batt_mut_slice_set_m_manifest_OsBuildEntry(os_entries, found, ((batt_m_manifest_OsBuildEntry){ .os_name = os_key, .config = cfg }), __FILE__, __LINE__);
        } else {
            return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, (e.line), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unknown section ["), (e.section), BATT_TEXT("]") }, 3)) } });
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    if (batt_text_len(name) == INT64_C(0)) {
        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0)), BATT_TEXT("missing required field 'name'")) } });
    }
    if (batt_text_len(version) == INT64_C(0)) {
        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0)), BATT_TEXT("missing required field 'version'")) } });
    }
    if (batt_text_len(bp) == INT64_C(0)) {
        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0)), BATT_TEXT("missing required field 'bp'")) } });
    }
    if (((int64_t)(impl_files).len) == INT64_C(0)) {
        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, INT64_C(0), INT64_C(0)), BATT_TEXT("'impl' must contain at least one file")) } });
    }
    return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Ok, .data = { .Ok = ((batt_m_manifest_Manifest){ .dir = BATT_TEXT(""), .name = name, .version = version, .bp = bp, .impl_files = impl_files, .mock_files = mock_files, .build = build, .build_os = _batt_as_ro_slice_m_manifest_OsBuildEntry(_batt_mut_slice_sub_m_manifest_OsBuildEntry(os_entries, INT64_C(0), true, os_cnt, __FILE__, __LINE__)) }) } });
}

batt_m_manifest_ResolveResult batt_m_manifest_resolve(batt_arena *arena, batt_Fs *fs, batt_Env *env, batt_text platform_name, batt_slice_text cli_paths) {
    (void)arena;
    batt_slice_text env_paths = ((batt_slice_text){ .ptr = NULL, .len = 0 });
    {
        batt_EnvResult _batt_m_6 = batt_Env_get(arena, env, BATT_TEXT("BATT_PLATFORM_PATH"));
        if (_batt_m_6.tag == batt_EnvResult_tag_Found) {
            batt_text v = _batt_m_6.data.Found;
            env_paths = batt_m_manifest_fn_split_byte(arena, v, ((uint8_t)58));
        }
    }
    batt_slice_text search = batt_m_manifest_fn_concat_text_slices(arena, cli_paths, env_paths);
    if (((int64_t)(search).len) == INT64_C(0)) {
        search = _batt_as_ro_slice_text(_batt_new_slice_copy_text(arena, (const batt_text[]){ BATT_TEXT(".") }, 1));
    }
    batt_m_strbuf_StrBuf tried = batt_m_strbuf_make(arena);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(search).len)) {
        batt_text dir = batt_m_strbuf_path_join(arena, _batt_slice_get_text(search, i, __FILE__, __LINE__), platform_name);
        batt_text manifest_path = batt_m_strbuf_path_join(arena, dir, BATT_TEXT("platform.toml"));
        if (i > INT64_C(0)) {
            batt_m_strbuf_StrBuf_push_text(arena, &(tried), BATT_TEXT(", "));
        }
        batt_m_strbuf_StrBuf_push_text(arena, &(tried), manifest_path);
        {
            batt_ReadResult _batt_m_7 = batt_Fs_read_file(arena, fs, manifest_path);
            switch (_batt_m_7.tag) {
            case batt_ReadResult_tag_Ok: {
                batt_text content = _batt_m_7.data.Ok;
                {
                    batt_m_manifest_ResolveResult _batt_m_8 = batt_m_manifest_parse_manifest(arena, manifest_path, content);
                    switch (_batt_m_8.tag) {
                    case batt_m_manifest_ResolveResult_tag_Err: {
                        batt_m_diag_Diag d = _batt_m_8.data.Err;
                        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = d } });
                    }
                    case batt_m_manifest_ResolveResult_tag_Ok: {
                        batt_m_manifest_Manifest m = _batt_m_8.data.Ok;
                        if (!(batt_text_eq((m.name), platform_name))) {
                            return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, manifest_path, INT64_C(0), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("manifest name '"), (m.name), BATT_TEXT("' does not match platform '"), platform_name, BATT_TEXT("'") }, 5)) } });
                        }
                        return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Ok, .data = { .Ok = ((batt_m_manifest_Manifest){ .dir = dir, .name = (m.name), .version = (m.version), .bp = (m.bp), .impl_files = (m.impl_files), .mock_files = (m.mock_files), .build = (m.build), .build_os = (m.build_os) }) } });
                    }
                    }
                }
                break;
            }
            case batt_ReadResult_tag_NotFound: {
                break;
            }
            case batt_ReadResult_tag_IoError: {
                return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, manifest_path, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read platform.toml")) } });
            }
            }
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return ((batt_m_manifest_ResolveResult){ .tag = batt_m_manifest_ResolveResult_tag_Err, .data = { .Err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("platform '"), platform_name, BATT_TEXT("' not found (searched: "), batt_m_strbuf_StrBuf_to_text(arena, &(tried)), BATT_TEXT(")") }, 5)) } });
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
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((m.build_os)).len)) {
        batt_m_manifest_OsBuildEntry os_entry = _batt_slice_get_m_manifest_OsBuildEntry((m.build_os), i, __FILE__, __LINE__);
        if (batt_text_eq((os_entry.os_name), os_key)) {
            pkg = batt_m_manifest_fn_concat_text_slices(arena, pkg, ((os_entry.config).pkg_config));
            cflags = batt_m_manifest_fn_concat_text_slices(arena, cflags, ((os_entry.config).cflags));
            ldflags = batt_m_manifest_fn_concat_text_slices(arena, ldflags, ((os_entry.config).ldflags));
        }
        i = batt_add_i64(i, INT64_C(1));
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
    int64_t i = INT64_C(0);
    while (i < n) {
        _batt_mut_slice_set_text(out, i, batt_m_strbuf_path_join(arena, (m.dir), _batt_slice_get_text((m.impl_files), i, __FILE__, __LINE__)), __FILE__, __LINE__);
        i = batt_add_i64(i, INT64_C(1));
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

static batt_slice_text batt_m_manifest_fn_concat_text_slices(batt_arena *arena, batt_slice_text a, batt_slice_text b) {
    (void)arena;
    int64_t total = batt_add_i64(((int64_t)(a).len), ((int64_t)(b).len));
    if (total == INT64_C(0)) {
        batt_slice_text empty = ((batt_slice_text){ .ptr = NULL, .len = 0 });
        return empty;
    }
    batt_mut_slice_text out = _batt_new_slice_fill_text(arena, BATT_TEXT(""), total, __FILE__, __LINE__);
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(a).len)) {
        _batt_mut_slice_set_text(out, i, _batt_slice_get_text(a, i, __FILE__, __LINE__), __FILE__, __LINE__);
        i = batt_add_i64(i, INT64_C(1));
    }
    int64_t j = INT64_C(0);
    while (j < ((int64_t)(b).len)) {
        _batt_mut_slice_set_text(out, batt_add_i64(((int64_t)(a).len), j), _batt_slice_get_text(b, j, __FILE__, __LINE__), __FILE__, __LINE__);
        j = batt_add_i64(j, INT64_C(1));
    }
    return _batt_as_ro_slice_text(_batt_mut_slice_sub_text(out, INT64_C(0), true, total, __FILE__, __LINE__));
}

static batt_slice_text batt_m_manifest_fn_split_byte(batt_arena *arena, batt_text s, uint8_t sep) {
    (void)arena;
    int64_t n = batt_text_len(s);
    if (n == INT64_C(0)) {
        batt_slice_text empty = ((batt_slice_text){ .ptr = NULL, .len = 0 });
        return empty;
    }
    int64_t cap = INT64_C(8);
    batt_mut_slice_text items = _batt_new_slice_fill_text(arena, BATT_TEXT(""), cap, __FILE__, __LINE__);
    int64_t count = INT64_C(0);
    int64_t start = INT64_C(0);
    int64_t i = INT64_C(0);
    while (i <= n) {
        if ((i == n) || (batt_text_byte(s, i) == sep)) {
            batt_text part = batt_text_sub(s, start, true, i);
            if (batt_text_len(part) > INT64_C(0)) {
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
                _batt_mut_slice_set_text(items, count, part, __FILE__, __LINE__);
                count = batt_add_i64(count, INT64_C(1));
            }
            start = batt_add_i64(i, INT64_C(1));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return _batt_as_ro_slice_text(_batt_mut_slice_sub_text(items, INT64_C(0), true, count, __FILE__, __LINE__));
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
        batt_m_toml_Value _batt_m_9 = val;
        switch (_batt_m_9.tag) {
        case batt_m_toml_Value_tag_Str: {
            return batt_m_diag_make(arena, batt_m_diag_make_pos(arena, filename, line, INT64_C(0)), batt_text_join(arena, (const batt_text[]){ key, BATT_TEXT(": expected string array") }, 2));
        }
        case batt_m_toml_Value_tag_StrList: {
            batt_slice_text arr = _batt_m_9.data.StrList;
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
