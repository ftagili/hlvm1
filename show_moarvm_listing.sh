#!/usr/bin/env sh
set -eu

OUT_DIR="output"
SRC_PATH="samples/calculator.src"
HLIR_OUT="$OUT_DIR/calculator.lowered.hlir"
NQP_OUT="$OUT_DIR/calculator.nqp"
MOARVM_OUT="$OUT_DIR/calculator.moarvm"
LISTING_OUT="$OUT_DIR/calculator.moarvm.listing.txt"

if [ ! -f "$NQP_OUT" ] || [ ! -f "$MOARVM_OUT" ]; then
    sh ./build_moarvm_calculator.sh
fi

mkdir -p "$OUT_DIR"

{
    printf 'HLVM task 1 variant 6: safe MoarVM listing\n'
    printf '==========================================\n\n'
    printf 'This listing is safe for s390x builds where `moar --dump` crashes.\n'
    printf 'The runnable bytecode is: %s\n\n' "$MOARVM_OUT"

    printf '=== Source program: %s ===\n\n' "$SRC_PATH"
    sed -n '1,$p' "$SRC_PATH"
    printf '\n\n'

    printf '=== Lowered HLIR: %s ===\n\n' "$HLIR_OUT"
    sed -n '1,$p' "$HLIR_OUT"
    printf '\n\n'

    printf '=== Generated NQP backend source: %s ===\n\n' "$NQP_OUT"
    sed -n '1,$p' "$NQP_OUT"
    printf '\n\n'

    printf '=== MoarVM bytecode file info: %s ===\n\n' "$MOARVM_OUT"
    ls -l "$MOARVM_OUT"
    printf '\nFirst 64 bytes of bytecode:\n'
    od -Ax -tx1z -N 64 "$MOARVM_OUT"
} > "$LISTING_OUT"

printf 'Safe listing written to:\n'
printf '  %s\n\n' "$LISTING_OUT"
printf 'Open it with:\n'
printf '  less %s\n' "$LISTING_OUT"
