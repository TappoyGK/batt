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

entry fn run(e: mut E*;) -> Status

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
fn run(e: mut E*;) -> Status {
    e->#write("hello")
    return Status.Ok
}`,
		`platform test
fn run(e: mut E*;) -> Status {
    (*e).#write("hello")
    return Status.Ok
}`,
		`platform test
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
		`platform test
fn helper(e: mut E*; msg: text) {
    e->#write(msg)
}
fn run(e: mut E*;) -> Status {
    helper(#e; "hello")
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
			name: "direct select on mut ptr",
			bt: `platform test
fn run(e: mut E*;) -> Status {
    e.#write("x")
    return Status.Ok
}`,
			wantSub: "direct selection",
		},
		{
			name: "missing hash on mutating op",
			bt: `platform test
fn run(e: mut E*;) -> Status {
    e->write("x")
    return Status.Ok
}`,
			wantSub: "'#'",
		},
		{
			name: "arg type mismatch",
			bt: `platform test
fn run(e: mut E*;) -> Status {
    e->#write(Status.Ok)
    return Status.Ok
}`,
			wantSub: "type mismatch",
		},
		{
			name: "deref void call",
			bt: `platform test
fn run(e: mut E*;) -> Status {
    e->#write(*e->#write("x"))
    return Status.Ok
}`,
			wantSub: "void call",
		},
		{
			name: "unused effect param",
			bt: `platform test
