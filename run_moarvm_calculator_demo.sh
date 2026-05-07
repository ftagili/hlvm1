#!/usr/bin/env sh
set -eu

MOARVM_PATH="output/calculator.moarvm"

if [ ! -f "$MOARVM_PATH" ]; then
    sh ./build_moarvm_calculator.sh
fi

printf '+\n5\n*\n3\n0\n' | sh ./run_compiled_moarvm.sh "$MOARVM_PATH"
