# Design L1 (question 657): the loop's place-liveness snapshot against a held group

Author: il-analyst-l1, M4.6 session 7, phase 1 (design only; nothing under `src/` was edited). Every claim is [R] (read in code
or output I produced: file:line or command) or [I] (inferred). Scratch: `$S/il-analyst-l1/` (`S=$W/build/m4.6/s7`, `W` the
worktree). Binary used: `$S/frozen/m3/` (every "exit 3" below is `$S/frozen/m3/cerastes verify <file>`; Silicon runs go
through `$S/il-analyst-l1/run.sh` and `sil.sh`, probes in `p/`, hand-edited Viper in `e/` and `v/`).

## Outcome

* Cause CONFIRMED and sharpened. It is not about argv, string literals only, or fractional amounts: **a loop that carries a
  parameter/derived/heap place (its automatic liveness invariant `p != null ==> acc(lvloc(block_of(p)).lv, kl_p)`) in a function
  that holds a group (a string literal's or a read-only `const` global's) exits 3**, whatever the place's amount (an `owns`
  place fails too) and whatever the group's origin (a `static const` array fails with no literal in the program).
* Fix (B): the loop-entry snapshot of the place's liveness takes the place's OWN amount: `kl := perm(lvloc(block_of(P)).lv)`
  minus, for every group the loop carries, `(lvloc(block_of(P)) == lvloc(G)) ? S : none`. Verified by hand-edited Viper under
  Silicon on every reproducer (list below). A second shape of the same double count, the value/flag snapshots `kv`/`kd` of a
  CELL place over the group's field, needs the same adjustment (fix B-V); without it those programs still exit 3 (fail closed).
* Byte-identity: no program in the suite changes (scan of the 12,081 kept Viper files of `$S/m3/vpr`: 0 loops with a
  place snapshot and a group row except an ARRAY place beside a `const` global group, which this fix does not touch).
* The lint must learn the arithmetic form (it refuses "arithmetic" in a `Perm` local today, `scripts/lint_viper.py:3729`).

## 1. The cause

[R] `a_lit_in_main.vpr` (`$S/il-analyst-l1/a_lit_in_main.vpr`, from `a_lit_in_main.c`, `main(int argc, char **argv)` with
`const char *name = "prog"` and a loop over `argv`):

```
 43:  ensures acc(lvloc(block_of(LIT_1())).lv, write / 2)        // program_start: the literal's group, fixed share
 53:  ensures acc(lvloc(block_of(p_argv__1)).lv, write / 2)      // program_start: the argv place's liveness, amt_0 = write / 2
 79:  kl_p_argv__1__0 := perm(lvloc(block_of(p_argv__1)).lv)     // the loop-entry snapshot (lower.cpp:28564)
 86:    invariant (p_argv__1 != null) ==> acc(lvloc(block_of(p_argv__1)).lv, kl_p_argv__1__0)   // the place's liveness (28622)
100:    invariant acc(lvloc(block_of(LIT_1())).lv, write / 2)     // the carried literal group (held_group_rows, 29033)
118:    assert (p_argv__1 != null) ==> (!(perm(lvloc(block_of(p_argv__1)).lv) < kl_p_argv__1__0))
```

Nothing tells Silicon `block_of(p_argv__1) != block_of(LIT_1())` (a parameter's block and a literal's block are unconstrained
terms). In a model where they are equal, `perm(lvloc(block_of(p_argv__1)).lv)` at line 79 is the place's `write/2` PLUS the
literal's `write/2`; the invariant then asks `kl` (that sum) for the place and `write/2` again for the literal group:
`kl + write/2` against `perm`. Silicon reports (raw, `e/a0.vpr.sil`): "Loop invariant p_argv__1 != null ==>
acc(lvloc(block_of(p_argv__1)).lv, kl_p_argv__1__0) might not hold on entry. There might be insufficient permission to access
lvloc(block_of(p_argv__1)).lv (a0.vpr@86.15--86.90)". The driver renders it as the internal check because every automatic invariant
carries category `internal` (lower.cpp:26444 `auto_invariant`: `invariant.not.established` and `invariant.not.preserved`).

Two alternatives I tried by hand on the same Viper, to be sure it is this and nothing else:

