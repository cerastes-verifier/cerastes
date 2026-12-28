# Audit TL: the lint's rules for Part F1a (snapshot b60fd51020, base fceea164a0)

**Verdict: BLOCKING, three items. All are gaps of the second net; none is a wrong verdict of the tool.**
The scalar side has no regression. The weak rule is `leaf_framing_row_problem` (lint_viper.py 17951), the leaf framing rows of `__wf`: it checks the wrong leaf in 78 corpus rows,
reads one spelling only, and refuses ordinary correct contracts.
`A` = S/auditor-tl (programs `A/c`, planted Viper `A/v`, scripts `A/p*.py`, harness `A/h.py`).

## Blocking
**B1. The rule checks the FIRST trigger's leaf, not the framed one (`path = keys[0].path`, 17962).** The lowering prints a row's trigger sets in class order. A row for `y` behind a guard that reads `x`
has `{ x } { y }`, so it is checked against the atoms of `x`. In the emitted files of the new tests, the examples and `fqm_*`, 78 of the 78 rows with several leaves and exactly one leaf not read by the
antecedent have another leaf first (`A/count.py`).
- Admits a wrong text: `A/c/b.c` (`reads(p->x)`, the function reads `p[i].x > 0 && p[i].y > 0`): the tool reports `permission`. L81 `==> false` replaced by the site `p`, which holds `x` only
  (`A/v/b_plant.vpr`): lint 0 problems, Silicon verifies.
- Refuses a correct text: `A/c/a.c` (`reads(p->x) && reads(q->y) && q == p`): the tool verifies it, the lint refuses L109.
- Carrier: none found for a two-leaf row. `fqm_cell_other_leaf_fail` carries the one-leaf row, and there the lint does refuse the plant. The lint's own tests hold one-leaf rows only.
- Closes with: the lowering prints the row's own leaf first (it knows `own_leaf`), or the lint takes the one trigger leaf that the antecedent does not read; a two-leaf twin each way.

**B2. Only disjuncts spelled `block_of(loc(block_of(X), q)) == block_of(B)` are read; any other consequent passes unread.** Item 11 (5) says "each disjunct".
- `fqm_cell_other_leaf_fail` L78 (one trigger set, so independent of B1) with the offset test alone, the block test dropped (`A/v/offset_plant.vpr`): lint 0, Silicon verifies; the self-test expects `permission`.
- Also admitted: the two sides of the block equality swapped; the slot against its own block; `0 <= len(block_of(p))`. "True in another spelling" covers the last two, not a dropped block test.
- Carrier: none found by reading (no F1a must-fail has an unframed `p` beside an owned range of the SAME structure type).
- Closes with: a consequent that names `block_of` or the framing slot is `false` or an `||` of the printed disjuncts, nothing else.

**How far B1 and B2 reach.** The lowering builds the row and the clause's membership test from one list (`ds` in `contract_read`). With the same wrong site in BOTH places (`A/v/b_both.vpr`) the lint is
clean, but Silicon reports "Contract might not be well-formed ... insufficient permission". So only a fault in the row alone gets through both nets.

**B3. Item 11's list does not name the leaf of a class read or of a binder-free read in a clause** (it names the leaf for `__wf` rows only). Each of these lints clean:
| fault | plant | carrier |
|---|---|---|
| the sibling leaf, trigger and read alike, in a `requires` | `forall_struct_member_wrong.c` L320 (`A/v/mw_plant.vpr`) | the same test: 4 expected errors -> 3 (run); `postcondition @ L53` is lost |
| the same in an `ensures` | `forall_struct_types.c`, ensures alone | not shown |
| one read of a two-leaf clause at the other leaf | `fqm_alias_leaf` L75 | not shown |
| a binder-free `p->m`, `p[r].m` at the sibling leaf | `forall_struct_unindexed.c` L69, L128 | not shown; the list and `carriers-2.md` have its root and index only |
Closes with words ("the leaf of a class read and of a binder-free read") and a carrier for the last three.

