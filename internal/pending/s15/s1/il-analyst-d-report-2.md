# il-analyst-d, report 2 (S15 session 1): Audit L2 R1, nested loops

## Outcome
Works: `nest1`..`nest4` verify, one rule replaces the guard (`written_not_frozen` is gone, `written_checks` is HEAD's text again). ONE thing is red and is not my file: **`scripts/lint_viper.py` refuses the new amount**
(42 problems in 15 files: "a snapshot is `perm(...)`, `none`, `write` or a conditional of those, never arithmetic", ~line 3946). lint-owner must accept, for `aw_v<k>__<n>` / `aw_d<k>__<n>`:
`((write / 2) < perm(R.f)) ? (write / 2) : perm(R.f)` and `((C) && ((write / 2) < perm(R.f))) ? (write / 2) : perm(R.f)` (C: the pointer is on an automatic place), only in a method that froze a cell of that field.

## The rule as built, and where it differs from yours
In a loop that carries a frozen cell of the atom's field as a place, a written `reads` atom takes `min(held, write/2)` **where the pointer is on an automatic place at the entry, or where no write of the loop can reach the value**;
otherwise it takes what is held, as before. Yours (always `min`) [R] refuses a program that verifies at the base: `il-analyst-d/b1n/wt.c` (`int *c = p; p = q;` then a loop with `reads(*c)` whose body writes `*c`, a frozen
local in scope). An assigned parameter's place is not automatic, so `c`'s cell is held at `write` on no place, and the body needs all of it. Hand-edited `wt_uncond.vpr` (your formula): "Silicon found 1 error", the store's `write` row.
With the rule as built `wt.c` and `sv.c` (a value kept across such a loop) verify.
Record 0078 item 2's "One exception (Audit L, B1)" sentences need replacing (yours to write): "in a loop that carries a frozen cell as a place, a written `reads(*c)` takes at most the const share of what `*c` holds at the entry; where
`c` is then on no automatic place and a write of the loop can reach the value, all that is held."

## Your list
| point | result |
|---|---|
| inner loop without a frozen place in an outer with one, and reverse | a local declared in the outer body: the outer loop carries no place and keeps exact amounts, the inner clamps; what it does not take is framed [I]. The reverse cannot arise for a local declared outside (every inner loop carries it, save a predicate loop's unnamed cells) [I] |
| liveness amount | unchanged; a frozen cell's liveness is whole. [R] A second `live(q)` share beside `reads(*p)` makes nested loops fail the outer liveness row **at the base too, with `int k` too** (`aud/nest4q*.c`): older, not mine |
| automatic place at entry | the clamp's condition; the atom asks nothing there |
| value rows naming `aw` | `av < write ==> value == snapshot` is now on for a clamped entry whose snapshot is unset: it bites only if the pointer then leaves every automatic place (as for a `reads` parameter entry before) [I, not probed] |
| two `reads` atoms, two pointers | `cof_nest_two` verifies |
| a value held at `write` survives | `cof_kept_survives` verifies (value and the later store) |

## Proof [R]
- Self-test 5457 lowering + 1712 rejection, 0 problems; `base/st` 10,734 files byte-identical; format clean.
- Silicon over `cof_*` (90): 88 as expected in the full run; `cof_nest_param` and `cof_nest_lost` corrected (a `live(q)` of mine in the first; a missing expected outer row in the second), rerun 2/2.
  Times: nested cases are slow (`nest_lost` 54-95 s, `nest_param` 16-63 s under load 20).
- The auditors' programs and the twins (`nest1,1n,2,3,4`, `alias6,6n,7,7n`, `amt4`, `loop_reads`, `loop_reads_keep`, `wt`, `sv`), both modes, base and new: the same verdicts and error lines on all 56 runs (`aud/res.txt`).
- Cases: `cof_nest_{cell,param,two,lost}`, `cof_kept_{survives,written,moved}`; `cof_moved_from_cell` pins the new amount.
- Not run: `cl.c`, `beside_list`, `dyn` again (no written `reads` atom beside them changes), `run_tests.py`, regeneration.

## Counsel calls
None. Processes left running: none.
