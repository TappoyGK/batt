#include "_batt_plat.h"
#include "mod_strbuf.h"
#include "mod_diag.h"
#include "mod_toml.h"
#include "mod_ast.h"
#include "mod_parser.h"
#include "mod_manifest.h"
#include "mod_loader.h"
#include "mod_checker.h"
#include "mod_codegen.h"

typedef struct batt_LoadedApp batt_LoadedApp;
typedef struct batt_BuildOpts batt_BuildOpts;
typedef struct batt_HashState batt_HashState;
typedef struct batt_LoadAppResult batt_LoadAppResult;
BATT_DECLARE_SLICE(LoadedApp, batt_LoadedApp)
BATT_DECLARE_SLICE(BuildOpts, batt_BuildOpts)
BATT_DECLARE_SLICE(HashState, batt_HashState)
BATT_DECLARE_SLICE(LoadAppResult, batt_LoadAppResult)
struct batt_LoadedApp {
    batt_m_manifest_PackageGraph graph;
    batt_m_ast_SourceFile sf;
    batt_m_ast_PlatformFile pf;
    batt_slice_m_loader_Module mods;
    batt_slice_m_loader_EmbedAsset embeds;
};
struct batt_BuildOpts {
    batt_text target;
    batt_text output;
    bool no_contracts;
    bool unchecked;
    batt_slice_text run_args;
};
struct batt_HashState {
    int64_t h1;
    int64_t h2;
    int64_t total_len;
};
typedef enum batt_LoadAppResult_tag : int32_t {
    batt_LoadAppResult_tag_Ok = 0,
    batt_LoadAppResult_tag_Err = 1,
} batt_LoadAppResult_tag;
struct batt_LoadAppResult {
    batt_LoadAppResult_tag tag;
    union {
        batt_LoadedApp Ok;
    } data;
};

static void batt_fn_print_usage(batt_arena *arena, batt_Cli *cli);
static int64_t batt_fn_inspect_toml(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text path);
static int64_t batt_fn_inspect_parse(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text path);
static batt_LoadAppResult batt_fn_load_app_from_graph(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_m_manifest_PackageGraph graph);
static int64_t batt_fn_write_embed_assets(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text out_dir, batt_slice_m_loader_EmbedAsset embeds);
static int64_t batt_fn_inspect_load(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text target);
static int64_t batt_fn_run_check(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text target);
static int64_t batt_fn_run_emit_bp(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text bp_path, batt_text out_path);
static int64_t batt_fn_emit_loaded_app(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_LoadedApp app, batt_text out_dir);
static int64_t batt_fn_run_emit(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text target, batt_text out_path);
static batt_mut_slice_text batt_fn_append_text_item(batt_arena *arena, batt_mut_slice_text arr, int64_t cnt, batt_text val);
static batt_BuildOpts batt_fn_parse_build_opts(batt_arena *arena, batt_Cli *cli, int64_t start_idx, int64_t argc, bool allow_output);
static batt_HashState batt_fn_make_hash(batt_arena *arena);
static void batt_HashState_update_text(batt_arena *arena, batt_HashState *self, batt_text s);
static batt_text batt_HashState_to_key(batt_arena *arena, const batt_HashState *self);
static batt_text batt_fn_resolve_cache_dir(batt_arena *arena, batt_Fs *fs, batt_Env *env);
static batt_text batt_fn_compile_unit_cached(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_text cache_dir, batt_text tmp_dir, batt_text unit_name, batt_text c_code, batt_text existing_c_path, batt_HashState base_hash, batt_BuildOpts opts, batt_slice_text cflags);
static void batt_fn_mark_mod_by_canon(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_slice_m_loader_Module raw_mods, batt_text canon, batt_mut_slice_bool used);
static void batt_fn_mark_mod_deps(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_slice_m_loader_Module raw_mods, batt_text owner_pkg, batt_slice_m_loader_TypeParamBind owner_binds, batt_slice_m_ast_UseDecl uses, batt_mut_slice_bool used);
static int64_t batt_fn_compile_to_binary(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_Env *env, batt_BuildOpts opts, batt_text out_path_in, batt_text tmp_dir);
static int64_t batt_fn_run_build(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_Env *env, batt_BuildOpts opts);
static int64_t batt_fn_run_exec(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_Env *env, batt_BuildOpts opts);

#ifndef _BATT_OP_get_m_toml_Entry
#define _BATT_OP_get_m_toml_Entry
BATT_DEFINE_SLICE_GET(m_toml_Entry, batt_m_toml_Entry)
#endif
#ifndef _BATT_OP_get_m_loader_EmbedAsset
#define _BATT_OP_get_m_loader_EmbedAsset
BATT_DEFINE_SLICE_GET(m_loader_EmbedAsset, batt_m_loader_EmbedAsset)
#endif
#ifndef _BATT_OP_get_m_loader_Module
#define _BATT_OP_get_m_loader_Module
BATT_DEFINE_SLICE_GET(m_loader_Module, batt_m_loader_Module)
#endif
#ifndef _BATT_OP_get_m_checker_ModuleInfo
#define _BATT_OP_get_m_checker_ModuleInfo
BATT_DEFINE_SLICE_GET(m_checker_ModuleInfo, batt_m_checker_ModuleInfo)
#endif

static void batt_fn_print_usage(batt_arena *arena, batt_Cli *cli) {
    (void)arena;
    batt_Cli_eprintln(arena, cli, BATT_TEXT("usage: batt <command> [options] [dir|batt.toml]"));
    batt_Cli_eprintln(arena, cli, BATT_TEXT(""));
    batt_Cli_eprintln(arena, cli, BATT_TEXT("commands:"));
    batt_Cli_eprintln(arena, cli, BATT_TEXT("  check    type-check and validate a batt package"));
    batt_Cli_eprintln(arena, cli, BATT_TEXT("  build    compile a batt app package to an executable"));
    batt_Cli_eprintln(arena, cli, BATT_TEXT("  run      compile and run a batt app package"));
    batt_Cli_eprintln(arena, cli, BATT_TEXT("  emit     emit generated C23 sources (-o <dir>) or platform header"));
    batt_Cli_eprintln(arena, cli, BATT_TEXT("  version  print batt version"));
}

static int64_t batt_fn_inspect_toml(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text path) {
    (void)arena;
    batt_ReadResult _batt_m_0 = batt_Fs_read_file(arena, fs, path);
    switch (_batt_m_0.tag) {
    case batt_ReadResult_tag_Ok: break;
    case batt_ReadResult_tag_NotFound: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, path, INT64_C(0), INT64_C(0)), BATT_TEXT("file not found"))));
        return INT64_C(1);
    }
    case batt_ReadResult_tag_IoError: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, path, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read file"))));
        return INT64_C(1);
    }
    }
    batt_text content = _batt_m_0.data.Ok;
    batt_m_toml_ParseResult _batt_m_1 = batt_m_toml_parse(arena, path, content);
    switch (_batt_m_1.tag) {
    case batt_m_toml_ParseResult_tag_Ok: break;
    case batt_m_toml_ParseResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_1.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
    }
    }
    batt_m_toml_Document doc = _batt_m_1.data.Ok;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((doc.entries)).len)) {
        batt_m_toml_Entry e = _batt_slice_get_m_toml_Entry((doc.entries), i, __FILE__, __LINE__);
        batt_m_strbuf_StrBuf line = batt_m_strbuf_make(arena);
        if (batt_text_len((e.section)) > INT64_C(0)) {
            batt_m_strbuf_StrBuf_push_text(arena, &(line), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("["), (e.section), BATT_TEXT("] ") }, 3));
        }
        batt_m_strbuf_StrBuf_push_text(arena, &(line), batt_text_join(arena, (const batt_text[]){ (e.key), BATT_TEXT(" = ") }, 2));
        {
            batt_m_toml_Value _batt_m_2 = (e.value);
            switch (_batt_m_2.tag) {
            case batt_m_toml_Value_tag_Str: {
                batt_text s = _batt_m_2.data.Str;
                batt_m_strbuf_StrBuf_push_text(arena, &(line), s);
                break;
            }
            case batt_m_toml_Value_tag_StrList: {
                batt_slice_text items = _batt_m_2.data.StrList;
                batt_m_strbuf_StrBuf_push_byte(arena, &(line), ((uint8_t)91));
                int64_t j = INT64_C(0);
                while (j < ((int64_t)(items).len)) {
                    if (j > INT64_C(0)) {
                        batt_m_strbuf_StrBuf_push_text(arena, &(line), BATT_TEXT(", "));
                    }
                    batt_m_strbuf_StrBuf_push_text(arena, &(line), _batt_slice_get_text(items, j, __FILE__, __LINE__));
                    j = batt_add_i64(j, INT64_C(1));
                }
                batt_m_strbuf_StrBuf_push_byte(arena, &(line), ((uint8_t)93));
                break;
            }
            }
        }
        batt_Cli_println(arena, cli, batt_m_strbuf_StrBuf_to_text(arena, &(line)));
        i = batt_add_i64(i, INT64_C(1));
    }
    return INT64_C(0);
}

