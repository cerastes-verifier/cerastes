# il-analyst-O4, report 1: loops must not refuse right programs (S21 session 1, third round)

## Outcome
(a) and (b) are built. All ten programs verify, C23 and C++20. No wrong program verified. The regeneration differs from
S/c2-regen/vpr in the three pins only (10 files; 36 more are new tests absent from the base). VIR self-test: 6262 lowering
cases, 2012 rejections, 0 problems. format.sh --check: 192 files conform. Final build: S/frozen/o10 (lower.cpp as it stands; the self-test .inc changed after it, expectations only).
Files changed: W/src/vir/lower.cpp, W/src/viper/selftest_cases123.inc (9 new cases). No counsel calls.

Also new: k5 and k6 of S/orch/q2308 now verify in both modes. Base and o5 refused them. Both are right programs: `x` is
always null. So "k1 to k8 keep their outcomes" holds for six; these two changed from refused to verified.

## One deviation from the briefing, please confirm
(a) says "not a member of another path where both paths are known". I do NOT apply that to what the loop READS (loads, and
a callee's `requires`). `used` is only computed where the pointer above may move, so the path is not known there: with
`a = z;` in the loop, my first build (o9) dropped `z.b->x`'s closure because the only load was `a.b->x`, a change from p3.
Loads now exclude named objects only. The distinction is kept for "a callee may store the member" (there, excluding more
means p3's behaviour). It changes the Viper of exactly two programs in my set (r03r_copy_ok, t01_two_owners, both refused
before and after; r03r is refused by base and p3 too).

## What stays refused though the base verifies it
Not narrow, and not widened further. A closure is taken in (the loop loads the member, anywhere, dead code included) and the
loop drops or replaces the parent, and either
- A. the member is null at run time but gets no `nul` ghost, because the static test fails: some store in the loop that may
  reach a pointer of the path is not the null constant (dead code counts); or a loop inside calls a function, assigns the
  root or writes a field of that pointer type; or a callee in the loop holds such a cell and gives something back (that one
  by reading the code, not measured); or the site or one above it has a user's guard or is a merged owner (not measured); or
- B. the member's block is also held under another name (p3 refused this too).
Smallest of A (r1; base verified, o8/o10 leak @24):
```c
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
/* a.b = calloc(..); off = 0; invariants: 0 <= i <= 3, i == 0 || a.b == NULL */
while (i < 3) {
  if (a.b != NULL) {
    if (off) { free(a.b->x); a.b->x = (int *)malloc(sizeof(int)); }
    free(a.b); a.b = NULL;
  }
  i = i + 1;
}
```
B is r3 (S/il-analyst-O4/r): `a.b->x = p`, dead `free(a.b->x)`, parent dropped, `free(p)` after the loop.
The ghost cannot just be emitted without the static test: a conjunct Silicon cannot prove is itself a false error.
Not a regression but seen: m6 ends with an unmapped `assignment.failed` (exit 3) on base AND o9, a position-map hole that
is in the base: `S/il-analyst-O4/laneoutl/m6_other_param-base.out`.

## Rule text for the record
(a) A load, or a callee's `requires`, uses the member only where it can reach it: not a cell of a named object; through any
other pointer of its type it counts, whatever path names it. A callee that holds the member's cell to write (through an
argument that can reach that member of that block) and gives something back, before the loop's first load of it, counts as a
store: the closure stays out.

(b) For each pointer on the path of a closure that is taken in, where the loop can put only the null constant into the
pointers of the path (and no loop inside assigns the path's start, calls a function or writes a field of that type), a ghost taken at the
entry says the site did not stand there, and the invariant says that where the ghost holds the site does not stand. Silicon
proves it at the entry and at every back edge; nothing is assumed.

"Used" is still needed beside (b): a non-null member that another name keeps, or a dangling one, gets no help from (b).

## Emitted form (for the lint owner)
Per site `k` on the path of a taken-in closure (the sites above, then the closure), loop number `n`, only where the test holds:
- declaration `var nul_<k>__<n>: Bool`, with the other loop ghosts;
- assigned exactly once before the `while`, at site `k`'s place in the entry code (where `hdb_` goes), before that site's
  `hdb_` and `lpb_`/`lob_`: `nul_k__n := !(<g0_k> && (<p_k> != null))`;
- invariant conjunct `nul_k__n ==> !(<g0_k> && (<p_k> != null))`, first among site `k`'s carrier clauses, before
  `g ==> p != null`.
`g0` is the site's guard with its ancestors' `hdb_` and without its own.
Example: `S/il-analyst-O4/e-b/u2_null_flag_free.vpr`: declarations 66-67, assignments 170 and 210, invariants 292 and 305.

## Measured
| what | result |
|---|---|
| m10, m1, m9z, b1 (auditor-O4/r) | verified C23 and C++20 (lane, o8; Viper same in o10) |
| u1, u2, u5, u6, v2, k9 | verified C23 (o8, lane) and C++20 (u1, u5, u6, k9: o9, local) |
| k1-k8 | verified C23 (o9, lane) and C++20 (o9, local) |
| B1-B4, pr1-pr4, member twins | Viper identical p3 = o7 = o10: outcomes unchanged by construction, not re-run |
| the 55 tests in C/tests whose Viper differs from p3: all C23, 11 also C++20 | as their `expect:` lines (o9; files moved in cm2src re-run at the new paths) |
| auditor and probe programs whose Viper differs (70, C23, lane, o9; o10 differs from o9 only in r03r, t01, both re-run) | wrong programs all refused at the auditor's category (x9's leak is now at the function's end, @34 not @30, since its closure is left out) |
| x3 (double free through a shared leaf) | refused, invalid-free @28 (566 s) |
| r03r_copy_ok (right) | refused by base (354 s), o7, o9, o10 |
| r6_move_out_copy, x02r_goto_exit_dangling_ok (right by name) | refused by o9 and, run now, by base too |
| m8_callee_other | base error (481 s); o9 not measured at 590 s |
| pins side by side, o7 vs o10, C23 | chain_cell_write 111 s vs 119 s (+8 %); chain_null_owner 20 s vs 18 s |
| residual probes r1-r6, w1 | r2, r4, r6 verified; w1 (wrong) refused; r1, r3 refused (base verified); r5 refused by base too |
| Viper, C tests and auditor programs (632 files), p3 vs o7 | identical |
| corpus regeneration (o10) vs c2-regen | the three pins only |

New self-test cases, Silicon: all nine as intended. lown_stay_member, lown_stay_parent, lown_out_element,
lown_out_callee_fills, lown_out_other_object verify; lown_stay_set_member, lown_out_callee_fills_leak,
lown_out_element_leak, lown_out_other_object_leak fail with `leak`, each at the row its header now states. (My expected
row for the last two was the wrong one; fixed after freezing o10, expectations only.) The other_object pair takes 540 s
and 580 s on the loaded lane: the lint owner should know before mutating it. It is m1's shape.

## Not run
C++20 of most auditor and probe programs; a p3 or base run for each auditor program (compared with the auditor's table and
O3's results); the harness suites, lints, mutants and check.sh; a self-test case for the `a = z;` move.
