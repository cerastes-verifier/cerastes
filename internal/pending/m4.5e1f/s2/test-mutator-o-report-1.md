# test-mutator-o, report 1 (the tests owed by S15 to the next full check)

Base: W at 9591cb2729. Verifier that answered every recorded run: `S/frozen/base/cerastes` (sha b77abb21ed8f1f44), through
`S/test-mutator-o/frozen_run_tests.py` (run_tests.py with `VERIFY_COMMAND` set to it, no tree file changed). Reason: W/build/cerastes
was rebuilt during my first run (il-analyst: `src/vir/lower.cpp`), so that run's results are discarded.

## Files (18, all new, `git add -N`; no existing file touched)
tests/memory/: const_mem_count_{contracts,lent,loop,heap,heap_loop,global,pure}.c, const_mem_typeof.c (8 positives)
tests/memory/negative/: const_mem_count_{contracts,lent,loop,heap,heap_loop,global,pure}_wrong.c, const_mem_count_bodyless.c,
const_mem_typeof_wrong.c, const_mem_typeof_reject.c (10)

## Results
- Final run of all 18 through the harness: 63 passed, 0 failed (`S/test-mutator-o/run-final.log`, 2026-12-29T03:40:40Z to 03:42:01Z).
- `run_tests.py --check-headers`: 16442 of 16442 ok.
- `lint_viper.py --jobs 1` (scripts/ unchanged from the base) over the emitted Viper of the 28 verified/error runs: clean
  (`S/test-mutator-o/lint.log`, viper in `S/test-mutator-o/vpr`).
- Not run: the Silicon mutation check (`viper_mutate.py`), the lint battery, check.sh.

## `__typeof__(s.id)`
Refused in c23 only: `rejected cerastes-unsupported_expression` at the declaration (record 0084 C7). In c++20 the base reads the type as
`const int`, verifies a program that only reads `x`, and reports `permission` at a write through a cast: so the rejected test is
`mode: c23` with a `c-only:` line. Twins: const_mem_typeof.c (typeof of the non-const member) and its `check` twin in both modes.

## Where a test differs from the auditor's program
1. e2.c left out (the lint gap). e1w.c lends `&g` in wg_1 and wg_3 and the lint refused its text (8 rows, the same gap): those calls are
   writes `g.items[0] = 7` here; `setb` is gone. So NO test lends a global with a `const` member and an array member.
   Its `main` (reads the global's initial value, unknown in c++20) is `wg_5` with a `requires`. The positive const_mem_count_global.c is new
   (correct forms of e1w.c plus e2.c's `loop_g`).
2. a1w.c: `w_setneg` and `w_vac` got `p->n == cerastes_old(p->n)` in `ensures` (without it each gave a second error, `permission` in the
   contract, beside the planted one).
3. b2w.c: `wl_uninit` dropped. A local of a structure with an uninitialized `const` member is a front-end diagnostic (C warning #370, C++
   error #369), so no verify run reaches it. A heap form gave three errors (`check`, `out-of-bounds`, `uninitialized` at one line): dropped too.
4. d1, d1w, m1, m1w are `mode: c23` (C++ refuses `malloc` and `cerastes_owns_block` of such a structure: M5).
5. r1.c: `n13` (function-pointer type: refused for "an argument that reads memory where it may not") and `n14` (refused for a quantifier
   under `!`) left out, as they pin other rules. `n12` over an `extern` global was refused for the `extern`; it is over a defined global here,
   with `n15` (no kept-value equality) and a caller of each: a global's contract without a body is judged only where it is called.
6. m1w.c `hw_4` gives two errors (`invariant-preserved`, `permission`) as Audit K's report says; both are expected.

## Expect lines
Pre-registered by prediction, then corrected once from the runs: the `n3` line of bodyless (the `requires` atom's line), hw_4's second error,
`n12`'s own refusal. No existing expect line changed.

## Observations (all fail closed; nothing unsound seen)
- A contract without a body whose `ensures` says `p->n == cerastes_old(p->n)` and names `p->n` as a quantifier's count is still refused, although
  the message's first remedy is "Write `L == cerastes_old(L)`" (n1, n2, n12). A message nit for M4.8 or S15 session 6.
- For a global with a `const` member the same refusal appears only when a function calls the contract (an uncalled declaration verifies; it is
  assumed nowhere).
- A directory `W/--help/` (about 7,900 .vpr and .map files, made 22:28 New York, not by me; it looks like the VIR self-test run with `--help`
  as its output directory) was untracked in W at 03:33Z; it is gone at the time of this report.

## Machine
At most 2 verifier runs of mine at once, each through memrun; no process of mine left.
Counsel: not consulted.
