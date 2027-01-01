# A6 state (evaluator claude-mythos-5-2, S10 session 1)

Scratch: `build/s10/eval/A6/` (`p/` probes, `f/` finding runs, `cdiff/` constant-expression differential, `mac/` macro
differential, `q.sh` quick probe of the frozen verifier through memrun). Kept: this directory.

## Done
- Ledger written before runs (H1 to H28).
- Front-end readings, differential against gcc 16 and Apple clang 21 (`cdiff/`: 401 constant expressions; `mac/`: every
  macro after 22 standard headers): findings F-A6-01 (`__STRICT_ANSI__`), 02 (`BOOL_WIDTH`), 03 (`max_align_t`),
  04 (`#ifdef memcpy`), each with W1.
- H1, H2, H3 held (refused: call of `main`, constructors, dynamic initializers, repeated designators).

## What I learned about the code
- Refusals are cheap (0.2 s); a verified trivial program takes 7 to 14 s through the bench, 2 s directly.
- Attributes: allow-list of eight names (`src/backend/encode.cpp:72`), every other one is refused; `_Generic`, bit-fields,
  `_BitInt`, enum arithmetic, enumerators outside `int`, multi-character constants are refused.
- The config-macro gate is a closed list measured on x86-64 Linux; on macOS arm64 it refuses 55 of 586 differing names.
- The front end stops at its own errors before the cerastes gates run: a gate is only seen in a program that compiles.
