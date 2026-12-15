# test-mutator (M4.5f3 session 6): a CI failure on macOS (one test), first item of the session

Read first: `build/m4.5f3/s6/briefings/common.md` (the rules for every agent; they bind you). **Your files:** `tests/`.
**Machine share:** 2 concurrent verifier runs. Report `build/m4.5f3/s6/test-mutator-ci-report-<k>.md`; state
`build/m4.5f3/s6/test-mutator-ci-state.md`; scratch `build/m4.5f3/s6/test-mutator-ci/`. The edg-backend is rebuilding
`build/` for the session's baseline in the first minutes (`build/m4.5f3/s6/base/BASELINE-DONE` appears when it is
done): wait for that file before any run.

**The failure** (CI run 49439487127 on `main` at `bc7b702e`, job `check (macos-27)`; the log is
`build/m4.5f3/s6/ci/macos-49439487127.log`, lines 1835 to 1850): `tests/annotations/negative/lemma_reject_call_malloc.c`
failed in both modes with `unexpected warning: call_result_should_be_used @ L14: result of call is not used`. On
macOS the SDK declares `malloc` with `warn_unused_result` (`__result_use_check`); glibc does so only under
`_FORTIFY_SOURCE`, so Linux never saw it. The test's line 14 is `malloc(4);  // <- here` inside a lemma body; the
expected outcome is `rejected cerastes-ghost @ L14` (a call of anything but a lemma inside a lemma). Natively the lemma
body is erased, so the native-ok runs passed on macOS. No other test has a bare allocation call as a statement (`grep
-rlE '^\s*(malloc|calloc|realloc|aligned_alloc)\s*\(' tests/` finds only this one).

**The fix:** change the program, never the `expect:` lines (invariant 1): make line 14 a call whose result is
discarded explicitly, e.g. `(void)malloc(4);  // <- here`, so that no compiler and no EDG mode warns, keeping the
pin's meaning (a call of `malloc` in a lemma) and its line. First prove the premise on Linux with a probe under your
scratch directory: a function of your own declared `__attribute__((warn_unused_result))` called as a bare statement
inside a lemma body gives EDG's `call_result_should_be_used` warning under `build/cerastes verify` (no Silicon needed:
`--cerastes_verify_selftest=silicon_timeout`), and the `(void)` form does not, in C23 and C++20 (if the `(void)` form
still warns, use another explicit discard that does not, and say which). Then run the changed test once through
`python3 scripts/run_tests.py tests/annotations/negative/lemma_reject_call_malloc.c` (ask the orchestrator for the run
slot first; it is one file): it must give the same `rejected cerastes-ghost @ L14` in both modes, and native-ok. If
the tag or line changes, that is a STOP: report, change nothing more. Add one line to the test's header saying why the
call is cast to `void` (macOS's `malloc` is `warn_unused_result`; CI run 49439487127). Report 1: the probe's outputs
quoted, the diff, the run's result. Then hand back and wait (the orchestrator may send you one more small task).
