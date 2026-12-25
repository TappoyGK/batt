#include "_batt_plat.h"
#include "mod_cmd.h"
#include "mod_builder.h"
#include "mod_util__diag.h"
#include "mod_batt_lang__manifest.h"
#include "mod_batt_lang__checker.h"
#include "mod_project.h"
#include "mod_util__strbuf.h"
#include "mod_util__toml.h"
#include "mod_batt_lang__ast.h"
#include "mod_batt_lang__parser.h"
#include "mod_batt_lang__loader.h"
#include "mod_codegen.h"

static int64_t batt_m_cmd_fn_run_emit_effect_file(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text pkg_name, batt_text eff_path, batt_text out_path);
static int64_t batt_m_cmd_fn_run_emit_platform_pkg(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph, batt_text out_path);
static int64_t batt_m_cmd_fn_emit_loaded_app(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_m_project_LoadedApp app, batt_text out_dir);

int64_t batt_m_cmd_dump_toml(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc) {
    if (argc < INT64_C(2)) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("usage: batt dump-toml <file.toml>"));
        return INT64_C(2);
    }
    batt_text path = _batt_call_e_cli_Cli_arg(arena, cli, INT64_C(1), __FILE__, __LINE__);
    batt_fs_ReadResult _batt_m_0 = batt_fs_Fs_read_file(arena, fs, path);
    if (_batt_m_0.tag != batt_fs_ReadResult_tag_Ok) {
        if (_batt_m_0.tag == batt_fs_ReadResult_tag_NotFound) {
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("file not found"))));
            return INT64_C(1);
        }
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read file"))));
        return INT64_C(1);
    }
    batt_text content = _batt_m_0.data.Ok;
    batt_m_util__toml_ParseResult _batt_m_1 = batt_m_util__toml_parse(arena, path, content);
    if (_batt_m_1.tag != batt_m_util__toml_ParseResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_1.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_m_util__toml_Document doc = _batt_m_1.data.Ok;
    {
        batt_slice_m_util__toml_Entry _batt_it_2 = doc.entries;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_util__toml_Entry e = _batt_it_2->ptr[_batt_i_2];
            batt_m_util__strbuf_StrBuf *line = batt_m_util__strbuf_make(arena);
            if (!batt_text_is_empty(e.section)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, line, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("["), e.section, BATT_TEXT("] ") }, 3));
            }
            batt_m_util__strbuf_StrBuf_push_text(arena, line, batt_text_join(arena, (const batt_text[]){ e.key, BATT_TEXT(" = ") }, 2));
            {
                batt_m_util__toml_Value _batt_m_3 = e.value;
                switch (_batt_m_3.tag) {
                case batt_m_util__toml_Value_tag_Str: {
                    batt_text s = _batt_m_3.data.Str;
                    batt_m_util__strbuf_StrBuf_push_text(arena, line, s);
                    break;
                }
                case batt_m_util__toml_Value_tag_StrList: {
                    batt_slice_text items = _batt_m_3.data.StrList;
                    batt_m_util__strbuf_StrBuf_push_byte(arena, line, (uint8_t)91);
                    {
                        batt_slice_text _batt_it_4 = items;
                        for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                            int64_t j = (int64_t)_batt_i_4;
                            batt_text item = _batt_it_4->ptr[_batt_i_4];
                            if (j > INT64_C(0)) {
                                batt_m_util__strbuf_StrBuf_push_text(arena, line, BATT_TEXT(", "));
                            }
                            batt_m_util__strbuf_StrBuf_push_text(arena, line, item);
                        }
                    }
                    batt_m_util__strbuf_StrBuf_push_byte(arena, line, (uint8_t)93);
                    break;
                }
                }
            }
            batt_cli_Cli_println(arena, cli, batt_m_util__strbuf_StrBuf_to_text(arena, line));
        }
    }
    return INT64_C(0);
}

