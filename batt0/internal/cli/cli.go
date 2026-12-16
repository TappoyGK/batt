package cli

import (
	"bytes"
	"context"
	"fmt"
	"io"
	"os"
	"os/exec"
	"path/filepath"
	"strconv"
	"strings"
	"time"

	"batt0/internal/ast"
	"batt0/internal/checker"
	"batt0/internal/codegen"
	"batt0/internal/module"
	"batt0/internal/parser"
	"batt0/internal/platform"
	"batt0/internal/token"
)

const Version = "0.1.0-batt0.10"

type IO struct {
	Stdout io.Writer
	Stderr io.Writer
}

func Run(args []string, stdio IO) int {
	if len(args) == 0 {
		printUsage(stdio.Stderr)
		return 2
	}
	cmd := args[0]
	rest := args[1:]

	switch cmd {
	case "-h", "--help", "help":
		printUsage(stdio.Stdout)
		return 0
	case "-V", "--version":
		fmt.Fprintf(stdio.Stdout, "batt %s\n", Version)
		return 0
	case "check":
		return runCheck(rest, stdio)
	case "build":
		return runBuild(rest, stdio)
	case "run":
		return runExec(rest, stdio)
	case "verify":
		return runVerify(rest, stdio)
	case "emit":
		return runEmit(rest, stdio)
	default:
		fmt.Fprintf(stdio.Stderr, "error: unknown command %q\n\n", cmd)
		printUsage(stdio.Stderr)
		return 2
	}
}

func printUsage(w io.Writer) {
	fmt.Fprint(w, `Usage: batt <command> [options] <file> [-- <args>...]

Commands:
  check <file.bt>           Check syntax, types, effect separation, and unused effects
  build <file.bt>           Transpile to C23 and compile/link with Clang
  run <file.bt>             Build and run (arguments after '--' are passed to the program)
  verify <file.bt>          Run bounded model checking with CBMC
  emit <file.bp|file.bt>    Emit shared C header (.h) or generated C23 source (.c)

Common options:
  -P, --platform-path <dir> Add a platform search path (repeatable)
  --cc <path>               Clang binary path (default: clang)
  --cbmc <path>             CBMC binary path (default: cbmc)
  -h, --help                Show help
  -V, --version             Show version
`)
}

type commonOpts struct {
	platformPaths []string
	cc            string
	cbmc          string
	output        string
	unchecked     bool
	verbose       bool
	unwind        int
	maxLen        int
	ci            bool
	timeoutSec    int
	mocks         []string
	cbmcArgs      []string
	file          string
	appArgs       []string
}

