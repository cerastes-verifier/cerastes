# auditor-p3 report 1 (M4.6 session 9): third, scoped read of question 663's rule on frozen/p5

Binaries `build/m4.6/s9/frozen/p5/` (SHA256SUMS OK; `src/vir/check.cpp` 14:21Z is older than the binary 14:22Z) [R].
Started 14:39Z, written 15:00Z (21 of the 35 minutes). Code read: `src/vir/check.cpp` 285-1250 (`TrustedPointerEq`),
`src/vir/vir.cpp` 2422-2551 (`place_root`, `atom_place`), record 0037 item 12 lines 214-333.
Scratch (probes, outputs, scripts): `/tmp/claude-1000/s/477356763462/scratchpad/p3/` (`p/` 79 programs, `out/` tool output,
`reg/` the regression, `vpr/`, `run.sh`, `tab.sh`). [R] = code read or output of a command of mine; [I] = inferred.
The advisor was not called. Nothing written in the repository; no state file (I cannot write under `$S`).

## Verdict: PASS WITH SHOULD-FIX

No program of mine verifies a claim that a C or C++ run falsifies. Blocking list: **empty**.
Every probe was run in c23 and c++20 through the no-Silicon hook (exit 2 = refused, exit 3 = reached Silicon); 12 of them
were then run through Silicon (c23 only, 3 at a time; one, `k5c_global_both.c`, was a faulty probe of mine, its caller
not owning `g`, replaced by `k5d`). No native run was needed: nothing verified that should not.

## The four attacks

### 1. One cell under two keys without a load: closed [R]
An output is a `Deref` whose place has an unguarded `owns` atom of the `requires` on the same root and steps and no load
(check.cpp 798-808). Two such keys on one cell need two `owns` atoms on it, and every such call fails `permission` at the
call line and nothing else (Silicon, c23):
- by-value field cells `*s.slot` beside `*qq` (`k3_byval_cell.c` L12: "passes `*s.slot` to `g2` twice"), two fields of one
  by-value structure (`k3b_byval_two_fields.c` L12), `s.h->q` beside `p->q` (`v3_byval_nested_ptr.c` L14);
- a member and a parameter on it (`k4f_member_param_both_owned.c` L12), a global and a parameter on it
  (`k5d_global_both_owned.c` L13: "passes `g` to `g2` twice");
- an owning chain's tied deep cell beside a second parameter, with no `a->b == c` in the `requires`
  (`o1_owning_alias_noreq.c` L15, `o2_owning_cell_alias.c` L15: "needs to own the whole allocation of the first").
Refused by the rule (hook, both modes): `*pp == a && pp[0] == b` and `*(pp + 0)` (`k1`, `k2`, `k2b`: no accepted form),
`p->q == a && (*p).q == b` (`k4`: one key, chain tail), `p[0].q` (`k4b`), a member beside a by-value copy (`v1`: two values),
a global's member beside `p == &gs` (`v2`), a parameter on an owned global (`k5b`, Audit P2's `g1`), one owned field and one
not (`k3c`, `k3d`). Refused elsewhere: `(p + 0)->q`, `*&p->q`, `pp == &p->q` (address or arithmetic in a contract), a union
with two pointer members (`u1`, `u2`: "a union (effective types: M8)").

### 2. Input loads that alias an owned cell: no wrong verification; one should-fix (S1) [R]
- A read with no atom and no stated alias is no contract: `r == *qq` beside `owns(*pp)` fails `permission` at the contract
  ("the contract of `g2` reads `*qq` without owning it", `n1_noatom_read.c` L6, Silicon). `reads(*qq)` beside `owns(*pp)`
  with `qq == pp` fails at the call (`n3_reads_alias.c` L12, Silicon).
- A pointer stored in a global: `*gp == b` under `owns(gp)` has no accepted form (`n4`); under `reads(gp)` it is two
  values (`n4b`); `*h->slot == b` under `reads(*h)` likewise (`n5`).