static int64_t batt_fn_inspect_parse(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text path) {
    (void)arena;
    batt_ReadResult _batt_m_3 = batt_Fs_read_file(arena, fs, path);
    switch (_batt_m_3.tag) {
    case batt_ReadResult_tag_Ok: break;
    case batt_ReadResult_tag_NotFound: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, path, INT64_C(0), INT64_C(0)), BATT_TEXT("file not found"))));
        return INT64_C(1);
    }
    case batt_ReadResult_tag_IoError: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, path, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read file"))));
        return INT64_C(1);
    }
    }
    batt_text content = _batt_m_3.data.Ok;
    if (batt_text_ends_with(path, BATT_TEXT(".bp"))) {
        batt_m_parser_ParsePlatformResult _batt_m_4 = batt_m_parser_parse_platform(arena, path, content);
        switch (_batt_m_4.tag) {
        case batt_m_parser_ParsePlatformResult_tag_Ok: break;
        case batt_m_parser_ParsePlatformResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_4.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            return INT64_C(1);
        }
        }
        batt_m_ast_PlatformFile pf = _batt_m_4.data.Ok;
        batt_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("platform "), path, BATT_TEXT(": "), batt_i64_to_text(arena, ((int64_t)((pf.decls)).len)), BATT_TEXT(" decls") }, 5));
        return INT64_C(0);
    }
    if (batt_text_ends_with(path, BATT_TEXT(".bh"))) {
        batt_m_parser_ParseHeaderResult _batt_m_5 = batt_m_parser_parse_header(arena, path, content);
        switch (_batt_m_5.tag) {
        case batt_m_parser_ParseHeaderResult_tag_Ok: break;
        case batt_m_parser_ParseHeaderResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_5.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            return INT64_C(1);
        }
        }
        batt_m_ast_HeaderFile hf = _batt_m_5.data.Ok;
        batt_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("header "), path, BATT_TEXT(": "), batt_i64_to_text(arena, ((int64_t)((hf.structs)).len)), BATT_TEXT(" structs, "), batt_i64_to_text(arena, ((int64_t)((hf.enums)).len)), BATT_TEXT(" enums, "), batt_i64_to_text(arena, ((int64_t)((hf.func_sigs)).len)), BATT_TEXT(" fns") }, 9));
        return INT64_C(0);
    }
    batt_m_parser_ParseSourceResult _batt_m_6 = batt_m_parser_parse_source(arena, path, content);
    switch (_batt_m_6.tag) {
    case batt_m_parser_ParseSourceResult_tag_Ok: break;
    case batt_m_parser_ParseSourceResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_6.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
    }
    }
    batt_m_ast_SourceFile sf = _batt_m_6.data.Ok;
    batt_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("source "), path, BATT_TEXT(": "), batt_i64_to_text(arena, ((int64_t)((sf.structs)).len)), BATT_TEXT(" structs, "), batt_i64_to_text(arena, ((int64_t)((sf.enums)).len)), BATT_TEXT(" enums, "), batt_i64_to_text(arena, ((int64_t)((sf.funcs)).len)), BATT_TEXT(" fns") }, 9));
    return INT64_C(0);
}

static batt_LoadAppResult batt_fn_load_app_from_graph(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_m_manifest_PackageGraph graph) {
    (void)arena;
    {
        batt_m_manifest_PackageKind _batt_m_7 = ((graph.root).kind);
        switch (_batt_m_7.tag) {
        case batt_m_manifest_PackageKind_tag_App: {
            break;
        }
        default: {
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, batt_m_strbuf_path_join(arena, ((graph.root).dir), BATT_TEXT("batt.toml")), INT64_C(0), INT64_C(0)), BATT_TEXT("expected package.kind = \"app\""))));
            return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
        }
        }
    }
    batt_text main_path = batt_m_manifest_entry_path(arena, (graph.root));
    batt_ReadResult _batt_m_8 = batt_Fs_read_file(arena, fs, main_path);
    switch (_batt_m_8.tag) {
    case batt_ReadResult_tag_Ok: break;
    case batt_ReadResult_tag_NotFound: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, main_path, INT64_C(0), INT64_C(0)), BATT_TEXT("entry file not found"))));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    case batt_ReadResult_tag_IoError: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, main_path, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read entry file"))));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    }
    batt_text content = _batt_m_8.data.Ok;
    batt_m_parser_ParseSourceResult _batt_m_9 = batt_m_parser_parse_source(arena, main_path, content);
    switch (_batt_m_9.tag) {
    case batt_m_parser_ParseSourceResult_tag_Ok: break;
    case batt_m_parser_ParseSourceResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_9.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    }
    batt_m_ast_SourceFile sf = _batt_m_9.data.Ok;
    if ((batt_text_len((sf.platform_name)) > INT64_C(0)) && (!(batt_text_eq((sf.platform_name), ((graph.plat).name))))) {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, (sf.platform_pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("file declares platform '"), (sf.platform_name), BATT_TEXT("', expected '"), ((graph.plat).name), BATT_TEXT("' from batt.toml") }, 5))));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    batt_text bp_p = batt_m_manifest_bp_path(arena, (graph.plat));
    batt_ReadResult _batt_m_10 = batt_Fs_read_file(arena, fs, bp_p);
    switch (_batt_m_10.tag) {
    case batt_ReadResult_tag_Ok: break;
    case batt_ReadResult_tag_NotFound: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, bp_p, INT64_C(0), INT64_C(0)), BATT_TEXT("platform .bp file not found"))));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    case batt_ReadResult_tag_IoError: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, bp_p, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read platform .bp file"))));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    }
    batt_text bp_src = _batt_m_10.data.Ok;
    batt_m_parser_ParsePlatformResult _batt_m_11 = batt_m_parser_parse_platform(arena, bp_p, bp_src);
    switch (_batt_m_11.tag) {
    case batt_m_parser_ParsePlatformResult_tag_Ok: break;
    case batt_m_parser_ParsePlatformResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_11.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    }
    batt_m_ast_PlatformFile pf = _batt_m_11.data.Ok;
    batt_m_loader_LoadResult _batt_m_12 = batt_m_loader_load(arena, fs, sf, graph);
    switch (_batt_m_12.tag) {
    case batt_m_loader_LoadResult_tag_Ok: break;
    case batt_m_loader_LoadResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_12.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    }
    batt_slice_m_loader_Module mods = _batt_m_12.data.Ok;
    batt_m_loader_EmbedResult _batt_m_13 = batt_m_loader_collect_embeds(arena, fs, sf, mods, ((graph.root).dir));
    switch (_batt_m_13.tag) {
    case batt_m_loader_EmbedResult_tag_Ok: break;
    case batt_m_loader_EmbedResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_13.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    }
    batt_slice_m_loader_EmbedAsset embeds = _batt_m_13.data.Ok;
    return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Ok, .data = { .Ok = ((batt_LoadedApp){ .graph = graph, .sf = sf, .pf = pf, .mods = mods, .embeds = embeds }) } });
}

