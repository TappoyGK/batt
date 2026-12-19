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

echo "=== 2. Parser (all repo files) ==="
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

echo "=== 4. Type Checker (packages) ==="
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

# embed filesystem error cases: missing file, invalid UTF-8 as text
check_err "embed_missing" 'platform sys
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let s: text = embed "assets/nope.txt" as text
    return s.len()
}' "embedded file not found"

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

# Platform module (.ph.bt + .p.bt/ with mixed .p.bt and pure .bt) + conflicting header check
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

# opaque C header isolation (emit check)
make_sys_pkg "$WORK/opaque_emit_pkg" "main.p.bt"
cat > "$WORK/opaque_emit_pkg/box.h.bt" <<'EOF'
opaque struct Counter
opaque enum Code
fn make_counter(init: i64) -> mut Counter*
fn make_code(ok: bool) -> mut Code*
EOF
cat > "$WORK/opaque_emit_pkg/box.bt" <<'EOF'
impl struct Counter { cur: i64 }
impl enum Code { Ok = 0, Err = 1 }
impl fn make_counter(init: i64) -> mut Counter* { return new Counter { cur: init } }
impl fn make_code(ok: bool) -> mut Code* {
    if ok { return new Code.Ok }
    return new Code.Err
}
EOF
cat > "$WORK/opaque_emit_pkg/main.p.bt" <<'EOF'
platform sys
use box
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let _ = box.make_counter(1)
    let _ = box.make_code(true)
    return 0
}
EOF
"$BATT" emit -o "$WORK/opaque_emit" "$WORK/opaque_emit_pkg"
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

# Effectful fnshape (named + anonymous) + fn value requires contract trap (module + local)
make_sys_pkg "$WORK/fnshape_eff" "main.p.bt"
cat > "$WORK/fnshape_eff/main.p.bt" <<'EOF'
platform sys
fnshape LogFn(cli: mut cli.Cli*; msg: text)
fn log_prefix(cli: mut cli.Cli*; s: text) { cli->#print("log:#{s} ") }
impl fn app_main(cli: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let lf: LogFn = log_prefix
    lf(#cli; "ok")
    let lf2: LogFn = fn(c: mut cli.Cli*; m: text) { c->#println("anon:#{m}") }
    lf2(#cli; "hi")
    return 0
}
EOF
fsh_out="$("$BATT" run "$WORK/fnshape_eff")"
assert_eq "effectful fnshape (named + anon)" "$fsh_out" "log:ok anon:hi"

make_sys_pkg "$WORK/fnshape_contract_fail" "main.p.bt"
cp "$ROOT/tests/lang/mathmod.h.bt" "$ROOT/tests/lang/mathmod.bt" "$WORK/fnshape_contract_fail/"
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

make_sys_pkg "$WORK/fnshape_local_cfail" "main.p.bt"
cat > "$WORK/fnshape_local_cfail/main.p.bt" <<'EOF'
platform sys
fnshape BinOp(a: i64, b: i64) -> i64
fn local_checked_sub(a: i64, b: i64) -> i64
    requires a >= b
{
    return a - b
}
impl fn app_main(_: mut cli.Cli*, _: mut fs.Fs*, _: mut proc.Proc*, _: mut env.Env*;) -> i64 {
    let f: BinOp = local_checked_sub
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

# Unit test runner (batt test: test / smoke / assert, white-box & black-box)
lang_t_out="$("$BATT" test "$ROOT/tests/lang")"
assert_contains "batt test tests/lang" "$lang_t_out" "Summary: 18 passed, 0 failed"
util_t_out="$("$BATT" test "$ROOT/modules/util")"
assert_contains "batt test modules/util" "$util_t_out" "Summary: 11 passed, 0 failed"
bl_t_out="$("$BATT" test "$ROOT/modules/batt_lang")"
assert_contains "batt test modules/batt_lang" "$bl_t_out" "Summary: 13 passed, 0 failed"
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

# batt test rejects --no-contracts and --unchecked
set +e
nc_t_out="$("$BATT" test --no-contracts "$WORK/ut_iso" 2>&1)"
nc_t_rc=$?
uc_t_out="$("$BATT" test --unchecked "$WORK/ut_iso" 2>&1)"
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