* guard the invariant (the existing precedent, lower.cpp:27880-27890, adds `lvloc(block_of(p)) != lvloc(block_of(a))` to a
  place's `gl` for every array place): `((p != null) && (lvloc(block_of(p)) != lvloc(block_of(LIT_1())))) ==> acc(...)`
  (`e/a_guard.vpr`): the entry row now holds but Silicon fails the END-OF-BODY assert `p != null ==> !(perm(...) < kl)` (line
  118: in the aliased model `perm` is the literal's share only, below `kl`): A is incomplete without also reguarding
  the asserts at lower.cpp:29419/29425/29497; rejected.
* adjust the snapshot (B, below; `e/a_snap.vpr`): "Silicon finished verification successfully".

Which programs hit it, with evidence (all `exit 3`, same message, on `frozen/m3`, from `p/*.c.out` and the `.c.out` beside the
reproducers):

| shape | probe | result |
|---|---|---|
| `main(argc, argv)`, loop reads `argv[i]`, literal in `main` | `a_lit_in_main.c` | exit 3 |
| the same, the literal in another function (called or not) | `b_lit_elsewhere.c`, `c_lit_elsewhere_called.c` | exit 3 |
| the same with a `static const int K[2]` and NO literal | `p/w1_argv_const_global.c` | exit 3 (the read-only group, not the literal, is the other holder) |
| the same, no literal, no const global | `p/w2_argv_nolit.c` | verified |
| `reads_range(int *p, n+1)`, literal, loop reads `p[i]` | `p/q2` family, `p/r3` (const global), `p/r6` (`char *p`) | exit 3 |
| `owns_range(p, n+1)` (amount `write`), literal, loop reads `p[i]` | `p/r4_owns_range_lit_read.c` | exit 3 |
| `owns(*p)` cell, literal, loop reads `*p` | `p/r5_owns_cell_lit_read.c` | exit 3 |
| `reads(*p)` cell, literal | `p/q4_cell_read.c` | exit 3 |
| the same shapes, but the loop does NOT touch `p` (`c++; i++;` only) | `p/p1`, `p3`, `p4`, `p5`, `p7` | verified (the loop carries no place: `grep -c kl_ v/p1.vpr` is 0) |
| two literals | `p/t2_two_lits.c` | exit 3 |
| a local pointer alias `int *q = p;` | `p/t1_alias_local_lit.c` | exit 3 (still the param place `kl_p_p__0`) |
| a LOCAL array / local cell / global cell / malloc'd block beside a literal, loop carries it | `p/s1`, `s2`, `s3`, `s4`, `u2` | all verified: those blocks are provably distinct from the literal's |

So: not every program with a range or entry place, a held group and a loop; exactly those whose loop CARRIES a place whose
block is a parameter's (or a derived/loaded pointer's: [I], `p/u1_derived_lit.c` was rejected by the front end before Silicon, so
the derived-key form is unprobed) and whose function holds a group. A function holds groups when its body (or a callee's) names
a literal or a read-only global; the entry holds every literal and every read-only global (lower.cpp:13389, 13513; `has_start`).
The loop carries the groups when `stmt_touches(&s)` or it leaves by a return/jump (lower.cpp:29019-29035); a loop carrying a
place touches memory, [I] but the fix must use the same decision (see "Edit sites").

## 2. The fix

**B (liveness).** Where the entry code assigns the place's snapshot (lower.cpp:28563-28565,
`assign(entry, pl.kl, live_perm(lv_of(pl)))`), when the loop carries the held groups and the place is not a local cell or a
global (`!pl.cell && !key_is_global(pl.param)`: a parameter, derived or heap place), assign instead

```
kl := perm(lvloc(block_of(P)).lv) - ((lvloc(block_of(P)) == lvloc(G1)) ? S1 : none) - ((lvloc(block_of(P)) == lvloc(G2)) ? S2 : none) ...
```

one term per held group in `held_group_rows` order (read-only globals by id, then literals by id), `Gk` the group's `block_of(LIT_k())`
or `GB_K__n()` (the term its own `acc(lvloc(...).lv, S)` row names), `Sk` that row's share (`write / (L + 1)` for a literal,
lower.cpp:13398, `write / 2` for a read-only global, 13525). The invariant row (28622), the catch-all `if (kl > none) { }`, the
loop-end asserts (29419-29497) and the guards are UNCHANGED text.

