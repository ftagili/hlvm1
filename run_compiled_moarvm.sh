#!/usr/bin/env sh
set -eu

MOAR_BIN="${MOAR:-moar}"
BYTECODE_PATH="${1:-output/calculator.moarvm}"
SCRIPT_DIR="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"
NQP_STAGE0_DIR="${NQP_STAGE0_DIR:-}"
NQP_EXECNAME="${NQP_EXECNAME:-}"

if [ ! -f "$BYTECODE_PATH" ]; then
    echo "bytecode file not found: $BYTECODE_PATH" >&2
    exit 1
fi

if [ $# -gt 0 ]; then
    shift
fi

if [ -z "$NQP_EXECNAME" ] && command -v nqp >/dev/null 2>&1; then
    NQP_EXECNAME="$(command -v nqp)"
fi

if [ -z "$NQP_STAGE0_DIR" ]; then
    for cand in \
        "$SCRIPT_DIR/../_vendor/nqp/src/vm/moar/stage0" \
        "$SCRIPT_DIR/_vendor/nqp/src/vm/moar/stage0" \
        "/usr/share/nqp/lib" \
        "/usr/lib/nqp/lib"
    do
        if [ -f "$cand/nqp.moarvm" ]; then
            NQP_STAGE0_DIR="$cand"
            break
        fi
    done
fi

if [ -n "$NQP_STAGE0_DIR" ] && [ -f "$NQP_STAGE0_DIR/nqp.moarvm" ]; then
    if [ -z "$NQP_EXECNAME" ]; then
        NQP_EXECNAME="nqp"
    fi
    exec "$MOAR_BIN" --execname="$NQP_EXECNAME" --libpath="$NQP_STAGE0_DIR" \
        "$BYTECODE_PATH" "$@"
fi

exec "$MOAR_BIN" "$BYTECODE_PATH" "$@"
