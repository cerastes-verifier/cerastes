# auditor-p2 report 1 (M4.6 session 9): re-read of question 663's fix after Audit P

Binaries `build/m4.6/s9/frozen/p4/` (SHA256SUMS OK; `src/vir/check.cpp` older than the binary; `audit-p2.diff` equals
`git diff refs/tmp/m4.6-s9-p -- src/vir/check.cpp src/viper/selftest_cases73.inc` of the worktree) [R]. Started 13:47Z, written 14:08Z.
Probes, outputs, native runs: `/tmp/claude-1000/s/477356763462/scratchpad/p2/` (`p/` programs, `out/` tool output, `vpr/`, `native/`,
`run.sh`, `sum.sh`). [R] = read in code or produced by a command of mine this session; [I] = inferred.

## Verdict: BLOCKING

Audit P's seven programs are refused on p4, the dominance rule and the null inputs hold. But the class B1 is not closed: a
designation whose place goes through a loaded pointer is keyed by its spelling and nothing asks that the loaded pointer stay put, so
a contract that re-points it makes two places one cell. Three programs verify `r == 0` on p4 in c23 and c++20 and return 1 when run.
The hole is older than the fix (p2 and base accept the same contracts [R]); the fix's own sentences claim it closed.

## Blocking

### B3. One cell under two place keys: a designation through a pointer that the contract re-points

Each program: `f` returns 1, contract `r == 0`, `frozen/p4/cerastes verify` prints `verified` (exit 0) in c23 and c++20 [R]. Each
control (the two pointers made identical) fails `postcondition` at the `return` and nothing else [R: `out/p4.b1g_ctl.c.c23.sil.txt`,
`p4.h1_ctl.c.c23.sil.txt`, `p4.b2g_ctl.c.c23.sil.txt`], so no contract is vacuous. Built with gcc-16 -O0 and -O2 against the body
given, the run prints `f() = 1` (`x`, `y` adjacent); with clang-21 the callee aborts, which the contract allows [R: `native/`].

- **B3a, B1c again, spelled `!(P != old(P))`** (`p/h1_repoint_not_ne.c`; body `if (a->b->x != n->x) abort(); a->b = n;`):
  ```c
  struct leaf { char *x; };  struct mid { struct leaf *b; };  struct leaf gl;
  void swap_in(struct mid *a, struct leaf *n)
      CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*a->b) && cerastes_owns(*n))
      CERASTES_ENSURES(cerastes_owns(*a) && cerastes_owns(*n) && a->b == n && n->x == cerastes_old(n->x)
                       && !(a->b->x != cerastes_old(a->b->x)));
  int f(void) CERASTES_REQUIRES(cerastes_owns(gl)) CERASTES_ENSURES(r, r == 0)
  { char x[1] = {0}; char y[1] = {0}; struct leaf l2 = { &y[0] }; struct mid m = { &gl };
    gl.x = &x[1]; swap_in(&m, &l2); return 1; }
  ```
  This is the form the record lists as refused ((iv): "a tie through a pointer the contract re-points"), in another
  spelling; the body stores `n` and writes nothing else, as B1c's did. The same contract with
  `a->b->x == cerastes_old(a->b->x)` is refused with the tie tail (`p/h2_same_eq_spelled.c`) [R]; with `!(.. != ..)` it is
  accepted. `a->b->x == cerastes_old(n->x)` in its place is accepted too (`p/h5_desig_old_other.c`, reaches Silicon) [R].
- **B3b, a tie and a designation of one cell** (`p/b1g_repoint_tie.c`; body `*ppp = pp; if (*pp != q) abort();`):
  ```c
  char *c1;
  void f4(char ***ppp, char **pp, char *q)
      CERASTES_REQUIRES(cerastes_owns(*ppp) && cerastes_owns(**ppp) && cerastes_owns(*pp))
      CERASTES_ENSURES(cerastes_owns(*ppp) && cerastes_owns(*pp) && *ppp == pp && *pp == cerastes_old(*pp) && **ppp == q);
  int f(void) CERASTES_REQUIRES(cerastes_owns(c1)) CERASTES_ENSURES(r, r == 0)
  { char x[1] = {0}; char y[1] = {0}; char *p = &x[1]; char **p1 = &c1; f4(&p1, &p, &y[0]); return 1; }
  ```
  The canonical tie of `*pp` and the designation `**ppp == q` are one cell once `*ppp == pp`. It is `P == old(P) && P == q`,
  which the record says is refused. Same outcome with a member (`p/b4g_repoint_member.c`, `bx->slot == pp && .. && *bx->slot == q`)
  and with a global's tie, the briefing's third case of question 3 (`p/b3g_repoint_global.c`,
  `*ppp == &g && g == cerastes_old(g) && **ppp == q` beside `owns(g)`): both `verified` in c23 and c++20, both controls fail
  `postcondition` [R]; no native run of these two.
