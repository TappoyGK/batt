package checker

import (
	"fmt"

	"batt0/internal/ast"
)

func analyzeRecursion(prog *CheckedProgram) error {
	var allFuncs []*FuncInfo
	for _, mi := range prog.Modules {
		allFuncs = append(allFuncs, mi.FuncOrder...)
	}
	allFuncs = append(allFuncs, prog.MainFuncOrder...)
	if len(allFuncs) == 0 {
		return nil
	}

	// Build direct call graph among batt-defined functions and methods.
	edges := make(map[*FuncInfo][]*FuncInfo, len(allFuncs))
	edgeSet := make(map[*FuncInfo]map[*FuncInfo]bool, len(allFuncs))
	for _, fi := range allFuncs {
		seen := map[*FuncInfo]bool{}
		var list []*FuncInfo
		var calls []*ast.CallExpr
		if fi.Decl != nil && fi.Decl.Body != nil {
			collectCallsInStmts(fi.Decl.Body.Stmts, &calls)
		}
		for _, call := range calls {
			callee := resolveCallFunc(prog, call)
			if callee != nil && !seen[callee] {
				seen[callee] = true
				list = append(list, callee)
			}
		}
		edges[fi] = list
		edgeSet[fi] = seen
	}

	// Tarjan's SCC algorithm.
	index := 0
	indices := map[*FuncInfo]int{}
	lowlink := map[*FuncInfo]int{}
	onStack := map[*FuncInfo]bool{}
	var stack []*FuncInfo
	nextGroup := 1

	var strongConnect func(v *FuncInfo)
	strongConnect = func(v *FuncInfo) {
		index++
		indices[v] = index
		lowlink[v] = index
		stack = append(stack, v)
		onStack[v] = true

		for _, w := range edges[v] {
			if indices[w] == 0 {
				strongConnect(w)
				if lowlink[w] < lowlink[v] {
					lowlink[v] = lowlink[w]
				}
			} else if onStack[w] {
				if indices[w] < lowlink[v] {
					lowlink[v] = indices[w]
				}
			}
		}

		if lowlink[v] == indices[v] {
			var comp []*FuncInfo
			for {
				w := stack[len(stack)-1]
				stack = stack[:len(stack)-1]
				onStack[w] = false
				comp = append(comp, w)
				if w == v {
					break
				}
			}
			isRec := len(comp) > 1 || (len(comp) == 1 && edgeSet[comp[0]][comp[0]])
			if isRec {
				gid := nextGroup
				nextGroup++
				for _, m := range comp {
					m.IsRecursive = true
					m.RecursionGroup = gid
				}
			}
		}
	}

	for _, fi := range allFuncs {
		if indices[fi] == 0 {
			strongConnect(fi)
		}
	}

	// Forbid calling any function in the same recursion group from a contract clause.
	for _, fi := range allFuncs {
		if fi.RecursionGroup == 0 {
			continue
		}
		if err := checkContractNoSameGroupCalls(prog, fi, fi.Decl.Contracts); err != nil {
			return err
		}
		if fi.HeaderDecl != nil {
			if err := checkContractNoSameGroupCalls(prog, fi, fi.HeaderDecl.Contracts); err != nil {
				return err
			}
		}
		if fi.Entry != nil {
			if err := checkContractNoSameGroupCalls(prog, fi, fi.Entry.Decl.Contracts); err != nil {
				return err
			}
		}
	}

	// Classify unsupported recursive functions.
	for _, fi := range allFuncs {
		if !fi.IsRecursive {
			continue
		}
		if fi.Sig.HasSemi {
			fi.UnverifiedReason = "recursive function with effect parameters"
		} else if fi.RecvMutate {
			fi.UnverifiedReason = "recursive mutating method"
		} else if fi.HasMutPureParam() {
			fi.UnverifiedReason = "recursive function with mut parameter"
		}
	}

	// Propagate reachability to unverified recursive functions.
	for _, fi := range allFuncs {
		if fi.UnverifiedReason != "" {
			continue
		}
		visited := map[*FuncInfo]bool{fi: true}
		var target *FuncInfo
		var dfs func(u *FuncInfo)
		dfs = func(u *FuncInfo) {
			if target != nil {
				return
			}
			for _, w := range edges[u] {
				if w.UnverifiedReason != "" {
					target = w
					return
				}
				if !visited[w] {
					visited[w] = true
					dfs(w)
					if target != nil {
						return
					}
				}
			}
		}
		dfs(fi)
		if target != nil {
			fi.ReachesUnverifiedReason = fmt.Sprintf("calls unverified recursive function %s", target.DisplayName())
		}
	}

	return nil
}

