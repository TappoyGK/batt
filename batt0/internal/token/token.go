package token

import "fmt"

type Kind int

const (
	ILLEGAL Kind = iota
	EOF
	NEWLINE

	IDENT
	DECIMAL
	STRING

	// Keywords
	EFFECT
	ENTRY
	ENUM
	FN
	MUT
	PLATFORM
	RETURN
	TYPE

	// Operators and punctuation
	STAR     // *
	DOT      // .
	ARROW    // ->
	HASH     // #
	ASSIGN   // =
	COLON    // :
	SEMI     // ;
	COMMA    // ,
	LPAREN   // (
	RPAREN   // )
	LBRACE   // {
	RBRACE   // }
)

var kindNames = map[Kind]string{
	ILLEGAL:  "ILLEGAL",
	EOF:      "EOF",
	NEWLINE:  "newline",
	IDENT:    "identifier",
	DECIMAL:  "decimal_lit",
	STRING:   "string_lit",
	EFFECT:   "effect",
	ENTRY:    "entry",
	ENUM:     "enum",
	FN:       "fn",
	MUT:      "mut",
	PLATFORM: "platform",
	RETURN:   "return",
	TYPE:     "type",
	STAR:     "*",
	DOT:      ".",
	ARROW:    "->",
	HASH:     "#",
	ASSIGN:   "=",
	COLON:    ":",
	SEMI:     ";",
	COMMA:    ",",
	LPAREN:   "(",
	RPAREN:   ")",
	LBRACE:   "{",
	RBRACE:   "}",
}

func (k Kind) String() string {
	if s, ok := kindNames[k]; ok {
		return s
	}
	return fmt.Sprintf("Kind(%d)", int(k))
}

var keywords = map[string]Kind{
	"effect":   EFFECT,
	"entry":    ENTRY,
	"enum":     ENUM,
	"fn":       FN,
	"mut":      MUT,
	"platform": PLATFORM,
	"return":   RETURN,
	"type":     TYPE,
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
