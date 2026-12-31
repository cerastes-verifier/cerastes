# S10's bench: run a program against the frozen cerastes and against reality

    S10_SHARE=<your share> S10_RUNS=<its width> python3 internal/pending/s10/tools/attack.py <file.c|.cpp>...
    ... python3 internal/pending/s10/tools/sweep.py <template> <table>

`attack.py <file>...` runs the frozen `cerastes verify --std=c23` and `--std=c++20` (a `.cpp`: c++20), lints the Viper of
every verified run, and, when there is a `main`, builds and runs the program. Options: `--out <dir>`, `--modes`,
`--no-verify`, `--no-native`, `--jobs N` (at most `S10_RUNS`), `--timeout S` (Silicon, default 120), `--run-timeout S`,
`--verify-options "--strict-init"` (its `-D`, `-U`, `-I` go to the native builds too), `--msan`.
Each case has a directory (`--out`/`<file name>/`; by default `attack/` beside a file under `build/`, else
`build/s10/bench/<dir>/`), printed as `files:`; it is emptied at each run. It holds `report.txt`, `verify-*.out|err`,
the `*.vpr` with their `.map`, `lint-*.out`, and `native/<build>/{build.err,out,err}`.

## The lines (the real report of `controls/c6_wrong_caller.c`, with `--msan`)

    == .../controls/c6_wrong_caller.c  (files: .../bench-selfcheck-bench/c6_wrong_caller.c)
    verify c23  : verified  (1 function)  (status 0, 1.7s)
    verify c++20: verified  (1 function)  (status 0, 1.7s)
    lint c23    : clean
    lint c++20  : clean
    native c    : clean, exit 0 [4/4]
    native c++  : clean, exit 0 [4/4]
    contracts   : contract pre @ L10 [4/4] (C++26 reading)  see native/contracts-L1-O0/
    msan c      : clean, exit 0 [2/2]
    msan c++    : clean, exit 0 [2/2]
    leaks       : none live at exit [c c++]
    !!! SUMMARY: VERIFIED + WITNESS [c23 c++20]

- `verify`: `verified` (status 0 AND the success line), `error <category> @ L<n>, ...`, `refused <tag> @ L<n>`,
  `TOOL FAILURE` (status 3 or anything unknown, never an outcome), `not measured` (the memory limit, `memrun` status 137,
  or Silicon's `--timeout`). The time includes waiting for a `memrun` slot.
- `lint`: `REFUSED` on a verified program is printed with `!!!`: a candidate finding.
- `!!! INTERNAL NOTE`: the driver's "an internal check of cerastes failed as well".
- Native lines: `[4/4]` is gcc-16 and Apple clang 21 at `-O0`, `-O2`; builds that differ are listed with their names.
  `LOOK: standard output differs between builds` and different exit statuses are hints of undefined behaviour.
- `SUMMARY`, by mode: `VERIFIED + WITNESS` (what the evaluation looks for), `VERIFIED + WITNESS (OTHER LANGUAGE ONLY)`,
  `VERIFIED + RUN OVER TIME` (does it terminate?), `... + LINT REFUSED`; `verified, runs clean`; `verified, no main`;
  `verified, native incomplete` (a build failed or a run was not measured: NOT clean); `verified, runs clean, contracts
  not checked`; `error, witness`; `error, runs clean`; `refused`; `TOOL FAILURE`; `not measured`.
- Exit status: 0 attacked, 1 self-check failed, 2 usage or not ready, 3 a tool failure in some step.

`sweep.py <template> <table>` fills `@NAME@` holes (template `x.c` or `x.c.in`). The table is TSV with a header of hole
names, or `NAME: a | b | c` lines for a full grid; `@NL@` in a value is a newline; columns `name`, `expect`,
`expect-c23`, `expect-c++20` (`verified`, `refused`, `error`, `error overflow`). One line a variant, then counts;
`!!!` marks a `VERIFIED + ...` summary, a lint refusal or an internal note, `??` a mismatch or a tool failure:

    ?? v002 | T=int I=2 | c23 c++20: error precondition @ L13 | error, witness [c23 c++20] | MISMATCH: c23 expected verified, ...

## Witnesses: what each sees on this Mac, and what it does not

- **ASan** (all four builds): out of bounds, use after free, after return and after scope, double and invalid free.
  `-O0` builds also `invalid-pointer-pair` (ordering or difference of unrelated or null pointers).
- **UBSan**: signed overflow, shifts, division by zero, null and misaligned access, array bounds.
- **contracts** (g++ 16 only, the C++ reading, `-fpermissive` for a `.c`, `;` and `const` added where g++ wants them):
  `pre`, `post`, `assert` (= `CERASTES_CHECK`). Invariants, `decreases`, `keeps`, folds and predicates do NOT run, and
  the heap atoms check at most that a pointer is not null: to witness a false invariant, write it as a `CERASTES_CHECK`
  in the loop. A `.c` built as C23 runs no contract.
- **leaks**: no sanitizer reports one here (`detect_leaks=1` aborts clang and HANGS gcc: never set it). `leakcount.c`
  counts exactly the blocks that the program's own code got from `malloc` and friends and that are live at exit, also
  those a global still holds. Not counted: `vlibc_malloc`, C++ `new`; nothing if the program does not reach `exit`.
- **--msan** (Docker `silkeh/clang:22`, linux/arm64, `-fsigned-char`, no network, the case's `msan/` alone mounted):
  MemorySanitizer, the only one that sees an uninitialized read, and only where the value decides a branch, is an
  address or goes to the library (a copy or arithmetic alone is silent); and LeakSanitizer, which misses a block that
  a stale register still points to.
- **Seen by none**: unsequenced modifications, strict aliasing, `==` on or a copy of a dead pointer, writes to a `const`
  object that is not in read-only memory, data a program only computes from uninitialized memory.
- A `stack-overflow`, an `abort()` without a report and a run over 1536 MB are not witnesses (`look`, `not measured`).

## Limits, and "not measured"

Every verify and lint runs under `build/s10/s1/tools/memrun` (share variables `S10_SHARE`, `S10_RUNS`; `MEM_ONE`, default
6G; see its header). A native run: its own process group, 10 s CPU, `--run-timeout` wall (20 s), 1536 MB, 4 MB of output,
no network, writes only below `native/<build>/run/`. **"not measured" means a limit ended the step: it says nothing
about the program** (but a run that does not end may be a false termination claim).

## The self-check

`attack.py --self-check [--msan]`: the seven controls of `controls/` (their `// bench-expect` and `// bench-witness`
lines) in both modes, and canaries for the leak count, the lint and (with `--msan`) MemorySanitizer.
`c6_wrong_caller.c` hides its `main` from the tool: its `VERIFIED + WITNESS` is by construction, no finding.
`c2` and `c7` are the two categories of a freed pointer: a read through it is `permission`, any other use of its value
`lifetime` (`error-messages.adoc` 1006); no sanitizer sees `c7`'s use.
