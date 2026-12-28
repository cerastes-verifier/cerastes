# test-mutator-b report 2 (S15 session 4, briefing 2 step 2: Part S on the built code; 06:40Z 2026-12-28)

Outcome: no wrong program verifies. Part S's tests are in the worktree (12 positives, 46 negatives under `tests/memory/str_result_*`) and pass on frozen/s1 (8528e245896a) in every mode;
T-F's Part S pins pass with their `expect:` lines unchanged (264 files; the T-F run with the last four order files: 610 passed, 0 failed, `CERASTES_TIME_SCALE=3`, load 50 to 77) [R `test-mutator-b/logs/tf-run.log`].
`run_tests.py --check-headers` on the worktree: 15622 of 15622 ok [R]. No existing `expect:` line touched. Counsel calls: none. No process of mine left.

## Corrections to the new tests after the first run (question 160); in none was the tool wrong [R `logs/s-run1.log`, `s-run2.log`]
1. `negative/str_result_no_null_test.c`: a SECOND error at the same line, `permission` (the callee's requirement for the null pointer), beside `out-of-bounds`: the expectation was incomplete; line added.
2. `negative/str_result_reject_loop.c`: my loop had no measure, so `missing_decreases` came first: program fixed, expectation unchanged.
3. `negative/str_result_heap_wrong.c` (new): my program leaked on its null path (`leak`, right): program fixed, `permission` unchanged.
4. Six positives had no `error` twin (the header rule, not a proof result): added `bodyless_wrong`, `chain_wrong`, `cpp_wrong`, `heap_wrong`, `loop_wrong`, `order_wrong`.
5. `str_result_order_forms.c` (five spellings in one file) exceeded 300 s in C++ under load: split into `order_forms` (`>=` both ways) and `order_strict` (`<`, `>` both ways).
6. One array-root tie among the positives (`find`'s `from_array`, now `char buf[4]`); `tail` and `bodyless` use literals, `write_through_array` is dropped (it had passed).
The advisor's four drafts are in and were refused as pre-registered (`reject_no_local`, `reject_assign_compare`, `reject_conditional_init`; `cerastes_strlen(p)` is `reject_strlen_local`); `const char *p = find(s, c)` over a `char *` result is `str_result_find.c`.

## Times (wall, one run per mode, load 40 to 77 from other sessions) [R]
- Slowest Part S: `heap` 67 and 69 s, `find` 61 and 66 s, `heap_wrong` 25 and 40 s, `no_null_test` 30 s; every other under 31 s. All under 120 s.
- Cost to note: the five-spelling file took 140 s (c23) and 355 s (c++20) ALONE (`test-mutator-b/probe/`), though each spelling alone takes 8 to 18 s: several tied calls in one file cost far more than their sum. A heap root costs as much as an array root (about a minute).

## T-F, Part S rows
All pins of `t-f.md` that are not Part P's (`str_reject_*`, `const_conv_reject_strchr.c`, `const_conv_find_*`, `heap_char_*` with a string call, `tests/vlibc/*string*`): pass, tag and line. No flip. Texts were not compared.
Base pins near the 300 s limit under that load (not this session's change [I]): `tests/vlibc/negative/string_n_src_strncmp_past_n.c` 308 s (c23).

## Also
- Includes `<stdlib.h>` (for the C++ library session): `str_result_heap.c`, `negative/str_result_heap_wrong.c`.
- `tests/README.md`'s `memory/` row does not name `str_result_*` yet (yours, or say and I add it).
- My first solo rerun was cut by my own `timeout 590`; its orphaned cerastes and Silicon (pids 1709966, 1710435, cwd `s1-wt`) I stopped. My copies in `s1-wt/tests/` are removed.
- Part P drafts are at the record's final text (10 positives, 49 negatives, one header), parsed warning-free, NOT run: new `store_both`, `lend_owns`, `lend_other_block`, `reject_offset_designation`, `reject_ordering`, `reject_inline_variable`,
  `reject_inline_local`, `reject_template_local`; `cast_store_const` is `*cp = 1`.

## Next (when resumed)
Step 3: T-F's Part P rows and step 4, Part P's runs, when edg-backend's third report is there; then steps 5 and 6.
