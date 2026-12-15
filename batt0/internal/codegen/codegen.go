package codegen

import (
	"fmt"
	"strings"

	"batt0/internal/ast"
	"batt0/internal/checker"
	"batt0/internal/token"
)

func cTypeName(name string) string {
	switch name {
	case "bool":
		return "bool"
	case "u8":
		return "uint8_t"
	case "i64":
		return "int64_t"
	case "text":
		return "batt_text"
	default:
		return "batt_" + name
	}
}

func cType(te ast.TypeExpr) string {
	base := cTypeName(te.Name)
	if te.IsMut {
		return base + " *"
	}
	return base
}

func cResolvedType(t checker.Type) string {
	if t.Named == nil {
		return "void"
	}
	base := cTypeName(t.Named.Name)
	if t.IsMut {
		return base + " *"
	}
	return base
}

func cReturnType(te *ast.TypeExpr) string {
	if te == nil {
		return "void"
	}
	return cType(*te)
}

func formatParams(sig ast.Signature, leading string) (string, []string) {
	var parts []string
	var unusedNames []string
	if leading != "" {
		parts = append(parts, leading)
	}
	idx := 0
	appendParam := func(p ast.Param) {
		name := p.Name
		if name == "_" {
			name = fmt.Sprintf("_batt_unused_%d", idx)
			idx++
			unusedNames = append(unusedNames, name)
		}
		parts = append(parts, fmt.Sprintf("%s %s", cType(p.Type), name))
	}
	for _, p := range sig.EffectParams {
		appendParam(p)
	}
	for _, p := range sig.PureParams {
		appendParam(p)
	}
	if len(parts) == 0 {
		return "void", unusedNames
	}
	return strings.Join(parts, ", "), unusedNames
}

func formatArgNames(sig ast.Signature, leading string) string {
	var parts []string
	if leading != "" {
		parts = append(parts, leading)
	}
	idx := 0
	appendArg := func(p ast.Param) {
		name := p.Name
		if name == "_" {
			name = fmt.Sprintf("_batt_unused_%d", idx)
			idx++
		}
		parts = append(parts, name)
	}
	for _, p := range sig.EffectParams {
		appendArg(p)
	}
	for _, p := range sig.PureParams {
		appendArg(p)
	}
	return strings.Join(parts, ", ")
}

func EmitHeader(pf *ast.PlatformFile) string {
	var b strings.Builder
	b.WriteString("#pragma once\n\n")
	b.WriteString("#include <stdbool.h>\n")
	b.WriteString("#include <stddef.h>\n")
	b.WriteString("#include <stdint.h>\n\n")
	b.WriteString("typedef struct {\n")
	b.WriteString("    const uint8_t *ptr;\n")
	b.WriteString("    size_t len;\n")
	b.WriteString("} batt_text;\n\n")

	b.WriteString("static inline int64_t batt_text_len(batt_text s) {\n")
	b.WriteString("    return (int64_t)s.len;\n")
	b.WriteString("}\n\n")

	b.WriteString("static inline uint8_t batt_text_byte(batt_text s, int64_t index) {\n")
	b.WriteString("#ifdef __CPROVER__\n")
	b.WriteString("    __CPROVER_assert(index >= 0 && (size_t)index < s.len, \"text.byte index out of bounds\");\n")
	b.WriteString("#endif\n")
	b.WriteString("    return s.ptr[index];\n")
	b.WriteString("}\n\n")

	for _, decl := range pf.Decls {
		switch d := decl.(type) {
		case *ast.OpaqueTypeDecl:
			fmt.Fprintf(&b, "typedef struct batt_%s batt_%s;\n", d.Name, d.Name)
		case *ast.EffectDecl:
			fmt.Fprintf(&b, "typedef struct batt_%s batt_%s;\n", d.Name, d.Name)
		case *ast.RefinedTypeDecl:
			fmt.Fprintf(&b, "typedef %s batt_%s;\n", cTypeName(d.BaseName), d.Name)
		case *ast.EnumDecl:
			fmt.Fprintf(&b, "\ntypedef enum batt_%s : int32_t {\n", d.Name)
			for _, item := range d.Items {
				fmt.Fprintf(&b, "    batt_%s_%s = %s,\n", d.Name, item.Name, item.Value)
			}
			fmt.Fprintf(&b, "} batt_%s;\n", d.Name)
		case *ast.EntryDecl:
			params, _ := formatParams(d.Sig, "")
			fmt.Fprintf(&b, "\n%s batt_%s(%s);\n", cReturnType(d.Sig.ReturnType), d.Name, params)
		case *ast.OperationDecl:
			recv := fmt.Sprintf("const batt_%s *self", d.TypeName)
			if d.Mutate {
				recv = fmt.Sprintf("batt_%s *self", d.TypeName)
			}
			params, _ := formatParams(d.Sig, recv)
			fmt.Fprintf(&b, "%s batt_%s_%s(%s);\n", cReturnType(d.Sig.ReturnType), d.TypeName, d.Name, params)
		}
	}
	return b.String()
}