Why it is sound (decision 0038 item 3: the snapshot is what the loop frames of the place so the body can neither lose nor
conjure it): the invariant's total on that cell is `kl' + sum of the shares of the groups whose liveness cell is equal to the
place's`. In every model that is `perm - sum(aliasing shares) + sum(aliasing shares) = perm`: exactly what the function holds at
the loop head; never more (the entry row is provable), never less (nothing the function held is dropped from the loop's
invariant, so the body still has everything and a body that consumes any of it still fails the end-of-body assert or the
invariant). In a model where the cells differ the new terms are `none` and `kl'` is today's `perm`: the verdict of every
program that verifies today is the same. [I] in the aliased model the end-of-body assert `perm_after < kl'` is weaker than the
invariant (a body that consumes at most one share goes through the invariant instead); checked on the twin
`p/x1_consume.c` (a callee that consumes `reads_range(p, n+1)`) with the adjustment applied by hand (`v/x1.B.vpr.sil`): Silicon
reports two errors, both the user-level `assert` rows of the loop (`Assert might fail ... perm(...) < kl` and the range
permission row), no invariant-preservation error: the twin keeps failing with the loop's `permission` error (without the
literal it is `x0_consume.c:13: error: permission: an iteration of this loop ends without the permission to p[0..n + 1) that it
began with`). The twins still to run on the real build are item 4.