- **B3c, two designations, no tie** (`p/b2g_repoint_desig.c`; body `*ppp = pp; if (a != b) abort(); *pp = b;`): the contract of
  B3b with `*ppp == pp && **ppp == a && *pp == b`; caller `f3(&p1, &p, &x[1], &y[0])`. It is `r == a && r == b` through a
  stored pointer. Audit P's "each output carries one designation" [I there] does not hold here.

Standing against H [I]: in each the body leaves one designation unmet to the letter of H (it does not store that pointer), exactly
as Audit P's B1a and B1b bodies (`if (*pp != q) abort();`) did, and those were ruled blocking because the contract relates two
inputs through one cell, which the chain rule exists to refuse. This is my reading of that precedent, not a ruling: if the
orchestrator takes B3b and B3c as H's residue, B3a is still a form the record names as refused and the code accepts.

Cause [R: `src/vir/check.cpp`]: `role` (798-806) makes any `Deref` an output where `owned_cell` finds an `owns` atom of the same
root and steps, loads included (`owns(**ppp)`, `owns(*a->b)`), and keys it by spelling (`key_of(.., 2, pk)`); nothing asks that a
pointer loaded on the way is tied, though the place is read after the call. `tie_shape` (928) is `==` only, so `!(P != old(P))`
takes the designation path (1113-1143) and skips `canonical_tie`'s demands. The comment at 1030-1031 ("the same as that of a
designation of the cell, so the chain rule sees both") and the record's "Refused (Audit P's B1): ... a tie through a pointer the
contract re-points" (0037 item 12 (iv), record line 300 on) are not true of these.
Direction [I, not built]: in `role`, a `Deref` is an output only where its place holds no load, or every pointer loaded on the way
is tied above by `tied_above`'s rule; otherwise "an operand of no accepted form" (a loaded pointer under `reads` only cannot be
re-pointed either [I], but refusing it too is the fail-closed start). That refuses the five programs and `h5`: each loads a
pointer that the contract designates, and a tie of it beside that designation is the chain rule's case. `tie_shape` can stay. Existing tests that designate through a load: not counted by me; pre-register.

## The briefing's questions

1. **B1a to B1c, B2a, B2b on p4: closed** [R]. Refused at the contract line, exit 2: `t1`, `t1b`, `t1c`, `t4`, `t3`, `t6`, `t6b`,
   `a3`, `o2`, `n1c_le_null_old.c` in c23 and c++20; `n2_desig_null.cpp`, `n1c_le_null_old.cpp` (c++20), `n2_desig_null.c` (c23).
   Tails: the tie tail for the B1 family, the ordering-null tail for `n2`, "(its answer is used as a value)" for `n1c`.
2. **Dominance: holds** [R for the verdicts, I for soundness of the accepted forms]. Refused with the tie tail: prefix under `||`
   (`e1`), in a `?:` arm (`e2`), under `!` (`e3`), in another clause under `||` (`e6`), `(prefix || a->b == n) && deep` (`e7`), no
   prefix (`e9`), a designation as prefix (`e10`), `((c && prefix) || !c) && deep` (`e12`), prefix and deep in the two arms of an
   `||` (`e13`). Refused with the chain tail: prefix tie beside `(c || a->b == n)` (`e8`). Accepted (reach Silicon, with a caller):
   plain (`e0`), prefix in another clause (`e4`), prefix after the deep tie (`e5`), `c || (prefix && deep)` (`e11`): each is a
   conjunction at positive polarity around the deep tie, sound [I]. `is_tie_of` does not look through `old`, `!` or `||` (982-999).
