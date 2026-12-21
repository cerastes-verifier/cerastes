# auditor-p report 1 (M4.6 session 9): question 663's rule, a pointer comparison in a trusted contract

Snapshot `refs/tmp/m4.6-s9-p` (`47d7fc3a`), binaries `build/m4.6/s9/frozen/p2/` (SHA256SUMS OK, rechecked 2026-12-21 12:45Z).
Probes, outputs and native runs: `/tmp/claude-1000/s/477356763462/scratchpad/` (`p/` the programs, `out_*.txt` the tool's output,
`native/` the compiled runs, `run.sh` the runner). [R] = read in code or produced by a command of mine; [I] = inferred.

## Verdict: BLOCKING

Two classes that the second build added are not sound: seven programs verify a claim that a real run falsifies, on frozen/p2, in
both modes. Everything else I attacked held. The rule writes nothing into the Viper of an accepted program.

## Blocking

### B1. The frame tie (iv): the chain rule does not see a tie and a designation of one cell, and a tie may read two different cells

Every program below: `f` returns 1, its contract says `r == 0`, `cerastes verify` prints `verified` (exit 0) in c23 and c++20 [R].
The control of each (the two pointers made identical) fails `postcondition` at the `return`, so the contracts are not vacuous [R:
`out_t1_ctl.c.txt`, `out_t3_ctl.c.txt`, `out_t6b_ctl.c.txt`]. Built with gcc-16 (-O0 and -O2) against the bodies given, `f()`
returns 1 for `t1` (B1a), `t3` (B1b), `t6` and `t6b` (B1c): `x` and `y` are adjacent on its stack. With clang-21 they are not and
the callee aborts (`t1`, `t6`), which the contract allows too [R: `native/`]. The variants named under B1a verify in both modes as well.

- **B1a, the same cell spelled another way** (`p/t1_tie_alias_idx.c`; body `if (*pp != q) abort();`):
  ```c
  void tie(char **pp, char *q)
      CERASTES_REQUIRES(cerastes_owns(*pp))
      CERASTES_ENSURES(cerastes_owns(*pp) && pp[0] == cerastes_old(pp[0]) && *pp == q);
  int f(void) CERASTES_ENSURES(r, r == 0)
  { char x[1] = {0}; char y[1] = {0}; char *p = &x[1]; tie(&p, &y[0]); return 1; }
  ```
  This is the pinned `negative/reject_trusted_ptr_cmp_tie_and.c` with `pp[0]` for `*pp` in the tie. Same outcome for
  `*(pp + 0)` (`t1b_tie_alias_plus0.c`), `pp[i]` with `requires(i == 0)` (`t4_tie_param_idx.c`) and `b[0].q` beside
  `b->q == q` (`t1c_tie_alias_member.c`).
- **B1b, the same cell through another root** (`p/t3_tie_load_alias.c`), canonical spellings only:
  ```c
  void tie(char **pp, char ***ppp, char *q)
      CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_reads(*ppp) && *ppp == pp)
      CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_reads(*ppp) && **ppp == cerastes_old(**ppp) && *pp == q);
  /* caller: char *p = &x[1]; char **pp = &p; tie(&p, &pp, &y[0]); return 1; */
  ```
  The STRONG `requires` equality (accepted by the mirror) lets `owns(*pp)` frame the read of `**ppp`.
- **B1c, a tie whose two sides read different cells** (`p/t6b_tie_repoint.c`; body
  `if (a->b->x == n->x) a->b = n; else abort();`), canonical spellings, the doc page's own tie:
  ```c
  struct leaf { char *x; };  struct mid { struct leaf *b; };
  void swap_in(struct mid *a, struct leaf *o, struct leaf *n)
      CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_reads(*o) && cerastes_reads(*n) && a->b == o)
      CERASTES_ENSURES(cerastes_owns(*a) && cerastes_reads(*o) && cerastes_reads(*n) && a->b == n
                       && a->b->x == cerastes_old(a->b->x));
  /* caller: l1 = { &x[1] }, l2 = { &y[0] }, m = { &l1 }; swap_in(&m, &l1, &l2); return 1; */
  ```
  The function has only `reads(*n)`: it cannot store anything in `n->x`, so the tie states `old(n->x) == old(o->x)`, a
  relation of two inputs. Obligation H ("returns or stores that very pointer") does not cover it. `p/t6_tie_repoint.c` (no `o`)
  and `p/a3_owning_chain_tie.c` (an owning chain) are accepted by the checker in the same way.

