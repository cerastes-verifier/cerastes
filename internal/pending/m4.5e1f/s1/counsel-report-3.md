# Counsel, checkpoint before Commit 2 (Part D, order D narrowed), 2026-12-26 NY

**Verdict: proceed after the changes.** The code is ready: no blocking finding in source, tests or `expect:` lines. Before the cut: the running items below green, and text findings 1 to 3. Findings 4 to 7 are small; take them in the same edit.

## Before the cut

**Running items (blocking until green).** `S/orch/lintfinal2.txt` had only `tokens rc=0` when I read it; it must also show `lint_mutate rc=0`, `lint_viper rc=0`, `files unchanged`. `auditor-report-DL.md` did not exist, and the commit message already states its result: cut only when it is back with nothing unsound or blocking. edg-backend: the corpus lint, the self-test's lint, the static stages. After the text edits below, repeat the docs build and compare the commit's tree with e2: only `.md`, `.adoc` may differ.

**1. Should fix: record 0081 item 7 (4) claims more than the lint does.** Its new text lost "for an offset call". `lint_offset_calls` iterates only `_offset_callee_ranges` (K not zero, `lint_viper.py`, "A callee with none is never the gate"); a structure range at offset zero in the old order lints clean. No soundness content (rows only move), but the record must not promise the check. Replace (4) by:
> (4) Order D: for a range at an offset in the callee's `requires`, `lint_offset_calls` and `call_mutants` read an owned atom's group by its element: over structures, rows and matrices (leaves under `member(..)` or with inner binders) from its first marked row, above the shape row, and a marked row behind the shape row is refused; over cells as before, and a marked row before the shape row is refused. The order of a range at offset zero is not read by the lint: the self-test's `orderd_*` cases and the tests of F4 and F5 pin it.

Commit message, same reason: "The lint reads a call's rows by the callee's element." becomes "At a call of a range at an offset the lint reads the rows by the callee's element."

**2. Should fix: question 1918 is not yet fair to the owner.** Four gaps in `internal/questions.md`:
- "The gain ... exists only for" is not exact: F7 is a gain over cells that (B) gives up (the record says "almost nothing").
- It does not say that under (B) later errors stay hidden over structures, nor what (C) means.
- Audit D (S1) named a fourth form, which would keep every later error and still give F4 to F6 one error. He was never told of it.
- "To go to (A) later is one condition with its tests" is too cheap: the lint now refuses the (A) order over cells at an offset, and the record, two pages and about 190 more self-test programs (354 against 167) move too.

Replace from "The gain, one error" to the end by:
> The gain, one error instead of two, exists for ranges of structures, rows and matrices, whose rows carry two texts; over cells both rows print one text already, except beside a separation row (F7). Options: **(A)** order D for every owned range, as first built: F4 to F7 print one error each, and later errors are hidden over cells too; **(B)** only for structures, rows and matrices (recommended, **built**): F4, F5 and F6 lose their duplicate line, F7 (a `strcpy` test, approved in 1904 to lose one) keeps its two errors, cells keep every later error, and over structures, rows and matrices later errors are still hidden until the call is mended; **(C)** no order D: nothing is hidden, and F4 to F6 keep two errors for one mistake; **(D)** the old order everywhere, and the driver leaves out a marked row's error where the same atom's shape row is reported at the same call: F4 to F6 print one error and nothing is hidden, F7 keeps two (named by Audit D; not tried, and not among the options he was sent). (B) builds less than his answer to 1901 ("Build it"). To go to (A) later: the condition `owned_first` in `call_atoms`, the lint's reading over cells, the self-test's indices, F7, `range_later_error_cells.c`, the record and the pages.

(D) is information for his review, not a reason to hold the commit.

**3. Should fix: three texts cite files that are not in the repository.** `internal/pending/m4.5e1f/` holds `planning/` only; question 1916 and `m8.md` cite `internal/pending/m4.5e1f/s1/counsel-report-1.md` and `.../s1-time.md`, question 1917 cites `s1-time.md`. This commit is a split point, so put those two files in it (with the audit reports if you copy them anyway).

**4. Note: record 0081's header** still says only "**1901** order D is built" and "F1 to F7". Add to the Status line: "Amended with Commit 2: item 4 narrowed to structures, rows and matrices (question 1918); F7 does not flip."

**5. Note: record 0061, line 30 and line 98** (question 242) read as order D for every `owns_range`. Add "(structures, rows and matrices: record 0081 item 4)".

**6. Note: `memory.adoc`.** True as far as it goes; an array of matrices prints a third text (`array_rows_param_depth3_calls_wrong.c:56`). After "(every cell of every row)" add: `, for whole matrices in "(every cell of every row of every matrix)"`. `error-messages.adoc` is right.

**7. Note: `W/build/cerastes`** was rebuilt at 22:24, during this read. I did not compare it with `frozen/d2`; the evidence above does not rest on it.

## The four questions

**(1) Stale evidence: none found for the source and tests.** W's `src`, `include` and `tests` equal d2-wt's, last edited 21:22, before `frozen/d2` (21:37); V-D, the rejections, the 42 test runs and the 160 Silicon runs used that binary. e2-wt equals W whole. W's `scripts` differ from d2-wt's only in `check.sh` and the replaced `part_c` fixture. The battery (21:59), the weakenings (21:51) and the lint over the self-test (22:05) ended after the last edit of `lint_viper.py` (21:49:22); the tokens run that predated it is repeated on W, green. The re-read of Part D used the same binary as `frozen/d2` (md5 32ffb635, compared).

**(2) Documents:** items 4 and T-A of 0081, 0060 item 8 and `encoding.md` match `owned_first` and `leaf_text`; the re-read's F2 to F4 are all in. 1916 matches its test, and its default (b) is right, since the 15-minute rule cannot cover an `expect:` line. 1917's times match `s1-time.md` and the re-read's R1. `m8.md` is true. Exceptions: findings 1 to 5.

**(3) (B) is handled as the rule asks.** Fails closed. By your log it was asked by push and in text at 01:46Z, unanswered at 02:01Z, built and logged. The only removed `expect:` lines are F4 (one), F5 (one), F6 (two), each as 1904 lists; the code of those files is unchanged below the comments. F7 is untouched. The four other edited tests change comments only. The self-test's changes are index and count only, `permission` throughout, within the plan's section 2. No golden file changes. No new `inhale` or `assume`.

**(4) The status entry must say:**
- 1918 first and in full: built on silence, it builds less than his answer to 1901, F7's approved flip was **not** taken, what (B) still hides, and option (D).
- Acceptance "F4 to F7 at one error each" is met for F4 to F6 only; V-D is 174 programs, not about 720. Both are deviations, with 1918 as the reason.
- The texts that changed without an `expect:` change: 6 tests gain the member or cell suffix, 1 (new) hides a later error.
- The lint does not read the order at offset zero; a guarded range at an offset is refused by the lint (older, fails closed, no test).
- The part_c fixture was replaced, and why.
- 1916 goes into the handoff's section 8 as open, needed before session 2's loop code; 1917 and 1918 are listed for review.

## Checked
Read: the diff of `lower.cpp`, the self-test files, all tests, the lint and `lint_mutate.py`, the documents and `check.sh` (floors 5555 and 1717 match the d2 self-test); Audit D, its re-read, the six reports; file times; tree comparisons.
Taken from reports: the raw Silicon outputs, `unorderd.py`'s result, that the push was sent and its wording. The lint's soundness is Audit DL's; I read it for scope only.

## Needs
The running items. If they are green, DL has nothing blocking and findings 1 to 3 are in, commit; no second call to me is needed.
