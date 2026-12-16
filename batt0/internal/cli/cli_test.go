package cli

import (
	"bytes"
	"os"
	"path/filepath"
	"strings"
	"testing"
)

func repoRoot(t *testing.T) string {
	t.Helper()
	wd, err := os.Getwd()
	if err != nil {
		t.Fatal(err)
	}
	// batt0/internal/cli -> repo root
	return filepath.Clean(filepath.Join(wd, "..", "..", ".."))
}

func TestHelloCheckEmitBuildRun(t *testing.T) {
	root := repoRoot(t)
	examplesDir := filepath.Join(root, "examples")
	helloBT := filepath.Join(examplesDir, "hello", "hello.bt")
	helloBP := filepath.Join(examplesDir, "hello", "hello.bp")

	// 1. check
	var out, errBuf bytes.Buffer
	if code := Run([]string{"check", helloBT, "-P", examplesDir}, IO{Stdout: &out, Stderr: &errBuf}); code != 0 {
		t.Fatalf("check failed (code %d): %s", code, errBuf.String())
	}

	// 2. emit header
	out.Reset()
	errBuf.Reset()
	if code := Run([]string{"emit", helloBP}, IO{Stdout: &out, Stderr: &errBuf}); code != 0 {
		t.Fatalf("emit .bp failed (code %d): %s", code, errBuf.String())
	}
	if !strings.Contains(out.String(), "typedef struct batt_Cli batt_Cli;") ||
		!strings.Contains(out.String(), "BATT_ARENA_NEW") ||
		!strings.Contains(out.String(), "BATT_ARENA_KEEP_NEW") ||
		!strings.Contains(out.String(), "void batt_Cli_println(batt_arena *arena, batt_Cli *self, batt_text line);") {
		t.Fatalf("unexpected header output:\n%s", out.String())
	}

	// 3. run
	out.Reset()
	errBuf.Reset()
	if code := Run([]string{"run", helloBT, "-P", examplesDir}, IO{Stdout: &out, Stderr: &errBuf}); code != 0 {
		t.Fatalf("run failed (code %d): stderr=%s", code, errBuf.String())
	}
	if out.String() != "Hello, world!\n" {
		t.Fatalf("unexpected stdout: got %q, want %q", out.String(), "Hello, world!\n")
	}

	// 4. build
	binPath := filepath.Join(t.TempDir(), "hello_bin")
	out.Reset()
	errBuf.Reset()
	if code := Run([]string{"build", helloBT, "-P", examplesDir, "-o", binPath}, IO{Stdout: &out, Stderr: &errBuf}); code != 0 {
		t.Fatalf("build failed (code %d): %s", code, errBuf.String())
	}
	if _, err := os.Stat(binPath); err != nil {
		t.Fatalf("expected built binary at %s: %v", binPath, err)
	}
}