**B-V (the value and flag snapshots of a cell place over the group's field).** Same double count one level down: a cell place
`reads(*p)`/`owns(*p)` whose pointee has the group's field (`char` beside a literal, `int` beside a `const int` array) snapshots
`kv := perm(p.v_f)`, `kd := perm(p.d_f)` (lower.cpp:28576-28581) while the group's quantified rows `acc(loc(b, k).v_f, S)` /
`d_f` hold the same cells when `p` is one of them. After B alone: `p/r1_char_cell_lit.c` and `p/r2_int_cell_const_global.c`
still fail ("Loop invariant (forall k ... acc(loc(block_of(LIT_1()), k).v_schar, write / 2)) might not hold on entry",
`v/r1_char_cell_lit.B.vpr.sil`; the same for `GB_K__0()` in `v/r2...B.vpr.sil`). With

```
kv := perm(P.v_f) - ((block_of(P) == B && offset_of(G) <= offset_of(P) && offset_of(P) < offset_of(G) + N) ? S : none) - ...
kd := the same over d_f
```

(`B`, `G`, `N` the group's block, first cell and cell count: a literal's `block_of(LIT_k())`, `offset_of(LIT_k())`, its size; a
read-only global's `GB_K__n()`, `0`, its count; only groups whose field `use_cell_type(element)` equals the place's `suffix`)
both verify (`v/r1.BV.vpr.sil`, `v/r2.BV.vpr.sil`). Range places (`reads_range`, `owns_range`) need nothing: their invariants use the
ghost amount `amt_k` syntactically, not a snapshot (`p/r6_char_range_lit_read_sum.c` verifies with B alone). Array places (`ap`),
heap array parts (`harrs`, Part D: a snapshot of the same kind, never probed [I]) and tokens are not touched; a
`harrs` part beside a same-field group would be the same shape, stays an exit 3 (fail closed): list it as a limit unless the
orchestrator wants it probed.

**Decision for the orchestrator (an owner's rule, "prefer completeness now"):** I recommend B and B-V together. B alone
fixes every reproducer of question 657; B-V closes the same defect for the char/int cell places (r1, r2: today also exit 3, and
likely to be met: a `char *p` parameter, a literal, a loop). Its cost is one more lowering block and one more lint form.
If you want the smallest fix, ship B and pin r1/r2 as exit-3 limits.

Narrowing and identification: the adjustment is positively identified by (the function holds at least one group) AND (this loop
carries the groups) AND (the place is a live, non-cell, non-global place; for B-V a value place of the group's field). I did not
narrow to "parameter places only": heap places (a pointer local) and derived places have the same unconstrained-block problem,
and applying B to a heap/local/global place is harmless: I applied it by hand to `s1`..`s4` and `u2` (local array, local cell,
global cell, malloc'd block, local char cell, all with a literal and a carrying loop, all verified today) and Silicon still
verifies each (`v/s?_*.B.vpr.sil`, `v/u2*.B.vpr.sil`). If you prefer the program text of those to stay as it is (no passing test has
that shape: see item 3) the predicate `!pl.cell && !key_is_global(pl.param)` is the one to use, as above.

## 3. Byte-identity

[R] `python3 $S/il-analyst-l1/scan.py $S/m3/vpr` (m3 = the whole suite's kept Viper, tests and doc examples, both modes; 12,186
files): "loops with kl live 2439, with kl and group lv 4"; the 4 are `const_array_beside_mutable.c` and
`negative/const_array_beside_mutable_wrong.c` in both modes, whose `kl_ga_g__0__0` is a GLOBAL ARRAY place (`ap.kl`,
lower.cpp:28703), a different site this fix does not change (and `scan2.py`: of the 28 loops in the suite that carry a group
at all, 24 carry no place and 4 are those). No loop in the suite carries a parameter/derived/heap `Place` snapshot and a group,
so with either predicate the regenerated suite is byte-identical to `$S/m3/vpr` (to be checked in phase 2 with
`scripts/regen_vpr.py` and `scripts/vprdiff.py` against it; expected: empty diff, `.map` too, since the assignment stays on one
line). Programs whose Viper will change: those with such a loop, today either exit 3 (the reproducers) or the passing local/heap
shapes `s1`..`s4`, `u2` if the broad predicate is used (none in the suite or the docs).

## 4. Self-test cases and C tests

Self-test cases (VIR-level, a new `src/viper/selftest_cases72.inc`, in the style of `selftest_cases71.inc`'s `ma_*`: `lcv`
verifies, `lc` with `k.fail(...)` fails; the entry builder `entry(k)`, `loop_prog` (line 125) and `ma_lit_one/two` (505-512,
whose comment at 476 names this limit and says "No loop over argv") are the templates; the comment at 476-477 should be updated
by the owner of that file when 657 lands):

must verify (`lcv`):
1. `mb_loop_lit`: `loop_prog` plus one literal (`a_lit_in_main.c`); `has` the snapshot line with one subtraction.
2. `mb_loop_lit_two`: two literals (each `write / 3`): two subtractions, in id order (`t2`'s shape on the entry).
3. `mb_loop_ro_global`: a `read_only` global beside the argv loop (`w1`): the subtraction with `write / 2` and `GB_K__n()`.
4. `mb_range_lit`: a non-entry function, `reads_range(p, n + 1)` of `int`, a literal, a loop reading `p[i]` (`r6` with `int`).
5. `mb_owns_range_lit` (`r4`), `mb_owns_cell_lit` (`r5`): an `owns` place (amount `write`) also fails today, so also covered.
6. (B-V) `mb_cell_char_lit` (`r1`) and `mb_cell_int_ro` (`r2`).
7. a negative-free control: a loop that does not touch the place (`p1`) keeps the text of today (`lacks` the subtraction).

must fail (twins, `lc`), each its own cause:
* `mb_loop_lit_store`: the argv loop stores `argv[i] = NULL` (the place is `reads`: the store's `permission` row; the
  literal must not make the store provable).
* `mb_range_lit_consume`: the body calls a callee that consumes `reads_range(p, n + 1)` (`p/x1_consume.c`; expected: `permission`,
  "an iteration of this loop ends without the permission to p[0..n + 1) ...").
* `mb_owns_range_lit_free`: `owns_range` place, the body frees the block (a loop that frees): `permission`/`leak` as the
  no-literal twin.
* `mb_range_lit_write`: `p[i] = 0` through a `reads_range` place beside a literal: `permission` at the store.
* `mb_loop_lit_wrong`: `check(count == argc - 1)` after the loop (a vacuity twin, as `ma_loop_wrong`): the group rows and the
  adjusted snapshot must not make the loop vacuous.
* `mb_lit_store`: `name[0] = 'x'` through the literal in the loop body: still `permission` (the group has no `write`).
* (B-V) a store through the char cell place `*p = 'x'` beside a literal where `p` is `reads(*p)`: `permission`.

C tests (the test-mutator; `tests/memory/`, both modes where C++ has the same spelling; names are a suggestion):
verified: `main_args_lit_loop.c` (= `a_lit_in_main.c`), `main_args_lit_elsewhere.c` (= b), `main_args_lit_elsewhere_called.c`
(= c), `main_args_const_global_loop.c` (= w1), `reads_range_lit_loop.c` (int range, `r6`), `owns_range_lit_loop.c` (`r4`),
`owns_cell_lit_loop.c` (`r5`), `reads_cell_char_lit_loop.c` (`r1`), `reads_cell_int_ro_global_loop.c` (`r2`),
`reads_range_two_lits_loop.c` (`t2`), and the untouched-place control `reads_range_lit_loop_untouched.c` (`p1`).
must-fail in `memory/negative/`: `main_args_lit_loop_store.c` (a store through argv in the loop, `permission`),
`main_args_lit_loop_vacuity.c` (`check(count == argc - 1)`), `reads_range_lit_loop_consume.c` (`x1`), `reads_range_lit_loop_write.c`,
`owns_range_lit_loop_free.c`, `reads_cell_char_lit_loop_store.c`, and `lit_loop_store_literal.c`. Pre-register each verdict
from this document; the error lines are the test-mutator's to measure on the first run (invariant 1).

## 5. The lint

[R] What the lint pins today: `lint_perm_locals` (`scripts/lint_viper.py:3683`) refuses any `Perm` local assigned something
other than `perm(...)`, `none`, `write` or a conditional of those: message at 3727-3729 "a snapshot is `perm(...)`, `none`,
`write` or a conditional of those, never arithmetic or another variable (decision 0038 item 9)", via `perm_value_ok` (3360).
The new snapshot is arithmetic, so the lint REFUSES it as the encoder would emit it. There is a precedent for exactly this
kind of extension: `PermCap` (3320), built for literal holders only (`lits.cap_methods`, 3706-3713), accepts the lend cap
`(E < (write/D)) ? E : (write/D)`. What the lint must learn, minimum (the lint-owner designs the form and the mutants):

1. `perm_value_ok` accepts, for a `Perm` LOCAL named `kl_*` (and, B-V, `kv_*`/`kd_*`) of a method that holds groups, the form
   `perm(lvloc(block_of(X)).lv)` minus one term `((lvloc(block_of(X)) == lvloc(G)) ? S : none)` per held group, where `X` is the
   SAME variable as the `perm` argument's, `G` and `S` are the `lvloc` term and the share of an `acc(lvloc(G).lv, S)` row of
   a group the method holds (the literal ids of `LiteralRows.held`, the shares `write / (L + 1)` / `write / 2`; the loop's own
   invariants carry the same rows, so the cross-check can be made against them), each group at most once, in
   `held_group_rows` order; nothing else (not a different share, not an added term, not a plus). The same for B-V with
   `perm(C.v_f)` / `perm(C.d_f)` and the cell condition `block_of(C) == B && offset_of(G) <= offset_of(C) && offset_of(C) <
   offset_of(G) + N` against the group's value rows. Refuse (mutants): a wrong share, a group the method does not hold, a term
   under another `X`, a `+`, a duplicate, a term dropped, the subtrahend not `none` in the else arm.
2. The loop-end asserts (`!(perm(...) < kl)`) and the invariant `acc(lvloc(block_of(X)).lv, kl)` keep their text (the lint's
   rules on them need no change).
3. A fixture beside `scripts/testdata/part_m_args/argv_loop.vpr` (Part M's argv loop without a literal, in
   `$S/lint-owner-m2/part-m.diff:1191`) with the literal/const-global variants and `lint_mutate.py` classes for the mutants
   above; the header paragraph at `scripts/lint_viper.py:86-91` and its decision text (record 0075 item 17 or a new item) say
   what the amended rule is.
The rows of Part M's entry (the 13 `ensures` of `program_start`, `amt_0`) do not change.

## Edit sites (code phase, after `$S/go-l1.md`)

* `src/vir/lower.cpp` only (the one holder); no VIR type change: `BinOp::Sub` on Perms and `ite` of Perms exist (lower.cpp:22810
  builds `perm(..) - returned`; `min_perm` at 384 is an `ite`). The emitter prints both already.
* a helper `group_lv_terms()` (each held group's `lvloc` term, share, field, block/first/count for B-V) beside `held_group_rows`
  (13575); the loop's decision "carries the groups" (today made at 29019-29035, AFTER the snapshots at 28563) must be hoisted
  and shared, so that the subtraction applies exactly when the group rows are in the loop's invariants.
* the two assignment sites 28564 (`kl`) and 28576-28581 (`kv`, `kd`).
* Nested loops: the inner loop's snapshot is assigned inside the outer body by the same code; no extra site.
* Not changed: the invariant rows, `catch_all`, guards, asserts, `ap.kl` (28704), `harrs`, ranges.

## Residual limits to pin (fail closed, home M8 unless the orchestrator widens)

* `harrs` snapshots / array places of unconstrained blocks beside a same-field group: unprobed [I]; would stay exit 3.
* A derived-key place (`reads(**pp)`-shaped) beside a group: unprobed (the front end rejected my probe `u1`).
* `main_args_nullptr.cpp`-style and C++ mode: not run by me; the lowering is mode-blind.

## Evidence index

Raw outputs: `$S/il-analyst-l1/*.c.out`, `p/*.c.out` (frozen/m3 driver runs, exit codes at the end of each), `e/*.sil`,
`v/*.sil` (Silicon on hand-edited Viper; the edit is `xform.py`'s B for `*.B.vpr`, the BV files edited by hand with the
cell condition quoted above), scans `scan.py`/`scan2.py`. No process of mine is running (`ps` shows no `silicon.jar`).