type emitter struct {
	prog        *checker.CheckedProgram
	curFunc     *checker.FuncInfo
	paramRename map[string]string
}

func (em *emitter) emitRefinedPredFunc(b *strings.Builder, d *ast.RefinedTypeDecl) {
	nt := em.prog.Types[d.Name]
	baseCType := cTypeName(d.BaseName)
	cond := em.emitExpr(d.Cond)
	if nt.Base != nil && nt.Base.Kind == checker.KindRefined {
		cond = fmt.Sprintf("(_batt_pred_%s(_batt_self) && (%s))", nt.Base.Name, cond)
	}
	b.WriteString("#ifdef __CPROVER__\n")
	fmt.Fprintf(b, "static inline bool _batt_pred_%s(%s _batt_self) {\n", d.Name, baseCType)
	fmt.Fprintf(b, "    return %s;\n", cond)
	b.WriteString("}\n")
	b.WriteString("#endif\n\n")
}

func (em *emitter) opNeedsWrapper(opDecl *ast.OperationDecl, op *checker.OpInfo) bool {
	if len(opDecl.Contracts) > 0 {
		return true
	}
	for _, pt := range op.Sig.PureParams {
		if pt.IsRefined() {
			return true
		}
	}
	if op.Sig.ReturnType != nil && op.Sig.ReturnType.IsRefined() {
		return true
	}
	return false
}

func (em *emitter) funcNeedsCallWrapper(fi *checker.FuncInfo) bool {
	if hasRequires(fi) {
		return true
	}
	for _, pt := range fi.Sig.PureParams {
		if pt.IsRefined() {
			return true
		}
	}
	return false
}

