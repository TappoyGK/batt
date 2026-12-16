#!/usr/bin/env bash
set -euo pipefail

BATT="${1:-tmp/batt}"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
WORK="$(mktemp -d "${TMPDIR:-/tmp}/batt_tests_XXXXXX")"
trap 'rm -rf "$WORK"' EXIT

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
    if printf '%s' "$got" | grep -qF "$sub"; then
        pass "$name"
    else
        fail "$name" "output [$got] does not contain [$sub]"
    fi
}

echo "=== 1. CLI & TOML ==="
ver="$("$BATT" version)"
assert_contains "version" "$ver" "batt 0.2."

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
done < <(find "$ROOT/compiler" "$ROOT/examples" "$ROOT/platforms" -type f \( -name '*.bt' -o -name '*.bh' -o -name '*.bp' \) | sort)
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
check_parse_err "backslash_str" ".bt" 'fn f() -> text { return "a\\nb" }\n' "backslash is not allowed"
check_parse_err "standalone_cr" ".bt" 'fn f() {}\r' "standalone CR"
check_parse_err "unterminated_str" ".bt" 'fn f() -> text { return "abc\n}\n' "unterminated string"
check_parse_err "mut_no_ref" ".bt" 'fn f(x: mut i64) {}\n' "'mut' type requires pointer"
check_parse_err "bad_bp" ".bp" 'let x = 1\n' "expected platform declaration"

echo "=== 3. Manifest & Module Loader ==="
load_out="$("$BATT" load -P "$ROOT/platforms" "$ROOT/compiler/main.bt")"
assert_contains "load compiler" "$load_out" "platform sys (0.1.0): 11 modules"
assert_contains "load compiler codegen" "$load_out" "  codegen (5 files)"

loc_load_out="$(BATT_PLATFORM_PATH="$ROOT/examples" "$BATT" load "$ROOT/examples/loc/loc.bt")"
assert_contains "load loc via env" "$loc_load_out" "platform loc (0.1.0): 2 modules"

mkdir -p "$WORK/cyc"
printf 'use b\nfn fa() -> i64\n' > "$WORK/cyc/a.bh"
printf 'fn fa() -> i64 { return 1 }\n' > "$WORK/cyc/a.bt"
printf 'use a\nfn fb() -> i64\n' > "$WORK/cyc/b.bh"
printf 'fn fb() -> i64 { return 2 }\n' > "$WORK/cyc/b.bt"
printf 'platform sys\nuse a\nfn app_main(_: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 { return 0 }\n' > "$WORK/cyc/main.bt"
set +e
cyc_out="$("$BATT" load -P "$ROOT/platforms" "$WORK/cyc/main.bt" 2>&1)"
cyc_rc=$?
set -e
if [ "$cyc_rc" -ne 0 ]; then
    assert_contains "load cyclic error" "$cyc_out" "cyclic module dependency"
else
    fail "load cyclic error" "expected error"
fi

echo "=== 4. Type Checker & Static Safety ==="
"$BATT" check -P "$ROOT/platforms" "$ROOT/compiler/main.bt" && pass "check compiler"
"$BATT" check -P "$ROOT/examples" "$ROOT/examples/hello/hello.bt" && pass "check hello"
"$BATT" check -P "$ROOT/examples" "$ROOT/examples/loc/loc.bt" && pass "check loc"

