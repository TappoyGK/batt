package cli

import (
	"bytes"
	"os"
	"os/exec"
	"path/filepath"
	"strings"
	"testing"
)

func TestBatt1FoundationBuildAndRun(t *testing.T) {
	root := repoRoot(t)
	platformsDir := filepath.Join(root, "platforms")
	mainBT := filepath.Join(root, "batt1", "main.bt")
	binPath := filepath.Join(t.TempDir(), "batt1")

	var out, errBuf bytes.Buffer
	if code := Run([]string{"build", mainBT, "-P", platformsDir, "-o", binPath}, IO{Stdout: &out, Stderr: &errBuf}); code != 0 {
		t.Fatalf("build batt1 failed (code %d): %s", code, errBuf.String())
	}

	// version
	cmd := exec.Command(binPath, "version")
	got, err := cmd.CombinedOutput()
	if err != nil {
		t.Fatalf("batt1 version failed: %v\n%s", err, string(got))
	}
	if string(got) != "batt 0.2.0-dev\n" {
		t.Fatalf("version output = %q, want %q", string(got), "batt 0.2.0-dev\n")
	}

	// dump-toml with sections, comments, escapes, and string lists
	tomlPath := filepath.Join(t.TempDir(), "sample.toml")
	sampleTOML := `# header comment
name = "demo"
version = "0.1.0"
impl = ["a.c", "b.c",] # trailing comma

[build]
cflags = ["-O2", "-DMSG=\"hi\""]

[build.macos]
ldflags = ["-framework", "Cocoa"]
`
	if err := os.WriteFile(tomlPath, []byte(sampleTOML), 0o644); err != nil {
		t.Fatal(err)
	}
	cmd = exec.Command(binPath, "dump-toml", tomlPath)
	got, err = cmd.CombinedOutput()
	if err != nil {
		t.Fatalf("batt1 dump-toml failed: %v\n%s", err, string(got))
	}
	want := strings.Join([]string{
		"name = demo",
		"version = 0.1.0",
		"impl = [a.c, b.c]",
		`[build] cflags = [-O2, -DMSG="hi"]`,
		"[build.macos] ldflags = [-framework, Cocoa]",
		"",
	}, "\n")
	if string(got) != want {
		t.Fatalf("dump-toml output:\n%s\nwant:\n%s", string(got), want)
	}

	// dump-toml error case
	badTOML := filepath.Join(t.TempDir(), "bad.toml")
	if err := os.WriteFile(badTOML, []byte("no_equals_here\n"), 0o644); err != nil {
		t.Fatal(err)
	}
	cmd = exec.Command(binPath, "dump-toml", badTOML)
	got, err = cmd.CombinedOutput()
	if err == nil {
		t.Fatalf("expected dump-toml error, got success: %s", string(got))
	}
	if !strings.Contains(string(got), badTOML+":1: expected '='") {
		t.Fatalf("unexpected error output: %q", string(got))
	}
}