static int64_t batt_fn_write_embed_assets(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text out_dir, batt_slice_m_loader_EmbedAsset embeds) {
    (void)arena;
    bool has_non_empty = false;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(embeds).len)) {
        if (!((_batt_slice_get_m_loader_EmbedAsset(embeds, i, __FILE__, __LINE__).is_empty))) {
            has_non_empty = true;
            break;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    if (!(has_non_empty)) {
        return INT64_C(0);
    }
    batt_text emb_dir = batt_m_strbuf_path_join(arena, out_dir, BATT_TEXT("embeds"));
    batt_Fs_mkdir_all(arena, fs, emb_dir);
    int64_t j = INT64_C(0);
    while (j < ((int64_t)(embeds).len)) {
        if (!((_batt_slice_get_m_loader_EmbedAsset(embeds, j, __FILE__, __LINE__).is_empty))) {
            batt_text dst = batt_m_strbuf_path_join(arena, emb_dir, (_batt_slice_get_m_loader_EmbedAsset(embeds, j, __FILE__, __LINE__).bundle_name));
            batt_IoStatus _batt_m_14 = batt_Fs_write_file(arena, fs, dst, (_batt_slice_get_m_loader_EmbedAsset(embeds, j, __FILE__, __LINE__).content));
            switch (_batt_m_14) {
            case batt_IoStatus_Ok: break;
            default: {
                batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write embedded asset"));
                return INT64_C(1);
            }
            }
        }
        j = batt_add_i64(j, INT64_C(1));
    }
    return INT64_C(0);
}

static int64_t batt_fn_inspect_load(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text target) {
    (void)arena;
    batt_m_manifest_GraphResult _batt_m_15 = batt_m_manifest_load_graph(arena, fs, target);
    switch (_batt_m_15.tag) {
    case batt_m_manifest_GraphResult_tag_Ok: break;
    case batt_m_manifest_GraphResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_15.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
    }
    }
    batt_m_manifest_PackageGraph graph = _batt_m_15.data.Ok;
    batt_LoadAppResult _batt_m_16 = batt_fn_load_app_from_graph(arena, cli, fs, graph);
    switch (_batt_m_16.tag) {
    case batt_LoadAppResult_tag_Ok: break;
    default: {
        return INT64_C(1);
    }
    }
    batt_LoadedApp app = _batt_m_16.data.Ok;
    batt_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("platform "), (((app.graph).plat).name), BATT_TEXT(" ("), (((app.graph).plat).version), BATT_TEXT("): "), batt_i64_to_text(arena, ((int64_t)((app.mods)).len)), BATT_TEXT(" modules") }, 7));
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((app.mods)).len)) {
        batt_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("  "), (_batt_slice_get_m_loader_Module((app.mods), i, __FILE__, __LINE__).name), BATT_TEXT(" ("), batt_i64_to_text(arena, ((int64_t)((_batt_slice_get_m_loader_Module((app.mods), i, __FILE__, __LINE__).files)).len)), BATT_TEXT(" files)") }, 5));
        i = batt_add_i64(i, INT64_C(1));
    }
    return INT64_C(0);
}

static int64_t batt_fn_run_check(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text target) {
    (void)arena;
    {
        batt_arena_mark _batt_am_0 = batt_arena_enter(arena);
        batt_m_manifest_GraphResult _batt_m_17 = batt_m_manifest_load_graph(arena, fs, target);
        switch (_batt_m_17.tag) {
        case batt_m_manifest_GraphResult_tag_Ok: break;
        case batt_m_manifest_GraphResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_17.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_0);
                return _batt_result;
            }
        }
        }
        batt_m_manifest_PackageGraph graph = _batt_m_17.data.Ok;
        batt_LoadAppResult _batt_m_18 = batt_fn_load_app_from_graph(arena, cli, fs, graph);
        switch (_batt_m_18.tag) {
        case batt_LoadAppResult_tag_Ok: break;
        default: {
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_0);
                return _batt_result;
            }
        }
        }
        batt_LoadedApp app = _batt_m_18.data.Ok;
        batt_m_checker_CheckResult _batt_m_19 = batt_m_checker_check_program(arena, (app.pf), (app.mods), (app.sf), (app.embeds));
        switch (_batt_m_19.tag) {
        case batt_m_checker_CheckResult_tag_Ok: break;
        case batt_m_checker_CheckResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_19.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_0);
                return _batt_result;
            }
        }
        }
        {
            int64_t _batt_result = INT64_C(0);
            batt_arena_leave(arena, _batt_am_0);
            return _batt_result;
        }
    }
    return INT64_C(0);
}

static int64_t batt_fn_run_emit_bp(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text bp_path, batt_text out_path) {
    (void)arena;
    {
        batt_arena_mark _batt_am_1 = batt_arena_enter(arena);
        batt_ReadResult _batt_m_20 = batt_Fs_read_file(arena, fs, bp_path);
        switch (_batt_m_20.tag) {
        case batt_ReadResult_tag_Ok: break;
        case batt_ReadResult_tag_NotFound: {
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, bp_path, INT64_C(0), INT64_C(0)), BATT_TEXT("file not found"))));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_1);
                return _batt_result;
            }
        }
        case batt_ReadResult_tag_IoError: {
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, bp_path, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read file"))));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_1);
                return _batt_result;
            }
        }
        }
        batt_text src = _batt_m_20.data.Ok;
        batt_m_parser_ParsePlatformResult _batt_m_21 = batt_m_parser_parse_platform(arena, bp_path, src);
        switch (_batt_m_21.tag) {
        case batt_m_parser_ParsePlatformResult_tag_Ok: break;
        case batt_m_parser_ParsePlatformResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_21.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_1);
                return _batt_result;
            }
        }
        }
        batt_m_ast_PlatformFile pf = _batt_m_21.data.Ok;
        batt_text hdr = batt_m_codegen_emit_header(arena, pf, false);
        if (batt_text_len(out_path) > INT64_C(0)) {
            batt_IoStatus _batt_m_22 = batt_Fs_write_file(arena, fs, out_path, hdr);
            switch (_batt_m_22) {
            case batt_IoStatus_Ok: break;
            default: {
                batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated header"));
                {
                    int64_t _batt_result = INT64_C(1);
                    batt_arena_leave(arena, _batt_am_1);
                    return _batt_result;
                }
            }
            }
        } else {
            batt_Cli_print(arena, cli, hdr);
        }
        {
            int64_t _batt_result = INT64_C(0);
            batt_arena_leave(arena, _batt_am_1);
            return _batt_result;
        }
    }
    return INT64_C(1);
}