Cause [R: `src/vir/check.cpp`]: `frame_tie` (944-962) gives a tie the output's key only where `role(P)` is an output, else a key of
its own tree (`{3, ser(P)}`); `designate` (1067-1087) compares designations of equal keys only; `tie_place` (843-863) accepts
`ElemAddr` and any chain of loads, while `role` (744-781) knows no `ElemAddr` place and keys by root. So a tie of tag 3 never meets
any designation. The record's sentences "for the chain rule the tie is a designation of `P` (`P == old(P) && P == q` is refused)" and
"one it writes or re-points falls under obligation H" (0037 item 12 (iv), record lines 282-286) are not true of the code, and the
second is not true of H as the record defines it.
Direction for the fix [I, not built, the orchestrator's to decide]: a syntactic key cannot say that two places are different cells
(B1b), so either a tie conflicts, as the chain rule's designations do, with every designation of a stored pointer that is not its
alternative, or it is accepted only where no designation of a stored pointer stands in the contract; and a tie through a load only
where each load before the last is tied too in the same conjunction (what `not_invalidating` splices) or is read through a place
that no atom of the `requires` can write. Remove `ElemAddr` from the tie's grammar or key it. The existing tie tests
(`trusted_ptr_cmp_tie_reads.c`, the `ni_*` pair, `owning_field_bodiless_chain.c`) hold no designation of a stored pointer [I].

### B2. An ordering with a null operand: C++ says true, the model says false

C++20 [expr.rel]/5: two pointers that compare equal satisfy `<=` and `>=`; two null pointers compare equal. The lowering's
ordering statement is `one_object(a, b) && offsets compare`, and `one_object` holds `a != null && b != null`
[R: `src/vir/lower.cpp` 7636-7660]. So for `<=` and `>=` the model's reading is false where C++'s is true, in two accepted classes.
Every program below verifies `r == 0` in c++20 (and c23) [R] and its native run prints `f() = 1` with g++-16 and clang++-21 -O2
[R: `native/`]; no adjacency is needed. Controls with a non-null pointer fail `postcondition` [R: `out_n2_ctl.cpp.txt`,
`out_n1c_ctl.cpp.txt`, `out_o2_ctl.c.c23.txt`].

- **B2a, a designation by a lone ordering** (`p/n2_desig_null.cpp`; body `return p;`, which meets H to the letter):
  ```cpp
  char *id(char *p) CERASTES_ENSURES(r, p <= r);
  int f() CERASTES_ENSURES(r, r == 0) { char *q = id(nullptr); (void)q; return 1; }
  ```
  and on a stored pointer (`p/o2_tie_ord_null.c`; body empty):
  ```c
  void adv(char **pp) CERASTES_REQUIRES(cerastes_owns(*pp))
      CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_old(*pp) <= *pp);
  int f(void) CERASTES_ENSURES(r, r == 0) { char *p = NULL; adv(&p); return 1; }
  ```
- **B2b, a same-root ordering (ii')** (`p/n1c_le_null_old.cpp`; body `return p <= p;`), not under H at all:
  ```cpp
  bool le(char *p) CERASTES_ENSURES(r, r == (p <= cerastes::old(p)));
  int f() CERASTES_ENSURES(r, r == 0) { bool s = le(nullptr); if (s) { return 1; } return 0; }
  ```
What already closes the neighbours [R]: `p <= p` is refused by `self_comparison` (`out` of `n1_le_null.cpp`, `n3_req_null.cpp`);
`p <= p + i` draws "null-dereference: adds to `p`, which may be null" in the contract's own check (`n1b`, `n3b`), so the taught
form `p <= r && r < p + n` needs `p` non-null and the mirror's same-root half is not reachable with a null (`old` is not written in
a `requires` [I]). In C the comparison of two null pointers is undefined (C17 6.5.8p5): there the contract itself is undefined at
null and the same programs still verify; the record should say which reading it takes.
Direction [I]: accept an ordering (designation, chain, same-root) only where the contract shows its input operand non-null (an
unguarded atom on the root, or arithmetic on it in the occurrence, whose row does it), or change what `<=`/`>=` say for two equal
pointers in the lowering (that changes Viper: no longer "only refuses").

## The briefing's questions

1. **The criterion.**
   - WEAK, orderings included: sound [I]: the model's `a <= b` (one block, ordered) implies C's, so C's negation implies the model's.
   - STATED: sound [I] on the premise the code rule already rests on (two live cells of one type at one address are one model cell).
     String literals do not break it: the model does not hold two literals distinct (`s1_lit_stated.c`, `s2_lit_code.c`,
     `s3_lit_tail.c` all fail `postcondition`) [R]. Code matches the record (check.cpp 290-315, 783-794); the pages omit "no offset".
   - Same-root: sound for `==`/`!=` [I]; rows, a cast and `p - q` in a `pure` body are refused by the front end (`m1`, `m2`, `n4`,
     `c1`, `d1`) [R], so no sub-array one past its end is reachable. Not sound for `<=`/`>=` at null: B2b.
   - Designation by `==` and the chain rule: sound under H [I]; code right (polarity, alternatives, two clauses, `!(.. || ..)`):
     `x3_nullptr.cpp`, `t5_tie_global.c`, `a2_ni_desig.c` refused with the chain tail [R]. `read_is_input` (664-668) decides by
     root, so in B1b `**ppp` is an "input" that the function can write through `pp`; without a tie that is harmless [I]: each
     output carries one designation, so no two true inputs end in one component. With a tie it is B1b.
   - Designation by a STRONG ordering: B2a. Apart from null, the promise it needs is wider than H as written: "into the same array
     object", and C and C++ also order two members of one struct, which the model does not place in one block [I; `o1_member_order.c`
     shows the model treating a result under `p < r` from `&s.a` as possibly one past `s.a`, error `pointer-comparison`, no escape].
   - Frame tie: B1. The `not_invalidating` splice itself is sound [I]: its first level is keyed as the output (`a2`: a user's
     `a->b == n` beside the marker is refused [R]), and its second level stands under the first.
   - The mirror: sound [I]; STRONG, STATED, same-root as recorded (985-995).
   - **H is not the only residual, and it is not stated truthfully for orderings and ties**: B1c, B2, and the bullet above.