func EmitSource(prog *checker.CheckedProgram, headerName string) string {
	var b strings.Builder
	em := &emitter{prog: prog}
	fmt.Fprintf(&b, "#include %q\n\n", headerName)

	// Refined types declared in source file
	for _, d := range prog.Source.Types {
		fmt.Fprintf(&b, "typedef %s batt_%s;\n", cTypeName(d.BaseName), d.Name)
	}
	if len(prog.Source.Types) > 0 {
		b.WriteString("\n")
	}

	// Refinement predicate helpers for platform & source refined types
	for _, decl := range prog.Platform.Decls {
		if d, ok := decl.(*ast.RefinedTypeDecl); ok {
			em.emitRefinedPredFunc(&b, d)
		}
	}
	for _, d := range prog.Source.Types {
		em.emitRefinedPredFunc(&b, d)
	}

	// Contract / refinement call wrappers for platform operations
	for _, decl := range prog.Platform.Decls {
		opDecl, ok := decl.(*ast.OperationDecl)
		if !ok {
			continue
		}
		op := prog.Types[opDecl.TypeName].Ops[opDecl.Name]
		if !em.opNeedsWrapper(opDecl, op) {
			continue
		}
		recv := fmt.Sprintf("const batt_%s *self", opDecl.TypeName)
		if opDecl.Mutate {
			recv = fmt.Sprintf("batt_%s *self", opDecl.TypeName)
		}
		params, _ := formatParams(opDecl.Sig, recv)
		argNames := formatArgNames(opDecl.Sig, "self")
		retType := cReturnType(opDecl.Sig.ReturnType)
		fmt.Fprintf(&b, "static inline %s _batt_call_%s_%s(%s) {\n", retType, opDecl.TypeName, opDecl.Name, params)
		emitParamRefinementChecks(&b, opDecl.Sig, op.Sig, true, "    ")
		emitContractChecks(&b, em, opDecl.Contracts, false, true, opDecl.TypeName+"."+opDecl.Name)
		if opDecl.Sig.ReturnType == nil {
			fmt.Fprintf(&b, "    batt_%s_%s(%s);\n", opDecl.TypeName, opDecl.Name, argNames)
			emitContractChecks(&b, em, opDecl.Contracts, true, false, opDecl.TypeName+"."+opDecl.Name)
		} else {
			fmt.Fprintf(&b, "    %s _batt_result = batt_%s_%s(%s);\n", retType, opDecl.TypeName, opDecl.Name, argNames)
			if op.Sig.ReturnType.IsRefined() {
				emitRefinementCheck(&b, op.Sig.ReturnType.Named.Name, "_batt_result", false, "    ")
			}
			emitContractChecks(&b, em, opDecl.Contracts, true, false, opDecl.TypeName+"."+opDecl.Name)
			b.WriteString("    return _batt_result;\n")
		}
		b.WriteString("}\n\n")
	}

	// Forward declarations for internal (non-entry) functions
	hasForward := false
	for _, fn := range prog.Source.Funcs {
		fi := prog.Funcs[fn.Name]
		if fi.IsEntry {
			continue
		}
		params, _ := formatParams(fn.Sig, "")
		fmt.Fprintf(&b, "static %s batt_fn_%s(%s);\n", cReturnType(fn.Sig.ReturnType), fn.Name, params)
		hasForward = true
	}
	if hasForward {
		b.WriteString("\n")
	}

	// Contract / refinement call wrappers for source functions
	for _, fn := range prog.Source.Funcs {
		fi := prog.Funcs[fn.Name]
		if !em.funcNeedsCallWrapper(fi) {
			continue
		}
		params, _ := formatParams(fn.Sig, "")
		argNames := formatArgNames(fn.Sig, "")
		retType := cReturnType(fn.Sig.ReturnType)
		target := "batt_fn_" + fn.Name
		if fi.IsEntry {
			target = "batt_" + fn.Name
		}
		fmt.Fprintf(&b, "static inline %s _batt_call_fn_%s(%s) {\n", retType, fn.Name, params)
		emitParamRefinementChecks(&b, fn.Sig, fi.Sig, true, "    ")
		em.emitFuncRequires(&b, fi, true)
		if fn.Sig.ReturnType == nil {
			fmt.Fprintf(&b, "    %s(%s);\n", target, argNames)
		} else {
			fmt.Fprintf(&b, "    return %s(%s);\n", target, argNames)
		}
		b.WriteString("}\n\n")
	}

	// Function definitions
	for i, fn := range prog.Source.Funcs {
		if i > 0 {
			b.WriteString("\n")
		}
		fi := prog.Funcs[fn.Name]
		em.curFunc = fi
		params, unused := formatParams(fn.Sig, "")
		if fi.IsEntry {
			fmt.Fprintf(&b, "%s batt_%s(%s) {\n", cReturnType(fn.Sig.ReturnType), fn.Name, params)
		} else {
			fmt.Fprintf(&b, "static %s batt_fn_%s(%s) {\n", cReturnType(fn.Sig.ReturnType), fn.Name, params)
		}
		for _, u := range unused {
			fmt.Fprintf(&b, "    (void)%s;\n", u)
		}
		emitParamRefinementChecks(&b, fn.Sig, fi.Sig, false, "    ")
		em.emitFuncRequires(&b, fi, false)
		for _, stmt := range fn.Body.Stmts {
			em.emitStmt(&b, stmt, "    ")
		}
		if fn.Sig.ReturnType == nil && hasEnsures(fi) {
			em.emitFuncEnsures(&b, fi, "    ")
		}
		b.WriteString("}\n")
	}
	return b.String()
}

func emitRefinementCheck(b *strings.Builder, typeName, exprStr string, isAssert bool, indent string) {
	b.WriteString("#ifdef __CPROVER__\n")
	if isAssert {
		fmt.Fprintf(b, "%s__CPROVER_assert(_batt_pred_%s(%s), \"refinement failed: %s\");\n", indent, typeName, exprStr, typeName)
	} else {
		fmt.Fprintf(b, "%s__CPROVER_assume(_batt_pred_%s(%s));\n", indent, typeName, exprStr)
	}
	b.WriteString("#endif\n")
}