static int64_t batt_fn_emit_loaded_app(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_LoadedApp app, batt_text out_dir) {
    (void)arena;
    batt_m_checker_CheckResult _batt_m_23 = batt_m_checker_check_program(arena, (app.pf), (app.mods), (app.sf), (app.embeds));
    switch (_batt_m_23.tag) {
    case batt_m_checker_CheckResult_tag_Ok: break;
    case batt_m_checker_CheckResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_23.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
    }
    }
    batt_m_checker_CheckedProgram prog = _batt_m_23.data.Ok;
    batt_Fs_mkdir_all(arena, fs, out_dir);
    if (batt_fn_write_embed_assets(arena, cli, fs, out_dir, (app.embeds)) != INT64_C(0)) {
        return INT64_C(1);
    }
    batt_text hdr_name = batt_text_join(arena, (const batt_text[]){ (((app.graph).plat).name), BATT_TEXT(".h") }, 2);
    batt_text plat_hdr_name = BATT_TEXT("_batt_plat.h");
    batt_IoStatus _batt_m_24 = batt_Fs_write_file(arena, fs, batt_m_strbuf_path_join(arena, out_dir, hdr_name), batt_m_codegen_emit_header(arena, (app.pf), false));
    switch (_batt_m_24) {
    case batt_IoStatus_Ok: break;
    default: {
        batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated header"));
        return INT64_C(1);
    }
    }
    batt_IoStatus _batt_m_25 = batt_Fs_write_file(arena, fs, batt_m_strbuf_path_join(arena, out_dir, plat_hdr_name), batt_m_codegen_emit_platform_header(arena, prog, hdr_name, false));
    switch (_batt_m_25) {
    case batt_IoStatus_Ok: break;
    default: {
        batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write platform header"));
        return INT64_C(1);
    }
    }
    int64_t mi = INT64_C(0);
    while (mi < ((int64_t)((prog.modules)).len)) {
        batt_text mod_h_file = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), (_batt_slice_get_m_checker_ModuleInfo((prog.modules), mi, __FILE__, __LINE__).name), BATT_TEXT(".h") }, 3);
        batt_text mod_h = batt_m_codegen_emit_module_header(arena, prog, plat_hdr_name, mi, false);
        batt_IoStatus _batt_m_26 = batt_Fs_write_file(arena, fs, batt_m_strbuf_path_join(arena, out_dir, mod_h_file), mod_h);
        switch (_batt_m_26) {
        case batt_IoStatus_Ok: break;
        default: {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated module header"));
            return INT64_C(1);
        }
        }
        batt_text mod_c_file = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), (_batt_slice_get_m_checker_ModuleInfo((prog.modules), mi, __FILE__, __LINE__).name), BATT_TEXT(".c") }, 3);
        batt_text mod_c = batt_m_codegen_emit_module_source(arena, prog, plat_hdr_name, mi, false);
        batt_IoStatus _batt_m_27 = batt_Fs_write_file(arena, fs, batt_m_strbuf_path_join(arena, out_dir, mod_c_file), mod_c);
        switch (_batt_m_27) {
        case batt_IoStatus_Ok: break;
        default: {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated module C file"));
            return INT64_C(1);
        }
        }
        mi = batt_add_i64(mi, INT64_C(1));
    }
    batt_text main_c = batt_m_codegen_emit_main_source(arena, prog, plat_hdr_name, false);
    batt_IoStatus _batt_m_28 = batt_Fs_write_file(arena, fs, batt_m_strbuf_path_join(arena, out_dir, BATT_TEXT("main.c")), main_c);
    switch (_batt_m_28) {
    case batt_IoStatus_Ok: break;
    default: {
        batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated main.c"));
        return INT64_C(1);
    }
    }
    return INT64_C(0);
}

static int64_t batt_fn_run_emit(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text target, batt_text out_path) {
    (void)arena;
    if (batt_text_ends_with(target, BATT_TEXT(".bp"))) {
        return batt_fn_run_emit_bp(arena, cli, fs, target, out_path);
    }
    {
        batt_arena_mark _batt_am_2 = batt_arena_enter(arena);
        batt_m_manifest_GraphResult _batt_m_29 = batt_m_manifest_load_graph(arena, fs, target);
        switch (_batt_m_29.tag) {
        case batt_m_manifest_GraphResult_tag_Ok: break;
        case batt_m_manifest_GraphResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_29.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_2);
                return _batt_result;
            }
        }
        }
        batt_m_manifest_PackageGraph graph = _batt_m_29.data.Ok;
        {
            batt_m_manifest_PackageKind _batt_m_30 = ((graph.root).kind);
            switch (_batt_m_30.tag) {
            case batt_m_manifest_PackageKind_tag_Platform: {
                {
                    int64_t _batt_result = batt_fn_run_emit_bp(arena, cli, fs, batt_m_manifest_bp_path(arena, (graph.root)), out_path);
                    batt_arena_leave(arena, _batt_am_2);
                    return _batt_result;
                }
            }
            case batt_m_manifest_PackageKind_tag_Lib: {
                batt_Cli_eprintln(arena, cli, BATT_TEXT("error: cannot emit library package directly"));
                {
                    int64_t _batt_result = INT64_C(1);
                    batt_arena_leave(arena, _batt_am_2);
                    return _batt_result;
                }
            }
            case batt_m_manifest_PackageKind_tag_App: {
                if (batt_text_len(out_path) == INT64_C(0)) {
                    batt_Cli_eprintln(arena, cli, BATT_TEXT("usage: batt emit -o <dir> [dir|batt.toml]"));
                    {
                        int64_t _batt_result = INT64_C(2);
                        batt_arena_leave(arena, _batt_am_2);
                        return _batt_result;
                    }
                }
                batt_LoadAppResult _batt_m_31 = batt_fn_load_app_from_graph(arena, cli, fs, graph);
                switch (_batt_m_31.tag) {
                case batt_LoadAppResult_tag_Ok: break;
                default: {
                    {
                        int64_t _batt_result = INT64_C(1);
                        batt_arena_leave(arena, _batt_am_2);
                        return _batt_result;
                    }
                }
                }
                batt_LoadedApp app = _batt_m_31.data.Ok;
                {
                    int64_t _batt_result = batt_fn_emit_loaded_app(arena, cli, fs, app, out_path);
                    batt_arena_leave(arena, _batt_am_2);
                    return _batt_result;
                }
            }
            }
        }
        batt_arena_leave(arena, _batt_am_2);
    }
    return INT64_C(1);
}

static batt_mut_slice_text batt_fn_append_text_item(batt_arena *arena, batt_mut_slice_text arr, int64_t cnt, batt_text val) {
    (void)arena;
    batt_mut_slice_text cur = arr;
    if (cnt == ((int64_t)(cur).len)) {
        int64_t nc = batt_mul_i64(((int64_t)(cur).len), INT64_C(2));
        batt_mut_slice_text next = _batt_new_slice_fill_text(arena, BATT_TEXT(""), nc, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < cnt) {
            _batt_mut_slice_set_text(next, i, _batt_mut_slice_get_text(cur, i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        cur = next;
    }
    _batt_mut_slice_set_text(cur, cnt, val, __FILE__, __LINE__);
    return cur;
}

static batt_BuildOpts batt_fn_parse_build_opts(batt_arena *arena, batt_Cli *cli, int64_t start_idx, int64_t argc, bool allow_output) {
    (void)arena;
    batt_mut_slice_text rargs = _batt_new_slice_fill_text(arena, BATT_TEXT(""), INT64_C(8), __FILE__, __LINE__);
    int64_t rcnt = INT64_C(0);
    batt_text target = BATT_TEXT("");
    batt_text output = BATT_TEXT("");
    bool no_contracts = false;
    bool unchecked = false;
    int64_t i = start_idx;
    while (i < argc) {
        batt_text a = _batt_call_Cli_arg(arena, cli, i, __FILE__, __LINE__);
        if (batt_text_eq(a, BATT_TEXT("--"))) {
            int64_t j = batt_add_i64(i, INT64_C(1));
            while (j < argc) {
                rargs = batt_fn_append_text_item(arena, rargs, rcnt, _batt_call_Cli_arg(arena, cli, j, __FILE__, __LINE__));
                rcnt = batt_add_i64(rcnt, INT64_C(1));
                j = batt_add_i64(j, INT64_C(1));
            }
            break;
        }
        if ((allow_output && batt_text_eq(a, BATT_TEXT("-o"))) && (batt_add_i64(i, INT64_C(1)) < argc)) {
            output = _batt_call_Cli_arg(arena, cli, batt_add_i64(i, INT64_C(1)), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(2));
        } else if (batt_text_eq(a, BATT_TEXT("--no-contracts"))) {
            no_contracts = true;
            i = batt_add_i64(i, INT64_C(1));
        } else if (batt_text_eq(a, BATT_TEXT("--unchecked"))) {
            unchecked = true;
            i = batt_add_i64(i, INT64_C(1));
        } else if (batt_text_len(target) == INT64_C(0)) {
            target = a;
            i = batt_add_i64(i, INT64_C(1));
        } else {
            rargs = batt_fn_append_text_item(arena, rargs, rcnt, a);
            rcnt = batt_add_i64(rcnt, INT64_C(1));
            i = batt_add_i64(i, INT64_C(1));
        }
    }
    return ((batt_BuildOpts){ .target = target, .output = output, .no_contracts = no_contracts, .unchecked = unchecked, .run_args = _batt_as_ro_slice_text(_batt_mut_slice_sub_text(rargs, INT64_C(0), true, rcnt, __FILE__, __LINE__)) });
}

static batt_HashState batt_fn_make_hash(batt_arena *arena) {
    (void)arena;
    return ((batt_HashState){ .h1 = INT64_C(5381), .h2 = INT64_C(7919), .total_len = INT64_C(0) });
}

static void batt_HashState_update_text(batt_arena *arena, batt_HashState *self, batt_text s) {
    (void)arena;
    (void)self;
    int64_t n = batt_text_len(s);
    int64_t a = (self->h1);
    int64_t b = (self->h2);
    int64_t i = INT64_C(0);
    while (i < n) {
        int64_t v = batt_u8_to_i64(batt_text_byte(s, i));
        a = batt_mod_i64((batt_add_i64(batt_mul_i64(a, INT64_C(131)), v)), INT64_C(2147483647));
        b = batt_mod_i64((batt_add_i64(batt_mul_i64(b, INT64_C(137)), v)), INT64_C(2147483629));
        i = batt_add_i64(i, INT64_C(1));
    }
    a = batt_mod_i64((batt_add_i64(batt_mul_i64(a, INT64_C(131)), INT64_C(257))), INT64_C(2147483647));
    b = batt_mod_i64((batt_add_i64(batt_mul_i64(b, INT64_C(137)), INT64_C(263))), INT64_C(2147483629));
    self->h1 = a;
    self->h2 = b;
    self->total_len = batt_add_i64((self->total_len), n);
}

static batt_text batt_HashState_to_key(batt_arena *arena, const batt_HashState *self) {
    (void)arena;
    (void)self;
    batt_m_strbuf_StrBuf b = _batt_call_fn_batt_m_strbuf_with_cap(arena, INT64_C(40), __FILE__, __LINE__);
    batt_m_strbuf_StrBuf_push_i64(arena, &(b), (self->h1));
    batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)95));
    batt_m_strbuf_StrBuf_push_i64(arena, &(b), (self->h2));
    batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)95));
    batt_m_strbuf_StrBuf_push_i64(arena, &(b), (self->total_len));
    return batt_m_strbuf_StrBuf_to_text(arena, &(b));
}

