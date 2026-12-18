#pragma once
#include "_batt_plat.h"
#include "mod_batt_lang__ast.h"
#include "mod_batt_lang__checker.h"
#include "mod_batt_lang__loader.h"

extern batt_text batt_m_codegen_emit_runtime_only_header(batt_arena *arena, bool emit_lines);
extern batt_text batt_m_codegen_emit_effect_header(batt_arena *arena, batt_m_batt_lang__loader_LoadedEffect eff, bool emit_lines);
extern batt_text batt_m_codegen_emit_header(batt_arena *arena, batt_m_batt_lang__ast_PlatformFile pf, batt_slice_m_batt_lang__loader_LoadedEffect effects, bool emit_lines);
extern batt_text batt_m_codegen_emit_platform_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text header_name, bool emit_lines);
extern batt_text batt_m_codegen_emit_module_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text plat_header, int64_t mod_idx, bool emit_lines);
extern batt_text batt_m_codegen_emit_module_source(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text plat_header, int64_t mod_idx, bool emit_lines);
extern batt_text batt_m_codegen_emit_main_source(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_text plat_header, bool emit_lines);

