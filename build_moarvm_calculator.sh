#!/usr/bin/env sh
set -eu

OUT_DIR="output"
BIN="./hlvm_moar6"
NQP_BIN="${NQP:-nqp}"
SRC_PATH="samples/calculator.src"
NQP_OUT="$OUT_DIR/calculator.nqp"
MOARVM_OUT="$OUT_DIR/calculator.moarvm"
JSON_OUT="$OUT_DIR/calculator.json"
LISTING_OUT="$OUT_DIR/calculator.moarvm.listing.txt"

mkdir -p "$OUT_DIR"
make
"$BIN" emit-nqp "$SRC_PATH" "$NQP_OUT" --json "$JSON_OUT"
"$NQP_BIN" --setting=NULL --no-regex-lib --target=mbc --output="$MOARVM_OUT" "$NQP_OUT"
sh ./show_moarvm_listing.sh >/dev/null

printf 'Generated files:\n'
printf '  %s\n' "$NQP_OUT"
printf '  %s\n' "$MOARVM_OUT"
printf '  %s\n' "$JSON_OUT"
printf '  %s\n' "$LISTING_OUT"
printf '\n'
printf 'Run MoarVM bytecode form:\n'
printf '  moar %s\n' "$MOARVM_OUT"
printf '\n'
printf 'Fast calculator check:\n'
printf "  printf '%s' | moar %s\n" '+\n5\n*\n3\n0\n' "$MOARVM_OUT"
printf '\n'
printf 'If direct moar on this machine needs an NQP library path, use helper:\n'
printf '  sh ./run_compiled_moarvm.sh %s\n' "$MOARVM_OUT"
printf '\n'
printf 'Explicit helper-equivalent form for Debian systems:\n'
printf '  moar --execname="$(command -v nqp)" --libpath=/usr/share/nqp/lib %s\n' "$MOARVM_OUT"
printf '\n'
printf 'Safe readable listing, if moar --dump crashes on s390x:\n'
printf '  less %s\n' "$LISTING_OUT"