check_err() {
    local name="$1" src="$2" want="$3"
    local f="$WORK/c_${name}.bt"
    printf '%s\n' "$src" > "$f"
    set +e
    local out
    out="$("$BATT" check -P "$ROOT/platforms" "$f" 2>&1)"
    local rc=$?
    set -e
    if [ "$rc" -ne 0 ]; then
        assert_contains "check-err:$name" "$out" "$want"
    else
        fail "check-err:$name" "expected error"
    fi
}
check_err "type_mismatch" 'platform sys
fn app_main(_: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 {
    let x: i64 = true
    return x
}' "type mismatch"
check_err "non_exhaustive" 'platform sys
enum E { A, B }
fn app_main(_: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 {
    let e: E = E.A
    match e {
        E.A => { return 0 }
    }
    return 1
}' "non-exhaustive match"
check_err "unused_effect" 'platform sys
fn app_main(cli: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 { return 0 }' "unused effect parameter"
check_err "missing_hash" 'platform sys
fn app_main(cli: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 {
    cli->println("hi")
    return 0
}' "requires '#'"
check_err "arena_escape_assign" 'platform sys
fn app_main(_: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 {
    let mut p: i64* = new 1
    arena { p = new 2 }
    return *p
}' "without 'keep'"
check_err "arena_escape_arg" 'platform sys
struct Box { p: i64* }
fn set(b: mut Box*, v: i64) { b->p = new v }
fn app_main(_: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 {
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
fn app_main(_: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 { return 0 }' "containing mutable references through read-only reference"
check_err "value_cycle" 'platform sys
struct A { b: B }
struct B { a: A }
fn app_main(_: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 { return 0 }' "cyclic value type"
check_err "effect_in_contract" 'platform sys
fn f(cli: mut Cli*;) -> i64
    requires cli->arg_count() >= 0
{ return cli->arg_count() }
fn app_main(_: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 { return 0 }' "effect operation cannot be called inside a contract"

echo "=== 5. Examples & Runtime Checks ==="
hello_out="$("$BATT" run -P "$ROOT/examples" "$ROOT/examples/hello/hello.bt")"
assert_eq "run hello" "$hello_out" "Hello, world!"

loc_out="$("$BATT" run -P "$ROOT/examples" "$ROOT/examples/loc/loc.bt" -- "$ROOT/examples/hello")"
assert_contains "run loc" "$loc_out" "Total"

cat > "$WORK/rtcheck.bt" <<'EOF'
platform sys
fn positive(n: i64) -> i64
    requires n > 0
{
    return n
}
fn app_main(cli: mut Cli*, _: mut Fs*, _: mut Proc*, _: mut Env*;) -> i64 {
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
rt1="$("$BATT" run -P "$ROOT/platforms" "$WORK/rtcheck.bt" 2>&1)"
rc1=$?
set -e
if [ "$rc1" -ne 0 ]; then
    assert_contains "runtime default requires" "$rt1" "requires failed"
else
    fail "runtime default requires" "expected failure"
fi

"$BATT" run --no-contracts -P "$ROOT/platforms" "$WORK/rtcheck.bt" && pass "runtime --no-contracts skips requires"

set +e
rt2="$("$BATT" run --no-contracts -P "$ROOT/platforms" "$WORK/rtcheck.bt" -- oob 2>&1)"
rc2=$?
set -e
if [ "$rc2" -ne 0 ]; then
    assert_contains "runtime --no-contracts keeps bounds" "$rt2" "slice index out of bounds"
else
    fail "runtime --no-contracts keeps bounds" "expected failure"
fi

set +e
rt3="$("$BATT" run --no-contracts -P "$ROOT/platforms" "$WORK/rtcheck.bt" -- div0 2>&1)"
rc3=$?
set -e
if [ "$rc3" -ne 0 ]; then
    assert_contains "runtime --no-contracts keeps div0" "$rt3" "division by zero"
else
    fail "runtime --no-contracts keeps div0" "expected failure"
fi

# Verify --unchecked build of compiler itself works (regression check for ProcOutput stdout/stderr macro collision)
"$BATT" build --unchecked -P "$ROOT/platforms" -o "$WORK/batt_unchecked" "$ROOT/compiler/main.bt" && pass "build compiler --unchecked"
uc_ver="$("$WORK/batt_unchecked" version)"
assert_contains "run compiler --unchecked" "$uc_ver" "batt 0.2."

echo "=== 6. 3-Stage Self-Host Fixed Point ==="
"$BATT" build -P "$ROOT/platforms" -o "$WORK/s2" "$ROOT/compiler/main.bt"
"$WORK/s2" build -P "$ROOT/platforms" -o "$WORK/s3" "$ROOT/compiler/main.bt"
"$BATT" emit "$ROOT/platforms/sys/sys.bp" > "$WORK/s1.h"
"$WORK/s2" emit "$ROOT/platforms/sys/sys.bp" > "$WORK/s2.h"
"$WORK/s3" emit "$ROOT/platforms/sys/sys.bp" > "$WORK/s3.h"
"$BATT" emit -P "$ROOT/platforms" "$ROOT/compiler/main.bt" > "$WORK/s1.c"
"$WORK/s2" emit -P "$ROOT/platforms" "$ROOT/compiler/main.bt" > "$WORK/s2.c"
"$WORK/s3" emit -P "$ROOT/platforms" "$ROOT/compiler/main.bt" > "$WORK/s3.c"
diff -u "$WORK/s1.h" "$WORK/s2.h" && diff -u "$WORK/s2.h" "$WORK/s3.h" && pass "selfhost header fixed point"
diff -u "$WORK/s1.c" "$WORK/s2.c" && diff -u "$WORK/s2.c" "$WORK/s3.c" && pass "selfhost source fixed point"

echo ""
echo "Summary: $PASS passed, $FAIL failed"
if [ "$FAIL" -ne 0 ]; then
    exit 1
fi
