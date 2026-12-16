#pragma once
#include "_batt_plat.h"
#include "mod_ast.h"
#include "mod_checker.h"

extern batt_text batt_m_codegen_emit_header(batt_arena *arena, batt_m_ast_PlatformFile pf, bool emit_lines);
extern batt_text batt_m_codegen_emit_platform_header(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_text header_name, bool emit_lines);
extern batt_text batt_m_codegen_emit_module_header(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_text plat_header, int64_t mod_idx, bool emit_lines);
extern batt_text batt_m_codegen_emit_module_source(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_text plat_header, int64_t mod_idx, bool emit_lines);
extern batt_text batt_m_codegen_emit_main_source(batt_arena *arena, batt_m_checker_CheckedProgram prog, batt_text plat_header, bool emit_lines);

