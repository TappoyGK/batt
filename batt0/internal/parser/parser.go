package parser

import (
	"fmt"

	"batt0/internal/ast"
	"batt0/internal/lexer"
	"batt0/internal/token"
)

type Parser struct {
	tokens []token.Token
	pos    int
}

func ParseSource(filename, src string) (*ast.SourceFile, error) {
	toks, err := lexer.Lex(filename, src)
	if err != nil {
		return nil, err
	}
	p := &Parser{tokens: toks}
	return p.parseSourceFile(filename)
}

func ParsePlatform(filename, src string) (*ast.PlatformFile, error) {
	toks, err := lexer.Lex(filename, src)
	if err != nil {
		return nil, err
	}
	p := &Parser{tokens: toks}
	return p.parsePlatformFile(filename)
}

func (p *Parser) cur() token.Token {
	if p.pos >= len(p.tokens) {
		return p.tokens[len(p.tokens)-1]
	}
	return p.tokens[p.pos]
}

func (p *Parser) next() token.Token {
	tok := p.cur()
	if p.pos < len(p.tokens)-1 {
		p.pos++
	}
	return tok
}

func (p *Parser) expect(kind token.Kind) (token.Token, error) {
	tok := p.cur()
	if tok.Kind != kind {
		return token.Token{}, fmt.Errorf("%s: expected %s, got %s", tok.Pos, kind, tok.Kind)
	}
	p.next()
	return tok, nil
}

func (p *Parser) skipOptionalNewline() {
	if p.cur().Kind == token.NEWLINE {
		p.next()
	}
}

// SourceFile = PlatformClause newline { FunctionDecl newline } .
func (p *Parser) parseSourceFile(filename string) (*ast.SourceFile, error) {
	platTok, err := p.expect(token.PLATFORM)
	if err != nil {
		return nil, err
	}
	nameTok, err := p.expect(token.IDENT)
	if err != nil {
		return nil, err
	}
	if _, err := p.expect(token.NEWLINE); err != nil {
		return nil, err
	}

	sf := &ast.SourceFile{
		Filename:     filename,
		PlatformPos:  platTok.Pos,
		PlatformName: nameTok.Lit,
	}

	for p.cur().Kind != token.EOF {
		fn, err := p.parseFuncDecl()
		if err != nil {
			return nil, err
		}
		if _, err := p.expect(token.NEWLINE); err != nil {
			return nil, err
		}
		sf.Funcs = append(sf.Funcs, fn)
	}
	return sf, nil
}

// PlatformFile = { PlatformDecl newline } .
func (p *Parser) parsePlatformFile(filename string) (*ast.PlatformFile, error) {
	pf := &ast.PlatformFile{Filename: filename}
	for p.cur().Kind != token.EOF {
		decl, err := p.parsePlatformDecl()
		if err != nil {
			return nil, err
		}
		if _, err := p.expect(token.NEWLINE); err != nil {
			return nil, err
		}
		pf.Decls = append(pf.Decls, decl)
	}
	return pf, nil
}

func (p *Parser) parsePlatformDecl() (ast.PlatformDecl, error) {
	tok := p.cur()
	switch tok.Kind {
	case token.TYPE:
		p.next()
		name, err := p.expect(token.IDENT)
		if err != nil {
			return nil, err
		}
		return &ast.OpaqueTypeDecl{Pos: tok.Pos, Name: name.Lit}, nil
	case token.EFFECT:
		p.next()
		name, err := p.expect(token.IDENT)
		if err != nil {
			return nil, err
		}
		return &ast.EffectDecl{Pos: tok.Pos, Name: name.Lit}, nil
	case token.ENUM:
		return p.parseEnumDecl()
	case token.ENTRY:
		p.next()
		if _, err := p.expect(token.FN); err != nil {
			return nil, err
		}
		name, err := p.expect(token.IDENT)
		if err != nil {
			return nil, err
		}
		sig, err := p.parseSignature()
		if err != nil {
			return nil, err
		}
		return &ast.EntryDecl{Pos: tok.Pos, Name: name.Lit, Sig: sig}, nil
	case token.FN:
		return p.parseOperationDecl()
	default:
		return nil, fmt.Errorf("%s: expected platform declaration, got %s", tok.Pos, tok.Kind)
	}
}

// EnumDecl = "enum" TypeName "{" [ newline ] EnumeratorList [ "," ] [ newline ] "}" .
func (p *Parser) parseEnumDecl() (*ast.EnumDecl, error) {
	enumTok, err := p.expect(token.ENUM)
	if err != nil {
		return nil, err
	}
	nameTok, err := p.expect(token.IDENT)
	if err != nil {
		return nil, err
	}
	if _, err := p.expect(token.LBRACE); err != nil {
		return nil, err
	}
	p.skipOptionalNewline()

	item, err := p.parseEnumerator()
	if err != nil {
		return nil, err
	}
	items := []ast.Enumerator{item}

	for p.cur().Kind == token.COMMA {
		p.next()
		p.skipOptionalNewline()
		if p.cur().Kind == token.RBRACE {
			break
		}
		item, err := p.parseEnumerator()
		if err != nil {
			return nil, err
		}
		items = append(items, item)
	}
	p.skipOptionalNewline()
	if _, err := p.expect(token.RBRACE); err != nil {
		return nil, err
	}
	return &ast.EnumDecl{Pos: enumTok.Pos, Name: nameTok.Lit, Items: items}, nil
}

