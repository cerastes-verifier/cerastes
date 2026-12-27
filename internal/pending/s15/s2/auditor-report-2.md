# Audit GL (Opus): the lint of the read-only scalar, snapshot 30cb2fbf3f

## Verdict
**Nothing blocking.** Every point where a Viper text is assumed and not proved (`program_start`, the facts row, bodyless methods, the entry, `__wf`) is closed for the new shape. One rule is wider than what the lowering writes, and a wrong
claim verifies through it (S1, shown with Silicon); it takes a holder with a false `requires`, which the base lint already lets pass for ordinary pointers and for a `const` array's value. The fix is one word and costs no real file.
The one-liveness-row rule held in every spelling tried.

## Blocking
None.

## Should fix
**S1. A clause may state the block's FLAG, and may negate it** (`scripts/lint_viper.py:24138`, `ro_cell_clause_strip`, the pattern `\.[vd]_`; rule text RO4s). `audit-gl/edits/vacuous-holder-flag.vpr` is `rosg1_read.vpr` with the holder's own clause
`requires loc(GB_K__0(), 0).v_int == 5` made `requires !loc(GB_K__0(), 0).d_int`, and its three claims made `== 6`. New lint: 0 problems (base: 9, for the shape). Silicon: "finished verification successfully in 2.84s": K, whose value is 5, is proved 6.
The `requires` contradict the group, and the holder has no caller to refute them.
 - The lowering never writes a flag read of a block in a clause: with the pattern narrowed to `\.v_`, all 92 files of the new shape stay clean [R: `a9.py`]. For an array the same text is refused on the base.
 - Not blocking: `requires !p.d_int` beside `acc(p.d_int, amt)` passes the base lint for an ordinary pointer (`mb_cell_int_ro.vpr`: base 0, new 0), and a false `requires` of the user's has the same effect.
 - Fix: only `L.v_T` in a clause; a `ro-cell-*` mutant class for it.

**S2. A second, different value for the block in a holder's clause** (`edits/vacuous-holder-value.vpr`, `edits/cl-req-other.vpr`): `requires L.v_int == 6` behind a group that says 5 passes. The new lint is clean [R]; that a wrong claim then verifies follows from S1's run and was not run itself [I]. The base passes the same for an array (`edits/array-value-99.vpr`: base 0, new 0). The text is legitimate for a function pointer
(`requires(hook == f)`), so the form cannot go; but a whole row `L.v_T == <literal>` whose literal is not the block's value is false in every program and can be refused in a `requires` (no `requires` of the 88 files of the new shape has one [R]; `cstl_loop_holder_wrong.vpr:67` has one in an `invariant`, which must stay). `lint_mutate.py` leaves scalar blocks out of `ro-clause-value-added` ("a clause that reads
the cell, which the lint accepts"): true, but the exclusion hides this survivor. List it, or refuse it.

**S3. A null test in a loop's invariant is accepted and nothing writes it.** Record 0078 item 4: "A null test stands in code only"; the rule text and `ro_cell_clause_strip(loop=True)` allow it. Without it all files stay clean [R: `a10.py`]. An invariant is proved, so nothing wrong verifies: positive identification only.

**S4. "Never returned", "never stored into a field" hold for the direct text only.** Clean today: `res := loc(block_of(L), offset_of(L))` (the `@self` form, `:24180`, is a whole right side for `res` too), and `v_q.v_ptr_int := v_p`, `res := v_p` with `v_p := L`.
Harmless: the store through a pointer loaded back needs `write` and Silicon refuses it; the base lint passes all of these for an array. Either correct the rule text (RO5s) or refuse `@self` for `res`, and a field store or `res` whose right side is a tied local.

## Notes
- **N1.** `ro_empty_if` accepts any `C`. It assumes nothing (Silicon explores both branches), `inhaling (..) in` and `asserting (..) in` are refused by the `in` rule, and a second statement on the line or a non-empty body is refused. The one real file that needs it
  (`emitted_pointer_global.vpr:65`) has `X == Y`; an equality of two addresses is enough for all files.
- **N2.** An `assert v_q == L` or an alias test in a call no longer ties `v_q` (Audit CL4 SF2 does so for arrays): `assert v_q == L`, then `v_q.v_int := 5`, is clean (`edits/b-assert-eq-store.vpr`). An `assert` gives nothing, so the store must still fail in Silicon [I]. The comment's reason
  ("branches on nothing") is not the one that carries it: say "an `assert` proves an equality that already holds".
