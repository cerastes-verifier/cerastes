# lint-owner report 2: the lint's rules for Part F1a (M4.5e3 session 2)

W = the worktree m4.5e3; S = W/build/m4.5e3/s2; L = S/lint-owner.

## Changed (no commit; new testdata `git add -N`)
`scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`, `scripts/testdata/fq/` (7 leaf fixtures with maps, README),
`S/tools/lint_battery.py`. Nothing else.

## The rules (all positive; what cannot be read is refused)
- Trigger terms: `loc(block_of(X), q)` or a leaf receiver over it; the sets are the product of each binder's own terms, each choice once, one root per binder, never the slot beside a leaf;
  in `__wf` the same over ghost names of one root (leaf or state differ).
- Address terms: a trigger term (its steps), the element slot only as the argument of `block_of`/`offset_of`, or address-free. A binder-free `p->m`/`p[r].m`: in a row as before
  (actuals); in `requires`/`ensures` new, only at a formal with a witness entry.
- A `requires`/`ensures` leaf trigger term whose leaf an EARLIER atom row of the same clause kind holds is read by a field of the clause (a dummied, unframed read is not required).
- Leaf forms only in `requires`, `ensures`, call rows (every trigger root an argument of the next call), the `ensures` restated at a `return` (roots are formals) and `__wf`; a loop,
  a `check` (other `assert`) and a `pure` function refuse.
- Leaf table (`cerastes:struct-leaves`): method head only; declaration order; one text per type; needed on every method whose quantifier speaks of a leaf; path listed, field = table's;
  the root's type from the witness (formal) or the callee's (argument of the next call); no row of a formal at another field; `alloc_<type>` states every listed leaf.
- Ghosts `hvq_<m>__<formal>_m<k>..._pre|post`: path in the table of the formal's type, result type the leaf's; no whole-element ghost over a structure formal.
- Facts per leaf: (a) needs an atom of the leaf; (b) the scalar ghost names the same leaf steps (`hv_<n>` of a formal's place names that formal); (c) equal paths, atoms, one structure type;
  (d) one leaf, atoms of that leaf. A pointer leaf to a structure: its range is WF plus the structure's guarded member lengths.
- `__wf` framing rows of a leaf class: each disjunct's base is a formal Y or `loc(block_of(Y), offset_of(Y) + E)`, Y holds an atom of that leaf and is of the read's structure type.

## Run (this workstation; no Silicon)
| run | result |
|---|---|
| lint, `S/base/vpr` | 17908 files clean |
| lint, this tree's VIR self-test output (`L/st`, 5743 cases) | 0 refused (the one "problem" is the missing MANIFEST) |
| lint, `S/base/st` | 5691 files, 0 refused (same MANIFEST line) |
| lint, the 48 Viper files of the new tests and doc examples (both modes, `L/emit2`) | 48 clean |
| `test_lint_viper.py` (4 shards, last run 14:45Z to 15:24Z, on my final version) | 3319 tests OK |
| `test_lint_mutate.py` (4 shards) | 203 tests OK |
| `test_viper_tokens.py` | 126 OK, 1 skipped |
| weakening, `L/weaken.py`: 20 new rules switched off one at a time | each turns at least one test red (control copy green) |
| battery, `S/tools/lint_battery.py` (8 emitted test files, `L/battery-1.md`) | every leaf read/trigger/root/member-binder mutant refused; passes listed below |

Mutation classes: 13 `fq-leaf-*` (30 `fq-` in all), each has mutants on the new fixtures and the lint refuses every one. The count pin in `test_lint_mutate.py` changed (17 to 30).

**Existing lint expectations changed (name each):** `UserQuantifierTermTests.test_a_ghost_name_is_the_method_a_ref_formal_and_a_state`: the refused `hvq_f__1__p_a__0_m1_pre` became
`..._m01_pre` (a leaf path is built now). No other existing expectation changed; no `expect:` line or golden.

## Battery survivors (all on record 0082 item 11's "cannot check" list, or harmless)
D false / E true in another spelling; a tie (b)'s slot shifted; a binder-free read's root; a site in a value's membership changed (listed: "a read stands behind its own membership");
a `__wf` row in another state, or moved whole to a sibling leaf (listed: "with leaves the leaf of the clause's read"), a ghost in a row's body swapped to another of its triggers; a
framing row's site changed to another formal that holds the leaf; a trigger set of a `__wf` row dropped (triggers only restrict).
**Carriers to show (test-mutator):** the two leaf wordings (a `__wf` row on a sibling leaf; the binder-free root with a member read).

## For the orchestrator
1. Record 0082 item 11: (a) the list of admitted forms should say that the leaf-table is written and required for a binder-free member read under a quantifier too (il-analyst-l2's
   question; the lint requires it); (b) item 11 (2)'s `loc(member(..), k)` "in an assert row" also stands in `requires`/`ensures` as a leaf receiver (`p->m` beside, item 1);
   (c) the lint's new rules that the record does not spell: the read-trigger rule, where a leaf may stand, the framing row's site shape.
2. The framing-row rule refuses the array-part disjunct (`loc(member(X, k), 0)`, a cell atom's member array of structures): il-analyst-l says no C program reaches it. Fail closed.
3. Session 3 must open `_leaf_verdicts` for `invariant` and `check` rows and the framing rows of loops; session 4 the `GB_g()` roots (the site shape, `root_struct_type`) and array leaves.
4. `tests/memory/forall_struct_two_leaves.c` emits a 13 MB line (a call's minimum permission; il-analyst-l2's finding 2): the lint takes it in about a minute.

No `counsel` call (0 of 3). No permission denied. No process of mine left.

## State at hand-back (15:28Z)
The orchestrator spawned lint-owner2 (15:07Z) after Audit TL's three blocking items; it holds the lint files now (`lint_viper.py` edited at 15:23Z). I edited none of them after my
last test run started (14:45Z). Everything above is about my version, not lint-owner2's. A successor that wants the checks again: `L/tlv.sh 4`, `L/tlm.sh 4`, `L/weaken.py` (needs
`ln -s W/internal L/weaken/internal` and a fresh copy of `scripts/` in `L/weaken/`).
