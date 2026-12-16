package parser

import (
	"fmt"

	"batt0/internal/ast"
	"batt0/internal/lexer"
	"batt0/internal/token"
)

type Parser struct {
	tokens      []token.Token
	pos         int
	noStructLit bool
}

func ParseSource(filename, src string) (*ast.SourceFile, error) {
	toks, err := lexer.Lex(filename, src)
	if err != nil {
		return nil, err
	}
	p := &Parser{tokens: toks}
	return p.parseSourceFile(filename)
}

func ParseHeader(filename, src string) (*ast.HeaderFile, error) {
	toks, err := lexer.Lex(filename, src)
	if err != nil {
		return nil, err
	}
	p := &Parser{tokens: toks}
	return p.parseHeaderFile(filename)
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

func (p *Parser) peek() token.Token {
	if p.pos+1 >= len(p.tokens) {
		return p.tokens[len(p.tokens)-1]
	}
	return p.tokens[p.pos+1]
}

func (p *Parser) peekAt(offset int) token.Token {
	idx := p.pos + offset
	if idx >= len(p.tokens) {
		return p.tokens[len(p.tokens)-1]
	}
	return p.tokens[idx]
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

// parseContracts parses zero or more (newline ("requires" | "ensures") Expression) clauses.
func (p *Parser) parseContracts() ([]ast.ContractClause, error) {
	var list []ast.ContractClause
	for p.cur().Kind == token.NEWLINE && (p.peek().Kind == token.REQUIRES || p.peek().Kind == token.ENSURES) {
		p.next() // consume newline
		kw := p.next()
		cond, err := p.parseExpr()
		if err != nil {
			return nil, err
		}
		list = append(list, ast.ContractClause{
			Pos:       kw.Pos,
			IsEnsures: kw.Kind == token.ENSURES,
			Cond:      cond,
		})
	}
	return list, nil
}

func (p *Parser) parseUseDecls() ([]ast.UseDecl, error) {
	var uses []ast.UseDecl
	for p.cur().Kind == token.USE {
		useTok := p.next()
		nameTok, err := p.expect(token.IDENT)
		if err != nil {
			return nil, err
		}
		alias := nameTok.Lit
		if p.cur().Kind == token.AS {
			p.next()
			aliasTok, err := p.expect(token.IDENT)
			if err != nil {
				return nil, err
			}
			alias = aliasTok.Lit
		}
		if _, err := p.expect(token.NEWLINE); err != nil {
			return nil, err
		}
		uses = append(uses, ast.UseDecl{
			Pos:   useTok.Pos,
			Name:  nameTok.Lit,
			Alias: alias,
		})
	}
	return uses, nil
}

// HeaderFile = [ PlatformClause newline ] { UseDecl newline } { HeaderDecl newline } .
func (p *Parser) parseHeaderFile(filename string) (*ast.HeaderFile, error) {
	hf := &ast.HeaderFile{Filename: filename}
	if p.cur().Kind == token.PLATFORM {
		platTok := p.next()
		nameTok, err := p.expect(token.IDENT)
		if err != nil {
			return nil, err
		}
		if _, err := p.expect(token.NEWLINE); err != nil {
			return nil, err
		}
		hf.PlatformPos = platTok.Pos
		hf.PlatformName = nameTok.Lit
	}
	uses, err := p.parseUseDecls()
	if err != nil {
		return nil, err
	}
	hf.Uses = uses

	for p.cur().Kind != token.EOF {
		switch p.cur().Kind {
		case token.TYPE:
			rt, err := p.parseRefinedTypeDecl()
			if err != nil {
				return nil, err
			}
			if _, err := p.expect(token.NEWLINE); err != nil {
				return nil, err
			}
			hf.Types = append(hf.Types, rt)
		case token.STRUCT:
			st, err := p.parseStructDecl()
			if err != nil {
				return nil, err
			}
			if _, err := p.expect(token.NEWLINE); err != nil {
				return nil, err
			}
			hf.Structs = append(hf.Structs, st)
		case token.ENUM:
			en, err := p.parseEnumDecl()
			if err != nil {
				return nil, err
			}
			if _, err := p.expect(token.NEWLINE); err != nil {
				return nil, err
			}
			hf.Enums = append(hf.Enums, en)
		case token.FN:
			fnTok := p.next()
			nameTok, err := p.expect(token.IDENT)
			if err != nil {
				return nil, err
			}
			recvType := ""
			recvMutate := false
			fnName := nameTok.Lit
			if p.cur().Kind == token.DOT {
				p.next()
				recvType = nameTok.Lit
				if p.cur().Kind == token.HASH {
					recvMutate = true
					p.next()
				}
				mTok, err := p.expect(token.IDENT)
				if err != nil {
					return nil, err
				}
				fnName = mTok.Lit
			}
			sig, err := p.parseSignature()
			if err != nil {
				return nil, err
			}
			contracts, err := p.parseContracts()
			if err != nil {
				return nil, err
			}
			if _, err := p.expect(token.NEWLINE); err != nil {
				return nil, err
			}
			hf.FuncSigs = append(hf.FuncSigs, &ast.FuncSigDecl{
				Pos:        fnTok.Pos,
				RecvType:   recvType,
				RecvMutate: recvMutate,
				Name:       fnName,
				Sig:        sig,
				Contracts:  contracts,
			})
		default:
			tok := p.cur()
			return nil, fmt.Errorf("%s: expected header declaration, got %s", tok.Pos, tok.Kind)
		}
	}
	return hf, nil
}

// SourceFile = [ PlatformClause newline ] { UseDecl newline } { SourceDecl newline } .
func (p *Parser) parseSourceFile(filename string) (*ast.SourceFile, error) {
	sf := &ast.SourceFile{Filename: filename}
	if p.cur().Kind == token.PLATFORM {
		platTok := p.next()
		nameTok, err := p.expect(token.IDENT)
		if err != nil {
			return nil, err
		}
		if _, err := p.expect(token.NEWLINE); err != nil {
			return nil, err
		}
		sf.PlatformPos = platTok.Pos
		sf.PlatformName = nameTok.Lit
	}
	uses, err := p.parseUseDecls()
	if err != nil {
		return nil, err
	}
	sf.Uses = uses

	for p.cur().Kind != token.EOF {
		switch p.cur().Kind {
		case token.TYPE:
			rt, err := p.parseRefinedTypeDecl()
			if err != nil {
				return nil, err
			}
			if _, err := p.expect(token.NEWLINE); err != nil {
				return nil, err
			}
			sf.Types = append(sf.Types, rt)
		case token.STRUCT:
			st, err := p.parseStructDecl()
			if err != nil {
				return nil, err
			}
			if _, err := p.expect(token.NEWLINE); err != nil {
				return nil, err
			}
			sf.Structs = append(sf.Structs, st)
		case token.ENUM:
			en, err := p.parseEnumDecl()
			if err != nil {
				return nil, err
			}
			if _, err := p.expect(token.NEWLINE); err != nil {
				return nil, err
			}
			sf.Enums = append(sf.Enums, en)
		default:
			fn, err := p.parseFuncDecl()
			if err != nil {
				return nil, err
			}
			if _, err := p.expect(token.NEWLINE); err != nil {
				return nil, err
			}
			sf.Funcs = append(sf.Funcs, fn)
		}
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
		if p.cur().Kind == token.ASSIGN {
			return p.parseRefinedTypeRest(tok.Pos, name.Lit)
		}
		return &ast.OpaqueTypeDecl{Pos: tok.Pos, Name: name.Lit}, nil
	case token.EFFECT:
		p.next()
		name, err := p.expect(token.IDENT)
		if err != nil {
			return nil, err
		}
		return &ast.EffectDecl{Pos: tok.Pos, Name: name.Lit}, nil
	case token.STRUCT:
		return p.parseStructDecl()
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
		contracts, err := p.parseContracts()
		if err != nil {
			return nil, err
		}
		return &ast.EntryDecl{Pos: tok.Pos, Name: name.Lit, Sig: sig, Contracts: contracts}, nil
	case token.FN:
		return p.parseOperationDecl()
	default:
		return nil, fmt.Errorf("%s: expected platform declaration, got %s", tok.Pos, tok.Kind)
	}
}

func (p *Parser) parseRefinedTypeDecl() (*ast.RefinedTypeDecl, error) {
	typeTok, err := p.expect(token.TYPE)
	if err != nil {
		return nil, err
	}
	nameTok, err := p.expect(token.IDENT)
	if err != nil {
		return nil, err
	}
	return p.parseRefinedTypeRest(typeTok.Pos, nameTok.Lit)
}

func (p *Parser) parseRefinedTypeRest(pos token.Pos, name string) (*ast.RefinedTypeDecl, error) {
	if _, err := p.expect(token.ASSIGN); err != nil {
		return nil, err
	}
	baseMod, baseName, _, err := p.parseTypeRef()
	if err != nil {
		return nil, err
	}
	if _, err := p.expect(token.WHERE); err != nil {
		return nil, err
	}
	cond, err := p.parseExpr()
	if err != nil {
		return nil, err
	}
	return &ast.RefinedTypeDecl{
		Pos:        pos,
		Name:       name,
		BaseModule: baseMod,
		BaseName:   baseName,
		Cond:       cond,
	}, nil
}

func (p *Parser) parseStructDecl() (*ast.StructDecl, error) {
	stTok, err := p.expect(token.STRUCT)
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

	field, err := p.parseFieldDecl()
	if err != nil {
		return nil, err
	}
	fields := []ast.FieldDecl{field}

	for p.cur().Kind == token.COMMA {
		p.next()
		p.skipOptionalNewline()
		if p.cur().Kind == token.RBRACE {
			break
		}
		field, err := p.parseFieldDecl()
		if err != nil {
			return nil, err
		}
		fields = append(fields, field)
	}
	p.skipOptionalNewline()
	if _, err := p.expect(token.RBRACE); err != nil {
		return nil, err
	}
	return &ast.StructDecl{Pos: stTok.Pos, Name: nameTok.Lit, Fields: fields}, nil
}

func (p *Parser) parseFieldDecl() (ast.FieldDecl, error) {
	nameTok, err := p.expect(token.IDENT)
	if err != nil {
		return ast.FieldDecl{}, err
	}
	if _, err := p.expect(token.COLON); err != nil {
		return ast.FieldDecl{}, err
	}
	typ, err := p.parseType()
	if err != nil {
		return ast.FieldDecl{}, err
	}
	return ast.FieldDecl{Pos: nameTok.Pos, Name: nameTok.Lit, Type: typ}, nil
}

// EnumDecl = "enum" TypeName "{" [ newline ] EnumVariantList [ "," ] [ newline ] "}" .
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
	if p.cur().Kind == token.ASSIGN {
		p.next()
		valTok, err := p.expect(token.DECIMAL)
		if err != nil {
			return ast.Enumerator{}, err
		}
		return ast.Enumerator{Pos: nameTok.Pos, Name: nameTok.Lit, Value: valTok.Lit}, nil
	}
	if p.cur().Kind == token.LPAREN {
		p.next()
		typ, err := p.parseType()
		if err != nil {
			return ast.Enumerator{}, err
		}
		if _, err := p.expect(token.RPAREN); err != nil {
			return ast.Enumerator{}, err
		}
		return ast.Enumerator{Pos: nameTok.Pos, Name: nameTok.Lit, Payload: &typ}, nil
	}
	return ast.Enumerator{Pos: nameTok.Pos, Name: nameTok.Lit}, nil
}

// OperationDecl = "fn" TypeName "." [ "#" ] identifier Signature [ newline ContractList ] .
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
	contracts, err := p.parseContracts()
	if err != nil {
		return nil, err
	}
	return &ast.OperationDecl{
		Pos:       fnTok.Pos,
		TypeName:  typeTok.Lit,
		Mutate:    mutate,
		Name:      nameTok.Lit,
		Sig:       sig,
		Contracts: contracts,
	}, nil
}