- **N3.** The queue accepts both calls' rows in front of the first call also when the calls are separate statements. The rows only choose the error's category and place; each call's own `requires` is proved. The base accepted two runs with a statement between.
- **N4.** `ReadOnlyScalarBlockTests` has 13 lines with `refused(.., "")`, met by any problem of any rule (a map problem too). Each should name its fragment, above all the dropped and doubled rows of the group.
- **N5.** The mutator counts a user's `invariant L.v_T == c` behind the group as a group row: 3 clean mutants on `cstl_loop_holder.vpr:67`. It is a proved row, so no hole; the class should read only the row in front of the liveness row.
- **N6.** An enumeration's value is checked only against `-2^127 .. 2^128-1`; the value in `program_start` of a block that no other method states is trusted, as for every global (0041 item 3).
- **N7.** The amount in the call line itself may be anything beside its asserted rows (`write`, `none`): the same on the base; Silicon proves the callee's `requires`.

## Attacked and held (352 edited files, `audit-gl/edits/`; scripts `a1.py` to `a20.py`)
- **The liveness row**: 15 spellings (doubled, `block_of(loc(K, 0))`, `loc(K, -2)`, `member(..)`, parenthesized, conjoined, guarded, whole, `1 / 2`, `wildcard`, two `forall`s, blanks inside `K()`), each in `program_start`, a holder's `requires` and `ensures`, and a loop: all 60 refused. Two groups in one list (adjacent and apart); dropped
  everywhere; K's row in L's group, exchanged; hidden in a mutable global's row, in front, behind and as a row of its own; through `ga_K` in a loop: refused. Through a tied local in a loop (`acc(lvloc(block_of(v_p)).lv, ..)`, three times) it is accepted: an invariant is proved at the entry, so it must fail there [I, no Silicon run].
- **Shares, values, rows**: other amounts everywhere; value in one place, in `requires` or `ensures` alone, in one holder; `4 + 0`, `04`, `4 || true`, out of range, commuted; flag negated; offset 1; other field; guards; two clauses on a line; a continued line; `false`: refused.
- **Facts**: `X != X`, two lengths, another length, a member fact of a scalar, `lvloc == loc(K, 0)`, a repeated atom; for a structure beside a `const` array another, second, extra or dropped member length and three false `!=`: refused in `program_start`, in a holder and in both. `ro_fact_atom` alone would read `X != X`;
  `_lint_globals_rows` compares the row with the exact list and stops it.
- **Holders**: no group, a group in `get`, `__wf` and the entry; reads and null tests there; two blocks swapped, one twice, one missing; return and call rows missing, swapped, tripled, for one of two calls, moved to another method: refused.
- **Clauses**: `old`, `perm`, `acc` with the block in its amount, `forall`, `unfolding`, `let`, `block_of`, `member`, `L == null`, `L != L`: refused. **Bodies**: stores (direct, tied, tied behind its row, `ga_K`), `inhale`, `assume`, `exhale`, `fold`, arithmetic, a conditional address, two targets, `forperm`: refused.
- **Tags, names, text**: a second tag, one dropped, a longer name, an extra word; `GB_K__0` beside `GB_K__01` (clean, rightly). A bodyless function, a predicate, a bodyless method and an axiom over the block; a pointer global holding `&K`; a function number without a branch: refused.
- **Loop and lend**: a place for K beside its group, a snapshot term dropped, doubled, other share, bound or else: refused. The lend/hold row: another category, `assert true`, its text elsewhere: refused.
- **Mutator**: each class does what its name says [R: code, and a run over 15 other files, 38 classes with mutants, `audit-gl/mut.txt`: clean only N5's three].

## Point 6, the two lints crossed
- **New lint over the base's Viper and the new Viper** (`base/vpr` 17,258 files, `base/st`, my own regeneration of the 51 `const_stat_*` files and the 5,534 self-test files from the frozen g1a): 28,340 files, 0 reports on any file; the two problems are the directory notices "no MANIFEST" [R: `new-lint-over-all.txt`]. So no base file's report differs.
- **Base lint over the new Viper**: 1,055 problems, on 84 files and one directory notice: exactly the files with a scalar block (47 tests, 37 self-test cases). The 4 other test files (`local_name`, `pure_unapplied`, each in two modes) have no block and are clean [R: `base-lint-over-new.txt`].
- The self-test files the base has are byte-identical in g1a [R: `diff -rq`].
- One thing the base refused is accepted now by intent: two calls of a holder of an ARRAY in one expression (`lint-owner/shapes/a2.vpr`: base 3, new 0). See N3.

## Reproduced, and not reached
- Reproduced: `ReadOnlyScalarBlockTests` and `HeldLendTests` (43 tests, OK); the lint-owner's `ro-cell-*`, `ro-lv-*`, `held-*` results, on other files. His `lend-*` results I read in `mut2.txt` only (`mut2` lists 5 clean `ro-value-changed`, `mut4` 2: he removed the three scalar ones from the class between the runs).
- Not reached: `test_lint_mutate.py` whole (his run had not ended at 14:47 New York time); `test_lint_viper.py` whole on the final files (his own open point; it has to run before the commit); a Silicon run of S2 and of the edits marked [I]; Part G2's shapes.