func parseArgs(cmd string, args []string) (*commonOpts, error) {
	opts := &commonOpts{
		cc:   "clang",
		cbmc: "cbmc",
	}
	for i := 0; i < len(args); i++ {
		a := args[i]
		if a == "--" {
			if cmd != "run" {
				return nil, fmt.Errorf("'--' is only allowed with the run command")
			}
			opts.appArgs = args[i+1:]
			break
		}
		switch a {
		case "-h", "--help":
			return nil, fmt.Errorf("HELP")
		case "-P", "--platform-path":
			i++
			if i >= len(args) {
				return nil, fmt.Errorf("%s requires a directory path", a)
			}
			opts.platformPaths = append(opts.platformPaths, args[i])
		case "--cc":
			i++
			if i >= len(args) {
				return nil, fmt.Errorf("--cc requires a path")
			}
			opts.cc = args[i]
		case "--cbmc":
			i++
			if i >= len(args) {
				return nil, fmt.Errorf("--cbmc requires a path")
			}
			opts.cbmc = args[i]
		case "-o", "--output":
			if cmd != "build" && cmd != "emit" {
				return nil, fmt.Errorf("%s is not valid for the %s command", a, cmd)
			}
			i++
			if i >= len(args) {
				return nil, fmt.Errorf("%s requires an output path", a)
			}
			opts.output = args[i]
		case "--unchecked":
			if cmd != "build" && cmd != "run" {
				return nil, fmt.Errorf("--unchecked is only allowed with build or run")
			}
			opts.unchecked = true
		case "--ci":
			if cmd != "verify" {
				return nil, fmt.Errorf("--ci is only allowed with the verify command")
			}
			opts.ci = true
		case "--verbose":
			if cmd != "verify" {
				return nil, fmt.Errorf("--verbose is only allowed with the verify command")
			}
			opts.verbose = true
		case "--max-len":
			if cmd != "verify" {
				return nil, fmt.Errorf("--max-len is only allowed with the verify command")
			}
			i++
			if i >= len(args) {
				return nil, fmt.Errorf("--max-len requires an integer")
			}
			n, err := strconv.Atoi(args[i])
			if err != nil || n <= 0 {
				return nil, fmt.Errorf("--max-len must be a positive integer")
			}
			opts.maxLen = n
		case "--timeout":
			if cmd != "verify" {
				return nil, fmt.Errorf("--timeout is only allowed with the verify command")
			}
			i++
			if i >= len(args) {
				return nil, fmt.Errorf("--timeout requires an integer (seconds)")
			}
			n, err := strconv.Atoi(args[i])
			if err != nil || n <= 0 {
				return nil, fmt.Errorf("--timeout must be a positive integer")
			}
			opts.timeoutSec = n
		case "--unwind":
			if cmd != "verify" {
				return nil, fmt.Errorf("--unwind is only allowed with the verify command")
			}
			i++
			if i >= len(args) {
				return nil, fmt.Errorf("--unwind requires an integer")
			}
			n, err := strconv.Atoi(args[i])
			if err != nil || n <= 0 {
				return nil, fmt.Errorf("--unwind must be a positive integer")
			}
			opts.unwind = n
		case "--mock":
			if cmd != "verify" {
				return nil, fmt.Errorf("--mock is only allowed with the verify command")
			}
			i++
			if i >= len(args) {
				return nil, fmt.Errorf("--mock requires a file path")
			}
			opts.mocks = append(opts.mocks, args[i])
		case "--cbmc-arg":
			if cmd != "verify" {
				return nil, fmt.Errorf("--cbmc-arg is only allowed with the verify command")
			}
			i++
			if i >= len(args) {
				return nil, fmt.Errorf("--cbmc-arg requires an argument")
			}
			opts.cbmcArgs = append(opts.cbmcArgs, args[i])
		default:
			if strings.HasPrefix(a, "-") {
				return nil, fmt.Errorf("unknown option %q", a)
			}
			if opts.file != "" {
				return nil, fmt.Errorf("expected a single input file (unexpected argument %q)", a)
			}
			opts.file = a
		}
	}
	if opts.file == "" {
		return nil, fmt.Errorf("missing input file")
	}
	return opts, nil
}

func loadAndCheck(btPath string, platformPaths []string) (*checker.CheckedProgram, *platform.Manifest, error) {
	btData, err := os.ReadFile(btPath)
	if err != nil {
		return nil, nil, err
	}
	sf, err := parser.ParseSource(btPath, string(btData))
	if err != nil {
		return nil, nil, err
	}
	if sf.PlatformName == "" {
		return nil, nil, fmt.Errorf("%s: main source file must start with a 'platform' clause", btPath)
	}
	m, err := platform.Resolve(sf.PlatformName, platformPaths, os.Getenv("BATT_PLATFORM_PATH"))
	if err != nil {
		return nil, nil, err
	}
	bpData, err := os.ReadFile(m.BPPath())
	if err != nil {
		return nil, nil, err
	}
	pf, err := parser.ParsePlatform(m.BPPath(), string(bpData))
	if err != nil {
		return nil, nil, err
	}
	mods, err := module.Load(sf, filepath.Dir(btPath), filepath.Join(m.Dir, "modules"))
	if err != nil {
		return nil, nil, err
	}
	prog, err := checker.CheckProgram(pf, mods, sf)
	if err != nil {
		return nil, nil, err
	}
	return prog, m, nil
}

func runCheck(args []string, stdio IO) int {
	opts, err := parseArgs("check", args)
	if err != nil {
		if err.Error() == "HELP" {
			printUsage(stdio.Stdout)
			return 0
		}
		fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
		return 2
	}
	if _, _, err := loadAndCheck(opts.file, opts.platformPaths); err != nil {
		fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
		return 1
	}
	return 0
}