func TestSysPlatformAndBatt1Utils(t *testing.T) {
	root := repoRoot(t)
	platformsDir := filepath.Join(root, "platforms")
	batt1Dir := filepath.Join(root, "batt1")

	// Copy batt1 utility modules into a temp dir alongside a test driver.
	workDir := t.TempDir()
	for _, name := range []string{"strbuf.bh", "strbuf.bt", "diag.bh", "diag.bt"} {
		data, err := os.ReadFile(filepath.Join(batt1Dir, name))
		if err != nil {
			t.Fatal(err)
		}
		if err := os.WriteFile(filepath.Join(workDir, name), data, 0o644); err != nil {
			t.Fatal(err)
		}
	}

	driver := `platform sys
use strbuf as sb
use diag

fn assert_eq(cli: mut Cli*; label: text, got: text, want: text) -> bool {
    if got.eq(want) {
        return true
    }
    cli->#eprint("FAIL ")
    cli->#eprint(label)
    cli->#eprint(": got=")
    cli->#eprint(got)
    cli->#eprint(" want=")
    cli->#eprintln(want)
    return false
}

fn app_main(cli: mut Cli*, fs: mut Fs*, proc: mut Proc*, env: mut Env*;) -> i64 {
    let mut ok: bool = true

    // strbuf & number formatting
    ok = ok && assert_eq(#cli; "i64 zero", sb.i64_to_text(0), "0")
    ok = ok && assert_eq(#cli; "i64 pos", sb.i64_to_text(123456), "123456")
    ok = ok && assert_eq(#cli; "i64 neg", sb.i64_to_text(-42), "-42")
    ok = ok && assert_eq(#cli; "i64 min", sb.i64_to_text(-9223372036854775807 - 1), "-9223372036854775808")

    let mut esc: sb.StrBuf = sb.make()
    esc.#push_c_escaped("a")
    esc.#push_byte('|')
    let mut raw: sb.StrBuf = sb.make()
    raw.#push_byte('"')
    raw.#push_byte('\\')
    raw.#push_byte('\n')
    esc.#push_c_escaped(raw.to_text())
    ok = ok && assert_eq(#cli; "c_escaped", esc.to_text(), "a|".concat(esc.to_text()[2:]))
    if esc.len() != 8 {
        cli->#eprintln("FAIL c_escaped len")
        ok = false
    }

    // path helpers
    ok = ok && assert_eq(#cli; "path_join", sb.path_join("a/b", "c.bt"), "a/b/c.bt")
    ok = ok && assert_eq(#cli; "path_dir", sb.path_dir("a/b/c.bt"), "a/b")
    ok = ok && assert_eq(#cli; "path_base", sb.path_base("a/b/c.bt"), "c.bt")
    ok = ok && assert_eq(#cli; "path_trim_ext", sb.path_trim_ext("a/b/c.bt"), "a/b/c")
    ok = ok && assert_eq(#cli; "trim", sb.text_trim("  hello  "), "hello")

    // diag
    let d: diag.Diag = diag.make(diag.make_pos("foo.bt", 12, 3), "bad token")
    ok = ok && assert_eq(#cli; "diag", diag.format(d), "foo.bt:12:3: bad token")

    // Fs: mkdir_temp, write_file, stat, read_file, list_dir, remove_all
    match fs->#mkdir_temp("batt_sys_test_") {
        PathResult.Ok(tmp) => {
            let p1: text = sb.path_join(tmp, "b.txt")
            let p2: text = sb.path_join(tmp, "a.txt")
            match fs->#write_file(p1, "hello") {
                IoStatus.Ok => {}
                IoStatus.Err => { ok = false }
            }
            match fs->#write_file(p2, "world") {
                IoStatus.Ok => {}
                IoStatus.Err => { ok = false }
            }
            match fs->stat(p1) {
                PathKind.File => {}
                PathKind.Missing => { ok = false }
                PathKind.Dir => { ok = false }
                PathKind.Other => { ok = false }
            }
            match fs->stat(tmp) {
                PathKind.Dir => {}
                PathKind.Missing => { ok = false }
                PathKind.File => { ok = false }
                PathKind.Other => { ok = false }
            }
            match fs->#read_file(p1) {
                ReadResult.Ok(s) => {
                    ok = ok && assert_eq(#cli; "read_file", s, "hello")
                }
                ReadResult.NotFound => { ok = false }
                ReadResult.IoError => { ok = false }
            }
            match fs->#list_dir(tmp) {
                DirListResult.Ok(names) => {
                    if names.len() != 2 {
                        ok = false
                    } else {
                        ok = ok && assert_eq(#cli; "list_dir[0]", names[0], "a.txt")
                        ok = ok && assert_eq(#cli; "list_dir[1]", names[1], "b.txt")
                    }
                }
                DirListResult.NotFound => { ok = false }
                DirListResult.IoError => { ok = false }
            }
            match fs->#remove_all(tmp) {
                IoStatus.Ok => {}
                IoStatus.Err => { ok = false }
            }
            match fs->stat(tmp) {
                PathKind.Missing => {}
                PathKind.File => { ok = false }
                PathKind.Dir => { ok = false }
                PathKind.Other => { ok = false }
            }
        }
        PathResult.IoError => {
            cli->#eprintln("FAIL mkdir_temp")
            ok = false
        }
    }

    // Proc.exec
    let argv: text[] = new ["/bin/echo", "hi-proc"]
    let res: ProcOutput = proc->#exec(argv)
    if res.exit_code != 0 {
        ok = false
    }
    ok = ok && assert_eq(#cli; "proc stdout", sb.text_trim(res.stdout), "hi-proc")

    // Env
    match env->get("BATT_TEST_ENV_KEY") {
        EnvResult.Found(v) => {
            ok = ok && assert_eq(#cli; "env get", v, "env-ok")
        }
        EnvResult.NotFound => {
            cli->#eprintln("FAIL env get")
            ok = false
        }
    }
    let osn: text = env->os_name()
    if osn.len() == 0 {
        ok = false
    }

    if !ok {
        return 1
    }
    cli->#println("ALL OK")
    return 0
}
`
	driverPath := filepath.Join(workDir, "driver.bt")
	if err := os.WriteFile(driverPath, []byte(driver), 0o644); err != nil {
		t.Fatal(err)
	}
	binPath := filepath.Join(workDir, "driver")
	var out, errBuf bytes.Buffer
	if code := Run([]string{"build", driverPath, "-P", platformsDir, "-o", binPath}, IO{Stdout: &out, Stderr: &errBuf}); code != 0 {
		t.Fatalf("build driver failed (code %d): %s", code, errBuf.String())
	}

	cmd := exec.Command(binPath)
	cmd.Env = append(os.Environ(), "BATT_TEST_ENV_KEY=env-ok")
	got, err := cmd.CombinedOutput()
	if err != nil {
		t.Fatalf("driver failed: %v\n%s", err, string(got))
	}
	if string(got) != "ALL OK\n" {
		t.Fatalf("driver output = %q, want %q", string(got), "ALL OK\n")
	}
}

