# Counsel report 2: checkpoint before Commit 1 (M4.5e1f session 1), 2026-12-27 02:32Z

**Verdict: proceed after the changes.** I found nothing unsound. No `expect:` line changes outside F1 to F3, no golden changes, and there is one writer of `inhale` (`emit.cpp:551`, tagged).
Your three running items are not enough for the cut: one more lint suite is owed (finding 1), the case floor is one short (2), and four texts are behind the code (3 to 6).

## Before the cut

1. **Blocking: `scripts/test_lint_viper.py` has no whole run on the final lint.** The log (3,194 OK) ended 21:07:32 after 2,003 s, so it loaded about 20:34; `lint_viper.py` was last written 20:39:39, and the test file at 21:26 (the new `test_a_row_of_more_than_one_slot_is_not_admitted`).
   - edg-backend's pool leaves the three lint suites out (`edg-backend/selftests.py:22`), so nothing else covers this. The re-read's 40 tests cover two classes only.
   - Run it whole on the final files. Repeat `test_viper_tokens.py` whole too (63 s; `tok-fix3.log` also predates 20:39).
   - `test_lint_mutate.py` started 21:26:36, on the final files: valid when it ends green.
2. **Blocking: `scripts/check.sh:210`** `VIR_CASES_MIN=5545` -> `5546` (the self-test states 5,546 since `least_owned_range_two_cells_first_slot`).
3. **Blocking (false text): `internal/encoding.md`, question 1917's sentence** has the old rule. Replace from "in a function whose `requires` holds" to "with a cell:" by:
   > in a function whose `requires` holds of the lent range's fields two or more read ranges (`reads_range`, an element atom `reads(p[i])`, a string atom, a `reads` atom with an array part, counted once) or two or more `reads` atoms with a cell, whatever range is lent:
4. **Should fix: record 0081 item 3**, the same list: add "an element atom `reads(p[i])`" after `reads_range` (the code counts every `ReadsRange` site; the re-read's probe confirms it).
5. **Should fix: record item 1.** The printer now refuses more than the record says. Replace "**The printer refuses to write (an internal error) a statement with an inner bound below 1, or a number `<n>` it has already written in the method:**" by:
   > **The printer refuses to write (an internal error) a statement whose locals are not `lm__<n>`, `lw__<n>`, `lwj__<n>`, `lwl__<n>` over one number, a number already written in the method, a literal count or an inner bound below 1, a range whose count is not the guard's or whose lower bound is not one term, an operand named as a binder or as a least local, or a receiver that is not a marked row's over the statement's binders:**

   Then "alone holds these two" -> "alone holds these", and "the single writer and its two refusals" -> "the single writer and its refusals".
6. **Should fix: record item 7.** Two things the lint does are not in it (`element_row_at_offset`, your D5, is named nowhere in the record or encoding.md). Add at the end of (2):
   > The call that ends the reading takes the binding's amount as one whole argument (for a literal holder's dividend, the amount bound from it), and neither is assigned again before the call.

   Add at the end of item 7:
   > (6) Older text admitted with this commit, because T-S's row `element_array` needs tests: a row with exactly two binders of an element atom at an offset over a structure with an array member (`element_row_at_offset`), its count one slot; in a body, rule L1 ties its offset to the `requires` atom's.