func runEmit(args []string, stdio IO) int {
	opts, err := parseArgs("emit", args)
	if err != nil {
		if err.Error() == "HELP" {
			printUsage(stdio.Stdout)
			return 0
		}
		fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
		return 2
	}
	var out string
	if strings.HasSuffix(opts.file, ".bp") {
		data, err := os.ReadFile(opts.file)
		if err != nil {
			fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
			return 1
		}
		pf, err := parser.ParsePlatform(opts.file, string(data))
		if err != nil {
			fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
			return 1
		}
		if _, err := checker.Check(pf, nil); err != nil {
			fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
			return 1
		}
		out = codegen.EmitHeader(pf)
	} else {
		prog, m, err := loadAndCheck(opts.file, opts.platformPaths)
		if err != nil {
			fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
			return 1
		}
		out = codegen.EmitSource(prog, m.Name+".h")
	}

	if opts.output != "" {
		if err := os.WriteFile(opts.output, []byte(out), 0o644); err != nil {
			fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
			return 1
		}
		return 0
	}
	fmt.Fprint(stdio.Stdout, out)
	return 0
}

func resolvePkgConfig(pkgs []string) ([]string, []string, error) {
	if len(pkgs) == 0 {
		return nil, nil, nil
	}
	cflagsCmd := exec.Command("pkg-config", append([]string{"--cflags"}, pkgs...)...)
	cflagsOut, err := cflagsCmd.Output()
	if err != nil {
		return nil, nil, fmt.Errorf("pkg-config --cflags failed: %w", err)
	}
	libsCmd := exec.Command("pkg-config", append([]string{"--libs"}, pkgs...)...)
	libsOut, err := libsCmd.Output()
	if err != nil {
		return nil, nil, fmt.Errorf("pkg-config --libs failed: %w", err)
	}
	return strings.Fields(string(cflagsOut)), strings.Fields(string(libsOut)), nil
}

func compileBinary(opts *commonOpts, outBin string, stdio IO) error {
	prog, m, err := loadAndCheck(opts.file, opts.platformPaths)
	if err != nil {
		return err
	}
	tmpDir, err := os.MkdirTemp("", "batt-build-*")
	if err != nil {
		return err
	}
	defer os.RemoveAll(tmpDir)

	headerName := m.Name + ".h"
	headerPath := filepath.Join(tmpDir, headerName)
	appCPath := filepath.Join(tmpDir, "app.c")

	if err := os.WriteFile(headerPath, []byte(codegen.EmitHeaderWithLines(prog.Platform)), 0o644); err != nil {
		return err
	}
	if err := os.WriteFile(appCPath, []byte(codegen.EmitSourceWithLines(prog, headerName)), 0o644); err != nil {
		return err
	}

	bcfg := m.EffectiveBuild()
	pkgCFlags, pkgLDFlags, err := resolvePkgConfig(bcfg.PkgConfig)
	if err != nil {
		return err
	}

	ccArgs := []string{"-std=c23", "-I", tmpDir}
	if opts.unchecked {
		ccArgs = append(ccArgs, "-DBATT_UNCHECKED")
	}
	ccArgs = append(ccArgs, pkgCFlags...)
	ccArgs = append(ccArgs, bcfg.CFlags...)
	ccArgs = append(ccArgs, appCPath)
	ccArgs = append(ccArgs, m.ImplPaths()...)
	ccArgs = append(ccArgs, pkgLDFlags...)
	ccArgs = append(ccArgs, bcfg.LDFlags...)
	ccArgs = append(ccArgs, "-o", outBin)

	cmd := exec.Command(opts.cc, ccArgs...)
	cmd.Stdout = stdio.Stdout
	cmd.Stderr = stdio.Stderr
	if err := cmd.Run(); err != nil {
		return fmt.Errorf("compilation failed (%s): %w", opts.cc, err)
	}
	return nil
}

func runBuild(args []string, stdio IO) int {
	opts, err := parseArgs("build", args)
	if err != nil {
		if err.Error() == "HELP" {
			printUsage(stdio.Stdout)
			return 0
		}
		fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
		return 2
	}
	outBin := opts.output
	if outBin == "" {
		base := filepath.Base(opts.file)
		outBin = strings.TrimSuffix(base, filepath.Ext(base))
	}
	if err := compileBinary(opts, outBin, stdio); err != nil {
		fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
		return 1
	}
	return 0
}

