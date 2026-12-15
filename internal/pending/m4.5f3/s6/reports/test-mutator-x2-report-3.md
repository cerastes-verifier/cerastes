# test-mutator-x2 report 3: Part X's 85 files on frozen/x3: 85 of 85 pass

2026-12-15, run 14:16:41 to 14:19:00 UTC (about 2 min 20 s at -j 5, one runner). [R] throughout; log `build/m4.5f3/s6/test-mutator-x2/x3run/run1.log`.

## Outcome
- **Build check:** `sha256sum build/cerastes` and `build/cerastes-fe` equal `frozen/x3/SHA256` (daaaf7d7... and aa13e72f...) [R].
- **`python3 scripts/run_tests.py --check-headers`:** 9344 of 9344 headers ok, 0 orphan golden files, 1 skipped (tests/differential/verifast, as always) [R]. Run after the one edit below.
- **`python3 scripts/run_tests.py -j 5 -v <the 85 files>`:** `255 passed, 0 failed, 0 skipped, native-ok runs: clang 84, GCC 84`, exit 0. The 255 are 253 `[c++20]` lines (85 verify or front-end results plus 84 clang and 84 GCC native-ok runs) and 2 canaries; every one of my 85 files has a PASS line (checked by name against `files85.txt`) [R]. The null-constant pin is the one file without native-ok, as designed.
- **No verdict looked like a reader bug.** Every must-verify verified; every twin failed with its one registered category at its registered line; every pin was refused with its registered tag at its registered line.

## Corrections (question 160), all listed
1. Before the run, at the orchestrator's instruction: `tests/memory/negative/pred_seq_class_reject_old.cpp` `expect:` changed from `rejected cerastes-unsupported_expression @ L32` to `rejected cerastes-sequence @ L32`; reason in its header: "the orchestrator ruled the reader's tag: cerastes::old of a sequence is refused as sequence with its own text" [R: x3 prints `cerastes::old of a sequence is not read (it binds a reference to a temporary: write cerastes_old_value(g(p)))`].
2. After report 2 (against frozen/x2, already in report 2): `seq_class_reject_pointer_reference` (L17 `unsupported_type`), `seq_class_reject_member_body` (added `unsupported_declaration` @ L13, lines shifted), `seq_class_reject_user_seq` (14 refusals), and the test-structure fix to `seq_class_size_argument_unbounded` (a caller added after the last line, expectation unchanged). All still pass on x3.
3. **After the run: none.**

## Report 2's findings on x3 [R]
- **F1 (`seq<const int>` result):** now `cerastes-sequence` at both L11 and L18 (text: "a sequence of a qualified element type (cerastes::seq<const T>)"): the pin passes unchanged.
- **F2 (`sizeof` of the class):** now refused `cerastes-sequence` at L13 ("`sizeof` of the class cerastes::seq<T> ..."): the pin passes unchanged.
- **F3:** ruled by the orchestrator (correction 1).
- The pointer pin: `sequence` @ L11, `unsupported_type` @ L17 (the existing reference rule); unchanged, passes. The L11 text now reads "a ghost sequence ... where only a `pure` function's parameter or result stands one", no longer the odd "not the header's empty class".
- The 15 files that waited for x3 (ghost local/assignment, `cerastes_old_value` of a class getter, `decreases g(p).size()`) all pass: the four ghost/lemma files and the eleven pred_seq files, including the three twin-proof originals' class counterparts (`pred_seq_stack_reverse_class`, `pred_seq_nodes_get_sum_class` and the not-reversed twin), with the errors at the C originals' lines.

## Findings
None new. Nothing that looks wrong in the verifier's behaviour.

## Rows/survivors
Every `subseq` row (`subseq(i)`: lower and upper half; `subseq(i, j)`: `0 <= i`, `i <= j`, `j <= size()`, and the length `conversion`), each of the four macros on the `c_seq()` route, and the `back`/`last` `conversion` and `overflow` rows have a must-fail twin that passes on x3. (The Viper mutation check was not run by me.)

## State
No process of mine is running; `ps` shows no run_tests.py. Files: 85 new `.cpp` under `tests/annotations/`, `tests/annotations/negative/`, `tests/memory/`, `tests/memory/negative/` (the list: `build/m4.5f3/s6/test-mutator-x2/files85.txt`); nothing outside `tests/` edited; no commit.
