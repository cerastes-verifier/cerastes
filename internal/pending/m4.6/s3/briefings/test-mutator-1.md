# test-mutator, M4.6 session 3: the 597 lift's tests, then Part V V1's tests

Read first: `build/m4.6/s3/briefings/common.md`. Then `tests/README.md` (the `expect:` grammar); record 0075 items 12
to 14 (and 3 to 7 with "As built"); record 0061 item 1's table; the plan's §4 Part V test list; S61's report
`internal/pending/m4.6/s1/il-analyst-s61-report-1.md` section (c) and its fixtures
`internal/pending/m4.6/s1/s61/fixtures/s61_c_*.vpr`; `internal/pending/m4.5f3/planning/ports.md` section 3 (the
VeriFast originals; `test()` with `buffer2[5] == '!'`). **Your files:** `tests/` (`viper-smoke` included), the doc
examples, the harness (`scripts/run_tests.py`, `scripts/test_run_tests.py`, its tables), `scripts/viper_mutate.py`.
Role name: `test-mutator`. Machine share: **0 now** (write only: no run until the orchestrator gives you a frozen
build and the runner); 5 when running.

## 1. The 597 lift's tests (first)

The lift (record 0075 item 14; questions 597, 603): a `cerastes_forall` under `!`, as the right operand of `||`, is
accepted in a read `pure` function's `ensures` and nowhere else; `r == cerastes_forall(...)` stays refused. The exact
accepted shape comes from the design files `build/m4.6/s3/part-q-encoder.md` and `part-q-vir.md` (being written now:
read them when they exist; until then write the list). Write the list first,
`build/m4.6/s3/test-mutator/part-q-tests.md`, then the files (`tests/memory/forall_not_*.c` or the directory the
existing `forall_*` tests use; C and C++ where both apply):
- positives: a user `pure` helper with both `ensures` proved by its own recursion (S61 (c)'s `bytes_equal`), a caller
  that uses the converse (`CERASTES_CHECK(eq(x, x, 0, n))` from a range; a caller that learns from `!eq(...)` that the
  ranges are not all equal), a user `memcmp`-like and `strcmp`-like function over the helper (the S61 (c) bodies);
- must-fail, one cause each: a helper whose converse is false (it must fail at that `ensures`), one whose body reads
  outside its held range under the negation, a caller that claims the converse's conclusion without it, and one per
  new row the design lists;
- pins (one per position still refused, with its message): `!cerastes_forall` in a `requires`, in an ordinary
  function's `ensures`, in a predicate, a lemma, a loop invariant, a `check`; as the left operand of `||`; alone (not
  under `||`); `!!`; `r == cerastes_forall(...)`; in a `pure` function that owns rather than reads (if the design
  refuses it).

## 2. Part V V1's tests (after 1; plan §4, about 75 files with V2's)

`tests/vlibc/string_*.c` and `.cpp` twins through `<cstring>`: each of the six called from an array, a range parameter
and a string parameter (where it takes one); `memcpy` into an uninitialized array and the port's read after it
(`buffer2[5] == '!'`); `strlen` after `strcpy` **with no user `check`** (question 616: `strcpy`'s `ensures` restates the
terminator); `memset` then a read (every `c` class: 0, a negative, 128 to 255); `memcmp` and `strcmp` used both ways
(`== 0` and `!= 0`; `strcmp(s, s) == 0` needs the converse); overlapping `memcpy` and `strcpy` (must fail
`permission`); a short destination; an unterminated `strlen`; pins: a byte-range argument that does not point to plain
`char` (`int a[4]; memcpy(a, b, sizeof a)`: tag `byte_range`, M8), a user declaration with `restrict` (M8), a user
definition of a reserved name, a call of `strcat` (`call_without_contract`). A caller that makes two string calls over
the same arrays is split into one caller per call (the pinned performance limit, question 614) unless the orchestrator
says otherwise; `strcmp(a, b) == 0 && strlen(c) > 0` is written once (the lint refuses it until the lint-owner's fix
lands). S61 (c)'s fixtures enter `tests/viper-smoke/memory/s61_c_*.vpr` (the two slow failing twins, 97 s and 46 s,
get a timeout line or stay out: say which). Write the list `build/m4.6/s3/test-mutator/part-v1-tests.md` first and hand
it back (report 1) before writing the files; V2's tests (`string_src_*.c`, item 15's twins) come later.