int64_t batt_m_cmd_parse(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc) {
    if (argc < INT64_C(2)) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("usage: batt parse <file.bt|file.bh|file.bp>"));
        return INT64_C(2);
    }
    batt_text path = _batt_call_e_cli_Cli_arg(arena, cli, INT64_C(1), __FILE__, __LINE__);
    batt_fs_ReadResult _batt_m_0 = batt_fs_Fs_read_file(arena, fs, path);
    if (_batt_m_0.tag != batt_fs_ReadResult_tag_Ok) {
        if (_batt_m_0.tag == batt_fs_ReadResult_tag_NotFound) {
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("file not found"))));
            return INT64_C(1);
        }
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read file"))));
        return INT64_C(1);
    }
    batt_text content = _batt_m_0.data.Ok;
    if (batt_text_ends_with(path, BATT_TEXT(".platform.bt"))) {
        batt_m_batt_lang__parser_ParsePlatformResult _batt_m_1 = batt_m_batt_lang__parser_parse_platform(arena, path, content);
        if (_batt_m_1.tag != batt_m_batt_lang__parser_ParsePlatformResult_tag_Ok) {
            batt_m_util__diag_Diag d = _batt_m_1.data.Err;
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
            return INT64_C(1);
        }
        batt_m_batt_lang__ast_PlatformFile pf = _batt_m_1.data.Ok;
        batt_cli_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("platform "), path, BATT_TEXT(": "), batt_i64_to_text(arena, (int64_t)pf.uses->len), BATT_TEXT(" effects, "), batt_i64_to_text(arena, (int64_t)pf.entries->len), BATT_TEXT(" entries") }, 7));
        return INT64_C(0);
    }
    if (batt_text_ends_with(path, BATT_TEXT(".effect.bt"))) {
        batt_m_batt_lang__parser_ParseEffectResult _batt_m_2 = batt_m_batt_lang__parser_parse_effect(arena, path, content);
        if (_batt_m_2.tag != batt_m_batt_lang__parser_ParseEffectResult_tag_Ok) {
            batt_m_util__diag_Diag d = _batt_m_2.data.Err;
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
            return INT64_C(1);
        }
        batt_m_batt_lang__ast_EffectFile ef = _batt_m_2.data.Ok;
        batt_cli_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("effect "), path, BATT_TEXT(": "), batt_i64_to_text(arena, (int64_t)ef.decls->len), BATT_TEXT(" decls") }, 5));
        return INT64_C(0);
    }
    if (batt_text_ends_with(path, BATT_TEXT(".h.bt")) || batt_text_ends_with(path, BATT_TEXT(".ph.bt"))) {
        batt_m_batt_lang__parser_ParseHeaderResult _batt_m_3 = batt_m_batt_lang__parser_parse_header(arena, path, content);
        if (_batt_m_3.tag != batt_m_batt_lang__parser_ParseHeaderResult_tag_Ok) {
            batt_m_util__diag_Diag d = _batt_m_3.data.Err;
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
            return INT64_C(1);
        }
        batt_m_batt_lang__ast_HeaderFile hf = _batt_m_3.data.Ok;
        batt_cli_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("header "), path, BATT_TEXT(": "), batt_i64_to_text(arena, (int64_t)hf.structs->len), BATT_TEXT(" structs, "), batt_i64_to_text(arena, (int64_t)hf.enums->len), BATT_TEXT(" enums, "), batt_i64_to_text(arena, (int64_t)hf.func_sigs->len), BATT_TEXT(" fns") }, 9));
        return INT64_C(0);
    }
    batt_m_batt_lang__parser_ParseSourceResult _batt_m_4 = batt_m_batt_lang__parser_parse_source(arena, path, content);
    if (_batt_m_4.tag != batt_m_batt_lang__parser_ParseSourceResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_4.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_m_batt_lang__ast_SourceFile sf = _batt_m_4.data.Ok;
    batt_cli_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("source "), path, BATT_TEXT(": "), batt_i64_to_text(arena, (int64_t)sf.structs->len), BATT_TEXT(" structs, "), batt_i64_to_text(arena, (int64_t)sf.enums->len), BATT_TEXT(" enums, "), batt_i64_to_text(arena, (int64_t)sf.funcs->len), BATT_TEXT(" fns") }, 9));
    return INT64_C(0);
}

