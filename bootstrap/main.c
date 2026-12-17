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
#include "mod_list__T_text.h"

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

static void batt_fn_print_usage([[maybe_unused]] batt_arena *arena, batt_Cli *cli) {
    batt_Cli_eprintln(arena, cli, BATT_TEXT(
        "usage: batt <command> [options] [dir|batt.toml]\n"
        "\n"
        "commands:\n"
        "  check    type-check and validate a batt package\n"
        "  build    compile a batt app package to an executable\n"
        "  run      compile and run a batt app package\n"
        "  emit     emit generated C23 sources (-o <dir>) or platform header\n"
        "  version  print batt version"
    ));
}

static int64_t batt_fn_inspect_toml([[maybe_unused]] batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text path) {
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
    {
        batt_slice_m_toml_Entry _batt_it_2 = (doc.entries);
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2.len; _batt_i_2++) {
            batt_m_toml_Entry e = _batt_it_2.ptr[_batt_i_2];
            batt_m_strbuf_StrBuf line = batt_m_strbuf_make(arena);
            if (batt_text_len((e.section)) > INT64_C(0)) {
                batt_m_strbuf_StrBuf_push_text(arena, &(line), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("["), (e.section), BATT_TEXT("] ") }, 3));
            }
            batt_m_strbuf_StrBuf_push_text(arena, &(line), batt_text_join(arena, (const batt_text[]){ (e.key), BATT_TEXT(" = ") }, 2));
            {
                batt_m_toml_Value _batt_m_3 = (e.value);
                switch (_batt_m_3.tag) {
                case batt_m_toml_Value_tag_Str: {
                    batt_text s = _batt_m_3.data.Str;
                    batt_m_strbuf_StrBuf_push_text(arena, &(line), s);
                    break;
                }
                case batt_m_toml_Value_tag_StrList: {
                    batt_slice_text items = _batt_m_3.data.StrList;
                    batt_m_strbuf_StrBuf_push_byte(arena, &(line), ((uint8_t)91));
                    {
                        batt_slice_text _batt_it_4 = items;
                        for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4.len; _batt_i_4++) {
                            int64_t j = (int64_t)_batt_i_4;
                            batt_text item = _batt_it_4.ptr[_batt_i_4];
                            if (j > INT64_C(0)) {
                                batt_m_strbuf_StrBuf_push_text(arena, &(line), BATT_TEXT(", "));
                            }
                            batt_m_strbuf_StrBuf_push_text(arena, &(line), item);
                        }
                    }
                    batt_m_strbuf_StrBuf_push_byte(arena, &(line), ((uint8_t)93));
                    break;
                }
                }
            }
            batt_Cli_println(arena, cli, batt_m_strbuf_StrBuf_to_text(arena, &(line)));
        }
    }
    return INT64_C(0);
}

static int64_t batt_fn_inspect_parse([[maybe_unused]] batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text path) {
    batt_ReadResult _batt_m_5 = batt_Fs_read_file(arena, fs, path);
    switch (_batt_m_5.tag) {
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
    batt_text content = _batt_m_5.data.Ok;
    if (batt_text_ends_with(path, BATT_TEXT(".bp"))) {
        batt_m_parser_ParsePlatformResult _batt_m_6 = batt_m_parser_parse_platform(arena, path, content);
        switch (_batt_m_6.tag) {
        case batt_m_parser_ParsePlatformResult_tag_Ok: break;
        case batt_m_parser_ParsePlatformResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_6.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            return INT64_C(1);
        }
        }
        batt_m_ast_PlatformFile pf = _batt_m_6.data.Ok;
        batt_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("platform "), path, BATT_TEXT(": "), batt_i64_to_text(arena, ((int64_t)((pf.decls)).len)), BATT_TEXT(" decls") }, 5));
        return INT64_C(0);
    }
    if (batt_text_ends_with(path, BATT_TEXT(".bh"))) {
        batt_m_parser_ParseHeaderResult _batt_m_7 = batt_m_parser_parse_header(arena, path, content);
        switch (_batt_m_7.tag) {
        case batt_m_parser_ParseHeaderResult_tag_Ok: break;
        case batt_m_parser_ParseHeaderResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_7.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            return INT64_C(1);
        }
        }
        batt_m_ast_HeaderFile hf = _batt_m_7.data.Ok;
        batt_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("header "), path, BATT_TEXT(": "), batt_i64_to_text(arena, ((int64_t)((hf.structs)).len)), BATT_TEXT(" structs, "), batt_i64_to_text(arena, ((int64_t)((hf.enums)).len)), BATT_TEXT(" enums, "), batt_i64_to_text(arena, ((int64_t)((hf.func_sigs)).len)), BATT_TEXT(" fns") }, 9));
        return INT64_C(0);
    }
    batt_m_parser_ParseSourceResult _batt_m_8 = batt_m_parser_parse_source(arena, path, content);
    switch (_batt_m_8.tag) {
    case batt_m_parser_ParseSourceResult_tag_Ok: break;
    case batt_m_parser_ParseSourceResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_8.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
    }
    }
    batt_m_ast_SourceFile sf = _batt_m_8.data.Ok;
    batt_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("source "), path, BATT_TEXT(": "), batt_i64_to_text(arena, ((int64_t)((sf.structs)).len)), BATT_TEXT(" structs, "), batt_i64_to_text(arena, ((int64_t)((sf.enums)).len)), BATT_TEXT(" enums, "), batt_i64_to_text(arena, ((int64_t)((sf.funcs)).len)), BATT_TEXT(" fns") }, 9));
    return INT64_C(0);
}

