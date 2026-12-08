# z80-lift

Lifts Z80 and SM83 machine code to LLVM IR.

This makes it possible to recompile Z80 binaries for machines such as x86,
where they run 10 to 50 times faster than under z88dk-ticks. It is mainly
used to validate the [llvm-z80](https://github.com/llvm-z80/llvm-z80) runtime
library.

z80-lift turns each function into LLVM IR with an explicit model of the CPU.
For the runtime, that IR is then

- **tested**: JIT-compiled and checked against the function's contract.
- **proved**: checked against the contract for every input with
  [Alive2](https://github.com/AliveToolkit/alive2).

## Building

Alive2 needs Z3 4.8.5 or later and re2c.

```sh
git submodule update --init
cmake -G Ninja -B build
ninja -C build
```

The first build also builds LLVM and clang from the `llvm-z80` submodule. To
use an LLVM that is already built, with its clang, add
`-DLLVM_DIR=<llvm>/lib/cmake/llvm`.

## Usage

### z80-lift

It works on an ELF executable linked by llvm-z80's lld; functions are named
as in C. The CPU, Z80 or SM83, is read from the ELF header's `e_flags`.

```sh
# Print the lifted IR, optimized or as lifted
z80-lift prog.elf main
z80-lift --raw prog.elf main
```

### z80-test

It tests or proves runtime functions against contracts written as `;@`
comments in the runtime's assembly; see
[tester/docs/Contracts.md](tester/docs/Contracts.md). Given a file, it checks
the contracts in that file; given a directory, every contract in it. It
assembles the code for the Z80 unless given `--cpu=sm83`.

```sh
z80-test <llvm-z80>/compiler-rt/lib/builtins/z80
z80-test --cpu=sm83 <llvm-z80>/compiler-rt/lib/builtins/sm83 __divhi3 roundf

# Add contracts from a separate file
z80-test <llvm-z80>/compiler-rt/lib/builtins/z80 --contracts extra.contracts
```

It also proves rewrite rules, such as a compiler's peepholes, written in a
`.rules` file; see [tester/docs/Rules.md](tester/docs/Rules.md).

```sh
z80-test peepholes.rules
```

## License

Licensed under either Apache-2.0 ([LICENSE-APACHE](LICENSE-APACHE)) or MIT
([LICENSE-MIT](LICENSE-MIT)), at your option.