int64_t batt_m_cmd_load(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc) {
    batt_text target = BATT_TEXT(".");
    if (argc >= INT64_C(2)) {
        target = _batt_call_e_cli_Cli_arg(arena, cli, INT64_C(1), __FILE__, __LINE__);
    }
    batt_m_batt_lang__manifest_GraphResult _batt_m_0 = batt_m_project_load_graph_io(arena, fs, target);
    if (_batt_m_0.tag != batt_m_batt_lang__manifest_GraphResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_0.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    const batt_m_batt_lang__manifest_PackageGraph *graph = _batt_m_0.data.Ok;
    batt_m_project_LoadAppResult _batt_m_1 = batt_m_project_load_app_from_graph(arena, cli, fs, graph);
    if (_batt_m_1.tag != batt_m_project_LoadAppResult_tag_Ok) {
        return INT64_C(1);
    }
    batt_m_project_LoadedApp app = _batt_m_1.data.Ok;
    batt_m_batt_lang__manifest_Manifest plat_m = _batt_call_fn_batt_m_batt_lang__manifest_PackageGraph_plat(arena, app.graph, __FILE__, __LINE__);
    int64_t real_cnt = INT64_C(0);
    {
        batt_slice_m_batt_lang__loader_Module _batt_it_2 = app.mods;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__loader_Module m = _batt_it_2->ptr[_batt_i_2];
            if (!m.check_only) {
                real_cnt = batt_add_i64(real_cnt, INT64_C(1));
            }
        }
    }
    batt_cli_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("platform "), plat_m.name, BATT_TEXT(" ("), plat_m.version, BATT_TEXT("): "), batt_i64_to_text(arena, real_cnt), BATT_TEXT(" modules") }, 7));
    {
        batt_slice_m_batt_lang__loader_Module _batt_it_3 = app.mods;
        for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
            batt_m_batt_lang__loader_Module m = _batt_it_3->ptr[_batt_i_3];
            if (!m.check_only) {
                batt_cli_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("  "), m.name, BATT_TEXT(" ("), batt_i64_to_text(arena, (int64_t)m.files->len), BATT_TEXT(" files)") }, 5));
            }
        }
    }
    return INT64_C(0);
}

int64_t batt_m_cmd_check(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc) {
    batt_arena_mark _batt_am = batt_arena_enter(arena);
    batt_text target = BATT_TEXT(".");
    if (argc >= INT64_C(2)) {
        target = _batt_call_e_cli_Cli_arg(arena, cli, INT64_C(1), __FILE__, __LINE__);
    }
    batt_m_batt_lang__manifest_GraphResult _batt_m_0 = batt_m_project_load_graph_io(arena, fs, target);
    if (_batt_m_0.tag != batt_m_batt_lang__manifest_GraphResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_0.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        {
            int64_t _batt_result = INT64_C(1);
            batt_arena_leave(arena, _batt_am);
            return _batt_result;
        }
    }
    const batt_m_batt_lang__manifest_PackageGraph *graph = _batt_m_0.data.Ok;
    batt_m_project_LoadAppResult _batt_m_1 = batt_m_project_load_app_from_graph(arena, cli, fs, graph);
    if (_batt_m_1.tag != batt_m_project_LoadAppResult_tag_Ok) {
        {
            int64_t _batt_result = INT64_C(1);
            batt_arena_leave(arena, _batt_am);
            return _batt_result;
        }
    }
    batt_m_project_LoadedApp app = _batt_m_1.data.Ok;
    batt_m_batt_lang__checker_CheckResult _batt_m_2 = batt_m_batt_lang__checker_check_program(arena, app.pf, app.effects, app.mods, app.sf, app.embeds);
    if (_batt_m_2.tag != batt_m_batt_lang__checker_CheckResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_2.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        {
            int64_t _batt_result = INT64_C(1);
            batt_arena_leave(arena, _batt_am);
            return _batt_result;
        }
    }
    {
        int64_t _batt_result = INT64_C(0);
        batt_arena_leave(arena, _batt_am);
        return _batt_result;
    }
}

