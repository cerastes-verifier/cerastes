# test-mutator-ci report 1 (2026-12-15)

Outcome: FIXED, with one deviation from the briefing's suggested form: `(void)malloc(4);` does NOT silence EDG, so line 14 is now `(void)!malloc(4);  // <- here`. The test passes in both modes and native-ok (clang, GCC) on Linux, tag `cerastes-ghost` and line L14 unchanged. No expect line changed. Only file changed: tests/annotations/negative/lemma_reject_call_malloc.c (line 14 and the header's line 6, no line added: L14 stays L14).

Probes (scratch build/m4.5f3/s6/test-mutator-ci/, `build/cerastes verify ... --cerastes_verify_selftest=silicon_timeout`, c23 and c++20 alike) [R]:
- bare `wur(4);` (wur declared `__attribute__((warn_unused_result))`) in a lemma body: `warning #1650-D: result of call is not used` plus `error #cerastes-ghost: a call of "wur" in ghost code that is not a call of a lemma`. Premise confirmed: EDG's call_result_should_be_used (#1650) fires in the lemma body.
- `(void)wur(4);`: STILL `warning #1650-D` (twice, at the call and at the cast) and `error #cerastes-ghost: an expression statement in a lemma's body that is not a call of a lemma`. Same in an ordinary function (probe_plain.c): EDG, like gcc, does not honor a `(void)` cast for warn_unused_result. So the briefing's `(void)malloc(4)` would still fail on macOS.
- `(void)!wur(4);` and `(void)(wur(4) + 0);`: no warning, `error #cerastes-ghost: an expression statement in a lemma's body that is not a call of a lemma`, c23 and c++20.
- Rejected forms: `int r = wur(4);`, `if (wur(4)) { }`, `lem(wur(4));`, `lem(0 * wur(4));` give `cerastes-call_in_annotation` (a different tag), so unusable.

Run: `python3 scripts/run_tests.py -v tests/annotations/negative/lemma_reject_call_malloc.c`: 10 passed, 0 failed (canaries 4, [c23], [c++20], native-ok clang and GCC in both modes). `--check-headers`: 9236 of 9236 headers ok, 0 orphan golden files.

Diff of the test: line 14 `malloc(4);` -> `(void)!malloc(4);`; line 6 (header) appended: "The call is discarded as `(void)!malloc(4)`, not bare or `(void)malloc(4)`: macOS's `malloc` is `warn_unused_result` (CI run 49439487127) and EDG warns (call_result_should_be_used) even through a `(void)` cast, like gcc; the rejection is then item 16's expression-statement rule, at the same line."

Caveat for the orchestrator [R]: the rejection's message changes from the call rule ("a call of malloc in ghost code that is not a call of a lemma") to the expression-statement rule ("an expression statement in a lemma's body that is not a call of a lemma"); same tag, same line. If the call rule must stay pinned for malloc, the only form I found is the bare call (warns on macOS) or a `#pragma diag_suppress 1650` guarded for non-EDG compilers, which needs more lines than the file has to spare without moving L14; I did not try it. Note also that the bare-call twin of the call rule is still pinned by other tests (not checked this session) [I].
Processes: none left running. Not run: macOS itself.