func runExec(args []string, stdio IO) int {
	opts, err := parseArgs("run", args)
	if err != nil {
		if err.Error() == "HELP" {
			printUsage(stdio.Stdout)
			return 0
		}
		fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
		return 2
	}
	tmpDir, err := os.MkdirTemp("", "batt-run-*")
	if err != nil {
		fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
		return 1
	}
	defer os.RemoveAll(tmpDir)

	binPath := filepath.Join(tmpDir, "app")
	if err := compileBinary(opts, binPath, stdio); err != nil {
		fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
		return 1
	}

	cmd := exec.Command(binPath, opts.appArgs...)
	cmd.Stdout = stdio.Stdout
	cmd.Stderr = stdio.Stderr
	cmd.Stdin = os.Stdin
	if err := cmd.Run(); err != nil {
		if exitErr, ok := err.(*exec.ExitError); ok {
			return exitErr.ExitCode()
		}
		fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
		return 1
	}
	return 0
}

func BuildCBMCBaseArgs(unwind int, extra []string) []string {
	args := []string{
		"--bounds-check",
		"--pointer-check",
		"--signed-overflow-check",
		"--div-by-zero-check",
		"--unwinding-assertions",
	}
	if unwind > 0 {
		args = append(args, "--unwind", strconv.Itoa(unwind))
	}
	args = append(args, extra...)
	return args
}

type unannotatedLoopInfo struct {
	pos   token.Pos
	depth int
}

func findUnannotatedLoops(stmts []ast.Stmt, depth int) []unannotatedLoopInfo {
	var res []unannotatedLoopInfo
	for _, st := range stmts {
		switch s := st.(type) {
		case *ast.WhileStmt:
			nextDepth := depth + 1
			if len(s.Invariants) == 0 {
				res = append(res, unannotatedLoopInfo{pos: s.Pos, depth: nextDepth})
			}
			res = append(res, findUnannotatedLoops(s.Body.Stmts, nextDepth)...)
		case *ast.IfStmt:
			res = append(res, findUnannotatedLoops(s.Then.Stmts, depth)...)
			if s.ElseIf != nil {
				res = append(res, findUnannotatedLoops([]ast.Stmt{s.ElseIf}, depth)...)
			}
			if s.ElseBody != nil {
				res = append(res, findUnannotatedLoops(s.ElseBody.Stmts, depth)...)
			}
		case *ast.MatchStmt:
			for _, arm := range s.Arms {
				res = append(res, findUnannotatedLoops(arm.Body.Stmts, depth)...)
			}
		case *ast.ArenaStmt:
			res = append(res, findUnannotatedLoops(s.Body.Stmts, depth)...)
		}
	}
	return res
}

func printSlowHints(w io.Writer, fnName string, fn *ast.FuncDecl, ci bool) {
	if fn != nil {
		loops := findUnannotatedLoops(fn.Body.Stmts, 0)
		hasNested := false
		for _, l := range loops {
			if l.depth >= 2 {
				hasNested = true
				fmt.Fprintf(w, "  hint: %s: nested loop (depth %d) inside %s\n", l.pos, l.depth, fnName)
			} else {
				fmt.Fprintf(w, "  hint: %s: loop without `invariant` inside %s\n", l.pos, fnName)
			}
		}
		if hasNested {
			fmt.Fprintf(w, "  hint: extract the inner loop into a pure function with `ensures`, add a loop `invariant`, or use `--unwind`\n")
		} else if len(loops) > 0 {
			fmt.Fprintf(w, "  hint: add a loop `invariant` for unbounded proof, or adjust `--unwind`\n")
		}
	}
	if !ci {
		fmt.Fprintf(w, "  hint: use `--ci` for deeper CI verification or `--timeout <sec>` to bound verification time\n")
	}
}