3. **Aliasing at entry: closed by permissions** [R]. An owning chain and a second parameter on its pointee: the call fails
   `permission` ("passes `a->b` and `*a->b` to `touch` ... they may be the same object", `c1_owning_alias.c`). A global's tie
   beside `*pp == q` with `requires(pp == &g)`: refused, two inputs (`g1_global_param.c`). Two `owns` atoms on aliased roots
   cannot both be held [I]. Aliasing made by the contract itself during the call: B3.
4. **Null inputs: closed** [R]. Every atom kind refuses a null argument at the call, `permission` at the call line: `owns(*p)`
   (`d6`), `reads(*p)` (`d6b`), `reads_range(p, 0)` (`d1`, both modes), `owns_range(p, 0)` (`d1b`), `owns_range(p, n)` and
   `reads_range(p, n)` called with `NULL, 0` (`d2`, `d2b`), the forms `r <= &p[n] && p + 0 <= r` (`d7`); string atoms refuse
   `NULL` in the front end (`d3`, `d3b`: `cerastes-string`). A guarded atom (`p == NULL || reads(*p)`, `n == 0 || reads_range`)
   draws the ordering-null tail (`d4`, `d5`). `old(p)` as input: by reading only (`same_root` strips `Old`, 828-831).
5. **`seen_`** is cleared between the passes (check.cpp 332) [R]; no case pins a shared node [I]. Tails: S2.

## Should fix
- **S1. A null result under a lone upper bound** (`p/n5_null_result.cpp`; body `return nullptr;`) [R]:
  `char *up(char *p) requires(reads_range(p, 2)) ensures(r, reads_range(p, 2) && r < p + 2)`; the caller returns 1 where
  `up(b) == nullptr`, else 0, contract `r == 0`: `verified` (c++20); g++-16 and clang++-21 -O2 print `f() = 1`, and
  `nullptr < b + 2` is 1 there. The record's H for orderings ("points into that very object") makes it the author's breach, so not
  blocking by the record; but B2's stated reason (C++ true, the model false) applies word for word, and "returns null when not
  found" is the common shape. Decide: say "and is not null" in H and on the page, or accept an upper bound only beside `p <= r`.
  The case `pe_ok_ord_designation_range` (selftest_cases73.inc 1044-1045) builds `r < p + 2` under the description "p <= r".
- **S2. Tails.** The tie tail is printed for `pp[0] == old(pp[0])` beside `owns(*pp)` (`t1`), a cell that meets every word of it:
  it does not say "no subscript, no arithmetic". "(it asserts that two values that the function does not set are equal)" is
  printed for `*pp == q` in `g1`, where the function owns that cell through `g`.
- **S3. Invariant 2** for B3 once fixed: the three programs with controls are ready as must-fail pins; a must-verify with the
  loaded pointer tied.

## Notes
- **N1.** A bodiless function that nothing calls is not always checked: `*pp == old(*pp) && *pp == q` uncalled draws no refusal
  (`h4m_nocaller_eq.c`: "nothing to verify"; `h4p_uncalled_with_body.c` reaches Silicon), called it is refused (`h4b`), while the
  uncalled `touch` of the `e` files is refused. Harmless [I: an uncalled contract supports no claim]; why the two differ: not
  determined.
- **N2.** `old` around a whole comparison (`old(*pp == q)`) would be walked as a designation of `*pp` (walk 577-580, `role` does not
  know it stands under `old`). Not reachable from source: `cerastes_old_value` is refused in a contract without a body, and
  `cerastes::old(*pp == q)` is refused as `enk_temp_init` (`a1`, `a2`, `a3`) [R]. A VIR-level case would pin it.

## Not checked
No `run_tests.py`, self-test binary, lint or regeneration run by me (reports 3 and 4 and `vprdiff4.txt` read: 4 differences, the
two `old_loop_entry` tests). p4 not rebuilt from source. No native run of b3g, b4g. The direction above: not built, not tested. Whether any existing test or
vlibc contract designates through a load (what the direction above would flip): not determined. Whether a synthesized clause
shares a comparison node inside one pass (`seen_`): not determined. The `not_invalidating` splice: not re-read.
No process of mine is running; nothing written in the repository.
