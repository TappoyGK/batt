package checker

import (
	"strings"
	"testing"

	"batt0/internal/parser"
)

const sampleBP = `effect E
type Pure

enum Status {
    Ok = 0,
    Err = 1,
}

entry fn run(e: mut E;) -> Status

fn E.name() -> text
fn E.#write(s: text)
`

func checkPair(t *testing.T, bp, bt string) (*CheckedProgram, error) {
	t.Helper()
	pf, err := parser.ParsePlatform("test.bp", bp)
	if err != nil {
		t.Fatalf("ParsePlatform failed: %v", err)
	}
	sf, err := parser.ParseSource("test.bt", bt)
	if err != nil {
		t.Fatalf("ParseSource failed: %v", err)
	}
	return Check(pf, sf)
}

func TestCheckValidPrograms(t *testing.T) {
	validCases := []string{
		`platform test
fn run(e: mut E;) -> Status {
    e->#write("hello")
    return Status.Ok
}`,
		`platform test
fn run(e: mut E;) -> Status {
    (*e).#write("hello")
    return Status.Ok
}`,
		`platform test
fn run(_: mut E;) -> Status {
    return Status.Ok
}`,
		`platform test
fn helper(e: mut E; msg: text) {
    e->#write(msg)
}
fn run(e: mut E;) -> Status {
    helper(e; "hello")
    return Status.Ok
}`,
	}
	for i, bt := range validCases {
		if _, err := checkPair(t, sampleBP, bt); err != nil {
			t.Errorf("case %d: unexpected error: %v", i, err)
		}
	}
}

func TestCheckTypeAndEffectErrors(t *testing.T) {
	cases := []struct {
		name    string
		bt      string
		wantSub string
	}{
		{
			name: "direct select on mut ref",
			bt: `platform test
fn run(e: mut E;) -> Status {
    e.#write("x")
    return Status.Ok
}`,
			wantSub: "direct selection",
		},
		{
			name: "missing hash on mutating op",
			bt: `platform test
fn run(e: mut E;) -> Status {
    e->write("x")
    return Status.Ok
}`,
			wantSub: "'#'",
		},
		{
			name: "arg type mismatch",
			bt: `platform test
fn run(e: mut E;) -> Status {
    e->#write(Status.Ok)
    return Status.Ok
}`,
			wantSub: "type mismatch",
		},
		{
			name: "deref void call",
			bt: `platform test
fn run(e: mut E;) -> Status {
    e->#write(*e->#write("x"))
    return Status.Ok
}`,
			wantSub: "void call",
		},
		{
			name: "unused effect param",
			bt: `platform test
fn run(e: mut E;) -> Status {
    return Status.Ok
}`,
			wantSub: "unused effect parameter",
		},
		{
			name: "effect param on right side of semi",
			bt: `platform test
fn bad(e: mut E) {
    e->#write("x")
}
fn run(_: mut E;) -> Status {
    return Status.Ok
}`,
			wantSub: "before ';'",
		},
		{
			name: "pure param on left side of semi",
			bt: `platform test
fn bad(s: text;) {
    return
}
fn run(_: mut E;) -> Status {
    return Status.Ok
}`,
			wantSub: "only effect types",
		},
		{
			name: "blank ident referenced in expr",
			bt: `platform test
fn run(_: mut E;) -> Status {
    _->#write("x")
    return Status.Ok
}`,
			wantSub: "blank identifier",
		},
		{
			name: "missing return statement",
			bt: `platform test
fn run(e: mut E;) -> Status {
    e->#write("x")
}`,
			wantSub: "must end with a return statement",
		},
	}

	for _, tc := range cases {
		_, err := checkPair(t, sampleBP, tc.bt)
		if err == nil {
			t.Errorf("%s: expected error containing %q, got nil", tc.name, tc.wantSub)
			continue
		}
		if !strings.Contains(err.Error(), tc.wantSub) {
			t.Errorf("%s: error %q does not contain %q", tc.name, err.Error(), tc.wantSub)
		}
	}
}