static batt_text batt_fn_resolve_cache_dir(batt_arena *arena, batt_Fs *fs, batt_Env *env) {
    (void)arena;
    batt_text dir = BATT_TEXT("");
    {
        batt_EnvResult _batt_m_32 = batt_Env_get(arena, env, BATT_TEXT("BATT_CACHE_DIR"));
        switch (_batt_m_32.tag) {
        case batt_EnvResult_tag_Found: {
            batt_text v = _batt_m_32.data.Found;
            if (batt_text_len(v) > INT64_C(0)) {
                dir = v;
            }
            break;
        }
        case batt_EnvResult_tag_NotFound: {
            break;
        }
        }
    }
    if (batt_text_len(dir) == INT64_C(0)) {
        batt_text tmp = BATT_TEXT("/tmp");
        {
            batt_EnvResult _batt_m_33 = batt_Env_get(arena, env, BATT_TEXT("TMPDIR"));
            switch (_batt_m_33.tag) {
            case batt_EnvResult_tag_Found: {
                batt_text v = _batt_m_33.data.Found;
                if (batt_text_len(v) > INT64_C(0)) {
                    tmp = v;
                }
                break;
            }
            case batt_EnvResult_tag_NotFound: {
                break;
            }
            }
        }
        dir = batt_m_strbuf_path_join(arena, tmp, BATT_TEXT("batt_cache"));
    }
    batt_Fs_mkdir_all(arena, fs, dir);
    return dir;
}

static batt_text batt_fn_compile_unit_cached(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_text cache_dir, batt_text tmp_dir, batt_text unit_name, batt_text c_code, batt_text existing_c_path, batt_HashState base_hash, batt_BuildOpts opts, batt_slice_text cflags) {
    (void)arena;
    batt_HashState h = base_hash;
    batt_HashState_update_text(arena, &(h), c_code);
    batt_text obj_path = batt_m_strbuf_path_join(arena, cache_dir, batt_text_join(arena, (const batt_text[]){ batt_HashState_to_key(arena, &(h)), BATT_TEXT(".o") }, 2));
    {
        batt_PathKind _batt_m_34 = batt_Fs_stat(arena, fs, obj_path);
        switch (_batt_m_34) {
        case batt_PathKind_File: {
            return obj_path;
        }
        case batt_PathKind_Missing:
        case batt_PathKind_Dir:
        case batt_PathKind_Other: {
            break;
        }
        }
    }
    batt_text c_path = existing_c_path;
    if (batt_text_len(c_path) == INT64_C(0)) {
        c_path = batt_m_strbuf_path_join(arena, tmp_dir, batt_text_join(arena, (const batt_text[]){ unit_name, BATT_TEXT(".c") }, 2));
        {
            batt_IoStatus _batt_m_35 = batt_Fs_write_file(arena, fs, c_path, c_code);
            switch (_batt_m_35) {
            case batt_IoStatus_Ok: {
                break;
            }
            case batt_IoStatus_Err: {
                batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated C unit"));
                return BATT_TEXT("");
            }
            }
        }
    }
    batt_mut_slice_text argv = _batt_new_slice_fill_text(arena, BATT_TEXT(""), INT64_C(16), __FILE__, __LINE__);
    int64_t ac = INT64_C(0);
    argv = batt_fn_append_text_item(arena, argv, ac, BATT_TEXT("clang"));
    ac = batt_add_i64(ac, INT64_C(1));
    argv = batt_fn_append_text_item(arena, argv, ac, BATT_TEXT("-std=c23"));
    ac = batt_add_i64(ac, INT64_C(1));
    argv = batt_fn_append_text_item(arena, argv, ac, BATT_TEXT("-c"));
    ac = batt_add_i64(ac, INT64_C(1));
    argv = batt_fn_append_text_item(arena, argv, ac, BATT_TEXT("-I"));
    ac = batt_add_i64(ac, INT64_C(1));
    argv = batt_fn_append_text_item(arena, argv, ac, tmp_dir);
    ac = batt_add_i64(ac, INT64_C(1));
    if (opts.no_contracts) {
        argv = batt_fn_append_text_item(arena, argv, ac, BATT_TEXT("-DBATT_NO_CONTRACTS"));
        ac = batt_add_i64(ac, INT64_C(1));
    }
    if (opts.unchecked) {
        argv = batt_fn_append_text_item(arena, argv, ac, BATT_TEXT("-DBATT_UNCHECKED"));
        ac = batt_add_i64(ac, INT64_C(1));
    }
    int64_t ci = INT64_C(0);
    while (ci < ((int64_t)(cflags).len)) {
        argv = batt_fn_append_text_item(arena, argv, ac, _batt_slice_get_text(cflags, ci, __FILE__, __LINE__));
        ac = batt_add_i64(ac, INT64_C(1));
        ci = batt_add_i64(ci, INT64_C(1));
    }
    argv = batt_fn_append_text_item(arena, argv, ac, c_path);
    ac = batt_add_i64(ac, INT64_C(1));
    argv = batt_fn_append_text_item(arena, argv, ac, BATT_TEXT("-o"));
    ac = batt_add_i64(ac, INT64_C(1));
    argv = batt_fn_append_text_item(arena, argv, ac, obj_path);
    ac = batt_add_i64(ac, INT64_C(1));
    batt_ProcOutput res = _batt_call_Proc_exec(arena, proc, _batt_as_ro_slice_text(_batt_mut_slice_sub_text(argv, INT64_C(0), true, ac, __FILE__, __LINE__)), __FILE__, __LINE__);
    if ((res.exit_code) != INT64_C(0)) {
        if (batt_text_len((res.err)) > INT64_C(0)) {
            batt_Cli_eprint(arena, cli, (res.err));
        } else {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("error: clang compilation failed"));
        }
        return BATT_TEXT("");
    }
    return obj_path;
}

