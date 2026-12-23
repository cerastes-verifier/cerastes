# test-mutator-679 report 1 (M4.6 session 11): Job A done, ready for your stage and for the word on the run

## Outcome
Job A's edits are in the worktree, nothing staged. `python3 scripts/run_tests.py --check-headers`: 11019 of 11019
headers ok, 0 orphan golden files, 1 skipped (tests/differential/verifast) [R]. No test run yet.

## Files of commit 1 (under W) [R: git status]
- removed `tests/memory/negative/heldgroup_lend_strcpy_into_range_param_wrong.c`, new
  `tests/long/memory/negative/heldgroup_lend_strcpy_into_range_param_wrong.c` (question 681 (a))
- removed `tests/memory/negative/insertion_sort_array_wrong.c`, new
  `tests/long/memory/negative/insertion_sort_array_wrong.c` (question 682 (a))
- `tests/long/memory/merge_sort_array.c`, `tests/long/memory/negative/merge_sort_array_flip.c`,
  `tests/long/memory/negative/merge_sort_array_wrong.c` (`mergesort` -> `merge_sort`)

## Facts
- Moves: plain mv, `// timeout: 900` after `mode:`, a sentence on the `Pre-registered` line, the blank line after the
  includes removed, as 8099ef4c did. The `expect:` lines are unchanged and name the same line of code: L16
  `CERASTES_CHECK(m[2] == 'd');` and L24 (the outer `CERASTES_INVARIANT`) [R: the script asserted it].
- No `twin:` or other reference under tests/, doc/ or scripts/ names either old path; the hits are history under
  internal/ (left alone). The positive heldgroup_lend_strcpy_into_range_param.c keeps an `error` twin outside long
  (`..._over.c`); insertion_sort_array.c is itself long [R].
- Merge sort: `merge_sort_array_leak.c` needed NO change (it declares `merge`, `merge_rec`, `copy_rec` only). In
  merge_sort_array.c the header's "`mergesort` recurses" is renamed too; `mergesort_and_binarysearch.c` (VeriFast's
  file name) stays. The `expect:` lines do hold line numbers (flip L36 and L39, wrong L48, leak L52); all edits are
  within their lines and no expect line changed [R].
- BSD/macOS names (reported only): a scan of tests/ and the doc examples for definitions of those names found only
  `dup` (memory/negative/str_reject_atom_result.c), `link` (memory/range_struct_pointer_member.c,
  memory/struct_node.c) and `read` (scalar/negative/reject_volatile.c). All are <unistd.h> names and none of those files
  includes it. No other test defines heapsort, radixsort, strlcpy, reallocf, etc. [R]; the name list is mine, not taken
  from macOS headers [I].

## The run I ask for (when you give the word; my 3 verifier runs)
The six files (the leak twin included) through `wrap_run_tests.py $S/frozen/base --long -j 3`.

## Your messages (all Job B; received, not yet written)
- Doc example: drafted in `build/m4.6/s11/test-mutator-679/draft/ambiguous_text_rejected.c`; it matches your sentence:
  `1'0 /*` on L9, `*/` on L14 (five lines further down), gcc-16 and clang-21 print SEEN=0 in c23 and c++20, frozen/base
  passes it to Silicon (ensures r == 1), expect `@ L9` [R]. No change to the page needed. It goes into
  doc/modules/ROOT/examples/verifying/ with Job B: `cerastes-ambiguous_source_text` is not in diagnostics.def yet
  [R: grep], so --check-headers would fail while commit 1 is open.
- The record as it now reads ((4)(a) to (c), (6), no (5)): Job B pins the raw character (`×1'0 /* '`,
  `#include×<a//b> /*`), the UCN (`\u00d7qqqq`, and h6's `\u{e9}R"("`), `'a'R"(`, `#warning R""(`, `#elifndef` in C++20
  (neighbour: the same program as `.c` in C23 verifies), `#if #cpu(x86_64)` directly and through `#define ON`
  (neighbour: a function-like macro with `#x`), with `größe`/`été` neighbours verified in C and C++. The
  `CAT(×__OPTI, MIZE__)`, `×__COUNTER__` and `éunix` pins are dropped with (5).

## Note for Job B's commit
The CR LF neighbour would be turned into LF by `* text=auto eol=lf` and would then silently pin nothing. Besides your
`-text` lines I intend a self-test in scripts/test_run_tests.py that asserts each CR/NUL file still holds its bytes.
