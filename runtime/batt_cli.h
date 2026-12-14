#ifndef BATT_CLI_H
#define BATT_CLI_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct BattCtx BattCtx;
typedef struct BattCli BattCli;

typedef struct {
    const uint8_t *data;
    size_t len;
} BattText;

typedef struct { void *data; size_t len; } BattSlice;
typedef BattSlice BattArgs;
typedef struct { void *data; size_t len, cap; size_t *tail; } BattBuffer;
typedef struct BattRegion { void *head; struct BattRegion *parent; } BattRegion;
typedef struct { BattText name; uint8_t kind; } BattEntry;
typedef struct { uint8_t kind, value; } BattExit;

BattRegion *batt_region(BattCtx *, BattRegion *);
void batt_leave(BattCtx *, BattRegion *);
void batt_check_stack(BattCtx *);
void *batt_static(BattCtx *,size_t,size_t);
BattBuffer batt_buffer(BattCtx *,size_t,BattText);
void batt_append(BattCtx *,BattBuffer *,const void *,size_t,size_t);
BattText batt_decimal(char *,__int128);
uint64_t batt_hash(BattText);
bool batt_boundary(BattText,size_t);
size_t batt_utf8_error(const uint8_t *,size_t);
BattText batt_copy_text(BattCtx *,BattSlice);

uint8_t batt_read(BattCtx *,BattCli *,BattText,bool,BattSlice *);
uint8_t batt_write(BattCtx *,BattCli *,BattText,BattSlice);
uint8_t batt_print(BattCli *,bool,BattText);
uint8_t batt_replace(BattCtx *,BattCli *,BattText,BattText);
uint8_t batt_temp_dir(BattCtx *,BattCli *,BattText,BattText *);
uint8_t batt_remove(BattCtx *,BattCli *,BattText);
uint8_t batt_list_dir(BattCtx *,BattCli *,BattText,BattSlice *);
uint8_t batt_run(BattCtx *,BattCli *,BattText,BattSlice,BattExit *);

void *batt_alloc(BattCtx *ctx, size_t count, size_t size);
bool batt_utf8_check(const uint8_t *data, size_t len);
int batt_cli_start(BattCtx *ctx, int argc, char **argv);

int batt_compare(BattText a, BattText b);
_Noreturn void batt_panic(const char *location,BattText message);
uint8_t batt_main(BattCtx *ctx, BattCli *io, BattArgs args);

#endif
