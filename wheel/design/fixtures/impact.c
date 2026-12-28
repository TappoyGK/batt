/* Comparison for the IR experiment. Rows and player slots are already validated. */
#include <stddef.h>
#include <stdint.h>
#include <string.h>

void apply(size_t hits, const uint32_t *player, const Word *damage, Word *restrict hp
#if KEEP_OLD
           , size_t players, const Word *before
#endif
) {
#if KEEP_OLD
    if (players != 0) memcpy(hp, before, players * sizeof(Word));
#endif
    for (size_t i = 0; i < hits; i++) {
        Word *p = &hp[player[i]];
        if (*p < damage[i])
            *p = 0;
        else
            *p -= damage[i];
    }
}
