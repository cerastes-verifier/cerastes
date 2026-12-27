# Audit C: Step 0's comparison (2026-12-26, 15:18Z to 15:39Z)

`S`, `W`, `L` (= `.claude/worktrees/m5b-lane`) as in common.md. My scratch: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/auditor/` (`probes*/`, `stderr.txt`, `coverage.py`, `lost.py`, `tagcheck.py`). [R] = run or read by me, [I] = inferred.

## Verdict
- **The table holds for the corpus [R].** No must-fail test verifies at the tip. No rejection of a test vanishes except the approved `reject_pragma_gcc_diagnostic.c`. The list of changed `expect:` lines is complete.
- **Nothing blocks the owner's question.** Its one new flip is row 6's second line.
- **The table is not complete for what the tip newly accepts.** Finding 1 is a form that is on no list and has no test. I found no wrong verification.
- **Findings 1 to 3 belong in Commit 1.** Findings 2 and 3 would turn its checks red.

## Blocking
None.

## Should fix (before or in Commit 1)
1. **The tip accepts two C++ forms that the pin refuses. No row, probe or test holds them.**
   - `T{{4, 5}}.a[i]`, an array element of a braced temporary. At the pin: `unsupported_expression`, `L/src/backend/encode.cpp:2753`.
   - `sizeof(T{{4, 5}}.a)`. At the pin: `unsupported_type`; the gate is `encode.cpp:18653`, `member_array_operand_ok`.
   - Cause: upstream `dba3b930f3`. il-analyst-2's build `pin_dba` alone accepts both [R]. T-U lists the commit, but only for overloads and traits.
   - It looks sound. About 30 wrong programs went through Silicon at the tip and each got its error: index bounds, wrong values, overflow, shift, division and conversion inside a folded element, `case` labels, array bounds, `sizeof` values. Dangling uses (`int *p = T{{4, 5}}.a;`) stay refused [R].
   - Owed: a must-verify and a must-fail test for each form (invariant 2), a line in row 14, and the page. `memory.adoc:537` says such a temporary inside a larger initializer "is not supported yet", but `int r = S{{1, 2}, 3}.a[1];` now verifies. (`.n` was already accepted at the pin.) The alternative is a refusal by name.
2. **`cerastes-annotation_substitution_error` loses every source test** (4 files now, 0 after the flips [R]).
   - `RealTagCoverageTests` (`scripts/test_run_tests.py:21181`) then fails until the tag is back in `SELFTEST_ONLY_TAGS` (`:20997`) [I, from the code].
   - `tests/README.md:564-567` and the comment at `test_run_tests.py:21354` become false.
   - The check of a lambda's own signature (`annotation_checks.cpp:865-898`) then has no test at all. The self-test hook fires only the two node branches (`:925`, `:930`).
3. **The flips need more than `expect:` lines** [R, runner code].
   - When `fnptr_typedef_repeated.c` moves to `negative/`, `_plain_first.c` and `_requires.c` have a dangling `twin:`, which is a header error (`run_tests.py:1046-1074`). All three need another positive twin.
   - `reject_pragma_gcc_diagnostic.c`, once `verified`, needs `native-ok` (`:927`) and an `error` twin in both modes (`:962`) [I].
   - The `c-only` reason and `Pins:` text of `reject_qualified_pointer_{init,arg}.c` ("has no EDG diagnostic") become false. So do the `Pins:` texts of the decltype, lemma and typedef files.

## Rules whose tests change (item 4)
- **Lost entirely:** the tag of finding 2; `unrecognized_gcc_pragma` (#1675 as an error, `--diag_error=161,1675`), so Part G needs one test that expects #1675, for example `GCC optimize`; record 0076's "the first declaration's contract is read" (744), now unreachable for these typedefs.
- **Lost in one variant:** `unsupported_annotation_expression` for an error node (8 other files keep the tag).
- **Thinner:** the qualifier rule in C23 keeps only the explicit cast (`reject_const_cast_launder.c`). `return pp;` from `int **` to `const int *const *` still reaches the encoder's refusal at the tip, beside warning #120 [R]. That would be the replacement test.
- **Thinner:** "a lemma's name is declared by something else" keeps 3 C++ runs and no C run. The unanchored-lemma rule keeps 18 of 23 runs.

## Completeness (items 1 and 2)
- **Coverage [R]:** every C and C++ test of this platform in the 14,297 discovered files was seen by a step that checks its outcome, in each of its modes. 25 sampled files, 18 of them new ones chosen for S14, S15 and the CI session, have non-empty output at pin and tip. `tests/long`, `-D` options and hooks are included.
- **One real gap, now closed by me.** The regeneration does not compare standard error, and the listing runs `.c` files in C23 only. A new warning in a `verified` or `error` test would have failed later, unseen here. I ran all 17,226 such runs through both frozen drivers without Silicon: exit status and output are identical except for the six `fnptr_typedef_repeated*` runs [R].
- **Why that mattered:** the tip has a new C++20 warning, #3618 "comparison between two arrays is deprecated" (`4803978d83`). No test triggers it, but a user will see it on a verified program. Add it to row 13 or 14.
- **The no-Silicon hook hides nothing I could find.** The readings and the refused pragmas are judged before the Viper is written, and Silicon's options do not depend on the front end.
- **Not compared by any step; say so in the table:** 12 macOS-only rejected tests (the table says 3); the script self-tests; `check_edg_config.sh`, `check_edg_options.sh`, `check_vlibc_headers.sh`; `run_contracts.py`; the docs build. The 1,321 `.vpr` tests do not use EDG.

## Causes (item 3)
il-analyst-2's report was not there when I closed. I ran its intermediate builds myself; which commit each label stands for is [I].
- Confirmed: rows 1, 3, 7, 8 and 11. Row 4 is `182106dd22` (drop the "(?)"; `95f0570b43` alone does not do it). Rows 5 and 6 flip between its builds `r0` and `r1`.
- Row 9: the first 744 commit (`dff5527ddb`) is enough. The other two are not needed for this C file.
- Rows 2, 12 and 13 match the raw differences. I read `250fb5d9c4`'s message for row 12 and did not isolate it by a build.
- Each new outcome is right for its program or a refusal. Row 9 refuses a valid program, as approved.

## Attempts at a wrong verification (item 5): none succeeded
1. `GCC diagnostic` over excess initializers, `'ab'`, incompatible pointers, a long string, a subscript, a bad paste: all still refused.
2. `GCC diagnostic` as the body of an `if` or loop, and malformed forms: errors reported. This machine's default gcc, g++, clang and clang++ do not take the pragma as the body.
3. `unroll` and `novector` away from a loop: only warning #607 at the plain tip, wrong checks still fail. The closed list must refuse them.
4. Array comparison: verdict right, new warning.
5. Finding 1's element form. 6. Its `sizeof` form.
7. Pointers into dead temporaries: refused.
8. Qualifier laundering by return, `?:`, initializer, assignment, in both modes: refused.
9. `__make_unsigned(int) x` as a local (1042): `x - 1` gives `overflow`.
10. Multibyte text, splices and trigraphs, `enum E : const unsigned char`, statement expressions, a redefined struct with another contract, marks on declarator lists: same outcome at both.

## Reproduced and not
- **Reproduced [R]:** the Viper trees, rejection records and readings, by my own comparison of the raw outputs; the front-end outcome of all 17,226 `verified` and `error` runs; the counts 71, 54, 17, 20 and 15.
- **Read only:** the 1,472/8/3 of `run_tests.py`, the oracle, the listing run, Silicon on `reject_pragma_gcc_diagnostic.c`.
- **Not determined:** the macOS outcomes (a run on macOS settles it).

## My deviations
- About 16 short Silicon runs, one at a time, went outside `memrun`: il-analyst-2's builds lack the no-Silicon switch and I noticed too late. Most of my single front-end probes were outside it too.
- The 17,226-run batch ran 8 at once, without Silicon, in the session's slice.
- One stray `cd /dev/null` failed without effect. One `rm` inside my scratch was denied; it was not needed and not repeated.
- Nothing of mine is still running. Nothing outside my scratch was written.

