# Audit TL B3: the three carriers (record 0082 item 11), mutator-car

C = `S/mutator-car/` (`src/`, `vpr/` emitted with the no-prover hook from W's build of 10:07, after il-analyst-l3's two steps;
`plants/`, `out/`, `plant_two.py`, `plant_sib.py`, `verdict.py` = mutator-f1a's copy). All text c23; planted line = line of the
`.vpr`. No file of the tree was changed. 7 Silicon runs, one at a time through `memrun`; load average 66 to 85.

| fault | file, planted line (change) | test | outcome before -> after | lint on the planted text |
|---|---|---|---|---|
| (1) sibling leaf in an `ensures`, trigger and read | `two_value.vpr` L66 (clause), L116 (return row): the `{ x }` set dropped, both reads of x -> y; `__wf` L135-137: `m0_post` -> `m1_post` (L137's doubled set dropped) | existing `negative/forall_struct_two_leaves_value.c` (`set_two`), `postcondition @ L28` | reported -> verified: **carrier** | clean |
| (2) one read of a two-leaf clause at the other leaf, both sets stay | `two_value.vpr` L66, L116: the left read of `p[i].x <= p[i].y` x -> y; `__wf` L136: its trigger set `{ m0 }` -> `{ m1 } { m0 }` | the same test | reported -> verified: **carrier** | clean |
| (3) binder-free `p[r].x` at `.y` | `sib.vpr` L70, L92, L192: `loc(member(loc(block_of(p), offset_of(p) + res), 0), 0)` -> `.., 1), 0)` | **proposed** `pick_sib` (scratch `src/sib.c`) | `postcondition @ L30` -> lost (L40 stays): **carrier** | clean* |
| (3) binder-free `p->x` at `->y` | `sib.vpr` L139, L160, L221: `loc(member(p, 0), 0)` -> `loc(member(p, 1), 0)` | **proposed** `first_sib` (the same file) | `postcondition @ L40` -> lost (L30 stays): **carrier** | clean* |

- Outcomes were registered in `S/mutator-car-state.md` before the first run; every run matched.
- (3): the `__wf` ghost ties of the binder-free read (`hvq_..m0_post(..) == hv_..`) were left on leaf 0: no assert consumes them.
- *Lint: clean on all four rows at `lint_viper.py` sha256 4deadba89030b7ce and 497474f45c987c7c. See "Lint, mid-edit" below.
- No existing must-fail carries (3): in `forall_struct_unindexed_wrong.c` the sibling `y` is unconstrained, so each function still
  fails; `bad_item` of `two_leaves_caller.c` (`h->top` -> `h->cap`, 3 -> 4) only widens the range (by reading, not run).

## Landed for (3) (approved by the orchestrator, as a file of its own); supersedes the two "proposed" rows above
`tests/memory/negative/forall_struct_unindexed_sibling_wrong.c` (new, `git add -N`; twin `tests/memory/forall_struct_unindexed.c`),
`// expect: error postcondition @ L32` (`pick_sib`) and `@ L42` (`first_sib`), c23 and c++20. No other file of the tree touched.

| fault | planted line of its c23 Viper (`C/plants/final_sib.vpr`) | before -> after | lint |
|---|---|---|---|
| `p[r].x` read at `.y` | L70, L92, L192 | `postcondition @ L32` -> lost | clean |
| `p->x` read at `->y` | L139, L160, L221 | `postcondition @ L42` -> lost | clean |

- Both planted in one copy, one Silicon run: verified (9.9 s wall). Each form alone: the two rows of the first table.
- Frozen base (`S/frozen/base`, c23 and c++20): rejected, `cerastes-forall_function` at L28 and L38 (`le_at`, `le_first`).
- W's build: `run_tests.py -v -j 1`, the file alone, PASS in both modes, 25.2 s wall for both, load 59 -> 58.
  mutator-f1a's runner started a few seconds before mine, after my `pgrep` in the same command: two ran at once for about 25 s.
- `--check-headers`: 14916 of 14916 ok, 0 orphan golden files, 1 skipped.
- Silicon runs in all: 8 (not counting the runner's two).

## Lint, mid-edit
At `lint_viper.py` sha256 ad5b998b7f2bf0a5 (saved 10:18:14 by lint-owner2) the framing rows of the binder-free reads were refused
("the consequent of a leaf's framing row is `false` or an `||` of tests of one element slot"), on unplanted text too (`C/out/lint3-sib.txt`,
`lint3-proposed.txt`). At efa83d36ee5c8fc8 all those files and the final plant lint clean: no longer present.
