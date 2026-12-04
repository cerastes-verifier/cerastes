# Side sessions that block nothing: the EDG box session, the vlibc shim, the claims audit

Moved verbatim from `internal/handoff.md` (`git show 2bd31a32:internal/handoff.md`) by the re-plan of 2026-12-04.
The bracketed origin of each note is kept. Read the block your session needs; nothing here is read at session start.

## From handoff §4, pending side sessions (old lines 1025–1054)

**Pending side sessions** (none blocks another session; `plan.md`, "The order of what is left"):
- **The lint session S9** (owner, 2026-12-01, questions 408 and 409; `plan.md`'s row; at any time after Part W of
  M4.5e1e2, since the re-plan of 2026-12-01: it needs Part W's tools, not the rest of M4.5e1e2): lint
  only, no `src/`. The three older weaknesses at guard and amount sites (audit L3 of the fourth session, finding 7),
  the regrouping weakness still open at `alloc_struct_*` and `copy_arr_*`, and the partner-sum amount of question 357
  admitted with refusing twins and an audit read (the two tests under `internal/pending/m4.5e1e2c/` restored). Its
  tools are the ones Part W promotes (`scripts/lint_mutate.py`, `scripts/lintcmp.py`). **Part W added** (the owner confirmed
  them on 2026-12-02, "Follow recommendation" for each of questions 438 to 442; §8): question 439 first (a structure global's group in
  `program_start` restated consistently lints clean, and `program_start`'s facts are assumed), then 438, 440, 441 and
  442; `plan.md`'s row lists them. With them the row has taken in more than ten forms, so it is planned again before
  it runs (`plan.md`, "Against depth", rule 2). Its admission tests are named `test_admission_*` in
  `scripts/test_lint_viper.py`, so a fix sees which test to turn into a refusal. **Not taken in Part W, because its
  code was frozen for the one full check before the last audit's verdict** (the advisor; audit round LW3, a
  should-fix that is text only): the docstring of `test_433_the_combine_clears_a_witnessed_group_by_the_run_of_its_entrys_type_only`
  says "ten fixtures" (nine yielded twins) and that no real text decides the pinned run (the real-text
  `PartESrangeTests.test_one_receivers_requires_at_one_type_and_ensures_at_the_other_is_refused` does; record 0064
  item 17 has it right); LW3's optional additions: a twin of that partial restatement on fully emitted two-type text
  (the auditor's `restate-q` of `e1e2f_lw2_r3d_no_cross_c23`, built by `pinmut.py` in `internal/pending/m4.5e1e2f/audit-probes/LW3/`) and a
  `lint_mutate.py` class for it (no class generates it today).
- **The EDG box session** (§4.1, pending since M4.2c).
- **The vlibc `<stdlib.h>` shim session** (owner, 2026-11-09, question 170: "Follow recommendation using a vlibc
  session"). With clang 20 and 18, vlibc's `<stdlib.h>` shim meets glibc's declarations with an incompatible linkage
  through libc++'s `<coroutine>` (`reject_coroutine.cpp`'s `incompatible_linkage_specifier`; record 0053). A vlibc
  session finds the cause and fixes the shim; then the clang-20 profiles drop their exclusion
  (`scripts/ci_toolchains.toml`).
- **The claims audit is not done** (owner, 2026-11-04: "I can have the soundness auditor run in a different session"):
  a read-only soundness-auditor pass over `bb41d55..s6-tutorial`'s pages (`pages/tutorial/`, `pages/dev/`,
  `overview.adoc`), the policy-list diff and the website's paragraph, for statements that are false or overclaim about
  behaviour, trust or a result's meaning; its fixes are doc edits plus a rerun of the changed examples. [S6]


## From handoff §4.1 (old lines 1055–1072)

### 4.1 EDG box session (pending since M4.2c)

**EDG box session after M4.2c** (owner, 2026-10-22). The owner merged `0022` into the fork's `cerastes`
(`f0ed5525af`, which also brings upstream `main` `ec2f12cffa`, 11 commits after `21065e551e`) and M4.2c moved the pin
there (`check.sh` green, every `.vpr` byte-identical, the three #2656 tests added). Still to do on the box: (1) the full
suites at `f0ed5525af` in both 64-bit configurations (`changes,regressions,imported,edg,cwg,stdlib`; known `cwg1835`,
`cwg2881`), and whether `0022`'s `.rto` needs `edg_x86_32` overrides; (2) old §11 question 16: reproduce the C
enumerator-list typing on unmodified upstream and draft its bug file (no fork fix). Clean builds every run (memory:
stale binaries after a failed link). (3) **`#if`** (owner, 2026-10-23, M4.4b planning; old §11 question 32): EDG folds a
preprocessing expression with no diagnostic for an unsigned wrap (`#if 0u - 1 > 0`), and in C23 its signed overflow is
#61, a warning verify mode suppresses for bodies; nothing reaches the IL (`preproc.c:460-491`). A fork commit adds a
discretionary diagnostic, distinct from #61, for a preprocessing expression whose arithmetic wraps or overflows, with
`GH-*` tests and the full box suites before the pin moves; the cerastes driver then makes it an error in verify mode.
(4) **The upstream merge** (owner, 2026-10-29, M4.5b1c2 planning: deferred to this session rather than done at a
session start): the fork's `cerastes` is 29 commits behind upstream `main` (`a0325e00e6`, fetched 2026-10-30 at
M4.5b1c3's start); merge it
(never rebase), run the full suites on the box, then move the pin with `check.sh` green and the goldens' diffs reviewed.

## plan.md: the vlibc session

From `plan.md` as it stood before the re-plan of 2026-12-04 (`git show 2bd31a32:plan.md`), moved verbatim.

**A vlibc session** (owner, 2026-11-09, handoff question 170; any time, it blocks nothing): vlibc's `<stdlib.h>` shim
meets glibc's declarations with an incompatible linkage under libc++ 20 and 18 (record 0053). The session finds the
cause and fixes the shim; the clang-20 CI profiles then drop their exclusion.

## Added by the re-plan of 2026-12-04 (the re-plan of 2026-12-04; the consumer audit `internal/notes/consumer-audit-2026-12-04.md`)
- **vlibc's text about `realloc` is stale:** vlibc's `stdlib.h` (about lines 40-41 and 68-69) and its `CLAUDE.md` say
  `realloc` gets its contract in M4.5e2. Record 0065 items 23 and 24 moved to M8 by the consumer rule. The next vlibc
  session (or M4.6, which touches vlibc's headers) corrects the text in vlibc's own repository.