func emitParamRefinementChecks(b *strings.Builder, astSig ast.Signature, sig checker.ResolvedSig, isAssert bool, indent string) {
	for i, p := range astSig.PureParams {
		if p.Name == "_" {
			continue
		}
		if sig.PureParams[i].IsRefined() {
			emitRefinementCheck(b, sig.PureParams[i].Named.Name, p.Name, isAssert, indent)
		}
	}
}

func hasRequires(fi *checker.FuncInfo) bool {
	for _, cl := range fi.Decl.Contracts {
		if !cl.IsEnsures {
			return true
		}
	}
	if fi.Entry != nil {
		for _, cl := range fi.Entry.Decl.Contracts {
			if !cl.IsEnsures {
				return true
			}
		}
	}
	return false
}

func hasEnsures(fi *checker.FuncInfo) bool {
	for _, cl := range fi.Decl.Contracts {
		if cl.IsEnsures {
			return true
		}
	}
	if fi.Entry != nil {
		for _, cl := range fi.Entry.Decl.Contracts {
			if cl.IsEnsures {
				return true
			}
		}
	}
	return false
}

func needsReturnCheck(fi *checker.FuncInfo) bool {
	if hasEnsures(fi) {
		return true
	}
	return fi.Sig.ReturnType != nil && fi.Sig.ReturnType.IsRefined()
}

func buildParamRename(entrySig, fnSig ast.Signature) map[string]string {
	m := map[string]string{}
	for i := range entrySig.EffectParams {
		if entrySig.EffectParams[i].Name != "_" && fnSig.EffectParams[i].Name != "_" {
			m[entrySig.EffectParams[i].Name] = fnSig.EffectParams[i].Name
		}
	}
	for i := range entrySig.PureParams {
		if entrySig.PureParams[i].Name != "_" && fnSig.PureParams[i].Name != "_" {
			m[entrySig.PureParams[i].Name] = fnSig.PureParams[i].Name
		}
	}
	return m
}

func (em *emitter) emitFuncRequires(b *strings.Builder, fi *checker.FuncInfo, isAssert bool) {
	if fi.Entry != nil && len(fi.Entry.Decl.Contracts) > 0 {
		em.paramRename = buildParamRename(fi.Entry.Decl.Sig, fi.Decl.Sig)
		emitContractChecks(b, em, fi.Entry.Decl.Contracts, false, isAssert, fi.Decl.Name)
		em.paramRename = nil
	}
	emitContractChecks(b, em, fi.Decl.Contracts, false, isAssert, fi.Decl.Name)
}

func (em *emitter) emitFuncEnsures(b *strings.Builder, fi *checker.FuncInfo, indent string) {
	if fi.Entry != nil && len(fi.Entry.Decl.Contracts) > 0 {
		em.paramRename = buildParamRename(fi.Entry.Decl.Sig, fi.Decl.Sig)
		emitContractChecksIndented(b, em, fi.Entry.Decl.Contracts, true, true, fi.Decl.Name, indent)
		em.paramRename = nil
	}
	emitContractChecksIndented(b, em, fi.Decl.Contracts, true, true, fi.Decl.Name, indent)
}

func emitContractChecks(b *strings.Builder, em *emitter, contracts []ast.ContractClause, wantEnsures bool, isAssert bool, label string) {
	emitContractChecksIndented(b, em, contracts, wantEnsures, isAssert, label, "    ")
}

func emitContractChecksIndented(b *strings.Builder, em *emitter, contracts []ast.ContractClause, wantEnsures bool, isAssert bool, label string, indent string) {
	var matching []ast.ContractClause
	for _, cl := range contracts {
		if cl.IsEnsures == wantEnsures {
			matching = append(matching, cl)
		}
	}
	if len(matching) == 0 {
		return
	}
	b.WriteString("#ifdef __CPROVER__\n")
	kind := "requires"
	if wantEnsures {
		kind = "ensures"
	}
	for _, cl := range matching {
		cond := em.emitExpr(cl.Cond)
		if isAssert {
			fmt.Fprintf(b, "%s__CPROVER_assert((%s), \"%s failed: %s\");\n", indent, cond, kind, label)
		} else {
			fmt.Fprintf(b, "%s__CPROVER_assume((%s));\n", indent, cond)
		}
	}
	b.WriteString("#endif\n")
}

