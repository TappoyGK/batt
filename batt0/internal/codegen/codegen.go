package codegen

import (
	"fmt"
	"strings"

	"batt0/internal/ast"
	"batt0/internal/checker"
)

func cType(te ast.TypeExpr) string {
	if te.Name == "text" {
		if te.IsMut {
			return "batt_text *"
		}
		return "batt_text"
	}
	base := "batt_" + te.Name
	if te.IsMut {
		return base + " *"
	}
	return base
}

func cResolvedType(t checker.Type) string {
	if t.Named == nil {
		return "void"
	}
	if t.Named.Kind == checker.KindText {
		if t.IsMut {
			return "batt_text *"
		}
		return "batt_text"
	}
	base := "batt_" + t.Named.Name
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

	for _, decl := range pf.Decls {
		switch d := decl.(type) {
		case *ast.OpaqueTypeDecl:
			fmt.Fprintf(&b, "typedef struct batt_%s batt_%s;\n", d.Name, d.Name)
		case *ast.EffectDecl:
			fmt.Fprintf(&b, "typedef struct batt_%s batt_%s;\n", d.Name, d.Name)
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

func EmitSource(prog *checker.CheckedProgram, headerName string) string {
	var b strings.Builder
	fmt.Fprintf(&b, "#include %q\n\n", headerName)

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

	for i, fn := range prog.Source.Funcs {
		if i > 0 {
			b.WriteString("\n")
		}
		fi := prog.Funcs[fn.Name]
		params, unused := formatParams(fn.Sig, "")
		if fi.IsEntry {
			fmt.Fprintf(&b, "%s batt_%s(%s) {\n", cReturnType(fn.Sig.ReturnType), fn.Name, params)
		} else {
			fmt.Fprintf(&b, "static %s batt_fn_%s(%s) {\n", cReturnType(fn.Sig.ReturnType), fn.Name, params)
		}
		for _, u := range unused {
			fmt.Fprintf(&b, "    (void)%s;\n", u)
		}
		for _, stmt := range fn.Body.Stmts {
			emitStmt(&b, prog, stmt)
		}
		b.WriteString("}\n")
	}
	return b.String()
}

func emitStmt(b *strings.Builder, prog *checker.CheckedProgram, stmt ast.Stmt) {
	switch s := stmt.(type) {
	case *ast.CallStmt:
		fmt.Fprintf(b, "    %s;\n", emitExpr(prog, s.Expr))
	case *ast.ReturnStmt:
		if s.Value == nil {
			b.WriteString("    return;\n")
		} else {
			fmt.Fprintf(b, "    return %s;\n", emitExpr(prog, s.Value))
		}
	}
}

func emitExpr(prog *checker.CheckedProgram, expr ast.Expr) string {
	switch e := expr.(type) {
	case *ast.IdentExpr:
		return e.Name
	case *ast.StringLit:
		return fmt.Sprintf("((batt_text){ .ptr = (const uint8_t *)%s, .len = %d })", cStringLit(e.Value), len(e.Value))
	case *ast.ParenExpr:
		return "(" + emitExpr(prog, e.Expr) + ")"
	case *ast.DerefExpr:
		return "(*" + emitExpr(prog, e.Expr) + ")"
	case *ast.SelectorExpr:
		if sel, ok := prog.Selectors[e]; ok && sel.IsEnumValue {
			return fmt.Sprintf("batt_%s_%s", sel.EnumType.Name, sel.EnumName)
		}
		return emitExpr(prog, e.X) + "." + e.Name
	case *ast.CallExpr:
		res := prog.Calls[e]
		var args []string
		if res.Kind == checker.CallOp {
			if res.Arrow {
				args = append(args, emitExpr(prog, res.Receiver))
			} else {
				args = append(args, "&("+emitExpr(prog, res.Receiver)+")")
			}
		}
		for _, a := range e.EffectArgs {
			args = append(args, emitExpr(prog, a))
		}
		for _, a := range e.PureArgs {
			args = append(args, emitExpr(prog, a))
		}
		var callee string
		if res.Kind == checker.CallOp {
			callee = fmt.Sprintf("batt_%s_%s", res.Op.Owner.Name, res.Op.Name)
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
	b.WriteString("\nextern int32_t nondet_int32_t(void);\n")
	fmt.Fprintf(&b, "void batt_verify_%s(void) {\n", fn.Name)
	var callArgs []string
	for i, pt := range fi.Sig.PureParams {
		argName := fmt.Sprintf("arg_%d", i)
		switch pt.Named.Kind {
		case checker.KindEnum:
			fmt.Fprintf(&b, "    int32_t raw_%d = nondet_int32_t();\n", i)
			var conds []string
			for _, decl := range prog.Platform.Decls {
				if ed, ok := decl.(*ast.EnumDecl); ok && ed.Name == pt.Named.Name {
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
			fmt.Fprintf(&b, "    static const uint8_t buf_%d[] = \"\";\n", i)
			fmt.Fprintf(&b, "    batt_text %s = { .ptr = buf_%d, .len = 0 };\n", argName, i)
		default:
			fmt.Fprintf(&b, "    %s %s = {0};\n", cResolvedType(pt), argName)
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
