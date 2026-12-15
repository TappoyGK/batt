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