func (em *emitter) emitStmt(b *strings.Builder, stmt ast.Stmt, indent string) {
	switch s := stmt.(type) {
	case *ast.LetStmt:
		t := em.prog.LetTypes[s]
		fmt.Fprintf(b, "%s%s %s = %s;\n", indent, cResolvedType(t), s.Name, em.emitExpr(s.Value))
		if t.IsRefined() {
			emitRefinementCheck(b, t.Named.Name, s.Name, true, indent)
		}

	case *ast.AssignStmt:
		t := em.prog.AssignTypes[s]
		fmt.Fprintf(b, "%s%s = %s;\n", indent, s.Name, em.emitExpr(s.Value))
		if t.IsRefined() {
			emitRefinementCheck(b, t.Named.Name, s.Name, true, indent)
		}

	case *ast.IfStmt:
		fmt.Fprintf(b, "%sif (%s) {\n", indent, em.emitCond(s.Cond))
		for _, st := range s.Then.Stmts {
			em.emitStmt(b, st, indent+"    ")
		}
		if s.ElseIf != nil {
			fmt.Fprintf(b, "%s} else ", indent)
			em.emitElseIf(b, s.ElseIf, indent)
		} else if s.ElseBody != nil {
			fmt.Fprintf(b, "%s} else {\n", indent)
			for _, st := range s.ElseBody.Stmts {
				em.emitStmt(b, st, indent+"    ")
			}
			fmt.Fprintf(b, "%s}\n", indent)
		} else {
			fmt.Fprintf(b, "%s}\n", indent)
		}

	case *ast.WhileStmt:
		fmt.Fprintf(b, "%swhile (%s) {\n", indent, em.emitCond(s.Cond))
		for _, st := range s.Body.Stmts {
			em.emitStmt(b, st, indent+"    ")
		}
		fmt.Fprintf(b, "%s}\n", indent)

	case *ast.MatchStmt:
		fmt.Fprintf(b, "%sswitch (%s) {\n", indent, em.emitExpr(s.Target))
		for _, arm := range s.Arms {
			fmt.Fprintf(b, "%scase batt_%s_%s: {\n", indent, arm.TypeName, arm.ItemName)
			for _, st := range arm.Body.Stmts {
				em.emitStmt(b, st, indent+"    ")
			}
			fmt.Fprintf(b, "%s    break;\n", indent)
			fmt.Fprintf(b, "%s}\n", indent)
		}
		fmt.Fprintf(b, "%s}\n", indent)

	case *ast.CallStmt:
		fmt.Fprintf(b, "%s%s;\n", indent, em.emitExpr(s.Expr))

	case *ast.ReturnStmt:
		if s.Value == nil {
			if hasEnsures(em.curFunc) {
				em.emitFuncEnsures(b, em.curFunc, indent)
			}
			fmt.Fprintf(b, "%sreturn;\n", indent)
		} else if needsReturnCheck(em.curFunc) {
			retType := cReturnType(em.curFunc.Decl.Sig.ReturnType)
			fmt.Fprintf(b, "%s{\n", indent)
			fmt.Fprintf(b, "%s    %s _batt_result = %s;\n", indent, retType, em.emitExpr(s.Value))
			if em.curFunc.Sig.ReturnType != nil && em.curFunc.Sig.ReturnType.IsRefined() {
				emitRefinementCheck(b, em.curFunc.Sig.ReturnType.Named.Name, "_batt_result", true, indent+"    ")
			}
			em.emitFuncEnsures(b, em.curFunc, indent+"    ")
			fmt.Fprintf(b, "%s    return _batt_result;\n", indent)
			fmt.Fprintf(b, "%s}\n", indent)
		} else {
			fmt.Fprintf(b, "%sreturn %s;\n", indent, em.emitExpr(s.Value))
		}
	}
}