func (p *Parser) parseEnumerator() (ast.Enumerator, error) {
	nameTok, err := p.expect(token.IDENT)
	if err != nil {
		return ast.Enumerator{}, err
	}
	if _, err := p.expect(token.ASSIGN); err != nil {
		return ast.Enumerator{}, err
	}
	valTok, err := p.expect(token.DECIMAL)
	if err != nil {
		return ast.Enumerator{}, err
	}
	return ast.Enumerator{Pos: nameTok.Pos, Name: nameTok.Lit, Value: valTok.Lit}, nil
}

// OperationDecl = "fn" TypeName "." [ "#" ] identifier Signature .
func (p *Parser) parseOperationDecl() (*ast.OperationDecl, error) {
	fnTok, err := p.expect(token.FN)
	if err != nil {
		return nil, err
	}
	typeTok, err := p.expect(token.IDENT)
	if err != nil {
		return nil, err
	}
	if _, err := p.expect(token.DOT); err != nil {
		return nil, err
	}
	mutate := false
	if p.cur().Kind == token.HASH {
		mutate = true
		p.next()
	}
	nameTok, err := p.expect(token.IDENT)
	if err != nil {
		return nil, err
	}
	sig, err := p.parseSignature()
	if err != nil {
		return nil, err
	}
	return &ast.OperationDecl{
		Pos:      fnTok.Pos,
		TypeName: typeTok.Lit,
		Mutate:   mutate,
		Name:     nameTok.Lit,
		Sig:      sig,
	}, nil
}

// FunctionDecl = "fn" identifier Signature Block .
func (p *Parser) parseFuncDecl() (*ast.FuncDecl, error) {
	fnTok, err := p.expect(token.FN)
	if err != nil {
		return nil, err
	}
	nameTok, err := p.expect(token.IDENT)
	if err != nil {
		return nil, err
	}
	sig, err := p.parseSignature()
	if err != nil {
		return nil, err
	}
	body, err := p.parseBlock()
	if err != nil {
		return nil, err
	}
	return &ast.FuncDecl{
		Pos:  fnTok.Pos,
		Name: nameTok.Lit,
		Sig:  sig,
		Body: body,
	}, nil
}

// Signature  = Parameters [ "->" Type ] .
// Parameters = "(" [ EffectParams ";" [ ParameterList ] | ParameterList ] ")" .
func (p *Parser) parseSignature() (ast.Signature, error) {
	lp, err := p.expect(token.LPAREN)
	if err != nil {
		return ast.Signature{}, err
	}
	sig := ast.Signature{Pos: lp.Pos}

	if p.cur().Kind != token.RPAREN {
		firstList, err := p.parseParamList()
		if err != nil {
			return ast.Signature{}, err
		}
		if p.cur().Kind == token.SEMI {
			p.next()
			sig.HasSemi = true
			sig.EffectParams = firstList
			if p.cur().Kind != token.RPAREN {
				pureList, err := p.parseParamList()
				if err != nil {
					return ast.Signature{}, err
				}
				sig.PureParams = pureList
			}
		} else {
			sig.PureParams = firstList
		}
	}

	if _, err := p.expect(token.RPAREN); err != nil {
		return ast.Signature{}, err
	}

	if p.cur().Kind == token.ARROW {
		p.next()
		retType, err := p.parseType()
		if err != nil {
			return ast.Signature{}, err
		}
		sig.ReturnType = &retType
	}
	return sig, nil
}

func (p *Parser) parseParamList() ([]ast.Param, error) {
	param, err := p.parseParam()
	if err != nil {
		return nil, err
	}
	list := []ast.Param{param}
	for p.cur().Kind == token.COMMA {
		p.next()
		param, err := p.parseParam()
		if err != nil {
			return nil, err
		}
		list = append(list, param)
	}
	return list, nil
}

func (p *Parser) parseParam() (ast.Param, error) {
	nameTok, err := p.expect(token.IDENT)
	if err != nil {
		return ast.Param{}, err
	}
	if _, err := p.expect(token.COLON); err != nil {
		return ast.Param{}, err
	}
	typ, err := p.parseType()
	if err != nil {
		return ast.Param{}, err
	}
	return ast.Param{Pos: nameTok.Pos, Name: nameTok.Lit, Type: typ}, nil
}

func (p *Parser) parseType() (ast.TypeExpr, error) {
	tok := p.cur()
	isMut := false
	if tok.Kind == token.MUT {
		isMut = true
		p.next()
	}
	nameTok, err := p.expect(token.IDENT)
	if err != nil {
		return ast.TypeExpr{}, err
	}
	return ast.TypeExpr{Pos: tok.Pos, IsMut: isMut, Name: nameTok.Lit}, nil
}

