#!/usr/bin/env sh
set -eu

CC_BIN="${CC:-gcc}"
OUT_DIR="output"
BIN="./hlvm_moar6"
SOURCES="main.c src_frontend.c frontend/ast/ast.c frontend/generated/parser.tab.c frontend/generated/lex.yy.c"
CFLAGS="-std=c11 -O2 -Wall -Wextra -pedantic"

if [ "${OS:-}" = "Windows_NT" ]; then
    CFLAGS="$CFLAGS -DYY_NO_UNISTD_H"
else
    CFLAGS="$CFLAGS -D_POSIX_C_SOURCE=200809L -D_DEFAULT_SOURCE"
fi

mkdir -p "$OUT_DIR"
"$CC_BIN" $CFLAGS $SOURCES -o "$BIN"

"$BIN" build-run samples/demo_main.hlir "$OUT_DIR/demo_main.m6bc" --json "$OUT_DIR/demo_main.json" >"$OUT_DIR/demo_main.out"
grep -q "^25$" "$OUT_DIR/demo_main.out"
grep -q "^24$" "$OUT_DIR/demo_main.out"
grep -q "^program_return=24$" "$OUT_DIR/demo_main.out"
"$BIN" dump "$OUT_DIR/demo_main.m6bc" >"$OUT_DIR/demo_main.dump"
grep -q "^magic: M6BC$" "$OUT_DIR/demo_main.dump"
grep -q "^entry: fn\\[1\\]$" "$OUT_DIR/demo_main.dump"
grep -q "^fn\\[1\\] main$" "$OUT_DIR/demo_main.dump"

"$BIN" build-run samples/loop_sum.hlir "$OUT_DIR/loop_sum.m6bc" --json "$OUT_DIR/loop_sum.json" >"$OUT_DIR/loop_sum.out"
grep -q "^15$" "$OUT_DIR/loop_sum.out"
grep -q "^program_return=15$" "$OUT_DIR/loop_sum.out"
"$BIN" dump "$OUT_DIR/loop_sum.m6bc" >"$OUT_DIR/loop_sum.dump"
grep -q "^magic: M6BC$" "$OUT_DIR/loop_sum.dump"
grep -q "^functions: " "$OUT_DIR/loop_sum.dump"

printf '+\n5\n*\n3\n0\n' | "$BIN" build-run samples/calculator.src "$OUT_DIR/calculator.m6bc" --json "$OUT_DIR/calculator.json" >"$OUT_DIR/calculator.out"
grep -q "^Lowered 'samples/calculator.src' -> 'output/calculator.lowered.hlir'$" "$OUT_DIR/calculator.out"
grep -q "^Built 'output/calculator.lowered.hlir' -> 'output/calculator.m6bc' (2 functions)$" "$OUT_DIR/calculator.out"
grep -q "Done. Final result: 15" "$OUT_DIR/calculator.out"
grep -q "^program_return=15$" "$OUT_DIR/calculator.out"

"$BIN" emit-nqp samples/calculator.src "$OUT_DIR/calculator.nqp" --json "$OUT_DIR/calculator_nqp.json"
grep -q "^#!nqp$" "$OUT_DIR/calculator.nqp"
grep -q "setting=NULL" "$OUT_DIR/calculator.nqp"
grep -q "^sub fn_1() {$" "$OUT_DIR/calculator.nqp"

if command -v nqp >/dev/null 2>&1 && command -v moar >/dev/null 2>&1; then
    nqp --setting=NULL --no-regex-lib --target=mbc --output="$OUT_DIR/calculator.moarvm" "$OUT_DIR/calculator.nqp"
    printf '+\n5\n*\n3\n0\n' | moar "$OUT_DIR/calculator.moarvm" >"$OUT_DIR/calculator.moar.out"
    grep -q "Done. Final result: 15" "$OUT_DIR/calculator.moar.out"
fi

echo "task1_v6 tests: OK"