func runVerify(args []string, stdio IO) int {
	opts, err := parseArgs("verify", args)
	if err != nil {
		if err.Error() == "HELP" {
			printUsage(stdio.Stdout)
			return 0
		}
		fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
		return 2
	}
	prog, m, err := loadAndCheck(opts.file, opts.platformPaths)
	if err != nil {
		fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
		return 1
	}

	vcfg := m.EffectiveVerify(opts.ci)
	unwind := opts.unwind
	if unwind == 0 {
		unwind = vcfg.Unwind
	}
	maxLen := opts.maxLen
	if maxLen == 0 {
		maxLen = vcfg.MaxLen
	}

	mockPaths := opts.mocks
	if len(mockPaths) == 0 {
		mockPaths = m.MockPaths()
	}

	tmpDir, err := os.MkdirTemp("", "batt-verify-*")
	if err != nil {
		fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
		return 1
	}
	defer os.RemoveAll(tmpDir)

	headerName := m.Name + ".h"
	headerPath := filepath.Join(tmpDir, headerName)
	if err := os.WriteFile(headerPath, []byte(codegen.EmitHeaderWithLines(prog.Platform)), 0o644); err != nil {
		fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
		return 1
	}

	extraArgs := append([]string(nil), opts.cbmcArgs...)
	if opts.ci {
		extraArgs = append(extraArgs, "-DBATT_VERIFY_CI")
	}
	extraArgs = append(extraArgs, fmt.Sprintf("-DBATT_VERIFY_MAX_LEN=%d", maxLen))
	baseArgs := BuildCBMCBaseArgs(unwind, extraArgs)
	profileName := "default"
	if opts.ci {
		profileName = "ci"
	}

	// Collect pure functions and methods from all modules and main source for modular per-function verification
	var pureFuncs []*checker.FuncInfo
	for _, mi := range prog.Modules {
		for _, fi := range mi.FuncOrder {
			if !fi.Sig.HasSemi {
				pureFuncs = append(pureFuncs, fi)
			}
		}
	}
	for _, fi := range prog.MainFuncOrder {
		if !fi.Sig.HasSemi {
			pureFuncs = append(pureFuncs, fi)
		}
	}

	if len(mockPaths) > 0 {
		fmt.Fprintf(stdio.Stdout, "[batt verify] scope: full program (with mock, modular), profile=%s, unwind=%d, max_len=%d, max_depth=%d\n", profileName, unwind, maxLen, codegen.VerifyMaxDepth)
	} else {
		fmt.Fprintf(stdio.Stdout, "[batt verify] scope: pure functions only (no platform mock; effect/entry functions not verified), profile=%s, unwind=%d, max_len=%d, max_depth=%d\n", profileName, unwind, maxLen, codegen.VerifyMaxDepth)
		if len(pureFuncs) == 0 {
			fmt.Fprintln(stdio.Stdout, "[batt verify] no pure functions to verify")
			fmt.Fprintln(stdio.Stdout, "VERIFICATION SUCCESSFUL (pure functions only)")
			return 0
		}
	}

	var passCount, failCount, timeoutCount, unverifiedCount int

	// 1. Verify each pure function individually (continue even after failures)
	if len(pureFuncs) > 0 {
		pureCPath := filepath.Join(tmpDir, "pure.c")
		var combined bytes.Buffer
		combined.WriteString(codegen.EmitSourceVerify(prog, headerName))
		for _, fi := range pureFuncs {
			if fi.EffectiveUnverifiedReason() != "" {
				continue
			}
			combined.WriteString(codegen.EmitPureHarness(prog, fi))
		}
		if err := os.WriteFile(pureCPath, combined.Bytes(), 0o644); err != nil {
			fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
			return 1
		}
		for _, fi := range pureFuncs {
			label := fi.DisplayName()
			if reason := fi.EffectiveUnverifiedReason(); reason != "" {
				fmt.Fprintf(stdio.Stdout, "[batt verify] %-16s ... UNVERIFIED (%s)\n", label, reason)
				unverifiedCount++
				continue
			}
			useLoopContracts := codegen.HasLoopInvariant(fi.Decl.Body.Stmts)
			switch runCBMCUnit(opts.cbmc, tmpDir, []string{pureCPath}, "batt_verify_"+fi.CName, baseArgs, opts.ci, maxLen, useLoopContracts, opts.verbose, fi.IsRecursive, label, fi.Decl, opts.timeoutSec, stdio) {
			case verifyPass:
				passCount++
			case verifyTimeout:
				timeoutCount++
			default:
				failCount++
			}
		}
	}

	// 2. If mock is present, report any unverified effectful recursive functions and verify entry/main
	if len(mockPaths) > 0 {
		for _, mi := range prog.Modules {
			for _, fi := range mi.FuncOrder {
				if fi.Sig.HasSemi && fi.UnverifiedReason != "" {
					fmt.Fprintf(stdio.Stdout, "[batt verify] %-16s ... UNVERIFIED (%s)\n", fi.DisplayName(), fi.UnverifiedReason)
					unverifiedCount++
				}
			}
		}
		for _, fi := range prog.MainFuncOrder {
			if fi.Sig.HasSemi && fi.UnverifiedReason != "" {
				fmt.Fprintf(stdio.Stdout, "[batt verify] %-16s ... UNVERIFIED (%s)\n", fi.DisplayName(), fi.UnverifiedReason)
				unverifiedCount++
			}
		}

		var entryFI *checker.FuncInfo
		var entryFn *ast.FuncDecl
		useLoopContracts := false
		for _, fn := range prog.Source.Funcs {
			fi := prog.Funcs[fn.Name]
			if fi != nil && fi.IsEntry {
				entryFI = fi
				entryFn = fn
			}
			if codegen.HasLoopInvariant(fn.Body.Stmts) {
				useLoopContracts = true
			}
		}

		if entryFI != nil && entryFI.EffectiveUnverifiedReason() != "" {
			fmt.Fprintf(stdio.Stdout, "[batt verify] %-16s ... UNVERIFIED (%s)\n", "main", entryFI.EffectiveUnverifiedReason())
			unverifiedCount++
		} else {
			appCPath := filepath.Join(tmpDir, "app.c")
			if err := os.WriteFile(appCPath, []byte(codegen.EmitSourceModular(prog, headerName)), 0o644); err != nil {
				fmt.Fprintf(stdio.Stderr, "error: %v\n", err)
				return 1
			}
			srcFiles := append([]string{appCPath}, mockPaths...)
			switch runCBMCUnit(opts.cbmc, tmpDir, srcFiles, "", baseArgs, opts.ci, maxLen, useLoopContracts, opts.verbose, false, "main", entryFn, opts.timeoutSec, stdio) {
			case verifyPass:
				passCount++
			case verifyTimeout:
				timeoutCount++
			default:
				failCount++
			}
		}
	}

	fmt.Fprintf(stdio.Stdout, "[batt verify] summary: %d passed, %d failed, %d timeout, %d unverified\n", passCount, failCount, timeoutCount, unverifiedCount)
	if failCount > 0 || timeoutCount > 0 {
		fmt.Fprintln(stdio.Stdout, "VERIFICATION FAILED")
		return 1
	}
	if unverifiedCount > 0 {
		fmt.Fprintln(stdio.Stdout, "VERIFICATION INCOMPLETE")
		return 1
	}
	if len(mockPaths) > 0 {
		fmt.Fprintln(stdio.Stdout, "VERIFICATION SUCCESSFUL")
	} else {
		fmt.Fprintln(stdio.Stdout, "VERIFICATION SUCCESSFUL (pure functions only)")
	}
	return 0
}