## Should fix
**S1. Fails closed, but refuses ordinary contracts.** Sites that item 4 names and item 11 (5) does not. The tool accepts all four, and without the quantifier each lints clean:
| beside `reads_range(p, n) && forall(x_pos, p, n)` | base refused |
|---|---|
| `A/c/n1.c`: `owns(*v)`, `v->t` a structure of the type | `loc(member(p_v, 0), 0)` |
| `A/c/n2.c`: `owns(*v)`, `v->t[4]` | `loc(member(p_v, 1), 0)` |
| `A/c/n3.c`: `owns(gt)`, a global of the type | `loc(GB_gt__0(), 0)` |
| `A/c/n4.c`: `owns(*v->t)`, a loaded pointer | `hv_2_m0_pre` |
The tool verifies n2.c (run). So at the snapshot item 11 (5)'s "refused until a program writes one (none in C does)" is false: n2.c writes one.
After the snapshot W's lowering stopped writing the disjuncts of n1 and n2 (question 1979; item 4 reworded 10:04 EST). By reading that diff, n1 and n2 then lint clean; n3 and n4 still write theirs and stay
refused. Open: a site base `loc(GB_g(), 0)` and a loaded pointer in the rule, or both named in item 11 (5) as refused; and item 11 (5)'s sentence on the array part, which is now without an object.
**S2. The `__wf` head's type witness is not compared with the method's** (`ctx.types` comes from the `__wf` head). `p_s__1=struct_0_P` on that head alone lints clean, and then the site of the other
structure type is admitted in the framing row of `forall_struct_types.c`; fact (c) trusts the same map. Compare the two heads. No verdict shown to change.
**S3. The site's atom may be of the other clause kind.** `A/c/e.c` `e1`: a post-state read framed by an atom that only the `requires` has lints clean (`A/v/e1_plant.vpr`, not run). A `_pre` ghost needs a
`requires` atom, a `_post` ghost an `ensures` atom. Record 0075 item 14 can be read as listing this.
**S4. Item 11's text against the code** (beside B1, B2, S1): (3) says the table stands "only on the head of a method in which a quantifier reads a member": an unneeded one is admitted. (3) says it is checked
"against every leaf row of that type": only rows over a formal, and `alloc_<type>`. (1) says an `ensures` restated at a `return`: any `assert` whose roots are all formals is admitted (harmless, it is
asserted). (5) points to "As built, Commit 2", which the record does not have yet.

## Notes
- N1. Is the table independent? Partly. Its suffix comes from `cell_suffix`, as the rows' does, so one mistake there moves both. A wrong path or suffix against a formal's row is refused. With no such row,
  Silicon is what stands behind it: the read has no permission. A listed leaf that the type does not have is admitted when the file has no `alloc_`; harmless.
- N2. A pointer leaf to a structure with an array member (`A/c/g4.c`): fact (a) is refused (`len == 3`), though the same scalar ghost is admitted (`g7.c`). Older rules refuse that file too.
- N3. The limit of 8 trigger sets is not linted.

## The briefing's claims
- Held: address terms are trigger terms; the product of the sets (merged, dropped, slot beside a leaf: refused); ghost names (path in the table, result type); facts (a), (c), (d) per leaf; (b)'s leaf steps;
  the literal `false` with leaves; loops, `check`s, `pf_` functions (118 scalar lines turned into leaf form: every `invariant`, `check` and `pf_` line refused); a callee without witness refused.
- A wrong callee or argument position: I found no way to read one. A call row at the sibling leaf lints clean; harmless by reading, the callee's `requires` is checked at the call itself.
- Broken: the framing rows (B1, B2, S1, S3).

## Reproduced, and not
- Base against new: 1,543 battery mutants of 52 random scalar corpus files: 0 admitted now, 0 refused now. 100 files of the new tests, examples and `fqm_*`: 0 problems. Legal shapes in `g2.c`, `g3.c`, `g5.c`:
  0 problems. `LeafQuantifierTests` and `LeafWfTests`: 17 tests OK. Battery on 13 leaf files: 437 of 545 refused; the survivors are listed kinds, B1's or B3's.
- Taken from the lint-owner, not rerun: the whole corpora, the full suites, `test_lint_mutate.py`, the weakening runs.
- 10 prover runs, one at a time, none left. The first three (a.c, b.c, e.c) ran OUTSIDE `memrun`: my emit script set `CERASTES_JAVA=/bin/false`, which the tool ignores. Two were spent on an empty planted
  file and count for nothing. The "before" of `mw_plant` and `offset_plant` is their expectation, not a run.
- The wrong `CERASTES_INCLUDE_DIR` did not touch these results: all 13 programs emitted again with the corrected `env.sh` are byte-equal, maps included.
- The record: item 11 in W is the snapshot's text. Only item 4 changed after it (10:04 EST: a nested object and an array part frame nothing in a contract); read, and used in S1. W's changed lowering and
  the tests changed since the snapshot were not run or audited.
- Not covered: `fnptr_*` heads, C++ files beyond the corpus texts, the mutation classes' quality, the join with other branches.
