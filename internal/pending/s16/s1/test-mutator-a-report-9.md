# test-mutator-a2, report 9 (S16 s1, lane A): the static-carrier pair and two row mutants

**Outcome: the pair is in the lane and behaves as required on a2 and base; both row mutants miss their `expect:` line.
`--check-headers`: "11046 of 11046 headers ok, 0 orphan golden files, 1 skipped".** [R]

## Pair (`lane-a/tests/memory/`, both modes; `pair-a2.tsv`, `pair-base.tsv`)
| file | a2 | base |
|---|---|---|
| owning_cover_body_static_carried.c | verified | verified |
| negative/owning_cover_body_static_carried_freed.c | `permission` @ L22 | **verified (wrong)** |

- Positive: gcc, g++, clang, clang++ `-Wall -Wextra -Werror -fsyntax-only` pass. native-ok through the harness not run.
- **One correction, mine (question 160, written in both headers):** my first draft freed `o->q` only after the branch
  returning `&s`, so that path leaked `o`'s block: `leak` on a2 and on base. The free moved above the branch. The first
  outputs are kept in `pair-*.first-draft.tsv`.

## Mutants: the closure site's return rows under `false` (c23, direct Silicon, one run each; `test-mutator-a2/mutant/`)
`mut.py` turns `(!(Q == null)) && (!C)` into `(!(Q == null)) && false` in `assert` lines: 26 lines each (13 per return).
| mutant of | Silicon | its `expect:` line |
|---|---|---|
| static_carried_freed (a2 text) | **verifies**, 0 errors | missed (`permission` @ L22): the twin kills it |
| owning_cover_mixed_body_interior | **1 error: "Postcondition of f_make__0 might not hold"**, insufficient permission to the block's `tok` under the routed read (program.vpr:51) | missed (`permission` @ L26) |

For the mixed one, the map entry of line 51 is `internal check: Silicon's own check of the postcondition of make` [R: the
`.vpr.map`], so through the driver it would be exit 3, not `permission` [I: the driver was not run on a mutant]. So that
test notices the mutant only because the contract states `!C ==> clause`; a `static` carrier states `true`, and the new
twin is what notices it there.

A first pass of each mutant turned every row under `!C` off (40 and 27 lines, the `owns(*r)` rows too): same verdicts.
Not run: the mutation lane proper (after Commit 1); c++20 mutants.