func TestBatt1ParserAllRepoFiles(t *testing.T) {
	root := repoRoot(t)
	platformsDir := filepath.Join(root, "platforms")
	mainBT := filepath.Join(root, "batt1", "main.bt")
	binPath := filepath.Join(t.TempDir(), "batt1")

	var out, errBuf bytes.Buffer
	if code := Run([]string{"build", mainBT, "-P", platformsDir, "-o", binPath}, IO{Stdout: &out, Stderr: &errBuf}); code != 0 {
		t.Fatalf("build batt1 failed (code %d): %s", code, errBuf.String())
	}

	// Parse every .bt, .bh, .bp file across batt1/, examples/, and platforms/.
	var files []string
	for _, dir := range []string{"batt1", "examples", "platforms"} {
		err := filepath.WalkDir(filepath.Join(root, dir), func(path string, d os.DirEntry, err error) error {
			if err != nil {
				return err
			}
			if d.IsDir() {
				return nil
			}
			if strings.HasSuffix(path, ".bt") || strings.HasSuffix(path, ".bh") || strings.HasSuffix(path, ".bp") {
				files = append(files, path)
			}
			return nil
		})
		if err != nil {
			t.Fatal(err)
		}
	}
	if len(files) < 15 {
		t.Fatalf("expected at least 15 batt files to parse, found %d", len(files))
	}
	for _, f := range files {
		cmd := exec.Command(binPath, "parse", f)
		got, err := cmd.CombinedOutput()
		if err != nil {
			t.Fatalf("batt1 parse %s failed: %v\n%s", f, err, string(got))
		}
	}

	// Negative cases: lex & parse errors
	errCases := []struct {
		name    string
		ext     string
		src     string
		wantSub string
	}{
		{"backslash_in_string", ".bt", "fn f() -> text { return \"a\\nb\" }\n", "backslash is not allowed"},
		{"standalone_cr", ".bt", "fn f() {}\r", "standalone CR"},
		{"unterminated_string", ".bt", "fn f() -> text { return \"abc\n}\n", "unterminated string"},
		{"mut_without_ptr_or_slice", ".bt", "fn f(x: mut i64) {}\n", "'mut' type requires pointer"},
		{"unexpected_token", ".bp", "let x = 1\n", "expected platform declaration"},
	}
	for _, tc := range errCases {
		p := filepath.Join(t.TempDir(), tc.name+tc.ext)
		if err := os.WriteFile(p, []byte(tc.src), 0o644); err != nil {
			t.Fatal(err)
		}
		cmd := exec.Command(binPath, "parse", p)
		got, err := cmd.CombinedOutput()
		if err == nil {
			t.Fatalf("%s: expected error, got success: %s", tc.name, string(got))
		}
		if !strings.Contains(string(got), tc.wantSub) {
			t.Fatalf("%s: error %q does not contain %q", tc.name, string(got), tc.wantSub)
		}
	}
}

