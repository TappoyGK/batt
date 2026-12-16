package token

import "fmt"

type Kind int

const (
	ILLEGAL Kind = iota
	EOF
	NEWLINE

	IDENT
	DECIMAL
	BYTE
	STRING

	// Keywords
	ARENA
	AS
	BREAK
	CONTINUE
	EFFECT
	ELSE
	ENSURES
	ENTRY
	ENUM
	FALSE
	FN
	IF
	INVARIANT
	KEEP
	LET
	MATCH
	MUT
	NEW
	PLATFORM
	REQUIRES
	RESULT
	RETURN
	SELF
	STRUCT
	TRUE
	TYPE
	USE
	WHERE
	WHILE

	// Operators and punctuation
	PLUS     // +
	MINUS    // -
	STAR     // *
	SLASH    // /
	PERCENT  // %
	BANG     // !
	EQ       // ==
	NEQ      // !=
	LT       // <
	LE       // <=
	GT       // >
	GE       // >=
	AND      // &&
	OR       // ||
	DOT      // .
	ARROW    // ->
	FATARROW // =>
	HASH     // #
	ASSIGN   // =
	COLON    // :
	SEMI     // ;
	COMMA    // ,
	LPAREN   // (
	RPAREN   // )
	LBRACE   // {
	RBRACE   // }
	LBRACK   // [
	RBRACK   // ]
)

var kindNames = map[Kind]string{
	ILLEGAL:  "ILLEGAL",
	EOF:      "EOF",
	NEWLINE:  "newline",
	IDENT:    "identifier",
	DECIMAL:  "decimal_lit",
	BYTE:     "byte_lit",
	STRING:   "string_lit",
	ARENA:    "arena",
	AS:       "as",
	BREAK:    "break",
	CONTINUE: "continue",
	EFFECT:   "effect",
	ELSE:     "else",
	ENSURES:  "ensures",
	ENTRY:    "entry",
	ENUM:     "enum",
	FALSE:    "false",
	FN:       "fn",
	IF:       "if",
	INVARIANT: "invariant",
	KEEP:     "keep",
	LET:      "let",
	MATCH:    "match",
	MUT:      "mut",
	NEW:      "new",
	PLATFORM: "platform",
	REQUIRES: "requires",
	RESULT:   "result",
	RETURN:   "return",
	SELF:     "self",
	STRUCT:   "struct",
	TRUE:     "true",
	TYPE:     "type",
	USE:      "use",
	WHERE:    "where",
	WHILE:    "while",
	PLUS:     "+",
	MINUS:    "-",
	STAR:     "*",
	SLASH:    "/",
	PERCENT:  "%",
	BANG:     "!",
	EQ:       "==",
	NEQ:      "!=",
	LT:       "<",
	LE:       "<=",
	GT:       ">",
	GE:       ">=",
	AND:      "&&",
	OR:       "||",
	DOT:      ".",
	ARROW:    "->",
	FATARROW: "=>",
	HASH:     "#",
	ASSIGN:   "=",
	COLON:    ":",
	SEMI:     ";",
	COMMA:    ",",
	LPAREN:   "(",
	RPAREN:   ")",
	LBRACE:   "{",
	RBRACE:   "}",
	LBRACK:   "[",
	RBRACK:   "]",
}

func (k Kind) String() string {
	if s, ok := kindNames[k]; ok {
		return s
	}
	return fmt.Sprintf("Kind(%d)", int(k))
}

var keywords = map[string]Kind{
	"arena":     ARENA,
	"as":        AS,
	"break":     BREAK,
	"continue":  CONTINUE,
	"effect":    EFFECT,
	"else":      ELSE,
	"ensures":   ENSURES,
	"entry":     ENTRY,
	"enum":      ENUM,
	"false":     FALSE,
	"fn":        FN,
	"if":        IF,
	"invariant": INVARIANT,
	"keep":      KEEP,
	"let":       LET,
	"match":     MATCH,
	"mut":       MUT,
	"new":       NEW,
	"platform":  PLATFORM,
	"requires":  REQUIRES,
	"result":    RESULT,
	"return":    RETURN,
	"self":      SELF,
	"struct":    STRUCT,
	"true":      TRUE,
	"type":      TYPE,
	"use":       USE,
	"where":     WHERE,
	"while":     WHILE,
}

func LookupIdent(s string) Kind {
	if k, ok := keywords[s]; ok {
		return k
	}
	return IDENT
}

type Pos struct {
	File string
	Line int
	Col  int
}

func (p Pos) String() string {
	if p.File != "" {
		return fmt.Sprintf("%s:%d:%d", p.File, p.Line, p.Col)
	}
	return fmt.Sprintf("%d:%d", p.Line, p.Col)
}

type Token struct {
	Kind Kind
	Lit  string
	Pos  Pos
}
