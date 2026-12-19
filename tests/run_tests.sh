#!/usr/bin/env bash
set -euo pipefail

BATT="${1:-tmp/batt}"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
WORK="$(mktemp -d "${TMPDIR:-/tmp}/batt_tests_XXXXXX")"
SEC6_PID=""
cleanup_all() {
    if [ -n "$SEC6_PID" ]; then
        kill "$SEC6_PID" 2>/dev/null || true
    fi
    rm -rf "$WORK"
}
trap cleanup_all EXIT

PASS=0
FAIL=0

pass() {
    PASS=$((PASS + 1))
    echo "  PASS: $1"
}

fail() {
    FAIL=$((FAIL + 1))
    echo "  FAIL: $1" >&2
    if [ "${2:-}" != "" ]; then
        echo "        $2" >&2
    fi
}

assert_eq() {
    local name="$1" got="$2" want="$3"
    if [ "$got" = "$want" ]; then
        pass "$name"
    else
        fail "$name" "got=[$got] want=[$want]"
    fi
}

assert_contains() {
    local name="$1" got="$2" sub="$3"
    if printf '%s' "$got" | grep -qF -- "$sub"; then
        pass "$name"
    else
        fail "$name" "output [$got] does not contain [$sub]"
    fi
}

run_section6() {
    PASS=0
    FAIL=0
    echo "=== 6. 3-Stage Self-Host Fixed Point ==="
    local JOBS
    JOBS="$(getconf _NPROCESSORS_ONLN 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)"
    "$BATT" build -o "$WORK/s2" "$ROOT/compiler"
    "$WORK/s2" build -o "$WORK/s3" "$ROOT/compiler"
    "$BATT" emit -o "$WORK/s1_out" "$ROOT/compiler"
    "$WORK/s2" emit -o "$WORK/s2_out" "$ROOT/compiler"
    "$WORK/s3" emit -o "$WORK/s3_out" "$ROOT/compiler"
    diff -ru "$WORK/s1_out" "$WORK/s2_out" && diff -ru "$WORK/s2_out" "$WORK/s3_out" && pass "selfhost split C23 fixed point"

    local CLANG_WARN_FLAGS="-std=c23 -fsyntax-only -Wall -Wextra -Wpedantic -Wunreachable-code -Wshadow -Wstrict-prototypes -Wold-style-definition -Wmissing-prototypes -Wundef -Wnull-dereference -Werror"
    clang $CLANG_WARN_FLAGS -I "$WORK/s1_out" "$WORK"/s1_out/*.c &
    local pid_w1=$!
    clang $CLANG_WARN_FLAGS -DBATT_NO_CONTRACTS -I "$WORK/s1_out" "$WORK"/s1_out/*.c &
    local pid_w2=$!
    clang $CLANG_WARN_FLAGS -DBATT_UNCHECKED -I "$WORK/s1_out" "$WORK"/s1_out/*.c &
    local pid_w3=$!

    local CLANG_TIDY_BIN
    CLANG_TIDY_BIN="$(command -v clang-tidy 2>/dev/null || true)"
    if [ -z "$CLANG_TIDY_BIN" ] && command -v brew >/dev/null 2>&1; then
        local BREW_CT
        BREW_CT="$(brew --prefix llvm 2>/dev/null)/bin/clang-tidy"
        if [ -x "$BREW_CT" ]; then
            CLANG_TIDY_BIN="$BREW_CT"
        fi
    fi
    local pid_ct=""
    if [ -n "$CLANG_TIDY_BIN" ]; then
        printf '%s\n' "$WORK"/s1_out/*.c "$ROOT"/effects/*/impl/*.c "$ROOT/platforms/sys/impl/sys.c" | \
            xargs -P "$JOBS" -I {} "$CLANG_TIDY_BIN" --config-file="$ROOT/.clang-tidy" {} -- -std=c23 -I "$WORK/s1_out" >/dev/null 2>&1 &
        pid_ct=$!
    fi

    local pid_cc1=""
    local pid_cc2=""
    if command -v cppcheck >/dev/null 2>&1; then
        cppcheck -j "$JOBS" --quiet --std=c23 --enable=warning,performance,portability --suppress=missingIncludeSystem --error-exitcode=1 -I "$WORK/s1_out" "$WORK"/s1_out/*.c "$ROOT"/effects/*/impl/*.c "$ROOT/platforms/sys/impl/sys.c" &
        pid_cc1=$!
        cppcheck -j "$JOBS" --quiet --std=c23 --enable=style --suppress=missingIncludeSystem --suppress=unusedStructMember --error-exitcode=1 -I "$WORK/s1_out" "$ROOT"/effects/*/impl/*.c "$ROOT/platforms/sys/impl/sys.c" &
        pid_cc2=$!
    fi

    set +e
    wait "$pid_w1"; local rc_w1=$?
    wait "$pid_w2"; local rc_w2=$?
    wait "$pid_w3"; local rc_w3=$?
    set -e
    if [ "$rc_w1" -eq 0 ] && [ "$rc_w2" -eq 0 ] && [ "$rc_w3" -eq 0 ]; then
        pass "generated C23 strict zero warnings"
    else
        fail "generated C23 strict zero warnings"
    fi
    if grep -En '\(void\)|\bNULL\b|_Alignof\b|<stdbool\.h>|maybe_unused' "$WORK"/s1_out/*.c "$WORK"/s1_out/*.h "$ROOT"/effects/*/impl/*.c "$ROOT/platforms/sys/impl/sys.c"; then
        fail "generated C23 hygiene (legacy C99/C11 idiom or maybe_unused found)"
    else
        pass "generated C23 hygiene (zero (void), NULL, _Alignof, stdbool.h, maybe_unused)"
    fi
    if [ -n "$pid_ct" ]; then
        set +e; wait "$pid_ct"; local rc_ct=$?; set -e
        if [ "$rc_ct" -eq 0 ]; then
            pass "generated C23 clang-tidy (zero warnings)"
        else
            fail "generated C23 clang-tidy"
        fi
    else
        fail "generated C23 clang-tidy"
    fi
    if [ -n "$pid_cc1" ] && [ -n "$pid_cc2" ]; then
        set +e
        wait "$pid_cc1"; local rc_cc1=$?
        wait "$pid_cc2"; local rc_cc2=$?
        set -e
        if [ "$rc_cc1" -eq 0 ] && [ "$rc_cc2" -eq 0 ]; then
            pass "generated C23 cppcheck (zero warnings)"
        else
            fail "generated C23 cppcheck"
        fi
    else
        fail "generated C23 cppcheck"
    fi
    printf '%s %s\n' "$PASS" "$FAIL" > "$WORK/sec6.res"
}

run_section6 > "$WORK/sec6.log" 2>&1 &
SEC6_PID=$!

echo "=== 1. CLI & TOML ==="
ver="$("$BATT" version)"
assert_contains "version" "$ver" "batt 0.3."

cat > "$WORK/sample.toml" <<'EOF'
# header comment
name = "demo"
version = "0.1.0"
impl = ["a.c", "b.c",] # trailing comma

[build]
cflags = ["-O2", "-DMSG=\"hi\""]

[build.macos]
ldflags = ["-framework", "Cocoa"]
EOF
toml_out="$("$BATT" dump-toml "$WORK/sample.toml")"
assert_contains "dump-toml name" "$toml_out" "name = demo"
assert_contains "dump-toml list" "$toml_out" "impl = [a.c, b.c]"
assert_contains "dump-toml section" "$toml_out" '[build] cflags = [-O2, -DMSG="hi"]'

printf 'no_equals_here\n' > "$WORK/bad.toml"
set +e
bad_toml_out="$("$BATT" dump-toml "$WORK/bad.toml" 2>&1)"
bad_toml_rc=$?
set -e
if [ "$bad_toml_rc" -ne 0 ]; then
    assert_contains "dump-toml error" "$bad_toml_out" "expected '='"
else
    fail "dump-toml error" "expected non-zero exit"
fi

echo "=== 2. Parser (all repo files + errors) ==="
file_cnt=0
while IFS= read -r f; do
    file_cnt=$((file_cnt + 1))
    if ! "$BATT" parse "$f" > /dev/null 2>&1; then
        fail "parse $f"
    fi
done < <(find "$ROOT/compiler" "$ROOT/modules" "$ROOT/effects" "$ROOT/examples" "$ROOT/platforms" -type f -name '*.bt' | sort)
if [ "$file_cnt" -ge 40 ]; then
    pass "parse all $file_cnt repo batt files"
else
    fail "parse repo file count" "found only $file_cnt files"
fi

check_parse_err() {
    local name="$1" ext="$2" src="$3" want="$4"
    local f="$WORK/p_${name}${ext}"
    printf '%b' "$src" > "$f"
    set +e
    local out
    out="$("$BATT" parse "$f" 2>&1)"
    local rc=$?
    set -e
    if [ "$rc" -ne 0 ]; then
        assert_contains "parse-err:$name" "$out" "$want"
    else
        fail "parse-err:$name" "expected error"
    fi
}
check_parse_err "invalid_escape" ".bt" 'fn f() -> text { return "a\\qb" }\n' "invalid string escape"
check_parse_err "standalone_cr" ".bt" 'fn f() {}\r' "standalone CR"
check_parse_err "unterminated_str" ".bt" 'fn f() -> text { return "abc\n}\n' "unterminated string"
check_parse_err "mut_no_ref" ".bt" 'fn f(x: mut i64) {}\n' "'mut' type requires pointer"
check_parse_err "bad_platform" ".platform.bt" 'let x = 1\n' "expected platform entry declaration"
check_parse_err "bt_with_platform" ".bt" 'platform sys\nfn f() -> i64 { return 0 }\n' "pure source '.bt' cannot declare 'platform'"
check_parse_err "h_bt_with_platform" ".h.bt" 'platform sys\nfn f() -> i64\n' "pure header '.h.bt' cannot declare 'platform'"
check_parse_err "p_bt_no_platform" ".p.bt" 'fn f() -> i64 { return 0 }\n' "platform source '.p.bt' must declare 'platform <name>'"
check_parse_err "ph_bt_no_platform" ".ph.bt" 'fn f() -> i64\n' "platform header '.ph.bt' must declare 'platform <name>'"
check_parse_err "impl_in_header" ".h.bt" 'impl fn f() -> i64\n' "expected header declaration"

make_sys_pkg() {
    local dir="$1" entry="${2:-main.p.bt}"
    mkdir -p "$dir"
    cat > "$dir/batt.toml" <<EOF
[package]
name = "test_app"
version = "0.1.0"
kind = "app"

[app]
entry = "$entry"
platform = "sys"

[dependencies.sys]
path = "$ROOT/platforms/sys"
EOF
}

echo "=== 3. Manifest & Module Loader ==="
load_out="$("$BATT" load "$ROOT/compiler")"
assert_contains "load compiler" "$load_out" "platform sys (0.1.0): 45 modules"
if grep -rn '^platform ' "$ROOT/compiler/codegen.h.bt" "$ROOT/compiler/codegen.bt" "$ROOT/modules" --include='*.bt'; then
    fail "compiler purity (codegen or modules declares platform)"
else
    pass "compiler purity (codegen and modules are pure)"
fi
assert_contains "load compiler codegen" "$load_out" "  codegen (6 files)"
assert_contains "load compiler cmd" "$load_out" "  cmd (8 files)"

loc_load_out="$("$BATT" load "$ROOT/examples/loc")"
assert_contains "load loc" "$loc_load_out" "platform loc (0.1.0): 2 modules"

plat_hdr_out="$("$BATT" emit "$ROOT/platforms/sys")"
assert_contains "emit platform package header" "$plat_hdr_out" "batt_app_main"
eff_hdr_out="$("$BATT" emit "$ROOT/effects/cli")"
assert_contains "emit effect package header (op)" "$eff_hdr_out" "batt_cli_Cli_println"
assert_contains "emit effect package header (extern C)" "$eff_hdr_out" "batt_cli_create"

make_sys_pkg "$WORK/cyc" "main.p.bt"
printf 'use b\nfn fa() -> i64\n' > "$WORK/cyc/a.h.bt"
printf 'impl fn fa() -> i64 { return 1 }\n' > "$WORK/cyc/a.bt"
printf 'use a\nfn fb() -> i64\n' > "$WORK/cyc/b.h.bt"
printf 'impl fn fb() -> i64 { return 2 }\n' > "$WORK/cyc/b.bt"
printf 'platform sys\nuse a\nimpl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }\n' > "$WORK/cyc/main.p.bt"
set +e
cyc_out="$("$BATT" load "$WORK/cyc" 2>&1)"
cyc_rc=$?
set -e
if [ "$cyc_rc" -ne 0 ]; then
    assert_contains "load cyclic error" "$cyc_out" "cyclic module dependency"
else
    fail "load cyclic error" "expected error"
fi

# Cyclic package dependency error
mkdir -p "$WORK/pcyc_a" "$WORK/pcyc_b"
cat > "$WORK/pcyc_a/batt.toml" <<EOF
[package]
name = "pcyc_a"
version = "0.1.0"
kind = "lib"

[dependencies.pcyc_b]
path = "../pcyc_b"
EOF
cat > "$WORK/pcyc_b/batt.toml" <<EOF
[package]
name = "pcyc_b"
version = "0.1.0"
kind = "lib"

[dependencies.pcyc_a]
path = "../pcyc_a"
EOF
set +e
pcyc_out="$("$BATT" check "$WORK/pcyc_a" 2>&1)"
pcyc_rc=$?
set -e
if [ "$pcyc_rc" -ne 0 ]; then
    assert_contains "cyclic package dep error" "$pcyc_out" "cyclic package dependency"
else
    fail "cyclic package dep error" "expected error"
fi

# External lib package dependency & use pkg.mod [as alias]
mkdir -p "$WORK/mylib" "$WORK/lib_app"
cat > "$WORK/mylib/batt.toml" <<'EOF'
[package]
name = "mylib"
version = "0.1.0"
kind = "lib"
EOF
printf 'fn dbl(x: i64) -> i64\n' > "$WORK/mylib/helper.h.bt"
printf 'impl fn dbl(x: i64) -> i64 { return x * 2 }\n' > "$WORK/mylib/helper.bt"
printf 'fn quad(x: i64) -> i64\n' > "$WORK/mylib/math.h.bt"
printf 'use helper\nimpl fn quad(x: i64) -> i64 { return helper.dbl(helper.dbl(x)) }\n' > "$WORK/mylib/math.bt"
cat > "$WORK/lib_app/batt.toml" <<EOF
[package]
name = "lib_app"
version = "0.1.0"
kind = "app"

[app]
entry = "main.p.bt"
platform = "sys"

[dependencies.sys]
path = "$ROOT/platforms/sys"

[dependencies.mylib]
path = "../mylib"
EOF
cat > "$WORK/lib_app/main.p.bt" <<'EOF'
platform sys
use mylib.math
use mylib.math as m

impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    cli->#println("quad=#{math.quad(3)}|#{m.quad(5)}")
    return 0
}
EOF
lib_out="$("$BATT" run "$WORK/lib_app")"
assert_contains "external lib pkg use pkg.mod" "$lib_out" "quad=12|20"

# Undeclared external package dependency error
make_sys_pkg "$WORK/undecl_dep" "main.p.bt"
printf 'platform sys\nuse unknown.mod\nimpl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }\n' > "$WORK/undecl_dep/main.p.bt"
set +e
ud_out="$("$BATT" check "$WORK/undecl_dep" 2>&1)"
ud_rc=$?
set -e
if [ "$ud_rc" -ne 0 ]; then
    assert_contains "undeclared dep error" "$ud_out" "does not declare dependency 'unknown'"
else
    fail "undeclared dep error" "expected error"
fi

echo "=== 4. Type Checker & Static Safety ==="
"$BATT" check "$ROOT/compiler" && pass "check compiler"
"$BATT" check "$ROOT/examples/hello" && pass "check hello"
"$BATT" check "$ROOT/examples/loc" && pass "check loc"

check_err() {
    local name="$1" src="$2" want="$3"
    local d="$WORK/c_${name}"
    make_sys_pkg "$d" "main.p.bt"
    printf '%s\n' "$src" > "$d/main.p.bt"
    set +e
    local out
    out="$("$BATT" check "$d" 2>&1)"
    local rc=$?
    set -e
    if [ "$rc" -ne 0 ]; then
        assert_contains "check-err:$name" "$out" "$want"
    else
        fail "check-err:$name" "expected error"
    fi
}
check_err "type_mismatch" 'platform sys
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let x: i64 = true
    return x
}' "type mismatch"
check_err "non_exhaustive" 'platform sys
enum E { A, B }
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let e: E = E.A
    match e {
        E.A => { return 0 }
    }
    return 1
}' "non-exhaustive match"
check_err "unused_effect" 'platform sys
impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "unused effect parameter"
check_err "missing_hash" 'platform sys
impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    cli->println("hi")
    return 0
}' "requires '#'"
check_err "arena_escape_assign" 'platform sys
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let mut p: i64* = new 1
    arena { p = new 2 }
    return *p
}' "without 'keep'"
check_err "arena_escape_arg" 'platform sys
struct Box { p: i64* }
fn set(b: mut Box*, v: i64) { b->p = new v }
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let b: mut Box* = new Box { p: new 1 }
    arena { set(#b, 2) }
    return *(b->p)
}' "cannot pass outer mutable argument"
check_err "deep_immutability" 'platform sys
struct Buf { data: mut i64[] }
fn bad(p: Buf*) -> i64 {
    let b: Buf = *p
    return b.data[0]
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "containing mutable references through read-only reference"
check_err "value_cycle" 'platform sys
struct A { b: B }
struct B { a: A }
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "cyclic value type"
check_err "effect_in_contract" 'platform sys
fn f(cli: mut cli.Cli*;) -> i64
    requires cli->arg_count() >= 0
{ return cli->arg_count() }
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "effect operation cannot be called inside a contract"
check_err "interp_ptr" 'platform sys
impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let p: i64* = new 42
    cli->#println("#{p}")
    return 0
}' "cannot interpolate pointer type directly"
check_err "interp_no_to_text" 'platform sys
struct Pt { x: i64, y: i64 }
impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let p: Pt = Pt { x: 1, y: 2 }
    cli->#println("#{p}")
    return 0
}' "cannot be interpolated: define 'fn Pt.to_text() -> text'"
check_err "define_inspect" 'platform sys
struct Pt { x: i64 }
fn Pt.inspect() -> text { return "x" }
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "'inspect' is a reserved built-in method"
check_err "inspect_effect" 'platform sys
impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let s: text = cli->inspect()
    cli->#println(s)
    return 0
}' "'.inspect()' is not supported for opaque, sealed, or effect types"
check_err "interp_in_contract" 'platform sys
fn f(x: i64) -> i64
    requires "#{x}".len() > 0
{ return x }
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "string interpolation is not allowed inside a contract"
check_err "multiline_tpl_same_line" 'platform sys
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let s: text = """hello
    """
    return s.len()
}' "multiline string must start with a newline"
check_err "multiline_raw_same_line" "platform sys
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let s: text = '''hello
    '''
    return s.len()
}" "multiline string must start with a newline"
check_err "multiline_tpl_bad_indent" 'platform sys
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let s: text = """
  too_short
    """
    return s.len()
}' "multiline string line has insufficient indentation"
check_err "multiline_raw_bad_indent" "platform sys
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let s: text = '''
  too_short
    '''
    return s.len()
}" "multiline string line has insufficient indentation"
check_err "multiline_tpl_unterminated" 'platform sys
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let s: text = """
    hello' "unterminated multiline string literal"
check_err "multiline_raw_unterminated" "platform sys
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let s: text = '''
    hello" "unterminated multiline string literal"
check_err "match_wildcard_not_last" 'platform sys
enum E { A, B, C }
fn f(e: E) -> i64 {
    match e {
        _ => { return 0 }
        E.A => { return 1 }
    }
    return 2
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "wildcard '_' must be the last match arm"
check_err "match_wildcard_unreachable" 'platform sys
enum E { A, B }
fn f(e: E) -> i64 {
    match e {
        E.A => { return 1 }
        E.B => { return 2 }
        _ => { return 0 }
    }
    return 3
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "unreachable wildcard '_' in match"
check_err "match_or_bind" 'platform sys
enum E { A(i64), B(i64), C }
fn f(e: E) -> i64 {
    match e {
        E.A(x) | E.B(_) => { return x }
        E.C => { return 0 }
    }
    return 0
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "cannot bind variable in OR match pattern"
check_err "match_or_dup" 'platform sys
enum E { A, B, C }
fn f(e: E) -> i64 {
    match e {
        E.A | E.A => { return 1 }
        _ => { return 0 }
    }
    return 0
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "duplicate match arm"
check_err "let_else_no_diverge" 'platform sys
enum Res { Ok(i64), Err(text) }
fn f(r: Res) -> i64 {
    let Res.Ok(x) = r else {
        let y: i64 = 1
    }
    return x
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "let ... else block must diverge"
check_err "let_else_arm_no_diverge" 'platform sys
enum Res { Ok(i64), Err(text) }
fn f(r: Res) -> i64 {
    let Res.Ok(x) = r else {
        Res.Err(_) => { let y: i64 = 1 }
    }
    return x
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "let ... else arm must diverge"
check_err "let_else_non_exhaustive" 'platform sys
enum Res { Ok(i64), NotFound, IoError }
fn f(r: Res) -> i64 {
    let Res.Ok(x) = r else {
        Res.NotFound => { return -1 }
    }
    return x
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "non-exhaustive let ... else"
check_err "let_else_dup" 'platform sys
enum Res { Ok(i64), Err(text) }
fn f(r: Res) -> i64 {
    let Res.Ok(x) = r else {
        Res.Ok(_) => { return 0 }
        Res.Err(_) => { return -1 }
    }
    return x
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "duplicate match arm"
check_err "if_let_type_mismatch" 'platform sys
enum A { X }
enum B { Y }
fn f(a: A) -> i64 {
    if let B.Y = a { return 1 }
    return 0
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "if let pattern type does not match target enum"

# impl keyword enforcement tests
check_err "missing_impl_entry" 'platform sys
fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "must be marked with 'impl'"

check_err "impl_on_non_entry" 'platform sys
impl fn helper() -> i64 { return 1 }
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return helper() }' "cannot be marked with 'impl'"

make_sys_pkg "$WORK/impl_missing_pub" "main.p.bt"
printf 'fn pub_fn() -> i64\n' > "$WORK/impl_missing_pub/m.h.bt"
printf 'fn pub_fn() -> i64 { return 1 }\n' > "$WORK/impl_missing_pub/m.bt"
printf 'platform sys\nuse m\nimpl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return m.pub_fn() }\n' > "$WORK/impl_missing_pub/main.p.bt"
set +e
out="$("$BATT" check "$WORK/impl_missing_pub" 2>&1)"
rc=$?
set -e
if [ "$rc" -ne 0 ] && echo "$out" | grep -q "must be marked with 'impl'"; then
    pass "check-err:missing_impl_public"
else
    fail "check-err:missing_impl_public" "rc=$rc out=$out"
fi

make_sys_pkg "$WORK/impl_on_priv" "main.p.bt"
printf 'fn pub_fn() -> i64\n' > "$WORK/impl_on_priv/m.h.bt"
printf 'impl fn secret() -> i64 { return 1 }\nimpl fn pub_fn() -> i64 { return secret() }\n' > "$WORK/impl_on_priv/m.bt"
printf 'platform sys\nuse m\nimpl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return m.pub_fn() }\n' > "$WORK/impl_on_priv/main.p.bt"
set +e
out="$("$BATT" check "$WORK/impl_on_priv" 2>&1)"
rc=$?
set -e
if [ "$rc" -ne 0 ] && echo "$out" | grep -q "cannot be marked with 'impl'"; then
    pass "check-err:impl_on_private"
else
    fail "check-err:impl_on_private" "rc=$rc out=$out"
fi

echo "=== 5. Examples & Runtime Checks ==="
hello_out="$("$BATT" run "$ROOT/examples/hello")"
assert_eq "run hello" "$hello_out" "Hello, world!"

loc_out="$("$BATT" run "$ROOT/examples/loc" -- "$ROOT/examples/hello")"
assert_contains "run loc" "$loc_out" "Total"

make_sys_pkg "$WORK/rtcheck" "main.p.bt"
cat > "$WORK/rtcheck/main.p.bt" <<'EOF'
platform sys
fn positive(n: i64) -> i64
    requires n > 0
{
    return n
}
impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let a: i64 = positive(-1)
    let xs: i64[] = new [10, 20]
    if cli->arg_count() > 0 && cli->arg(0).eq("oob") {
        return xs[5]
    }
    if cli->arg_count() > 0 && cli->arg(0).eq("div0") {
        let z: i64 = a + 1
        return 10 / z
    }
    return a + 1
}
EOF

set +e
rt1="$("$BATT" run "$WORK/rtcheck" 2>&1)"
rc1=$?
set -e
if [ "$rc1" -ne 0 ]; then
    assert_contains "runtime default requires" "$rt1" "requires failed"
else
    fail "runtime default requires" "expected failure"
fi

"$BATT" build --no-contracts -o "$WORK/rtcheck_nc" "$WORK/rtcheck"
"$WORK/rtcheck_nc" && pass "runtime --no-contracts skips requires"

set +e
rt2="$("$WORK/rtcheck_nc" oob 2>&1)"
rc2=$?
set -e
if [ "$rc2" -ne 0 ]; then
    assert_contains "runtime --no-contracts keeps bounds" "$rt2" "slice index out of bounds"
else
    fail "runtime --no-contracts keeps bounds" "expected failure"
fi

set +e
rt3="$("$WORK/rtcheck_nc" div0 2>&1)"
rc3=$?
set -e
if [ "$rc3" -ne 0 ]; then
    assert_contains "runtime --no-contracts keeps div0" "$rt3" "division by zero"
else
    fail "runtime --no-contracts keeps div0" "expected failure"
fi

# String escapes, interpolation, to_text(), and inspect()
make_sys_pkg "$WORK/str_interp" "main.p.bt"
cat > "$WORK/str_interp/main.p.bt" <<'EOF'
platform sys

enum Color { Red, Blue }

enum Opt {
    None,
    Some(i64),
}

struct Point {
    x: i64,
    y: i64,
}

fn Point.to_text() -> text {
    return self->inspect()
}

impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    // 1. Escapes
    let esc: text = "a\tb\"c\\d\#{x}"
    cli->#println("esc=#{esc}")

    // 2. Built-in to_text & interpolation
    let n: i64 = -42
    let b: u8 = 65
    let ok: bool = true
    let bs: u8[] = new ['h', 'i']
    let p: i64* = new 7
    cli->#println("vals=#{n},#{b},#{ok},#{false},#{bs},#{*p}")

    // 3. Nested string & struct literal inside #{}
    let pt: Point = Point { x: 1, y: 2 }
    cli->#println("pt=#{pt} lit=#{Point { x: 3, y: 4 }} nested=#{"in\"ner"}")

    // 4. Built-in inspect()
    let c: Color = Color.Blue
    let o1: Opt = Opt.None
    let o2: Opt = Opt.Some(9)
    let xs: i64[] = new [10, 20]
    let ptp: Point* = new pt
    cli->#println("insp=#{c.inspect()}|#{o1.inspect()}|#{o2.inspect()}|#{xs.inspect()}|#{ptp->inspect()}|#{"a\nb".inspect()}")
    return 0
}
EOF
interp_out="$("$BATT" run "$WORK/str_interp")"
assert_contains "str escapes" "$interp_out" 'esc=a	b"c\d#{x}'
assert_contains "str interp builtins" "$interp_out" 'vals=-42,65,true,false,hi,7'
assert_contains "str interp struct & nested" "$interp_out" 'pt=Point { x: 1, y: 2 } lit=Point { x: 3, y: 4 } nested=in"ner'
assert_contains "builtin inspect" "$interp_out" 'insp=Color.Blue|Opt.None|Opt.Some(9)|[10, 20]|Point { x: 1, y: 2 }|"a\nb"'

# Match wildcard (_) and OR patterns (|)
make_sys_pkg "$WORK/match_ext" "main.p.bt"
cat > "$WORK/match_ext/main.p.bt" <<'EOF'
platform sys

enum Kind {
    A = 1,
    B = 2,
    C = 3,
    D = 4,
}

enum Val {
    Int(i64),
    Text(text),
    Bool(bool),
    Empty,
}

fn classify_kind(k: Kind) -> text {
    match k {
        Kind.A | Kind.B => { return "ab" }
        _ => { return "other" }
    }
}

fn classify_val(v: Val) -> text {
    match v {
        Val.Int(n) => { return "int:#{n}" }
        Val.Text(_) | Val.Bool(_) => { return "tb" }
        Val.Empty => { return "empty" }
    }
}

impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    cli->#println("#{classify_kind(Kind.A)}|#{classify_kind(Kind.B)}|#{classify_kind(Kind.C)}|#{classify_kind(Kind.D)}")
    cli->#println("#{classify_val(Val.Int(7))}|#{classify_val(Val.Text("hi"))}|#{classify_val(Val.Bool(true))}|#{classify_val(Val.Empty)}")
    return 0
}
EOF
match_out="$("$BATT" run "$WORK/match_ext")"
assert_contains "match wildcard and or int enum" "$match_out" "ab|ab|other|other"
assert_contains "match or tagged enum" "$match_out" "int:7|tb|tb|empty"

# let ... else (block & arm forms) and if let
make_sys_pkg "$WORK/let_else" "main.p.bt"
cat > "$WORK/let_else/main.p.bt" <<'EOF'
platform sys

enum Res {
    Ok(i64),
    NotFound,
    Err(text),
}

enum Opt {
    None,
    Some(i64),
}

fn unwrap_block(r: Res) -> i64 {
    let Res.Ok(v) = r else {
        return -1
    }
    return v * 2
}

fn unwrap_arms(r: Res) -> text {
    let Res.Ok(v) = r else {
        Res.Err(msg) => { return "err:#{msg}" }
        Res.NotFound => { return "nf" }
    }
    return "ok:#{v}"
}

fn describe_opt(o: Opt) -> text {
    if let Opt.Some(n) = o {
        return "some:#{n}"
    } else {
        return "none"
    }
}

fn describe_res_if_let(r: Res) -> text {
    if let Res.Ok(v) = r {
        return "ok:#{v}"
    } else if let Res.Err(m) = r {
        return "err:#{m}"
    } else {
        return "nf"
    }
}

impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    cli->#println("blk=#{unwrap_block(Res.Ok(5))}|#{unwrap_block(Res.NotFound)}|#{unwrap_block(Res.Err("x"))}")
    cli->#println("arm=#{unwrap_arms(Res.Ok(9))}|#{unwrap_arms(Res.NotFound)}|#{unwrap_arms(Res.Err("boom"))}")
    cli->#println("ifl=#{describe_opt(Opt.Some(3))}|#{describe_opt(Opt.None)}|#{describe_res_if_let(Res.Ok(1))}|#{describe_res_if_let(Res.Err("e"))}|#{describe_res_if_let(Res.NotFound)}")

    // let ... else with continue in loop
    let xs: Opt[] = new [Opt.Some(2), Opt.None, Opt.Some(8)]
    let mut sum: i64 = 0
    let mut i: i64 = 0
    while i < xs.len() {
        let cur: Opt = xs[i]
        i = i + 1
        let Opt.Some(v) = cur else { continue }
        sum = sum + v
    }
    cli->#println("sum=#{sum}")
    return 0
}
EOF
le_out="$("$BATT" run "$WORK/let_else")"
assert_contains "let else block form" "$le_out" "blk=10|-1|-1"
assert_contains "let else arm form" "$le_out" "arm=ok:9|nf|err:boom"
assert_contains "if let and else if let" "$le_out" "ifl=some:3|none|ok:1|err:e|nf"
assert_contains "let else continue in loop" "$le_out" "sum=10"

# Multiline template ("""...""") and raw ('''...''') strings
make_sys_pkg "$WORK/multiline_str" "main.p.bt"
cat > "$WORK/multiline_str/main.p.bt" <<'EOF'
platform sys

impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let name: text = "batt"
    let n: i64 = 3
    let tpl: text = """
        hello "#{name}"
          indent ""keep"" \#{raw}
        
        count=#{n}
        """
    cli->#println("tpl=#{tpl.inspect()}")

    let empty_tpl: text = """
        """
    let empty_raw: text = '''
        '''
    cli->#println("empty=#{empty_tpl.len()}|#{empty_raw.len()}")

    let raw: text = '''
        #include <stdio.h>
        int f(void) {
            printf("a\nb 'c' ''d'' #{name}\n");
        }
        '''
    cli->#println("raw=#{raw.inspect()}")

    let nested: text = """
        outer=#{"""
            inner=#{n}
            """}!
        """
    cli->#println("nested=#{nested.inspect()}")
    return 0
}
EOF
ml_out="$("$BATT" run "$WORK/multiline_str")"
assert_contains "multiline template" "$ml_out" 'tpl="hello \"batt\"\n  indent \"\"keep\"\" #{raw}\n\ncount=3"'
assert_contains "multiline empty" "$ml_out" "empty=0|0"
assert_contains "multiline raw" "$ml_out" 'raw="#include <stdio.h>\nint f(void) {\n    printf(\"a\\nb '\''c'\'' '\'''\''d'\'''\'' #{name}\\n\");\n}"'
assert_contains "multiline nested" "$ml_out" 'nested="outer=inner=3!"'

# embed "path" as text / as u8[]
make_sys_pkg "$WORK/emb_ok" "main.p.bt"
mkdir -p "$WORK/emb_ok/assets"
printf 'hello embed\nline2' > "$WORK/emb_ok/assets/msg.txt"
printf '\x00\x01\xff\xfe' > "$WORK/emb_ok/assets/raw.bin"
: > "$WORK/emb_ok/assets/empty.txt"
cat > "$WORK/emb_ok/main.p.bt" <<'EOF'
platform sys

fn get_from_arena() -> text {
    arena {
        return embed "assets/msg.txt" as text
    }
}

impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let t: text = get_from_arena()
    let b: u8[] = embed "assets/raw.bin" as u8[]
    let e1: text = embed "assets/empty.txt" as text
    let e2: u8[] = embed "assets/empty.txt" as u8[]
    cli->#println("t=#{t.inspect()}|blen=#{b.len()}|b0=#{b[0]}|b2=#{b[2]}|e=#{e1.len()}|#{e2.len()}")
    return 0
}
EOF
emb_out="$("$BATT" run "$WORK/emb_ok")"
assert_contains "embed text bytes empty arena" "$emb_out" 't="hello embed\nline2"|blen=4|b0=0|b2=255|e=0|0'

# embed error cases: missing file, parent traversal (..), invalid UTF-8 as text
check_err "embed_missing" 'platform sys
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let s: text = embed "assets/nope.txt" as text
    return s.len()
}' "embedded file not found"
check_err "embed_parent" 'platform sys
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let s: text = embed "../secret.txt" as text
    return s.len()
}' "no leading '/' or '..'"
check_err "embed_abs" 'platform sys
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let s: text = embed "/etc/hosts" as text
    return s.len()
}' "no leading '/' or '..'"

make_sys_pkg "$WORK/emb_bad_utf8" "main.p.bt"
printf '\xff\xfe' > "$WORK/emb_bad_utf8/bad.bin"
cat > "$WORK/emb_bad_utf8/main.p.bt" <<'EOF'
platform sys
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let s: text = embed "bad.bin" as text
    return s.len()
}
EOF
set +e
bad_u8_out="$("$BATT" check "$WORK/emb_bad_utf8" 2>&1)"
bad_u8_rc=$?
set -e
if [ "$bad_u8_rc" -ne 0 ]; then
    assert_contains "embed invalid utf8 error" "$bad_u8_out" "is not valid UTF-8"
else
    fail "embed invalid utf8 error" "expected error"
fi

# for loop (slice, index+elem, text, ..<, ..=, continue/break, _)
make_sys_pkg "$WORK/for_loop" "main.p.bt"
cat > "$WORK/for_loop/main.p.bt" <<'EOF'
platform sys

impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let xs: i64[] = new [10, 20, 30]
    let mut s1: i64 = 0
    for x in xs {
        s1 = s1 + x
    }
    let mut s2: i64 = 0
    for i, x in xs {
        s2 = s2 + i * x
    }
    let mut s3: i64 = 0
    for i in 1..<5 {
        if i == 3 { continue }
        s3 = s3 + i
    }
    let mut s4: i64 = 0
    for i in 1..=4 {
        if i == 3 { continue }
        s4 = s4 + i
    }
    let mut empty_cnt: i64 = 0
    for _ in 5..<5 {
        empty_cnt = empty_cnt + 1
    }
    for _ in 6..=5 {
        empty_cnt = empty_cnt + 1
    }
    let mut bsum: i64 = 0
    for i, b in "ABC" {
        bsum = bsum + i + b.to_i64()
    }
    cli->#println("for=#{s1}|#{s2}|#{s3}|#{s4}|#{empty_cnt}|#{bsum}")
    return 0
}
EOF
for_out="$("$BATT" run "$WORK/for_loop")"
assert_contains "for loop slice range text" "$for_out" "for=60|80|7|7|0|201"

check_err "for_range_two_vars" 'platform sys
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    for i, j in 0..<3 { return i + j }
    return 0
}' "for range loop takes only one loop variable"
check_err "for_bad_target" 'platform sys
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    for x in 42 { return x }
    return 0
}' "for-in target must be a slice, text, or range"
check_err "for_immutable_var" 'platform sys
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    for i in 0..<3 { i = 5 }
    return 0
}' "cannot assign to immutable variable"

# Parameterized modules (param T / use mod(T = X) as alias)
make_sys_pkg "$WORK/param_mod" "main.p.bt"
cat > "$WORK/param_mod/item.h.bt" <<'EOF'
struct Item {
    id: i64,
    label: text,
}
EOF
cat > "$WORK/param_mod/list.h.bt" <<'EOF'
param T

struct List {
    data: mut T[],
    used: i64,
    dummy: T,
}

fn make(cap: i64, dummy: T) -> List
fn List.#push(v: T)
fn List.slice() -> T[]
EOF
cat > "$WORK/param_mod/list.bt" <<'EOF'
impl fn make(cap: i64, dummy: T) -> List {
    let mut init_cap: i64 = cap
    if init_cap < 4 { init_cap = 4 }
    return List {
        data: new [dummy; init_cap],
        used: 0,
        dummy: dummy,
    }
}

impl fn List.#push(v: T) {
    if self->used == self->data.len() {
        let next: mut T[] = new [self->dummy; self->data.len() * 2]
        for i in 0..<self->used {
            next[i] = self->data[i]
        }
        self->data = next
    }
    self->data[self->used] = v
    self->used = self->used + 1
}

impl fn List.slice() -> T[] {
    return self->data[0:self->used]
}
EOF
cat > "$WORK/param_mod/pair.h.bt" <<'EOF'
param K
param V

struct Pair {
    k: K,
    v: V,
}

fn make(k: K, v: V) -> Pair
EOF
cat > "$WORK/param_mod/pair.bt" <<'EOF'
impl fn make(k: K, v: V) -> Pair {
    return Pair { k: k, v: v }
}
EOF
cat > "$WORK/param_mod/main.p.bt" <<'EOF'
platform sys
use item as it
use list(T = i64) as ilist
use list(T = it.Item) as item_list
use pair(V = i64, K = text) as kv

impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let mut nums: ilist.List = ilist.make(2, 0)
    for i in 1..=5 {
        nums.#push(i * 10)
    }
    let mut sum: i64 = 0
    for n in nums.slice() {
        sum = sum + n
    }
    let mut items: item_list.List = item_list.make(2, it.Item { id: 0, label: "" })
    items.#push(it.Item { id: 1, label: "a" })
    items.#push(it.Item { id: 2, label: "b" })
    let p: kv.Pair = kv.make("k", 7)
    cli->#println("pm=#{sum}|#{items.slice().len()}|#{items.slice()[1].label}|#{p.k}:#{p.v}")
    return 0
}
EOF
pm_out="$("$BATT" run "$WORK/param_mod")"
assert_contains "param module monomorphization" "$pm_out" "pm=150|2|b|k:7"

# Parameterized module error cases: missing type arg, unknown type arg
make_sys_pkg "$WORK/param_err_missing" "main.p.bt"
cp "$WORK/param_mod/list.h.bt" "$WORK/param_mod/list.bt" "$WORK/param_err_missing/"
cat > "$WORK/param_err_missing/main.p.bt" <<'EOF'
platform sys
use list
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }
EOF
set +e
pm_miss_out="$("$BATT" check "$WORK/param_err_missing" 2>&1)"
pm_miss_rc=$?
set -e
if [ "$pm_miss_rc" -ne 0 ]; then
    assert_contains "param module missing arg error" "$pm_miss_out" "missing type argument 'T'"
else
    fail "param module missing arg error" "expected error"
fi

make_sys_pkg "$WORK/param_err_unknown" "main.p.bt"
cp "$WORK/param_mod/list.h.bt" "$WORK/param_mod/list.bt" "$WORK/param_err_unknown/"
cat > "$WORK/param_err_unknown/main.p.bt" <<'EOF'
platform sys
use list(U = i64)
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }
EOF
set +e
pm_unk_out="$("$BATT" check "$WORK/param_err_unknown" 2>&1)"
pm_unk_rc=$?
set -e
if [ "$pm_unk_rc" -ne 0 ]; then
    assert_contains "param module unknown arg error" "$pm_unk_out" "unknown type parameter 'U'"
else
    fail "param module unknown arg error" "expected error"
fi

# Platform module (.ph.bt + .p.bt/ with mixed .p.bt and pure .bt) + purity enforcement + effect-only C ops
make_sys_pkg "$WORK/plat_mod" "main.p.bt"
cat > "$WORK/plat_mod/io.ph.bt" <<'EOF'
platform sys
fn greet(c: mut cli.Cli*; name: text)
EOF
mkdir -p "$WORK/plat_mod/io.p.bt"
cat > "$WORK/plat_mod/io.p.bt/fmt.bt" <<'EOF'
fn format_msg(name: text) -> text {
    return "hello, #{name}!"
}
EOF
cat > "$WORK/plat_mod/io.p.bt/greet.p.bt" <<'EOF'
platform sys
impl fn greet(c: mut cli.Cli*; name: text) {
    c->#println(format_msg(name))
}
EOF
cat > "$WORK/plat_mod/main.p.bt" <<'EOF'
platform sys
use io
impl fn app_main(c: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    io.greet(#c; "p.bt")
    return 0
}
EOF
plat_mod_out="$("$BATT" run "$WORK/plat_mod")"
assert_contains "ph.bt/p.bt mixed module" "$plat_mod_out" "hello, p.bt!"

# Pure .bt inside .p.bt/ cannot reference effect types
cp -r "$WORK/plat_mod" "$WORK/plat_mod_leak"
cat > "$WORK/plat_mod_leak/io.p.bt/fmt.bt" <<'EOF'
fn format_msg(c: mut cli.Cli*; name: text) -> text {
    return "hello, #{name}!"
}
EOF
set +e
leak_out="$("$BATT" check "$WORK/plat_mod_leak" 2>&1)"
leak_rc=$?
set -e
if [ "$leak_rc" -ne 0 ]; then
    assert_contains "pure bt inside p.bt dir rejects effect type" "$leak_out" "undefined module or effect alias 'cli'"
else
    fail "pure bt inside p.bt dir rejects effect type" "expected error"
fi

# Conflicting .h.bt and .ph.bt in same dir
cp -r "$WORK/plat_mod" "$WORK/plat_mod_conflict"
printf 'fn foo() -> i64\n' > "$WORK/plat_mod_conflict/io.h.bt"
set +e
conf_out="$("$BATT" check "$WORK/plat_mod_conflict" 2>&1)"
conf_rc=$?
set -e
if [ "$conf_rc" -ne 0 ]; then
    assert_contains "conflicting h.bt and ph.bt error" "$conf_out" "conflicting module headers 'io.h.bt' and 'io.ph.bt'"
else
    fail "conflicting h.bt and ph.bt error" "expected error"
fi

# Effect operation on non-effect struct is rejected, and bare 'type T' in .effect.bt is rejected
mkdir -p "$WORK/op_struct/eff" "$WORK/op_struct/plat"
cat > "$WORK/op_struct/eff/batt.toml" <<'EOF'
[package]
name = "op_eff"
version = "0.1.0"
kind = "effect"

[effect]
def = "op_eff.effect.bt"
impl = ["dummy.c"]
EOF
cat > "$WORK/op_struct/eff/op_eff.effect.bt" <<'EOF'
struct Handle { x: i64 }
effect Cli
fn Handle.bad() -> i64
EOF
printf '' > "$WORK/op_struct/eff/dummy.c"
cat > "$WORK/op_struct/plat/batt.toml" <<'EOF'
[package]
name = "op_plat"
version = "0.1.0"
kind = "platform"

[platform]
def = "op_plat.platform.bt"
impl = ["dummy.c"]

[dependencies.op_eff]
path = "../eff"
EOF
cat > "$WORK/op_struct/plat/op_plat.platform.bt" <<'EOF'
use op_eff
entry fn app_main(c: mut op_eff.Cli*;) -> i64
EOF
printf '' > "$WORK/op_struct/plat/dummy.c"
cat > "$WORK/op_struct/batt.toml" <<'EOF'
[package]
name = "op_app"
version = "0.1.0"
kind = "app"

[app]
entry = "main.p.bt"
platform = "op_plat"

[dependencies.op_plat]
path = "plat"
EOF
cat > "$WORK/op_struct/main.p.bt" <<'EOF'
platform op_plat
impl fn app_main(_: mut op_eff.Cli*;) -> i64 { return 0 }
EOF
set +e
opq_out="$("$BATT" check "$WORK/op_struct" 2>&1)"
opq_rc=$?
set -e
if [ "$opq_rc" -ne 0 ]; then
    assert_contains "check-err:op_on_non_effect" "$opq_out" "platform operations can only be declared on effect types"
else
    fail "check-err:op_on_non_effect" "expected error"
fi
check_parse_err "effect_opaque_type" ".effect.bt" 'type Handle\n' "opaque 'type' is not allowed in '.effect.bt'"

# opaque struct / opaque enum + cross-module keep + C header isolation
make_sys_pkg "$WORK/opaque_mod" "main.p.bt"
cat > "$WORK/opaque_mod/box.h.bt" <<'EOF'
opaque struct Counter
opaque enum Mode
opaque enum Code

fn make_counter(init: i64) -> mut Counter*
fn Counter.#inc()
fn Counter.get() -> i64

fn make_mode(v: i64) -> mut Mode*
fn Mode.val() -> i64

fn make_code(ok: bool) -> mut Code*
fn Code.is_ok() -> bool
EOF
cat > "$WORK/opaque_mod/box.bt" <<'EOF'
impl struct Counter {
    cur: i64,
    label: text,
}

impl enum Mode {
    Off,
    On(i64),
}

impl enum Code {
    Ok = 0,
    Err = 1,
}

impl fn make_counter(init: i64) -> mut Counter* {
    return new Counter { cur: init, label: "cnt:#{init}" }
}

impl fn Counter.#inc() {
    self->cur = self->cur + 1
}

impl fn Counter.get() -> i64 {
    return self->cur
}

impl fn make_mode(v: i64) -> mut Mode* {
    if v == 0 {
        return new Mode.Off
    }
    return new Mode.On(v)
}

impl fn Mode.val() -> i64 {
    match *self {
        Mode.Off => { return 0 }
        Mode.On(n) => { return n }
    }
}

impl fn make_code(ok: bool) -> mut Code* {
    if ok {
        return new Code.Ok
    }
    return new Code.Err
}

impl fn Code.is_ok() -> bool {
    match *self {
        Code.Ok => { return true }
        Code.Err => { return false }
    }
}
EOF
cat > "$WORK/opaque_mod/main.p.bt" <<'EOF'
platform sys
use box

fn build_in_arena() -> mut box.Counter* {
    arena {
        let c: mut box.Counter* = box.make_counter(10)
        c->#inc()
        return keep c
    }
}

impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let c: mut box.Counter* = build_in_arena()
    c->#inc()
    let m: mut box.Mode* = box.make_mode(42)
    let ok: mut box.Code* = box.make_code(true)
    let err: mut box.Code* = box.make_code(false)
    cli->#println("c=#{c->get()} m=#{m->val()} code=#{ok->is_ok()},#{err->is_ok()}")
    return 0
}
EOF
op_run_out="$("$BATT" run "$WORK/opaque_mod")"
assert_eq "opaque struct/enum (tagged + int) runtime + cross-module keep" "$op_run_out" "c=12 m=42 code=true,false"
"$BATT" emit -o "$WORK/opaque_emit" "$WORK/opaque_mod"
assert_contains "opaque C header forward decl" "$(cat "$WORK/opaque_emit/mod_box.h")" "typedef struct batt_m_box_Counter batt_m_box_Counter;"
assert_contains "opaque int enum C header forward decl" "$(cat "$WORK/opaque_emit/mod_box.h")" "typedef enum batt_m_box_Code : int32_t batt_m_box_Code;"
if grep -q "int64_t cur;" "$WORK/opaque_emit/mod_box.h"; then
    fail "opaque C header hides fields" "found private field in mod_box.h"
else
    pass "opaque C header hides fields"
fi
if grep -q "batt_m_box_Code_Ok" "$WORK/opaque_emit/mod_box.h"; then
    fail "opaque int enum C header hides enumerators" "found enumerator in mod_box.h"
else
    pass "opaque int enum C header hides enumerators"
fi

# opaque error checks
cp -r "$WORK/opaque_mod" "$WORK/opaque_err_val"
cat > "$WORK/opaque_err_val/main.p.bt" <<'EOF'
platform sys
use box
fn bad(c: box.Counter) -> i64 { return c.get() }
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }
EOF
set +e; oev_out="$("$BATT" check "$WORK/opaque_err_val" 2>&1)"; oev_rc=$?; set -e
if [ "$oev_rc" -ne 0 ]; then assert_contains "check-err:opaque_by_value" "$oev_out" "can only be used behind a pointer"; else fail "check-err:opaque_by_value" "expected error"; fi

cp -r "$WORK/opaque_mod" "$WORK/opaque_err_deref"
cat > "$WORK/opaque_err_deref/main.p.bt" <<'EOF'
platform sys
use box
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let c: mut box.Counter* = box.make_counter(1)
    let _x = *c
    return 0
}
EOF
set +e; oed_out="$("$BATT" check "$WORK/opaque_err_deref" 2>&1)"; oed_rc=$?; set -e
if [ "$oed_rc" -ne 0 ]; then assert_contains "check-err:opaque_deref" "$oed_out" "cannot dereference pointer to opaque type"; else fail "check-err:opaque_deref" "expected error"; fi

cp -r "$WORK/opaque_mod" "$WORK/opaque_err_field"
cat > "$WORK/opaque_err_field/main.p.bt" <<'EOF'
platform sys
use box
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let c: mut box.Counter* = box.make_counter(1)
    return c->cur
}
EOF
set +e; oef_out="$("$BATT" check "$WORK/opaque_err_field" 2>&1)"; oef_rc=$?; set -e
if [ "$oef_rc" -ne 0 ]; then assert_contains "check-err:opaque_field" "$oef_out" "cannot access field"; else fail "check-err:opaque_field" "expected error"; fi

cp -r "$WORK/opaque_mod" "$WORK/opaque_err_inspect"
cat > "$WORK/opaque_err_inspect/main.p.bt" <<'EOF'
platform sys
use box
impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let c: mut box.Counter* = box.make_counter(1)
    cli->#println(c->inspect())
    return 0
}
EOF
set +e; oei_out="$("$BATT" check "$WORK/opaque_err_inspect" 2>&1)"; oei_rc=$?; set -e
if [ "$oei_rc" -ne 0 ]; then assert_contains "check-err:opaque_inspect" "$oei_out" "'.inspect()' is not supported"; else fail "check-err:opaque_inspect" "expected error"; fi

cp -r "$WORK/opaque_mod" "$WORK/opaque_err_noimpl"
sed 's/^impl struct Counter/struct Counter/' "$WORK/opaque_mod/box.bt" > "$WORK/opaque_err_noimpl/box.bt"
set +e; oen_out="$("$BATT" check "$WORK/opaque_err_noimpl" 2>&1)"; oen_rc=$?; set -e
if [ "$oen_rc" -ne 0 ]; then assert_contains "check-err:opaque_missing_impl_kw" "$oen_out" "must be marked with 'impl'"; else fail "check-err:opaque_missing_impl_kw" "expected error"; fi

# sealed struct / sealed enum value usage + encapsulation checks
make_sys_pkg "$WORK/sealed_mod" "main.p.bt"
cat > "$WORK/sealed_mod/tok.h.bt" <<'EOF'
sealed struct Id {
    raw: i64,
}

sealed enum State {
    Ready,
    Done(i64),
}

fn make_id(n: i64) -> Id
fn Id.value() -> i64
fn make_state(n: i64) -> State
fn State.code() -> i64
EOF
cat > "$WORK/sealed_mod/tok.bt" <<'EOF'
impl fn make_id(n: i64) -> Id {
    return Id { raw: n }
}

impl fn Id.value() -> i64 {
    return self->raw
}

impl fn make_state(n: i64) -> State {
    if n == 0 { return State.Ready }
    return State.Done(n)
}

impl fn State.code() -> i64 {
    match *self {
        State.Ready => { return 0 }
        State.Done(v) => { return v }
    }
}
EOF
cat > "$WORK/sealed_mod/main.p.bt" <<'EOF'
platform sys
use tok

impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let ids: tok.Id[] = new [tok.make_id(7), tok.make_id(8)]
    let st: tok.State = tok.make_state(99)
    cli->#println("ids=#{ids[0].value()},#{ids[1].value()},#{tok.make_id(5).value()} st=#{st.code()}")
    return 0
}
EOF
sd_run_out="$("$BATT" run "$WORK/sealed_mod")"
assert_eq "sealed struct/enum value + slice + rvalue method runtime" "$sd_run_out" "ids=7,8,5 st=99"

cp -r "$WORK/sealed_mod" "$WORK/sealed_err_field"
cat > "$WORK/sealed_err_field/main.p.bt" <<'EOF'
platform sys
use tok
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let id: tok.Id = tok.make_id(1)
    return id.raw
}
EOF
set +e; sef_out="$("$BATT" check "$WORK/sealed_err_field" 2>&1)"; sef_rc=$?; set -e
if [ "$sef_rc" -ne 0 ]; then assert_contains "check-err:sealed_field" "$sef_out" "cannot access field"; else fail "check-err:sealed_field" "expected error"; fi

cp -r "$WORK/sealed_mod" "$WORK/sealed_err_lit"
cat > "$WORK/sealed_err_lit/main.p.bt" <<'EOF'
platform sys
use tok
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let id: tok.Id = tok.Id { raw: 1 }
    return id.value()
}
EOF
set +e; sel_out="$("$BATT" check "$WORK/sealed_err_lit" 2>&1)"; sel_rc=$?; set -e
if [ "$sel_rc" -ne 0 ]; then assert_contains "check-err:sealed_struct_lit" "$sel_out" "cannot construct opaque or sealed struct"; else fail "check-err:sealed_struct_lit" "expected error"; fi

cp -r "$WORK/sealed_mod" "$WORK/sealed_err_match"
cat > "$WORK/sealed_err_match/main.p.bt" <<'EOF'
platform sys
use tok
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let st: tok.State = tok.make_state(1)
    match st {
        tok.State.Ready => { return 0 }
        tok.State.Done(v) => { return v }
    }
}
EOF
set +e; sem_out="$("$BATT" check "$WORK/sealed_err_match" 2>&1)"; sem_rc=$?; set -e
if [ "$sem_rc" -ne 0 ]; then assert_contains "check-err:sealed_enum_match" "$sem_out" "cannot match on opaque or sealed enum"; else fail "check-err:sealed_enum_match" "expected error"; fi

cp -r "$WORK/sealed_mod" "$WORK/sealed_err_inspect"
cat > "$WORK/sealed_err_inspect/main.p.bt" <<'EOF'
platform sys
use tok
impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let id: tok.Id = tok.make_id(1)
    cli->#println(id.inspect())
    return 0
}
EOF
set +e; sei_out="$("$BATT" check "$WORK/sealed_err_inspect" 2>&1)"; sei_rc=$?; set -e
if [ "$sei_rc" -ne 0 ]; then assert_contains "check-err:sealed_inspect" "$sei_out" "'.inspect()' is not supported"; else fail "check-err:sealed_inspect" "expected error"; fi

# keep graph preservation: cycles, DAG sharing, parent-lane sharing, nested arena
make_sys_pkg "$WORK/keep_graph" "main.p.bt"
cat > "$WORK/keep_graph/main.p.bt" <<'EOF'
platform sys

enum Next {
    None,
    Some(mut Node*),
}

struct Node {
    val: i64,
    next: Next,
}

struct Cell {
    v: i64,
}

struct Pair {
    a: mut Cell*,
    b: mut Cell*,
}

fn make_cycle() -> mut Node* {
    arena {
        let a: mut Node* = new Node { val: 10, next: Next.None }
        let b: mut Node* = new Node { val: 20, next: Next.Some(#a) }
        a->next = Next.Some(#b)
        return keep a
    }
}

fn make_dag() -> Pair {
    arena {
        let c: mut Cell* = new Cell { v: 1 }
        return keep Pair { a: c, b: c }
    }
}

fn wrap_parent(outer: mut Cell*) -> Pair {
    arena {
        let inner: mut Cell* = new Cell { v: 2 }
        return keep Pair { a: outer, b: inner }
    }
}

fn wrap_nested(outer: mut Cell*) -> Pair {
    arena {
        let mid: mut Cell* = new Cell { v: 3 }
        let mut res: Pair = Pair { a: outer, b: mid }
        arena {
            let deep: mut Cell* = new Cell { v: 4 }
            res = keep Pair { a: outer, b: deep }
        }
        return keep res
    }
}

impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let cyc: mut Node* = make_cycle()
    cyc->val = 100
    let mut cyc_back: i64 = -1
    if let Next.Some(b) = cyc->next {
        if let Next.Some(a2) = b->next {
            cyc_back = a2->val
        }
    }

    let dag: Pair = make_dag()
    dag.a->v = 99

    let outer: mut Cell* = new Cell { v: 5 }
    let wp: Pair = wrap_parent(#outer)
    outer->v = 77

    let outer2: mut Cell* = new Cell { v: 6 }
    let wn: Pair = wrap_nested(#outer2)
    outer2->v = 88

    cli->#println("cyc=#{cyc_back} dag=#{dag.b->v} parent=#{wp.a->v},#{wp.b->v} nested=#{wn.a->v},#{wn.b->v}")
    return 0
}
EOF
kg_out="$("$BATT" run "$WORK/keep_graph")"
assert_eq "keep graph preservation (cycle, DAG, parent, nested)" "$kg_out" "cyc=100 dag=99 parent=77,2 nested=88,4"

# keep overlapping sub-slice aliasing (full+sub, sub+full, partial overlap, ro+mut, nested arena)
make_sys_pkg "$WORK/keep_overlap_slice" "main.p.bt"
cat > "$WORK/keep_overlap_slice/main.p.bt" <<'EOF'
platform sys

struct SlicePair {
    a: mut i64[],
    b: mut i64[],
}

struct RoMutPair {
    ro: i64[],
    rw: mut i64[],
}

fn keep_full_then_sub() -> SlicePair {
    arena {
        let base: mut i64[] = new [10, 20, 30, 40]
        return keep SlicePair { a: base[0:4], b: base[1:3] }
    }
}

fn keep_sub_then_full() -> SlicePair {
    arena {
        let base: mut i64[] = new [10, 20, 30, 40]
        return keep SlicePair { a: base[1:3], b: base[0:4] }
    }
}

fn keep_partial_overlap() -> SlicePair {
    arena {
        let base: mut i64[] = new [1, 2, 3, 4]
        return keep SlicePair { a: base[0:3], b: base[1:4] }
    }
}

fn keep_ro_and_mut() -> RoMutPair {
    arena {
        let base: mut i64[] = new [5, 6, 7, 8]
        return keep RoMutPair { ro: base[0:4], rw: base[1:3] }
    }
}

fn keep_nested_overlap() -> SlicePair {
    arena {
        let mut p: SlicePair = SlicePair { a: new [], b: new [] }
        arena {
            let base: mut i64[] = new [100, 200, 300, 400]
            p = keep SlicePair { a: base[1:3], b: base[0:4] }
        }
        return keep p
    }
}

impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let p1: SlicePair = keep_full_then_sub()
    p1.b[0] = 99

    let p2: SlicePair = keep_sub_then_full()
    p2.a[0] = 88

    let p3: SlicePair = keep_partial_overlap()
    p3.b[0] = 77
    p3.a[2] = 66

    let p4: RoMutPair = keep_ro_and_mut()
    p4.rw[0] = 55

    let p5: SlicePair = keep_nested_overlap()
    p5.a[1] = 333

    cli->#println("fs=#{p1.a[1]} sf=#{p2.b[1]} po=#{p3.a[1]},#{p3.b[1]} rm=#{p4.ro[1]} ns=#{p5.b[2]}")
    return 0
}
EOF
kos_out="$("$BATT" run "$WORK/keep_overlap_slice")"
assert_eq "keep overlapping sub-slice aliasing" "$kos_out" "fs=99 sf=88 po=77,66 rm=55 ns=333"

# no-discard return value checks + explicit let _ discard
check_err "ignore_return_pure" 'platform sys
fn calc() -> i64 { return 42 }
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    calc()
    return 0
}' "cannot be ignored"

check_err "ignore_return_effect" 'platform sys
impl fn app_main(_: mut cli.Cli*, fs: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    fs->#mkdir_all("/tmp/batt_nodiscard_unused")
    return 0
}' "cannot be ignored"

check_err "let_mut_blank" 'platform sys
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let mut _ = 1
    return 0
}' "cannot use 'mut' with blank identifier"

check_err "let_void_blank" 'platform sys
impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let _ = cli->#println("hi")
    return 0
}' "cannot bind void expression"

make_sys_pkg "$WORK/let_discard" "main.p.bt"
cat > "$WORK/let_discard/main.p.bt" <<'EOF'
platform sys

fn bump(c: mut i64*) -> i64 {
    *c = *c + 1
    return *c
}

impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let c: mut i64* = new 0
    let _ = bump(#c)
    let _: i64 = bump(#c)
    cli->#println("c=#{*c}")
    return 0
}
EOF
ld_out="$("$BATT" run "$WORK/let_discard")"
assert_eq "explicit let _ discard runtime" "$ld_out" "c=2"

# rvalue method calls, builtin pointer -> ops, and general lvalue chain assignments
make_sys_pkg "$WORK/rval_lval" "main.p.bt"
cat > "$WORK/rval_lval/main.p.bt" <<'EOF'
platform sys

struct Pt {
    x: i64,
    y: i64,
}

fn Pt.sum() -> i64 {
    return self->x + self->y
}

struct Wrap {
    p: mut Pt*,
}

fn make_pt(x: i64, y: i64) -> Pt {
    return Pt { x: x, y: y }
}

impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    // rvalue method calls (struct lit, function return, slice index)
    let r1: i64 = Pt { x: 1, y: 2 }.sum()
    let r2: i64 = make_pt(3, 4).sum()
    let pts: mut Pt[] = new [Pt { x: 5, y: 6 }]
    let r3: i64 = pts[0].sum()

    // builtin pointer -> operations
    let pi: i64* = new 42
    let ps: text* = new "hello"
    let pu: u8* = new 'A'
    let b1: text = pi->to_text()
    let b2: i64 = ps->len()
    let b3: i64 = pu->to_i64()

    // general lvalue chain assignments
    pts[0].x = 50
    let p: mut Pt* = new Pt { x: 1, y: 2 }
    let w: Wrap = Wrap { p: p }
    w.p->x = 70
    let wp: mut Wrap* = new Wrap { p: p }
    wp->p->y = 80

    cli->#println("r=#{r1},#{r2},#{r3} b=#{b1},#{b2},#{b3} lv=#{pts[0].x},#{p->x},#{p->y}")
    return 0
}
EOF
rl_out="$("$BATT" run "$WORK/rval_lval")"
assert_eq "rvalue methods + builtin ptr ops + lvalue chains" "$rl_out" "r=3,7,11 b=42,5,65 lv=50,70,80"

# Verify --unchecked build of compiler itself works (regression check for ProcOutput stdout/stderr macro collision)
"$BATT" build --unchecked -o "$WORK/batt_unchecked" "$ROOT/compiler" && pass "build compiler --unchecked"
uc_ver="$("$WORK/batt_unchecked" version)"
assert_contains "run compiler --unchecked" "$uc_ver" "batt 0.3."

# Verify parallel C compilation (-j 4 and -j 1) from cold caches, concurrent builds, and -j validation
BATT_CACHE_DIR="$WORK/par_cache" "$BATT" build -j 4 -o "$WORK/loc_par" "$ROOT/examples/loc" && pass "parallel build (-j 4) cold cache"
par_out="$("$WORK/loc_par" "$ROOT/examples/hello/hello.p.bt")"
assert_contains "run parallel-built binary" "$par_out" "Total"
BATT_CACHE_DIR="$WORK/seq_cache" "$BATT" build -j 1 -o "$WORK/loc_seq" "$ROOT/examples/loc" && pass "sequential build (-j 1) cold cache"

# Two concurrent batt build processes sharing one cold cache directory (atomic rename safety)
BATT_CACHE_DIR="$WORK/shared_cache" "$BATT" build -j 4 -o "$WORK/loc_conc1" "$ROOT/examples/loc" &
pid_c1=$!
BATT_CACHE_DIR="$WORK/shared_cache" "$BATT" build -j 4 -o "$WORK/loc_conc2" "$ROOT/examples/loc" &
pid_c2=$!
wait "$pid_c1" && wait "$pid_c2" && pass "concurrent batt build sharing cold cache"
if ls "$WORK/shared_cache"/*.tmp >/dev/null 2>&1; then
    fail "atomic cache leaves no .tmp files" "found leftover .tmp files"
else
    pass "atomic cache leaves no .tmp files"
fi

# -j option validation (0, non-numeric, missing value)
set +e; j0_out="$("$BATT" build -j 0 "$ROOT/examples/hello" 2>&1)"; j0_rc=$?; set -e
if [ "$j0_rc" -eq 2 ]; then assert_contains "build -j 0 rejected" "$j0_out" "invalid -j value"; else fail "build -j 0 rejected" "expected exit 2, got $j0_rc"; fi
set +e; jabc_out="$("$BATT" build -j abc "$ROOT/examples/hello" 2>&1)"; jabc_rc=$?; set -e
if [ "$jabc_rc" -eq 2 ]; then assert_contains "build -j abc rejected" "$jabc_out" "invalid -j value"; else fail "build -j abc rejected" "expected exit 2, got $jabc_rc"; fi
set +e; jmiss_out="$("$BATT" build "$ROOT/examples/hello" -j 2>&1)"; jmiss_rc=$?; set -e
if [ "$jmiss_rc" -eq 2 ]; then assert_contains "build -j missing value rejected" "$jmiss_out" "-j requires"; else fail "build -j missing value rejected" "expected exit 2, got $jmiss_rc"; fi

# Proc.#wait_any returns whichever child finishes first (not FIFO)
make_sys_pkg "$WORK/wait_any_order" "main.p.bt"
cat > "$WORK/wait_any_order/main.p.bt" <<'EOF'
platform sys

impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, proc: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let slow: text[] = new ["sh", "-c", "sleep 0.2; echo slow"]
    let fast: text[] = new ["sh", "-c", "echo fast"]
    let h_slow: i64 = proc->#spawn(slow)
    let h_fast: i64 = proc->#spawn(fast)
    let r1: proc.WaitResult = proc->#wait_any()
    let r2: proc.WaitResult = proc->#wait_any()
    let ok_order: bool = r1.handle == h_fast && r2.handle == h_slow && r1.output.exit_code == 0 && r2.output.exit_code == 0
    cli->#println("ok=#{ok_order}")
    return 0
}
EOF
wa_out="$("$BATT" run "$WORK/wait_any_order")"
assert_eq "Proc.#wait_any finishes fast child before slow child" "$wa_out" "ok=true"

# fnshape, function values, anonymous functions (no capture), effectful fnshape, param modules
make_sys_pkg "$WORK/fnshape_pkg" "main.p.bt"
cat > "$WORK/fnshape_pkg/algo.h.bt" <<'EOF'
param T
fnshape Cmp(a: T, b: T) -> i64
fn best(xs: T[], cmp: Cmp) -> T
EOF
cat > "$WORK/fnshape_pkg/algo.bt" <<'EOF'
impl fn best(xs: T[], cmp: Cmp) -> T {
    let mut cur: T = xs[0]
    for i in 1..<xs.len() {
        if cmp(xs[i], cur) > 0 {
            cur = xs[i]
        }
    }
    return cur
}
EOF
cat > "$WORK/fnshape_pkg/mathmod.h.bt" <<'EOF'
fn mul(a: i64, b: i64) -> i64
fn checked_div(a: i64, b: i64) -> i64
    requires b > 0
EOF
cat > "$WORK/fnshape_pkg/mathmod.bt" <<'EOF'
impl fn mul(a: i64, b: i64) -> i64 {
    return a * b
}

impl fn checked_div(a: i64, b: i64) -> i64 {
    return a / b
}
EOF
cat > "$WORK/fnshape_pkg/main.p.bt" <<'EOF'
platform sys
use algo(T = i64) as i64_algo
use mathmod

fnshape BinOp(x: i64, y: i64) -> i64
fnshape AltBinOp(p: i64, q: i64) -> i64
fnshape LogFn(cli: mut cli.Cli*; msg: text)

struct Runner {
    op: BinOp,
}

fn add(a: i64, b: i64) -> i64 {
    return a + b
}

fn apply_alt(f: AltBinOp, a: i64, b: i64) -> i64 {
    return f(a, b)
}

fn make_runner_in_arena() -> Runner {
    arena {
        let r: Runner = Runner { op: fn(a: i64, b: i64) -> i64 { return a * 10 + b } }
        return keep r
    }
}

fn log_prefix(cli: mut cli.Cli*; s: text) {
    cli->#print("log:#{s} ")
}

impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    // 1. Named local & module functions + structural compatibility
    let f1: BinOp = add
    let f2: BinOp = mathmod.mul
    let r_add: i64 = apply_alt(f1, 3, 4)
    let r_mul: i64 = apply_alt(f2, 3, 4)

    // 2. Anonymous function + immediate call + slice of fnshape
    let ops: BinOp[] = new [add, fn(a: i64, b: i64) -> i64 { return a - b }]
    let r_sub: i64 = ops[1](10, 3)
    let r_imm: i64 = (fn(x: i64) -> i64 { return x * 3 })(7)

    // 3. Struct field call + keep from arena + inspect
    let r: Runner = make_runner_in_arena()
    let rp: Runner* = new r
    let r_fld: i64 = rp->op(2, 5)
    let insp: text = f1.inspect()

    // 4. Parameterized module with fnshape
    let nums: i64[] = new [4, 9, 2, 7]
    let mx: i64 = i64_algo.best(nums, fn(a: i64, b: i64) -> i64 { return a - b })

    // 5. Effectful fnshape (named + anonymous)
    let lf: LogFn = log_prefix
    lf(#cli; "ok")
    let lf2: LogFn = fn(c: mut cli.Cli*; m: text) { c->#print("anon:#{m} ") }
    lf2(#cli; "hi")

    // 6. Contract-checked named function passed as fn value (valid call)
    let df: BinOp = mathmod.checked_div
    let r_div: i64 = df(20, 4)

    cli->#println("add=#{r_add} mul=#{r_mul} sub=#{r_sub} imm=#{r_imm} fld=#{r_fld} mx=#{mx} div=#{r_div} insp=#{insp}")
    return 0
}
EOF
fsh_out="$("$BATT" run "$WORK/fnshape_pkg")"
assert_eq "fnshape + anon fn + effectful fnshape + param module" "$fsh_out" "log:ok anon:hi add=7 mul=12 sub=7 imm=21 fld=25 mx=9 div=5 insp=<fn>"

# Contract-checked named function passed as fn value still enforces requires on violation
cp -r "$WORK/fnshape_pkg" "$WORK/fnshape_contract_fail"
cat > "$WORK/fnshape_contract_fail/main.p.bt" <<'EOF'
platform sys
use mathmod
fnshape BinOp(x: i64, y: i64) -> i64
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let df: BinOp = mathmod.checked_div
    let _ = df(20, 0)
    return 0
}
EOF
"$BATT" build -o "$WORK/fsh_cfail_bin" "$WORK/fnshape_contract_fail"
set +e; fcf_out="$("$WORK/fsh_cfail_bin" 2>&1)"; fcf_rc=$?; set -e
if [ "$fcf_rc" -ne 0 ]; then assert_contains "fn value preserves requires contract" "$fcf_out" "requires failed: checked_div"; else fail "fn value preserves requires contract" "expected non-zero exit"; fi

# fnshape & anon fn static error checks
check_err "anon_fn_no_capture_var" 'platform sys
fnshape F(x: i64) -> i64
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let outer: i64 = 10
    let f: F = fn(x: i64) -> i64 { return x + outer }
    let _ = f(1)
    return 0
}' "undefined variable"

check_err "anon_fn_no_capture_self" 'platform sys
struct S { v: i64 }
fnshape F(x: i64) -> i64
fn S.bad() -> F {
    return fn(x: i64) -> i64 { return x + self->v }
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let s: S = S { v: 1 }
    let _ = s.bad()
    return 0
}' "only allowed inside"

check_err "fnshape_sig_mismatch" 'platform sys
fnshape F(x: i64) -> i64
fn bad(x: bool) -> i64 {
    if x { return 1 }
    return 0
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let f: F = bad
    let _ = f(1)
    return 0
}' "type mismatch"

check_err "fnshape_nodiscard" 'platform sys
fnshape F(x: i64) -> i64
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let f: F = fn(x: i64) -> i64 { return x + 1 }
    f(1)
    return 0
}' "cannot be ignored"

check_err "anon_fn_in_contract" 'platform sys
fn f(x: i64) -> i64
    requires (fn(a: i64) -> bool { return a > 0 })(x)
{
    return x
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let _ = f(1)
    return 0
}' "anonymous function is not allowed inside a contract"

check_err "fnshape_self_cycle" 'platform sys
fnshape Rec(f: Rec)
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    return 0
}' "cyclic fnshape definition"

check_err "fnshape_mutual_cycle" 'platform sys
fnshape A(b: B)
fnshape B(a: A)
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    return 0
}' "cyclic fnshape definition"

# fnshape edge cases: local requires fn as value + from anon fn, fnshape as param module arg, mut param fnshape, anon fn arena/keep/embed
make_sys_pkg "$WORK/fnshape_edges" "main.p.bt"
printf 'hello-emb' > "$WORK/fnshape_edges/msg.txt"
cat > "$WORK/fnshape_edges/boxmod.h.bt" <<'EOF'
param T
struct Box {
    item: T,
}
fn make_box(v: T) -> Box
EOF
cat > "$WORK/fnshape_edges/boxmod.bt" <<'EOF'
impl fn make_box(v: T) -> Box {
    return Box { item: v }
}
EOF
cat > "$WORK/fnshape_edges/ops.h.bt" <<'EOF'
fnshape BinOp(a: i64, b: i64) -> i64
EOF
cat > "$WORK/fnshape_edges/main.p.bt" <<'EOF'
platform sys
use ops
use boxmod(T = ops.BinOp) as op_box

fnshape MutInc(p: mut i64*)
fnshape TextGen() -> text

fn local_checked_sub(a: i64, b: i64) -> i64
    requires a >= b
{
    return a - b
}

fn add_one(p: mut i64*) {
    *p = *p + 1
}

impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    // 1. Local requires-checked function as fn value & called inside anon fn
    let f_sub: ops.BinOp = local_checked_sub
    let r1: i64 = f_sub(10, 3)
    let f_wrap: ops.BinOp = fn(a: i64, b: i64) -> i64 { return local_checked_sub(a, b) }
    let r2: i64 = f_wrap(9, 4)

    // 2. fnshape passed as type argument to parameterized module
    let bx: op_box.Box = op_box.make_box(fn(a: i64, b: i64) -> i64 { return a + b })
    let r3: i64 = bx.item(6, 7)

    // 3. mut parameter (#) in fnshape (named + anonymous)
    let mut counter: mut i64* = new 10
    let inc1: MutInc = add_one
    inc1(#counter)
    let inc2: MutInc = fn(p: mut i64*) { *p = *p + 5 }
    inc2(#counter)

    // 4. anon fn with arena/keep and embed
    let gen: TextGen = fn() -> text {
        arena {
            let s: text = embed "msg.txt" as text
            let out: text = "#{s}!"
            return keep out
        }
    }
    let g: text = gen()

    // 5. Type-inferred let without fnshape annotation & mut fn variable reassignment
    let inf_fn = fn(a: i64, b: i64) -> i64 { return a * b }
    let r4: i64 = inf_fn(3, 5)
    let mut mut_op: ops.BinOp = local_checked_sub
    let r5a: i64 = mut_op(8, 2)
    mut_op = inf_fn
    let r5b: i64 = mut_op(8, 2)

    cli->#println("r1=#{r1} r2=#{r2} r3=#{r3} c=#{*counter} g=#{g} r4=#{r4} r5=#{r5a},#{r5b}")
    return 0
}
EOF
fe_out="$("$BATT" run "$WORK/fnshape_edges")"
assert_eq "fnshape edge cases (local requires, param T=FnShape, mut #, anon arena/keep/embed, inferred/mut fn)" "$fe_out" "r1=7 r2=5 r3=13 c=16 g=hello-emb! r4=15 r5=6,16"

# Local requires-checked function passed as fn value catches violation at runtime
cp -r "$WORK/fnshape_edges" "$WORK/fnshape_local_cfail"
cat > "$WORK/fnshape_local_cfail/main.p.bt" <<'EOF'
platform sys
use ops
fn local_checked_sub(a: i64, b: i64) -> i64
    requires a >= b
{
    return a - b
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let f: ops.BinOp = local_checked_sub
    let _ = f(2, 5)
    return 0
}
EOF
"$BATT" build -o "$WORK/fsh_lcfail_bin" "$WORK/fnshape_local_cfail"
set +e; flcf_out="$("$WORK/fsh_lcfail_bin" 2>&1)"; flcf_rc=$?; set -e
if [ "$flcf_rc" -ne 0 ]; then assert_contains "local fn value preserves requires contract" "$flcf_out" "requires failed: local_checked_sub"; else fail "local fn value preserves requires contract" "expected non-zero exit"; fi

# .effect.bt fnshape: emit C header typedef + runtime C callback invocation
mkdir -p "$WORK/eff_fnshape/eff/impl" "$WORK/eff_fnshape/plat/impl"
cat > "$WORK/eff_fnshape/eff/batt.toml" <<'EOF'
[package]
name = "cb"
kind = "effect"
version = "0.1.0"

[effect]
def = "cb.effect.bt"
impl = ["impl/cb.c"]
EOF
cat > "$WORK/eff_fnshape/eff/cb.effect.bt" <<'EOF'
effect Cb

fnshape Mapper(x: i64) -> i64
fn Cb.#apply_twice(f: Mapper, x: i64) -> i64

extern C {
    batt_cb_Cb *batt_cb_create();
    void batt_cb_destroy(batt_cb_Cb *cb);
}
EOF
cat > "$WORK/eff_fnshape/eff/impl/cb.c" <<'EOF'
#include "eff_cb.h"
#include <stdlib.h>

struct batt_cb_Cb { int unused; };

batt_cb_Cb *batt_cb_create() {
    return (batt_cb_Cb *)calloc(1, sizeof(batt_cb_Cb));
}
void batt_cb_destroy(batt_cb_Cb *cb) { free(cb); }

int64_t batt_cb_Cb_apply_twice(batt_arena *arena, batt_cb_Cb *, batt_cb_Mapper f, int64_t x) {
    return f(arena, f(arena, x));
}
EOF
eff_hdr_out="$("$BATT" emit "$WORK/eff_fnshape/eff")"
assert_contains "emit effect header fnshape typedef" "$eff_hdr_out" "typedef int64_t (*batt_cb_Mapper)(batt_arena *, int64_t);"

cat > "$WORK/eff_fnshape/plat/batt.toml" <<'EOF'
[package]
name = "cbplat"
kind = "platform"
version = "0.1.0"

[platform]
def = "cbplat.platform.bt"
impl = ["impl/cbplat.c"]

[dependencies.cb]
path = "../eff"
EOF
cat > "$WORK/eff_fnshape/plat/cbplat.platform.bt" <<'EOF'
use cb
entry fn app_main(cb: mut cb.Cb*;) -> i64
EOF
cat > "$WORK/eff_fnshape/plat/impl/cbplat.c" <<'EOF'
#include "cbplat.h"
#include <stdio.h>

int main() {
    batt_arena arena = batt_arena_init_growable(4096);
    batt_cb_Cb *cb = batt_cb_create();
    int64_t r = batt_app_main(&arena, cb);
    printf("res=%lld\n", (long long)r);
    batt_cb_destroy(cb);
    batt_arena_destroy(&arena);
    return 0;
}
EOF
cat > "$WORK/eff_fnshape/batt.toml" <<'EOF'
[package]
name = "app"
kind = "app"
version = "0.1.0"

[app]
entry = "main.p.bt"
platform = "cbplat"

[dependencies.cbplat]
path = "plat"
EOF
cat > "$WORK/eff_fnshape/main.p.bt" <<'EOF'
platform cbplat

fn double_it(x: i64) -> i64 {
    return x * 2
}

impl fn app_main(cb: mut cb.Cb*;) -> i64 {
    let a: i64 = cb->#apply_twice(double_it, 3)
    let b: i64 = cb->#apply_twice(fn(v: i64) -> i64 { return v + 10 }, a)
    return b
}
EOF
ef_out="$("$BATT" run "$WORK/eff_fnshape")"
assert_eq "effect fnshape callback invoked from C impl" "$ef_out" "res=32"

# Error propagation: let Pat = expr? and let Pat = expr? else { arms... }
make_sys_pkg "$WORK/let_prop" "main.p.bt"
cat > "$WORK/let_prop/main.p.bt" <<'EOF'
platform sys

enum ResA {
    Ok(i64),
    Err(text),
}

enum ResB {
    Ok(text),
    Err(text),
}

enum UnitRes {
    Ok,
    Err(text),
}

enum IoRes {
    Ok(i64),
    NotFound,
    IoError(text),
    Timeout,
}

enum AppRes {
    Ok(text),
    NotFound,
    IoError(text),
}

enum StepCode {
    Done = 0,
    BadInput = 1,
    Denied = 2,
}

enum TopCode {
    Ready = 0,
    BadInput = 1,
    Denied = 2,
}

fnshape Mapper(x: i64) -> ResB

fn make_a(x: i64) -> ResA {
    if x < 0 { return ResA.Err("neg") }
    return ResA.Ok(x * 2)
}

fn check_pos(x: i64) -> UnitRes {
    if x == 0 { return UnitRes.Err("zero") }
    return UnitRes.Ok
}

fn same_enum(x: i64) -> ResA {
    let ResA.Ok(v) = make_a(x)?
    return ResA.Ok(v + 1)
}

fn cross_enum(x: i64) -> ResB {
    let UnitRes.Ok = check_pos(x)?
    let ResA.Ok(v) = make_a(x)?
    return ResB.Ok("v=#{v}")
}

fn do_io(mode: i64) -> IoRes {
    if mode == 0 { return IoRes.Ok(42) }
    if mode == 1 { return IoRes.NotFound }
    if mode == 2 { return IoRes.IoError("disk") }
    return IoRes.Timeout
}

fn handle_io(mode: i64) -> AppRes {
    let IoRes.Ok(n) = do_io(mode)? else {
        IoRes.Timeout => { return AppRes.IoError("timedout") }
    }
    return AppRes.Ok("n=#{n}")
}

fn step(mode: i64) -> StepCode {
    if mode == 0 { return StepCode.Done }
    if mode == 1 { return StepCode.BadInput }
    return StepCode.Denied
}

fn run_step(mode: i64) -> TopCode {
    let StepCode.Done = step(mode)?
    return TopCode.Ready
}

fn arena_prop(x: i64) -> ResB {
    arena {
        let ResA.Ok(v) = keep make_a(x)?
        return ResB.Ok(keep "a=#{v}")
    }
    return ResB.Err("unreachable")
}

fn fmt_b(r: ResB) -> text {
    match r {
        ResB.Ok(s) => { return "ok:#{s}" }
        ResB.Err(e) => { return "err:#{e}" }
    }
}

fn fmt_app(r: AppRes) -> text {
    match r {
        AppRes.Ok(s) => { return "ok:#{s}" }
        AppRes.NotFound => { return "nf" }
        AppRes.IoError(e) => { return "io:#{e}" }
    }
}

fn fmt_top(c: TopCode) -> text {
    match c {
        TopCode.Ready => { return "ready" }
        TopCode.BadInput => { return "bad" }
        TopCode.Denied => { return "denied" }
    }
}

fn apply_map(f: Mapper, x: i64) -> ResB {
    return f(x)
}

impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let mut s1: text = ""
    match same_enum(3) {
        ResA.Ok(v) => { s1 = "#{v}" }
        ResA.Err(e) => { s1 = e }
    }
    let mut s2: text = ""
    match same_enum(-1) {
        ResA.Ok(v) => { s2 = "#{v}" }
        ResA.Err(e) => { s2 = e }
    }
    let c1: text = fmt_b(cross_enum(5))
    let c2: text = fmt_b(cross_enum(0))
    let c3: text = fmt_b(cross_enum(-2))
    let io0: text = fmt_app(handle_io(0))
    let io1: text = fmt_app(handle_io(1))
    let io2: text = fmt_app(handle_io(2))
    let io3: text = fmt_app(handle_io(3))
    let t0: text = fmt_top(run_step(0))
    let t1: text = fmt_top(run_step(1))
    let t2: text = fmt_top(run_step(2))
    let ar1: text = fmt_b(arena_prop(4))
    let ar2: text = fmt_b(arena_prop(-1))
    let an: text = fmt_b(apply_map(fn(x: i64) -> ResB {
        let ResA.Ok(v) = make_a(x)?
        return ResB.Ok("an=#{v}")
    }, -5))
    cli->#println("#{s1}|#{s2}|#{c1}|#{c2}|#{c3}|#{io0},#{io1},#{io2},#{io3}|#{t0},#{t1},#{t2}|#{ar1},#{ar2}|#{an}")
    return 0
}
EOF
lp_out="$("$BATT" run "$WORK/let_prop")"
assert_eq "let propagate (?, ? else, cross-enum, unit Ok, int enum, arena/keep, anon fn)" "$lp_out" "7|neg|ok:v=10|err:zero|err:neg|ok:n=42,nf,io:disk,io:timedout|ready,bad,denied|ok:a=8,err:neg|err:neg"

check_parse_err "let_prop_block_else" ".p.bt" 'platform sys
enum A { Ok(i64), Err(text) }
fn f(a: A) -> A {
    let A.Ok(x) = a? else { return A.Err("x") }
    return A.Ok(x)
}' "let ... = expr? else requires match arms"

check_err "let_prop_non_enum_ret" 'platform sys
enum A { Ok(i64), Err(text) }
fn f(a: A) -> i64 {
    let A.Ok(x) = a?
    return x
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "cannot use '?' in a function that does not return an enum"

check_err "let_prop_missing_variant" 'platform sys
enum A { Ok(i64), NotFound, Timeout }
enum B { Ok(text), NotFound }
fn f(a: A) -> B {
    let A.Ok(x) = a?
    return B.Ok("#{x}")
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "cannot propagate variant 'A.Timeout' to return type 'B'"

check_err "let_prop_payload_mismatch" 'platform sys
enum A { Ok(i64), Err(i64) }
enum B { Ok(text), Err(text) }
fn f(a: A) -> B {
    let A.Ok(x) = a?
    return B.Ok("#{x}")
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "payload type mismatch"

check_err "let_prop_unreachable" 'platform sys
enum A { Ok(i64), Err(text) }
fn f(a: A) -> A {
    let A.Ok(x) = a? else {
        A.Err(e) => { return A.Err(e) }
    }
    return A.Ok(x)
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "unreachable '?' in let ..."

check_err "let_prop_wildcard" 'platform sys
enum A { Ok(i64), NotFound, Timeout }
fn f(a: A) -> A {
    let A.Ok(x) = a? else {
        _ => { return A.NotFound }
    }
    return A.Ok(x)
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "cannot use wildcard '_' in let ... = expr? else"

make_sys_pkg "$WORK/let_prop_reg" "main.p.bt"
cat > "$WORK/let_prop_reg/main.p.bt" <<'EOF'
platform sys

enum MutSliceRes {
    Ok(i64),
    Err(mut u8[]),
}

enum RoSliceRes {
    Ok(text),
    Err(u8[]),
}

fn make_mut_err() -> MutSliceRes {
    let buf: mut u8[] = new [65, 66]
    return MutSliceRes.Err(#buf)
}

fn prop_mut_to_ro() -> RoSliceRes {
    let MutSliceRes.Ok(x) = make_mut_err()?
    return RoSliceRes.Ok("#{x}")
}

enum LoopRes {
    Ok(i64),
    Skip,
    Err(text),
}

fn loop_step(i: i64) -> LoopRes {
    if i == 0 { return LoopRes.Ok(10) }
    if i == 1 { return LoopRes.Skip }
    return LoopRes.Err("boom")
}

fn run_loop() -> LoopRes {
    let mut sum: i64 = 0
    for i in 0..<3 {
        let LoopRes.Ok(v) = loop_step(i)? else {
            LoopRes.Skip => { break }
        }
        sum = sum + v
    }
    return LoopRes.Ok(sum)
}

fn run_match_loop() -> i64 {
    let mut sum: i64 = 0
    for i in 0..<3 {
        match loop_step(i) {
            LoopRes.Ok(v) => { sum = sum + v }
            LoopRes.Skip => { break }
            _ => { sum = sum + 100 }
        }
    }
    return sum
}

impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let mut s1: text = ""
    match prop_mut_to_ro() {
        RoSliceRes.Ok(s) => { s1 = s }
        RoSliceRes.Err(bs) => { s1 = "len=#{bs.len()},b0=#{bs[0]}" }
    }
    let mut s2: text = ""
    match run_loop() {
        LoopRes.Ok(v) => { s2 = "ok:#{v}" }
        LoopRes.Skip => { s2 = "skip" }
        LoopRes.Err(e) => { s2 = "err:#{e}" }
    }
    let msum: i64 = run_match_loop()
    cli->#println("#{s1}|#{s2}|m=#{msum}")
    return 0
}
EOF
lpr_out="$("$BATT" run "$WORK/let_prop_reg")"
assert_eq "let propagate regression (mut slice->ro slice, loop break in ? else & match)" "$lpr_out" "len=2,b0=65|ok:10|m=10"

# ensures evaluated on ? early return
make_sys_pkg "$WORK/let_prop_ens" "main.p.bt"
cat > "$WORK/let_prop_ens/main.p.bt" <<'EOF'
platform sys

enum R {
    Ok(i64),
    Err(i64),
}

fn is_ok(r: R) -> bool {
    match r {
        R.Ok(_) => { return true }
        R.Err(_) => { return false }
    }
}

fn f() -> R
    ensures is_ok(result)
{
    let R.Ok(x) = R.Err(1)?
    return R.Ok(x)
}

impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let _ = f()
    return 0
}
EOF
"$BATT" build -o "$WORK/let_prop_ens_bin" "$WORK/let_prop_ens"
set +e
lpe_out="$("$WORK/let_prop_ens_bin" 2>&1)"
lpe_rc=$?
set -e
if [ "$lpe_rc" -ne 0 ]; then
    assert_contains "let propagate checks ensures on early return" "$lpe_out" "ensures failed"
else
    fail "let propagate checks ensures on early return" "expected non-zero exit"
fi

# refined payload checked on cross-enum ? propagation
make_sys_pkg "$WORK/let_prop_ref" "main.p.bt"
cat > "$WORK/let_prop_ref/main.p.bt" <<'EOF'
platform sys

type Pos = i64 where self > 0

enum A {
    Ok(i64),
    Err(i64),
}

enum B {
    Ok(i64),
    Err(Pos),
}

fn f() -> B {
    let A.Ok(x) = A.Err(-5)?
    return B.Ok(x)
}

impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let _ = f()
    return 0
}
EOF
"$BATT" build -o "$WORK/let_prop_ref_bin" "$WORK/let_prop_ref"
set +e
lpref_out="$("$WORK/let_prop_ref_bin" 2>&1)"
lpref_rc=$?
set -e
if [ "$lpref_rc" -ne 0 ]; then
    assert_contains "let propagate checks refined payload on cross-enum" "$lpref_out" "refinement failed"
else
    fail "let propagate checks refined payload on cross-enum" "expected non-zero exit"
fi

# external sealed return enum rejected for ? propagation
make_sys_pkg "$WORK/let_prop_sealed" "main.p.bt"
cat > "$WORK/let_prop_sealed/sec.h.bt" <<'EOF'
sealed enum SRes {
    Ok(i64),
    Err(text),
}
fn make_ok(x: i64) -> SRes
EOF
cat > "$WORK/let_prop_sealed/sec.bt" <<'EOF'
impl fn make_ok(x: i64) -> SRes { return SRes.Ok(x) }
EOF
cat > "$WORK/let_prop_sealed/main.p.bt" <<'EOF'
platform sys
use sec

enum A { Ok(i64), Err(text) }

fn f(a: A) -> sec.SRes {
    let A.Ok(x) = a?
    return sec.make_ok(x)
}

impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }
EOF
set +e
lps_out="$("$BATT" check "$WORK/let_prop_sealed" 2>&1)"
lps_rc=$?
set -e
if [ "$lps_rc" -ne 0 ]; then
    assert_contains "check-err:let_prop_sealed_ret" "$lps_out" "cannot construct opaque or sealed enum 'SRes'"
else
    fail "check-err:let_prop_sealed_ret" "expected non-zero exit"
fi

check_err "let_prop_int_to_tagged" 'platform sys
enum I { Ok = 0, Err = 1 }
enum T { Ok(i64), Err }
fn f(x: I) -> T {
    let I.Ok = x?
    return T.Ok(0)
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "cannot propagate 'I' to return type 'T'"

check_err "let_prop_single_variant" 'platform sys
enum Only { One }
fn f(x: Only) -> Only {
    let Only.One = x?
    return Only.One
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "unreachable '?' in let ..."

check_err "let_prop_arena_escape" 'platform sys
enum A { Ok(i64), Err(text) }
fn mk(n: i64) -> A { return A.Err("e=#{n}") }
fn f(n: i64) -> A {
    arena {
        let A.Ok(x) = mk(n)?
        return A.Ok(x)
    }
    return A.Ok(0)
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "cannot propagate arena-local value without 'keep'"

# Unit test runner (batt test: test / smoke / assert, white-box & black-box)
util_t_out="$("$BATT" test "$ROOT/modules/util")"
assert_contains "batt test modules/util" "$util_t_out" "Summary: 11 passed, 0 failed"
bl_t_out="$("$BATT" test "$ROOT/modules/batt_lang")"
assert_contains "batt test modules/batt_lang" "$bl_t_out" "Summary: 3 passed, 0 failed"
loc_t_out="$("$BATT" test "$ROOT/examples/loc")"
assert_contains "batt test examples/loc" "$loc_t_out" "Summary: 3 passed, 0 failed"

# Package with no test files exits 0 cleanly
empty_t_out="$("$BATT" test "$ROOT/examples/hello")"
assert_contains "batt test package with no test files" "$empty_t_out" "0 passed, 0 failed (no test files found)"

# Process isolation + failure reporting (test fail + smoke contract fail + subsequent test pass) + tests/ subdir
mkdir -p "$WORK/ut_iso/tests"
cat > "$WORK/ut_iso/batt.toml" <<'EOF'
[package]
name = "ut_iso"
version = "0.1.0"
kind = "lib"
EOF
cat > "$WORK/ut_iso/math.h.bt" <<'EOF'
fn div_pos(a: i64, b: i64) -> i64
    requires b > 0
EOF
cat > "$WORK/ut_iso/math.bt" <<'EOF'
impl fn div_pos(a: i64, b: i64) -> i64
    requires b > 0
{
    return a / b
}
EOF
cat > "$WORK/ut_iso/tests/iso.test.bt" <<'EOF'
use math

test "failing assert with message" {
    assert math.div_pos(10, 2) == 99, "wrong quotient"
}

smoke "failing smoke on requires violation" {
    let _ = math.div_pos(10, 0)
}

test "passing test after failures" {
    assert math.div_pos(10, 2) == 5
}
EOF
set +e
iso_out="$("$BATT" test "$WORK/ut_iso" 2>&1)"
iso_rc=$?
set -e
if [ "$iso_rc" -ne 0 ]; then
    assert_contains "batt test failure isolation summary" "$iso_out" "Summary: 1 passed, 2 failed"
    assert_contains "batt test failure message printed" "$iso_out" "assertion failed: wrong quotient"
    assert_contains "batt test smoke contract violation caught" "$iso_out" "FAIL [smoke] failing smoke on requires violation"
else
    fail "batt test failure isolation" "expected non-zero exit"
fi

# Compile-time checks for test / smoke / assert
check_test_err() {
    local name="$1" src="$2" want="$3"
    local d="$WORK/ut_err_${name}"
    mkdir -p "$d"
    cat > "$d/batt.toml" <<'EOF'
[package]
name = "ut_err"
version = "0.1.0"
kind = "lib"
EOF
    printf '%s\n' "$src" > "$d/case.test.bt"
    set +e
    local out
    out="$("$BATT" test "$d" 2>&1)"
    local rc=$?
    set -e
    if [ "$rc" -ne 0 ]; then
        assert_contains "test-err:${name}" "$out" "$want"
    else
        fail "test-err:${name}" "expected failure containing '${want}', got exit 0"
    fi
}

check_test_err "test_no_assert" 'test "empty" {
    let x: i64 = 1 + 1
    let _ = x
}' "must contain at least one assert"

check_test_err "smoke_direct_assert" 'smoke "bad smoke" {
    assert 1 == 1
}' "cannot contain assert"

check_test_err "smoke_transitive_assert" 'fn inner(x: i64) {
    assert x > 0
}
fn outer(x: i64) {
    inner(x)
}
smoke "transitive smoke" {
    outer(1)
}' "cannot contain assert"

check_test_err "smoke_fn_value_assert" 'fnshape Act()
fn boom() {
    assert false, "assert via fn value"
}
smoke "fn value smoke" {
    let f: Act = boom
    f()
}' "cannot contain assert"

# test calling assert helper via fn value must pass
mkdir -p "$WORK/ut_fnval"
cat > "$WORK/ut_fnval/batt.toml" <<'EOF'
[package]
name = "ut_fnval"
version = "0.1.0"
kind = "lib"
EOF
cat > "$WORK/ut_fnval/fnval.test.bt" <<'EOF'
fnshape Check(x: i64)

fn check_pos(x: i64) {
    assert x > 0
}

fn run_check(c: Check, x: i64) {
    c(x)
}

test "assert via fn value" {
    run_check(check_pos, 5)
}
EOF
fnval_t_out="$("$BATT" test "$WORK/ut_fnval")"
assert_contains "batt test assert via fn value" "$fnval_t_out" "Summary: 1 passed, 0 failed"

# batt test rejects --no-contracts and --unchecked
set +e
nc_t_out="$("$BATT" test --no-contracts "$WORK/ut_fnval" 2>&1)"
nc_t_rc=$?
uc_t_out="$("$BATT" test --unchecked "$WORK/ut_fnval" 2>&1)"
uc_t_rc=$?
set -e
if [ "$nc_t_rc" -ne 0 ]; then
    assert_contains "batt test rejects --no-contracts" "$nc_t_out" "not supported by 'batt test'"
else
    fail "batt test rejects --no-contracts" "expected non-zero exit"
fi
if [ "$uc_t_rc" -ne 0 ]; then
    assert_contains "batt test rejects --unchecked" "$uc_t_out" "not supported by 'batt test'"
else
    fail "batt test rejects --unchecked" "expected non-zero exit"
fi

check_test_err "assert_true_redundant" 'test "redundant" {
    assert true
}' "assert true is redundant"

check_test_err "assert_non_bool" 'test "non bool" {
    assert 42
}' "assert condition must be bool"

check_test_err "assert_non_text_msg" 'test "non text msg" {
    assert 1 == 1, 123
}' "assert message must be text"

check_parse_err "test_outside_test_bt" ".bt" 'test "bad" {
    assert 1 == 1
}' "'test' and 'smoke' declarations are only allowed in '.test.bt' files"

check_err "assert_outside_test_bt" 'platform sys
fn f() {
    assert 1 == 1
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 { return 0 }' "assert statement is only allowed in '.test.bt' files"

set +e
wait "$SEC6_PID"
sec6_rc=$?
set -e
SEC6_PID=""
cat "$WORK/sec6.log"
if [ -f "$WORK/sec6.res" ]; then
    read -r s6_pass s6_fail < "$WORK/sec6.res"
    PASS=$((PASS + s6_pass))
    FAIL=$((FAIL + s6_fail))
elif [ "$sec6_rc" -ne 0 ]; then
    fail "section 6 aborted unexpectedly (exit $sec6_rc)"
fi

echo ""
echo "Summary: $PASS passed, $FAIL failed"
if [ "$FAIL" -ne 0 ]; then
    exit 1
fi
