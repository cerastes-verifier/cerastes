# test-mutator-a2, report 10 (S16 s1, lane A): the mutation lane, stopped before the end

**Outcome: 255 of 645 group-1 mutants ran (10 killed, 245 survived); group 2 (547 mutants) not run. All the contract
clause rows but two are killed. Survivors: whole families of single return rows, the changed leak rows of a bodied
`make`, and two clause rows. No survivor is closed by a run twin: three leak twins are drafted, unrun.** [R]

Binary-independent run: the kept Viper of `frozen/ab1` (`test-mutator-a2/mut-vpr`) and of `frozen/base`
(`mut-vpr-base`), 28 must-fail tests (25 new, the 3 V-A negatives, `mf-all.txt`), c23, direct Silicon, one job, one
flock per run. 22 base runs: each unmutated file gives the test's expected errors. Stopped with SIGTERM at a mutant
boundary; no java or z3 left, slot free.

## Group 1: what it is
Check rows of a test's ab1 Viper that **differ from the base's** (271 rows, `difflib`; 645 mutants of 7 classes). Rows are
grouped into 159 roles (class, row text with the pointer folded); a role stops at its first kill. I narrowed
`guard-true` on `assert` rows to 2 instances a role (unrun so far).

| class | roles | killed | survivor | partly run / unrun |
|---|---|---|---|---|
| clause-dropped `ensures` | 11 | 9 | 2 | |
| assert-dropped | 55 | 1 | 52 | 2 |
| guard-true, conjunct-dropped, bound-widened, amount-raised | 93 | 0 | 0 | all unrun |

Kills (10): the clause under `!C` and the uncarried clause (`mixed_body_caller_leak`, `leaf_leak`, `mixed_nobody_leak`,
`route_member_free`, `false_check`, both `cover_read_nobody_*`, `carried_drop`, `wf_two_fields`), and the token row of
`owning_cover_body_foreign`.

## Survivors at the rows lane A changed (names in `test-mutator-a2/groups.tsv`)
1. **Return rows, one dropped at a time (the 52):** static carrier 13 roles (`static_carried_freed`, the 3 V-A tests);
   owning-parameter carrier 12 (`carried_freed`, `carried_leak`); mixed 12 (`mixed_body_caller_leak`, `_interior`);
   uncarried 10 + 2 (`foreign`, `param_unheld`, `param_caller_leak`, `route_unheld`, `static_written_interior`).
   [I] Co-reporting: several rows of a site fail with one (category, line), so dropping one keeps the error; the row texts
   are those of every block site, only the guard is lane A's. [R, report 9 and advisor] the site's rows all under `false`
   are killed for the static carrier (`static_carried_freed`), the parameter carrier (`carried_freed`) and seen for the
   mixed one. To list as older text, not to twin one by one.
2. **Leak row of a bodied `make` dropped:** routed cover (`route_unheld`), mixed (`mixed_body_caller_leak`,
   `_interior`), uncarried (4 tests). No test expects a leak **inside** such a `make`. **Not equivalent: open.**
3. **`ensures` of a bodied function with no caller:** `cover_read_body_cell_wrong`, `owning_cover_body_route_unheld`.
   Shown equivalent for these tests [I]: only a caller assumes the clause; in the body it is Silicon's cross-check of the
   return rows (map category `internal` on the one I read, mixed L51).

## Twins drafted, not run, not in any tree (for survivor 2; Commit 1m)
`test-mutator-a2/drafts/negative/`, generator `draft_leak_twins.py`: each adds a `malloc` the body drops, `leak` at
`make`'s closing brace: `owning_cover_body_param_other_leak.c` (L21), `owning_cover_mixed_body_other_leak.c` (L30),
`owning_cover_body_route_other_leak.c` (L31). Unchecked: headers, verdict, that each kills its leak-row mutant.

## Resume (session 2)
```
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/lane-a && . build/env.sh && \
  python3 -I ../test-mutator-a2/mutate_a.py run1 6000      # skips what mut-g1.jsonl holds; 390 mutants, fewer with kills
python3 -I ../test-mutator-a2/summ.py                      # counts and groups.tsv
python3 -I ../test-mutator-a2/mutate_a.py run2 6000        # group 2, if wanted
```
Needs `lane-a/tests` and `lane-a/scripts` (`L` in `mutate_a.py`), `mut-vpr/`, `mut-vpr-base/`, `mf-all.txt`; no cerastes
binary. If the lane worktree is removed, point `L` at the tree that holds the same test files (lines must not have moved).
About 10 s a mutant alone, up to 45 s on the V-A files: 1 to 1.5 h for the rest of group 1.
