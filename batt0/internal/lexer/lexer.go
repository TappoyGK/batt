package lexer

import (
	"fmt"
	"unicode/utf8"

	"batt0/internal/token"
)

func Lex(filename, src string) ([]token.Token, error) {
	if !utf8.ValidString(src) {
		return nil, fmt.Errorf("%s: source code must be valid UTF-8", filename)
	}

	var tokens []token.Token
	line := 1
	col := 1
	i := 0
	lineHasToken := false

	pos := func() token.Pos {
		return token.Pos{File: filename, Line: line, Col: col}
	}

	emit := func(k token.Kind, lit string, p token.Pos) {
		tokens = append(tokens, token.Token{Kind: k, Lit: lit, Pos: p})
		lineHasToken = true
	}

	for i < len(src) {
		ch := src[i]

		// Whitespace: space and horizontal tab
		if ch == ' ' || ch == '\t' {
			i++
			col++
			continue
		}

		// Line endings: LF or CR LF
		if ch == '\n' || (ch == '\r' && i+1 < len(src) && src[i+1] == '\n') {
			p := pos()
			if lineHasToken {
				tokens = append(tokens, token.Token{Kind: token.NEWLINE, Lit: "\n", Pos: p})
				lineHasToken = false
			}
			if ch == '\r' {
				i += 2
			} else {
				i++
			}
			line++
			col = 1
			continue
		}
		if ch == '\r' {
			return nil, fmt.Errorf("%s: standalone CR is not allowed", pos())
		}

		p := pos()

		// Identifier or keyword
		if isLetter(ch) {
			start := i
			for i < len(src) && (isLetter(src[i]) || isDigit(src[i])) {
				i++
				col++
			}
			lit := src[start:i]
			emit(token.LookupIdent(lit), lit, p)
			continue
		}

		// Decimal literal
		if isDigit(ch) {
			start := i
			for i < len(src) && isDigit(src[i]) {
				i++
				col++
			}
			emit(token.DECIMAL, src[start:i], p)
			continue
		}

		// String literal
		if ch == '"' {
			i++
			col++
			start := i
			closed := false
			for i < len(src) {
				r, size := utf8.DecodeRuneInString(src[i:])
				if r == '"' {
					lit := src[start:i]
					i++
					col++
					emit(token.STRING, lit, p)
					closed = true
					break
				}
				if r == '\\' {
					return nil, fmt.Errorf("%s: backslash is not allowed in string literal", pos())
				}
				if r == '\n' || r == '\r' {
					return nil, fmt.Errorf("%s: unterminated string literal", p)
				}
				i += size
				col++
			}
			if !closed {
				return nil, fmt.Errorf("%s: unterminated string literal", p)
			}
			continue
		}

		// Operators and punctuation (longest match)
		switch ch {
		case '-':
			if i+1 < len(src) && src[i+1] == '>' {
				emit(token.ARROW, "->", p)
				i += 2
				col += 2
				continue
			}
			return nil, fmt.Errorf("%s: unexpected character '-'", p)
		case '*':
			emit(token.STAR, "*", p)
		case '.':
			emit(token.DOT, ".", p)
		case '#':
			emit(token.HASH, "#", p)
		case '=':
			emit(token.ASSIGN, "=", p)
		case ':':
			emit(token.COLON, ":", p)
		case ';':
			emit(token.SEMI, ";", p)
		case ',':
			emit(token.COMMA, ",", p)
		case '(':
			emit(token.LPAREN, "(", p)
		case ')':
			emit(token.RPAREN, ")", p)
		case '{':
			emit(token.LBRACE, "{", p)
		case '}':
			emit(token.RBRACE, "}", p)
		default:
			r, _ := utf8.DecodeRuneInString(src[i:])
			return nil, fmt.Errorf("%s: unexpected character %q", p, r)
		}
		i++
		col++
	}

	if lineHasToken {
		tokens = append(tokens, token.Token{Kind: token.NEWLINE, Lit: "\n", Pos: pos()})
	}
	tokens = append(tokens, token.Token{Kind: token.EOF, Pos: pos()})
	return tokens, nil
}

func isLetter(b byte) bool {
	return (b >= 'A' && b <= 'Z') || (b >= 'a' && b <= 'z') || b == '_'
}

func isDigit(b byte) bool {
	return b >= '0' && b <= '9'
}
