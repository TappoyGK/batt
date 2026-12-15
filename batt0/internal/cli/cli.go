package cli

import (
	"bytes"
	"fmt"
	"io"
	"os"
	"os/exec"
	"path/filepath"
	"strconv"
	"strings"

	"batt0/internal/ast"
	"batt0/internal/checker"
	"batt0/internal/codegen"
	"batt0/internal/parser"
	"batt0/internal/platform"
)

const Version = "0.1.0-batt0"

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
		fmt.Fprintf(stdio.Stderr, "エラー: 未知のコマンド %q\n\n", cmd)
		printUsage(stdio.Stderr)
		return 2
	}
}

func printUsage(w io.Writer) {
	fmt.Fprint(w, `使い方: batt <command> [options] <file> [-- <args>...]

コマンド:
  check <file.bt>           構文・型・エフェクト分離・未使用エフェクトを検査
  build <file.bt>           C23 変換後に Clang でコンパイル・リンク
  run <file.bt>             ビルドして実行（-- 以降はアプリへ渡す）
  verify <file.bt>          CBMC による有界モデル検査を実行
  emit <file.bp|file.bt>    共通 C ヘッダ (.h) または生成 C23 ソース (.c) を出力

共通オプション:
  -P, --platform-path <dir> プラットフォーム検索パスを追加（複数回指定可）
  --cc <path>               Clang バイナリを指定（既定: clang）
  --cbmc <path>             CBMC バイナリを指定（既定: cbmc）
  -h, --help                ヘルプを表示
  -V, --version             バージョンを表示
`)
}

type commonOpts struct {
	platformPaths []string
	cc            string
	cbmc          string
	output        string
	unwind        int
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
				return nil, fmt.Errorf("'--' は run コマンドでのみ使用できます")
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
				return nil, fmt.Errorf("%s にディレクトリが必要です", a)
			}
			opts.platformPaths = append(opts.platformPaths, args[i])
		case "--cc":
			i++
			if i >= len(args) {
				return nil, fmt.Errorf("--cc にパスが必要です")
			}
			opts.cc = args[i]
		case "--cbmc":
			i++
			if i >= len(args) {
				return nil, fmt.Errorf("--cbmc にパスが必要です")
			}
			opts.cbmc = args[i]
		case "-o", "--output":
			if cmd != "build" && cmd != "emit" {
				return nil, fmt.Errorf("%s は %s コマンドでは使用できません", a, cmd)
			}
			i++
			if i >= len(args) {
				return nil, fmt.Errorf("%s に出力先が必要です", a)
			}
			opts.output = args[i]
		case "--unwind":
			if cmd != "verify" {
				return nil, fmt.Errorf("--unwind は verify コマンドでのみ使用できます")
			}
			i++
			if i >= len(args) {
				return nil, fmt.Errorf("--unwind に整数が必要です")
			}
			n, err := strconv.Atoi(args[i])
			if err != nil || n <= 0 {
				return nil, fmt.Errorf("--unwind は正の整数である必要があります")
			}
			opts.unwind = n
		case "--mock":
			if cmd != "verify" {
				return nil, fmt.Errorf("--mock は verify コマンドでのみ使用できます")
			}
			i++
			if i >= len(args) {
				return nil, fmt.Errorf("--mock にファイルパスが必要です")
			}
			opts.mocks = append(opts.mocks, args[i])
		case "--cbmc-arg":
			if cmd != "verify" {
				return nil, fmt.Errorf("--cbmc-arg は verify コマンドでのみ使用できます")
			}
			i++
			if i >= len(args) {
				return nil, fmt.Errorf("--cbmc-arg に引数が必要です")
			}
			opts.cbmcArgs = append(opts.cbmcArgs, args[i])
		default:
			if strings.HasPrefix(a, "-") {
				return nil, fmt.Errorf("未知のオプション %q", a)
			}
			if opts.file != "" {
				return nil, fmt.Errorf("入力ファイルは 1 つだけ指定してください（余分な引数: %q）", a)
			}
			opts.file = a
		}
	}
	if opts.file == "" {
		return nil, fmt.Errorf("入力ファイルが必要です")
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
	prog, err := checker.Check(pf, sf)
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
		fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
		return 2
	}
	if _, _, err := loadAndCheck(opts.file, opts.platformPaths); err != nil {
		fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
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
		fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
		return 2
	}
	var out string
	if strings.HasSuffix(opts.file, ".bp") {
		data, err := os.ReadFile(opts.file)
		if err != nil {
			fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
			return 1
		}
		pf, err := parser.ParsePlatform(opts.file, string(data))
		if err != nil {
			fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
			return 1
		}
		if _, err := checker.Check(pf, nil); err != nil {
			fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
			return 1
		}
		out = codegen.EmitHeader(pf)
	} else {
		prog, m, err := loadAndCheck(opts.file, opts.platformPaths)
		if err != nil {
			fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
			return 1
		}
		out = codegen.EmitSource(prog, m.Name+".h")
	}

	if opts.output != "" {
		if err := os.WriteFile(opts.output, []byte(out), 0o644); err != nil {
			fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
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
		return nil, nil, fmt.Errorf("pkg-config --cflags に失敗しました: %w", err)
	}
	libsCmd := exec.Command("pkg-config", append([]string{"--libs"}, pkgs...)...)
	libsOut, err := libsCmd.Output()
	if err != nil {
		return nil, nil, fmt.Errorf("pkg-config --libs に失敗しました: %w", err)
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

	if err := os.WriteFile(headerPath, []byte(codegen.EmitHeader(prog.Platform)), 0o644); err != nil {
		return err
	}
	if err := os.WriteFile(appCPath, []byte(codegen.EmitSource(prog, headerName)), 0o644); err != nil {
		return err
	}

	bcfg := m.EffectiveBuild()
	pkgCFlags, pkgLDFlags, err := resolvePkgConfig(bcfg.PkgConfig)
	if err != nil {
		return err
	}

	ccArgs := []string{"-std=c23", "-I", tmpDir}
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
		return fmt.Errorf("コンパイルに失敗しました (%s): %w", opts.cc, err)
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
		fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
		return 2
	}
	outBin := opts.output
	if outBin == "" {
		base := filepath.Base(opts.file)
		outBin = strings.TrimSuffix(base, filepath.Ext(base))
	}
	if err := compileBinary(opts, outBin, stdio); err != nil {
		fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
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
		fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
		return 2
	}
	tmpDir, err := os.MkdirTemp("", "batt-run-*")
	if err != nil {
		fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
		return 1
	}
	defer os.RemoveAll(tmpDir)

	binPath := filepath.Join(tmpDir, "app")
	if err := compileBinary(opts, binPath, stdio); err != nil {
		fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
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
		fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
		return 1
	}
	return 0
}

