# lint-owner report 2: the lint's rules for Part F1b (M4.5e3 session 3)

W = the worktree m4.5e3 (base f7956220ce); S = W/build/m4.5e3/s3; L = S/lint-owner. No commit.

## Changed (W, all mine)
`scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`, `scripts/testdata/fq/` (README, 16 new fixtures with maps, `git add -N`), `S/tools/lint_battery.py`.

## The rules (all positive; leaf classes only)
- Roots. The lint types `v_x__N` (the same C variable as a witnessed formal), a local or global array of structures by its own line. Every other root has a word `v_q__3:<type>` inside the `cerastes:struct-leaves` section of the head (il-analyst-l prints it). Checked: a declared `Ref` local, a tabled type, agreement with what the lint reads.
- Loop framing row (an `assert` of the entry or end run): `false`, a binder-free read's place tests, or tests of the element slot against places this loop holds at that leaf and structure type, printed as the place's row writes them. A place is a range or array row, or a cell of a parameter's object, a global structure or a pointer read from memory (`eb_N`), under its amount `(kv > none)`. The row's own leaf is first.
- Presence, per leaf term whose value an invariant line reads: a framing row in both runs, a flag line, and for a named array a bound line.
- Conditions: a flag line's slot test is a framing test of the loop; a flag line and a bound line are asked over the same conditions as a framing row of their read in each run; a `check`'s flag row over those of the `wildcard` row of its `d` field.
- `check` rows: the run of `assert`s that ends at the row the map gives `this `check` may not hold`. The flag row of every leaf term a later row reads stands before it; no heap read in the antecedent of the null, liveness, bound, `wildcard` and flag rows.
- Literal `false`: admitted beside the row `[P ==>] forall .. D' ==> false` that reports the unframed read (same binders, D' within the line's conditions, P a prior of the line or a clause of the loop); for a `?:` condition that row has the read's path besides. Trigger sets are not compared. This also admits the unframed `bool` element of a scalar loop line (F3's form): more admitted than before, nothing refused that passed.
- A binder-free `p->m` on a loop's line is admitted at a typed root. `old(..)` of a member is refused until Part A2.

## mutator-ts's planted faults (`lint_battery.py --planted S/mutator-ts/fx`): all 14 refused, all 14 siblings clean
| fault | refused by |
|---|---|
| framing rows dropped, range place | flag line's test is no framing test; presence of the framing row |
| framing row wider than the `?:` chain | framing row's disjunct is no place's test |
| named array: framing and bound lines dropped; bound alone; framing alone | presence (framing row; bound line) |
| flag line or row dropped, or over the sibling leaf (loop) | presence of the flag line |
| flag row dropped (`check`) | flag row before the read |
| flag row over the sibling leaf (`check`) | address rule (no trigger term) |
| flag line one element short (two fixtures) | conditions of a framing row |
| disjunct from another structure type's range | framing row's disjunct (type) |
| `check` flag row narrowed by a memory guard | address rule (and the heap-free antecedent) |
| the sibling leaf's site | framing row's disjunct |

## Run (this workstation, no Silicon, no verifier run used)
| run | result |
|---|---|
| `test_lint_viper.py`, all, 6 shards (files identical to W's) | 3407 run, OK |
| `test_lint_mutate.py`, all (final files) | FINAL_MUTATE |
| `test_viper_tokens.py` | 126 OK, 1 skipped |
| every `forall_*` test and doc example, both modes, emitted on the final build | 374 files clean |
| VIR self-test output (5940 cases), without the 26 `fqm_old_*` | FINAL_ST |
| the baseline corpus: the 5460 of 18336 files with a user quantifier, a leaf table or a `check` | FINAL_CORPUS |
| `fq-leaf*` mutants over the loop and `check` fixtures | 627, all refused |

7 new mutation classes (41 `fq-`). `LeafLoopRealTests` (15 tests) over the lowering's own text.

## Lint tests whose expectation changed
- `test_a_loop_a_check_and_a_pure_function_hold_no_leaf_yet` (question 1980): the loop and `check` assertions, and its name (now `test_a_bare_loop_row_and_a_bare_check_row_are_refused_and_a_pure_function_holds_no_leaf`). The `pure` part is unchanged.
- The class pin in `test_lint_mutate.py`: 34 to 41, name with it. No other; no `expect:` line or golden.

## For the orchestrator
1. Record 0082 item 11: (3) gains the root words; (5) gains the loop and `check` rules above, presence included ("Of a row: that it is there at all" no longer holds for a loop's leaf rows); the cover of a literal `false` is wider than the text (a `check`-free loop `assert`, and no trigger comparison).
2. "What the lint cannot check", for F1b: trigger and read at the same wrong sibling leaf, rows moved with it; a condition narrowed alike in both rows of a pair (framing and flag, `wildcard` and flag), or in a row's prior; a binder-free `p->m` framing row against the sibling's cell place; a `check` group in another state or gone whole; a `check`'s `wildcard`, bound, null and liveness rows gone (no verdict turns: T-S). Carriers are test-mutator's; I showed none by a run.
3. Part A2: the lowering has it (il-analyst-l2, 15:45); the lint refuses its 26 `fqm_old_*` self-test files by name until (d). `check.sh`'s lint stage is red on them until I do (d) after Commit 3's snapshot.
4. Deviation: some lint runs of mine used `CERASTES_JOBS` 2 or 3, not 1.

No `counsel` call (0 of 3). No permission denied.
