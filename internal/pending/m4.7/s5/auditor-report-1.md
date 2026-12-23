# Audit M (M4.7 session 5): the merge of S16's `main` into `m4.7`

Object `e3bf91d9` (`refs/tmp/m4.7-s5-m1`), binaries `S/frozen/m1` (SHA256SUMS checked [R]); contrast `S/frozen/base0` (`58d8bcb6`).
The commit that lands, `refs/tmp/m4.7-s5-m2` (`8f347dde`), differs from it in three documents only (records 0055 and 0076, `questions.md`): no file
under `src`, `scripts`, `tests`, `include` [R `git diff --stat`], so what follows holds for it. `L` = `src/vir/lower.cpp` of the object.
[R] = read in code or in output I produced; [I] = inferred. 13:46Z to 14:12Z. Probes `S/audit-m/p/`, logs and Viper `S/audit-m/out/`, one
line per run in `S/audit-m/batch.log` (56 runs: 52 on m1, 4 on base0; 8 of them refusals that start no prover; never more than two provers of mine at once).

## 0. Verdict: NOT BLOCKING. Points 1 to 3 hold. Two should-fix (tests, lint), neither a wrong verdict.

**Blocking list: empty.** No wrong program verified on `frozen/m1`: 32 runs of wrong programs, none verified (29 exit 1: 25 at the line
made wrong or at the test's `expect:` line, 4 by other rows, `z1` and `k4`; 2 exit 3; 1 time limit, section 3) [R]; the ten correct ones verified. The one wrong program that verifies is on the build BEFORE the merge:
`S/audit-m/run.sh base0 c23 S/audit-m/p/h_wrong.c` (the il-analyst's `h_wrong.c`): **`verified`, exit 0, on `frozen/base0`**; on m1
`error check @ L20` in c23 and in c++20 [R].

Should-fix:
1. **The object holds no test of this row's own form** (notes, "From S16, for Merge M", point 3; invariant 2). The 13 files of
   `S/merge-tests/` are outside the tree. Until they land, the join's two answers on a method without a body (`two_statics`, `by_leaf`
   beside a cell) rest on S16's tests of parameters and on the self-test's Silicon stage.
2. **The lint refuses the Viper of a legal program that the object verifies** (`m1_ok.c`): older than the merge, lint only. Details in 2.4.

## 1. Point 1: the join in `cov_of` and its readers

- **The object is the automatic three-way merge of `lower.cpp` except in two places** [R: `git merge-file` of the three versions,
  `S/audit-m/src/lower.hand.diff`]: the four conflict regions inside `cov_of`, and the reader in `atom()` (`L` 13377 to 13382), which git had
  taken from S16 as `if (by_leaf && facts)`. So the il-analyst's "trap" is real, and it is the only hand edit outside the conflict.
- `cov_of` (`L` 12631 to 12723) [R]: `may_cover` first, `implicit_cover` decides how; `leaf_eqs.emplace_back` only in the `Cover::Leaf`
  branch; `by_leaf` is OR-ed only when `leaf_eqs` is not empty, so **no cell term can be in it**; `two_statics` counts covering `static`
  locals apart from it; `terms` are pushed after the filter (an atom `may_cover` refuses has none).
- `leaf_cover_read` (`L` 12729) lists the leaves of exactly the atoms whose term is in `by_leaf` (same filter, `implicit_cover`'s `Leaf`
  conditions spelled out, `cover_leaf` in both) [R], so under `by_leaf` the chain picks `*res`. Elsewhere the read is the direct one.
- Readers [R code; the Viper where named]:

| reader | `L` | uses | verdict |
|---|---|---|---|
| contract conjunct of a block site | 9572 | `ClosureCarry` | S16's text unchanged. On a method without a body, the dispatcher and `fnptr_ext_<k>` no `static` term is ever in C: a handed-out local that brings a block is refused ((A): `k3`), one whose atom covers an output with a block clause is refused ((B): `k1`, `k2`), a local nobody hands out has no term. `owning` on a function type is refused (il-analyst's `e`; not rerun) |
| `atom()`, distinctness | 13221 | `cov` | unchanged, under `!cov` |
| `atom()`, permissions and facts | 13378 | `cov`, `by_leaf` OR `two_statics` | **the `!cov` guard of the facts is there where two statics cover**: code, and the emitted text (a script over the Viper: the flag and range of `res` stand inside the `!cov` consequent in `fnptr_decl_two_statics_cover.vpr` of the frozen self-test, two cells and no leaf, the case the trap dropped; in `f_make` of `m10_ok`; in `fnptr_ext_1`, `fnptr_call_1` of `m4_ok`; outside it under a one-term cover, as before) |
| read of `*r` | 15957 | `by_leaf`, then `leaf_cover_read` | routed under the leaf terms only. `m4_ok` Viper: permissions under `!((G == res) \|\| (res == SA \|\| res == SB))`, read `((res == SA) \|\| (res == SB)) ? .. : res.v_int`; the same text on `fnptr_ext_1` and `fnptr_call_1` |
| return rows (`atom_returns`) | 23668 | `cov` | unchanged |
| leak row, `block_returns` | 24635, 25189 | `ClosureCarry` | S16's text; bodies only |
| `closure_cover` | 25127 | `cov`, `terms` | S16's text over the filtered terms |