func TestCheckPlatformErrors(t *testing.T) {
	dupOpBP := `effect E
fn E.op()
fn E.#op()
`
	pf, err := parser.ParsePlatform("dup.bp", dupOpBP)
	if err != nil {
		t.Fatalf("parse failed: %v", err)
	}
	if _, err := Check(pf, nil); err == nil {
		t.Errorf("expected error for duplicate op with/without #")
	}

	dupEnumBP := `enum S {
    A = 0,
    B = 0,
}
`
	pf2, err := parser.ParsePlatform("dup_enum.bp", dupEnumBP)
	if err != nil {
		t.Fatalf("parse failed: %v", err)
	}
	if _, err := Check(pf2, nil); err == nil {
		t.Errorf("expected error for duplicate enum integer value")
	}
}

func TestCheckMatchExhaustivenessAndContracts(t *testing.T) {
	valid := `platform test
fn calc(x: i64) -> i64
    requires x >= 0
    ensures result >= x
{
    let mut y: i64 = x
    if y == 0 {
        y = 1
    } else {
        y = y + 1
    }
    return y
}
fn run(e: mut E;) -> Status {
    let s: Status = Status.Ok
    match s {
        Status.Ok => {
            e->#write("ok")
            return Status.Ok
        }
        Status.Err => {
            e->#write("err")
            return Status.Err
        }
    }
}
`
	if _, err := checkPair(t, sampleBP, valid); err != nil {
		t.Fatalf("unexpected error for valid match/contracts: %v", err)
	}

	cases := []struct {
		name    string
		bt      string
		wantSub string
	}{
		{
			name: "non-exhaustive match",
			bt: `platform test
fn run(_: mut E;) -> Status {
    let s: Status = Status.Ok
    match s {
        Status.Ok => {
            return Status.Ok
        }
    }
    return Status.Err
}`,
			wantSub: "non-exhaustive match",
		},
		{
			name: "duplicate match arm",
			bt: `platform test
fn run(_: mut E;) -> Status {
    let s: Status = Status.Ok
    match s {
        Status.Ok => {
            return Status.Ok
        }
        Status.Ok => {
            return Status.Err
        }
    }
}`,
			wantSub: "duplicate match arm",
		},
		{
			name: "assign to immutable let",
			bt: `platform test
fn run(_: mut E;) -> Status {
    let x: i64 = 1
    x = 2
    return Status.Ok
}`,
			wantSub: "immutable variable",
		},
		{
			name: "result inside requires",
			bt: `platform test
fn f(x: i64) -> i64
    requires result > 0
{
    return x
}
fn run(_: mut E;) -> Status {
    return Status.Ok
}`,
			wantSub: "ensures clause",
		},
		{
			name: "effect op inside contract",
			bt: `platform test
fn run(e: mut E;) -> Status
    requires e->name().len() >= 0
{
    e->#write("x")
    return Status.Ok
}`,
			wantSub: "cannot be called inside a contract",
		},
		{
			name: "bind effect to let",
			bt: `platform test
fn run(e: mut E;) -> Status {
    let x = e
    return Status.Ok
}`,
			wantSub: "effect type",
		},
	}

	for _, tc := range cases {
		_, err := checkPair(t, sampleBP, tc.bt)
		if err == nil {
			t.Errorf("%s: expected error containing %q, got nil", tc.name, tc.wantSub)
			continue
		}
		if !strings.Contains(err.Error(), tc.wantSub) {
			t.Errorf("%s: error %q does not contain %q", tc.name, err.Error(), tc.wantSub)
		}
	}
}

func TestCheckRefinedTypes(t *testing.T) {
	valid := `platform test
type LineCount = i64 where self >= 0
type NonEmptyLineCount = LineCount where self > 0

fn inc(n: LineCount) -> NonEmptyLineCount {
    return n + 1
}

fn run(_: mut E;) -> Status {
    let a: LineCount = 0
    let b: NonEmptyLineCount = inc(a)
    let c: i64 = b + 1
    if c > 0 {
        return Status.Ok
    }
    return Status.Err
}
`
	if _, err := checkPair(t, sampleBP, valid); err != nil {
		t.Fatalf("unexpected error for valid refined types: %v", err)
	}

	cases := []struct {
		name    string
		bt      string
		wantSub string
	}{
		{
			name: "self outside where",
			bt: `platform test
fn run(_: mut E;) -> Status {
    let x: i64 = self
    return Status.Ok
}`,
			wantSub: "where clause",
		},
		{
			name: "refine effect type",
			bt: `platform test
type BadE = E where true
fn run(_: mut E;) -> Status {
    return Status.Ok
}`,
			wantSub: "cannot refine opaque or effect type",
		},
		{
			name: "cyclic refined type",
			bt: `platform test
type A = B where true
type B = A where true
fn run(_: mut E;) -> Status {
    return Status.Ok
}`,
			wantSub: "cyclic refined type",
		},
		{
			name: "non-bool where predicate",
			bt: `platform test
type Bad = i64 where self + 1
fn run(_: mut E;) -> Status {
    return Status.Ok
}`,
			wantSub: "must be bool",
		},
	}

	for _, tc := range cases {
		_, err := checkPair(t, sampleBP, tc.bt)
		if err == nil {
			t.Errorf("%s: expected error containing %q, got nil", tc.name, tc.wantSub)
			continue
		}
		if !strings.Contains(err.Error(), tc.wantSub) {
			t.Errorf("%s: error %q does not contain %q", tc.name, err.Error(), tc.wantSub)
		}
	}
}

