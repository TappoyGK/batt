package cli

import (
	"fmt"
	"io"
	"os"
	"os/exec"
	"path/filepath"
	"strings"

	"batt0/internal/checker"
	"batt0/internal/codegen"
	"batt0/internal/module"
	"batt0/internal/parser"
	"batt0/internal/platform"
)

const Version = "0.1.0-batt0.11"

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
  emit <file.bp|file.bt>    Emit shared C header (.h) or generated C23 source (.c)

Common options:
  -P, --platform-path <dir> Add a platform search path (repeatable)
  --cc <path>               Clang binary path (default: clang)
  -h, --help                Show help
  -V, --version             Show version
`)
}

type commonOpts struct {
	platformPaths []string
	cc            string
	output        string
	noContracts   bool
	unchecked     bool
	file          string
	appArgs       []string
}

func parseArgs(cmd string, args []string) (*commonOpts, error) {
	opts := &commonOpts{
		cc: "clang",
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
		case "-o", "--output":
			if cmd != "build" && cmd != "emit" {
				return nil, fmt.Errorf("%s is not valid for the %s command", a, cmd)
			}
			i++
			if i >= len(args) {
				return nil, fmt.Errorf("%s requires an output path", a)
			}
			opts.output = args[i]
		case "--no-contracts":
			if cmd != "build" && cmd != "run" {
				return nil, fmt.Errorf("--no-contracts is only allowed with build or run")
			}
			opts.noContracts = true
		case "--unchecked":
			if cmd != "build" && cmd != "run" {
				return nil, fmt.Errorf("--unchecked is only allowed with build or run")
			}
			opts.unchecked = true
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
	if opts.noContracts {
		ccArgs = append(ccArgs, "-DBATT_NO_CONTRACTS")
	}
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
