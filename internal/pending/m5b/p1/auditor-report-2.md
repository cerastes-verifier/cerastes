# Audit G, report: the closed list of pragmas (snapshot e97f5cda04, 15:39Z to 16:08Z)

**Verdict: nothing blocking.** On files that stay unchanged during the run, I found no program with a live unlisted pragma that passes the gate. If a file changes during the run, one does pass (1). [R] = run or read here, [I] = inferred. `A` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/auditor-g`. "Passes" means the run reached Silicon, which I mostly stopped with the `silicon_timeout` hook.

## Blocking
None.

## Should fix
1. **The gate judges the file as it is at the end of the run, not as it was scanned** (`src/driver/pragma_gate.cpp:212`, compared at 182). [R] `A/sw/m.cpp` includes `s.h`, which has `#if 1` / `#pragma GCC ivdep` / `#endif`.
   - Unchanged, it is refused. With `#if 1` turned into `#if 0` 4 s into the run, it reaches Silicon, although the verifying run read the pragma live.
   - It needs a write during the run. `soundness.adoc` already calls "a file changed between the two reads" open, but this adds a later read, and the record says "no wider".
   - Cheap fix: carry the scanned lines in `UnlistedPragma` and compare the listing with those. A change in another file (a macro's value) would stay open.
2. **Wrong text for item 5** (`src/backend/diagnostics.def:208`). A pragma in a system header is reported at the `#include` as "a diagnostic pragma in a verified file". The place is right, the sentence is not.
3. **No test of a listing run that fails** (`src/driver/two_readings.cpp:1001`, exit 3). The self-test covers only parsing. [R] By hand, `ulimit -f 16` and `64` on `A/pa/fsz.c` give exit 3.

## Notes
4. Over-refusal, fail closed: a skipped `#pragma warning(push)` is refused when the same file has blanks after a splice's backslash (`A/ov/splws.c`) or ends in a backslash and newline (`A/ov/lastsplice.c`). The listing's lines then differ from the file's. The message does not say so, and `verifying.adoc:1397` promises "not looked at". No file in `tests` or `doc` has blanks after a splice.
5. gcc and g++ do not build `GCC diagnostic` before an `else` or a do's `while`, nor inside an expression; clang refuses any pragma in a macro's arguments. cerastes accepts these. No wrong value follows.
6. `annotation_checks.cpp`, `pp_events.cpp` and `register_attributes.cpp` in `W` have changed since the snapshot; `pragma_gate.cpp` and `pp_scan.cpp` have not. This audit covers the snapshot only. The must-fail tests are in `W`, not in the snapshot; I read their `expect:` lines and did not run them.
7. The `src` diff adds no inhale, assume or axiom.

## What I ran [R]
- **Attack 1, the scan:** about 220 directed programs: splices, comments, `%:`, UCN, `\f`, `\v`, CR, BOM, missing final newline, raw strings, macro arguments, absolute path, `<>` with `-I`, `include_next`, symlink and `..`, hard link, `once` copies. Every live one was refused. Pipes and FIFOs are refused by EDG. There is no `-include` option.
- **Accepted forms:** 123 pragma lines (each accepted form with small changes, and the unlisted ones) in both modes. Only the record's forms are accepted.
- **Fuzz:** 21,800 programs, about 3,100 of which passed. None was live by `gcc-16 -E`, `clang-21 -E` or the IL. Limits: in about 230 of them both compilers fail to preprocess, and the IL check misses pragmas in macro arguments.
- **Attack 2, the `S` marks:** I compared the compiling run's own listing with the annotated one over 2,174 files (system headers, a sample of the tests, fuzz), 7.7 million lines: 0 differences. A control with a planted difference is detected. My first comparison was empty (0 lines) and is discarded. Limit: both sides used `--list`, which the verifying run does not.
- **Attack 3, item 5:** with `sysfix_diag_pragma.h`, reported at the `#include`, directly and through an own header; a skipped include verifies.
- **Attack 4, the gate:** by reading, nothing between it and the pipeline returns, and every earlier return is 2 or 3. An interrupt leaves no files or processes.
- **Attack 5, T-G:** `process_gnu_diagnostic_pragma` only reads tokens. An accepted pragma put into verified tests at 900 places: 898 give the same Viper; in 2 the control itself was refused.
- **Native effect:** accepted pragmas at 35 statement positions give the same result wherever the program builds (gcc, g++, clang, clang++; `-O0` and `-O2`).
- `cerastes --selftest`: 1288 checks pass.
- **Cost:** the listing runs add about 0.5 s to a 12 s run with five large headers.

## Not run or not reproduced
The 300 s time limit and a crash of a listing run (read only); the native 4 against 63; T-G's 27 programs; `_Pragma("diag_suppress ...")` in a system macro; macOS; the full suite.

Nothing of mine is still running. The scratch under `A` is kept, except the fuzz and insertion directories, which I removed.