fn run(e: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "unused effect parameter",
		},
		{
			name: "effect param on right side of semi",
			bt: `platform test
fn bad(e: mut E*) {
    e->#write("x")
}
fn run(_: mut E*;) -> Status {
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
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "only effect types",
		},
		{
			name: "blank ident referenced in expr",
			bt: `platform test
fn run(_: mut E*;) -> Status {
    _->#write("x")
    return Status.Ok
}`,
			wantSub: "blank identifier",
		},
		{
			name: "missing return statement",
			bt: `platform test
fn run(e: mut E*;) -> Status {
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
fn run(e: mut E*;) -> Status {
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
fn run(_: mut E*;) -> Status {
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
fn run(_: mut E*;) -> Status {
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
fn run(_: mut E*;) -> Status {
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
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "ensures clause",
		},
		{
			name: "effect op inside contract",
			bt: `platform test
fn run(e: mut E*;) -> Status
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
fn run(e: mut E*;) -> Status {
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

fn run(_: mut E*;) -> Status {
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
fn run(_: mut E*;) -> Status {
    let x: i64 = self
    return Status.Ok
}`,
			wantSub: "where clause",
		},
		{
			name: "refine effect type",
			bt: `platform test
type BadE = E where true
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "cannot refine opaque or effect type",
		},
		{
			name: "cyclic refined type",
			bt: `platform test
type A = B where true
type B = A where true
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "cyclic refined type",
		},
		{
			name: "non-bool where predicate",
			bt: `platform test
type Bad = i64 where self + 1
fn run(_: mut E*;) -> Status {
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

fn run(_: mut E*;) -> Status {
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
fn run(_: mut E*;) -> Status {
    break
    return Status.Ok
}`,
			wantSub: "while loop",
		},
		{
			name: "missing struct field",
			bt: `platform test
struct S { a: i64, b: i64 }
fn run(_: mut E*;) -> Status {
    let s: S = S { a: 1 }
    return Status.Ok
}`,
			wantSub: "incomplete struct literal",
		},
		{
			name: "missing payload binding in match",
			bt: `platform test
enum Opt { Some(i64), None }
fn run(_: mut E*;) -> Status {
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
fn run(_: mut E*;) -> Status {
    let o: Opt = Opt.None
    match o {
        Opt.Some(_) => { return Status.Ok }
    }
    return Status.Err
}`,
			wantSub: "non-exhaustive match",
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

func TestCheckPointersArenaKeepAndHashArgs(t *testing.T) {
	valid := `platform test
struct Box {
    val: i64*,
}

fn inc(p: mut i64*) {
    *p = *p + 1
}

fn read_val(p: i64*) -> i64 {
    return *p
}

fn read_eff(e: E*;) -> text {
    return e->name()
}

fn make_kept() -> i64* {
    arena {
        let a: mut i64* = new 10
        inc(#a)
        let _x: i64 = read_val(a)
        return keep a
    }
}

fn make_box() -> Box {
    arena {
        let p: i64* = new 42
        let b: Box = Box { val: p }
        return keep b
    }
}

fn static_text_ok() -> text {
    arena {
        return "literal is static"
    }
}

fn run(e: mut E*;) -> Status {
    let _n: text = read_eff(e;)
    let p: i64* = make_kept()
    let b: Box = make_box()
    if *p == 11 && *b.val == 42 {
        return Status.Ok
    }
    return Status.Err
}
`
	if _, err := checkPair(t, sampleBP, valid); err != nil {
		t.Fatalf("unexpected error for valid pointer/arena/keep: %v", err)
	}

	cases := []struct {
		name    string
		bt      string
		wantSub string
	}{
		{
			name: "missing hash on mut pointer arg",
			bt: `platform test
fn inc(p: mut i64*) { *p = *p + 1 }
fn run(_: mut E*;) -> Status {
    let p: mut i64* = new 1
    inc(p)
    return Status.Ok
}`,
			wantSub: "requires '#'",
		},
		{
			name: "unexpected hash on readonly pointer arg",
			bt: `platform test
fn read_v(p: i64*) -> i64 { return *p }
fn run(_: mut E*;) -> Status {
    let p: mut i64* = new 1
    let _v: i64 = read_v(#p)
    return Status.Ok
}`,
			wantSub: "cannot use '#'",
		},
		{
			name: "assign through readonly pointer",
			bt: `platform test
fn run(_: mut E*;) -> Status {
    let p: i64* = new 1
    *p = 2
    return Status.Ok
}`,
			wantSub: "non-mutable pointer",
		},
		{
			name: "mutating op on readonly effect pointer",
			bt: `platform test
fn bad(e: E*;) {
    e->#write("x")
}
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "not mutable",
		},
		{
			name: "escape pointer via return without keep",
			bt: `platform test
fn bad() -> i64* {
    arena {
        let a: i64* = new 1
        return a
    }
}
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "without 'keep'",
		},
		{
			name: "escape pointer via outer var assign without keep",
			bt: `platform test
fn run(_: mut E*;) -> Status {
    let mut out: i64* = new 0
    arena {
        let a: i64* = new 1
        out = a
    }
    return Status.Ok
}`,
			wantSub: "without 'keep'",
		},
		{
			name: "keep outside arena",
			bt: `platform test
fn run(_: mut E*;) -> Status {
    let a: i64* = new 1
    let _b: i64* = keep a
    return Status.Ok
}`,
			wantSub: "inside an 'arena' block",
		},
		{
			name: "nested arena single keep cannot return",
			bt: `platform test
fn bad() -> i64* {
    arena {
        arena {
            let a: i64* = new 1
            return keep a
        }
    }
}
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "without 'keep'",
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

func TestCheckSlicesAndSubslices(t *testing.T) {
	valid := `platform test
fn fill(buf: mut i64[], v: i64) {
    let mut i: i64 = 0
    while i < buf.len() {
        buf[i] = v
        i = i + 1
    }
}

fn sum(xs: i64[]) -> i64 {
    let mut s: i64 = 0
    let mut i: i64 = 0
    while i < xs.len() {
        s = s + xs[i]
        i = i + 1
    }
    return s
}

fn make_kept() -> i64[] {
    arena {
        let a: mut i64[] = new [0; 4]
        fill(#a, 3)
        let sub: i64[] = a[1:3]
        let head: i64[] = a[:2]
        let tail: i64[] = a[2:]
        let all: i64[] = a[:]
        let _total: i64 = sum(sub) + sum(head) + sum(tail) + sum(all)
        return keep sub
    }
}

fn run(_: mut E*;) -> Status {
    let empty: i64[] = new []
    let lit: i64[] = new [1, 2, 3]
    let kept: i64[] = make_kept()
    let s: text = "hello"
    let t: text = s[1:4]
    if empty.len() == 0 && lit.len() == 3 && kept.len() == 2 && t.len() == 3 {
        return Status.Ok
    }
    return Status.Err
}
`
	if _, err := checkPair(t, sampleBP, valid); err != nil {
		t.Fatalf("unexpected error for valid slices: %v", err)
	}

	cases := []struct {
		name    string
		bt      string
		wantSub string
	}{
		{
			name: "assign to readonly slice element",
			bt: `platform test
fn run(_: mut E*;) -> Status {
    let a: i64[] = new [1, 2]
    a[0] = 3
    return Status.Ok
}`,
			wantSub: "non-mutable slice",
		},
		{
			name: "missing hash on mut slice arg",
			bt: `platform test
fn fill(buf: mut i64[]) { buf[0] = 1 }
fn run(_: mut E*;) -> Status {
    let a: mut i64[] = new [0; 2]
    fill(a)
    return Status.Ok
}`,
			wantSub: "requires '#'",
		},
		{
			name: "hash on readonly slice arg",
			bt: `platform test
fn read_s(xs: i64[]) -> i64 { return xs.len() }
fn run(_: mut E*;) -> Status {
    let a: mut i64[] = new [0; 2]
    let _n: i64 = read_s(#a)
    return Status.Ok
}`,
			wantSub: "cannot use '#'",
		},
		{
			name: "escape slice via return without keep",
			bt: `platform test
fn bad() -> i64[] {
    arena {
        let a: i64[] = new [1, 2]
        return a
    }
}
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "without 'keep'",
		},
		{
			name: "empty new [] without type context",
			bt: `platform test
fn run(_: mut E*;) -> Status {
    let a = new []
    return Status.Ok
}`,
			wantSub: "requires a slice type",
		},
		{
			name: "slice of effect type",
			bt: `platform test
fn bad(es: E[]) {}
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "cannot create slice of effect type",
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

func TestCheckTextConversionsAndStructMethods(t *testing.T) {
	valid := `platform test
struct Counter {
    n: i64,
}

fn Counter.get() -> i64 {
    return self->n
}

fn Counter.#add(d: i64) {
    self->n = self->n + d
}

fn convert_and_concat(b: u8, n: i64) -> text {
    arena {
        let x: i64 = b.to_i64()
        let y: u8 = n.to_u8()
        let bs: mut u8[] = new [y; 2]
        bs[0] = 'a'
        let t1: text = bs.to_text()
        let t2: text = t1.concat("!")
        if x >= 0 {
            return keep t2
        }
        return keep t1
    }
}

fn run(_: mut E*;) -> Status {
    let mut c: Counter = Counter { n: 1 }
    c.#add(2)
    let p: mut Counter* = new Counter { n: 10 }
    p->#add(5)
    let _s: text = convert_and_concat('A', 65)
    if c.get() == 3 && p->get() == 15 {
        return Status.Ok
    }
    return Status.Err
}
`
	if _, err := checkPair(t, sampleBP, valid); err != nil {
		t.Fatalf("unexpected error for valid conversions/methods: %v", err)
	}

	cases := []struct {
		name    string
		bt      string
		wantSub string
	}{
		{
			name: "mutating method on immutable value",
			bt: `platform test
struct C { n: i64 }
fn C.#inc() { self->n = self->n + 1 }
fn run(_: mut E*;) -> Status {
    let c: C = C { n: 0 }
    c.#inc()
    return Status.Ok
}`,
			wantSub: "not mutable",
		},
		{
			name: "mutating method on readonly pointer",
			bt: `platform test
struct C { n: i64 }
fn C.#inc() { self->n = self->n + 1 }
fn run(_: mut E*;) -> Status {
    let c: C* = new C { n: 0 }
    c->#inc()
    return Status.Ok
}`,
			wantSub: "not mutable",
		},
		{
			name: "field assign in non-mutating method",
			bt: `platform test
struct C { n: i64 }
fn C.bad() { self->n = 1 }
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "non-mutable pointer",
		},
		{
			name: "to_text on i64 slice",
			bt: `platform test
fn run(_: mut E*;) -> Status {
    let a: i64[] = new [1, 2]
    let _s: text = a.to_text()
    return Status.Ok
}`,
			wantSub: "has no operation",
		},
		{
			name: "concat escapes arena without keep",
			bt: `platform test
fn bad(a: text) -> text {
    arena {
        return a.concat("x")
    }
}
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "without 'keep'",
		},
		{
			name: "direct value cycle in struct",
			bt: `platform test
struct Bad { next: Bad }
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "cyclic value type",
		},
		{
			name: "mutual direct value cycle between struct and enum",
			bt: `platform test
struct A { b: B }
enum B { Wrap(A), Empty }
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "cyclic value type",
		},
		{
			name: "arena outer mut pointer with reference passed to call",
			bt: `platform test
struct Box { p: i64* }
fn set(b: mut Box*, v: i64) {
    b->p = new v
}
fn run(_: mut E*;) -> Status {
    let b: mut Box* = new Box { p: new 1 }
    arena {
        set(#b, 42)
    }
    return Status.Ok
}`,
			wantSub: "cannot pass outer mutable argument",
		},
		{
			name: "arena outer mut pointer with reference mutating method call",
			bt: `platform test
struct Box { p: i64* }
fn Box.#set(v: i64) {
    self->p = new v
}
fn run(_: mut E*;) -> Status {
    let b: mut Box* = new Box { p: new 1 }
    arena {
        b->#set(42)
    }
    return Status.Ok
}`,
			wantSub: "cannot call mutating method",
		},
		{
			name: "arena outer mut slice with reference passed to call",
			bt: `platform test
struct Box { p: i64* }
fn put(xs: mut Box[], v: i64) {
    if xs.len() > 0 {
        xs[0] = Box { p: new v }
    }
}
fn run(_: mut E*;) -> Status {
    let xs: mut Box[] = new [Box { p: new 1 }]
    arena {
        put(#xs, 42)
    }
    return Status.Ok
}`,
			wantSub: "cannot pass outer mutable argument",
		},
		{
			name: "struct with mut slice passed by value without hash",
			bt: `platform test
struct Buf { data: mut i64[] }
fn touch(b: Buf) {
    let _x: i64 = b.data[0]
}
fn run(_: mut E*;) -> Status {
    let b: Buf = Buf { data: new [1, 2] }
    touch(b)
    return Status.Ok
}`,
			wantSub: "requires '#' at call site",
		},
		{
			name: "mut slice field read through readonly pointer cannot pass as mut",
			bt: `platform test
struct Buf { data: mut i64[] }
fn write0(xs: mut i64[]) {
    xs[0] = 99
}
fn peek(b: Buf*) {
    write0(#b->data)
}
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "type mismatch",
		},
		{
			name: "nested struct with mut ref cannot be read through readonly pointer",
			bt: `platform test
struct Buf { data: mut i64[] }
struct Outer { inner: Buf }
fn peek(o: Outer*) -> i64 {
    let b: Buf = o->inner
    return b.data[0]
}
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "through read-only reference",
		},
		{
			name: "readonly slice index of struct with mut ref forbidden",
			bt: `platform test
struct Buf { data: mut i64[] }
fn bad(a: Buf[]) -> i64 {
    let d: mut i64[] = a[0].data
    d[0] = 1
    return 0
}
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "through read-only reference",
		},
		{
			name: "readonly pointer deref of struct with mut ref forbidden",
			bt: `platform test
struct Buf { data: mut i64[] }
fn bad(p: Buf*) -> i64 {
    let b: Buf = *p
    return b.data[0]
}
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "through read-only reference",
		},
		{
			name: "readonly pointer deref field access of struct with mut ref forbidden",
			bt: `platform test
struct Buf { data: mut i64[] }
fn bad(p: Buf*) -> i64 {
    let d: mut i64[] = (*p).data
    d[0] = 1
    return 0
}
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "through read-only reference",
		},
		{
			name: "readonly pointer match deref of tagged enum with mut ref forbidden",
			bt: `platform test
struct Buf { data: mut i64[] }
enum Holder { Wrap(Buf), Empty }
fn bad(h: Holder*) -> i64 {
    match *h {
        Holder.Wrap(b) => {
            return b.data[0]
        }
        Holder.Empty => {
            return 0
        }
    }
}
fn run(_: mut E*;) -> Status {
    return Status.Ok
}`,
			wantSub: "through read-only reference",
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

func TestArenaOuterValueOnlyMutAllowed(t *testing.T) {
	bt := `platform test
struct Counter { n: i64 }
fn inc(c: mut Counter*) {
    c->n = c->n + 1
}
fn Counter.#bump() {
    self->n = self->n + 1
}
fn run(_: mut E*;) -> Status {
    let c: mut Counter* = new Counter { n: 0 }
    arena {
        inc(#c)
        c->#bump()
    }
    return Status.Ok
}`
	if _, err := checkPair(t, sampleBP, bt); err != nil {
		t.Fatalf("unexpected error for value-only outer mut pointer in arena: %v", err)
	}
}