7. **Should fix: record, T-A "Self-test".** "seven more change their text only" is now five: 1917 gave `rngd_two_reads_eat_entry` and `e2c3b3_loop_two_reads_eat_entry_fail` their base text back (9 old cases differ, was 11).
8. **Should fix: the "Parts" bullet.** The record goes in while item 4 still says every owned range. Add: "Item 4 is narrowed with Commit 2 (question 1918)."
9. **Note, staging:** the new files are `git add -N` and the two removed pins are unstaged deletions. Stage contents and deletions, then check `git diff --cached --stat` against the 113 files. No Claude trailer (CLAUDE.md wins over the harness's reminder).

## 1. Evidence: what is stale and what is not

**Need not run again (text identical):**
- *Silicon set and smoke sweep on a1.* a2's 34,652 files equal a1's (0 differ), and the last condition leaves the 248 files of the new tests and V-A and the 24 T-S files identical (`il-analyst/i4/proof-r2.log`).
- *V-A:* 20 restored, 17,202 identical, 0 failed on a2. *Rejections:* identical, tags and raw texts.
- *Regeneration.* `ranges < 2 && cells < 2` is true only where the old condition was; I checked both forms. It can only switch a statement off, so no new audit is needed.
- *The new self-test case:* through Silicon, 1 passed. *The pin:* the base's text in both modes, so its base runs count.
- *Battery:* 16 files, 6,609 mutants, 0 clean, begun after 20:39.

**Must finish or repeat:** a2's corpus lint and token corpus (running, both logs still empty); `test_lint_mutate.py`; finding 1; and on the final tree the self-test, its lint, `format.sh --check`, `--check-headers`, `build_docs.sh` and `check_doc_examples.py --html` (the page changed at 21:21, after a2's docs build). Your 02:28 order for c1 covers these except the self-test lint and finding 1.

**Acceptance:** each built shape has a positive, a false-check twin and a given-away twin on disk; the predicate program has no given-away twin, but it is the scalars shape in another mode. The 12 unreported probes are explained and must be named in the closing list, since the acceptance line says "every".

## 2. Deviations and questions

- **1917 is yours** (fails closed). T-S row 4 and §5 say a shape over the time rule keeps the first slot, is pinned and goes to `m8.md`; the owner approved both. It still narrows his answer to 1900, so give it to him in full at the close: which correct programs stay refused, the times, the home. Say also that two read cells beside a local array were never measured (switched off on the owned-range result), and that the C pin covers two ranges only; the cell forms are pinned by self-test cases.
- **1916 and 1918** are logged as the sources show. 1918 does not touch this commit.
- **Not logged as deviations; add:**
  - D9: the Silicon set ran on this workstation, not on the old computer (plan §0, §6). It leans against the new binary, so the result stands.
  - D10: the trial merge ends in STOP, "INSIDE function main" of `selftest.cpp`; you ruled it an append point (the list of case groups). I agree, but the plan calls a conflict inside a function body a stop, so it belongs in the list.
  - Audit A's two stray files in the worktree's root, removed at 00:07Z.
- **1916 to 1918 are not in `internal/questions.md`, nor 1917 in `m8.md`,** though the record cites both. The plan puts them at the close; if the session ends at this split point, they must be in first.

## 3. The record against the code

Items 2 and 3 match `keeps_share`, `fn_keeps`, `least_here` and `least_share` apart from finding 4. Item 1's formula matches the printer; findings 5 to 8 are the rest. Item 1's proof is untouched by the later changes.

## 4. The commit message

Not true as worded: the rule goes by function, not by "after", and the exceptions are missing. Use:

> In a function that calls one which keeps a share, a read lend of a range at a call takes the least share over the range (record 0081 items 1 to 3, 7), by the encoder's first tagged inhale. The first slot stays in dispatchers, in kept walks, for const arrays and literals (session 2), and where the function's requires holds two or more read ranges or read cells of the field (question 1917, by the time rule; pinned, M8). Copies and loops are not in this commit.

**Note, the Memory page:** its list of limits leaves out one form that `may_be_read_only` also keeps at the first slot. After "for a `const` array lent to a call" add ", for a pointer variable lent in a function that uses a `const` array or a string literal".

## Checked

Read in the sources: the diffs of `lower.cpp`, `lowered.h`, `emit.cpp`, the older self-test files, encoding.md, the page and check.sh; the lint only as the three fixes' diff. Every changed `expect:` line. Audits A, L and the re-read; the logs named above; the file times.
From reports, not checked: Audit A's reading of Silver and Silicon, the smoke sweep's raw outputs, the timing tables beyond the last lines of `orch/s1`, `lint_mutate.py`'s classes.

## Needs

The four results still open: `test_lint_viper.py` whole, `test_lint_mutate.py`, a2's corpus lint and token corpus, and c1's repeats. If all are green and findings 2 to 8 are in, commit; no second call to me is needed.