func resolveCallFunc(prog *CheckedProgram, call *ast.CallExpr) *FuncInfo {
	res := prog.Calls[call]
	if res == nil {
		return nil
	}
	if res.Kind == CallFunc {
		return res.Func
	}
	if res.Kind == CallOp && res.Op != nil && res.Op.Func != nil {
		return res.Op.Func
	}
	return nil
}

func checkContractNoSameGroupCalls(prog *CheckedProgram, fi *FuncInfo, contracts []ast.ContractClause) error {
	for _, cl := range contracts {
		var calls []*ast.CallExpr
		collectCallsInExpr(cl.Cond, &calls)
		for _, call := range calls {
			callee := resolveCallFunc(prog, call)
			if callee != nil && callee.RecursionGroup == fi.RecursionGroup {
				return fmt.Errorf("%s: contract cannot call function %q in the same recursion group", call.Span(), callee.DisplayName())
			}
		}
	}
	return nil
}

func collectCallsInStmts(stmts []ast.Stmt, out *[]*ast.CallExpr) {
	for _, st := range stmts {
		switch s := st.(type) {
		case *ast.LetStmt:
			collectCallsInExpr(s.Value, out)
		case *ast.AssignStmt:
			collectCallsInExpr(s.DerefExpr, out)
			collectCallsInExpr(s.IndexExpr, out)
			collectCallsInExpr(s.Value, out)
		case *ast.IfStmt:
			collectCallsInExpr(s.Cond, out)
			if s.Then != nil {
				collectCallsInStmts(s.Then.Stmts, out)
			}
			if s.ElseIf != nil {
				collectCallsInStmts([]ast.Stmt{s.ElseIf}, out)
			}
			if s.ElseBody != nil {
				collectCallsInStmts(s.ElseBody.Stmts, out)
			}
		case *ast.WhileStmt:
			collectCallsInExpr(s.Cond, out)
			if s.Body != nil {
				collectCallsInStmts(s.Body.Stmts, out)
			}
		case *ast.MatchStmt:
			collectCallsInExpr(s.Target, out)
			for _, arm := range s.Arms {
				if arm.Body != nil {
					collectCallsInStmts(arm.Body.Stmts, out)
				}
			}
		case *ast.ArenaStmt:
			if s.Body != nil {
				collectCallsInStmts(s.Body.Stmts, out)
			}
		case *ast.CallStmt:
			collectCallsInExpr(s.Expr, out)
		case *ast.ReturnStmt:
			collectCallsInExpr(s.Value, out)
		}
	}
}

func collectCallsInExpr(expr ast.Expr, out *[]*ast.CallExpr) {
	if expr == nil {
		return
	}
	switch e := expr.(type) {
	case *ast.CallExpr:
		*out = append(*out, e)
		collectCallsInExpr(e.Callee, out)
		for _, a := range e.EffectArgs {
			collectCallsInExpr(a.Expr, out)
		}
		for _, a := range e.PureArgs {
			collectCallsInExpr(a.Expr, out)
		}
	case *ast.BinaryExpr:
		collectCallsInExpr(e.Left, out)
		collectCallsInExpr(e.Right, out)
	case *ast.UnaryExpr:
		collectCallsInExpr(e.Expr, out)
	case *ast.ParenExpr:
		collectCallsInExpr(e.Expr, out)
	case *ast.DerefExpr:
		collectCallsInExpr(e.Expr, out)
	case *ast.NewExpr:
		collectCallsInExpr(e.Expr, out)
	case *ast.NewSliceExpr:
		collectCallsInExpr(e.Init, out)
		collectCallsInExpr(e.LenExpr, out)
		for _, el := range e.Elems {
			collectCallsInExpr(el, out)
		}
	case *ast.IndexExpr:
		collectCallsInExpr(e.X, out)
		collectCallsInExpr(e.Index, out)
	case *ast.SliceExpr:
		collectCallsInExpr(e.X, out)
		collectCallsInExpr(e.Low, out)
		collectCallsInExpr(e.High, out)
	case *ast.KeepExpr:
		collectCallsInExpr(e.Expr, out)
	case *ast.StructLit:
		for _, f := range e.Fields {
			collectCallsInExpr(f.Value, out)
		}
	case *ast.SelectorExpr:
		collectCallsInExpr(e.X, out)
	}
}