func (em *emitter) emitElseIf(b *strings.Builder, s *ast.IfStmt, indent string) {
	fmt.Fprintf(b, "if (%s) {\n", em.emitCond(s.Cond))
	for _, st := range s.Then.Stmts {
		em.emitStmt(b, st, indent+"    ")
	}
	if s.ElseIf != nil {
		fmt.Fprintf(b, "%s} else ", indent)
		em.emitElseIf(b, s.ElseIf, indent)
	} else if s.ElseBody != nil {
		fmt.Fprintf(b, "%s} else {\n", indent)
		for _, st := range s.ElseBody.Stmts {
			em.emitStmt(b, st, indent+"    ")
		}
		fmt.Fprintf(b, "%s}\n", indent)
	} else {
		fmt.Fprintf(b, "%s}\n", indent)
	}
}

func (em *emitter) emitCond(expr ast.Expr) string {
	s := em.emitExpr(expr)
	if len(s) >= 2 && s[0] == '(' && s[len(s)-1] == ')' {
		return s[1 : len(s)-1]
	}
	return s
}

func (em *emitter) emitExpr(expr ast.Expr) string {
	switch e := expr.(type) {
	case *ast.IdentExpr:
		if em.paramRename != nil {
			if mapped, ok := em.paramRename[e.Name]; ok {
				return mapped
			}
		}
		return e.Name
	case *ast.ResultExpr:
		return "_batt_result"
	case *ast.SelfExpr:
		return "_batt_self"
	case *ast.IntLit:
		t := em.prog.ExprTypes[e]
		if t.Named != nil && t.Named.Underlying().Kind == checker.KindU8 {
			return fmt.Sprintf("((uint8_t)%s)", e.Value)
		}
		return fmt.Sprintf("INT64_C(%s)", e.Value)
	case *ast.ByteLit:
		return fmt.Sprintf("((uint8_t)%d)", e.Value)
	case *ast.BoolLit:
		if e.Value {
			return "true"
		}
		return "false"
	case *ast.StringLit:
		return fmt.Sprintf("((batt_text){ .ptr = (const uint8_t *)%s, .len = %d })", cStringLit(e.Value), len(e.Value))
	case *ast.ParenExpr:
		return "(" + em.emitExpr(e.Expr) + ")"
	case *ast.DerefExpr:
		return "(*" + em.emitExpr(e.Expr) + ")"
	case *ast.UnaryExpr:
		switch e.Op {
		case token.MINUS:
			return "(-(" + em.emitExpr(e.Expr) + "))"
		case token.BANG:
			return "(!(" + em.emitExpr(e.Expr) + "))"
		}
		return ""
	case *ast.BinaryExpr:
		return fmt.Sprintf("(%s %s %s)", em.emitExpr(e.Left), e.Op.String(), em.emitExpr(e.Right))
	case *ast.SelectorExpr:
		if sel, ok := em.prog.Selectors[e]; ok && sel.IsEnumValue {
			return fmt.Sprintf("batt_%s_%s", sel.EnumType.Name, sel.EnumName)
		}
		return em.emitExpr(e.X) + "." + e.Name
	case *ast.CallExpr:
		res := em.prog.Calls[e]
		var args []string
		if res.Kind == checker.CallOp {
			if res.Op.IsBuiltin {
				args = append(args, em.emitExpr(res.Receiver))
			} else if res.Arrow {
				args = append(args, em.emitExpr(res.Receiver))
			} else {
				args = append(args, "&("+em.emitExpr(res.Receiver)+")")
			}
		}
		for _, a := range e.EffectArgs {
			args = append(args, em.emitExpr(a))
		}
		for _, a := range e.PureArgs {
			args = append(args, em.emitExpr(a))
		}
		var callee string
		if res.Kind == checker.CallOp {
			if res.Op.IsBuiltin {
				callee = fmt.Sprintf("batt_%s_%s", res.Op.Owner.Name, res.Op.Name)
			} else if res.Op.Decl != nil && em.opNeedsWrapper(res.Op.Decl, res.Op) {
				callee = fmt.Sprintf("_batt_call_%s_%s", res.Op.Owner.Name, res.Op.Name)
			} else {
				callee = fmt.Sprintf("batt_%s_%s", res.Op.Owner.Name, res.Op.Name)
			}
		} else if em.funcNeedsCallWrapper(res.Func) {
			callee = "_batt_call_fn_" + res.Func.Decl.Name
		} else if res.Func.IsEntry {
			callee = "batt_" + res.Func.Decl.Name
		} else {
			callee = "batt_fn_" + res.Func.Decl.Name
		}
		return fmt.Sprintf("%s(%s)", callee, strings.Join(args, ", "))
	default:
		return ""
	}
}

