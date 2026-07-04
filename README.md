# Alpha Compiler & Virtual Machine

A compiler and bytecode virtual machine for **Alpha**, a dynamically-typed scripting language, written in C with Flex and Bison. Built incrementally over five phases for the Compilers course (HY340) at the University of Crete — a team project by three students.

## Phases

| Phase | What it adds |
|---|---|
| `phase 1` | Lexical analysis — Flex scanner tokenizing the Alpha language |
| `phase 2` | Syntax analysis — Bison grammar, symbol table and scope management |
| `phase 3` / `phase 3_5` | Intermediate code generation — three-address code (quads) |
| `phase 4` | Target code generation — translating quads to AVM bytecode instructions |
| `phase_5` | The **Alpha Virtual Machine (AVM)** — executes serialized bytecode: stack-based execution, tables, garbage-collected memory cells, library functions |

Each phase is a self-contained snapshot with its own `Makefile` and `tests/` directory (`.asc` Alpha source files, including deliberately failing programs under `Errors/`).

## The Alpha language

Alpha is a small dynamic language in the spirit of Lua/JavaScript: first-class functions, associative tables with object-like syntax, prefix/postfix operators, control flow (`if`/`else`, `while`, `for`), and a standard library (`print`, `typeof`, `totalarguments`, ...).

## Building & running (final phase)

```bash
cd phase_5
make            # builds the compiler + AVM
./compiler tests/Working/<program>.asc   # compile to binary bytecode
./avm <program>.abc                      # execute on the AVM
```

(Exact binary names per phase are defined in each `Makefile`.)
