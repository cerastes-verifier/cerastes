# lint-owner-b, report 1: the three points of Re-read L2, and its note 5

**Outcome: all four built, each with a test that fails without it and a mutation class or case. Both suites green, both final corpora clean.**
Marks: [R] read or run this session, [I] inferred.

## Before anything else
`788cb96544` ("M4.7 Part L ...", 23:52 local, 04:52Z) was committed while my `test_lint_mutate.py` run was still going (it ended about 04:54Z). The four
scripts and `scripts/testdata/q76_pairs/` in HEAD are exactly what the run then proved green: the worktree equals HEAD, and my patch, taken before the run,
did not change after it [R]. So nothing is owed to the commit; do NOT apply `part-l-lint.patch` on top of HEAD.

## The fixes (`scripts/lint_viper.py`)
1. **Blocking item.** `lint_place_lists`: the plain instance beside an instance over a place is over `null`, or over a formal or a result of the method that is
   no pointer of one of its places; anything else is refused ("... holds the liveness of `n`'s own block: record 0076 item 14"). `sink_self_line.vpr` and
   `sink_self_clause.vpr` are refused [R].
   **The encoder cannot write it:** `nodes(*n) && nodes(n)` is the front end's error #167 (`node **` for `node *`) in c23 and c++20; `nodes((struct node *)n)`
   is `cerastes-unsupported_expression` [R: `lint-owner-b/probe/`]. So only a changed file could have it.
2. The counted leak rows' map entries are `assert.failed` / `leak` again. `leak_category.vpr` is refused [R].
3. `ghost_per_value` (new): two values of places take two ghosts in `f__wf`'s guard rows. `guard_other_place_ghost_self.vpr` is refused [R].
4. `EMPTY_IF_RE`: `[^{}]*` for `.*`. No emitted file changed its verdict [R: corpora below].

## Tests and mutants
- `test_lint_viper.py`, `InstanceListTests`: 4 new tests. Against the lint as it was, all 4 fail (10 failed subtests) [R].
- `lint_mutate.py`: new classes `pair-leak-category`, `pair-guard-ghost`, `pair-cell-row-apart`; `place-second-instance` gains a form with the liveness line.
  New lint refuses all; the old one let through 40 of 40, 4 of 4, 9 of 9, and 1 of 20 of the new form (the blocking hole) [R: `lint-owner-b/kills.py`].
  The older bare form of `place-second-instance` could not have found it: it has no liveness, so another rule refused it.
- New fixture `q76_pairs/pred_pair_swap.vpr{,.map}` (two places with getters, emitted from `pred_pair_swap.c` through the hook; map paths made
  repository-relative). It is from a C test, not a self-test case.
- `test_lint_mutate.py`, `PairClassTests`: **one assertion changed.** A mutant that changes only the map (`retags`) is now asked to change the map, not the text.

## Proof [R: `lint-owner-b/final.txt`]
- `$S/l2/st`: 5,200 files clean. `$S/l2/vpr`: 15,534 files clean (8 jobs).
- `test_lint_viper.py`: 2,899 tests OK in 7 shards. `test_lint_mutate.py`: 135 OK. `test_viper_tokens.py`: 121 OK (1 skip). `test_lintcmp.py`: 13 OK.
- Audit L's 303 mutants: 299 refused, the same 4 accepted (`d1_pos`'s loop rows, its item 5).
- Re-read L2's `mut.py` over its 13 files, lint before and after: nothing newly accepted; 17 newly refused (16 category changes on counted leak rows, and the
  plain instance over the cell's own pointer in `pred_place_sink`).

## Patch
`$S/part-l-lint.patch` is replaced: the full lint diff against `refs/tmp/m4.7-s6-ct`, 32 files, applies to it and gives the worktree's files
(sha256 13f96bb8fa40e71b...). `git apply` reports trailing whitespace in the emitted fixtures; that is the emitter's text.

## Not run
`check.sh`; any Silicon run (the lint needs none; the probes used the hook).

## Housekeeping
- My first swap emission landed in the worktree root (default `--keep-vpr` path); I moved both files to `lint-owner-b/probe/` at once.
- `internal/pending/m4.7/s6/` is untracked in the worktree and is not mine.
- No process of mine is left [R: `ps`].