static void batt_fn_mark_mod_by_canon(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_slice_m_loader_Module raw_mods, batt_text canon, batt_mut_slice_bool used) {
    (void)arena;
    if (batt_text_len(canon) == INT64_C(0)) {
        return;
    }
    {
        batt_slice_m_checker_ModuleInfo _batt_it_36 = (prog.modules);
        for (size_t _batt_i_36 = 0; _batt_i_36 < _batt_it_36.len; _batt_i_36++) {
            int64_t j = (int64_t)_batt_i_36;
            batt_m_checker_ModuleInfo m = _batt_it_36.ptr[_batt_i_36];
            if (batt_text_eq((m.name), canon)) {
                if (!(_batt_mut_slice_get_bool(used, j, __FILE__, __LINE__))) {
                    _batt_mut_slice_set_bool(used, j, true, __FILE__, __LINE__);
                    {
                        batt_slice_m_loader_TypeParamBind _batt_it_37 = ((m.mod_ast).type_binds);
                        for (size_t _batt_i_37 = 0; _batt_i_37 < _batt_it_37.len; _batt_i_37++) {
                            batt_m_loader_TypeParamBind tb = _batt_it_37.ptr[_batt_i_37];
                            batt_fn_mark_mod_by_canon(arena, prog, raw_mods, (tb.target_mod), used);
                        }
                    }
                    batt_fn_mark_mod_deps(arena, prog, raw_mods, ((m.mod_ast).pkg_name), ((m.mod_ast).type_binds), (((m.mod_ast).header).uses), used);
                }
                break;
            }
        }
    }
}

static void batt_fn_mark_mod_deps(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_slice_m_loader_Module raw_mods, batt_text owner_pkg, batt_slice_m_loader_TypeParamBind owner_binds, batt_slice_m_ast_UseDecl uses, batt_mut_slice_bool used) {
    (void)arena;
    {
        batt_slice_m_ast_UseDecl _batt_it_38 = uses;
        for (size_t _batt_i_38 = 0; _batt_i_38 < _batt_it_38.len; _batt_i_38++) {
            batt_m_ast_UseDecl u = _batt_it_38.ptr[_batt_i_38];
            batt_text canon = batt_m_loader_resolve_use_canon(arena, raw_mods, owner_pkg, uses, owner_binds, u);
            batt_fn_mark_mod_by_canon(arena, prog, raw_mods, canon, used);
        }
    }
}