2. **The walk** [R: check.cpp 505-564]: every kind without a case falls to `children` (a, b, c, args) at a value position; `&&`/`||`
   keep, `!` flips, a Bool `?:` and C's `int` `?:` of truth values keep on the arms with the condition a value; `Old`/`ReportAt`
   transparent. `BinaryOp` has no other connective, `UnaryOp` no other negation (vir.h 390-419). `bool_core` peels only
   `ToBool(BoolToInt(bool))` (vir.cpp 2284-2292): no polarity change. No child skipped that I found. The only clause skipped is
   `entry_args`, `main`'s synthetic `reads_range(argv, argc + 1)` (vir.h 776-778). `role`, `stated`, `same_root`, `frame_tie` do
   not look through `ReportAt`: fail closed.
3. **Escapes.** Session 8's probes on p2 (no-Silicon hook) [R]: refused `e1_and2`, `e2_valout`, `e2c`, `e3_readsload`, `e3c`,
   `e6_toplevel`, `pc`, `pc_polar`, `pc_polar2`, `pc_use`, `pure_ne`, `req_ne`; accepted (reach Silicon) `e4_alias` (H), `e4c`,
   `e5_weak`, `e5_weak_twin`, `pc_def`. Mine, refused or failing as they must [R]: an unframed read in a tie (`t2`: `permission`,
   "reads `*qq` without owning it"); a tie and a designation of a global (`t5`); `(r == a || r == nullptr) && (r == b || r ==
   nullptr)` (`x3`); `requires(a == b) ensures(a == b)` (`a1`: the `ensures` refused, so the two lists share no node here); an
   `ensures`-only `owns` (`e1`, record 0052 item 2a); a function declared and defined in the unit is verified, not trusted
   (`d2_twice`: `lifetime` in the body); references and member functions are not accepted at all (`x1`, `x2`); a global defined
   elsewhere is not accepted (`g1`). Verifying a wrong claim: B1 and B2 only.