int64_t batt_m_cmd_emit(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc) {
    batt_arena_mark _batt_am = batt_arena_enter(arena);
    batt_text out_path = BATT_TEXT("");
    batt_text target = BATT_TEXT("");
    int64_t i = INT64_C(1);
    while (i < argc) {
        batt_text a = _batt_call_e_cli_Cli_arg(arena, cli, i, __FILE__, __LINE__);
        if (batt_text_eq(a, BATT_TEXT("-o")) && (batt_add_i64(i, INT64_C(1)) < argc)) {
            out_path = _batt_call_e_cli_Cli_arg(arena, cli, batt_add_i64(i, INT64_C(1)), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(2));
        } else {
            target = a;
            i = batt_add_i64(i, INT64_C(1));
        }
    }
    if (batt_text_is_empty(target)) {
        target = BATT_TEXT(".");
    }
    if (batt_text_ends_with(target, BATT_TEXT(".effect.bt"))) {
        batt_text base = batt_m_util__strbuf_path_base(arena, target);
        batt_text pkg_name = batt_text_sub(base, INT64_C(0), true, batt_sub_i64(batt_text_len(base), INT64_C(10)));
        {
            int64_t _batt_result = batt_m_cmd_fn_run_emit_effect_file(arena, cli, fs, pkg_name, target, out_path);
            batt_arena_leave(arena, _batt_am);
            return _batt_result;
        }
    }
    batt_m_batt_lang__manifest_GraphResult _batt_m_0 = batt_m_project_load_graph_io(arena, fs, target);
    if (_batt_m_0.tag != batt_m_batt_lang__manifest_GraphResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_0.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        {
            int64_t _batt_result = INT64_C(1);
            batt_arena_leave(arena, _batt_am);
            return _batt_result;
        }
    }
    const batt_m_batt_lang__manifest_PackageGraph *graph = _batt_m_0.data.Ok;
    batt_m_batt_lang__manifest_Manifest root_m = batt_m_batt_lang__manifest_PackageGraph_root(arena, graph);
    {
        batt_m_batt_lang__manifest_PackageKind _batt_m_1 = root_m.kind;
        switch (_batt_m_1.tag) {
        case batt_m_batt_lang__manifest_PackageKind_tag_Platform: {
            {
                int64_t _batt_result = batt_m_cmd_fn_run_emit_platform_pkg(arena, cli, fs, graph, out_path);
                batt_arena_leave(arena, _batt_am);
                return _batt_result;
            }
        }
        case batt_m_batt_lang__manifest_PackageKind_tag_Effect: {
            {
                int64_t _batt_result = batt_m_cmd_fn_run_emit_effect_file(arena, cli, fs, root_m.name, batt_m_batt_lang__manifest_def_path(arena, root_m), out_path);
                batt_arena_leave(arena, _batt_am);
                return _batt_result;
            }
        }
        case batt_m_batt_lang__manifest_PackageKind_tag_Lib: {
            batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: cannot emit library package directly"));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am);
                return _batt_result;
            }
        }
        case batt_m_batt_lang__manifest_PackageKind_tag_App: {
            if (batt_text_is_empty(out_path)) {
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("usage: batt emit -o <dir> [dir|batt.toml]"));
                {
                    int64_t _batt_result = INT64_C(2);
                    batt_arena_leave(arena, _batt_am);
                    return _batt_result;
                }
            }
            batt_m_project_LoadAppResult _batt_m_2 = batt_m_project_load_app_from_graph(arena, cli, fs, graph);
            if (_batt_m_2.tag != batt_m_project_LoadAppResult_tag_Ok) {
                {
                    int64_t _batt_result = INT64_C(1);
                    batt_arena_leave(arena, _batt_am);
                    return _batt_result;
                }
            }
            batt_m_project_LoadedApp app = _batt_m_2.data.Ok;
            {
                int64_t _batt_result = batt_m_cmd_fn_emit_loaded_app(arena, cli, fs, app, out_path);
                batt_arena_leave(arena, _batt_am);
                return _batt_result;
            }
        }
        }
    }
}

int64_t batt_m_cmd_build(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, int64_t argc) {
    batt_arena_mark _batt_am = batt_arena_enter(arena);
    batt_m_builder_ParseBuildOptsResult _batt_m_0 = _batt_call_fn_batt_m_builder_parse_build_opts(arena, cli, INT64_C(1), argc, true, __FILE__, __LINE__);
    if (_batt_m_0.tag != batt_m_builder_ParseBuildOptsResult_tag_Ok) {
        batt_text msg = _batt_m_0.data.Err;
        batt_cli_Cli_eprintln(arena, cli, msg);
        {
            int64_t _batt_result = INT64_C(2);
            batt_arena_leave(arena, _batt_am);
            return _batt_result;
        }
    }
    batt_m_builder_BuildOpts opts = _batt_m_0.data.Ok;
    batt_fs_PathResult _batt_m_1 = batt_fs_Fs_mkdir_temp(arena, fs, BATT_TEXT("batt_build_"));
    if (_batt_m_1.tag != batt_fs_PathResult_tag_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to create temporary directory"));
        {
            int64_t _batt_result = INT64_C(1);
            batt_arena_leave(arena, _batt_am);
            return _batt_result;
        }
    }
    batt_text tmp_dir = _batt_m_1.data.Ok;
    int64_t code = batt_m_builder_compile_to_binary(arena, cli, fs, proc, env, opts, opts.output, tmp_dir);
    batt_m_builder_cleanup_tmp_dir(arena, cli, fs, tmp_dir);
    {
        int64_t _batt_result = code;
        batt_arena_leave(arena, _batt_am);
        return _batt_result;
    }
}

