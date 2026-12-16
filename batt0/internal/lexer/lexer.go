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

		// Line comments: // ... until end of line
		if ch == '/' && i+1 < len(src) && src[i+1] == '/' {
			for i < len(src) && src[i] != '\n' && src[i] != '\r' {
				_, size := utf8.DecodeRuneInString(src[i:])
				i += size
				col++
			}
			continue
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

		// Byte literal
		if ch == '\'' {
			i++
			col++
			if i >= len(src) {
				return nil, fmt.Errorf("%s: unterminated byte literal", p)
			}
			var val byte
			if src[i] == '\\' {
				i++
				col++
				if i >= len(src) {
					return nil, fmt.Errorf("%s: unterminated byte literal", p)
				}
				switch src[i] {
				case 'n':
					val = '\n'
				case 'r':
					val = '\r'
				case 't':
					val = '\t'
				case '\\':
					val = '\\'
				case '\'':
					val = '\''
				case '0':
					val = 0
				default:
					return nil, fmt.Errorf("%s: invalid byte escape '\\%c'", pos(), src[i])
				}
				i++
				col++
			} else {
				b := src[i]
				if b < 0x20 || b > 0x7E || b == '\'' {
					return nil, fmt.Errorf("%s: invalid byte literal", p)
				}
				val = b
				i++
				col++
			}
			if i >= len(src) || src[i] != '\'' {
				return nil, fmt.Errorf("%s: unterminated byte literal", p)
			}
			i++
			col++
			emit(token.BYTE, string([]byte{val}), p)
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
		case '+':
			emit(token.PLUS, "+", p)
		case '-':
			if i+1 < len(src) && src[i+1] == '>' {
				emit(token.ARROW, "->", p)
				i += 2
				col += 2
				continue
			}
			emit(token.MINUS, "-", p)
		case '*':
			emit(token.STAR, "*", p)
		case '/':
			emit(token.SLASH, "/", p)
		case '%':
			emit(token.PERCENT, "%", p)
		case '!':
			if i+1 < len(src) && src[i+1] == '=' {
				emit(token.NEQ, "!=", p)
				i += 2
				col += 2
				continue
			}
			emit(token.BANG, "!", p)
		case '=':
			if i+1 < len(src) && src[i+1] == '=' {
				emit(token.EQ, "==", p)
				i += 2
				col += 2
				continue
			}
			if i+1 < len(src) && src[i+1] == '>' {
				emit(token.FATARROW, "=>", p)
				i += 2
				col += 2
				continue
			}
			emit(token.ASSIGN, "=", p)
		case '<':
			if i+1 < len(src) && src[i+1] == '=' {
				emit(token.LE, "<=", p)
				i += 2
				col += 2
				continue
			}
			emit(token.LT, "<", p)
		case '>':
			if i+1 < len(src) && src[i+1] == '=' {
				emit(token.GE, ">=", p)
				i += 2
				col += 2
				continue
			}
			emit(token.GT, ">", p)
		case '&':
			if i+1 < len(src) && src[i+1] == '&' {
				emit(token.AND, "&&", p)
				i += 2
				col += 2
				continue
			}
			return nil, fmt.Errorf("%s: unexpected character '&'", p)
		case '|':
			if i+1 < len(src) && src[i+1] == '|' {
				emit(token.OR, "||", p)
				i += 2
				col += 2
				continue
			}
			return nil, fmt.Errorf("%s: unexpected character '|'", p)
		case '.':
			emit(token.DOT, ".", p)
		case '#':
			emit(token.HASH, "#", p)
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
		case '[':
			emit(token.LBRACK, "[", p)
		case ']':
			emit(token.RBRACK, "]", p)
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
