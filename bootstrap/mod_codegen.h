#pragma once
#include "_batt_plat.h"
#include "mod_batt_lang__ast.h"
#include "mod_batt_lang__checker.h"
#include "mod_batt_lang__loader.h"

extern batt_m_batt_lang__checker_CheckedProgram batt_m_codegen_with_c_names(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog);
extern batt_text batt_m_codegen_emit_runtime_only_header(batt_arena *arena, bool emit_lines);
extern batt_text batt_m_codegen_emit_effect_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, int64_t eff_idx, bool emit_lines);
extern batt_text batt_m_codegen_emit_header(batt_arena *arena, batt_m_batt_lang__ast_PlatformFile pf, batt_slice_m_batt_lang__loader_LoadedEffect effects, bool emit_lines);
extern batt_text batt_m_codegen_emit_platform_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text header_name, bool emit_lines);
extern batt_text batt_m_codegen_emit_module_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text plat_header, int64_t mod_idx, bool emit_lines);
extern batt_text batt_m_codegen_emit_module_source(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text plat_header, int64_t mod_idx, bool emit_lines);
extern batt_text batt_m_codegen_emit_main_source(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text plat_header, bool emit_lines);
extern batt_text batt_m_codegen_emit_test_main_source(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text plat_header, bool emit_lines);

#ifdef BATT_NO_CONTRACTS
static inline batt_text _batt_call_fn_batt_m_codegen_emit_effect_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, int64_t eff_idx, bool emit_lines, const char *, int) {
    return batt_m_codegen_emit_effect_header(arena, prog, eff_idx, emit_lines);
}
#else
static inline batt_text _batt_call_fn_batt_m_codegen_emit_effect_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, int64_t eff_idx, bool emit_lines, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((eff_idx >= INT64_C(0)) && (eff_idx < (int64_t)prog.effects->len)), "requires failed: emit_effect_header", _batt_file, _batt_line);
    _BATT_CONTRACT_AT(((eff_idx >= INT64_C(0)) && (eff_idx < (int64_t)prog.effects->len)), "requires failed: emit_effect_header", _batt_file, _batt_line);
    return batt_m_codegen_emit_effect_header(arena, prog, eff_idx, emit_lines);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_text _batt_call_fn_batt_m_codegen_emit_module_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text plat_header, int64_t mod_idx, bool emit_lines, const char *, int) {
    return batt_m_codegen_emit_module_header(arena, prog, plat_header, mod_idx, emit_lines);
}
#else
static inline batt_text _batt_call_fn_batt_m_codegen_emit_module_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text plat_header, int64_t mod_idx, bool emit_lines, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((mod_idx >= INT64_C(0)) && (mod_idx < (int64_t)prog.modules->len)), "requires failed: emit_module_header", _batt_file, _batt_line);
    return batt_m_codegen_emit_module_header(arena, prog, plat_header, mod_idx, emit_lines);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_text _batt_call_fn_batt_m_codegen_emit_module_source(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text plat_header, int64_t mod_idx, bool emit_lines, const char *, int) {
    return batt_m_codegen_emit_module_source(arena, prog, plat_header, mod_idx, emit_lines);
}
#else
static inline batt_text _batt_call_fn_batt_m_codegen_emit_module_source(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text plat_header, int64_t mod_idx, bool emit_lines, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((mod_idx >= INT64_C(0)) && (mod_idx < (int64_t)prog.modules->len)), "requires failed: emit_module_source", _batt_file, _batt_line);
    return batt_m_codegen_emit_module_source(arena, prog, plat_header, mod_idx, emit_lines);
}
#endif