// FunctionDecl = "fn" [ TypeName "." [ "#" ] ] identifier Signature [ newline ContractList ] [ newline ] Block .
func (p *Parser) parseFuncDecl() (*ast.FuncDecl, error) {
	fnTok, err := p.expect(token.FN)
	if err != nil {
		return nil, err
	}
	nameTok, err := p.expect(token.IDENT)
	if err != nil {
		return nil, err
	}
	recvType := ""
	recvMutate := false
	fnName := nameTok.Lit
	if p.cur().Kind == token.DOT {
		p.next()
		recvType = nameTok.Lit
		if p.cur().Kind == token.HASH {
			recvMutate = true
			p.next()
		}
		mTok, err := p.expect(token.IDENT)
		if err != nil {
			return nil, err
		}
		fnName = mTok.Lit
	}
	sig, err := p.parseSignature()
	if err != nil {
		return nil, err
	}
	contracts, err := p.parseContracts()
	if err != nil {
		return nil, err
	}
	p.skipOptionalNewline()
	body, err := p.parseBlock()
	if err != nil {
		return nil, err
	}
	return &ast.FuncDecl{
		Pos:        fnTok.Pos,
		RecvType:   recvType,
		RecvMutate: recvMutate,
		Name:       fnName,
		Sig:        sig,
		Contracts:  contracts,
		Body:       body,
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

func (p *Parser) parseTypeRef() (string, string, token.Pos, error) {
	firstTok, err := p.expect(token.IDENT)
	if err != nil {
		return "", "", token.Pos{}, err
	}
	if p.cur().Kind == token.DOT {
		p.next()
		secondTok, err := p.expect(token.IDENT)
		if err != nil {
			return "", "", token.Pos{}, err
		}
		return firstTok.Lit, secondTok.Lit, firstTok.Pos, nil
	}
	return "", firstTok.Lit, firstTok.Pos, nil
}

func (p *Parser) parseType() (ast.TypeExpr, error) {
	tok := p.cur()
	isMut := false
	if tok.Kind == token.MUT {
		isMut = true
		p.next()
	}
	modName, typeName, _, err := p.parseTypeRef()
	if err != nil {
		return ast.TypeExpr{}, err
	}
	isPtr := false
	isSlice := false
	if p.cur().Kind == token.STAR {
		isPtr = true
		p.next()
	} else if p.cur().Kind == token.LBRACK {
		p.next()
		if _, err := p.expect(token.RBRACK); err != nil {
			return ast.TypeExpr{}, err
		}
		isSlice = true
	}
	if isMut && !isPtr && !isSlice {
		return ast.TypeExpr{}, fmt.Errorf("%s: 'mut' type requires pointer '*' or slice '[]' (did you mean 'mut %s*' or 'mut %s[]'?)", tok.Pos, typeName, typeName)
	}
	return ast.TypeExpr{Pos: tok.Pos, IsMut: isMut, IsPtr: isPtr, IsSlice: isSlice, Module: modName, Name: typeName}, nil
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
	switch tok.Kind {
	case token.LET:
		return p.parseLetStmt()
	case token.IF:
		return p.parseIfStmt()
	case token.WHILE:
		return p.parseWhileStmt()
	case token.MATCH:
		return p.parseMatchStmt()
	case token.ARENA:
		p.next()
		body, err := p.parseBlock()
		if err != nil {
			return nil, err
		}
		return &ast.ArenaStmt{Pos: tok.Pos, Body: body}, nil
	case token.STAR:
		p.next()
		target, err := p.parseUnary()
		if err != nil {
			return nil, err
		}
		if _, err := p.expect(token.ASSIGN); err != nil {
			return nil, err
		}
		val, err := p.parseExpr()
		if err != nil {
			return nil, err
		}
		return &ast.AssignStmt{Pos: tok.Pos, DerefExpr: target, Value: val}, nil
	case token.BREAK:
		p.next()
		return &ast.BreakStmt{Pos: tok.Pos}, nil
	case token.CONTINUE:
		p.next()
		return &ast.ContinueStmt{Pos: tok.Pos}, nil
	case token.RETURN:
		p.next()
		if p.cur().Kind == token.NEWLINE || p.cur().Kind == token.RBRACE {
			return &ast.ReturnStmt{Pos: tok.Pos}, nil
		}
		val, err := p.parseExpr()
		if err != nil {
			return nil, err
		}
		return &ast.ReturnStmt{Pos: tok.Pos, Value: val}, nil
	case token.IDENT, token.SELF:
		if p.isPtrFieldAssignTarget() {
			startPos := tok.Pos
			ptrTok := p.next()
			p.next() // '->'
			fieldTok, err := p.expect(token.IDENT)
			if err != nil {
				return nil, err
			}
			var idxExpr ast.Expr
			if p.cur().Kind == token.LBRACK {
				p.next() // '['
				idxExpr, err = p.parseExpr()
				if err != nil {
					return nil, err
				}
				if _, err := p.expect(token.RBRACK); err != nil {
					return nil, err
				}
			}
			if _, err := p.expect(token.ASSIGN); err != nil {
				return nil, err
			}
			val, err := p.parseExpr()
			if err != nil {
				return nil, err
			}
			return &ast.AssignStmt{
				Pos:       startPos,
				PtrTarget: ptrTok.Lit,
				PtrField:  fieldTok.Lit,
				IndexExpr: idxExpr,
				Value:     val,
			}, nil
		}
		if tok.Kind == token.IDENT && p.isIndexAssignTarget() {
			startPos := tok.Pos
			idTok := p.next()
			p.next() // '['
			idxExpr, err := p.parseExpr()
			if err != nil {
				return nil, err
			}
			if _, err := p.expect(token.RBRACK); err != nil {
				return nil, err
			}
			if _, err := p.expect(token.ASSIGN); err != nil {
				return nil, err
			}
			val, err := p.parseExpr()
			if err != nil {
				return nil, err
			}
			return &ast.AssignStmt{Pos: startPos, IndexTarget: idTok.Lit, IndexExpr: idxExpr, Value: val}, nil
		}
		if tok.Kind == token.IDENT && p.isAssignTarget() {
			startPos := tok.Pos
			var target []string
			idTok := p.next()
			target = append(target, idTok.Lit)
			for p.cur().Kind == token.DOT {
				p.next()
				fieldTok, err := p.expect(token.IDENT)
				if err != nil {
					return nil, err
				}
				target = append(target, fieldTok.Lit)
			}
			p.next() // '='
			val, err := p.parseExpr()
			if err != nil {
				return nil, err
			}
			return &ast.AssignStmt{Pos: startPos, Target: target, Value: val}, nil
		}
	}
	expr, err := p.parsePrimaryExpr()
	if err != nil {
		return nil, err
	}
	return &ast.CallStmt{Pos: tok.Pos, Expr: expr}, nil
}

func (p *Parser) parseLetStmt() (*ast.LetStmt, error) {
	letTok, err := p.expect(token.LET)
	if err != nil {
		return nil, err
	}
	isMut := false
	if p.cur().Kind == token.MUT {
		isMut = true
		p.next()
	}
	nameTok, err := p.expect(token.IDENT)
	if err != nil {
		return nil, err
	}
	var typ *ast.TypeExpr
	if p.cur().Kind == token.COLON {
		p.next()
		t, err := p.parseType()
		if err != nil {
			return nil, err
		}
		typ = &t
	}
	if _, err := p.expect(token.ASSIGN); err != nil {
		return nil, err
	}
	val, err := p.parseExpr()
	if err != nil {
		return nil, err
	}
	return &ast.LetStmt{
		Pos:   letTok.Pos,
		IsMut: isMut,
		Name:  nameTok.Lit,
		Type:  typ,
		Value: val,
	}, nil
}

func (p *Parser) isPtrFieldAssignTarget() bool {
	if p.peekAt(1).Kind != token.ARROW || p.peekAt(2).Kind != token.IDENT {
		return false
	}
	if p.peekAt(3).Kind == token.ASSIGN {
		return true
	}
	if p.peekAt(3).Kind != token.LBRACK {
		return false
	}
	depth := 0
	for off := 3; ; off++ {
		k := p.peekAt(off).Kind
		if k == token.EOF || k == token.NEWLINE {
			return false
		}
		if k == token.LBRACK {
			depth++
		} else if k == token.RBRACK {
			depth--
			if depth == 0 {
				return p.peekAt(off+1).Kind == token.ASSIGN
			}
		}
	}
}

func (p *Parser) isIndexAssignTarget() bool {
	if p.peekAt(1).Kind != token.LBRACK {
		return false
	}
	depth := 0
	for off := 1; ; off++ {
		k := p.peekAt(off).Kind
		if k == token.EOF || k == token.NEWLINE {
			return false
		}
		if k == token.LBRACK {
			depth++
		} else if k == token.RBRACK {
			depth--
			if depth == 0 {
				return p.peekAt(off+1).Kind == token.ASSIGN
			}
		}
	}
}

func (p *Parser) isAssignTarget() bool {
	// Match: IDENT { "." IDENT } "="
	off := 1
	for p.peekAt(off).Kind == token.DOT {
		if p.peekAt(off+1).Kind != token.IDENT {
			return false
		}
		off += 2
	}
	return p.peekAt(off).Kind == token.ASSIGN
}

func (p *Parser) parseExprNoStructLit() (ast.Expr, error) {
	prev := p.noStructLit
	p.noStructLit = true
	expr, err := p.parseExpr()
	p.noStructLit = prev
	return expr, err
}

func (p *Parser) parseIfStmt() (*ast.IfStmt, error) {
	ifTok, err := p.expect(token.IF)
	if err != nil {
		return nil, err
	}
	cond, err := p.parseExprNoStructLit()
	if err != nil {
		return nil, err
	}
	thenBlock, err := p.parseBlock()
	if err != nil {
		return nil, err
	}
	stmt := &ast.IfStmt{
		Pos:  ifTok.Pos,
		Cond: cond,
		Then: thenBlock,
	}
	if p.cur().Kind == token.ELSE {
		p.next()
		if p.cur().Kind == token.IF {
			elseIf, err := p.parseIfStmt()
			if err != nil {
				return nil, err
			}
			stmt.ElseIf = elseIf
		} else {
			elseBlock, err := p.parseBlock()
			if err != nil {
				return nil, err
			}
			stmt.ElseBody = elseBlock
		}
	}
	return stmt, nil
}

func (p *Parser) parseWhileStmt() (*ast.WhileStmt, error) {
	whileTok, err := p.expect(token.WHILE)
	if err != nil {
		return nil, err
	}
	cond, err := p.parseExprNoStructLit()
	if err != nil {
		return nil, err
	}
	var invariants []ast.Expr
	for p.cur().Kind == token.NEWLINE && p.peek().Kind == token.INVARIANT {
		p.next() // newline
		p.next() // invariant
		inv, err := p.parseExprNoStructLit()
		if err != nil {
			return nil, err
		}
		invariants = append(invariants, inv)
	}
	p.skipOptionalNewline()
	body, err := p.parseBlock()
	if err != nil {
		return nil, err
	}
	return &ast.WhileStmt{Pos: whileTok.Pos, Cond: cond, Invariants: invariants, Body: body}, nil
}

func (p *Parser) parseMatchStmt() (*ast.MatchStmt, error) {
	matchTok, err := p.expect(token.MATCH)
	if err != nil {
		return nil, err
	}
	target, err := p.parseExprNoStructLit()
	if err != nil {
		return nil, err
	}
	if _, err := p.expect(token.LBRACE); err != nil {
		return nil, err
	}
	p.skipOptionalNewline()

	arm, err := p.parseMatchArm()
	if err != nil {
		return nil, err
	}
	arms := []ast.MatchArm{arm}

	for p.cur().Kind == token.NEWLINE {
		p.next()
		if p.cur().Kind == token.RBRACE {
			break
		}
		arm, err := p.parseMatchArm()
		if err != nil {
			return nil, err
		}
		arms = append(arms, arm)
	}
	if _, err := p.expect(token.RBRACE); err != nil {
		return nil, err
	}
	return &ast.MatchStmt{Pos: matchTok.Pos, Target: target, Arms: arms}, nil
}

func (p *Parser) parseMatchArm() (ast.MatchArm, error) {
	firstTok, err := p.expect(token.IDENT)
	if err != nil {
		return ast.MatchArm{}, err
	}
	if _, err := p.expect(token.DOT); err != nil {
		return ast.MatchArm{}, err
	}
	secondTok, err := p.expect(token.IDENT)
	if err != nil {
		return ast.MatchArm{}, err
	}
	modName := ""
	typeName := firstTok.Lit
	itemName := secondTok.Lit
	if p.cur().Kind == token.DOT {
		p.next()
		thirdTok, err := p.expect(token.IDENT)
		if err != nil {
			return ast.MatchArm{}, err
		}
		modName = firstTok.Lit
		typeName = secondTok.Lit
		itemName = thirdTok.Lit
	}
	bindName := ""
	if p.cur().Kind == token.LPAREN {
		p.next()
		bindTok, err := p.expect(token.IDENT)
		if err != nil {
			return ast.MatchArm{}, err
		}
		bindName = bindTok.Lit
		if _, err := p.expect(token.RPAREN); err != nil {
			return ast.MatchArm{}, err
		}
	}
	if _, err := p.expect(token.FATARROW); err != nil {
		return ast.MatchArm{}, err
	}
	body, err := p.parseBlock()
	if err != nil {
		return ast.MatchArm{}, err
	}
	return ast.MatchArm{
		Pos:      firstTok.Pos,
		Module:   modName,
		TypeName: typeName,
		ItemName: itemName,
		BindName: bindName,
		Body:     body,
	}, nil
}

// Expressions with precedence: || < && < rel_op < add_op < unary < primary
func (p *Parser) parseExpr() (ast.Expr, error) {
	return p.parseOr()
}

func (p *Parser) parseOr() (ast.Expr, error) {
	left, err := p.parseAnd()
	if err != nil {
		return nil, err
	}
	for p.cur().Kind == token.OR {
		op := p.next()
		right, err := p.parseAnd()
		if err != nil {
			return nil, err
		}
		left = &ast.BinaryExpr{Pos: op.Pos, Op: op.Kind, Left: left, Right: right}
	}
	return left, nil
}

func (p *Parser) parseAnd() (ast.Expr, error) {
	left, err := p.parseRel()
	if err != nil {
		return nil, err
	}
	for p.cur().Kind == token.AND {
		op := p.next()
		right, err := p.parseRel()
		if err != nil {
			return nil, err
		}
		left = &ast.BinaryExpr{Pos: op.Pos, Op: op.Kind, Left: left, Right: right}
	}
	return left, nil
}

func (p *Parser) parseRel() (ast.Expr, error) {
	left, err := p.parseAdd()
	if err != nil {
		return nil, err
	}
	for {
		k := p.cur().Kind
		if k != token.EQ && k != token.NEQ && k != token.LT && k != token.LE && k != token.GT && k != token.GE {
			break
		}
		op := p.next()
		right, err := p.parseAdd()
		if err != nil {
			return nil, err
		}
		left = &ast.BinaryExpr{Pos: op.Pos, Op: op.Kind, Left: left, Right: right}
	}
	return left, nil
}

func (p *Parser) parseAdd() (ast.Expr, error) {
	left, err := p.parseMul()
	if err != nil {
		return nil, err
	}
	for p.cur().Kind == token.PLUS || p.cur().Kind == token.MINUS {
		op := p.next()
		right, err := p.parseMul()
		if err != nil {
			return nil, err
		}
		left = &ast.BinaryExpr{Pos: op.Pos, Op: op.Kind, Left: left, Right: right}
	}
	return left, nil
}

func (p *Parser) parseMul() (ast.Expr, error) {
	left, err := p.parseUnary()
	if err != nil {
		return nil, err
	}
	for p.cur().Kind == token.STAR || p.cur().Kind == token.SLASH || p.cur().Kind == token.PERCENT {
		op := p.next()
		right, err := p.parseUnary()
		if err != nil {
			return nil, err
		}
		left = &ast.BinaryExpr{Pos: op.Pos, Op: op.Kind, Left: left, Right: right}
	}
	return left, nil
}

func (p *Parser) parseUnary() (ast.Expr, error) {
	switch p.cur().Kind {
	case token.NEW:
		tok := p.next()
		if p.cur().Kind == token.LBRACK {
			p.next() // '['
			if p.cur().Kind == token.RBRACK {
				p.next() // ']'
				return &ast.NewSliceExpr{Pos: tok.Pos}, nil
			}
			first, err := p.parseExpr()
			if err != nil {
				return nil, err
			}
			if p.cur().Kind == token.SEMI {
				p.next() // ';'
				lenExpr, err := p.parseExpr()
				if err != nil {
					return nil, err
				}
				if _, err := p.expect(token.RBRACK); err != nil {
					return nil, err
				}
				return &ast.NewSliceExpr{Pos: tok.Pos, Init: first, LenExpr: lenExpr}, nil
			}
			elems := []ast.Expr{first}
			for p.cur().Kind == token.COMMA {
				p.next()
				if p.cur().Kind == token.RBRACK {
					break
				}
				el, err := p.parseExpr()
				if err != nil {
					return nil, err
				}
				elems = append(elems, el)
			}
			if _, err := p.expect(token.RBRACK); err != nil {
				return nil, err
			}
			return &ast.NewSliceExpr{Pos: tok.Pos, Elems: elems}, nil
		}
		inner, err := p.parseExpr()
		if err != nil {
			return nil, err
		}
		return &ast.NewExpr{Pos: tok.Pos, Expr: inner}, nil
	case token.KEEP:
		tok := p.next()
		inner, err := p.parseExpr()
		if err != nil {
			return nil, err
		}
		return &ast.KeepExpr{Pos: tok.Pos, Expr: inner}, nil
	case token.STAR:
		tok := p.next()
		inner, err := p.parseUnary()
		if err != nil {
			return nil, err
		}
		return &ast.DerefExpr{Pos: tok.Pos, Expr: inner}, nil
	case token.MINUS, token.BANG:
		tok := p.next()
		inner, err := p.parseUnary()
		if err != nil {
			return nil, err
		}
		return &ast.UnaryExpr{Pos: tok.Pos, Op: tok.Kind, Expr: inner}, nil
	default:
		return p.parsePrimaryExpr()
	}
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
		case token.LBRACK:
			p.next() // '['
			if p.cur().Kind == token.COLON {
				p.next() // ':'
				var high ast.Expr
				if p.cur().Kind != token.RBRACK {
					var err error
					high, err = p.parseExpr()
					if err != nil {
						return nil, err
					}
				}
				if _, err := p.expect(token.RBRACK); err != nil {
					return nil, err
				}
				expr = &ast.SliceExpr{Pos: tok.Pos, X: expr, Low: nil, High: high}
			} else {
				first, err := p.parseExpr()
				if err != nil {
					return nil, err
				}
				if p.cur().Kind == token.COLON {
					p.next() // ':'
					var high ast.Expr
					if p.cur().Kind != token.RBRACK {
						high, err = p.parseExpr()
						if err != nil {
							return nil, err
						}
					}
					if _, err := p.expect(token.RBRACK); err != nil {
						return nil, err
					}
					expr = &ast.SliceExpr{Pos: tok.Pos, X: expr, Low: first, High: high}
				} else {
					if _, err := p.expect(token.RBRACK); err != nil {
						return nil, err
					}
					expr = &ast.IndexExpr{Pos: tok.Pos, X: expr, Index: first}
				}
			}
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
		if !p.noStructLit && p.cur().Kind == token.LBRACE {
			return p.parseStructLit(tok.Pos, "", tok.Lit)
		}
		if !p.noStructLit && p.cur().Kind == token.DOT && p.peek().Kind == token.IDENT && p.peekAt(2).Kind == token.LBRACE {
			p.next() // '.'
			typeTok := p.next()
			return p.parseStructLit(tok.Pos, tok.Lit, typeTok.Lit)
		}
		return &ast.IdentExpr{Pos: tok.Pos, Name: tok.Lit}, nil
	case token.RESULT:
		p.next()
		return &ast.ResultExpr{Pos: tok.Pos}, nil
	case token.SELF:
		p.next()
		return &ast.SelfExpr{Pos: tok.Pos}, nil
	case token.DECIMAL:
		p.next()
		return &ast.IntLit{Pos: tok.Pos, Value: tok.Lit}, nil
	case token.BYTE:
		p.next()
		return &ast.ByteLit{Pos: tok.Pos, Value: tok.Lit[0]}, nil
	case token.TRUE:
		p.next()
		return &ast.BoolLit{Pos: tok.Pos, Value: true}, nil
	case token.FALSE:
		p.next()
		return &ast.BoolLit{Pos: tok.Pos, Value: false}, nil
	case token.STRING:
		p.next()
		return &ast.StringLit{Pos: tok.Pos, Value: tok.Lit}, nil
	case token.LPAREN:
		p.next()
		prev := p.noStructLit
		p.noStructLit = false
		inner, err := p.parseExpr()
		p.noStructLit = prev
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

func (p *Parser) parseStructLit(pos token.Pos, modName, typeName string) (*ast.StructLit, error) {
	if _, err := p.expect(token.LBRACE); err != nil {
		return nil, err
	}
	p.skipOptionalNewline()

	init, err := p.parseFieldInit()
	if err != nil {
		return nil, err
	}
	fields := []ast.FieldInit{init}

	for p.cur().Kind == token.COMMA {
		p.next()
		p.skipOptionalNewline()
		if p.cur().Kind == token.RBRACE {
			break
		}
		init, err := p.parseFieldInit()
		if err != nil {
			return nil, err
		}
		fields = append(fields, init)
	}
	p.skipOptionalNewline()
	if _, err := p.expect(token.RBRACE); err != nil {
		return nil, err
	}
	return &ast.StructLit{Pos: pos, Module: modName, TypeName: typeName, Fields: fields}, nil
}

func (p *Parser) parseFieldInit() (ast.FieldInit, error) {
	nameTok, err := p.expect(token.IDENT)
	if err != nil {
		return ast.FieldInit{}, err
	}
	if _, err := p.expect(token.COLON); err != nil {
		return ast.FieldInit{}, err
	}
	val, err := p.parseExpr()
	if err != nil {
		return ast.FieldInit{}, err
	}
	return ast.FieldInit{Pos: nameTok.Pos, Name: nameTok.Lit, Value: val}, nil
}

// Arguments = "(" [ EffectArgs ";" [ CallArgList ] | CallArgList ] ")" .
func (p *Parser) parseArguments(callee ast.Expr) (*ast.CallExpr, error) {
	lp, err := p.expect(token.LPAREN)
	if err != nil {
		return nil, err
	}
	call := &ast.CallExpr{Pos: lp.Pos, Callee: callee}

	if p.cur().Kind != token.RPAREN {
		firstList, err := p.parseCallArgList()
		if err != nil {
			return nil, err
		}
		if p.cur().Kind == token.SEMI {
			p.next()
			call.HasSemi = true
			call.EffectArgs = firstList
			if p.cur().Kind != token.RPAREN {
				pureList, err := p.parseCallArgList()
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

func (p *Parser) parseCallArgList() ([]ast.CallArg, error) {
	arg, err := p.parseCallArg()
	if err != nil {
		return nil, err
	}
	list := []ast.CallArg{arg}
	for p.cur().Kind == token.COMMA {
		p.next()
		arg, err := p.parseCallArg()
		if err != nil {
			return nil, err
		}
		list = append(list, arg)
	}
	return list, nil
}

func (p *Parser) parseCallArg() (ast.CallArg, error) {
	pos := p.cur().Pos
	mutate := false
	if p.cur().Kind == token.HASH {
		mutate = true
		p.next()
	}
	expr, err := p.parseExpr()
	if err != nil {
		return ast.CallArg{}, err
	}
	return ast.CallArg{Pos: pos, Mutate: mutate, Expr: expr}, nil
}