func cStringLit(s string) string {
	var b strings.Builder
	b.WriteByte('"')
	for i := 0; i < len(s); i++ {
		c := s[i]
		switch c {
		case '"':
			b.WriteString(`\"`)
		case '\\':
			b.WriteString(`\\`)
		case '\n':
			b.WriteString(`\n`)
		case '\r':
			b.WriteString(`\r`)
		default:
			b.WriteByte(c)
		}
	}
	b.WriteByte('"')
	return b.String()
}

// EmitPureHarness appends a CBMC verification harness for a pure function.
func EmitPureHarness(prog *checker.CheckedProgram, fn *ast.FuncDecl) string {
	var b strings.Builder
	fi := prog.Funcs[fn.Name]
	b.WriteString("\nextern bool nondet_bool(void);\n")
	b.WriteString("extern uint8_t nondet_uint8_t(void);\n")
	b.WriteString("extern int32_t nondet_int32_t(void);\n")
	b.WriteString("extern int64_t nondet_int64_t(void);\n")
	fmt.Fprintf(&b, "void batt_verify_%s(void) {\n", fn.Name)
	var callArgs []string
	for i, pt := range fi.Sig.PureParams {
		argName := fmt.Sprintf("arg_%d", i)
		u := pt.Named.Underlying()
		switch u.Kind {
		case checker.KindBool:
			fmt.Fprintf(&b, "    %s %s = nondet_bool();\n", cResolvedType(pt), argName)
		case checker.KindU8:
			fmt.Fprintf(&b, "    %s %s = nondet_uint8_t();\n", cResolvedType(pt), argName)
		case checker.KindI64:
			fmt.Fprintf(&b, "    %s %s = nondet_int64_t();\n", cResolvedType(pt), argName)
		case checker.KindEnum:
			fmt.Fprintf(&b, "    int32_t raw_%d = nondet_int32_t();\n", i)
			var conds []string
			for _, decl := range prog.Platform.Decls {
				if ed, ok := decl.(*ast.EnumDecl); ok && ed.Name == u.Name {
					for _, item := range ed.Items {
						conds = append(conds, fmt.Sprintf("raw_%d == batt_%s_%s", i, ed.Name, item.Name))
					}
				}
			}
			if len(conds) > 0 {
				fmt.Fprintf(&b, "    __CPROVER_assume(%s);\n", strings.Join(conds, " || "))
			}
			fmt.Fprintf(&b, "    %s %s = (%s)raw_%d;\n", cResolvedType(pt), argName, cResolvedType(pt), i)
		case checker.KindText:
			fmt.Fprintf(&b, "    uint8_t buf_%d[4];\n", i)
			fmt.Fprintf(&b, "    for (size_t k_%d = 0; k_%d < 4; k_%d++) { buf_%d[k_%d] = nondet_uint8_t(); }\n", i, i, i, i, i)
			fmt.Fprintf(&b, "    int64_t len_%d = nondet_int64_t();\n", i)
			fmt.Fprintf(&b, "    __CPROVER_assume(len_%d >= 0 && len_%d <= 4);\n", i, i)
			fmt.Fprintf(&b, "    %s %s = { .ptr = buf_%d, .len = (size_t)len_%d };\n", cResolvedType(pt), argName, i, i)
		default:
			fmt.Fprintf(&b, "    %s %s = {0};\n", cResolvedType(pt), argName)
		}
		if pt.IsRefined() {
			fmt.Fprintf(&b, "    __CPROVER_assume(_batt_pred_%s(%s));\n", pt.Named.Name, argName)
		}
		callArgs = append(callArgs, argName)
	}
	callee := "batt_fn_" + fn.Name
	if fi.IsEntry {
		callee = "batt_" + fn.Name
	}
	if fi.Sig.ReturnType == nil {
		fmt.Fprintf(&b, "    %s(%s);\n", callee, strings.Join(callArgs, ", "))
	} else {
		fmt.Fprintf(&b, "    %s _ret = %s(%s);\n", cResolvedType(*fi.Sig.ReturnType), callee, strings.Join(callArgs, ", "))
		b.WriteString("    (void)_ret;\n")
	}
	b.WriteString("}\n")
	return b.String()
}
