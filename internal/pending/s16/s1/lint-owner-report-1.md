# lint-owner report 1 (S16 s1, phase 1): T-L's list and the battery

**Outcome.** No lint rule reads lane B's receiver conjuncts, lane A's non-quantified `!cov`, or which of lane C's two
texts a lend has: every hand-made mutant of the three lanes lints clean on the base lint. The one refusal of a new form:
lane A's `!cov` in front of a block conjunct that holds a quantifier (the base lint already refuses the same shape
without `!cov`, so this is an older false refusal, not caused by lane A). Nothing under `scripts/` changed.
Lines below are `scripts/lint_viper.py` unless said; base = `47dbeef2`, frozen base binaries.

How searched [R]: greps in `lint_viper.py` for `closure|cover`, `owns_block|block_clause`, `lend`, `disjoint|!=`,
`invariant`, `.tok`, every `clause_texts` caller, and the call list of `_lint_vpr_once` (21946); then the reading below;
then the battery on real base Viper, hand-edited, with the token check on. The list is by search and probe, not by a
read of all 22,668 lines.

## Table T-L

### Lane A (contract block conjunct, return block rows)

| Rule (line) | What it accepts today | `!cov ==>` in front |
|---|---|---|
| `lint_quantified_rows` 15939: only lines with `forall`/`old` reach the shape rules (16120-16122) | a block conjunct with no quantifier is read by no shape rule, in `requires`, `ensures` or a row | passes, unread [R] |
| `block_clause_problem` 12113 (dispatch 16339-16344) | a clause `P != null && ... acc(tok) ...`, alone or under `!(P == null) ==>`; nested the same for loaded pointers | a second `==>` makes it "not mine" (`len(sides) > 2`, or `conj[0]` is no `!= null`); with a quantifier inside, then refused `forall outside the shapes of decision 0059` [R, probes `fld`, `arrm`] |
| `load_root` 1662 (used by the rule above) | a loaded pointer `loc(...).v_ptr_struct_*`; not `res.v_ptr_struct_*` | - |
| `lint_block_length_facts` 11769, `lint_contract_length_counts` 17592 | read `len(..)` facts and `G ==> forall` rows by text | unaffected [R] |
| `acc_duplicate` 6344 (use 7040-7052) | top-level bare `acc` twice in one list | the wrapped `acc`s are not top level; dropping `!cov` is not seen either [R] |
| `lint_heap_token` 9240 | `.tok` as a conjunct of `requires`/`ensures`/`assert` | passes [R] |
| `granting_methods` 7397 -> `lint_loop_row_presence` 7408 | a method whose `ensures` text holds `.tok` or `acc(P(..))`: its calling loops need the back-edge leak rows | a body-less callee with a covered site becomes "granting"; the lowering already emits the rows (`loop_may_allocate`, `lower.cpp` 31123, counts every `ensures` block site) [R read, no probe with a loop] |
| `lint_leak_row_presence` 7311, `_placement` 7249 | the end `forperm` rows | unaffected (the leak row is unchanged) |
| `bound_row_guard_problem` 15094, `whole_block_row_problem` 15032 (marked rows, ~16240-16275) | a marked row stands under the same `if (G)` as the binding of its local | `if (!cov)` on both passes; a guard changed on one of the two is refused (probe: 4 ending-row mutants refused) |
| return `assert` rows, `lvloc` separation rows (`block_returns`, `lower.cpp` 24366ff) | no rule reads them (record 0067: rows are `viper_mutate.py`'s) | pass [R] |
| `lint_marked_kept_rows` 9344 | the tie beside a kept-flag row | unaffected (same line) [I] |
| `lint_views` 5328 | tagged typed views only; a user's body-less contract is not read | unaffected [R] |

Older false refusals found on the way (base lint, base Viper, no lane code; no suite program has them, since the suite
lints clean) [R]: a quantified block clause (a `struct box { int v[4]; }` behind the block) is refused (a) in a
body-less contract whose result is `struct box **` (`lint-owner/a/arrm_control.vpr:54`), (b) behind an owning member in
a body-less contract (`a/fld_control.vpr:82`), (c) in a function that hands out a `static` structure with such a field
(`a/st.vpr` 55, 59, 125, 129). `verify` is not affected; a test of these shapes would fail the suite's lint stage.
**So test-mutator-a should keep array members out of lane A's tests**, or a rule is wanted (my advice: keep them out,
one line in `m8.md`).

### Lane B (loop place value guard, receiver disjointness)

| Rule (line) | Reads | `(O != null) ==> (X != Y)` |
|---|---|---|
| scalar and member places' `invariant`, rows, ending rows | **no rule reads the conjunct** [R: 144 + 54 mutants clean] | passes (F1's real Viper hand-edited: 0 problems) |
| `loop_place_guard_problem` 15288 (`LOOP_DISJOINT_NULLSAFE_RE` 15134), `guarded_disjointness_problem` 15253, `loop_place_conjunct_problem` 15363, `loop_place_row_problem` 15449 | quantified whole-block places only: `block_of` terms, never receivers | not reached [R] |
| `lint_cell_place_chains` 15666 | user rows' read chains of cell places with a token ghost | does not read value-guard conjuncts [I from its text] |
| `lint_carried_exemptions` 5524; list-loop alias guards 8245-8310 | `kt` terms (`block_of`), liveness aliases (`lvloc`) | not receivers [R] |

