package lexer

import (
	"testing"

	"batt0/internal/token"
)

func TestLexLongestMatchAndNewlines(t *testing.T) {
	src := "\n  \t \r\nplatform hello\r\n\nfn f(e: mut E;) {\n    e->#write(\"hi\")\n}"
	toks, err := Lex("test.bt", src)
	if err != nil {
		t.Fatalf("Lex failed: %v", err)
	}
	want := []token.Kind{
		token.PLATFORM, token.IDENT, token.NEWLINE,
		token.FN, token.IDENT, token.LPAREN, token.IDENT, token.COLON, token.MUT, token.IDENT, token.SEMI, token.RPAREN, token.LBRACE, token.NEWLINE,
		token.IDENT, token.ARROW, token.HASH, token.IDENT, token.LPAREN, token.STRING, token.RPAREN, token.NEWLINE,
		token.RBRACE, token.NEWLINE,
		token.EOF,
	}
	if len(toks) != len(want) {
		t.Fatalf("token count mismatch: got %d, want %d", len(toks), len(want))
	}
	for i, k := range want {
		if toks[i].Kind != k {
			t.Errorf("token[%d]: got %s (%q), want %s", i, toks[i].Kind, toks[i].Lit, k)
		}
	}
}

func TestLexStringErrors(t *testing.T) {
	cases := []string{
		`"unterminated`,
		"\"line1\nline2\"",
		`"bad\escape"`,
	}
	for _, src := range cases {
		if _, err := Lex("bad.bt", src); err == nil {
			t.Errorf("expected error for %q, got nil", src)
		}
	}
}
