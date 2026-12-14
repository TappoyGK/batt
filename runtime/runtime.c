#define _POSIX_C_SOURCE 200809L
#include <batt_cli.h>
#include <signal.h>
#include <sys/resource.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

typedef struct Block {
    struct Block *prev;
    _Alignas(max_align_t) unsigned char data[];
} Block;

struct BattCtx {
    BattRegion root, *current;
    uintptr_t start, limit;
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
    block->prev = ctx->current->head;
    ctx->current->head = block;
    return block->data;
}

size_t batt_utf8_error(const uint8_t *data, size_t len) {
    const uint8_t *start = data;
    while (len) {
        size_t at = (size_t)(data - start);
        uint8_t lead = *data++;
        len--;
        if (lead < 0x80) {
            continue;
        }
        if (lead < 0xc2 || lead > 0xf4) {
            return at;
        }
        size_t extra = lead < 0xe0 ? 1 : lead < 0xf0 ? 2 : 3;
        if (len < extra) {
            return at;
        }
        /* 過長形式、サロゲート、U+10FFFF を超える値を除く。 */
        if ((lead == 0xe0 && data[0] < 0xa0) || (lead == 0xed && data[0] >= 0xa0) ||
            (lead == 0xf0 && data[0] < 0x90) || (lead == 0xf4 && data[0] >= 0x90)) {
            return at;
        }
        for (size_t i = 0; i < extra; i++) {
            if ((data[i] & 0xc0) != 0x80) {
                return at;
            }
        }
        data += extra;
        len -= extra;
    }
    return SIZE_MAX;
}

bool batt_utf8_check(const uint8_t *data, size_t len) {
    return batt_utf8_error(data, len) == SIZE_MAX;
}

/* 確保先の切り替えと回収を分け、commit では親への切り替えだけを行う。 */
BattRegion *batt_region(BattCtx *ctx, BattRegion *scope) {
    BattRegion *old = ctx->current;
    if (scope) {
        *scope = (BattRegion){NULL, old};
        ctx->current = scope;
    } else ctx->current = old->parent;
    return old;
}

void batt_leave(BattCtx *ctx, BattRegion *previous) {
    BattRegion *scope = ctx->current;
    ctx->current = previous;
    if (previous && previous->parent == scope) return;
    while (scope->head) {
        Block *b = scope->head;
        scope->head = b->prev;
        free(b);
    }
}

void *batt_static(BattCtx *ctx, size_t n, size_t size) {
    BattRegion *active = ctx->current;
    ctx->current = &ctx->root;
    void *data = batt_alloc(ctx,n,size);
    ctx->current = active;
    return data;
}

static _Noreturn void stack_overflow(int sig) {
    (void)sig;
    static const char msg[] = "batt: stack overflow\n";
    (void)write(STDERR_FILENO, msg, sizeof(msg)-1);
    _exit(101);
}

void batt_check_stack(BattCtx *ctx) {
    uintptr_t pos = (uintptr_t)&ctx;
    if (ctx->start > pos && ctx->start - pos >= ctx->limit) stack_overflow(0);
}

int main(int argc, char **argv) {
    BattCtx ctx = {0};
    ctx.current = &ctx.root;
    struct rlimit r;
    ctx.start = (uintptr_t)&ctx;
    ctx.limit = SIZE_MAX;
    if (getrlimit(RLIMIT_STACK, &r) == 0 && r.rlim_cur > 65536) ctx.limit = r.rlim_cur - 65536;
    int status = batt_cli_start(&ctx, argc, argv);
    batt_leave(&ctx, NULL);
    return status;
}

int batt_compare(BattText a, BattText b) {
    size_t n = a.len < b.len ? a.len : b.len;
    int diff = n ? memcmp(a.data, b.data, n) : 0;
    if (diff) return diff;
    return (a.len > b.len) - (a.len < b.len);
}

_Noreturn void batt_panic(const char *location,BattText message) {
    (void)write(STDERR_FILENO, "panic ", 6);
    (void)write(STDERR_FILENO,location,strlen(location));
    (void)write(STDERR_FILENO,": ",2);
    if (message.len) (void)write(STDERR_FILENO, message.data, message.len);
    (void)write(STDERR_FILENO, "\n", 1);
    _exit(101);
}

bool batt_boundary(BattText t,size_t i) {
    return i == t.len || (i < t.len && (t.data[i] & 0xc0) != 0x80);
}

BattText batt_copy_text(BattCtx *ctx,BattSlice s) {
    void *data = batt_alloc(ctx,s.len,1);
    if (s.len) memcpy(data,s.data,s.len);
    return (BattText){data,s.len};
}

/* 共有した末尾のうち、最後に追記した値だけが次の空き領域を使える。 */
void batt_append(BattCtx *ctx,BattBuffer *b,const void *data,size_t count,size_t width) {
    if (!count) return;
    if (count > SIZE_MAX - b->len) out_of_memory();
    size_t need = b->len + count;
    if (need > b->cap || !b->tail || *b->tail != b->len) {
        size_t cap = b->cap;
        if (need > cap) {
            cap = cap <= SIZE_MAX / 2 ? cap * 2 : need;
            if (need > cap) cap = need;
        }
        void *next = batt_alloc(ctx,cap,width);
        if (b->len) memcpy(next,b->data,b->len*width);
        b->data = next;
        b->cap = cap;
        b->tail = batt_alloc(ctx,1,sizeof(size_t));
    }
    memmove((uint8_t *)b->data + b->len * width,data,count * width);
    *b->tail = b->len = need;
}

BattBuffer batt_buffer(BattCtx *ctx,size_t cap,BattText t) {
    if (cap < t.len) cap = t.len;
    BattBuffer b = {batt_alloc(ctx,cap,1),0,cap,batt_alloc(ctx,1,sizeof(size_t))};
    *b.tail = 0;
    batt_append(ctx,&b,t.data,t.len,1);
    return b;
}

BattText batt_decimal(char *end,__int128 x) {
    char *p = end;
    uint64_t n = (uint64_t)(x < 0 ? -x : x);
    do { *--p = (char)('0' + n % 10); n /= 10; } while (n);
    if (x < 0) *--p = '-';
    return (BattText){(const uint8_t*)p,(size_t)(end-p)};
}

uint64_t batt_hash(BattText t) {
    uint64_t h = UINT64_C(14695981039346656037);
    for (size_t i=0;i<t.len;i++) h = (h ^ t.data[i]) * UINT64_C(1099511628211);
    return h;
}