4. **Byte identity.** The class takes `const Function&`, reports through `err` and changes no node (check.cpp 285-1105, 3834-3843);
   the diff touches no `lower.cpp`, `vir.h` or emitter [R]. `il-analyst-663b/vprdiff.txt`: 12376 identical, 4 differ (the two
   rewritten tests, both modes), 272 only in new [R: read; I did not rerun the regeneration]. No `inhale`/`assume`/axiom added [R: grep
   of the diff].
5. **The two rewritten tests.** The equality now stands in the `requires` of a function with a body, which its callers prove by
   identity: nothing trusted, sound [I]. Verdicts kept (`verified`; `error permission @ L20`) [R: read in
   `test-mutator-663b-report-1.md`, not rerun]. See N1.
6. **Text against code:** S1.

## Should fix
- **S1. Record and pages.** (a) 0037 item 12 (iv), the two sentences quoted in B1. (b) (ii') "where C's answer is the model's" and
  the Scope sentence on [expr.rel] (lines 236-240, 263-266): not for `<=`/`>=` at null; nothing on members of one struct.
  (c) `annotations.adoc`, "Pointers compared in a contract without a body": the promise stands under the first bullet only, though
  ties rest on it and orderings need a wider one; "which C and the contract compare alike" is B2b; the `requires` sentence says
  "for `!=`" where the code also accepts a stated `==` used as a value.
- **S2. Invariant 2 for the holes:** once B1 and B2 are closed, each shape needs its pin (the eight programs above are ready).
- **S3. The new self-test cases:** `test-mutator-663b-report-1.md` reports 7 of the 45 `pe_ok_*` lowering cases failing
  `expect: verified` in their `__wf` methods on p2 (read, not reproduced): `check.sh` runs them, so the snapshot's check would be
  red [I].
- **S4. Tails that misname the refusal** (check.cpp 1015-1018, 1082): "(it asserts that two arguments are equal)" is printed for an
  ordering and for a pair that is not two arguments (`*pp == q` under `reads`); "(two equalities ... joined by `&&`)" for
  orderings, a tie, two clauses and `!(.. || ..)`.

## Notes
- **N1.** `negative/old_loop_entry_given_equal.c` now owns `a[n]` at entry (`owns(*b) && b == a + n`): the program is correct and
  the row is the known false alarm of `negative/old_loop_entry_cell_atom_false_alarm.c`, of which it is a near copy. The record's
  "causes unchanged" is true of the Viper row, not of the program. Fail closed.
- **N2.** `seen_` (check.cpp 973) is not cleared between the `requires` and the `ensures` pass (317-323): a comparison node shared
  by both lists would be skipped in the `ensures`. `a1` shows the encoder does not share for two written clauses; whether any
  synthesized clause does is not determined (settled by clearing it, or by keying on the half).
- **N3.** The record's inputs name `p + i`; the code takes `ElemAddr` over any input (724-725). Wider, sound under H [I].

## Not checked
No `run_tests.py`, self-test binary, lint or regeneration run by me (their reports read). frozen/p2 not rebuilt from the snapshot
(its three changed sources are byte-equal to the worktree's and older than the binary [R]). vlibc contracts read by grep
(`__r == __dest` designations), no vlibc test run. The `not_invalidating` splice: reasoning and `a2` only. How the model relates the
blocks of two members of one struct: not determined (a probe with `&s.a < &s.b` proven in a body would settle it).
No process of mine is running; nothing written in the repository.