int64_t batt_m_cmd_run(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, int64_t argc) {
    batt_arena_mark _batt_am = batt_arena_enter(arena);
    batt_m_builder_ParseBuildOptsResult _batt_m_0 = _batt_call_fn_batt_m_builder_parse_build_opts(arena, cli, INT64_C(1), argc, false, __FILE__, __LINE__);
    if (_batt_m_0.tag != batt_m_builder_ParseBuildOptsResult_tag_Ok) {
        batt_text msg = _batt_m_0.data.Err;
        batt_cli_Cli_eprintln(arena, cli, msg);
        {
            int64_t _batt_result = INT64_C(2);
            batt_arena_leave(arena, _batt_am);
            return _batt_result;
        }
    }
    batt_m_builder_BuildOpts opts = _batt_m_0.data.Ok;
    batt_fs_PathResult _batt_m_1 = batt_fs_Fs_mkdir_temp(arena, fs, BATT_TEXT("batt_run_"));
    if (_batt_m_1.tag != batt_fs_PathResult_tag_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to create temporary directory"));
        {
            int64_t _batt_result = INT64_C(1);
            batt_arena_leave(arena, _batt_am);
            return _batt_result;
        }
    }
    batt_text tmp_dir = _batt_m_1.data.Ok;
    batt_text bin_path = batt_m_util__strbuf_path_join(arena, tmp_dir, BATT_TEXT("app"));
    int64_t code = batt_m_builder_compile_to_binary(arena, cli, fs, proc, env, opts, bin_path, tmp_dir);
    if (code != INT64_C(0)) {
        batt_m_builder_cleanup_tmp_dir(arena, cli, fs, tmp_dir);
        {
            int64_t _batt_result = code;
            batt_arena_leave(arena, _batt_am);
            return _batt_result;
        }
    }
    batt_mut_slice_text argv = _batt_new_slice_fill_text(arena, BATT_TEXT(""), batt_add_i64((int64_t)opts.run_args->len, INT64_C(1)), __FILE__, __LINE__);
    _batt_mut_slice_set_text(argv, INT64_C(0), bin_path, __FILE__, __LINE__);
    {
        batt_slice_text _batt_it_2 = opts.run_args;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            int64_t i = (int64_t)_batt_i_2;
            batt_text arg = _batt_it_2->ptr[_batt_i_2];
            _batt_mut_slice_set_text(argv, batt_add_i64(i, INT64_C(1)), arg, __FILE__, __LINE__);
        }
    }
    int64_t run_code = _batt_call_e_proc_Proc_run_passthrough(arena, proc, _batt_as_ro_slice_text(_batt_mut_slice_sub_text(arena, argv, INT64_C(0), true, batt_add_i64((int64_t)opts.run_args->len, INT64_C(1)), __FILE__, __LINE__)), __FILE__, __LINE__);
    batt_m_builder_cleanup_tmp_dir(arena, cli, fs, tmp_dir);
    {
        int64_t _batt_result = run_code;
        batt_arena_leave(arena, _batt_am);
        return _batt_result;
    }
}

int64_t batt_m_cmd_test_cmd(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, int64_t argc) {
    batt_arena_mark _batt_am = batt_arena_enter(arena);
    batt_m_builder_ParseBuildOptsResult _batt_m_0 = _batt_call_fn_batt_m_builder_parse_build_opts(arena, cli, INT64_C(1), argc, false, __FILE__, __LINE__);
    if (_batt_m_0.tag != batt_m_builder_ParseBuildOptsResult_tag_Ok) {
        batt_text msg = _batt_m_0.data.Err;
        batt_cli_Cli_eprintln(arena, cli, msg);
        {
            int64_t _batt_result = INT64_C(2);
            batt_arena_leave(arena, _batt_am);
            return _batt_result;
        }
    }
    batt_m_builder_BuildOpts opts = _batt_m_0.data.Ok;
    if (opts.no_contracts || opts.unchecked) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: --no-contracts and --unchecked are not supported by 'batt test'"));
        {
            int64_t _batt_result = INT64_C(2);
            batt_arena_leave(arena, _batt_am);
            return _batt_result;
        }
    }
    batt_fs_PathResult _batt_m_1 = batt_fs_Fs_mkdir_temp(arena, fs, BATT_TEXT("batt_test_"));
    if (_batt_m_1.tag != batt_fs_PathResult_tag_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to create temporary directory"));
        {
            int64_t _batt_result = INT64_C(1);
            batt_arena_leave(arena, _batt_am);
            return _batt_result;
        }
    }
    batt_text tmp_dir = _batt_m_1.data.Ok;
    batt_text bin_path = batt_m_util__strbuf_path_join(arena, tmp_dir, BATT_TEXT("test_runner"));
    {
        batt_m_builder_TestCompileResult _batt_m_2 = batt_m_builder_compile_tests_to_binary(arena, cli, fs, proc, env, opts, bin_path, tmp_dir);
        switch (_batt_m_2.tag) {
        case batt_m_builder_TestCompileResult_tag_Empty: {
            batt_m_builder_cleanup_tmp_dir(arena, cli, fs, tmp_dir);
            {
                int64_t _batt_result = INT64_C(0);
                batt_arena_leave(arena, _batt_am);
                return _batt_result;
            }
        }
        case batt_m_builder_TestCompileResult_tag_Err: {
            batt_m_builder_cleanup_tmp_dir(arena, cli, fs, tmp_dir);
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am);
                return _batt_result;
            }
        }
        case batt_m_builder_TestCompileResult_tag_Ok: {
            break;
        }
        }
    }
    batt_slice_text argv = _batt_as_ro_slice_text(_batt_new_slice_copy_text(arena, (const batt_text[]){ bin_path }, 1));
    int64_t run_code = _batt_call_e_proc_Proc_run_passthrough(arena, proc, argv, __FILE__, __LINE__);
    batt_m_builder_cleanup_tmp_dir(arena, cli, fs, tmp_dir);
    {
        int64_t _batt_result = run_code;
        batt_arena_leave(arena, _batt_am);
        return _batt_result;
    }
}