- `f__wf` (`L` 36902, 36944) and `atom()` (`L` 13193) still skip the rows of a site rooted at a `static` local; the rows between two
  written sites stay: `k4_carried_static.c` (an `owning` parameter that carries, beside an `owning static` nobody hands out) gets the tie
  row (L6) and the pairwise row (L8) at the contract, and `invalid-free` at the second free (L17), c23 and c++20 [R].

## 2. Points 2 to 5

**2.1 Finding 7c, attacked with programs (point 2).** All on `frozen/m1`; "ok" verified, each "wrong" refused at the changed line [R]:

| probe | form (declared-only function unless said) | ok | wrong |
|---|---|---|---|
| `h` (il-analyst's) | two-leaf static + static cell, fact, inside the owner | verified | check L20 (c23, c++20); **base0: verified** |
| `m1` | two-leaf static + an `owning` parameter's two-leaf structure, `*r == 5` | verified | four wrong checks, all four reported (L20, 22, 24, 26), c23 and c++20 |
| `m4` | contract type (`fnptr_ext`, dispatcher), two-leaf static + static cell, inside the owner | verified (c23, c++20) | L23 (c23, c++20), L21 |
| `m5` | contract type with two implementers that return a leaf and a cell | verified | (none written) |
| `m6` | `reads(*r)` output | verified | L22, L20 |
| `m7` | guarded output (`r == NULL \|\| owns(*r)`, fact in a second clause) | verified | L23, L21 |
| `m8` | pointer leaves (`int **` result, `*r == NULL`) | verified | L23, L21 |
| `m10` | two two-leaf statics (`two_statics` and `by_leaf` together) | verified | `_a` L22; `_b` **time limit, 300 s** in c23, L20 in c++20 (29 s); `_c` (the same wrong check alone) L20 in c23 (63 s) |
| `n1` | function-pointer cells: a static `struct { op_fn *a; op_fn *b; }`, `op_fn **` result, `*r != NULL` | verified | L18 (c23, c++20), L20 |
| `z1` (Audit A's) | a cell beside a two-leaf structure, two parameters, block clause | | m1: lifetime L20, invalid-free L21, leak L26 (c23, c++20); base0: exit 1 |
| `k1`, `k2`, `k3` | block clause under a covered output: contract type in c++20 with a leaf static and a cell static; a member's block; an `owning` member | | exit 2, `unsupported_declaration` at the local: (B), (B), (A) |
| `k4` | a carried cover beside an `owning static` nobody hands out | (my control lacks the tie: L6, L8) | L6, L8, **L17 invalid-free** |

"A carried cover whose block two holders could claim" is not reachable with a `static` holder on a method without a body: the refusals
stand in front [R `k1` to `k3`; `bodiless_statics` in `check.cpp` 5699 recomputes them on declared-only functions and on `fnptr_ext_<k>`,
which carries the dispatcher's atoms: one set, `encode.cpp` 27825]. With an `owning` parameter as holder the pairwise row is live (`k4`).
`n1` is a form the merge creates (S16's routed read over this row's `fn_` cells): the text is `((res == SA) || (res == SB)) ?
((res == SA) ? SA.v_fn_1_op_fn : SB.v_fn_1_op_fn) : res.v_fn_1_op_fn`, no range, and the lint is clean on it [R].

**2.2 Functions both sides changed (point 3)** [R code, no program]: `stmt()`'s `If` (S16's `Equated` around the then-branch, this row's
`function_type_rows` after: independent); `call_atoms` (`older_text` chooses `own_perm` or `perm`, `less_kept_statics` subtracts from
either: every amount is a ghost argument whose rows are asserted); `runs_last` is set for a dispatcher too and read only by `older_text`;
`apart_receivers` (0065 19d) stays bare for a global key, which a `static` local's place is [I: not run]. Not attacked: no program of
mine lends a `reads` cell through a pointer beside a held group.

**2.3 The lint (point 4).** Function by function over the three versions (`S/audit-m` script): every function of either side is in the
object; only `_held_lend_line`, `lint_held_lends`, `_lint_vpr_once`, `ro_body` were changed by both, and `_held_static_sum` was rewritten.
`lint_cover_guards`, `lint_routed_reads`, `_lend_share_sum`, `_lend_chain_parse` are `main`'s byte for byte; `lint_static_atoms`,
`static_mentions`, `_static_leaf_read` are the branch's [R].
**`_held_static_shares_ok` against both parents** [R: the function called directly, and each parent's own `_held_lend_line` on the same lines]:

| sum after `perm(lvloc(block_of(res)).lv) - ` | branch parent | `main` | object |
|---|---|---|---|
| two locals, each its atom's amount | accepted | accepted | accepted |
| the other local's amount; one local twice | refused | **accepted** | refused |
| an amount that is none of the method's; three terms with a repeat; outside `out_<n> :=`; not followed by `) / (` | | | refused |
| a local's term with the sides swapped, about another place, or naming a leaf of the local | | | refused |
| a local beside a parameter's guarded share | (refused by rule) | accepted | accepted |
| a parameter's term whose GUARD names a `static` local | | | accepted (the guard is not read: `main`'s rule) |
| ONE term, wrong or foreign amount | accepted | accepted | accepted (a one-term sum never parses as a chain: no rule of either side reads it) |

So the object is `main`'s shape rule with the branch's four conditions on every term that tests a `static` local's address, in sums of
two terms or more: nothing of either parent is lost. On the real Viper of `m10_ok.c` (line 218) three mutations (the other local's
amount, one local twice, a foreign amount) are each refused and the file itself is clean [R `S/audit-m/mut/`]. `StaticShareSumTests`: 2 run, 0 failed [R].
The lint over the Viper of my probes: 29 files clean, 3 refused (2.4) [R, one job].

**2.4 Should-fix 2: `lint_static_atoms` refuses `m1`.** `S/audit-m/out/m1_ok.c.m1.c23.vpr:110` "`f_make__1` has no body and states
something of a `static` local that is not the implicit atom ..." and `:108`. Cause [R]: `_static_leaf_read` wants every leaf of the
routed chain to be a `static` local's; here the chain is `SA, SB, PA, PB` (two of an `owning` parameter). **Older than the merge**: the
branch's lint on the branch's Viper of the same file gives the same two lines [R `m1_ok.c.base0.c23.vpr`]. The lint-owner met the same
form (`m11.c`) and had not run Silicon; here `m1_ok` verifies and `m1_wrong`'s four wrong checks all fail. Fix: his proposal (a
parameter's leaves allowed beside a local's), with `m1_ok.c` / `m1_wrong.c` as the pair; until then no test of that form can land.

**2.5 Question 747 (point 5).** `routine_has_contract`, `bodiless_callee_usable`, `callee_for_call` are byte-equal to `eeaa315d`
[R `S/audit-m/src/q747.*.txt`]; `src/backend`, `src/driver`, `include` are the branch parent's, unchanged by the merge [R]. Four
`call_no_contract_struct_*.c` and `call_no_contract_operator.cpp`: exit 2, `cerastes-call_without_contract` [R; lines 17 and 21 read, the others by exit status].

## 3. Notes

1. **One leaf beside a cell is exit 3** (`m3_ok.c`: a static `struct { int a; char c; }` and a static `int`, both handed out, `*r == 5`):
   "internal check: well-formedness of the contract of `make` ... insufficient permission to access res.v_int", on m1 and on base0 alike
   [R]. Fail closed, no diagnostic; the class of the il-analyst's `c_two_cells_fact` and of the test-mutator's decision 1 (`leaf_cover_read`
   routes from two leaves up). Home as theirs.
2. `m10_wrong_b.c` in c23 ran into the 300 s limit once (exit 124, a second run beside it); not repeated. The same file in c++20 and the
   same wrong check alone in c23 are refused at L20. No process was left (checked in `ps`).
3. (B)'s message ("that block would be lost without a leak report") is printed for covers that carry nothing (`k1`, `k2`); the
   il-analyst's doubt 2. Wording only.
4. The self-test binary cannot see the trap of section 1: `fnptr_decl_two_statics_cover` has no text check, only Silicon's
   well-formedness would fail [I]. A dropped `two_statics` is fail closed (unframed facts), not a wrong verdict.
5. S16's must-fail tests, six of them in c23 on m1, each at its `expect:` line (L24, L24, L28, L27, L20, L18) [R]. No existing test
   differs from both parents; the one `expect:` line that goes (`heap_loop_null_root_receiver_false_alarm.c`) is `main`'s own deletion [R].
6. No `inhale`, `assume`, axiom or domain in the lines the merge adds to `src/vir` (one comment holds the word "assume") [R].

## 4. Reproduced, and not

Reproduced [R]: SHA256SUMS of `frozen/m1`; the self-test on the frozen binary (`S/audit-m/st`): 5067 lowering cases, 1525 rejection
cases, 0 problems, 10134 files, 104 `s16*`; `h_wrong` verified on base0 and refused on m1, `h_ok` verified; the trap in `atom()`; the
lint-owner's false refusal and that the branch has it.
Not reproduced: the il-analyst's `a`, `b`, `c`, `d`, `d2`, `d3`, `e`, `f`, `g` (my variants stand beside them); its comparison of the
self-test files with base0 (57 differ); the lint-owner's corpus (19,296 files) and suites; the test-mutator's 13 merge tests.

## 5. Not reached

`lint_mutate.py`, `test_lint_viper.py` and `test_lint_mutate.py` beyond the one class; `selftest.cpp`'s join; Silicon on the self-test
cases; S16's must-verify tests and its tests in c++20; most probes in c++20 (10 runs of 52); a program for point 3 (lend texts, the loop
rule); two files as a pair; `m5` with a wrong implementer; the regeneration (not mine). I wrote `S/auditor-m-state.md` (common rule 7)
beside the two paths the briefing names.
