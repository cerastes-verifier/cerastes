# test-mutator-b, report 1: Commit Q's call-form test (S14 session 1)

**Outcome: done, green.** 12 passed, 0 failed (`q-call-run`, -j 4 through memrun, 38.7 s): the new test (c23, c++20, native-ok clang and GCC, both modes) and the pin (c23, c++20). `--check-headers`: 13522 of 13522 ok, 0 orphan goldens. [R]

## Files for Commit Q (all under tests/memory/) [R: git status]
- new `own_deep_root_payload_site_call.c`: `verified`, `native-ok`, `c23, c++20`. One node open at depth 1, three calls: a new record (`take_fresh`), the node's record taken out first (`take_out`), a new int beside the node's int payload (`take_beside_tag`). From `audit-q/p/good1.c` (`fresh`, `taken_out`, `ints`).
- M `negative/own_deep_limit_root_payload_site.c`: **its `twin:` line changed too**, from `own_deep_payload_beside_site.c` to the new test, so that the new positive has its must-fail twin (the briefing names the pin as that twin; a positive no negative names is a header error). The old positive keeps 5 other negatives. No `expect:` change beyond the approved one; L40 is still the marked line.
- (unchanged since test-mutator's report 1) new `own_deep_root_payload_site_return.c` and `negative/own_deep_root_payload_site_return.c`.

## Binary [R]
`$W/build/cerastes`, sha256 f66b679c..., before and after the run; identical to `il-analyst-l/bin/cerastes` (holds Commit Q's row). Script `test-mutator/q-call-run.sh`, log `q-call-run.log`.

## Not run
The mutation check and the lint on the new test. Its Viper was not compared with the frozen base's.

## Counsel calls: none.