static int64_t batt_m_cmd_fn_run_emit_effect_file(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text pkg_name, batt_text eff_path, batt_text out_path) {
    batt_arena_mark _batt_am = batt_arena_enter(arena);
    batt_fs_ReadResult _batt_m_0 = batt_fs_Fs_read_file(arena, fs, eff_path);
    if (_batt_m_0.tag != batt_fs_ReadResult_tag_Ok) {
        if (_batt_m_0.tag == batt_fs_ReadResult_tag_NotFound) {
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, eff_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("file not found"))));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am);
                return _batt_result;
            }
        }
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, eff_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read file"))));
        {
            int64_t _batt_result = INT64_C(1);
            batt_arena_leave(arena, _batt_am);
            return _batt_result;
        }
    }
    batt_text src = _batt_m_0.data.Ok;
    batt_m_batt_lang__parser_ParseEffectResult _batt_m_1 = batt_m_batt_lang__parser_parse_effect(arena, eff_path, src);
    if (_batt_m_1.tag != batt_m_batt_lang__parser_ParseEffectResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_1.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        {
            int64_t _batt_result = INT64_C(1);
            batt_arena_leave(arena, _batt_am);
            return _batt_result;
        }
    }
    batt_m_batt_lang__ast_EffectFile ef = _batt_m_1.data.Ok;
    batt_m_batt_lang__loader_LoadedEffect eff = (batt_m_batt_lang__loader_LoadedEffect){ .pkg_name = pkg_name, .alias = pkg_name, .file = ef };
    batt_m_batt_lang__ast_PlatformFile no_decls = (batt_m_batt_lang__ast_PlatformFile){
        .filename = eff_path,
        .uses = _batt_as_ro_slice_m_batt_lang__ast_UseDecl(_batt_new_slice_empty_m_batt_lang__ast_UseDecl(arena)),
        .entries = _batt_as_ro_slice_m_batt_lang__ast_EntryDecl(_batt_new_slice_empty_m_batt_lang__ast_EntryDecl(arena)),
    };
    batt_m_batt_lang__checker_CheckResult _batt_m_2 = batt_m_batt_lang__checker_check_platform(arena, no_decls, _batt_as_ro_slice_m_batt_lang__loader_LoadedEffect(_batt_new_slice_copy_m_batt_lang__loader_LoadedEffect(arena, (const batt_m_batt_lang__loader_LoadedEffect[]){ eff }, 1)));
    if (_batt_m_2.tag != batt_m_batt_lang__checker_CheckResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_2.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        {
            int64_t _batt_result = INT64_C(1);
            batt_arena_leave(arena, _batt_am);
            return _batt_result;
        }
    }
    batt_m_batt_lang__checker_CheckedProgram checked = _batt_m_2.data.Ok;
    batt_m_codegen_NamedResult _batt_m_3 = batt_m_codegen_with_c_names(arena, checked);
    if (_batt_m_3.tag != batt_m_codegen_NamedResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_3.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        {
            int64_t _batt_result = INT64_C(1);
            batt_arena_leave(arena, _batt_am);
            return _batt_result;
        }
    }
    batt_m_batt_lang__checker_CheckedProgram prog = _batt_m_3.data.Ok;
    batt_text hdr = _batt_call_fn_batt_m_codegen_emit_effect_header(arena, prog, INT64_C(0), false, __FILE__, __LINE__);
    if (!batt_text_is_empty(out_path)) {
        batt_fs_IoStatus _batt_m_4 = batt_fs_Fs_write_file(arena, fs, out_path, hdr);
        if (_batt_m_4 != batt_fs_IoStatus_Ok) {
            batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated header"));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am);
                return _batt_result;
            }
        }
    } else {
        batt_cli_Cli_print(arena, cli, hdr);
    }
    {
        int64_t _batt_result = INT64_C(0);
        batt_arena_leave(arena, _batt_am);
        return _batt_result;
    }
}