func TestBatt1ManifestAndLoader(t *testing.T) {
	root := repoRoot(t)
	platformsDir := filepath.Join(root, "platforms")
	examplesDir := filepath.Join(root, "examples")
	mainBT := filepath.Join(root, "batt1", "main.bt")
	binPath := filepath.Join(t.TempDir(), "batt1")

	var out, errBuf bytes.Buffer
	if code := Run([]string{"build", mainBT, "-P", platformsDir, "-o", binPath}, IO{Stdout: &out, Stderr: &errBuf}); code != 0 {
		t.Fatalf("build batt1 failed (code %d): %s", code, errBuf.String())
	}

	// 1. Load batt1 itself via -P
	cmd := exec.Command(binPath, "load", "-P", platformsDir, mainBT)
	got, err := cmd.CombinedOutput()
	if err != nil {
		t.Fatalf("batt1 load batt1 failed: %v\n%s", err, string(got))
	}
	wantBatt1 := strings.Join([]string{
		"platform sys (0.1.0): 11 modules",
		"  strbuf (1 files)",
		"  diag (1 files)",
		"  toml (1 files)",
		"  token (1 files)",
		"  ast (1 files)",
		"  lexer (1 files)",
		"  parser (4 files)",
		"  manifest (1 files)",
		"  loader (1 files)",
		"  checker (5 files)",
		"  codegen (5 files)",
		"",
	}, "\n")
	if string(got) != wantBatt1 {
		t.Fatalf("batt1 load output:\n%s\nwant:\n%s", string(got), wantBatt1)
	}

	// 2. Load examples/loc via BATT_PLATFORM_PATH
	locBT := filepath.Join(examplesDir, "loc", "loc.bt")
	cmd = exec.Command(binPath, "load", locBT)
	cmd.Env = append(os.Environ(), "BATT_PLATFORM_PATH="+examplesDir)
	got, err = cmd.CombinedOutput()
	if err != nil {
		t.Fatalf("batt1 load loc failed: %v\n%s", err, string(got))
	}
	wantLoc := strings.Join([]string{
		"platform loc (0.1.0): 2 modules",
		"  lang (1 files)",
		"  counter (1 files)",
		"",
	}, "\n")
	if string(got) != wantLoc {
		t.Fatalf("batt1 load loc output:\n%s\nwant:\n%s", string(got), wantLoc)
	}

	// 3. Cyclic module dependency detection
	cycDir := t.TempDir()
	os.WriteFile(filepath.Join(cycDir, "a.bh"), []byte("use b\nfn fa() -> i64\n"), 0o644)
	os.WriteFile(filepath.Join(cycDir, "a.bt"), []byte("fn fa() -> i64 { return 1 }\n"), 0o644)
	os.WriteFile(filepath.Join(cycDir, "b.bh"), []byte("use a\nfn fb() -> i64\n"), 0o644)
	os.WriteFile(filepath.Join(cycDir, "b.bt"), []byte("fn fb() -> i64 { return 2 }\n"), 0o644)
	cycMain := filepath.Join(cycDir, "main.bt")
	os.WriteFile(cycMain, []byte("platform sys\nuse a\nfn app_main(cli: mut Cli*, fs: mut Fs*, proc: mut Proc*, env: mut Env*;) -> i64 { return 0 }\n"), 0o644)
	cmd = exec.Command(binPath, "load", "-P", platformsDir, cycMain)
	got, err = cmd.CombinedOutput()
	if err == nil {
		t.Fatalf("expected cyclic dependency error, got success: %s", string(got))
	}
	if !strings.Contains(string(got), "cyclic module dependency") {
		t.Fatalf("unexpected cyclic error output: %q", string(got))
	}

	// 4. Platform-bundled module resolution
	platRoot := t.TempDir()
	platDir := filepath.Join(platRoot, "demo")
	os.MkdirAll(filepath.Join(platDir, "modules"), 0o755)
	os.WriteFile(filepath.Join(platDir, "platform.toml"), []byte("name = \"demo\"\nversion = \"0.1.0\"\nbp = \"demo.bp\"\nimpl = [\"demo.c\"]\n"), 0o644)
	os.WriteFile(filepath.Join(platDir, "demo.bp"), []byte("entry fn demo_main() -> i64\n"), 0o644)
	os.WriteFile(filepath.Join(platDir, "modules", "helper.bh"), []byte("fn h() -> i64\n"), 0o644)
	os.WriteFile(filepath.Join(platDir, "modules", "helper.bt"), []byte("fn h() -> i64 { return 7 }\n"), 0o644)
	appDir := t.TempDir()
	appMain := filepath.Join(appDir, "app.bt")
	os.WriteFile(appMain, []byte("platform demo\nuse helper\nfn demo_main() -> i64 { return helper.h() }\n"), 0o644)
	cmd = exec.Command(binPath, "load", "-P", platRoot, appMain)
	got, err = cmd.CombinedOutput()
	if err != nil {
		t.Fatalf("bundled module load failed: %v\n%s", err, string(got))
	}
	if !strings.Contains(string(got), "  helper (1 files)\n") {
		t.Fatalf("unexpected bundled module output:\n%s", string(got))
	}
}

