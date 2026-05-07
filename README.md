# HLVM Task 1, variant 6 (MoarVM)

## What is implemented

`task1_v6` supports two entry formats:

- hand-written HLIR (`.hlir`)
- source files from the previous semester syntax model (`.src`)

For `.src` input the tool:

1. parses the source program with the reused frontend from semester 1,
2. lowers it to HLIR,
3. can serialize the program into local debug bytecode `.m6bc`,
4. can generate a low-level NQP program in `.nqp`,
5. that NQP program can then be compiled into real MoarVM bytecode `.moarvm`
   with `nqp --setting=NULL --no-regex-lib --target=mbc`.

Important:

- `.m6bc` is the internal educational format used by the local C runtime in this repository.
- `.nqp` is the generated low-level backend source for the MoarVM path.
- `.moarvm` is the target bytecode intended to be launched directly with `moar`.

Supported runtime features for the calculator-style demo:

- integer arithmetic: `+`, `-`, `*`, `/`, `%`
- comparisons: `==`, `!=`, `<`, `<=`, `>`, `>=`
- function calls with 0-2 arguments
- native calls: `puts`, `putchar`, `readint`, `readchar`, `printint`
- string literals via the bytecode string pool

## Build

```bash
make
```

## Quick checks

```bash
make demo
make loop
make calc
make calc-moar
```

## Run on s390x

```bash
chmod +x test_s390x.sh
./test_s390x.sh
```

## Manual usage

```bash
./hlvm_moar6 lower-src samples/calculator.src output/calculator.lowered.hlir
./hlvm_moar6 build samples/calculator.src output/calculator.m6bc --json output/calculator.json
./hlvm_moar6 run output/calculator.m6bc
./hlvm_moar6 dump output/calculator.m6bc
```

Real MoarVM flow for variant 6:

```bash
./hlvm_moar6 emit-nqp samples/calculator.src output/calculator.nqp --json output/calculator.json
nqp --setting=NULL --no-regex-lib --target=mbc --output=output/calculator.moarvm output/calculator.nqp
moar output/calculator.moarvm
```

Important:

- `output/calculator.moarvm` is the real MoarVM bytecode file;
- it is intended to run directly with `moar output/calculator.moarvm`;
- `run_compiled_moarvm.sh` is only a compatibility helper for machines that need
  an explicit NQP library path, and it still runs `output/calculator.moarvm` as
  the main bytecode file;
- if the machine already has NQP installed system-wide, `_vendor` is optional.

Fast non-interactive calculator check:

```bash
printf '+\n5\n*\n3\n0\n' | moar output/calculator.moarvm
```

Compatibility helper, if direct `moar` complains about library paths:

```bash
printf '+\n5\n*\n3\n0\n' | sh ./run_compiled_moarvm.sh output/calculator.moarvm
```

Bytecode inspection:

```bash
sh ./show_moarvm_listing.sh
less output/calculator.moarvm.listing.txt
```

Note: on some Debian/s390x MoarVM builds, `moar --dump output/calculator.moarvm`
crashes inside `libmoar.so` with `unknown type 0`. This does not affect running
the bytecode. Use `show_moarvm_listing.sh` as a stable readable listing: it
contains the semester-language source, lowered HLIR, generated NQP backend
source, and the bytecode header.

Helper scripts:

```bash
sh ./build_moarvm_calculator.sh
sh ./run_moarvm_calculator_demo.sh
sh ./show_moarvm_listing.sh
```

Classic local debug flow is still available:

```bash
./hlvm_moar6 build-run samples/demo_main.hlir output/demo_main.m6bc --json output/demo_main.json
./hlvm_moar6 build-run samples/loop_sum.hlir output/loop_sum.m6bc --json output/loop_sum.json
```

## Calculator sample

The main demonstration source is `samples/calculator.src`.

It shows the full chain expected by the methodical requirements:

- the input text is written on the semester-1 language,
- all used functions are present in the source program,
- the tool produces lowered HLIR and generated target source,
- the target source is generated in low-level NQP,
- the NQP source is compiled into real `.moarvm` bytecode for the MoarVM backend,
- the compiled bytecode is intended to be launched directly through `moar`.
