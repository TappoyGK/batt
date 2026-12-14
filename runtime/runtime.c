#include <batt_cli.h>
#include <unistd.h>
#include <stdlib.h>

typedef struct Block {
    struct Block *prev;
    _Alignas(max_align_t) unsigned char data[];
} Block;

struct BattCtx {
    Block *head;
};

static _Noreturn void out_of_memory(void) {
    static const char msg[] = "batt: allocation failed\n";
    (void)write(STDERR_FILENO, msg, sizeof(msg) - 1);
    _exit(101);
}

void *batt_alloc(BattCtx *ctx, size_t count, size_t size) {
    if (size && count > (SIZE_MAX - sizeof(Block)) / size) {
        out_of_memory();
    }
    size_t bytes = count * size;
    Block *block = malloc(sizeof(Block) + (bytes ? bytes : 1));
    if (!block) {
        out_of_memory();
    }
    block->prev = ctx->head;
    ctx->head = block;
    return block->data;
}

bool batt_utf8_check(const uint8_t *data, size_t len) {
    while (len) {
        uint8_t lead = *data++;
        len--;
        if (lead < 0x80) {
            continue;
        }
        if (lead < 0xc2 || lead > 0xf4) {
            return false;
        }
        size_t extra = lead < 0xe0 ? 1 : lead < 0xf0 ? 2 : 3;
        if (len < extra) {
            return false;
        }
        /* 過長形式、サロゲート、U+10FFFF を超える値を除く。 */
        if ((lead == 0xe0 && data[0] < 0xa0) || (lead == 0xed && data[0] >= 0xa0) ||
            (lead == 0xf0 && data[0] < 0x90) || (lead == 0xf4 && data[0] >= 0x90)) {
            return false;
        }
        for (size_t i = 0; i < extra; i++) {
            if ((data[i] & 0xc0) != 0x80) {
                return false;
            }
        }
        data += extra;
        len -= extra;
    }
    return true;
}

int main(int argc, char **argv) {
    BattCtx ctx = {0};
    int status = batt_cli_start(&ctx, argc, argv);
    while (ctx.head) {
        Block *block = ctx.head;
        ctx.head = block->prev;
        free(block);
    }
    return status;
}