static batt_LoadAppResult batt_fn_load_app_from_graph([[maybe_unused]] batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_m_manifest_PackageGraph graph) {
    batt_m_manifest_PackageKind _batt_m_9 = ((graph.root).kind);
    switch (_batt_m_9.tag) {
    case batt_m_manifest_PackageKind_tag_App: break;
    default: {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, batt_m_diag_make_pos(arena, batt_m_strbuf_path_join(arena, ((graph.root).dir), BATT_TEXT("batt.toml")), INT64_C(0), INT64_C(0)), BATT_TEXT("expected package.kind = \"app\""))));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    }
    batt_text main_path = batt_m_manifest_entry_path(arena, (graph.root));
    batt_ReadResult _batt_m_10 = batt_Fs_read_file(arena, fs, main_path);
    switch (_batt_m_10.tag) {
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
    batt_text content = _batt_m_10.data.Ok;
    batt_m_parser_ParseSourceResult _batt_m_11 = batt_m_parser_parse_source(arena, main_path, content);
    switch (_batt_m_11.tag) {
    case batt_m_parser_ParseSourceResult_tag_Ok: break;
    case batt_m_parser_ParseSourceResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_11.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    }
    batt_m_ast_SourceFile sf = _batt_m_11.data.Ok;
    if ((batt_text_len((sf.platform_name)) > INT64_C(0)) && (!(batt_text_eq((sf.platform_name), ((graph.plat).name))))) {
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, batt_m_diag_make(arena, (sf.platform_pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("file declares platform '"), (sf.platform_name), BATT_TEXT("', expected '"), ((graph.plat).name), BATT_TEXT("' from batt.toml") }, 5))));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    batt_text bp_p = batt_m_manifest_bp_path(arena, (graph.plat));
    batt_ReadResult _batt_m_12 = batt_Fs_read_file(arena, fs, bp_p);
    switch (_batt_m_12.tag) {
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
    batt_text bp_src = _batt_m_12.data.Ok;
    batt_m_parser_ParsePlatformResult _batt_m_13 = batt_m_parser_parse_platform(arena, bp_p, bp_src);
    switch (_batt_m_13.tag) {
    case batt_m_parser_ParsePlatformResult_tag_Ok: break;
    case batt_m_parser_ParsePlatformResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_13.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    }
    batt_m_ast_PlatformFile pf = _batt_m_13.data.Ok;
    batt_m_loader_LoadResult _batt_m_14 = batt_m_loader_load(arena, fs, sf, graph);
    switch (_batt_m_14.tag) {
    case batt_m_loader_LoadResult_tag_Ok: break;
    case batt_m_loader_LoadResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_14.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    }
    batt_slice_m_loader_Module mods = _batt_m_14.data.Ok;
    batt_m_loader_EmbedResult _batt_m_15 = batt_m_loader_collect_embeds(arena, fs, sf, mods, ((graph.root).dir));
    switch (_batt_m_15.tag) {
    case batt_m_loader_EmbedResult_tag_Ok: break;
    case batt_m_loader_EmbedResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_15.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    }
    batt_slice_m_loader_EmbedAsset embeds = _batt_m_15.data.Ok;
    return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Ok, .data = { .Ok = ((batt_LoadedApp){ .graph = graph, .sf = sf, .pf = pf, .mods = mods, .embeds = embeds }) } });
}

static int64_t batt_fn_write_embed_assets([[maybe_unused]] batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text out_dir, batt_slice_m_loader_EmbedAsset embeds) {
    bool has_non_empty = false;
    {
        batt_slice_m_loader_EmbedAsset _batt_it_16 = embeds;
        for (size_t _batt_i_16 = 0; _batt_i_16 < _batt_it_16.len; _batt_i_16++) {
            batt_m_loader_EmbedAsset emb = _batt_it_16.ptr[_batt_i_16];
            if (!((emb.is_empty))) {
                has_non_empty = true;
                break;
            }
        }
    }
    if (!(has_non_empty)) {
        return INT64_C(0);
    }
    batt_text emb_dir = batt_m_strbuf_path_join(arena, out_dir, BATT_TEXT("embeds"));
    batt_Fs_mkdir_all(arena, fs, emb_dir);
    {
        batt_slice_m_loader_EmbedAsset _batt_it_17 = embeds;
        for (size_t _batt_i_17 = 0; _batt_i_17 < _batt_it_17.len; _batt_i_17++) {
            batt_m_loader_EmbedAsset emb = _batt_it_17.ptr[_batt_i_17];
            if (!((emb.is_empty))) {
                batt_text dst = batt_m_strbuf_path_join(arena, emb_dir, (emb.bundle_name));
                batt_IoStatus _batt_m_18 = batt_Fs_write_file(arena, fs, dst, (emb.content));
                switch (_batt_m_18) {
                case batt_IoStatus_Ok: break;
                default: {
                    batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write embedded asset"));
                    return INT64_C(1);
                }
                }
            }
        }
    }
    return INT64_C(0);
}