func TestBatt1Checker(t *testing.T) {
	root := repoRoot(t)
	platformsDir := filepath.Join(root, "platforms")
	examplesDir := filepath.Join(root, "examples")
	mainBT := filepath.Join(root, "batt1", "main.bt")
	binPath := filepath.Join(t.TempDir(), "batt1")

	var out, errBuf bytes.Buffer
	if code := Run([]string{"build", mainBT, "-P", platformsDir, "-o", binPath}, IO{Stdout: &out, Stderr: &errBuf}); code != 0 {
		t.Fatalf("build batt1 failed (code %d): %s", code, errBuf.String())
	}

	// Positive cases: batt1 itself, examples/hello, examples/loc
	posCases := []struct {
		name string
		pdir string
		file string
	}{
		{"batt1", platformsDir, mainBT},
		{"hello", examplesDir, filepath.Join(examplesDir, "hello", "hello.bt")},
		{"loc", examplesDir, filepath.Join(examplesDir, "loc", "loc.bt")},
	}
	for _, tc := range posCases {
		cmd := exec.Command(binPath, "check", "-P", tc.pdir, tc.file)
		got, err := cmd.CombinedOutput()
		if err != nil {
			t.Fatalf("batt1 check %s failed: %v\n%s", tc.name, err, string(got))
		}
	}

	// Negative cases: core batt static safety checks
	negCases := []struct {
		name    string
		src     string
		wantSub string
	}{
		{
			"type_mismatch",
			"platform sys\nfn app_main(_: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 {\n  let x: i64 = true\n  return x\n}\n",
			"type mismatch",
		},
		{
			"non_exhaustive_match",
			"platform sys\nenum E { A, B }\nfn app_main(_: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 {\n  let e: E = E.A\n  match e {\n    E.A => { return 0 }\n  }\n  return 1\n}\n",
			"non-exhaustive match",
		},
		{
			"unused_effect",
			"platform sys\nfn app_main(cli: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 {\n  return 0\n}\n",
			"unused effect parameter",
		},
		{
			"missing_hash_on_mut_op",
			"platform sys\nfn app_main(cli: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 {\n  cli->println(\"hi\")\n  return 0\n}\n",
			"requires '#'",
		},
		{
			"arena_escape_assign",
			"platform sys\nfn app_main(_: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 {\n  let mut p: i64* = new 1\n  arena {\n    p = new 2\n  }\n  return *p\n}\n",
			"without 'keep'",
		},
		{
			"arena_escape_via_mut_arg",
			"platform sys\nstruct Box { p: i64* }\nfn set(b: mut Box*, v: i64) { b->p = new v }\nfn app_main(_: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 {\n  let b: mut Box* = new Box { p: new 1 }\n  arena {\n    set(#b, 2)\n  }\n  return *(b->p)\n}\n",
			"cannot pass outer mutable argument",
		},
		{
			"deep_immutability",
			"platform sys\nstruct Buf { data: mut i64[] }\nfn bad(p: Buf*) -> i64 {\n  let b: Buf = *p\n  return b.data[0]\n}\nfn app_main(_: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 { return 0 }\n",
			"containing mutable references through read-only reference",
		},
		{
			"value_cycle",
			"platform sys\nstruct A { b: B }\nstruct B { a: A }\nfn app_main(_: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 { return 0 }\n",
			"cyclic value type",
		},
		{
			"effect_in_contract",
			"platform sys\nfn f(cli: mut Cli*;) -> i64\n  requires cli->arg_count() >= 0\n{\n  return cli->arg_count()\n}\nfn app_main(_: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 { return 0 }\n",
			"effect operation cannot be called inside a contract",
		},
	}

	for _, tc := range negCases {
		p := filepath.Join(t.TempDir(), tc.name+".bt")
		if err := os.WriteFile(p, []byte(tc.src), 0o644); err != nil {
			t.Fatal(err)
		}
		cmd := exec.Command(binPath, "check", "-P", platformsDir, p)
		got, err := cmd.CombinedOutput()
		if err == nil {
			t.Fatalf("%s: expected check error, got success", tc.name)
		}
		if !strings.Contains(string(got), tc.wantSub) {
			t.Fatalf("%s: error %q does not contain %q", tc.name, string(got), tc.wantSub)
		}
	}
}