func TestLocRun(t *testing.T) {
	root := repoRoot(t)
	examplesDir := filepath.Join(root, "examples")
	locBT := filepath.Join(examplesDir, "loc", "loc.bt")

	tmp := t.TempDir()
	f1 := filepath.Join(tmp, "a.txt")
	f2 := filepath.Join(tmp, "b.txt")
	if err := os.WriteFile(f1, []byte("line1\nline2\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(f2, []byte("only_one_without_nl"), 0o644); err != nil {
		t.Fatal(err)
	}

	var out, errBuf bytes.Buffer
	code := Run([]string{"run", locBT, "-P", examplesDir, "--", f1, f2}, IO{Stdout: &out, Stderr: &errBuf})
	if code != 0 {
		t.Fatalf("loc run failed (code %d): stderr=%s", code, errBuf.String())
	}
	if errBuf.Len() != 0 {
		t.Fatalf("expected zero compiler/runtime stderr, got: %s", errBuf.String())
	}
	if !strings.Contains(out.String(), "Other") ||
		!strings.Contains(out.String(), "Total") {
		t.Fatalf("unexpected loc output:\n%s", out.String())
	}
}

func TestArenaKeepAndMutPtrRun(t *testing.T) {
	tmpPlat := t.TempDir()
	pfDir := filepath.Join(tmpPlat, "arenatest")
	if err := os.MkdirAll(filepath.Join(pfDir, "impl"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "platform.toml"), []byte("name = \"arenatest\"\nversion = \"0.1.0\"\nbp = \"arenatest.bp\"\nimpl = [\"impl/a.c\"]\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	bp := `effect Out
enum Status {
    Ok = 0,
    Err = 1,
}
entry fn app_main(out: mut Out*;) -> Status
fn Out.#print_i64(n: i64)
`
	if err := os.WriteFile(filepath.Join(pfDir, "arenatest.bp"), []byte(bp), 0o644); err != nil {
		t.Fatal(err)
	}
	implC := `#include "arenatest.h"
#include <inttypes.h>
#include <stdio.h>

struct batt_Out {
    int dummy;
};

void batt_Out_print_i64(batt_arena *, batt_Out *, int64_t n) {
    printf("%" PRId64 "\n", n);
}

int main(void) {
    batt_arena arena = batt_arena_init_growable(64);
    batt_Out out = {0};
    batt_Status st = batt_app_main(&arena, &out);
    batt_arena_destroy(&arena);
    return (int)st;
}
`
	if err := os.WriteFile(filepath.Join(pfDir, "impl", "a.c"), []byte(implC), 0o644); err != nil {
		t.Fatal(err)
	}
	appBT := filepath.Join(tmpPlat, "app.bt")
	appSrc := `platform arenatest

struct Node {
    val: i64*,
}

fn inc(p: mut i64*)
    requires *p < 1000
    ensures *p <= 1000
{
    *p = *p + 1
}

fn make_kept_node(x: i64) -> Node
    requires x >= 0 && x < 100
{
    arena {
        let p: mut i64* = new x
        inc(#p)
        let n: Node = Node { val: p }
        return keep n
    }
}

fn app_main(out: mut Out*;) -> Status {
    let n: Node = make_kept_node(41)
    out->#print_i64(*n.val)
    return Status.Ok
}
`
	if err := os.WriteFile(appBT, []byte(appSrc), 0o644); err != nil {
		t.Fatal(err)
	}

	// 1. Run with Clang
	var out, errBuf bytes.Buffer
	code := Run([]string{"run", appBT, "-P", tmpPlat}, IO{Stdout: &out, Stderr: &errBuf})
	if code != 0 {
		t.Fatalf("arenatest run failed (code %d): stderr=%s", code, errBuf.String())
	}
	if errBuf.Len() != 0 {
		t.Fatalf("expected zero compiler/runtime stderr, got: %s", errBuf.String())
	}
	if out.String() != "42\n" {
		t.Fatalf("expected stdout %q, got %q", "42\n", out.String())
	}
}

func TestSliceRun(t *testing.T) {
	tmpPlat := t.TempDir()
	pfDir := filepath.Join(tmpPlat, "slicetest")
	if err := os.MkdirAll(filepath.Join(pfDir, "impl"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "platform.toml"), []byte("name = \"slicetest\"\nversion = \"0.1.0\"\nbp = \"slicetest.bp\"\nimpl = [\"impl/a.c\"]\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	bp := `effect Out
enum Status {
    Ok = 0,
    Err = 1,
}
entry fn app_main(out: mut Out*;) -> Status
fn Out.#print_i64(n: i64)
fn Out.#print_text(s: text)
`
	if err := os.WriteFile(filepath.Join(pfDir, "slicetest.bp"), []byte(bp), 0o644); err != nil {
		t.Fatal(err)
	}
	implC := `#include "slicetest.h"
#include <inttypes.h>
#include <stdio.h>

struct batt_Out {
    int dummy;
};

void batt_Out_print_i64(batt_arena *, batt_Out *, int64_t n) {
    printf("%" PRId64 "\n", n);
}

void batt_Out_print_text(batt_arena *, batt_Out *, batt_text s) {
    printf("%.*s\n", (int)s.len, (const char *)s.ptr);
}

int main(void) {
    batt_arena arena = batt_arena_init_growable(256);
    batt_Out out = {0};
    batt_Status st = batt_app_main(&arena, &out);
    batt_arena_destroy(&arena);
    return (int)st;
}
`
	if err := os.WriteFile(filepath.Join(pfDir, "impl", "a.c"), []byte(implC), 0o644); err != nil {
		t.Fatal(err)
	}
	appBT := filepath.Join(tmpPlat, "app.bt")
	appSrc := `platform slicetest

type SmallInt = i64 where self >= 0 && self <= 1000

fn fill(buf: mut SmallInt[], v: SmallInt) {
    let mut i: i64 = 0
    while i < buf.len() {
        buf[i] = v
        i = i + 1
    }
}

fn sum(xs: SmallInt[]) -> i64 {
    let mut total: i64 = 0
    let mut i: i64 = 0
    while i < xs.len() {
        total = total + xs[i]
        i = i + 1
    }
    return total
}

fn make_kept_slice() -> SmallInt[] {
    arena {
        let a: mut SmallInt[] = new [0; 4]
        fill(#a, 5)
        a[1] = 10
        a[2] = 20
        return keep a[1:3]
    }
}

fn app_main(out: mut Out*;) -> Status {
    let kept: SmallInt[] = make_kept_slice()
    let lit: SmallInt[] = new [1, 2, 3]
    let empty: SmallInt[] = new []
    out->#print_i64(sum(kept) + sum(lit) + empty.len())
    let msg: text = "hello, world"
    out->#print_text(msg[7:])
    return Status.Ok
}
`
	if err := os.WriteFile(appBT, []byte(appSrc), 0o644); err != nil {
		t.Fatal(err)
	}

	// 1. Run with Clang
	var out, errBuf bytes.Buffer
	code := Run([]string{"run", appBT, "-P", tmpPlat}, IO{Stdout: &out, Stderr: &errBuf})
	if code != 0 {
		t.Fatalf("slicetest run failed (code %d): stderr=%s", code, errBuf.String())
	}
	if errBuf.Len() != 0 {
		t.Fatalf("expected zero compiler/runtime stderr, got: %s", errBuf.String())
	}
	wantOut := "36\nworld\n"
	if out.String() != wantOut {
		t.Fatalf("expected stdout %q, got %q", wantOut, out.String())
	}
}

func TestModulesHeaderDirAliasPlatformRun(t *testing.T) {
	tmpRoot := t.TempDir()
	pfDir := filepath.Join(tmpRoot, "modplat")
	if err := os.MkdirAll(filepath.Join(pfDir, "impl"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.MkdirAll(filepath.Join(pfDir, "modules"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "platform.toml"), []byte("name = \"modplat\"\nversion = \"0.1.0\"\nbp = \"modplat.bp\"\nimpl = [\"impl/a.c\"]\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	bp := `effect Out
enum Status {
    Ok = 0,
    Err = 1,
}
entry fn app_main(out: mut Out*;) -> Status
fn Out.#print_i64(n: i64)
`
	if err := os.WriteFile(filepath.Join(pfDir, "modplat.bp"), []byte(bp), 0o644); err != nil {
		t.Fatal(err)
	}
	implC := `#include "modplat.h"
#include <inttypes.h>
#include <stdio.h>

struct batt_Out { int dummy; };
void batt_Out_print_i64(batt_arena *, batt_Out *, int64_t n) {
    printf("%" PRId64 "\n", n);
}
int main(void) {
    batt_arena arena = batt_arena_init_growable(256);
    batt_Out out = {0};
    batt_Status st = batt_app_main(&arena, &out);
    batt_arena_destroy(&arena);
    return (int)st;
}
`
	if err := os.WriteFile(filepath.Join(pfDir, "impl", "a.c"), []byte(implC), 0o644); err != nil {
		t.Fatal(err)
	}

	// Platform-provided batt module in modplat/modules/helper.bh + helper.bt
	if err := os.WriteFile(filepath.Join(pfDir, "modules", "helper.bh"), []byte("platform modplat\nfn emit_double(out: mut Out*; x: i64)\n    requires x >= 0 && x <= 1000\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "modules", "helper.bt"), []byte("platform modplat\nfn emit_double(out: mut Out*; x: i64) {\n    out->#print_i64(x + x)\n}\n"), 0o644); err != nil {
		t.Fatal(err)
	}

	// Local app directory with:
	// - tok.bh (type-only header, no .bt needed)
	// - calc.bh + calc.bt/ (multi-file directory: a.bt + b.bt sharing private helper, per-file use)
	// - app.bt using tok as t, calc, and platform module helper
	appDir := filepath.Join(tmpRoot, "app")
	if err := os.MkdirAll(filepath.Join(appDir, "calc.bt"), 0o755); err != nil {
		t.Fatal(err)
	}
	tokBH := `enum Kind {
    Num,
    Zero,
}

struct Tok {
    kind: Kind,
    val: i64,
}
`
	if err := os.WriteFile(filepath.Join(appDir, "tok.bh"), []byte(tokBH), 0o644); err != nil {
		t.Fatal(err)
	}

	calcBH := `use tok

fn eval_tok(x: tok.Tok) -> i64
    requires x.val >= 0 && x.val <= 100
    ensures result >= 0
`
	if err := os.WriteFile(filepath.Join(appDir, "calc.bh"), []byte(calcBH), 0o644); err != nil {
		t.Fatal(err)
	}
	// calc.bt/part1.bt defines private helper
	calcPart1 := `fn private_add(a: i64, b: i64) -> i64
    requires a >= 0 && a <= 100 && b >= 0 && b <= 100
    ensures result >= 0
{
    return a + b
}
`
	if err := os.WriteFile(filepath.Join(appDir, "calc.bt", "part1.bt"), []byte(calcPart1), 0o644); err != nil {
		t.Fatal(err)
	}
	// calc.bt/part2.bt uses tok as tk (per-file use) and calls private_add from part1.bt (cat semantics)
	calcPart2 := `use tok as tk

fn eval_tok(x: tk.Tok) -> i64 {
    match x.kind {
        tk.Kind.Num => {
            return private_add(x.val, 1)
        }
        tk.Kind.Zero => {
            return 0
        }
    }
}
`
	if err := os.WriteFile(filepath.Join(appDir, "calc.bt", "part2.bt"), []byte(calcPart2), 0o644); err != nil {
		t.Fatal(err)
	}

	appBT := filepath.Join(appDir, "app.bt")
	appSrc := `platform modplat
use tok as t
use calc
use helper as h

fn app_main(out: mut Out*;) -> Status {
    let x: t.Tok = t.Tok { kind: t.Kind.Num, val: 20 }
    let r: i64 = calc.eval_tok(x)
    h.emit_double(#out; r)
    return Status.Ok
}
`
	if err := os.WriteFile(appBT, []byte(appSrc), 0o644); err != nil {
		t.Fatal(err)
	}

	// 1. Run with Clang
	var out, errBuf bytes.Buffer
	code := Run([]string{"run", appBT, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
	if code != 0 {
		t.Fatalf("modplat run failed (code %d): stderr=%s", code, errBuf.String())
	}
	if errBuf.Len() != 0 {
		t.Fatalf("expected zero compiler/runtime stderr, got: %s", errBuf.String())
	}
	if out.String() != "42\n" {
		t.Fatalf("expected stdout %q, got %q", "42\n", out.String())
	}

	// 2. Error case: calling private module function from app.bt
	badPrivateBT := filepath.Join(appDir, "bad_priv.bt")
	badPrivSrc := `platform modplat
use calc
fn app_main(_: mut Out*;) -> Status {
    let _x: i64 = calc.private_add(1, 2)
    return Status.Ok
}
`
	if err := os.WriteFile(badPrivateBT, []byte(badPrivSrc), 0o644); err != nil {
		t.Fatal(err)
	}
	out.Reset()
	errBuf.Reset()
	if code := Run([]string{"check", badPrivateBT, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf}); code == 0 || !strings.Contains(errBuf.String(), "no public function") {
		t.Fatalf("expected private function error, got code=%d stderr=%s", code, errBuf.String())
	}

	// 4. Error case: cyclic module use
	cycDir := filepath.Join(tmpRoot, "cyc")
	if err := os.MkdirAll(cycDir, 0o755); err != nil {
		t.Fatal(err)
	}
	_ = os.WriteFile(filepath.Join(cycDir, "a.bh"), []byte("use b\n"), 0o644)
	_ = os.WriteFile(filepath.Join(cycDir, "b.bh"), []byte("use a\n"), 0o644)
	cycBT := filepath.Join(cycDir, "main.bt")
	_ = os.WriteFile(cycBT, []byte("platform modplat\nuse a\nfn app_main(_: mut Out*;) -> Status {\n    return Status.Ok\n}\n"), 0o644)
	out.Reset()
	errBuf.Reset()
	if code := Run([]string{"check", cycBT, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf}); code == 0 || !strings.Contains(errBuf.String(), "cyclic module dependency") {
		t.Fatalf("expected cyclic dependency error, got code=%d stderr=%s", code, errBuf.String())
	}
}

func TestTextBuilderAndMethodsRun(t *testing.T) {
	tmpRoot := t.TempDir()
	pfDir := filepath.Join(tmpRoot, "txtplat")
	if err := os.MkdirAll(filepath.Join(pfDir, "impl"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "platform.toml"), []byte("name = \"txtplat\"\nversion = \"0.1.0\"\nbp = \"txtplat.bp\"\nimpl = [\"impl/a.c\"]\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	bp := `effect Out
enum Status {
    Ok = 0,
    Err = 1,
}
entry fn app_main(out: mut Out*;) -> Status
fn Out.#print_text(s: text)
`
	if err := os.WriteFile(filepath.Join(pfDir, "txtplat.bp"), []byte(bp), 0o644); err != nil {
		t.Fatal(err)
	}
	implC := `#include "txtplat.h"
#include <stdio.h>

struct batt_Out { int dummy; };
void batt_Out_print_text(batt_arena *, batt_Out *, batt_text s) {
    printf("%.*s\n", (int)s.len, (const char *)s.ptr);
}
int main(void) {
    batt_arena arena = batt_arena_init_growable(256);
    batt_Out out = {0};
    batt_Status st = batt_app_main(&arena, &out);
    batt_arena_destroy(&arena);
    return (int)st;
}
`
	if err := os.WriteFile(filepath.Join(pfDir, "impl", "a.c"), []byte(implC), 0o644); err != nil {
		t.Fatal(err)
	}

	appDir := filepath.Join(tmpRoot, "app")
	if err := os.MkdirAll(appDir, 0o755); err != nil {
		t.Fatal(err)
	}

	// Module buf.bh + buf.bt: custom-made StringBuilder using struct methods, mut u8[], to_text, to_u8
	bufBH := `struct Builder {
    data: mut u8[],
    len: i64,
}

fn new_builder(cap: i64) -> mut Builder*
    requires cap >= 0 && cap <= 4

fn Builder.#push_byte(b: u8)
    requires self->len >= 0 && self->len < self->data.len()

fn Builder.#push_text(s: text)
    requires self->len >= 0 && self->len <= self->data.len() && s.len() <= self->data.len() - self->len

fn Builder.to_text() -> text
    requires self->len >= 0 && self->len <= self->data.len()
`
	if err := os.WriteFile(filepath.Join(appDir, "buf.bh"), []byte(bufBH), 0o644); err != nil {
		t.Fatal(err)
	}
	bufBT := `fn new_builder(cap: i64) -> mut Builder* {
    let data: mut u8[] = new [0; cap]
    return new Builder { data: data, len: 0 }
}

fn Builder.#push_byte(b: u8) {
    self->data[self->len] = b
    self->len = self->len + 1
}

fn Builder.#push_text(s: text) {
    let mut i: i64 = 0
    while i < s.len() {
        self->#push_byte(s.byte(i))
        i = i + 1
    }
}

fn Builder.to_text() -> text {
    return self->data[:self->len].to_text()
}
`
	if err := os.WriteFile(filepath.Join(appDir, "buf.bt"), []byte(bufBT), 0o644); err != nil {
		t.Fatal(err)
	}

	appBT := filepath.Join(appDir, "app.bt")
	appSrc := `platform txtplat
use buf

fn digit_char(d: i64) -> u8
    requires d >= 0 && d <= 9
{
    let zero: i64 = '0'.to_i64()
    return (zero + d).to_u8()
}

fn build_msg() -> text {
    arena {
        let b: mut buf.Builder* = buf.new_builder(4)
        b->#push_text("v=")
        b->#push_byte(digit_char(7))
        let res: text = b->to_text().concat("!")
        return keep res
    }
}

fn app_main(out: mut Out*;) -> Status {
    out->#print_text(build_msg())
    return Status.Ok
}
`
	if err := os.WriteFile(appBT, []byte(appSrc), 0o644); err != nil {
		t.Fatal(err)
	}

	// 1. Run with Clang
	var out, errBuf bytes.Buffer
	code := Run([]string{"run", appBT, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
	if code != 0 {
		t.Fatalf("txtplat run failed (code %d): stderr=%s", code, errBuf.String())
	}
	if errBuf.Len() != 0 {
		t.Fatalf("expected zero compiler/runtime stderr, got: %s", errBuf.String())
	}
	if out.String() != "v=7!\n" {
		t.Fatalf("expected stdout %q, got %q", "v=7!\n", out.String())
	}
}

func TestRecursiveASTTypesRun(t *testing.T) {
	tmpRoot := t.TempDir()
	pfDir := filepath.Join(tmpRoot, "astplat")
	if err := os.MkdirAll(filepath.Join(pfDir, "impl"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "platform.toml"), []byte("name = \"astplat\"\nversion = \"0.1.0\"\nbp = \"astplat.bp\"\nimpl = [\"impl/a.c\"]\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	bp := `effect Out
enum Status {
    Ok = 0,
    Err = 1,
}
entry fn app_main(out: mut Out*;) -> Status
fn Out.#print_i64(n: i64)
`
	if err := os.WriteFile(filepath.Join(pfDir, "astplat.bp"), []byte(bp), 0o644); err != nil {
		t.Fatal(err)
	}
	implC := `#include "astplat.h"
#include <inttypes.h>
#include <stdio.h>

struct batt_Out { int dummy; };
void batt_Out_print_i64(batt_arena *, batt_Out *, int64_t n) {
    printf("%" PRId64 "\n", n);
}
int main(void) {
    batt_arena arena = batt_arena_init_growable(256);
    batt_Out out = {0};
    batt_Status st = batt_app_main(&arena, &out);
    batt_arena_destroy(&arena);
    return (int)st;
}
`
	if err := os.WriteFile(filepath.Join(pfDir, "impl", "a.c"), []byte(implC), 0o644); err != nil {
		t.Fatal(err)
	}

	appDir := filepath.Join(tmpRoot, "app")
	if err := os.MkdirAll(appDir, 0o755); err != nil {
		t.Fatal(err)
	}

	// Mutually recursive AST module: Expr <-> BinExpr (via Expr*) and Stmt <-> Block (via Stmt[])
	astBH := `type SmallNum = i64 where self >= 0 && self <= 100

struct BinExpr {
    left: Expr*,
    right: Expr*,
}

enum Expr {
    Num(SmallNum),
    Add(BinExpr),
}

struct Block {
    stmts: Stmt[],
}

enum Stmt {
    Eval(Expr*),
    Sub(Block),
}

fn eval_expr(e: Expr*) -> i64
fn make_sample_expr() -> Expr*
`
	if err := os.WriteFile(filepath.Join(appDir, "miniast.bh"), []byte(astBH), 0o644); err != nil {
		t.Fatal(err)
	}
	astBT := `fn eval_expr(e: Expr*) -> i64
    ensures result >= 0 && result <= 10000
{
    match *e {
        Expr.Num(n) => {
            return n
        }
        Expr.Add(b) => {
            let l: i64 = eval_expr(b.left)
            let r: i64 = eval_expr(b.right)
            let sum: i64 = l + r
            if sum > 10000 {
                return 10000
            }
            return sum
        }
    }
}

fn make_sample_expr() -> Expr* {
    arena {
        let a: Expr* = new Expr.Num(10)
        let b: Expr* = new Expr.Num(32)
        let sum: Expr* = new Expr.Add(BinExpr { left: a, right: b })
        return keep sum
    }
}
`
	if err := os.WriteFile(filepath.Join(appDir, "miniast.bt"), []byte(astBT), 0o644); err != nil {
		t.Fatal(err)
	}

	appBT := filepath.Join(appDir, "app.bt")
	appSrc := `platform astplat
use miniast as a

fn app_main(out: mut Out*;) -> Status {
    let e: a.Expr* = a.make_sample_expr()
    let blk: a.Block = a.Block { stmts: new [a.Stmt.Eval(e)] }
    match blk.stmts[0] {
        a.Stmt.Eval(expr) => {
            out->#print_i64(a.eval_expr(expr))
        }
        a.Stmt.Sub(_) => {
            out->#print_i64(0)
        }
    }
    return Status.Ok
}
`
	if err := os.WriteFile(appBT, []byte(appSrc), 0o644); err != nil {
		t.Fatal(err)
	}

	// 1. Run with Clang (zero warnings, verifies recursive types + recursive keep!)
	var out, errBuf bytes.Buffer
	code := Run([]string{"run", appBT, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
	if code != 0 {
		t.Fatalf("astplat run failed (code %d): stderr=%s", code, errBuf.String())
	}
	if errBuf.Len() != 0 {
		t.Fatalf("expected zero compiler/runtime stderr, got: %s", errBuf.String())
	}
	if out.String() != "42\n" {
		t.Fatalf("expected stdout %q, got %q", "42\n", out.String())
	}
}

func TestRuntimeBoundsCheckDefaultAndUnchecked(t *testing.T) {
	tmpRoot := t.TempDir()
	pfDir := filepath.Join(tmpRoot, "bndplat")
	if err := os.MkdirAll(filepath.Join(pfDir, "impl"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "platform.toml"), []byte("name = \"bndplat\"\nversion = \"0.1.0\"\nbp = \"bndplat.bp\"\nimpl = [\"impl/a.c\"]\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	bp := `effect Out
enum Status {
    Ok = 0,
    Err = 1,
}
entry fn app_main(out: mut Out*;) -> Status
fn Out.#print_i64(n: i64)
`
	if err := os.WriteFile(filepath.Join(pfDir, "bndplat.bp"), []byte(bp), 0o644); err != nil {
		t.Fatal(err)
	}
	implC := `#include "bndplat.h"
#include <inttypes.h>
#include <stdio.h>

struct batt_Out { int dummy; };
void batt_Out_print_i64(batt_arena *, batt_Out *, int64_t n) {
    printf("%" PRId64 "\n", n);
}
int main(void) {
    batt_arena arena = batt_arena_init_growable(256);
    batt_Out out = {0};
    batt_Status st = batt_app_main(&arena, &out);
    batt_arena_destroy(&arena);
    return (int)st;
}
`
	if err := os.WriteFile(filepath.Join(pfDir, "impl", "a.c"), []byte(implC), 0o644); err != nil {
		t.Fatal(err)
	}

	oobBT := filepath.Join(tmpRoot, "oob.bt")
	oobSrc := `platform bndplat
fn app_main(out: mut Out*;) -> Status {
    let a: i64[] = new [10, 20, 30]
    let i: i64 = 5
    out->#print_i64(a[i])
    return Status.Ok
}
`
	if err := os.WriteFile(oobBT, []byte(oobSrc), 0o644); err != nil {
		t.Fatal(err)
	}

	// Default build/run must trap out-of-bounds access with abort() and print .bt location to stderr
	var out, errBuf bytes.Buffer
	code := Run([]string{"run", oobBT, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
	if code == 0 {
		t.Fatalf("expected non-zero exit on out-of-bounds slice access in default run, got code 0 (stdout=%q)", out.String())
	}
	wantErr := oobBT + ":5: slice index out of bounds"
	if !strings.Contains(errBuf.String(), wantErr) {
		t.Fatalf("expected stderr to contain %q, got:\n%s", wantErr, errBuf.String())
	}

	// Valid program with --unchecked compiles and runs cleanly
	okBT := filepath.Join(tmpRoot, "ok.bt")
	okSrc := `platform bndplat
fn app_main(out: mut Out*;) -> Status {
    let a: i64[] = new [10, 20, 30]
    out->#print_i64(a[2])
    return Status.Ok
}
`
	if err := os.WriteFile(okBT, []byte(okSrc), 0o644); err != nil {
		t.Fatal(err)
	}
	out.Reset()
	errBuf.Reset()
	code = Run([]string{"run", "--unchecked", okBT, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
	if code != 0 {
		t.Fatalf("--unchecked run failed (code %d): stderr=%s", code, errBuf.String())
	}
	if errBuf.Len() != 0 {
		t.Fatalf("expected zero compiler/runtime stderr for --unchecked run, got:\n%s", errBuf.String())
	}
	if out.String() != "30\n" {
		t.Fatalf("expected stdout %q, got %q", "30\n", out.String())
	}
}

func TestRuntimeContractsAndRefinements(t *testing.T) {
	tmpRoot := t.TempDir()
	pfDir := filepath.Join(tmpRoot, "cplat")
	if err := os.MkdirAll(filepath.Join(pfDir, "impl"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "platform.toml"), []byte("name = \"cplat\"\nversion = \"0.1.0\"\nbp = \"cplat.bp\"\nimpl = [\"impl/a.c\"]\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	bp := `effect Dev
enum Status {
    Ok = 0,
}
entry fn app_main(d: mut Dev*;) -> Status
fn Dev.bad_nonneg() -> i64
    ensures result >= 0
`
	if err := os.WriteFile(filepath.Join(pfDir, "cplat.bp"), []byte(bp), 0o644); err != nil {
		t.Fatal(err)
	}
	implC := `#include "cplat.h"
struct batt_Dev { int dummy; };
int64_t batt_Dev_bad_nonneg(batt_arena *, const batt_Dev *) { return -1; }
int main(void) {
    batt_arena arena = batt_arena_init_growable(256);
    batt_Dev d = {0};
    batt_Status st = batt_app_main(&arena, &d);
    batt_arena_destroy(&arena);
    return (int)st;
}
`
	if err := os.WriteFile(filepath.Join(pfDir, "impl", "a.c"), []byte(implC), 0o644); err != nil {
		t.Fatal(err)
	}

	writeBT := func(name, src string) string {
		p := filepath.Join(tmpRoot, name)
		if err := os.WriteFile(p, []byte(src), 0o644); err != nil {
			t.Fatal(err)
		}
		return p
	}

	t.Run("requires_violation_at_call_site_and_unchecked", func(t *testing.T) {
		p := writeBT("req.bt", `platform cplat
fn need_pos(x: i64) -> i64
    requires x > 0
{
    return x
}
fn app_main(_: mut Dev*;) -> Status {
    let _v: i64 = need_pos(0)
    return Status.Ok
}
`)
		var out, errBuf bytes.Buffer
		code := Run([]string{"run", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 {
			t.Fatalf("expected non-zero exit on requires violation, got 0")
		}
		want := p + ":8: requires failed: need_pos (declared at " + p + ":3)"
		if !strings.Contains(errBuf.String(), want) {
			t.Fatalf("expected stderr to contain %q, got:\n%s", want, errBuf.String())
		}

		// With --unchecked, contract is skipped and program exits 0
		out.Reset()
		errBuf.Reset()
		code = Run([]string{"run", "--unchecked", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code != 0 {
			t.Fatalf("expected --unchecked to skip requires check (code %d): stderr=%s", code, errBuf.String())
		}

		// emit must not contain #line
		out.Reset()
		errBuf.Reset()
		if code := Run([]string{"emit", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf}); code != 0 {
			t.Fatalf("emit failed: %s", errBuf.String())
		}
		if strings.Contains(out.String(), "#line") {
			t.Fatalf("emit output must not contain #line directives")
		}
	})

	t.Run("ensures_violation", func(t *testing.T) {
		p := writeBT("ens.bt", `platform cplat
fn bad_ens() -> i64
    ensures result > 0
{
    return 0
}
fn app_main(_: mut Dev*;) -> Status {
    let _v: i64 = bad_ens()
    return Status.Ok
}
`)
		var out, errBuf bytes.Buffer
		code := Run([]string{"run", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 {
			t.Fatalf("expected non-zero exit on ensures violation, got 0")
		}
		want := p + ":3: ensures failed: bad_ens"
		if !strings.Contains(errBuf.String(), want) {
			t.Fatalf("expected stderr to contain %q, got:\n%s", want, errBuf.String())
		}
	})

	t.Run("refinement_violation_let_and_struct", func(t *testing.T) {
		p := writeBT("ref_let.bt", `platform cplat
type Pos = i64 where self > 0
fn app_main(_: mut Dev*;) -> Status {
    let _x: Pos = 0
    return Status.Ok
}
`)
		var out, errBuf bytes.Buffer
		code := Run([]string{"run", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 {
			t.Fatalf("expected non-zero exit on let refinement violation, got 0")
		}
		want := p + ":4: refinement failed: Pos"
		if !strings.Contains(errBuf.String(), want) {
			t.Fatalf("expected stderr to contain %q, got:\n%s", want, errBuf.String())
		}

		p2 := writeBT("ref_struct.bt", `platform cplat
type Pos = i64 where self > 0
struct Box { v: Pos }
fn app_main(_: mut Dev*;) -> Status {
    let _b: Box = Box { v: 0 }
    return Status.Ok
}
`)
		out.Reset()
		errBuf.Reset()
		code = Run([]string{"run", p2, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 {
			t.Fatalf("expected non-zero exit on struct literal refinement violation, got 0")
		}
		want2 := p2 + ":5: refinement failed: Pos"
		if !strings.Contains(errBuf.String(), want2) {
			t.Fatalf("expected stderr to contain %q, got:\n%s", want2, errBuf.String())
		}
	})

	t.Run("platform_op_ensures_violation", func(t *testing.T) {
		p := writeBT("op_ens.bt", `platform cplat
fn app_main(d: mut Dev*;) -> Status {
    let _n: i64 = d->bad_nonneg()
    return Status.Ok
}
`)
		var out, errBuf bytes.Buffer
		code := Run([]string{"run", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 {
			t.Fatalf("expected non-zero exit on platform op ensures violation, got 0")
		}
		want := p + ":3: ensures failed: Dev.bad_nonneg"
		if !strings.Contains(errBuf.String(), want) {
			t.Fatalf("expected stderr to contain %q, got:\n%s", want, errBuf.String())
		}
	})

	t.Run("ro_ptr_mut_slice_field_read_compiles_and_runs", func(t *testing.T) {
		p := writeBT("ro_buf.bt", `platform cplat
struct Buf {
    data: mut i64[],
}
fn peek_first(b: Buf*) -> i64
    requires b->data.len() > 0
{
    return b->data[0]
}
fn app_main(_: mut Dev*;) -> Status {
    let b: Buf* = new Buf { data: new [42] }
    let v: i64 = peek_first(b)
    if v == 42 {
        return Status.Ok
    }
    return Status.Ok
}
`)
		var out, errBuf bytes.Buffer
		code := Run([]string{"run", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code != 0 {
			t.Fatalf("expected clean build/run for ro-ptr mut slice field read (code %d): stderr=%s", code, errBuf.String())
		}
		if errBuf.Len() != 0 {
			t.Fatalf("expected zero compiler/runtime stderr, got:\n%s", errBuf.String())
		}
	})

	t.Run("no_contracts_skips_contracts_but_keeps_safety_checks", func(t *testing.T) {
		p := writeBT("nocontracts_oob.bt", `platform cplat
fn need_pos(x: i64) -> i64
    requires x > 0
{
    let a: i64[] = new [1, 2]
    return a[5]
}
fn app_main(_: mut Dev*;) -> Status {
    let _v: i64 = need_pos(0)
    return Status.Ok
}
`)
		// Default: fails on requires first (line 9)
		var out, errBuf bytes.Buffer
		code := Run([]string{"run", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 || !strings.Contains(errBuf.String(), "requires failed: need_pos") {
			t.Fatalf("expected requires failure in default run (code=%d): stderr=%s", code, errBuf.String())
		}

		// With --no-contracts: skips requires, still catches slice index out of bounds at line 6!
		out.Reset()
		errBuf.Reset()
		code = Run([]string{"run", "--no-contracts", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 {
			t.Fatalf("expected --no-contracts to still trap out-of-bounds access, got 0")
		}
		want := p + ":6: slice index out of bounds"
		if !strings.Contains(errBuf.String(), want) {
			t.Fatalf("expected stderr to contain %q, got:\n%s", want, errBuf.String())
		}
	})

	t.Run("overflow_and_div_by_zero_runtime_checks", func(t *testing.T) {
		cases := []struct {
			name    string
			body    string
			wantLine string
			wantMsg string
		}{
			{
				name: "add_overflow",
				body: `    let x: i64 = 9223372036854775807
    let _y: i64 = x + 1`,
				wantLine: "4",
				wantMsg:  "i64 addition overflow",
			},
			{
				name: "neg_overflow",
				body: `    let x: i64 = -9223372036854775807 - 1
    let _y: i64 = -x`,
				wantLine: "4",
				wantMsg:  "i64 negation overflow",
			},
			{
				name: "div_by_zero",
				body: `    let z: i64 = 0
    let _y: i64 = 10 / z`,
				wantLine: "4",
				wantMsg:  "division by zero",
			},
			{
				name: "mod_by_zero",
				body: `    let z: i64 = 0
    let _y: i64 = 10 % z`,
				wantLine: "4",
				wantMsg:  "division by zero",
			},
			{
				name: "div_overflow",
				body: `    let m: i64 = -9223372036854775807 - 1
    let _y: i64 = m / -1`,
				wantLine: "4",
				wantMsg:  "i64 division overflow",
			},
		}
		for _, tc := range cases {
			p := writeBT(tc.name+".bt", "platform cplat\nfn app_main(_: mut Dev*;) -> Status {\n"+tc.body+"\n    return Status.Ok\n}\n")
			var out, errBuf bytes.Buffer
			// Must still catch under --no-contracts as well as default
			code := Run([]string{"run", "--no-contracts", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
			if code == 0 {
				t.Fatalf("%s: expected non-zero exit under --no-contracts, got 0", tc.name)
			}
			want := p + ":" + tc.wantLine + ": " + tc.wantMsg
			if !strings.Contains(errBuf.String(), want) {
				t.Fatalf("%s: expected stderr to contain %q, got:\n%s", tc.name, want, errBuf.String())
			}
		}
	})
}

