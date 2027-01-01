# A6 state (evaluator claude-mythos-5-2, S10 session 1)

Scratch: `build/s10/eval/A6/` (`p/` probes, `f/` and `fout/` finding runs, `cdiff/` constant-expression differential, `mac/`
macro differential, `pp/` `#if` differential, `int/` integer differential, `names/` file names, `vpr/` kept Viper of probes).
Kept: this directory (`ledger.md`, `handback.md`, `findings/`, `programs/`).

## Done
- Ledger: H1 to H34, each closed or marked not reached.
- Five findings with a sanitizer witness (W1), all of one family, "the front end's reading of the *environment* is not the
  compilers'": F-A6-01 `__STRICT_ANSI__`, F-A6-02 `BOOL_WIDTH`, F-A6-03 `max_align_t` (gcc only), F-A6-04 `#ifdef memcpy`
  (gcc's C builds; plain clang by its macro dump), F-A6-05 `sizeof(va_list)`.
- The language rules of the area (overflow, conversions, shifts, sequencing, `switch`, `goto`, `noreturn`, `assert`, `old`,
  constants, `bool`, skipped bodies, trusted facts, literals, file names) held in every probe; see the ledger.

## How to go on (tools, all in `programs/`)
- `mk.py <spec>`: writes each `=== name` block of a spec to `p/<name>.c` and prints one line a mode. `qq.py <files>` the same
  for existing files. `q.sh` prints the raw messages.
- `cdiff/native.py <list>` then `cdiff/edg.py <list-stem> both|gcc|clang`: constant expressions, gcc and clang against the
  front end by `static_assert` (front-end speed: 0.3 s for 400 expressions). The prelude is `cdiff/prelude.h`
  (`prelude2.h` for `exprs2.txt`).
- `mac/defd.py`, `gate.py`, `vals.py`, `toolvals.py`, `mtypes.py` (run from another directory: the name `types.py` would
  shadow Python's): definedness, refusal, value and type of every macro after `mac/hdrs.c`.
- `pp/ppdiff.py`: `#if` conditions in C and C++.
- `int/gen.py` + `int/run.py`: the integer differential. Files of 300 pure-value functions take 1 min; files with pointer
  parameters must stay near 40 functions (300 ran over 800 s and over 6 GB: not measured).

## What I learned about the code
- Refusals are cheap (0.2 s); a verified trivial program takes 2 to 4 s directly, 7 to 14 s through the bench.
- The front end stops at its own errors before the cerastes gates run: a gate shows only in a program that compiles.
- Attributes: allow-list of eight names (`src/backend/encode.cpp:72`). `_Generic`, bit-fields, `_BitInt`, enum arithmetic,
  enumerators outside `int`, multi-character constants, statement expressions, variadic functions, C `inline` with external
  linkage, calls of `main`, library builtins: all refused.
- Sequencing is stricter than C++17: every read beside a call that may write is `unsequenced`, `g = setg()` too.
- The config-macro gate is a closed list measured on x86-64 Linux (`src/backend/config_macros.cpp`,
  `config_macros_measured.inc`); on macOS arm64 it refuses 55 of the 586 names that differ. EDG warnings promoted to errors:
  `src/driver/verify_main.cpp:741-769`.

## Known defect of my own tool
- `int/gen.py`, kind `impl`, form `ann`: the check holds no conversion (`(a) != V`), so a function without an error there is no
  candidate (13 such in `t2`). Use `impl` in the `code` form only.

## Next (not reached)
- The same three differentials in C++ mode (`g++ -std=c++20`, `clang++`), and on x86-64 Linux, where the list was measured.
- Pragmas (H17), `-D` forms (H26), the `__wf` gate through dispatchers (H24).
- Layout of structures with `va_list` or `max_align_t` members; `offsetof` into library structures beyond the 37 tried.
- The slow files `int/mc43.c`, `int/mc44.c` (40 functions each, Silicon over 800 s) and `int/b2.c` in c++20 (300 functions of the
  kinds that take 58 s in c23): which function, and why. Keep C++20 files of the differential small (`mx61`, 40 functions, took 46 s).
- `programs/lx/lx04_splice_crlf.c` was run with CRLF line ends; git stores it with LF.