static int64_t batt_m_cmd_fn_run_emit_platform_pkg(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph, batt_text out_path) {
    batt_text bp_path = batt_m_batt_lang__manifest_def_path(arena, batt_m_batt_lang__manifest_PackageGraph_root(arena, graph));
    batt_fs_ReadResult _batt_m_0 = batt_fs_Fs_read_file(arena, fs, bp_path);
    if (_batt_m_0.tag != batt_fs_ReadResult_tag_Ok) {
        if (_batt_m_0.tag == batt_fs_ReadResult_tag_NotFound) {
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, bp_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("file not found"))));
            return INT64_C(1);
        }
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, bp_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read file"))));
        return INT64_C(1);
    }
    batt_text src = _batt_m_0.data.Ok;
    batt_m_batt_lang__parser_ParsePlatformResult _batt_m_1 = batt_m_batt_lang__parser_parse_platform(arena, bp_path, src);
    if (_batt_m_1.tag != batt_m_batt_lang__parser_ParsePlatformResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_1.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_m_batt_lang__ast_PlatformFile pf = _batt_m_1.data.Ok;
    batt_m_project_LoadEffectsResult _batt_m_2 = batt_m_project_load_platform_effects(arena, cli, fs, graph, pf);
    if (_batt_m_2.tag != batt_m_project_LoadEffectsResult_tag_Ok) {
        return INT64_C(1);
    }
    batt_slice_m_batt_lang__loader_LoadedEffect effects = _batt_m_2.data.Ok;
    batt_m_batt_lang__checker_CheckResult _batt_m_3 = batt_m_batt_lang__checker_check_platform(arena, pf, effects);
    if (_batt_m_3.tag != batt_m_batt_lang__checker_CheckResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_3.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_m_batt_lang__checker_CheckedProgram checked = _batt_m_3.data.Ok;
    batt_m_codegen_NamedResult _batt_m_4 = batt_m_codegen_with_c_names(arena, checked);
    if (_batt_m_4.tag != batt_m_codegen_NamedResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_4.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_m_batt_lang__checker_CheckedProgram prog = _batt_m_4.data.Ok;
    batt_text hdr = batt_m_codegen_emit_header(arena, prog, false);
    if (!batt_text_is_empty(out_path)) {
        batt_fs_IoStatus _batt_m_5 = batt_fs_Fs_write_file(arena, fs, out_path, hdr);
        if (_batt_m_5 != batt_fs_IoStatus_Ok) {
            batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated header"));
            return INT64_C(1);
        }
    } else {
        batt_cli_Cli_print(arena, cli, hdr);
    }
    return INT64_C(0);
}

static int64_t batt_m_cmd_fn_emit_loaded_app(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_m_project_LoadedApp app, batt_text out_dir) {
    batt_m_batt_lang__checker_CheckResult _batt_m_0 = batt_m_batt_lang__checker_check_program(arena, app.pf, app.effects, app.mods, app.sf, app.embeds);
    if (_batt_m_0.tag != batt_m_batt_lang__checker_CheckResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_0.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_m_batt_lang__checker_CheckedProgram checked = _batt_m_0.data.Ok;
    batt_m_codegen_NamedResult _batt_m_1 = batt_m_codegen_with_c_names(arena, checked);
    if (_batt_m_1.tag != batt_m_codegen_NamedResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_1.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_m_batt_lang__checker_CheckedProgram prog = _batt_m_1.data.Ok;
    batt_fs_IoStatus _batt_m_2 = batt_fs_Fs_mkdir_all(arena, fs, out_dir);
    if (_batt_m_2 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to create output directory"));
        return INT64_C(1);
    }
    if (batt_m_project_write_embed_assets(arena, cli, fs, out_dir, app.embeds) != INT64_C(0)) {
        return INT64_C(1);
    }
    batt_fs_IoStatus _batt_m_3 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, out_dir, BATT_TEXT("_batt_runtime.h")), batt_m_codegen_emit_runtime_only_header(arena, false));
    if (_batt_m_3 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write runtime header"));
        return INT64_C(1);
    }
    {
        batt_slice_m_batt_lang__checker_EffectInfo _batt_it_4 = prog.effects;
        for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
            int64_t ei = (int64_t)_batt_i_4;
            batt_m_batt_lang__checker_EffectInfo eff = _batt_it_4->ptr[_batt_i_4];
            batt_text eh_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("eff_"), eff.pkg_name, BATT_TEXT(".h") }, 3);
            batt_fs_IoStatus _batt_m_5 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, out_dir, eh_name), _batt_call_fn_batt_m_codegen_emit_effect_header(arena, prog, ei, false, __FILE__, __LINE__));
            if (_batt_m_5 != batt_fs_IoStatus_Ok) {
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write effect header"));
                return INT64_C(1);
            }
        }
    }
    batt_m_batt_lang__manifest_Manifest plat_m = _batt_call_fn_batt_m_batt_lang__manifest_PackageGraph_plat(arena, app.graph, __FILE__, __LINE__);
    batt_text hdr_name = batt_text_join(arena, (const batt_text[]){ plat_m.name, BATT_TEXT(".h") }, 2);
    batt_text plat_hdr_name = BATT_TEXT("_batt_plat.h");
    batt_fs_IoStatus _batt_m_6 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, out_dir, hdr_name), batt_m_codegen_emit_header(arena, prog, false));
    if (_batt_m_6 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated header"));
        return INT64_C(1);
    }
    batt_m_codegen_EmitResult _batt_m_7 = batt_m_codegen_emit_platform_header(arena, prog, hdr_name, false);
    if (_batt_m_7.tag != batt_m_codegen_EmitResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_7.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_text plat_hdr = _batt_m_7.data.Ok;
    batt_fs_IoStatus _batt_m_8 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, out_dir, plat_hdr_name), plat_hdr);
    if (_batt_m_8 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write platform header"));
        return INT64_C(1);
    }
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_9 = prog.modules.list;
        for (size_t _batt_i_9 = 0; _batt_i_9 < _batt_it_9->len; _batt_i_9++) {
            batt_m_batt_lang__checker_ModuleInfo pm = _batt_it_9->ptr[_batt_i_9];
            if (!batt_m_batt_lang__checker_ModuleInfo_has_files(arena, &pm)) {
                continue;
            }
            batt_text mod_h_file = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), pm.name, BATT_TEXT(".h") }, 3);
            batt_m_codegen_EmitResult _batt_m_10 = _batt_call_fn_batt_m_codegen_emit_module_header(arena, prog, plat_hdr_name, pm.id, false, __FILE__, __LINE__);
            if (_batt_m_10.tag != batt_m_codegen_EmitResult_tag_Ok) {
                batt_m_util__diag_Diag d = _batt_m_10.data.Err;
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                return INT64_C(1);
            }
            batt_text mod_h = _batt_m_10.data.Ok;
            batt_fs_IoStatus _batt_m_11 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, out_dir, mod_h_file), mod_h);
            if (_batt_m_11 != batt_fs_IoStatus_Ok) {
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated module header"));
                return INT64_C(1);
            }
            batt_text mod_c_file = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), pm.name, BATT_TEXT(".c") }, 3);
            batt_m_codegen_EmitResult _batt_m_12 = _batt_call_fn_batt_m_codegen_emit_module_source(arena, prog, plat_hdr_name, pm.id, false, __FILE__, __LINE__);
            if (_batt_m_12.tag != batt_m_codegen_EmitResult_tag_Ok) {
                batt_m_util__diag_Diag d = _batt_m_12.data.Err;
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                return INT64_C(1);
            }
            batt_text mod_c = _batt_m_12.data.Ok;
            batt_fs_IoStatus _batt_m_13 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, out_dir, mod_c_file), mod_c);
            if (_batt_m_13 != batt_fs_IoStatus_Ok) {
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated module C file"));
                return INT64_C(1);
            }
        }
    }
    batt_m_codegen_EmitResult _batt_m_14 = batt_m_codegen_emit_main_source(arena, prog, plat_hdr_name, false);
    if (_batt_m_14.tag != batt_m_codegen_EmitResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_14.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_text main_c = _batt_m_14.data.Ok;
    batt_fs_IoStatus _batt_m_15 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, out_dir, BATT_TEXT("main.c")), main_c);
    if (_batt_m_15 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated main.c"));
        return INT64_C(1);
    }
    return INT64_C(0);
}