func TestBatt1EmitAndCompileWithClang(t *testing.T) {
	root := repoRoot(t)
	platformsDir := filepath.Join(root, "platforms")
	examplesDir := filepath.Join(root, "examples")
	mainBT := filepath.Join(root, "batt1", "main.bt")
	batt1Bin := filepath.Join(t.TempDir(), "batt1")

	var out, errBuf bytes.Buffer
	if code := Run([]string{"build", mainBT, "-P", platformsDir, "-o", batt1Bin}, IO{Stdout: &out, Stderr: &errBuf}); code != 0 {
		t.Fatalf("build batt1 failed (code %d): %s", code, errBuf.String())
	}

	// Helper: emit header & source with batt1, compile with clang -std=c23, return binary path
	emitAndCompile := func(name, pdir, bpFile, btFile, implC string) string {
		t.Helper()
		dir := t.TempDir()
		hdrCmd := exec.Command(batt1Bin, "emit", bpFile)
		hdrBytes, err := hdrCmd.CombinedOutput()
		if err != nil {
			t.Fatalf("emit header %s failed: %v\n%s", name, err, string(hdrBytes))
		}
		srcCmd := exec.Command(batt1Bin, "emit", "-P", pdir, btFile)
		srcBytes, err := srcCmd.CombinedOutput()
		if err != nil {
			t.Fatalf("emit source %s failed: %v\n%s", name, err, string(srcBytes))
		}
		hdrPath := filepath.Join(dir, name+".h")
		srcPath := filepath.Join(dir, name+".c")
		if err := os.WriteFile(hdrPath, hdrBytes, 0o644); err != nil {
			t.Fatal(err)
		}
		if err := os.WriteFile(srcPath, srcBytes, 0o644); err != nil {
			t.Fatal(err)
		}
		bin := filepath.Join(dir, name+"_bin")
		cc := exec.Command("clang", "-std=c23", "-Wall", "-Wextra", "-I", dir, srcPath, implC, "-o", bin)
		if ccOut, err := cc.CombinedOutput(); err != nil {
			t.Fatalf("clang %s failed: %v\n%s", name, err, string(ccOut))
		}
		return bin
	}

	// 1. examples/hello
	helloBin := emitAndCompile(
		"hello",
		examplesDir,
		filepath.Join(examplesDir, "hello", "hello.bp"),
		filepath.Join(examplesDir, "hello", "hello.bt"),
		filepath.Join(examplesDir, "hello", "impl", "hello.c"),
	)
	got, err := exec.Command(helloBin).CombinedOutput()
	if err != nil || string(got) != "Hello, world!\n" {
		t.Fatalf("hello run: err=%v out=%q", err, string(got))
	}

	// 2. examples/loc
	locBin := emitAndCompile(
		"loc",
		examplesDir,
		filepath.Join(examplesDir, "loc", "loc.bp"),
		filepath.Join(examplesDir, "loc", "loc.bt"),
		filepath.Join(examplesDir, "loc", "impl", "loc.c"),
	)
	got, err = exec.Command(locBin, filepath.Join(examplesDir, "hello")).CombinedOutput()
	if err != nil || !strings.Contains(string(got), "Total") {
		t.Fatalf("loc run: err=%v out=%q", err, string(got))
	}

	// 3. Self-emit batt1 itself -> compile with clang -> run check on batt1!
	stage2Bin := emitAndCompile(
		"sys",
		platformsDir,
		filepath.Join(platformsDir, "sys", "sys.bp"),
		mainBT,
		filepath.Join(platformsDir, "sys", "impl", "sys.c"),
	)
	got, err = exec.Command(stage2Bin, "version").CombinedOutput()
	if err != nil || string(got) != "batt 0.2.0-dev\n" {
		t.Fatalf("stage2 version: err=%v out=%q", err, string(got))
	}
	got, err = exec.Command(stage2Bin, "check", "-P", platformsDir, mainBT).CombinedOutput()
	if err != nil {
		t.Fatalf("stage2 self-check failed: %v\n%s", err, string(got))
	}
}