### Lane C (lend amounts)

| Rule (line) | Accepts | Pre-668 text in a predicate unit |
|---|---|---|
| `lint_held_lends` 21813 (`_held_lend_line` 21755) | a `perm(..) - T1 ...` chain only if exact; a plain `perm(..)` line untouched; it has no predicate test | **passes** [R: `testdata/q668_lends` with `plain_lines.json`, 0 problems] |
| `_held_lend_bare_perm` 21722 | refuses one line that mixes a chain and a plain `perm` of one place | binds C1: two sites of one place with different texts must not share a line [R] |
| `lint_held_snapshots` 21510 | loop snapshots | untouched by C1 [I] |

### Tests that read these
`scripts/test_lint_viper.py`: `PartDBlockClauseTests` 12395, `WholeBlockRowTests` 21344, `LeakRowPlacementTests` 23389,
`LeakRowPresenceTests` 23455, `LoopRowPresenceTests` 23984 (lane A); `LoopPlaceTests` 21485, `CellPlaceChainTests` 36588
and 36817, `LoopGuardedTermTests` 36721, `CarriedNullTestedAliasTests` 37034 (none of them holds a receiver conjunct
rule); `HeldSnapshotTests` 36051, `HeldLendTests` 36242 with `scripts/testdata/q668_lends/` (lane C).
`scripts/lint_mutate.py`: its `lend-*` classes (310-318) and the body-less clause classes. The three lint test scripts
were **not run** (no lint change).

## The battery (`$S/tools/lint_battery.py`, extended; S11's original at `lint-owner/lint_battery.s11.py`)

New: `--family s11,recv,cover,lend` (default all), `--any-cover`.
- `recv`: `recv-no-null-test`, `-wrong-root`, `-own-root`, `-flip-null`, each per occurrence and `-all`.
- `cover`: `cover-dropped`, `-positive`, `-other`, plus `cover-false` (`!cov` -> `false`: the site as before the fix),
  per occurrence and `-all` for contract and body. Reads only lines that differ from the base (`--map-from NEW=BASE`),
  because base Viper already has `!cov` on the covered cell clauses.
- `lend`: `lend-plain` (chain -> plain) and `lend-own` (plain -> chain), per line, per place, per method.

## Probe results, base lint, token check on [R]
Inputs are hand edits of base Viper (predictions of the lanes' text, not the lanes' output).
| Family | Inputs | Unmutated | Mutants |
|---|---|---|---|
| cover | q727 (`int **`), two owning params, a body that returns `p`, `owning_field_static_return.c`, `owning_field_cover.c` | 0 problems | all clean |
| cover | `arrm`, `fld` (array member) | 1 problem each (the refusal above) | none adds or removes it |
| cover | `st` (static, array member) | 4 problems, as in its base | 4 ending-row mutants refused per class (guard of binding and row differ), the rest clean |
| recv | F1's program; S11's `r1_param_beside_null_param` (token check off) | 0 | all clean (`wrong-root`: none on F1, no third root) |
| lend | `testdata/q668_lends` (chains) and its plain form (token check off except `lend_cell_two_lit`) | 0 | all `lend-plain` and `lend-own` clean |

Files: `lint-owner/{full,st-out,va2-out,hand-a,hand-b,hand-c,hand-c-plain}/results.tsv` and manifests.

## For phase 2: what I expect, and one decision
- **B and C** [I]: list the mutants, no rule. Each `recv` mutant puts the base's stronger conjunct back or adds a
  false disjointness-off case that the invariant's entry proof must refuse; both lend texts are sound (record 0075
  item 9). No Silicon run of a twin was made.
- **A** [I]: by the plan's T-L these can be blocking. In a body-less contract `cover-dropped`/`-positive` would hand a
  caller a block it may already hold (result = the argument), which could make its state inconsistent; in a body's
  rows `cover-positive` proves nothing where the result is not covered, so the "before" body's must-fail twin should
  verify with it. No Silicon run yet; that check needs the twins (lane A's share).
- **Decision for the orchestrator (not urgent):** if a twin verifies with a lane A mutant, the contract side has a
  cheap positive rule: in a body-less method, the block conjunct of a pointer loaded from object X stands under exactly
  the `!C` that the same method's `ensures` puts on X's cell permissions (in q727 that line is already there), and
  under none where X's cells have none. The body side would need the return rows tied to the same `C` (more work).
  I would write the contract rule, and leave the body rows to the twin and `viper_mutate.py`, as record 0067 does for
  `assert` rows.

Runs: no Silicon run. About 15 `verify` runs with the `silicon_timeout` hook, and lint runs with `CERASTES_JOBS=1`.
One stray `sed -n p` of my own (waiting on stdin) was killed; no process of mine is left.