static int64_t batt_fn_inspect_load([[maybe_unused]] batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text target) {
    batt_m_manifest_GraphResult _batt_m_19 = batt_m_manifest_load_graph(arena, fs, target);
    switch (_batt_m_19.tag) {
    case batt_m_manifest_GraphResult_tag_Ok: break;
    case batt_m_manifest_GraphResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_19.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
    }
    }
    batt_m_manifest_PackageGraph graph = _batt_m_19.data.Ok;
    batt_LoadAppResult _batt_m_20 = batt_fn_load_app_from_graph(arena, cli, fs, graph);
    switch (_batt_m_20.tag) {
    case batt_LoadAppResult_tag_Ok: break;
    default: {
        return INT64_C(1);
    }
    }
    batt_LoadedApp app = _batt_m_20.data.Ok;
    batt_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("platform "), (((app.graph).plat).name), BATT_TEXT(" ("), (((app.graph).plat).version), BATT_TEXT("): "), batt_i64_to_text(arena, ((int64_t)((app.mods)).len)), BATT_TEXT(" modules") }, 7));
    {
        batt_slice_m_loader_Module _batt_it_21 = (app.mods);
        for (size_t _batt_i_21 = 0; _batt_i_21 < _batt_it_21.len; _batt_i_21++) {
            batt_m_loader_Module m = _batt_it_21.ptr[_batt_i_21];
            batt_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("  "), (m.name), BATT_TEXT(" ("), batt_i64_to_text(arena, ((int64_t)((m.files)).len)), BATT_TEXT(" files)") }, 5));
        }
    }
    return INT64_C(0);
}

static int64_t batt_fn_run_check([[maybe_unused]] batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text target) {
    {
        batt_arena_mark _batt_am_0 = batt_arena_enter(arena);
        batt_m_manifest_GraphResult _batt_m_22 = batt_m_manifest_load_graph(arena, fs, target);
        switch (_batt_m_22.tag) {
        case batt_m_manifest_GraphResult_tag_Ok: break;
        case batt_m_manifest_GraphResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_22.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_0);
                return _batt_result;
            }
        }
        }
        batt_m_manifest_PackageGraph graph = _batt_m_22.data.Ok;
        batt_LoadAppResult _batt_m_23 = batt_fn_load_app_from_graph(arena, cli, fs, graph);
        switch (_batt_m_23.tag) {
        case batt_LoadAppResult_tag_Ok: break;
        default: {
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_0);
                return _batt_result;
            }
        }
        }
        batt_LoadedApp app = _batt_m_23.data.Ok;
        batt_m_checker_CheckResult _batt_m_24 = batt_m_checker_check_program(arena, (app.pf), (app.mods), (app.sf), (app.embeds));
        switch (_batt_m_24.tag) {
        case batt_m_checker_CheckResult_tag_Ok: break;
        case batt_m_checker_CheckResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_24.data.Err;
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

static int64_t batt_fn_run_emit_bp([[maybe_unused]] batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text bp_path, batt_text out_path) {
    {
        batt_arena_mark _batt_am_1 = batt_arena_enter(arena);
        batt_ReadResult _batt_m_25 = batt_Fs_read_file(arena, fs, bp_path);
        switch (_batt_m_25.tag) {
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
        batt_text src = _batt_m_25.data.Ok;
        batt_m_parser_ParsePlatformResult _batt_m_26 = batt_m_parser_parse_platform(arena, bp_path, src);
        switch (_batt_m_26.tag) {
        case batt_m_parser_ParsePlatformResult_tag_Ok: break;
        case batt_m_parser_ParsePlatformResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_26.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_1);
                return _batt_result;
            }
        }
        }
        batt_m_ast_PlatformFile pf = _batt_m_26.data.Ok;
        batt_text hdr = batt_m_codegen_emit_header(arena, pf, false);
        if (batt_text_len(out_path) > INT64_C(0)) {
            batt_IoStatus _batt_m_27 = batt_Fs_write_file(arena, fs, out_path, hdr);
            switch (_batt_m_27) {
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

static int64_t batt_fn_emit_loaded_app([[maybe_unused]] batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_LoadedApp app, batt_text out_dir) {
    batt_m_checker_CheckResult _batt_m_28 = batt_m_checker_check_program(arena, (app.pf), (app.mods), (app.sf), (app.embeds));
    switch (_batt_m_28.tag) {
    case batt_m_checker_CheckResult_tag_Ok: break;
    case batt_m_checker_CheckResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_28.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
    }
    }
    batt_m_checker_CheckedProgram prog = _batt_m_28.data.Ok;
    batt_Fs_mkdir_all(arena, fs, out_dir);
    if (batt_fn_write_embed_assets(arena, cli, fs, out_dir, (app.embeds)) != INT64_C(0)) {
        return INT64_C(1);
    }
    batt_text hdr_name = batt_text_join(arena, (const batt_text[]){ (((app.graph).plat).name), BATT_TEXT(".h") }, 2);
    batt_text plat_hdr_name = BATT_TEXT("_batt_plat.h");
    batt_IoStatus _batt_m_29 = batt_Fs_write_file(arena, fs, batt_m_strbuf_path_join(arena, out_dir, hdr_name), batt_m_codegen_emit_header(arena, (app.pf), false));
    switch (_batt_m_29) {
    case batt_IoStatus_Ok: break;
    default: {
        batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated header"));
        return INT64_C(1);
    }
    }
    batt_IoStatus _batt_m_30 = batt_Fs_write_file(arena, fs, batt_m_strbuf_path_join(arena, out_dir, plat_hdr_name), batt_m_codegen_emit_platform_header(arena, prog, hdr_name, false));
    switch (_batt_m_30) {
    case batt_IoStatus_Ok: break;
    default: {
        batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write platform header"));
        return INT64_C(1);
    }
    }
    {
        batt_slice_m_checker_ModuleInfo _batt_it_31 = (prog.modules);
        for (size_t _batt_i_31 = 0; _batt_i_31 < _batt_it_31.len; _batt_i_31++) {
            int64_t mi = (int64_t)_batt_i_31;
            batt_m_checker_ModuleInfo pm = _batt_it_31.ptr[_batt_i_31];
            batt_text mod_h_file = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), (pm.name), BATT_TEXT(".h") }, 3);
            batt_text mod_h = batt_m_codegen_emit_module_header(arena, prog, plat_hdr_name, mi, false);
            batt_IoStatus _batt_m_32 = batt_Fs_write_file(arena, fs, batt_m_strbuf_path_join(arena, out_dir, mod_h_file), mod_h);
            switch (_batt_m_32) {
            case batt_IoStatus_Ok: break;
            default: {
                batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated module header"));
                return INT64_C(1);
            }
            }
            batt_text mod_c_file = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), (pm.name), BATT_TEXT(".c") }, 3);
            batt_text mod_c = batt_m_codegen_emit_module_source(arena, prog, plat_hdr_name, mi, false);
            batt_IoStatus _batt_m_33 = batt_Fs_write_file(arena, fs, batt_m_strbuf_path_join(arena, out_dir, mod_c_file), mod_c);
            switch (_batt_m_33) {
            case batt_IoStatus_Ok: break;
            default: {
                batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated module C file"));
                return INT64_C(1);
            }
            }
        }
    }
    batt_text main_c = batt_m_codegen_emit_main_source(arena, prog, plat_hdr_name, false);
    batt_IoStatus _batt_m_34 = batt_Fs_write_file(arena, fs, batt_m_strbuf_path_join(arena, out_dir, BATT_TEXT("main.c")), main_c);
    switch (_batt_m_34) {
    case batt_IoStatus_Ok: break;
    default: {
        batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated main.c"));
        return INT64_C(1);
    }
    }
    return INT64_C(0);
}