func TestCheckStructTaggedEnumAndLoops(t *testing.T) {
	valid := `platform test
// struct and tagged enum test
struct Pair {
    a: i64,
    b: i64,
}

enum MaybePair {
    Some(Pair),
    None,
}

fn sum_pair(m: MaybePair) -> i64 {
    match m {
        MaybePair.Some(p) => {
            return (p.a + p.b) * 2 / 2 % 10
        }
        MaybePair.None => {
            return 0
        }
    }
}

fn run(_: mut E;) -> Status {
    let mut p: Pair = Pair { a: 1, b: 2 }
    p.a = 3
    let m: MaybePair = MaybePair.Some(p)
    let mut i: i64 = 0
    while i < 3 {
        i = i + 1
        if i == 1 {
            continue
        }
        break
    }
    if sum_pair(m) >= 0 {
        return Status.Ok
    }
    return Status.Err
}
`
	if _, err := checkPair(t, sampleBP, valid); err != nil {
		t.Fatalf("unexpected error: %v", err)
	}

	cases := []struct {
		name    string
		bt      string
		wantSub string
	}{
		{
			name: "break outside while",
			bt: `platform test
fn run(_: mut E;) -> Status {
    break
    return Status.Ok
}`,
			wantSub: "while loop",
		},
		{
			name: "missing struct field",
			bt: `platform test
struct S { a: i64, b: i64 }
fn run(_: mut E;) -> Status {
    let s: S = S { a: 1 }
    return Status.Ok
}`,
			wantSub: "incomplete struct literal",
		},
		{
			name: "missing payload binding in match",
			bt: `platform test
enum Opt { Some(i64), None }
fn run(_: mut E;) -> Status {
    let o: Opt = Opt.None
    match o {
        Opt.Some => { return Status.Ok }
        Opt.None => { return Status.Err }
    }
}`,
			wantSub: "requires a payload binding",
		},
		{
			name: "non-exhaustive tagged enum match",
			bt: `platform test
enum Opt { Some(i64), None }
fn run(_: mut E;) -> Status {
    let o: Opt = Opt.None
    match o {
        Opt.Some(_) => { return Status.Ok }
    }
    return Status.Err
}`,
			wantSub: "non-exhaustive match",
		},
		{
			name: "non-bool loop invariant",
			bt: `platform test
fn run(_: mut E;) -> Status {
    let mut i: i64 = 0
    while i < 3
        invariant i + 1
    {
        i = i + 1
    }
    return Status.Ok
}`,
			wantSub: "loop invariant must be bool",
		},
		{
			name: "effect op inside loop invariant",
			bt: `platform test
fn run(e: mut E;) -> Status {
    let mut i: i64 = 0
    while i < 3
        invariant e->name().len() >= 0
    {
        e->#write("x")
        i = i + 1
    }
    return Status.Ok
}`,
			wantSub: "cannot be called inside a contract",
		},
	}

	for _, tc := range cases {
		_, err := checkPair(t, sampleBP, tc.bt)
		if err == nil {
			t.Errorf("%s: expected error containing %q, got nil", tc.name, tc.wantSub)
			continue
		}
		if !strings.Contains(err.Error(), tc.wantSub) {
			t.Errorf("%s: error %q does not contain %q", tc.name, err.Error(), tc.wantSub)
		}
	}
}
