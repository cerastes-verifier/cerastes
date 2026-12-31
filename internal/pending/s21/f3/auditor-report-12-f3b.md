# Audit O7: F3 after its last repair (base 6a648313a2, f3b = 6cabe26736)

D = W/build/s21/s2/auditor-O7, L = S/f3b-wt/src/vir/lower.cpp. Programs D/p/ (by hand) and D/gen/ (generated), logs D/runs/, every run D/results.txt. Lane and here; C23 unless said.

## Verdict: BLOCK

**The sentence is refuted by item 1, not by the walk of item 2.** A right loop whose code all runs, and which never names the member, verified on the base and gets a false `leak` (or `check`) on f3b. **No wrong program verified. The repaired walk held:** I found no right program that loads the member in running code, verifies on the base and is refused by f3b.

## Blocking

**B10. A written pointer on the path takes the values of the block below it away, also where the base kept them.** D/p/v1b_move_break_noinv.c (`v`, `w` owning `struct mid *`; `v->b` from `calloc`; invariants: only `0 <= i && i <= 3` and `w == NULL`):

    while (i < 3) {
      if (i == 2) { w = v; v = NULL; break; }
      i = i + 1;
    }
    if (v != NULL) { free(v->b); free(v); }
    if (w != NULL) { free(w->b); free(w); }

Base: verified. f3b: `leak` at the function's end.

| Program | What the loop does | base | f3b |
|---|---|---|---|
| v1b, v1 (v1 also C++20) | hands `v` over, `break` | verified | `leak@22` |
| v2 (C23, C++20) | the same, `goto` out | verified | `leak@22` |
| c3 (C23, C++20) | the same in the last round of a `do` loop | verified | `leak@22` |
| d11 (C23, C++20) | "find": `if (i == n) { result = v; v = NULL; break; }` | verified | `leak@26` |
| d7 | hands `v` to a structure's owning member | verified | `leak@27` |
| p3c (C23, C++20) | v1 with `v->b->k == 7` checked in the loop | verified | `check@19`, `leak@26` |
| c7, c8 | v1 with an array in `leaf`; a chain of three | verified | `leak@24`; `leak@23` |
| v7 | a plain local `p` with the user's `owns_block(p)`: `q = p; p = NULL; break;` | verified | `leak@22` |
| **c12 (C23, C++20)** | **assigns no root**: the invariant owns `*t.h`, the loop stores `u.h = NULL` in another structure | verified | `leak@21` |
| v5, v6 | `v = NULL` in code that never runs, the member not used (so not under 2308) | verified | `leak@22` |

All right by reading, and clean under ASan, LSan and UBSan (gcc).

- **Cause.** `written` (L:38860) asks only the new test `site_pointer_written` (L:40084). That counts an assigned root local (L:40107, question 2303) and the type of **every** pointer on the path (L:40086, record item 1). The base's test looked at the site's own type, cells written by name and the global root. Where the base's test says "not written" and the new one says "written", the site changes from entry ghosts with kept values (`epb_`, `vsb_`) to live places without values (`lpb_`; L:38890). After the loop `v->b->x` is then any pointer, no longer null, and `free(v->b)` "loses" its block. v1's Viper shows it: base `epb_0`, `vsb_0_0`, `vsb_0_1`; f3b `lpb_0`, `lob_0`, no `vsb_`.
- **Smallest repair (by reading, not built).** L:38860: `written` also requires `site_pointer_may_move(b, writes)`; L:38904: `apg_moves` is `site_pointer_may_move(b, writes)` alone. Where the broad test is false, the site then has the base's lowering, so all programs above get the base's Viper.
  - *Do not* just drop the root-local clause: with an address-taken variable also written by name, a moved `v` would then get entry ghosts, which fail, where the base had no places.
  - *Cost:* a loop that moves `v` without freeing it and goes round stays refused, as on the base. That undoes most of 2303 (a).
  - *Tests:* in none of the 86 (Viper of both builds, C23) does a site go from `epb_` to `lpb_`, so I expect no change there, and none in the two flips (they write `a.b`, or a variable by name).
  - A value clause for live places under `lpb == epb` does not cure it: tried by hand on v1 (D/emit/v1_r3.vpr), same leak.