static int64_t batt_fn_run_emit([[maybe_unused]] batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_text target, batt_text out_path) {
    if (batt_text_ends_with(target, BATT_TEXT(".bp"))) {
        return batt_fn_run_emit_bp(arena, cli, fs, target, out_path);
    }
    {
        batt_arena_mark _batt_am_2 = batt_arena_enter(arena);
        batt_m_manifest_GraphResult _batt_m_35 = batt_m_manifest_load_graph(arena, fs, target);
        switch (_batt_m_35.tag) {
        case batt_m_manifest_GraphResult_tag_Ok: break;
        case batt_m_manifest_GraphResult_tag_Err: {
            batt_m_diag_Diag d = _batt_m_35.data.Err;
            batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_2);
                return _batt_result;
            }
        }
        }
        batt_m_manifest_PackageGraph graph = _batt_m_35.data.Ok;
        {
            batt_m_manifest_PackageKind _batt_m_36 = ((graph.root).kind);
            switch (_batt_m_36.tag) {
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
                batt_LoadAppResult _batt_m_37 = batt_fn_load_app_from_graph(arena, cli, fs, graph);
                switch (_batt_m_37.tag) {
                case batt_LoadAppResult_tag_Ok: break;
                default: {
                    {
                        int64_t _batt_result = INT64_C(1);
                        batt_arena_leave(arena, _batt_am_2);
                        return _batt_result;
                    }
                }
                }
                batt_LoadedApp app = _batt_m_37.data.Ok;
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

static batt_BuildOpts batt_fn_parse_build_opts([[maybe_unused]] batt_arena *arena, batt_Cli *cli, int64_t start_idx, int64_t argc, bool allow_output) {
    batt_m_list__T_text_List rargs = batt_m_list__T_text_make(arena, INT64_C(8), BATT_TEXT(""));
    batt_text target = BATT_TEXT("");
    batt_text output = BATT_TEXT("");
    bool no_contracts = false;
    bool unchecked = false;
    int64_t i = start_idx;
    while (i < argc) {
        batt_text a = _batt_call_Cli_arg(arena, cli, i, __FILE__, __LINE__);
        if (batt_text_eq(a, BATT_TEXT("--"))) {
            {
                int64_t _batt_e_38 = argc;
                for (int64_t j = batt_add_i64(i, INT64_C(1)); j < _batt_e_38; j++) {
                    batt_m_list__T_text_List_push(arena, &(rargs), _batt_call_Cli_arg(arena, cli, j, __FILE__, __LINE__));
                }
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
            batt_m_list__T_text_List_push(arena, &(rargs), a);
            i = batt_add_i64(i, INT64_C(1));
        }
    }
    return ((batt_BuildOpts){ .target = target, .output = output, .no_contracts = no_contracts, .unchecked = unchecked, .run_args = batt_m_list__T_text_List_slice(arena, &(rargs)) });
}

static batt_HashState batt_fn_make_hash([[maybe_unused]] batt_arena *arena) {
    return ((batt_HashState){ .h1 = INT64_C(5381), .h2 = INT64_C(7919), .total_len = INT64_C(0) });
}

static void batt_HashState_update_text([[maybe_unused]] batt_arena *arena, [[maybe_unused]] batt_HashState *self, batt_text s) {
    int64_t a = (self->h1);
    int64_t b = (self->h2);
    {
        batt_text _batt_it_39 = s;
        for (size_t _batt_i_39 = 0; _batt_i_39 < _batt_it_39.len; _batt_i_39++) {
            uint8_t ch = _batt_it_39.ptr[_batt_i_39];
            int64_t v = batt_u8_to_i64(ch);
            a = batt_mod_i64((batt_add_i64(batt_mul_i64(a, INT64_C(131)), v)), INT64_C(2147483647));
            b = batt_mod_i64((batt_add_i64(batt_mul_i64(b, INT64_C(137)), v)), INT64_C(2147483629));
        }
    }
    a = batt_mod_i64((batt_add_i64(batt_mul_i64(a, INT64_C(131)), INT64_C(257))), INT64_C(2147483647));
    b = batt_mod_i64((batt_add_i64(batt_mul_i64(b, INT64_C(137)), INT64_C(263))), INT64_C(2147483629));
    self->h1 = a;
    self->h2 = b;
    self->total_len = batt_add_i64((self->total_len), batt_text_len(s));
}

static batt_text batt_HashState_to_key([[maybe_unused]] batt_arena *arena, [[maybe_unused]] const batt_HashState *self) {
    return batt_text_join(arena, (const batt_text[]){ batt_i64_to_text(arena, (self->h1)), BATT_TEXT("_"), batt_i64_to_text(arena, (self->h2)), BATT_TEXT("_"), batt_i64_to_text(arena, (self->total_len)) }, 5);
}

static batt_text batt_fn_resolve_cache_dir([[maybe_unused]] batt_arena *arena, batt_Fs *fs, batt_Env *env) {
    batt_text dir = BATT_TEXT("");
    {
        batt_EnvResult _batt_m_40 = batt_Env_get(arena, env, BATT_TEXT("BATT_CACHE_DIR"));
        if (_batt_m_40.tag == batt_EnvResult_tag_Found) {
            batt_text v = _batt_m_40.data.Found;
            if (batt_text_len(v) > INT64_C(0)) {
                dir = v;
            }
        }
    }
    if (batt_text_len(dir) == INT64_C(0)) {
        batt_text tmp = BATT_TEXT("/tmp");
        {
            batt_EnvResult _batt_m_41 = batt_Env_get(arena, env, BATT_TEXT("TMPDIR"));
            if (_batt_m_41.tag == batt_EnvResult_tag_Found) {
                batt_text v = _batt_m_41.data.Found;
                if (batt_text_len(v) > INT64_C(0)) {
                    tmp = v;
                }
            }
        }
        dir = batt_m_strbuf_path_join(arena, tmp, BATT_TEXT("batt_cache"));
    }
    batt_Fs_mkdir_all(arena, fs, dir);
    return dir;
}

static batt_text batt_fn_compile_unit_cached([[maybe_unused]] batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_text cache_dir, batt_text tmp_dir, batt_text unit_name, batt_text c_code, batt_text existing_c_path, batt_HashState base_hash, batt_BuildOpts opts, batt_slice_text cflags) {
    batt_HashState h = base_hash;
    batt_HashState_update_text(arena, &(h), c_code);
    batt_text obj_path = batt_m_strbuf_path_join(arena, cache_dir, batt_text_join(arena, (const batt_text[]){ batt_HashState_to_key(arena, &(h)), BATT_TEXT(".o") }, 2));
    {
        batt_PathKind _batt_m_42 = batt_Fs_stat(arena, fs, obj_path);
        if (_batt_m_42 == batt_PathKind_File) {
            return obj_path;
        }
    }
    batt_text c_path = existing_c_path;
    if (batt_text_len(c_path) == INT64_C(0)) {
        c_path = batt_m_strbuf_path_join(arena, tmp_dir, batt_text_join(arena, (const batt_text[]){ unit_name, BATT_TEXT(".c") }, 2));
        batt_IoStatus _batt_m_43 = batt_Fs_write_file(arena, fs, c_path, c_code);
        switch (_batt_m_43) {
        case batt_IoStatus_Ok: break;
        default: {
            batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated C unit"));
            return BATT_TEXT("");
        }
        }
    }
    batt_m_list__T_text_List argv = batt_m_list__T_text_make(arena, INT64_C(16), BATT_TEXT(""));
    batt_m_list__T_text_List_push(arena, &(argv), BATT_TEXT("clang"));
    batt_m_list__T_text_List_push(arena, &(argv), BATT_TEXT("-std=c23"));
    batt_m_list__T_text_List_push(arena, &(argv), BATT_TEXT("-c"));
    batt_m_list__T_text_List_push(arena, &(argv), BATT_TEXT("-I"));
    batt_m_list__T_text_List_push(arena, &(argv), tmp_dir);
    if (opts.no_contracts) {
        batt_m_list__T_text_List_push(arena, &(argv), BATT_TEXT("-DBATT_NO_CONTRACTS"));
    }
    if (opts.unchecked) {
        batt_m_list__T_text_List_push(arena, &(argv), BATT_TEXT("-DBATT_UNCHECKED"));
    }
    {
        batt_slice_text _batt_it_44 = cflags;
        for (size_t _batt_i_44 = 0; _batt_i_44 < _batt_it_44.len; _batt_i_44++) {
            batt_text cf = _batt_it_44.ptr[_batt_i_44];
            batt_m_list__T_text_List_push(arena, &(argv), cf);
        }
    }
    batt_m_list__T_text_List_push(arena, &(argv), c_path);
    batt_m_list__T_text_List_push(arena, &(argv), BATT_TEXT("-o"));
    batt_m_list__T_text_List_push(arena, &(argv), obj_path);
    batt_ProcOutput res = _batt_call_Proc_exec(arena, proc, batt_m_list__T_text_List_slice(arena, &(argv)), __FILE__, __LINE__);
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

static void batt_fn_mark_mod_by_canon([[maybe_unused]] batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_slice_m_loader_Module raw_mods, batt_text canon, batt_mut_slice_bool used) {
    if (batt_text_len(canon) == INT64_C(0)) {
        return;
    }
    {
        batt_slice_m_checker_ModuleInfo _batt_it_45 = (prog.modules);
        for (size_t _batt_i_45 = 0; _batt_i_45 < _batt_it_45.len; _batt_i_45++) {
            int64_t j = (int64_t)_batt_i_45;
            batt_m_checker_ModuleInfo m = _batt_it_45.ptr[_batt_i_45];
            if (batt_text_eq((m.name), canon)) {
                if (!(_batt_mut_slice_get_bool(used, j, __FILE__, __LINE__))) {
                    _batt_mut_slice_set_bool(used, j, true, __FILE__, __LINE__);
                    {
                        batt_slice_m_loader_TypeParamBind _batt_it_46 = ((m.mod_ast).type_binds);
                        for (size_t _batt_i_46 = 0; _batt_i_46 < _batt_it_46.len; _batt_i_46++) {
                            batt_m_loader_TypeParamBind tb = _batt_it_46.ptr[_batt_i_46];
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

static void batt_fn_mark_mod_deps([[maybe_unused]] batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_slice_m_loader_Module raw_mods, batt_text owner_pkg, batt_slice_m_loader_TypeParamBind owner_binds, batt_slice_m_ast_UseDecl uses, batt_mut_slice_bool used) {
    {
        batt_slice_m_ast_UseDecl _batt_it_47 = uses;
        for (size_t _batt_i_47 = 0; _batt_i_47 < _batt_it_47.len; _batt_i_47++) {
            batt_m_ast_UseDecl u = _batt_it_47.ptr[_batt_i_47];
            batt_text canon = batt_m_loader_resolve_use_canon(arena, raw_mods, owner_pkg, uses, owner_binds, u);
            batt_fn_mark_mod_by_canon(arena, prog, raw_mods, canon, used);
        }
    }
}

static int64_t batt_fn_compile_to_binary([[maybe_unused]] batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_Env *env, batt_BuildOpts opts, batt_text out_path_in, batt_text tmp_dir) {
    batt_m_manifest_GraphResult _batt_m_48 = batt_m_manifest_load_graph(arena, fs, (opts.target));
    switch (_batt_m_48.tag) {
    case batt_m_manifest_GraphResult_tag_Ok: break;
    case batt_m_manifest_GraphResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_48.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
    }
    }
    batt_m_manifest_PackageGraph graph = _batt_m_48.data.Ok;
    batt_LoadAppResult _batt_m_49 = batt_fn_load_app_from_graph(arena, cli, fs, graph);
    switch (_batt_m_49.tag) {
    case batt_LoadAppResult_tag_Ok: break;
    default: {
        return INT64_C(1);
    }
    }
    batt_LoadedApp app = _batt_m_49.data.Ok;
    batt_text out_path = out_path_in;
    if (batt_text_len(out_path) == INT64_C(0)) {
        out_path = (((app.graph).root).name);
    }
    batt_m_checker_CheckResult _batt_m_50 = batt_m_checker_check_program(arena, (app.pf), (app.mods), (app.sf), (app.embeds));
    switch (_batt_m_50.tag) {
    case batt_m_checker_CheckResult_tag_Ok: break;
    case batt_m_checker_CheckResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_50.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
    }
    }
    batt_m_checker_CheckedProgram prog = _batt_m_50.data.Ok;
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
    batt_IoStatus _batt_m_51 = batt_Fs_write_file(arena, fs, hdr_path, hdr_code);
    switch (_batt_m_51) {
    case batt_IoStatus_Ok: break;
    default: {
        batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated header"));
        return INT64_C(1);
    }
    }
    batt_IoStatus _batt_m_52 = batt_Fs_write_file(arena, fs, plat_hdr_path, plat_hdr_code);
    switch (_batt_m_52) {
    case batt_IoStatus_Ok: break;
    default: {
        batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write platform header"));
        return INT64_C(1);
    }
    }
    batt_mut_slice_text mod_hdr_codes = _batt_new_slice_fill_text(arena, BATT_TEXT(""), ((int64_t)((prog.modules)).len), __FILE__, __LINE__);
    {
        batt_slice_m_checker_ModuleInfo _batt_it_53 = (prog.modules);
        for (size_t _batt_i_53 = 0; _batt_i_53 < _batt_it_53.len; _batt_i_53++) {
            int64_t mhi = (int64_t)_batt_i_53;
            batt_m_checker_ModuleInfo pm = _batt_it_53.ptr[_batt_i_53];
            batt_text mh_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), (pm.name), BATT_TEXT(".h") }, 3);
            batt_text mh_code = batt_m_codegen_emit_module_header(arena, prog, plat_hdr_name, mhi, true);
            _batt_mut_slice_set_text(mod_hdr_codes, mhi, mh_code, __FILE__, __LINE__);
            batt_IoStatus _batt_m_54 = batt_Fs_write_file(arena, fs, batt_m_strbuf_path_join(arena, tmp_dir, mh_name), mh_code);
            switch (_batt_m_54) {
            case batt_IoStatus_Ok: break;
            default: {
                batt_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write module header"));
                return INT64_C(1);
            }
            }
        }
    }
    batt_text osn = batt_Env_os_name(arena, env);
    batt_m_manifest_FlagsResult _batt_m_55 = batt_m_manifest_resolve_graph_build_flags(arena, proc, (app.graph), osn);
    switch (_batt_m_55.tag) {
    case batt_m_manifest_FlagsResult_tag_Ok: break;
    case batt_m_manifest_FlagsResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_55.data.Err;
        batt_Cli_eprintln(arena, cli, batt_m_diag_format(arena, d));
        return INT64_C(1);
    }
    }
    batt_m_manifest_ResolvedFlags flags = _batt_m_55.data.Ok;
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
    {
        batt_slice_text _batt_it_56 = (flags.cflags);
        for (size_t _batt_i_56 = 0; _batt_i_56 < _batt_it_56.len; _batt_i_56++) {
            batt_text cf = _batt_it_56.ptr[_batt_i_56];
            batt_HashState_update_text(arena, &(hdr_hash), cf);
        }
    }
    batt_HashState_update_text(arena, &(hdr_hash), hdr_code);
    batt_HashState plat_base_hash = hdr_hash;
    batt_HashState_update_text(arena, &(plat_base_hash), plat_hdr_code);
    {
        batt_slice_m_loader_EmbedAsset _batt_it_57 = (app.embeds);
        for (size_t _batt_i_57 = 0; _batt_i_57 < _batt_it_57.len; _batt_i_57++) {
            batt_m_loader_EmbedAsset emb = _batt_it_57.ptr[_batt_i_57];
            batt_HashState_update_text(arena, &(plat_base_hash), (emb.bundle_name));
            batt_HashState_update_text(arena, &(plat_base_hash), (emb.content));
        }
    }
    batt_m_list__T_text_List objs = batt_m_list__T_text_make(arena, INT64_C(16), BATT_TEXT(""));
    {
        batt_slice_m_checker_ModuleInfo _batt_it_58 = (prog.modules);
        for (size_t _batt_i_58 = 0; _batt_i_58 < _batt_it_58.len; _batt_i_58++) {
            int64_t mi = (int64_t)_batt_i_58;
            batt_m_checker_ModuleInfo pm = _batt_it_58.ptr[_batt_i_58];
            batt_mut_slice_bool used = _batt_new_slice_fill_bool(arena, false, ((int64_t)((prog.modules)).len), __FILE__, __LINE__);
            _batt_mut_slice_set_bool(used, mi, true, __FILE__, __LINE__);
            batt_text owner_pkg = ((pm.mod_ast).pkg_name);
            batt_slice_m_loader_TypeParamBind owner_binds = ((pm.mod_ast).type_binds);
            {
                batt_slice_m_loader_TypeParamBind _batt_it_59 = owner_binds;
                for (size_t _batt_i_59 = 0; _batt_i_59 < _batt_it_59.len; _batt_i_59++) {
                    batt_m_loader_TypeParamBind tb = _batt_it_59.ptr[_batt_i_59];
                    batt_fn_mark_mod_by_canon(arena, prog, (app.mods), (tb.target_mod), used);
                }
            }
            batt_fn_mark_mod_deps(arena, prog, (app.mods), owner_pkg, owner_binds, (((pm.mod_ast).header).uses), used);
            {
                batt_slice_m_ast_SourceFile _batt_it_60 = ((pm.mod_ast).files);
                for (size_t _batt_i_60 = 0; _batt_i_60 < _batt_it_60.len; _batt_i_60++) {
                    batt_m_ast_SourceFile sf = _batt_it_60.ptr[_batt_i_60];
                    batt_fn_mark_mod_deps(arena, prog, (app.mods), owner_pkg, owner_binds, (sf.uses), used);
                }
            }
            batt_HashState mod_hash = plat_base_hash;
            {
                batt_mut_slice_bool _batt_it_61 = used;
                for (size_t _batt_i_61 = 0; _batt_i_61 < _batt_it_61.len; _batt_i_61++) {
                    int64_t di = (int64_t)_batt_i_61;
                    bool is_used = _batt_it_61.ptr[_batt_i_61];
                    if (is_used) {
                        batt_HashState_update_text(arena, &(mod_hash), _batt_mut_slice_get_text(mod_hdr_codes, di, __FILE__, __LINE__));
                    }
                }
            }
            batt_text mod_c = batt_m_codegen_emit_module_source(arena, prog, plat_hdr_name, mi, true);
            batt_text unit_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), (pm.name) }, 2);
            batt_text obj = batt_fn_compile_unit_cached(arena, cli, fs, proc, cache_dir, tmp_dir, unit_name, mod_c, BATT_TEXT(""), mod_hash, opts, (flags.cflags));
            if (batt_text_len(obj) == INT64_C(0)) {
                return INT64_C(1);
            }
            batt_m_list__T_text_List_push(arena, &(objs), obj);
        }
    }
    batt_mut_slice_bool main_used = _batt_new_slice_fill_bool(arena, false, ((int64_t)((prog.modules)).len), __FILE__, __LINE__);
    batt_slice_m_loader_TypeParamBind empty_binds = ((batt_slice_m_loader_TypeParamBind){ .ptr = nullptr, .len = 0 });
    batt_fn_mark_mod_deps(arena, prog, (app.mods), BATT_TEXT(""), empty_binds, ((prog.source_file).uses), main_used);
    batt_HashState main_hash = plat_base_hash;
    {
        batt_mut_slice_bool _batt_it_62 = main_used;
        for (size_t _batt_i_62 = 0; _batt_i_62 < _batt_it_62.len; _batt_i_62++) {
            int64_t mdi = (int64_t)_batt_i_62;
            bool is_used = _batt_it_62.ptr[_batt_i_62];
            if (is_used) {
                batt_HashState_update_text(arena, &(main_hash), _batt_mut_slice_get_text(mod_hdr_codes, mdi, __FILE__, __LINE__));
            }
        }
    }
    batt_text main_c = batt_m_codegen_emit_main_source(arena, prog, plat_hdr_name, true);
    batt_text main_obj = batt_fn_compile_unit_cached(arena, cli, fs, proc, cache_dir, tmp_dir, BATT_TEXT("main"), main_c, BATT_TEXT(""), main_hash, opts, (flags.cflags));
    if (batt_text_len(main_obj) == INT64_C(0)) {
        return INT64_C(1);
    }
    batt_m_list__T_text_List_push(arena, &(objs), main_obj);
    {
        batt_slice_text _batt_it_63 = batt_m_manifest_impl_paths(arena, m);
        for (size_t _batt_i_63 = 0; _batt_i_63 < _batt_it_63.len; _batt_i_63++) {
            batt_text impl_p = _batt_it_63.ptr[_batt_i_63];
            batt_ReadResult _batt_m_64 = batt_Fs_read_file(arena, fs, impl_p);
            switch (_batt_m_64.tag) {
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
            batt_text impl_src = _batt_m_64.data.Ok;
            batt_text impl_obj = batt_fn_compile_unit_cached(arena, cli, fs, proc, cache_dir, tmp_dir, BATT_TEXT("impl"), impl_src, impl_p, hdr_hash, opts, (flags.cflags));
            if (batt_text_len(impl_obj) == INT64_C(0)) {
                return INT64_C(1);
            }
            batt_m_list__T_text_List_push(arena, &(objs), impl_obj);
        }
    }
    batt_m_list__T_text_List argv = batt_m_list__T_text_make(arena, INT64_C(16), BATT_TEXT(""));
    batt_m_list__T_text_List_push(arena, &(argv), BATT_TEXT("clang"));
    {
        batt_slice_text _batt_it_65 = batt_m_list__T_text_List_slice(arena, &(objs));
        for (size_t _batt_i_65 = 0; _batt_i_65 < _batt_it_65.len; _batt_i_65++) {
            batt_text obj = _batt_it_65.ptr[_batt_i_65];
            batt_m_list__T_text_List_push(arena, &(argv), obj);
        }
    }
    {
        batt_slice_text _batt_it_66 = (flags.ldflags);
        for (size_t _batt_i_66 = 0; _batt_i_66 < _batt_it_66.len; _batt_i_66++) {
            batt_text lf = _batt_it_66.ptr[_batt_i_66];
            batt_m_list__T_text_List_push(arena, &(argv), lf);
        }
    }
    batt_m_list__T_text_List_push(arena, &(argv), BATT_TEXT("-o"));
    batt_m_list__T_text_List_push(arena, &(argv), out_path);
    batt_ProcOutput res = _batt_call_Proc_exec(arena, proc, batt_m_list__T_text_List_slice(arena, &(argv)), __FILE__, __LINE__);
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

static int64_t batt_fn_run_build([[maybe_unused]] batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_Env *env, batt_BuildOpts opts) {
    {
        batt_arena_mark _batt_am_3 = batt_arena_enter(arena);
        batt_PathResult _batt_m_67 = batt_Fs_mkdir_temp(arena, fs, BATT_TEXT("batt_build_"));
        switch (_batt_m_67.tag) {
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
        batt_text tmp_dir = _batt_m_67.data.Ok;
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

static int64_t batt_fn_run_exec([[maybe_unused]] batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_Env *env, batt_BuildOpts opts) {
    {
        batt_arena_mark _batt_am_4 = batt_arena_enter(arena);
        batt_PathResult _batt_m_68 = batt_Fs_mkdir_temp(arena, fs, BATT_TEXT("batt_run_"));
        switch (_batt_m_68.tag) {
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
        batt_text tmp_dir = _batt_m_68.data.Ok;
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
        {
            batt_slice_text _batt_it_69 = (opts.run_args);
            for (size_t _batt_i_69 = 0; _batt_i_69 < _batt_it_69.len; _batt_i_69++) {
                int64_t i = (int64_t)_batt_i_69;
                batt_text arg = _batt_it_69.ptr[_batt_i_69];
                _batt_mut_slice_set_text(argv, batt_add_i64(i, INT64_C(1)), arg, __FILE__, __LINE__);
            }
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

int64_t batt_app_main([[maybe_unused]] batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_Env *env) {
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
