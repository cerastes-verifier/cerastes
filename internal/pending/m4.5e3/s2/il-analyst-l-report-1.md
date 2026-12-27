# il-analyst-l report 1: Part F1a in the lowering (M4.5e3 session 2, record 0082 items 2 to 5, 11 (3))

Only `src/vir/lower.cpp` changed (+413 -53, formatted); `lowered.h` and `emit.cpp` untouched. No commit, no counsel call,
nothing unsound found. The briefing's items 1 to 8 are built (7: the head word, in the lint-owner's format).

## What is built (names in lower.cpp)
- `forall_expr`: `trigger_of(j, leaf, state)` is `leaf_slot(base, q_j, path)`, in f__wf that leaf's ghost; `terms_of(j)` per leaf
  (first-read order) then per state; the clause's sets are the product.  A class with only the empty path: today's code and text.
  A leaf class's rows: a framing row (`fq_trigger`) has its own leaf's states plus the states of each other leaf its text reads
  at the binder (`reads_leaf`); any other row one set per leaf and state.  Set order is leaf first-read order, not "own first".
- `contract_read`: the index from the ElemAddr below the member steps; receiver `chain_ref(slot, leaf)`; framing on the slot by
  `fq_leaf_site` / `fq_leaf_block` / `fq_leaf_cell`; a leaf read never reaches the generic site tests.
- `wf_method`: fact (b) for `p[e].x` and `p->x` only (formal root, the leaf's ghost must exist); (c) unchanged from Part K;
  `site_holds_leaf` now also asks for the range's structure type; (d) per leaf (range, or a cell atom that holds the leaf).
- Unindexed `p[r].m` under a binder: the struct-element branch is opened for a formal root only; `p->m` needed nothing.
- `cerastes_old` per leaf and calls/returns: no change needed.  `fq_base_formals` does see `p[i].x` (it walks to the ElemAddr;
  `t__6` is bound in `fqm_call_establishes`); a formal read only as `p->m` is not bound, its row receiver is over the actual.
  `pf_` lines: nothing to do (a pure function takes no structure pointer).
- Internal errors: whole structure `p[i]` (`fq_collect`), BadIndex/Unmatched as before, a leaf class whose root is no formal
  pointer to a structure.  `old_in_invariant`, `fq_loop_read` keep theirs (session 3); (d) with a member root keeps one (session 4).

## Item 4, kind of site by kind of site
| Site | Test emitted (S = loc(block_of(p), q)) | State |
|---|---|---|
| range atom over the structure (offset included) | today's `in_range(S, B, n, off)` | built; verified (fqm, scratch) |
| `owns(g)`/`reads(g)` of a global array of structures | the range branch | built, NOT exercised (argument is session 4) |
| cell of a cell atom (`reads(*p)`, `reads(p->x)`, through a prefix) | `block_of(S) == block_of(B) && offset_of(S) == offset_of(B)` | built; verified; the prefix form only past check_program |
| array part of structures of a cell atom | `in_range(S, loc(member(X,k),0), N)` | built; verified only with `p == s->v` added to the Viper by hand (C cannot state it) |
| cell of an `owns_block` atom | as a cell atom | built; verified, and the one-slot twin fails |
| array part of structures in an `owns_block` block | none | NOT built: refused at heap storage (question 348) |
| read-only block, whole heap array, a site of another type or leaf | none | by the record |
| marked sites | no pre-state framing, the same test as cells | built |
F3's block is session 4's.

## Program-visible limits (all fail closed)
1. A leaf is framed only by a site that holds it on the element's slot: `owns(*q)` of `int *q == &p[0].x`, or a range over a
   structure that contains `T`, frames no `p[i].x` (permission).
2. A formal whose only atom is `owns_block` gets no facts (a) to (c) for its leaf ghosts (`has_atom_field` reads `fa.sites`,
   as for scalar classes today): possible false alarm.
3. A post-state read outside a quantifier (`100 / p[0].x` in an `ensures`) is not tied to a quantified `requires` when the
   `ensures` has no quantifier over that leaf.  EXISTS TODAY for scalars: the frozen baseline rejects
   `requires(reads_range(p,n) && forall ge1) ensures(100 / p[0] >= 0)` with division-by-zero; `cerastes_old(p[0])` passes
   (S/il-analyst-l/probe/keep_scalar.c).  Worth a line in the F1a page or a pin.

## For il-analyst-V (their file; self-test is 0 problems, but it runs no Silicon)
Silicon on the lowered fqm programs: every verdict matches the case's name but three that should verify and FAIL:
- `fqm_bool_pointer_leaves`: the code's `check(p[1].next != NULL)` asks `lifetime` of a pointer whose object nothing holds: the
  program is wrong, not the lowering.
- `fqm_keep_leaf`, `fqm_cell_keeps_leaf`: limit 3.  Their twins `fqm_keep_other_leaf_fail`, `fqm_keep_owned_fail`,
  `fqm_cell_keeps_no_owned_leaf_fail` fail for the same reason, so NONE of the five tests fact (d).  They need a quantified
  `ensures` over the leaf: S/il-analyst-l/st-src/mine.inc `kp` and `ck` do that (both verify, their three twins fail).
Also in mine.inc, to take over if wanted: `bk` (owns_block and its twin), `pre`/`ap` (need skip_check in run_lowering_case).

## For lint-owner
- Head word as in lint-owner-state.md, from leaf classes and from binder-free member reads under a quantifier; a head may carry
  a word from a lowering whose result was dropped (admitted by your rule).  Nothing in a method without either.
- Binder-free `p[r].x` over a range of structures keeps today's disjunct: `parent_of(block_of(loc(member(..),0)))` and
  `loc(member(loc(block_of(p), offset_of(parent_of(..))), k), 0)` inside the quantifier, naming no binder
  (see `fqm_unindexed_result`); its receiver in `requires`/`ensures` is `loc(member(loc(block_of(p), offset_of(p)+r), k), 0)`.
- f__wf rows of a leaf class: sets in leaf order (the row's own leaf is not necessarily first).

## Proofs
| Step | -Werror | self-test against S/base/st |
|---|---|---|
| 1 (sets and rows) | ok | 5691/1796, 0 problems, 0 differ |
| 2 (framing, unindexed) | ok | the same, 0 differ |
| 3 (facts) | ok | 0 differ (new fqm cases then failing on their own expectations) |
| 7 (head word), final tree | ok | 5742/1811, 0 problems, 0 differ, 102 new files |
format.sh --check: 177 conform.  Regeneration sample: the 530 sources with `cerastes_forall` (forall_struct_* left out), 1306
files, 0 differ, 0 without a base file (no Silicon).  Silicon: the fqm programs and 14 scratch ones, one at a time.
NOT run: the full regeneration (V-0 is edg-backend's), run_tests.py, any lint, any C program with a member read (the encoder
was shut all along).
