# test-mutator, report 1: Commit Q's tests (S14 session 1)

**Outcome: all of Commit Q's runs pass on the build that holds the row: 36 passed, 0 failed (10 test files, both modes, plus native-ok with clang 6 and GCC 6).** No stop: each of the eight keeps its `expect:` line.

## Files (for the commit; all under tests/memory/) [R: git status]
- M `negative/own_deep_limit_root_payload_site.c`: `lifetime @ L40` -> `permission @ L40` (the one approved flip), the two comment lines rewritten (header still 5 comment lines, so L40 stands).
- new `negative/own_deep_root_payload_site_return.c`: `permission @ L32` (the `return r`), one node open.
- new `own_deep_root_payload_site_return.c`: its positive twin (a fresh record), `verified`, `native-ok`. Both `c23, c++20`.

## Before and after [R]
- On the frozen base (`frozen/base0/cerastes`, direct runs, `test-mutator/q/base/`): the pin `lifetime` at L40 (both modes); the new negative **exit 3** in both modes ("internal check: Silicon's own check of the postcondition of `give_first` (cerastes bug ...)"); the positive verified.
- With the row (`il-analyst-l/bin/cerastes`, sha256 f66b679c..., identical to `build/cerastes` at the time of the runner run): the direct runs of the three (10.4 to 13.3 s each) and the runner run below, exact.

## The runner run [R: `test-mutator/q-run.sh`, log `test-mutator/q-run.log`; -j 4, MEM_ONE=20G, 102 s, rc 0]
PASS in c23 and c++20: the turned pin, the new pair, and the eight of il-analyst-l's report 1: `fnptr_node_payload.c`, `negative/fnptr_node_payload_untested.c`, `negative/own_deep_limit_root_payload_site.c`, `negative/own_deep_payload_record_also_site_call.c`, `..._return.c`, `negative/own_deep_payload_root_also_site_call.c`, `..._return.c`, `own_deep_payload_beside_site.c`.
Note: run_tests.py ignores an inherited CERASTES_VERIFY, so it ran `build/cerastes` (same hash as the frozen copy).
`run_tests.py --check-headers`: 13521 of 13521 ok, 0 orphan goldens (with the two new files). Harness unchanged; no self-test or count edit.

## Not run
- Mutation check of the new row (`viper_mutate.py`), the lint, the self-test cases (il-analyst-l's and lint-owner's).

## Counsel calls: none.

## Step 2, already drafted (report 2 on resume), and three points that need a word
Drafts under `build/s14/s1/test-mutator/K/tests/memory{,/negative}` (21 positives, 33 negatives) and `.../C/tests/memory{,/negative}` (Part C); nothing in `tests/`. Front end run on the frozen base without Silicon, pins of today's outcomes run with it.
1. Record 0077 does not say at which **line** the give-back's rows (item 7) report; four twins guess "the statement after which the list is given back" or the `return`/`break`. il-analyst-l should state it.
2. Item 8's "a later use of the cursor's node beyond `B` is `permission`" looks unreachable: a nested walk's cursor declared outside the enclosing loop is refused today at that loop (`unsupported_statement`, the loop uses a pointer variable its invariant does not hold) [R: front-end run]. The draft pins the refusal; the record's sentence may want a look.
3. Part C: is a chain through the cursor in a kept walk's condition (`n->next->value`) lifted? Item 10 names 0073 item 18's unfolds; §3 says "admit the cursor". Not drafted.