func TestBatt1SelfHostBootstrap(t *testing.T) {
	root := repoRoot(t)
	platformsDir := filepath.Join(root, "platforms")
	examplesDir := filepath.Join(root, "examples")
	mainBT := filepath.Join(root, "batt1", "main.bt")
	sysBP := filepath.Join(platformsDir, "sys", "sys.bp")

	dir := t.TempDir()
	s1 := filepath.Join(dir, "batt1_s1")
	s2 := filepath.Join(dir, "batt1_s2")
	s3 := filepath.Join(dir, "batt1_s3")

	// Stage 1: batt0 builds batt1 -> batt1_s1
	var out, errBuf bytes.Buffer
	if code := Run([]string{"build", mainBT, "-P", platformsDir, "-o", s1}, IO{Stdout: &out, Stderr: &errBuf}); code != 0 {
		t.Fatalf("stage1 build failed (code %d): %s", code, errBuf.String())
	}

	// Stage 2: batt1_s1 builds batt1 -> batt1_s2
	if got, err := exec.Command(s1, "build", "-P", platformsDir, "-o", s2, mainBT).CombinedOutput(); err != nil {
		t.Fatalf("stage2 build failed: %v\n%s", err, string(got))
	}

	// Stage 3: batt1_s2 builds batt1 -> batt1_s3
	if got, err := exec.Command(s2, "build", "-P", platformsDir, "-o", s3, mainBT).CombinedOutput(); err != nil {
		t.Fatalf("stage3 build failed: %v\n%s", err, string(got))
	}

	// Fixed-point check: emitted header and C source from s1, s2, s3 must be byte-identical
	emitPair := func(bin string) (string, string) {
		t.Helper()
		h, err := exec.Command(bin, "emit", sysBP).CombinedOutput()
		if err != nil {
			t.Fatalf("%s emit .bp failed: %v\n%s", bin, err, string(h))
		}
		c, err := exec.Command(bin, "emit", "-P", platformsDir, mainBT).CombinedOutput()
		if err != nil {
			t.Fatalf("%s emit .bt failed: %v\n%s", bin, err, string(c))
		}
		return string(h), string(c)
	}
	h1, c1 := emitPair(s1)
	h2, c2 := emitPair(s2)
	h3, c3 := emitPair(s3)
	if h1 != h2 || h2 != h3 {
		t.Fatalf("header emit did not reach fixed point (len: s1=%d, s2=%d, s3=%d)", len(h1), len(h2), len(h3))
	}
	if c1 != c2 || c2 != c3 {
		t.Fatalf("source emit did not reach fixed point (len: s1=%d, s2=%d, s3=%d)", len(c1), len(c2), len(c3))
	}

	// Stage 3 runs examples/hello
	helloBT := filepath.Join(examplesDir, "hello", "hello.bt")
	if got, err := exec.Command(s3, "run", "-P", examplesDir, helloBT).CombinedOutput(); err != nil || string(got) != "Hello, world!\n" {
		t.Fatalf("stage3 run hello: err=%v out=%q", err, string(got))
	}

	// Stage 3 runs examples/loc with passthrough args
	locBT := filepath.Join(examplesDir, "loc", "loc.bt")
	if got, err := exec.Command(s3, "run", "-P", examplesDir, locBT, "--", filepath.Join(examplesDir, "hello")).CombinedOutput(); err != nil || !strings.Contains(string(got), "Total") {
		t.Fatalf("stage3 run loc: err=%v out=%q", err, string(got))
	}

	// Stage 3 two-tier runtime check flags (--no-contracts / --unchecked)
	checkSrc := `platform sys
fn positive(n: i64) -> i64
    requires n > 0
{
    return n
}
fn app_main(cli: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 {
    let a: i64 = positive(-1)
    let xs: i64[] = new [10, 20]
    if cli->arg_count() > 0 && cli->arg(0).eq("oob") {
        let _x: i64 = xs[5]
        return _x
    }
    return a + 1
}
`
	checkBT := filepath.Join(dir, "rtcheck.bt")
	if err := os.WriteFile(checkBT, []byte(checkSrc), 0o644); err != nil {
		t.Fatal(err)
	}
	// Default: fails on requires at call site
	if got, err := exec.Command(s3, "run", "-P", platformsDir, checkBT).CombinedOutput(); err == nil || !strings.Contains(string(got), "requires failed") {
		t.Fatalf("default run should fail requires: err=%v out=%q", err, string(got))
	}
	// --no-contracts: skips requires, succeeds when no oob
	if got, err := exec.Command(s3, "run", "--no-contracts", "-P", platformsDir, checkBT).CombinedOutput(); err != nil {
		t.Fatalf("--no-contracts run failed: %v\n%s", err, string(got))
	}
	// --no-contracts with oob: still catches slice bounds
	if got, err := exec.Command(s3, "run", "--no-contracts", "-P", platformsDir, checkBT, "--", "oob").CombinedOutput(); err == nil || !strings.Contains(string(got), "slice index out of bounds") {
		t.Fatalf("--no-contracts oob should fail bounds: err=%v out=%q", err, string(got))
	}
}





