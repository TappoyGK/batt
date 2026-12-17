#include "_batt_plat.h"
#include "mod_diag.h"


batt_m_diag_Pos batt_m_diag_make_pos([[maybe_unused]] batt_arena *arena, batt_text file, int64_t line, int64_t col) {
    return ((batt_m_diag_Pos){ .file = file, .line = line, .col = col });
}

batt_m_diag_Diag batt_m_diag_make([[maybe_unused]] batt_arena *arena, batt_m_diag_Pos pos, batt_text message) {
    return ((batt_m_diag_Diag){ .pos = pos, .message = message });
}

batt_text batt_m_diag_format([[maybe_unused]] batt_arena *arena, batt_m_diag_Diag d) {
    if (batt_text_len(((d.pos).file)) == INT64_C(0)) {
        return (d.message);
    }
    if ((((d.pos).line) > INT64_C(0)) && (((d.pos).col) > INT64_C(0))) {
        return batt_text_join(arena, (const batt_text[]){ ((d.pos).file), BATT_TEXT(":"), batt_i64_to_text(arena, ((d.pos).line)), BATT_TEXT(":"), batt_i64_to_text(arena, ((d.pos).col)), BATT_TEXT(": "), (d.message) }, 7);
    }
    if (((d.pos).line) > INT64_C(0)) {
        return batt_text_join(arena, (const batt_text[]){ ((d.pos).file), BATT_TEXT(":"), batt_i64_to_text(arena, ((d.pos).line)), BATT_TEXT(": "), (d.message) }, 5);
    }
    return batt_text_join(arena, (const batt_text[]){ ((d.pos).file), BATT_TEXT(": "), (d.message) }, 3);
}