// Block = "{" [ newline ] [ StatementList [ newline ] ] "}" .
func (p *Parser) parseBlock() (*ast.Block, error) {
	lb, err := p.expect(token.LBRACE)
	if err != nil {
		return nil, err
	}
	p.skipOptionalNewline()

	var stmts []ast.Stmt
	if p.cur().Kind != token.RBRACE {
		stmt, err := p.parseStmt()
		if err != nil {
			return nil, err
		}
		stmts = append(stmts, stmt)

		for p.cur().Kind == token.NEWLINE {
			p.next()
			if p.cur().Kind == token.RBRACE {
				break
			}
			stmt, err := p.parseStmt()
			if err != nil {
				return nil, err
			}
			stmts = append(stmts, stmt)
		}
	}

	if _, err := p.expect(token.RBRACE); err != nil {
		return nil, err
	}
	return &ast.Block{Pos: lb.Pos, Stmts: stmts}, nil
}

func (p *Parser) parseStmt() (ast.Stmt, error) {
	tok := p.cur()
	if tok.Kind == token.RETURN {
		p.next()
		if p.cur().Kind == token.NEWLINE || p.cur().Kind == token.RBRACE {
			return &ast.ReturnStmt{Pos: tok.Pos}, nil
		}
		val, err := p.parseExpr()
		if err != nil {
			return nil, err
		}
		return &ast.ReturnStmt{Pos: tok.Pos, Value: val}, nil
	}
	expr, err := p.parsePrimaryExpr()
	if err != nil {
		return nil, err
	}
	return &ast.CallStmt{Pos: tok.Pos, Expr: expr}, nil
}

// Expression = UnaryExpr .
// UnaryExpr  = PrimaryExpr | "*" UnaryExpr .
func (p *Parser) parseExpr() (ast.Expr, error) {
	if p.cur().Kind == token.STAR {
		tok := p.next()
		inner, err := p.parseExpr()
		if err != nil {
			return nil, err
		}
		return &ast.DerefExpr{Pos: tok.Pos, Expr: inner}, nil
	}
	return p.parsePrimaryExpr()
}

// PrimaryExpr = Operand { Selector | Arguments } .
func (p *Parser) parsePrimaryExpr() (ast.Expr, error) {
	expr, err := p.parseOperand()
	if err != nil {
		return nil, err
	}
	for {
		tok := p.cur()
		switch tok.Kind {
		case token.DOT, token.ARROW:
			p.next()
			arrow := tok.Kind == token.ARROW
			mutate := false
			if p.cur().Kind == token.HASH {
				mutate = true
				p.next()
			}
			nameTok, err := p.expect(token.IDENT)
			if err != nil {
				return nil, err
			}
			expr = &ast.SelectorExpr{
				Pos:    tok.Pos,
				X:      expr,
				Arrow:  arrow,
				Mutate: mutate,
				Name:   nameTok.Lit,
			}
		case token.LPAREN:
			call, err := p.parseArguments(expr)
			if err != nil {
				return nil, err
			}
			expr = call
		default:
			return expr, nil
		}
	}
}

func (p *Parser) parseOperand() (ast.Expr, error) {
	tok := p.cur()
	switch tok.Kind {
	case token.IDENT:
		p.next()
		return &ast.IdentExpr{Pos: tok.Pos, Name: tok.Lit}, nil
	case token.STRING:
		p.next()
		return &ast.StringLit{Pos: tok.Pos, Value: tok.Lit}, nil
	case token.LPAREN:
		p.next()
		inner, err := p.parseExpr()
		if err != nil {
			return nil, err
		}
		if _, err := p.expect(token.RPAREN); err != nil {
			return nil, err
		}
		return &ast.ParenExpr{Pos: tok.Pos, Expr: inner}, nil
	default:
		return nil, fmt.Errorf("%s: expected expression, got %s", tok.Pos, tok.Kind)
	}
}

// Arguments = "(" [ EffectArgs ";" [ ExpressionList ] | ExpressionList ] ")" .
func (p *Parser) parseArguments(callee ast.Expr) (*ast.CallExpr, error) {
	lp, err := p.expect(token.LPAREN)
	if err != nil {
		return nil, err
	}
	call := &ast.CallExpr{Pos: lp.Pos, Callee: callee}

	if p.cur().Kind != token.RPAREN {
		firstList, err := p.parseExprList()
		if err != nil {
			return nil, err
		}
		if p.cur().Kind == token.SEMI {
			p.next()
			call.HasSemi = true
			call.EffectArgs = firstList
			if p.cur().Kind != token.RPAREN {
				pureList, err := p.parseExprList()
				if err != nil {
					return nil, err
				}
				call.PureArgs = pureList
			}
		} else {
			call.PureArgs = firstList
		}
	}

	if _, err := p.expect(token.RPAREN); err != nil {
		return nil, err
	}
	return call, nil
}

func (p *Parser) parseExprList() ([]ast.Expr, error) {
	expr, err := p.parseExpr()
	if err != nil {
		return nil, err
	}
	list := []ast.Expr{expr}
	for p.cur().Kind == token.COMMA {
		p.next()
		expr, err := p.parseExpr()
		if err != nil {
			return nil, err
		}
		list = append(list, expr)
	}
	return list, nil
}
