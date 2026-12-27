# lint-owner2 report 1: Audit TL's findings and the offset refusal (M4.5e3 session 2)

W = the worktree m4.5e3; S = W/build/m4.5e3/s2; L = S/lint-owner2. No commit; new testdata `git add -N`. Files changed: `scripts/lint_viper.py`, `lint_mutate.py`, `test_lint_viper.py`, `test_lint_mutate.py`, `scripts/testdata/fq/`.

## The offset refusal (coordinator)
The emitted text is right. The record 0065 item 8 rule compared a compound count without its parentheses (`+p_n__1-1` for `+(p_n__1-1)`), in the lint since before this part: `S/base-wt`'s lint refuses a scalar `reads_range(p + 1, n - 1)` the same way. Fixed in `_offset_row_facts`/`_offset_loop_ranges` (the count as the row writes it). Twins `LeafOffsetRealTests`: wider, shifted, offset dropped from the upper or lower end, count unparenthesized, shape lines. Fixture `leaf_offset.vpr`.

## Audit TL
- **B1.** A leaf's framing row (consequent names the element slot): the first set's leaf is framed, and where exactly one trigger leaf is not read by the antecedent it must be that one. A `false` row has no site to match and is not judged.
- **B2.** Each disjunct is exactly the printed test against a site of the method (`method_leaf_sites`): range (block, both ends, offset and count as the atom writes them), cell (block and offset), global array (`GB_g()`, `0 <= o < N`), each under the atom's guard with reads turned into ghosts. The `loc(block_of(Y), offset_of(Y) + E)` base that the old rule admitted is in no emitted file and is refused.
- **Found while doing B2:** binder-free reads under a leaf quantifier (`p->x`, `q[0]`) have `permission` rows too, in older forms (`parent_of` recovery, place equality). Any other `permission` conclusion is `false`, or names no bound variable and every disjunct tests two different places (`_place_test`).
- **S1.** Admitted: a global structure's atom, a global array's, a loaded pointer through member steps of a formal or a global (`hv_<n>{_m<k>}`, `hv_g<n>{_m<k>}`, exact). Not tied and refused: a load through a loaded pointer (the ghost's number is a derived key) and an element's (`hv_e..`).
- **S2.** `lint_wf_witness`: entry by entry, where the method or its `__wf` head has a leaf table (only the leaf rules read those types). Unscoped, it closes a LISTED ADMISSION of an existing test (`WitnessTests.test_admission_lw2_y3...`, question 440, the owner's): not changed. Closing it too would change that expectation: yours.
- **S3.** `_pre`: `requires` atoms; `_post`: `ensures`; a row triggered in both states: one kind for all its disjuncts.

## Twins, classes, weakening
`LeafFramingRealTests` (10 kinds of twin over real text: fixtures `leaf_sites`, `leaf_unframed`). Mutation classes `fq-leaf-frame-test`, `-frame-site`, `-frame-order`, `fq-leaf-wf-witness` (30 to 34). Weakening (`L/weaken.py`, `L/logs/weaken.log`): control green, 20 rules switched off or widened, each red.

Changed expectations, all in tests written this session and uncommitted: `LeafWfTests` framing test (message fragment; the offset base now refused); `FqClassTests` count pin, name and file list. Fixtures `leaf_alias/_call/_keep/_pointer` copied again from the new self-test output (trigger-set order only, checked). No `expect:` line, golden or committed expectation.

## Run (this workstation; no Silicon, no verifier run used)
| run | result |
|---|---|
| lint `S/base/vpr` | 17908 files clean |
| lint `S/base/st` | 5691 files, 0 refused (one "problem": no MANIFEST) |
| lint `S/il-analyst-l3/st2` | 5743 files, 0 refused (same) |
| lint, all `forall_struct*` tests and examples emitted again (`L/emit-final`, includes the later test files) | 54 clean |
| `test_lint_viper.py` (4 shards) | 3333 run, 1 failed (the S2 admission above); after scoping S2, `WitnessTests`, `LeafFramingRealTests`, `LeafWfTests` rerun: 52 OK. The full set was not run again after that one-line narrowing |
| `test_lint_mutate.py` (4 shards) | 207 OK |
| `test_viper_tokens.py` | 126 OK, 1 skipped |

Two early lint runs used `CERASTES_JOBS=4` instead of 1. No `counsel` call (0 of 3). No permission denied. No process of mine left.

## Auditor's programs with the current build
`a, b, e, n1, n3, n4, g2, g3, g5, g7`: clean. Still refused, all by older rules (fail closed, not changed):
- `n2` (`owns(*v)`, `v->t[4]`): `lint_witness_needs` (record 0064 item 17) takes a finding on a `__wf` row about `v`'s member count for `p`'s group, and `p`'s type has no `alloc_`.
- `g1`, `g1n`, `g4`: the length-facts and `alloc_arr` rules (Audit TL N2).
Also refused, found by my probes (`L/c/s.c`, `t.c`, `sc.c`), ordinary contracts the tool writes beside a quantifier: `owns(*gp)` (global pointer), `owns(*gs.t)` (global's member), `owns(*v->w->t)` (two loads). The clause's membership test reads a load whose receiver item 11 (2) does not admit. The base lint refuses the same three over a SCALAR array, so it is older; the struct forms also lack a leaf-table root type. Needs a home (session 3 or M8).
A caller of a function with `p + 1, n - 1` atoms is refused: "count not a literal or a formal" (record 0065 item 8's caller rule).

## S4 and record 0082 item 11: the words
- (1), after "an `ensures` restated at a `return`": "(any `assert` whose roots are all formals of the method is admitted there: it is asserted, not assumed)".
- (3): "checks it against every leaf row of that type" becomes "checks it against every leaf row of that type over a formal of the method, and against `alloc_<type>` where the file declares it"; add "A table on a head that needs none is admitted where it agrees with the file. Where there is a leaf table, the type witness of an `f__wf` head equals its method's."
- (5), replacing "In `f__wf` each disjunct ... `As built`, Commit 2).": "In `f__wf` a LEAF's framing row is one whose consequent names the element slot `loc(block_of(X), q)`: the framed leaf is the one of the binder's term in the first trigger set, and where exactly one of the binder's trigger leaves is not read by the antecedent it is that one; the consequent is an `||` of disjuncts, each exactly the printed test of the slot against a site of the method that holds the framed leaf at its table's field and whose object has the read's structure type: a range over a formal (block test, both ends, the offset and count as the atom writes them), one cell (block and offset tests) of an atom on a formal, on a global structure or on a pointer loaded from a formal or a global by member steps, or a global array of structures; under the atom's guard where it has one. The atom is of the clause kind of the framed ghost's state (`_pre` a `requires`, `_post` an `ensures`; a row triggered in both states: one kind for all its disjuncts). An array part of structures and a nested object frame nothing in a contract (item 4). Any other conclusion of a `permission` row under a leaf quantifier is `false` or a binder-free read's: it names no bound variable and each disjunct tests two places."
- Add to "What the lint cannot check": "which of the two clause kinds a framing row triggered in both states needs; which read a guard's element read, or read through a loaded pointer, is; that a `permission` row whose consequent names no element slot is a binder-free read's and not a leaf's (only that its disjuncts test two places); a trigger set dropped from a clause for a leaf that no atom holds (its read is the dummy; no verdict depends on it)."

## Carriers owed (none planted or run by me)
1. Both-state rows: a must-fail whose `ensures` quantifier reads a member old and new where only the `requires` holds it, expecting `permission`. I found none among the new tests (`grep cerastes_old negative/forall_struct*`).
2. A leaf's row replaced by a true place test: `forall_struct_types_unframed.c` should carry it (its rows expect `permission`).
3. A guard's element or two-load read: no carrier found.