func BuildCBMCBaseArgs(unwind int, extra []string) []string {
	args := []string{
		"--bounds-check",
		"--pointer-check",
		"--signed-overflow-check",
		"--unwinding-assertions",
	}
	if unwind > 0 {
		args = append(args, "--unwind", strconv.Itoa(unwind))
	}
	args = append(args, extra...)
	return args
}

func runVerify(args []string, stdio IO) int {
	opts, err := parseArgs("verify", args)
	if err != nil {
		if err.Error() == "HELP" {
			printUsage(stdio.Stdout)
			return 0
		}
		fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
		return 2
	}
	prog, m, err := loadAndCheck(opts.file, opts.platformPaths)
	if err != nil {
		fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
		return 1
	}

	unwind := opts.unwind
	if unwind == 0 {
		unwind = m.Verify.Unwind
	}

	mockPaths := opts.mocks
	if len(mockPaths) == 0 {
		mockPaths = m.MockPaths()
	}

	tmpDir, err := os.MkdirTemp("", "batt-verify-*")
	if err != nil {
		fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
		return 1
	}
	defer os.RemoveAll(tmpDir)

	headerName := m.Name + ".h"
	headerPath := filepath.Join(tmpDir, headerName)
	appCPath := filepath.Join(tmpDir, "app.c")

	if err := os.WriteFile(headerPath, []byte(codegen.EmitHeader(prog.Platform)), 0o644); err != nil {
		fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
		return 1
	}

	appSrc := codegen.EmitSource(prog, headerName)
	baseArgs := BuildCBMCBaseArgs(unwind, opts.cbmcArgs)

	if len(mockPaths) > 0 {
		if err := os.WriteFile(appCPath, []byte(appSrc), 0o644); err != nil {
			fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
			return 1
		}
		cbmcArgs := []string{"-I", tmpDir, appCPath}
		cbmcArgs = append(cbmcArgs, mockPaths...)
		cbmcArgs = append(cbmcArgs, baseArgs...)

		fmt.Fprintf(stdio.Stdout, "[batt verify] 対象: 全体（モックあり）, unwind=%d\n", unwind)
		if code := execCBMC(opts.cbmc, cbmcArgs, stdio); code != 0 {
			return code
		}
		return 0
	}

	// No mock: verify pure functions only
	var pureFuncs []*ast.FuncDecl
	for _, fn := range prog.Source.Funcs {
		if !fn.Sig.HasSemi {
			pureFuncs = append(pureFuncs, fn)
		}
	}
	fmt.Fprintf(stdio.Stdout, "[batt verify] 対象: 純粋関数のみ（モック未提供のためエフェクト関数・入口関数は未検証）, unwind=%d\n", unwind)
	if len(pureFuncs) == 0 {
		fmt.Fprintln(stdio.Stdout, "[batt verify] 検証対象の純粋関数はありません")
		return 0
	}

	var combined bytes.Buffer
	combined.WriteString(appSrc)
	for _, fn := range pureFuncs {
		combined.WriteString(codegen.EmitPureHarness(prog, fn))
	}
	if err := os.WriteFile(appCPath, combined.Bytes(), 0o644); err != nil {
		fmt.Fprintf(stdio.Stderr, "エラー: %v\n", err)
		return 1
	}

	for _, fn := range pureFuncs {
		cbmcArgs := []string{"-I", tmpDir, appCPath, "--function", "batt_verify_" + fn.Name}
		cbmcArgs = append(cbmcArgs, baseArgs...)
		fmt.Fprintf(stdio.Stdout, "[batt verify] 純粋関数 %s を検証中...\n", fn.Name)
		if code := execCBMC(opts.cbmc, cbmcArgs, stdio); code != 0 {
			return code
		}
	}
	return 0
}

func execCBMC(cbmcBin string, args []string, stdio IO) int {
	cmd := exec.Command(cbmcBin, args...)
	cmd.Stdout = stdio.Stdout
	cmd.Stderr = stdio.Stderr
	if err := cmd.Run(); err != nil {
		if exitErr, ok := err.(*exec.ExitError); ok {
			return exitErr.ExitCode()
		}
		fmt.Fprintf(stdio.Stderr, "エラー: CBMC の起動に失敗しました (%s): %v\n", cbmcBin, err)
		return 1
	}
	return 0
}