type verifyOutcome int

const (
	verifyPass verifyOutcome = iota
	verifyFail
	verifyTimeout
)

func runCBMCUnit(cbmcBin, tmpDir string, srcFiles []string, entryFunc string, baseArgs []string, ci bool, maxLen int, useLoopContracts bool, verbose bool, partial bool, label string, fn *ast.FuncDecl, timeoutSec int, stdio IO) verifyOutcome {
	ctx := context.Background()
	var cancel context.CancelFunc
	if timeoutSec > 0 {
		ctx, cancel = context.WithTimeout(ctx, time.Duration(timeoutSec)*time.Second)
		defer cancel()
	}
	start := time.Now()
	var outBuf, errBuf bytes.Buffer

	var cbmcArgs []string
	if useLoopContracts {
		gbPath := filepath.Join(tmpDir, label+".gb")
		instPath := filepath.Join(tmpDir, label+"_inst.gb")
		gotoCCArgs := []string{"-D__CPROVER__", fmt.Sprintf("-DBATT_VERIFY_MAX_LEN=%d", maxLen), "-I", tmpDir}
		if ci {
			gotoCCArgs = append(gotoCCArgs, "-DBATT_VERIFY_CI")
		}
		gotoCCArgs = append(gotoCCArgs, srcFiles...)
		if entryFunc != "" {
			wrapperPath := filepath.Join(tmpDir, label+"_main.c")
			wrapperSrc := fmt.Sprintf("#line 1 \"<batt generated>\"\nextern void %s(void);\nint main(void) { %s(); return 0; }\n", entryFunc, entryFunc)
			if err := os.WriteFile(wrapperPath, []byte(wrapperSrc), 0o644); err != nil {
				fmt.Fprintf(stdio.Stderr, "error: failed to write harness wrapper: %v\n", err)
				return verifyFail
			}
			gotoCCArgs = append(gotoCCArgs, wrapperPath)
		}
		gotoCCArgs = append(gotoCCArgs, "-o", gbPath)

		ccCmd := exec.CommandContext(ctx, "goto-cc", gotoCCArgs...)
		ccCmd.Stdout = &outBuf
		ccCmd.Stderr = &errBuf
		if err := ccCmd.Run(); err != nil {
			fmt.Fprintf(stdio.Stderr, "error: goto-cc failed for %s: %v\n%s%s", label, err, outBuf.String(), errBuf.String())
			return verifyFail
		}

		instCmd := exec.CommandContext(ctx, "goto-instrument", "--dfcc", "main", "--apply-loop-contracts", gbPath, instPath)
		instCmd.Stdout = &outBuf
		instCmd.Stderr = &errBuf
		if err := instCmd.Run(); err != nil {
			fmt.Fprintf(stdio.Stderr, "error: goto-instrument failed for %s: %v\n%s%s", label, err, outBuf.String(), errBuf.String())
			return verifyFail
		}

		cbmcArgs = append(cbmcArgs, instPath)
		cbmcArgs = append(cbmcArgs, baseArgs...)
	} else {
		cbmcArgs = append(cbmcArgs, "-I", tmpDir)
		cbmcArgs = append(cbmcArgs, srcFiles...)
		if entryFunc != "" {
			cbmcArgs = append(cbmcArgs, "--function", entryFunc)
		}
		cbmcArgs = append(cbmcArgs, baseArgs...)
	}
	cbmcArgs = append(cbmcArgs, "--json-ui", "--trace")

	outBuf.Reset()
	errBuf.Reset()
	cmd := exec.CommandContext(ctx, cbmcBin, cbmcArgs...)
	cmd.Stdout = &outBuf
	cmd.Stderr = &errBuf
	err := cmd.Run()
	elapsed := time.Since(start)

	if timeoutSec > 0 && ctx.Err() == context.DeadlineExceeded {
		if partial {
			fmt.Fprintf(stdio.Stdout, "[batt verify] %-16s ... TIMEOUT (partial, >%ds)\n", label, timeoutSec)
		} else {
			fmt.Fprintf(stdio.Stdout, "[batt verify] %-16s ... TIMEOUT (>%ds)\n", label, timeoutSec)
		}
		printSlowHints(stdio.Stdout, label, fn, ci)
		return verifyTimeout
	}
	if err != nil {
		if partial {
			fmt.Fprintf(stdio.Stdout, "[batt verify] %-16s ... FAIL (partial, %.2fs)\n", label, elapsed.Seconds())
		} else {
			fmt.Fprintf(stdio.Stdout, "[batt verify] %-16s ... FAIL (%.2fs)\n", label, elapsed.Seconds())
		}
		failures := parseCBMCFailures(outBuf.Bytes())
		for _, f := range failures {
			fmt.Fprintf(stdio.Stdout, "%s:%s: %s\n", f.File, f.Line, f.Message)
		}
		if verbose || len(failures) == 0 {
			if outBuf.Len() > 0 {
				stdio.Stdout.Write(outBuf.Bytes())
			}
			if errBuf.Len() > 0 {
				stdio.Stderr.Write(errBuf.Bytes())
			}
		}
		if _, ok := err.(*exec.ExitError); !ok {
			fmt.Fprintf(stdio.Stderr, "error: failed to run CBMC (%s): %v\n", cbmcBin, err)
		}
		return verifyFail
	}

	if partial {
		if elapsed >= 3*time.Second {
			fmt.Fprintf(stdio.Stdout, "[batt verify] %-16s ... PASS (partial, slow, %.2fs)\n", label, elapsed.Seconds())
		} else {
			fmt.Fprintf(stdio.Stdout, "[batt verify] %-16s ... PASS (partial, %.2fs)\n", label, elapsed.Seconds())
		}
	} else {
		status := "PASS"
		if elapsed >= 3*time.Second {
			status = "PASS (slow)"
		}
		fmt.Fprintf(stdio.Stdout, "[batt verify] %-16s ... %s (%.2fs)\n", label, status, elapsed.Seconds())
	}
	if elapsed >= 3*time.Second {
		printSlowHints(stdio.Stdout, label, fn, ci)
	}
	return verifyPass
}