static int64_t batt_fn_compile_to_binary(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_Env *env, batt_BuildOpts opts, batt_text out_path_in, batt_text tmp_dir) {
    (void)arena;
    batt_m_manifest_GraphResult _batt_m_39 = batt_m_manifest_load_graph(arena, fs, (opts.target));
    switch (_batt_m_39.tag) {
    case batt_m_manifest_GraphResult_tag_Ok: break;
    case batt_m_manifest_GraphResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_39.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
    }
    }
    batt_m_manifest_PackageGraph graph = _batt_m_39.data.Ok;
    batt_LoadAppResult _batt_m_40 = batt_fn_load_app_from_graph(arena, cli, fs, graph);
    switch (_batt_m_40.tag) {
    case batt_LoadAppResult_tag_Ok: break;
    default: {
        return INT64_C(1);
    }
    }
    batt_LoadedApp app = _batt_m_40.data.Ok;
    batt_text out_path = out_path_in;
    if (batt_text_len(out_path) == INT64_C(0)) {
        out_path = (((app.graph).root).name);
    }
    batt_m_checker_CheckResult _batt_m_41 = batt_m_checker_check_program(arena, (app.pf), (app.mods), (app.sf), (app.embeds));
    switch (_batt_m_41.tag) {
    case batt_m_checker_CheckResult_tag_Ok: break;
    case batt_m_checker_CheckResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_41.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
    }
    }
    batt_m_checker_CheckedProgram prog = _batt_m_41.data.Ok;
    if (batt_fn_write_embed_assets(arena, cli, fs, tmp_dir, (app.embeds)) != INT64_C(0)) {
        return INT64_C(1);
    }
    batt_m_manifest_Manifest m = ((app.graph).plat);
    batt_text hdr_name = batt_text_join(arena, (const batt_text[]){ (m.name), BATT_TEXT(".h") }, 2);
    batt_text plat_hdr_name = BATT_TEXT("_batt_plat.h");
    batt_text hdr_path = batt_m_strbuf_path_join(arena, tmp_dir, hdr_name);
    batt_text plat_hdr_path = batt_m_strbuf_path_join(arena, tmp_dir, plat_hdr_name);
    batt_text hdr_code = batt_m_codegen_emit_header(arena, (app.pf), true);
    batt_text plat_hdr_code = batt_m_codegen_emit_platform_header(arena, prog, hdr_name, true);
    batt_IoStatus _batt_m_42 = batt_Fs_write_file(arena, fs, hdr_path, hdr_code);
    switch (_batt_m_42) {
    case batt_IoStatus_Ok: break;
    default: {
        batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated header"));
        return INT64_C(1);
    }
    }
    batt_IoStatus _batt_m_43 = batt_Fs_write_file(arena, fs, plat_hdr_path, plat_hdr_code);
    switch (_batt_m_43) {
    case batt_IoStatus_Ok: break;
    default: {
        batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write platform header"));
        return INT64_C(1);
    }
    }
    batt_mut_slice_text mod_hdr_codes = _batt_new_slice_fill_text(arena, BATT_TEXT(""), ((int64_t)((prog.modules)).len), __FILE__, __LINE__);
    int64_t mhi = INT64_C(0);
    while (mhi < ((int64_t)((prog.modules)).len)) {
        batt_text mh_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), (_batt_slice_get_m_checker_ModuleInfo((prog.modules), mhi, __FILE__, __LINE__).name), BATT_TEXT(".h") }, 3);
        batt_text mh_code = batt_m_codegen_emit_module_header(arena, prog, plat_hdr_name, mhi, true);
        _batt_mut_slice_set_text(mod_hdr_codes, mhi, mh_code, __FILE__, __LINE__);
        batt_IoStatus _batt_m_44 = batt_Fs_write_file(arena, fs, batt_m_strbuf_path_join(arena, tmp_dir, mh_name), mh_code);
        switch (_batt_m_44) {
        case batt_IoStatus_Ok: break;
        default: {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write module header"));
            return INT64_C(1);
        }
        }
        mhi = batt_add_i64(mhi, INT64_C(1));
    }
    batt_text osn = batt_Env_os_name(arena, env);
    batt_m_manifest_FlagsResult _batt_m_45 = batt_m_manifest_resolve_graph_build_flags(arena, proc, (app.graph), osn);
    switch (_batt_m_45.tag) {
    case batt_m_manifest_FlagsResult_tag_Ok: break;
    case batt_m_manifest_FlagsResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_45.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
    }
    }
    batt_m_manifest_ResolvedFlags flags = _batt_m_45.data.Ok;
    batt_text cache_dir = batt_fn_resolve_cache_dir(arena, fs, env);
    batt_HashState hdr_hash = batt_fn_make_hash(arena);
    batt_HashState_update_text(arena, &(hdr_hash), BATT_TEXT("batt_obj_v2"));
    batt_HashState_update_text(arena, &(hdr_hash), osn);
    if (opts.no_contracts) {
        batt_HashState_update_text(arena, &(hdr_hash), BATT_TEXT("NC"));
    }
    if (opts.unchecked) {
        batt_HashState_update_text(arena, &(hdr_hash), BATT_TEXT("UC"));
    }
    int64_t cfi = INT64_C(0);
    while (cfi < ((int64_t)((flags.cflags)).len)) {
        batt_HashState_update_text(arena, &(hdr_hash), _batt_slice_get_text((flags.cflags), cfi, __FILE__, __LINE__));
        cfi = batt_add_i64(cfi, INT64_C(1));
    }
    batt_HashState_update_text(arena, &(hdr_hash), hdr_code);
    batt_HashState plat_base_hash = hdr_hash;
    batt_HashState_update_text(arena, &(plat_base_hash), plat_hdr_code);
    int64_t ehi = INT64_C(0);
    while (ehi < ((int64_t)((app.embeds)).len)) {
        batt_HashState_update_text(arena, &(plat_base_hash), (_batt_slice_get_m_loader_EmbedAsset((app.embeds), ehi, __FILE__, __LINE__).bundle_name));
        batt_HashState_update_text(arena, &(plat_base_hash), (_batt_slice_get_m_loader_EmbedAsset((app.embeds), ehi, __FILE__, __LINE__).content));
        ehi = batt_add_i64(ehi, INT64_C(1));
    }
    batt_mut_slice_text objs = _batt_new_slice_fill_text(arena, BATT_TEXT(""), INT64_C(16), __FILE__, __LINE__);
    int64_t obj_cnt = INT64_C(0);
    int64_t mi = INT64_C(0);
    while (mi < ((int64_t)((prog.modules)).len)) {
        batt_mut_slice_bool used = _batt_new_slice_fill_bool(arena, false, ((int64_t)((prog.modules)).len), __FILE__, __LINE__);
        _batt_mut_slice_set_bool(used, mi, true, __FILE__, __LINE__);
        batt_text owner_pkg = ((_batt_slice_get_m_checker_ModuleInfo((prog.modules), mi, __FILE__, __LINE__).mod_ast).pkg_name);
        batt_slice_m_loader_TypeParamBind owner_binds = ((_batt_slice_get_m_checker_ModuleInfo((prog.modules), mi, __FILE__, __LINE__).mod_ast).type_binds);
        {
            batt_slice_m_loader_TypeParamBind _batt_it_46 = owner_binds;
            for (size_t _batt_i_46 = 0; _batt_i_46 < _batt_it_46.len; _batt_i_46++) {
                batt_m_loader_TypeParamBind tb = _batt_it_46.ptr[_batt_i_46];
                batt_fn_mark_mod_by_canon(arena, prog, (app.mods), (tb.target_mod), used);
            }
        }
        batt_fn_mark_mod_deps(arena, prog, (app.mods), owner_pkg, owner_binds, (((_batt_slice_get_m_checker_ModuleInfo((prog.modules), mi, __FILE__, __LINE__).mod_ast).header).uses), used);
        {
            batt_slice_m_ast_SourceFile _batt_it_47 = ((_batt_slice_get_m_checker_ModuleInfo((prog.modules), mi, __FILE__, __LINE__).mod_ast).files);
            for (size_t _batt_i_47 = 0; _batt_i_47 < _batt_it_47.len; _batt_i_47++) {
                batt_m_ast_SourceFile sf = _batt_it_47.ptr[_batt_i_47];
                batt_fn_mark_mod_deps(arena, prog, (app.mods), owner_pkg, owner_binds, (sf.uses), used);
            }
        }
        batt_HashState mod_hash = plat_base_hash;
        int64_t di = INT64_C(0);
        while (di < ((int64_t)((prog.modules)).len)) {
            if (_batt_mut_slice_get_bool(used, di, __FILE__, __LINE__)) {
                batt_HashState_update_text(arena, &(mod_hash), _batt_mut_slice_get_text(mod_hdr_codes, di, __FILE__, __LINE__));
            }
            di = batt_add_i64(di, INT64_C(1));
        }
        batt_text mod_c = batt_m_codegen_emit_module_source(arena, prog, plat_hdr_name, mi, true);
        batt_text unit_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), (_batt_slice_get_m_checker_ModuleInfo((prog.modules), mi, __FILE__, __LINE__).name) }, 2);
        batt_text obj = batt_fn_compile_unit_cached(arena, cli, fs, proc, cache_dir, tmp_dir, unit_name, mod_c, BATT_TEXT(""), mod_hash, opts, (flags.cflags));
        if (batt_text_len(obj) == INT64_C(0)) {
            return INT64_C(1);
        }
        objs = batt_fn_append_text_item(arena, objs, obj_cnt, obj);
        obj_cnt = batt_add_i64(obj_cnt, INT64_C(1));
        mi = batt_add_i64(mi, INT64_C(1));
    }
    batt_mut_slice_bool main_used = _batt_new_slice_fill_bool(arena, false, ((int64_t)((prog.modules)).len), __FILE__, __LINE__);
    batt_slice_m_loader_TypeParamBind empty_binds = ((batt_slice_m_loader_TypeParamBind){ .ptr = NULL, .len = 0 });
    batt_fn_mark_mod_deps(arena, prog, (app.mods), BATT_TEXT(""), empty_binds, ((prog.source_file).uses), main_used);
    batt_HashState main_hash = plat_base_hash;
    int64_t mdi = INT64_C(0);
    while (mdi < ((int64_t)((prog.modules)).len)) {
        if (_batt_mut_slice_get_bool(main_used, mdi, __FILE__, __LINE__)) {
            batt_HashState_update_text(arena, &(main_hash), _batt_mut_slice_get_text(mod_hdr_codes, mdi, __FILE__, __LINE__));
        }
        mdi = batt_add_i64(mdi, INT64_C(1));
    }
    batt_text main_c = batt_m_codegen_emit_main_source(arena, prog, plat_hdr_name, true);
    batt_text main_obj = batt_fn_compile_unit_cached(arena, cli, fs, proc, cache_dir, tmp_dir, BATT_TEXT("main"), main_c, BATT_TEXT(""), main_hash, opts, (flags.cflags));
    if (batt_text_len(main_obj) == INT64_C(0)) {
        return INT64_C(1);
    }
    objs = batt_fn_append_text_item(arena, objs, obj_cnt, main_obj);
    obj_cnt = batt_add_i64(obj_cnt, INT64_C(1));
    batt_slice_text impls = batt_m_manifest_impl_paths(arena, m);
    int64_t ii = INT64_C(0);
    while (ii < ((int64_t)(impls).len)) {
        batt_text impl_p = _batt_slice_get_text(impls, ii, __FILE__, __LINE__);
        batt_ReadResult _batt_m_48 = batt_Fs_read_file(arena, fs, impl_p);
        switch (_batt_m_48.tag) {
        case batt_ReadResult_tag_Ok: break;
        case batt_ReadResult_tag_NotFound: {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("error: platform impl C file not found"));
            return INT64_C(1);
        }
        case batt_ReadResult_tag_IoError: {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to read platform impl C file"));
            return INT64_C(1);
        }
        }
        batt_text impl_src = _batt_m_48.data.Ok;
        batt_text impl_obj = batt_fn_compile_unit_cached(arena, cli, fs, proc, cache_dir, tmp_dir, BATT_TEXT("impl"), impl_src, impl_p, hdr_hash, opts, (flags.cflags));
        if (batt_text_len(impl_obj) == INT64_C(0)) {
            return INT64_C(1);
        }
        objs = batt_fn_append_text_item(arena, objs, obj_cnt, impl_obj);
        obj_cnt = batt_add_i64(obj_cnt, INT64_C(1));
        ii = batt_add_i64(ii, INT64_C(1));
    }
    batt_mut_slice_text argv = _batt_new_slice_fill_text(arena, BATT_TEXT(""), INT64_C(16), __FILE__, __LINE__);
    int64_t ac = INT64_C(0);
    argv = batt_fn_append_text_item(arena, argv, ac, BATT_TEXT("clang"));
    ac = batt_add_i64(ac, INT64_C(1));
    int64_t oi = INT64_C(0);
    while (oi < obj_cnt) {
        argv = batt_fn_append_text_item(arena, argv, ac, _batt_mut_slice_get_text(objs, oi, __FILE__, __LINE__));
        ac = batt_add_i64(ac, INT64_C(1));
        oi = batt_add_i64(oi, INT64_C(1));
    }
    int64_t li = INT64_C(0);
    while (li < ((int64_t)((flags.ldflags)).len)) {
        argv = batt_fn_append_text_item(arena, argv, ac, _batt_slice_get_text((flags.ldflags), li, __FILE__, __LINE__));
        ac = batt_add_i64(ac, INT64_C(1));
        li = batt_add_i64(li, INT64_C(1));
    }
    argv = batt_fn_append_text_item(arena, argv, ac, BATT_TEXT("-o"));
    ac = batt_add_i64(ac, INT64_C(1));
    argv = batt_fn_append_text_item(arena, argv, ac, out_path);
    ac = batt_add_i64(ac, INT64_C(1));
    batt_ProcOutput res = _batt_call_Proc_exec(arena, proc, _batt_as_ro_slice_text(_batt_mut_slice_sub_text(argv, INT64_C(0), true, ac, __FILE__, __LINE__)), __FILE__, __LINE__);
    if ((res.exit_code) != INT64_C(0)) {
        if (batt_text_len((res.err)) > INT64_C(0)) {
            batt_Cli_eprint(arena, cli, (res.err));
        } else {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("error: clang link failed"));
        }
        return INT64_C(1);
    }
    return INT64_C(0);
}

