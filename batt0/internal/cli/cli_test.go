package cli

import (
	"bytes"
	"os"
	"path/filepath"
	"strings"
	"testing"

	"batt0/internal/parser"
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

func TestVerifyWithFakeCBMC(t *testing.T) {
	root := repoRoot(t)
	examplesDir := filepath.Join(root, "examples")
	helloBT := filepath.Join(examplesDir, "hello", "hello.bt")

	// Fake cbmc script that prints args and exits 0
	fakeCBMC := filepath.Join(t.TempDir(), "fake_cbmc.sh")
	script := "#!/bin/sh\necho \"CBMC_ARGS: $*\"\nexit 0\n"
	if err := os.WriteFile(fakeCBMC, []byte(script), 0o755); err != nil {
		t.Fatal(err)
	}

	// Case 1: platform with mock
	var out, errBuf bytes.Buffer
	code := Run([]string{"verify", helloBT, "-P", examplesDir, "--cbmc", fakeCBMC, "--unwind", "8"}, IO{Stdout: &out, Stderr: &errBuf})
	if code != 0 {
		t.Fatalf("verify failed (code %d): %s", code, errBuf.String())
	}
	if !strings.Contains(out.String(), "scope: full program (with mock, modular)") || !strings.Contains(out.String(), "unwind=8") {
		t.Fatalf("unexpected verify output:\n%s", out.String())
	}

	// Case 2: platform without mock -> pure function only
	tmpPlat := t.TempDir()
	pfDir := filepath.Join(tmpPlat, "nomock")
	if err := os.MkdirAll(filepath.Join(pfDir, "impl"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "platform.toml"), []byte("name = \"nomock\"\nversion = \"0.1.0\"\nbp = \"nomock.bp\"\nimpl = [\"impl/a.c\"]\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "nomock.bp"), []byte("effect E\nenum S {\n    Ok = 0,\n}\nentry fn main_e(e: mut E*;) -> S\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "impl", "a.c"), []byte("int main(void){return 0;}\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	appBT := filepath.Join(tmpPlat, "app.bt")
	appSrc := "platform nomock\nfn pure_id(s: S) -> S {\n    return s\n}\nfn main_e(_: mut E*;) -> S {\n    return pure_id(S.Ok)\n}\n"
	if err := os.WriteFile(appBT, []byte(appSrc), 0o644); err != nil {
		t.Fatal(err)
	}

	out.Reset()
	errBuf.Reset()
	code = Run([]string{"verify", appBT, "-P", tmpPlat, "--cbmc", fakeCBMC}, IO{Stdout: &out, Stderr: &errBuf})
	if code != 0 {
		t.Fatalf("verify (no mock) failed (code %d): %s", code, errBuf.String())
	}
	if !strings.Contains(out.String(), "scope: pure functions only") || !strings.Contains(out.String(), "pure_id") {
		t.Fatalf("unexpected verify (no mock) output:\n%s", out.String())
	}
}

func TestLocRunAndVerify(t *testing.T) {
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

	// Verify with real CBMC if available
	out.Reset()
	errBuf.Reset()
	code = Run([]string{"verify", locBT, "-P", examplesDir}, IO{Stdout: &out, Stderr: &errBuf})
	if code != 0 {
		t.Fatalf("loc verify failed (code %d): stdout=%s stderr=%s", code, out.String(), errBuf.String())
	}
	if !strings.Contains(out.String(), "VERIFICATION SUCCESSFUL") {
		t.Fatalf("expected VERIFICATION SUCCESSFUL, got:\n%s", out.String())
	}
}

func TestVerifyLoopInvariantWithRealCBMC(t *testing.T) {
	tmpPlat := t.TempDir()
	pfDir := filepath.Join(tmpPlat, "invtest")
	if err := os.MkdirAll(filepath.Join(pfDir, "impl"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "platform.toml"), []byte("name = \"invtest\"\nversion = \"0.1.0\"\nbp = \"invtest.bp\"\nimpl = [\"impl/a.c\"]\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "invtest.bp"), []byte("effect E\nenum S {\n    Ok = 0,\n}\nentry fn main_e(e: mut E*;) -> S\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "impl", "a.c"), []byte("int main(void){return 0;}\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	appBT := filepath.Join(tmpPlat, "app.bt")
	appSrc := `platform invtest

fn count_up(n: i64) -> i64
    requires n >= 0 && n <= 1000000
    ensures result >= 0 && result <= n
{
    let mut i: i64 = 0
    let mut c: i64 = 0
    while i < n
        invariant i >= 0 && i <= n
        invariant c >= 0 && c <= i
    {
        c = c + 1
        i = i + 1
    }
    return c
}

fn main_e(_: mut E*;) -> S {
    let x: i64 = count_up(10)
    if x == 10 {
        return S.Ok
    }
    return S.Ok
}
`
	if err := os.WriteFile(appBT, []byte(appSrc), 0o644); err != nil {
		t.Fatal(err)
	}

	var out, errBuf bytes.Buffer
	code := Run([]string{"verify", appBT, "-P", tmpPlat, "--timeout", "10"}, IO{Stdout: &out, Stderr: &errBuf})
	if code != 0 {
		t.Fatalf("loop invariant verify failed (code %d): stdout=%s stderr=%s", code, out.String(), errBuf.String())
	}
	if !strings.Contains(out.String(), "VERIFICATION SUCCESSFUL") {
		t.Fatalf("expected VERIFICATION SUCCESSFUL, got:\n%s", out.String())
	}
}

func TestSlowHintForSingleLoop(t *testing.T) {
	src := `platform p
fn loop_only(n: i64) -> i64 {
    let mut i: i64 = 0
    while i < n {
        i = i + 1
    }
    return i
}
`
	tmp := t.TempDir()
	btPath := filepath.Join(tmp, "a.bt")
	if err := os.WriteFile(btPath, []byte(src), 0o644); err != nil {
		t.Fatal(err)
	}
	sf, err := parser.ParseSource(btPath, src)
	if err != nil {
		t.Fatal(err)
	}
	var buf bytes.Buffer
	printSlowHints(&buf, "loop_only", sf.Funcs[0], false)
	if !strings.Contains(buf.String(), "loop without `invariant`") ||
		!strings.Contains(buf.String(), "add a loop `invariant`") {
		t.Fatalf("expected single-loop invariant hint, got:\n%s", buf.String())
	}
}

func TestArenaKeepAndMutPtrRunAndVerify(t *testing.T) {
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

	// 2. Verify pure functions with real CBMC
	out.Reset()
	errBuf.Reset()
	code = Run([]string{"verify", appBT, "-P", tmpPlat}, IO{Stdout: &out, Stderr: &errBuf})
	if code != 0 {
		t.Fatalf("arenatest verify failed (code %d): stdout=%s stderr=%s", code, out.String(), errBuf.String())
	}
	if !strings.Contains(out.String(), "VERIFICATION SUCCESSFUL") {
		t.Fatalf("expected VERIFICATION SUCCESSFUL, got:\n%s", out.String())
	}
}

func TestSliceRunAndVerify(t *testing.T) {
	tmpPlat := t.TempDir()
	pfDir := filepath.Join(tmpPlat, "slicetest")
	if err := os.MkdirAll(filepath.Join(pfDir, "impl"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "platform.toml"), []byte("name = \"slicetest\"\nversion = \"0.1.0\"\nbp = \"slicetest.bp\"\nimpl = [\"impl/a.c\"]\n[verify]\nunwind = 6\n"), 0o644); err != nil {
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

	// 2. Verify pure functions with real CBMC
	out.Reset()
	errBuf.Reset()
	code = Run([]string{"verify", appBT, "-P", tmpPlat}, IO{Stdout: &out, Stderr: &errBuf})
	if code != 0 {
		t.Fatalf("slicetest verify failed (code %d): stdout=%s stderr=%s", code, out.String(), errBuf.String())
	}
	if !strings.Contains(out.String(), "VERIFICATION SUCCESSFUL") {
		t.Fatalf("expected VERIFICATION SUCCESSFUL, got:\n%s", out.String())
	}
}

func TestModulesHeaderDirAliasPlatformAndCBMC(t *testing.T) {
	tmpRoot := t.TempDir()
	pfDir := filepath.Join(tmpRoot, "modplat")
	if err := os.MkdirAll(filepath.Join(pfDir, "impl"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.MkdirAll(filepath.Join(pfDir, "modules"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "platform.toml"), []byte("name = \"modplat\"\nversion = \"0.1.0\"\nbp = \"modplat.bp\"\nimpl = [\"impl/a.c\"]\n[verify]\nunwind = 6\n"), 0o644); err != nil {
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

	// 2. Verify module pure functions with real CBMC
	out.Reset()
	errBuf.Reset()
	code = Run([]string{"verify", appBT, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
	if code != 0 {
		t.Fatalf("modplat verify failed (code %d): stdout=%s stderr=%s", code, out.String(), errBuf.String())
	}
	if !strings.Contains(out.String(), "calc.eval_tok") || !strings.Contains(out.String(), "VERIFICATION SUCCESSFUL") {
		t.Fatalf("expected calc.eval_tok verification success, got:\n%s", out.String())
	}

	// 3. Error case: calling private module function from app.bt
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

func TestTextBuilderAndMethodsRunAndVerify(t *testing.T) {
	tmpRoot := t.TempDir()
	pfDir := filepath.Join(tmpRoot, "txtplat")
	if err := os.MkdirAll(filepath.Join(pfDir, "impl"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "platform.toml"), []byte("name = \"txtplat\"\nversion = \"0.1.0\"\nbp = \"txtplat.bp\"\nimpl = [\"impl/a.c\"]\n[verify]\nunwind = 6\n"), 0o644); err != nil {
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

	// 2. Verify all pure functions & methods with real CBMC
	out.Reset()
	errBuf.Reset()
	code = Run([]string{"verify", appBT, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
	if code != 0 {
		t.Fatalf("txtplat verify failed (code %d): stdout=%s stderr=%s", code, out.String(), errBuf.String())
	}
	if !strings.Contains(out.String(), "buf.Builder.push_byte") || !strings.Contains(out.String(), "VERIFICATION SUCCESSFUL") {
		t.Fatalf("expected Builder method verification success, got:\n%s", out.String())
	}
}

func TestRecursiveASTTypesRunAndVerify(t *testing.T) {
	tmpRoot := t.TempDir()
	pfDir := filepath.Join(tmpRoot, "astplat")
	if err := os.MkdirAll(filepath.Join(pfDir, "impl"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "platform.toml"), []byte("name = \"astplat\"\nversion = \"0.1.0\"\nbp = \"astplat.bp\"\nimpl = [\"impl/a.c\"]\n[verify]\nunwind = 4\n"), 0o644); err != nil {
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

	// 2. Verify recursive AST pure functions with real CBMC (must not fail with dead object)
	out.Reset()
	errBuf.Reset()
	code = Run([]string{"verify", appBT, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
	if code != 0 {
		t.Fatalf("astplat verify failed (code %d): stdout=%s stderr=%s", code, out.String(), errBuf.String())
	}
	if !strings.Contains(out.String(), "max_len=2") || !strings.Contains(out.String(), "max_depth=2") {
		t.Fatalf("expected max_len=2 and max_depth=2 in verify output, got:\n%s", out.String())
	}
	if !strings.Contains(out.String(), "miniast.eval_expr") || !strings.Contains(out.String(), "partial") || !strings.Contains(out.String(), "VERIFICATION SUCCESSFUL (pure functions only)") {
		t.Fatalf("expected recursive AST partial verification success, got:\n%s", out.String())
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

func TestVerifyMaxLenDisplayAndOverride(t *testing.T) {
	tmpRoot := t.TempDir()
	pfDir := filepath.Join(tmpRoot, "lenplat")
	if err := os.MkdirAll(filepath.Join(pfDir, "impl"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "platform.toml"), []byte("name = \"lenplat\"\nversion = \"0.1.0\"\nbp = \"lenplat.bp\"\nimpl = [\"impl/a.c\"]\n[verify]\nunwind = 4\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	bp := `effect Out
enum Status {
    Ok = 0,
}
entry fn app_main(_: mut Out*;) -> Status
`
	if err := os.WriteFile(filepath.Join(pfDir, "lenplat.bp"), []byte(bp), 0o644); err != nil {
		t.Fatal(err)
	}
	implC := `#include "lenplat.h"
struct batt_Out { int dummy; };
int main(void) { return 0; }
`
	if err := os.WriteFile(filepath.Join(pfDir, "impl", "a.c"), []byte(implC), 0o644); err != nil {
		t.Fatal(err)
	}

	btPath := filepath.Join(tmpRoot, "app.bt")
	btSrc := `platform lenplat
fn check_len(s: text) -> i64
    ensures result < 3
{
    return s.len()
}
fn app_main(_: mut Out*;) -> Status {
    return Status.Ok
}
`
	if err := os.WriteFile(btPath, []byte(btSrc), 0o644); err != nil {
		t.Fatal(err)
	}

	// Default max_len=2: ensures result < 3 passes and prints max_len=2
	var out, errBuf bytes.Buffer
	code := Run([]string{"verify", btPath, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
	if code != 0 {
		t.Fatalf("verify (default max_len=2) failed (code %d): stdout=%s stderr=%s", code, out.String(), errBuf.String())
	}
	if !strings.Contains(out.String(), "max_len=2") {
		t.Fatalf("expected max_len=2 in verify output, got:\n%s", out.String())
	}

	// Override --max-len 3: s.len() == 3 violates ensures result < 3 and prints max_len=3
	out.Reset()
	errBuf.Reset()
	code = Run([]string{"verify", "--max-len", "3", btPath, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
	if code == 0 {
		t.Fatalf("expected verify (--max-len 3) to fail when s.len() == 3, got PASS:\n%s", out.String())
	}
	if !strings.Contains(out.String(), "max_len=3") {
		t.Fatalf("expected max_len=3 in verify output, got:\n%s", out.String())
	}
}

func TestVerifyErrorSourceLocations(t *testing.T) {
	tmpRoot := t.TempDir()
	pfDir := filepath.Join(tmpRoot, "locplat")
	if err := os.MkdirAll(filepath.Join(pfDir, "impl"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "platform.toml"), []byte("name = \"locplat\"\nversion = \"0.1.0\"\nbp = \"locplat.bp\"\nimpl = [\"impl/a.c\"]\n[build]\ncflags = [\"-Wall\", \"-Wextra\"]\n[verify]\nunwind = 4\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	bp := `effect Out
enum Status {
    Ok = 0,
}
entry fn app_main(_: mut Out*;) -> Status
`
	if err := os.WriteFile(filepath.Join(pfDir, "locplat.bp"), []byte(bp), 0o644); err != nil {
		t.Fatal(err)
	}
	implC := `#include "locplat.h"
struct batt_Out { int dummy; };
int main(void) { return 0; }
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

	t.Run("out_of_bounds_and_verbose", func(t *testing.T) {
		p := writeBT("oob.bt", `platform locplat
fn bad_idx(a: i64[]) -> i64 {
    let i: i64 = 5
    return a[i]
}
fn app_main(_: mut Out*;) -> Status {
    return Status.Ok
}
`)
		var out, errBuf bytes.Buffer
		code := Run([]string{"verify", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 {
			t.Fatalf("expected failure, got PASS:\n%s", out.String())
		}
		locPrefix := p + ":4:"
		if !strings.Contains(out.String(), locPrefix) || !strings.Contains(out.String(), "slice index out of bounds") {
			t.Fatalf("expected %q and slice index out of bounds, got:\n%s", locPrefix, out.String())
		}
		if strings.Count(out.String(), locPrefix) != 1 {
			t.Fatalf("expected deduplicated single report for %q, got:\n%s", locPrefix, out.String())
		}
		if strings.Contains(out.String(), `"cProverStatus"`) {
			t.Fatalf("did not expect raw CBMC JSON output without --verbose, got:\n%s", out.String())
		}

		// With --verbose, raw CBMC output should be included
		out.Reset()
		errBuf.Reset()
		code = Run([]string{"verify", "--verbose", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 {
			t.Fatalf("expected failure with --verbose, got PASS")
		}
		if !strings.Contains(out.String(), `"cProverStatus"`) {
			t.Fatalf("expected raw CBMC JSON output with --verbose, got:\n%s", out.String())
		}

		// Also verify emit has no #line directives
		out.Reset()
		errBuf.Reset()
		code = Run([]string{"emit", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code != 0 {
			t.Fatalf("emit failed: %s", errBuf.String())
		}
		if strings.Contains(out.String(), "#line") {
			t.Fatalf("emit output must not contain #line directives")
		}
		out.Reset()
		errBuf.Reset()
		code = Run([]string{"emit", filepath.Join(pfDir, "locplat.bp")}, IO{Stdout: &out, Stderr: &errBuf})
		if code != 0 {
			t.Fatalf("emit .bp failed: %s", errBuf.String())
		}
		if strings.Contains(out.String(), "#line") {
			t.Fatalf("emit .bp output must not contain #line directives")
		}
	})

	t.Run("requires_violation", func(t *testing.T) {
		p := writeBT("req.bt", `platform locplat
fn need_pos(x: i64) -> i64
    requires x > 0
{
    return x
}
fn caller() -> i64 {
    return need_pos(0)
}
fn app_main(_: mut Out*;) -> Status {
    return Status.Ok
}
`)
		var out, errBuf bytes.Buffer
		code := Run([]string{"verify", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 {
			t.Fatalf("expected requires failure, got PASS:\n%s", out.String())
		}
		want := p + ":3: requires failed"
		if !strings.Contains(out.String(), want) {
			t.Fatalf("expected %q in output, got:\n%s", want, out.String())
		}
	})

	t.Run("ensures_violation", func(t *testing.T) {
		p := writeBT("ens.bt", `platform locplat
fn bad_ens(x: i64) -> i64
    ensures result > 0
{
    return 0
}
fn app_main(_: mut Out*;) -> Status {
    return Status.Ok
}
`)
		var out, errBuf bytes.Buffer
		code := Run([]string{"verify", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 {
			t.Fatalf("expected ensures failure, got PASS:\n%s", out.String())
		}
		want := p + ":3: ensures failed"
		if !strings.Contains(out.String(), want) {
			t.Fatalf("expected %q in output, got:\n%s", want, out.String())
		}
	})

	t.Run("refinement_violation", func(t *testing.T) {
		p := writeBT("ref.bt", `platform locplat
type Pos = i64 where self > 0
fn bad_ref() -> Pos {
    let x: Pos = 0
    return x
}
fn app_main(_: mut Out*;) -> Status {
    return Status.Ok
}
`)
		var out, errBuf bytes.Buffer
		code := Run([]string{"verify", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 {
			t.Fatalf("expected refinement failure, got PASS:\n%s", out.String())
		}
		want := p + ":4: refinement failed"
		if !strings.Contains(out.String(), want) {
			t.Fatalf("expected %q in output, got:\n%s", want, out.String())
		}
	})

	t.Run("signed_overflow", func(t *testing.T) {
		p := writeBT("ovf.bt", `platform locplat
fn bad_add(a: i64) -> i64 {
    return a + 1
}
fn app_main(_: mut Out*;) -> Status {
    return Status.Ok
}
`)
		var out, errBuf bytes.Buffer
		code := Run([]string{"verify", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 {
			t.Fatalf("expected overflow failure, got PASS:\n%s", out.String())
		}
		wantLoc := p + ":3:"
		if !strings.Contains(out.String(), wantLoc) || !strings.Contains(out.String(), "overflow") {
			t.Fatalf("expected %q and overflow in output, got:\n%s", wantLoc, out.String())
		}
	})

	t.Run("module_function_failure", func(t *testing.T) {
		modDir := filepath.Join(tmpRoot, "modcase")
		if err := os.MkdirAll(modDir, 0o755); err != nil {
			t.Fatal(err)
		}
		bhPath := filepath.Join(modDir, "helper.bh")
		if err := os.WriteFile(bhPath, []byte("fn bad_mod(a: i64[]) -> i64\n"), 0o644); err != nil {
			t.Fatal(err)
		}
		btModPath := filepath.Join(modDir, "helper.bt")
		if err := os.WriteFile(btModPath, []byte("fn bad_mod(a: i64[]) -> i64 {\n    return a[9]\n}\n"), 0o644); err != nil {
			t.Fatal(err)
		}
		mainPath := filepath.Join(modDir, "main.bt")
		if err := os.WriteFile(mainPath, []byte("platform locplat\nuse helper as h\nfn app_main(_: mut Out*;) -> Status {\n    return Status.Ok\n}\n"), 0o644); err != nil {
			t.Fatal(err)
		}
		var out, errBuf bytes.Buffer
		code := Run([]string{"verify", mainPath, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 {
			t.Fatalf("expected module failure, got PASS:\n%s", out.String())
		}
		want := btModPath + ":2: slice index out of bounds"
		if !strings.Contains(out.String(), want) {
			t.Fatalf("expected %q in output, got:\n%s", want, out.String())
		}
	})

	t.Run("loop_invariant_failure", func(t *testing.T) {
		p := writeBT("inv.bt", `platform locplat
fn bad_loop(n: i64) -> i64
    requires n >= 0 && n <= 10
{
    let mut i: i64 = 0
    while i < n
        invariant i >= 0 && i < n
    {
        i = i + 1
    }
    return i
}
fn app_main(_: mut Out*;) -> Status {
    return Status.Ok
}
`)
		var out, errBuf bytes.Buffer
		code := Run([]string{"verify", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 {
			t.Fatalf("expected loop invariant failure, got PASS:\n%s", out.String())
		}
		wantLoc := p + ":6:"
		if !strings.Contains(out.String(), wantLoc) {
			t.Fatalf("expected %q in output, got:\n%s", wantLoc, out.String())
		}
	})
}

func TestRecursiveContractVerification(t *testing.T) {
	tmpRoot := t.TempDir()
	pfDir := filepath.Join(tmpRoot, "recplat")
	if err := os.MkdirAll(filepath.Join(pfDir, "impl"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.MkdirAll(filepath.Join(pfDir, "mock"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(pfDir, "platform.toml"), []byte("name = \"recplat\"\nversion = \"0.1.0\"\nbp = \"recplat.bp\"\nimpl = [\"impl/a.c\"]\n[verify]\nunwind = 4\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	bp := `effect Out
enum Status {
    Ok = 0,
}
entry fn app_main(_: mut Out*;) -> Status
`
	if err := os.WriteFile(filepath.Join(pfDir, "recplat.bp"), []byte(bp), 0o644); err != nil {
		t.Fatal(err)
	}
	implC := `#include "recplat.h"
struct batt_Out { int dummy; };
int main(void) { return 0; }
`
	if err := os.WriteFile(filepath.Join(pfDir, "impl", "a.c"), []byte(implC), 0o644); err != nil {
		t.Fatal(err)
	}
	mockPath := filepath.Join(pfDir, "mock", "m.c")
	mockC := `#include "recplat.h"
struct batt_Out { int dummy; };
int main(void) {
    uint8_t buf[512];
    batt_arena arena = batt_arena_init_fixed(buf, sizeof(buf));
    batt_Out out = {0};
    (void)batt_app_main(&arena, &out);
    return 0;
}
`
	if err := os.WriteFile(mockPath, []byte(mockC), 0o644); err != nil {
		t.Fatal(err)
	}

	writeBT := func(name, src string) string {
		p := filepath.Join(tmpRoot, name)
		if err := os.WriteFile(p, []byte(src), 0o644); err != nil {
			t.Fatal(err)
		}
		return p
	}

	t.Run("height_unsound_fails_and_saturated_passes_independent_of_unwind", func(t *testing.T) {
		bad := writeBT("height_bad.bt", `platform recplat
struct Pair { l: Expr*, r: Expr* }
enum Expr { Num(i64), Add(Pair) }
fn height(e: Expr*) -> i64
    ensures result <= 3
{
    match *e {
        Expr.Num(_) => {
            return 1
        }
        Expr.Add(p) => {
            let h: i64 = height(p.l)
            return h + 1
        }
    }
}
fn app_main(_: mut Out*;) -> Status {
    return Status.Ok
}
`)
		var out, errBuf bytes.Buffer
		code := Run([]string{"verify", bad, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 {
			t.Fatalf("expected height with ensures result <= 3 to FAIL, got PASS:\n%s", out.String())
		}
		if !strings.Contains(out.String(), "partial") || !strings.Contains(out.String(), "VERIFICATION FAILED") {
			t.Fatalf("expected partial FAIL summary, got:\n%s", out.String())
		}

		good := writeBT("height_good.bt", `platform recplat
struct Pair { l: Expr*, r: Expr* }
enum Expr { Num(i64), Add(Pair) }
fn height(e: Expr*) -> i64
    ensures result >= 1 && result <= 3
{
    match *e {
        Expr.Num(_) => {
            return 1
        }
        Expr.Add(p) => {
            let h: i64 = height(p.l)
            if h >= 3 {
                return 3
            }
            return h + 1
        }
    }
}
fn app_main(_: mut Out*;) -> Status {
    return Status.Ok
}
`)
		for _, unwind := range []string{"1", "8"} {
			out.Reset()
			errBuf.Reset()
			code = Run([]string{"verify", "--unwind", unwind, good, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
			if code != 0 {
				t.Fatalf("expected saturated height to PASS with --unwind %s (code %d):\n%s\n%s", unwind, code, out.String(), errBuf.String())
			}
			if !strings.Contains(out.String(), "PASS (partial,") || !strings.Contains(out.String(), "VERIFICATION SUCCESSFUL (pure functions only)") {
				t.Fatalf("unexpected output for --unwind %s:\n%s", unwind, out.String())
			}
		}
	})

	t.Run("mutual_recursion_passes_with_contract", func(t *testing.T) {
		p := writeBT("mutual.bt", `platform recplat
fn step_a(n: i64) -> i64
    requires n >= 0 && n <= 100
    ensures result >= 0 && result <= 100
{
    if n == 0 {
        return 0
    }
    return step_b(n - 1)
}
fn step_b(n: i64) -> i64
    requires n >= 0 && n <= 100
    ensures result >= 0 && result <= 100
{
    if n == 0 {
        return 1
    }
    return step_a(n - 1)
}
fn app_main(_: mut Out*;) -> Status {
    return Status.Ok
}
`)
		var out, errBuf bytes.Buffer
		code := Run([]string{"verify", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code != 0 {
			t.Fatalf("expected mutual recursion to PASS (code %d):\n%s\n%s", code, out.String(), errBuf.String())
		}
		if strings.Count(out.String(), "PASS (partial,") != 2 {
			t.Fatalf("expected both mutual recursive functions to report partial PASS, got:\n%s", out.String())
		}
	})

	t.Run("mut_slice_loop_not_summarized_catches_oob", func(t *testing.T) {
		p := writeBT("fill_oob.bt", `platform recplat
fn fill(buf: mut i64[], v: i64) -> i64
    ensures result == 0
{
    let mut i: i64 = 0
    while i < buf.len() {
        buf[i] = v
        i = i + 1
    }
    return 0
}
fn app_main(_: mut Out*;) -> Status {
    let buf: mut i64[] = new [0, 0, 0]
    let _r: i64 = fill(#buf, 9)
    let _x: i64 = buf[buf[0]]
    return Status.Ok
}
`)
		var out, errBuf bytes.Buffer
		code := Run([]string{"verify", "--mock", mockPath, p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 {
			t.Fatalf("expected fill + buf[buf[0]] to FAIL with mock, got PASS:\n%s", out.String())
		}
		if !strings.Contains(out.String(), "slice index out of bounds") || !strings.Contains(out.String(), "VERIFICATION FAILED") {
			t.Fatalf("expected slice index out of bounds failure, got:\n%s", out.String())
		}
	})

	t.Run("recursive_call_requires_violation_fails", func(t *testing.T) {
		p := writeBT("rec_req.bt", `platform recplat
fn bad_rec(n: i64) -> i64
    requires n >= 0
    ensures result >= 0
{
    if n == 0 {
        return 0
    }
    return bad_rec(n - 2)
}
fn app_main(_: mut Out*;) -> Status {
    return Status.Ok
}
`)
		var out, errBuf bytes.Buffer
		code := Run([]string{"verify", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 {
			t.Fatalf("expected recursive requires violation to FAIL, got PASS:\n%s", out.String())
		}
		if !strings.Contains(out.String(), "requires failed: bad_rec") || !strings.Contains(out.String(), "VERIFICATION FAILED") {
			t.Fatalf("expected requires failed: bad_rec, got:\n%s", out.String())
		}
	})

	t.Run("mut_recursive_is_unverified_and_incomplete", func(t *testing.T) {
		p := writeBT("rec_mut.bt", `platform recplat
fn walk_mut(p: mut i64*, n: i64) {
    if n <= 0 {
        return
    }
    *p = *p + 1
    walk_mut(#p, n - 1)
}
fn app_main(_: mut Out*;) -> Status {
    let p: mut i64* = new 0
    walk_mut(#p, 3)
    return Status.Ok
}
`)
		var out, errBuf bytes.Buffer
		code := Run([]string{"verify", "--mock", mockPath, p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 {
			t.Fatalf("expected non-zero exit for VERIFICATION INCOMPLETE, got 0:\n%s", out.String())
		}
		if !strings.Contains(out.String(), "UNVERIFIED (recursive function with mut parameter)") ||
			!strings.Contains(out.String(), "main             ... UNVERIFIED") ||
			!strings.Contains(out.String(), "VERIFICATION INCOMPLETE") {
			t.Fatalf("expected walk_mut and main UNVERIFIED + VERIFICATION INCOMPLETE, got:\n%s", out.String())
		}
	})

	t.Run("continues_after_first_failure", func(t *testing.T) {
		p := writeBT("continue.bt", `platform recplat
fn first_bad(x: i64) -> i64
    ensures result > 0
{
    return 0
}
fn second_ok(x: i64) -> i64
    requires x >= 0 && x <= 10
    ensures result >= 0
{
    return x
}
fn app_main(_: mut Out*;) -> Status {
    return Status.Ok
}
`)
		var out, errBuf bytes.Buffer
		code := Run([]string{"verify", p, "-P", tmpRoot}, IO{Stdout: &out, Stderr: &errBuf})
		if code == 0 {
			t.Fatalf("expected overall FAIL, got PASS:\n%s", out.String())
		}
		if !strings.Contains(out.String(), "first_bad") ||
			!strings.Contains(out.String(), "second_ok") ||
			!strings.Contains(out.String(), "1 passed, 1 failed") ||
			!strings.Contains(out.String(), "VERIFICATION FAILED") {
			t.Fatalf("expected verification to continue to second_ok and report summary, got:\n%s", out.String())
		}
	})
}