- **Tests to add:** v1b and c12, with w1 (`w->b` not freed: `leak` on both builds) as the wrong twin.

## Question 3: exit 3, new (not blocking by itself: the base refuses these too)

A user's block site on a structure with an owning member, in a loop that also writes an address-taken variable by name and frees the block without nulling the pointer:

| Program | base | f3b |
|---|---|---|
| p1 (right: `i >= 2 \|\| owns_block(p)`, freed at `i == 1`) | exit 1, false `permission` | **exit 3** "assignment.failed .. which the position map does not explain" |
| p1c (wrong: `p == NULL \|\| owns_block(p)`, a double free) | exit 1 | **exit 3**, and `leak@23` |
| p1d (wrong: the same on `a.b`) | exit 1 | **exit 3**, and `leak@20` |

Cause: item 1 now gives such a site entry ghosts. The later site of its member is no closure, so it is not "dependent" (L:39954, question 2305), and its pointer is read at the back edge before the first site's row. The base has the hole where nothing is written by name (p1n: exit 3). Repair: let a user's site wait behind a site whose places are new, or read under `perm > none`. In return p1b (the right twin) now verifies, and p1e goes from exit 3 to exit 1.

## Question 2: wrong programs

None verified on f3b: w1, w2, w3, w6, w7, w8, w10, w12, w14, X1, X2, X5, X7, X8, all exit 1 (leaks, double frees, a stale value, a dangling pointer at `break` and `goto`, a use after free). On the base w1, w3, w7, w8, w10 and the X programs are exit 1 too; w2, w6, w12, w14 have the same Viper on both. w11 (one block under two members): `invalid-free@26`, `leak@33`; base not run.

## Question 1: what else was tried

- **44 generated right programs** whose Viper differs verify on both builds; none was lost. They cover `while` and `do` loops (two `for`, one global root), `switch`, `break`, `goto`, `return`, siblings, `make()`, dangling members and roots `a` and `v`; **no** inner loop, `continue` or `static` root is among them (the base refused those or hit the limit).
- By hand, verified on both: F1 to F3, F5 to F8 (invariant, condition, measure or guard reads an `int` cell of the same type), G2, A1, A2, R3m, R4m, c2 (`a = t`), c5, c6, d10, v3, v8.
- Same Viper on both: `a = make()`, `a = (struct mid){..}`, a static structure (R6).
- A running load of the member as the head left it: the base refused every form (assignment, `(void)`, copy of the structure, self-assignment, comparison, `check`, a `pure` function, after a trusted callee that says it is null).
- Time: no verified program timed out. T1 (three chains): 273 s on the base, 242 s on f3b.
- Under 2308, not blocking: S1 `if (i > 5 && .. && *v->b->x == 3)` and S2 `check(i < 5 || .. || *v->b->x == 3)`: verified, then `leak`. The statement runs; only the operand never does.

## Question 4: texts (the record in W, with O6's rule text)

- Item 1, "Every pointer loaded on the path counts" and "A root local .. counts": must say "only where the broad test holds too", or B10 stays. The claim that `v = NULL` "now has live places" goes with it.
- *Limit*: false for f3b (B10). After the repair, write "in code, or in an operand of `&&`, `||`, `?:`, that is never evaluated".
- *Used*: "loads the member" in a clause is not enough: there too a comparison does not count. "A call is no use" is true of its contract only; its arguments are walked. An inner loop's clauses count in program order, not first.
- *Stored first*: "a callee whatever path it goes by": not where the callee's cell is another member, or lies in another named object. Missing: a callee that gives nothing back (`free`) is no write.
- "Why it is sound": "that clause has a mapped row, so the program is refused": p1 ends in exit 3 before that row.
- *Held* and *Stays null*: as the code is.

## Not run

The repair; the self-test, lint, harness and the 86 tests in Silicon; C++20 except where said; a function pointer that refills the parent with right contracts (O6's a4, a5 are refused by the base); `realloc` of the member; arrays of structures with owning members (rejected). Not measured: 20 generated programs (the base past the limit on the loaded lane), and m11 on f3b. c10: exit 3 on both (killed).
