# test-mutator #3, M4.5f3 session 1: the mutation lane on Part A's new twins, then the harness self-test

Read first: `build/m4.5f3/s1/briefings/common.md` (rules for every agent; your share: **5 verifier runs**);
`build/m4.5f3/s1/briefings/test-mutator-1.md` (your role and files); your predecessor's state file
`build/m4.5f3/s1/test-mutator-state.md` (take it over) and its reports `test-mutator-report-10.md` to `-12.md` (Part
A's 133 sequence tests under `tests/annotations/`, their runs on `frozen/a` and `frozen/a2`); `internal/notes/process.md`
on mutation ("Mutation runs once, after the last rebuild, alone on a quiet machine"). The build is being fixed now (the edg-backend's re-read fixes); the
run waits for the freeze `frozen/a4` I name, and nobody builds after it until you finish.

0. **First, now: twins for the re-read's fixes** (`build/m4.5f3/s1/auditor-report-4.md`; its C probes in
   `build/m4.5f3/s1/audit-a2r/c/`), written by hand, not run yet: the edg-backend is making R4a decide the four
   `cerastes_seq_*_` routines by name alone and making `seq_shape` refuse a routine type with an exception
   specification. Must-reject twins: a header-only sequence type in code when the program declares the four routines
   BEFORE including `<cerastes.h>` (`r01_predeclared_code.c`, C), redeclares them after it (C++: `r02`, `r08`), and
   defines two of them after it (`r07_defined_after.c`, both modes), each `rejected cerastes-spec_call_in_code` at its
   line; the C++ `noexcept` lookalike (`q07_noexcept_fn_xx.c`, `q13_noexcept_built_xx.c`: C++20 only, the tag the reader
   gives, `pure_function` or `sequence`). Then **the run on the new freeze** (`build/m4.5f3/s1/frozen/a4/`, which I name
   when it exists): one `python3 scripts/run_tests.py -j 5`, timed, over every sequence test under `tests/annotations/`
   (both modes), `build/m4.5f3/s1/a4/selftest/seq_a3_*.vpr` and the 110 golden tests' sources
   (`build/m4.5f3/s1/test-mutator/scratch/golden-sources.txt`); mismatches classified (a test mistake: corrected by
   hand, header reason, listed, rerun alone once; a tool finding: report it; a changed golden: STOP). Report as
   `test-mutator-report-13.md`; the mutation and the harness below then become `-14.md` and `-15.md`.
1. **`scripts/viper_mutate.py`** (read its `--help` first) on the new must-fail tests of Part A: the `error` twins under
   `tests/annotations/negative/seq_*.c` (those that expect `error …`, not the `rejected` pins), in a background lane with
   its own `--vpr-dir` under `build/m4.5f3/s1/test-mutator/mut/`, at most 5 workers, timed. The plan's expectation: each
   new check row killed. Report the kills and every survivor with its row, file and line, and your reading of why it
   survives (a row another row also catches; a row no mutant reaches; a real gap: the last is a finding for the
   orchestrator, never fixed by changing an expectation).
2. **The full harness self-test**, once: `python3 scripts/test_run_tests.py` (the harness changed this session: the
   sequence header's pedantic case and its flag). Report its counts; quote any failure.

One `run_tests.py`-family runner at a time: the orchestrator tells you when to start (an audit's probes pause while you
run). Report as `test-mutator-report-14.md` (the mutation) and `-15.md` (the harness).