- With the alias stated (`requires(owns(*pp) && qq == pp)`, a STRONG `requires` equality) the cell `*pp` has a second
  name `*qq`, classified an input. Every form that would give the cell a second designation through that name is refused:
  `*qq == a` (`q3`), `!(*qq != a) && *pp == old(*pp)` (`q4`), `*qq == old(*pp) && *pp == a` (`q2`), `*qq == old(*qq)`
  (`n6d`, tie tail), `*pp == old(*qq) && *pp == a` (`q1`, chain tail), `*pp == a && *qq2 == b` (`n6b`). Accepted: the alias
  on the input side of another output's designation (`r == *pp` beside `g == a`, `k5`; `*pp == old(*qq)`, `q5`; `*pp == *qq2
  && *pp2 == b`, `n6`). `n6` under Silicon: `postcondition` at the `return` and nothing else, so it proves nothing false.
  Why that is sound [I]: an accepted STRONG occurrence is stated, same-root, a tie or one output key against one input; an
  owned cell has one output key (attack 1), so each cell gets one designation and the model's equalities form a forest
  from cells to inputs: no two inputs are joined. An "input" that the function can in fact change only lengthens a chain.

### 3. Tie spellings, and ties beside a designation of the same cell: closed [R]
Refused with the chain tail (hook, both modes): `!(P != old(P)) && P == q` (`t1`), `old(P) == P && !(P != q)` (`t2`),
`(c ? P == old(P) : old(P) == P) && P == q` (`t4`), `!!(P == old(P)) && P == q` (`t5`), `P == old(pp[0]) && P == q` (`t6`),
the two in two clauses (`t7`), under guards `(c == 0 || tie) && (c != 0 || P == q)` (`t8`), `!(tie-as-ne || P != q)` (`t9b`),
in two `?:` nodes (`t10`), in one arm (`t11`), `(tie || owns(*z)) && P == q` (`t15`). Refused otherwise: `tie && pp[0] == q`
(`t3`), a tie as a `?:` condition or under `==` of truth values (`t13`, `t14`: value), a tie of a by-value field cell
(`w1`: tie tail). Accepted, each a disjunction of the two: `!(P != old(P) && P != q)` (`t9`), `c ? tie : P == q` (`t12`);
and `P != old(P) && P == q` (`w3`: the first is WEAK). The `not_invalidating` marker's spliced tie is seen by the rule:
marker and `a->b == n` is refused with the chain tail (`ni1`); marker and `a->b->x == q` has no accepted form (`ni2`).
Guards: `a == b || owns(*z)` and `!(a != b) || owns(*z)` in the `ensures` (`t16`, `t17`: two arguments), `a != b ||
owns(*z)` in the `requires` (`t18`) are refused.

### 4. The earlier blocked programs on p5: all refused [R]
All 106 files of `audit-p-probes/p` and `audit-p2-probes/p` (196 runs, hook, both modes): 115 refused by the rule, 32
refused by another rule, 14 "nothing to verify" (the uncalled forms `e0`, `e3`, `e4`, `e5`, `e11`, `h4m`, `h4n`), 35 reach
Silicon. Each blocked program is refused at its contract line in c23 and c++20: B1 `t1`, `t1b`, `t1c`, `t4`, `t3`, `t6`,
`t6b`, `a3` (tie tail); B2 `o2`, `n2` (ordering-null tail), `n1c` (value); B3 `h1_repoint_not_ne` (tie tail), `b1g`, `b4g`,
`b3g`, `b2g`, `h5` and the four non-`g` forms (no accepted form). The 35 that reach Silicon are the forms Audit P2 lists
as accepted or as failing at the call (`c1`, `d1` to `d7`, `e0/e4/e5/e11_called`, `d2_twice`, `s1` to `s3`, `n5`,
`h4p`); I did not run those through Silicon again.

## Should fix
- **S1. The record's reason for an input load is not true of a stated alias** (record 0037 item 12 (iii), lines 274-275:
  "a pointer read after the call through a place the `requires` does not own ...: the function cannot change it"; "The
  invariant", lines 304-307). With `requires(owns(*pp2) && qq2 == pp2)` the function owns the cell that `*qq2` reads, and
  `*pp == *qq2` (`n6_out_out_alias.c`, accepted in both modes) is the relation of two outputs that the record lists as
  refused ("between two outputs"), spelled through the alias. Not blocking: no two inputs are joined and Silicon proves
  nothing false from it (attack 2); what it adds to obligation H is that the pointer stored in `*pp` is the one stored in
  `*pp2`. Either the record says that an input may be a cell the function owns under another name and why one designation
  per cell still holds, or `read_is_input` refuses a root that a `requires` equality ties to an owned place. No test pins
  either reading.
- **Invariant 2 for the third build** [R: `ls tests/memory`, not run]: must-fail `negative/reject_trusted_ptr_cmp_repoint_{tie,desig,
  member,global,not_ne}.c`; must-verify `trusted_ptr_cmp_desig_not_ne.c`, `trusted_ptr_cmp_tie_old_first.c` and their
  `_claim` twins. Present; whether they pass on p5 is the test-mutator's evidence, not mine.

## Notes
- **N1.** `CERASTES_DECREASES(a == b)` on a function without a body reaches Silicon in c23 (`z9_decreases.c`; c++20 refuses
  it as a measure that is not an integer): the rule walks `requires_` and `ensures_` only (check.cpp 326-334). A measure
  states nothing a run can falsify [I]; not pinned.
- **N2.** Neighbours closed by other rules [R]: an ordering against a null constant (`z1` to `z4`: decision 0065 item 5),
  `(uintptr_t)a == (uintptr_t)b` (`z6`), `old(*pp == q)` in C (`z7`: not an lvalue), a predicate instance in a contract
  without a body (`pr2` to `pr4`), a union. `r == (a - b == 0)` reaches Silicon and fails `pointer-comparison` at the
  contract line (`z5_ptr_diff.c` L6), as the record says.
- **N3.** `r == p + i && r == &p[j]` (same-root pair, `w2`) is accepted, as the record says; with `i != j` no run returns.

## Not checked
`run_tests.py` (not in my share), the self-test binary, the lint, the regeneration (il-analyst-663c's report read, not
reproduced). p5 not
rebuilt from source; `audit-p3-full.diff` not compared with the working tree. Whether one comparison node can stand at two
positions of one `ensures` (`seen_`, check.cpp 1078): not determined; a VIR case with a shared node would settle it.
The forest argument of attack 2 is mine [I], tested by the programs named there, not proved. C++ references and member
functions: refused before the rule (`x1`, `x2`), so no C++-only form was attacked. No native run (none was called for).
vlibc's contracts on p5: not run. No process of mine is running.