static int64_t batt_fn_run_build(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_Env *env, batt_BuildOpts opts) {
    (void)arena;
    {
        batt_arena_mark _batt_am_3 = batt_arena_enter(arena);
        batt_PathResult _batt_m_49 = batt_Fs_mkdir_temp(arena, fs, BATT_TEXT("batt_build_"));
        switch (_batt_m_49.tag) {
        case batt_PathResult_tag_Ok: break;
        default: {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to create temporary directory"));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_3);
                return _batt_result;
            }
        }
        }
        batt_text tmp_dir = _batt_m_49.data.Ok;
        int64_t code = batt_fn_compile_to_binary(arena, cli, fs, proc, env, opts, (opts.output), tmp_dir);
        batt_Fs_remove_all(arena, fs, tmp_dir);
        {
            int64_t _batt_result = code;
            batt_arena_leave(arena, _batt_am_3);
            return _batt_result;
        }
    }
    return INT64_C(1);
}

static int64_t batt_fn_run_exec(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_Env *env, batt_BuildOpts opts) {
    (void)arena;
    {
        batt_arena_mark _batt_am_4 = batt_arena_enter(arena);
        batt_PathResult _batt_m_50 = batt_Fs_mkdir_temp(arena, fs, BATT_TEXT("batt_run_"));
        switch (_batt_m_50.tag) {
        case batt_PathResult_tag_Ok: break;
        default: {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to create temporary directory"));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_4);
                return _batt_result;
            }
        }
        }
        batt_text tmp_dir = _batt_m_50.data.Ok;
        batt_text bin_path = batt_m_strbuf_path_join(arena, tmp_dir, BATT_TEXT("app"));
        int64_t code = batt_fn_compile_to_binary(arena, cli, fs, proc, env, opts, bin_path, tmp_dir);
        if (code != INT64_C(0)) {
            batt_Fs_remove_all(arena, fs, tmp_dir);
            {
                int64_t _batt_result = code;
                batt_arena_leave(arena, _batt_am_4);
                return _batt_result;
            }
        }
        batt_mut_slice_text argv = _batt_new_slice_fill_text(arena, BATT_TEXT(""), batt_add_i64(((int64_t)((opts.run_args)).len), INT64_C(1)), __FILE__, __LINE__);
        _batt_mut_slice_set_text(argv, INT64_C(0), bin_path, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < ((int64_t)((opts.run_args)).len)) {
            _batt_mut_slice_set_text(argv, batt_add_i64(i, INT64_C(1)), _batt_slice_get_text((opts.run_args), i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        int64_t run_code = _batt_call_Proc_run_passthrough(arena, proc, _batt_as_ro_slice_text(_batt_mut_slice_sub_text(argv, INT64_C(0), true, batt_add_i64(((int64_t)((opts.run_args)).len), INT64_C(1)), __FILE__, __LINE__)), __FILE__, __LINE__);
        batt_Fs_remove_all(arena, fs, tmp_dir);
        {
            int64_t _batt_result = run_code;
            batt_arena_leave(arena, _batt_am_4);
            return _batt_result;
        }
    }
    return INT64_C(1);
}

int64_t batt_app_main(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_Env *env) {
    (void)arena;
    int64_t argc = _batt_call_Cli_arg_count(arena, cli, __FILE__, __LINE__);
    if (argc == INT64_C(0)) {
        batt_fn_print_usage(arena, cli);
        return INT64_C(2);
    }
    batt_text cmd = _batt_call_Cli_arg(arena, cli, INT64_C(0), __FILE__, __LINE__);
    if ((batt_text_eq(cmd, BATT_TEXT("version")) || batt_text_eq(cmd, BATT_TEXT("--version"))) || batt_text_eq(cmd, BATT_TEXT("-v"))) {
        batt_Cli_println(arena, cli, BATT_TEXT("batt 0.3.0-dev"));
        return INT64_C(0);
    }
    if ((batt_text_eq(cmd, BATT_TEXT("help")) || batt_text_eq(cmd, BATT_TEXT("--help"))) || batt_text_eq(cmd, BATT_TEXT("-h"))) {
        batt_fn_print_usage(arena, cli);
        return INT64_C(0);
    }
    if (batt_text_eq(cmd, BATT_TEXT("dump-toml"))) {
        if (argc < INT64_C(2)) {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("usage: batt dump-toml <file.toml>"));
            return INT64_C(2);
        }
        return batt_fn_inspect_toml(arena, cli, fs, _batt_call_Cli_arg(arena, cli, INT64_C(1), __FILE__, __LINE__));
    }
    if (batt_text_eq(cmd, BATT_TEXT("parse"))) {
        if (argc < INT64_C(2)) {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("usage: batt parse <file.bt|file.bh|file.bp>"));
            return INT64_C(2);
        }
        return batt_fn_inspect_parse(arena, cli, fs, _batt_call_Cli_arg(arena, cli, INT64_C(1), __FILE__, __LINE__));
    }
    if (batt_text_eq(cmd, BATT_TEXT("load"))) {
        batt_text target = BATT_TEXT(".");
        if (argc >= INT64_C(2)) {
            target = _batt_call_Cli_arg(arena, cli, INT64_C(1), __FILE__, __LINE__);
        }
        return batt_fn_inspect_load(arena, cli, fs, target);
    }
    if (batt_text_eq(cmd, BATT_TEXT("check"))) {
        batt_text target = BATT_TEXT(".");
        if (argc >= INT64_C(2)) {
            target = _batt_call_Cli_arg(arena, cli, INT64_C(1), __FILE__, __LINE__);
        }
        return batt_fn_run_check(arena, cli, fs, target);
    }
    if (batt_text_eq(cmd, BATT_TEXT("emit"))) {
        batt_text out_path = BATT_TEXT("");
        batt_text target = BATT_TEXT("");
        int64_t i = INT64_C(1);
        while (i < argc) {
            batt_text a = _batt_call_Cli_arg(arena, cli, i, __FILE__, __LINE__);
            if (batt_text_eq(a, BATT_TEXT("-o")) && (batt_add_i64(i, INT64_C(1)) < argc)) {
                out_path = _batt_call_Cli_arg(arena, cli, batt_add_i64(i, INT64_C(1)), __FILE__, __LINE__);
                i = batt_add_i64(i, INT64_C(2));
            } else {
                target = a;
                i = batt_add_i64(i, INT64_C(1));
            }
        }
        if (batt_text_len(target) == INT64_C(0)) {
            target = BATT_TEXT(".");
        }
        return batt_fn_run_emit(arena, cli, fs, target, out_path);
    }
    if (batt_text_eq(cmd, BATT_TEXT("build"))) {
        batt_BuildOpts opts = batt_fn_parse_build_opts(arena, cli, INT64_C(1), argc, true);
        return batt_fn_run_build(arena, cli, fs, proc, env, opts);
    }
    if (batt_text_eq(cmd, BATT_TEXT("run"))) {
        batt_BuildOpts opts = batt_fn_parse_build_opts(arena, cli, INT64_C(1), argc, false);
        return batt_fn_run_exec(arena, cli, fs, proc, env, opts);
    }
    batt_Cli_eprintln(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("error: unknown command '"), cmd, BATT_TEXT("'") }, 3));
    batt_fn_print_usage(arena, cli);
    return INT64_C(2);
}
