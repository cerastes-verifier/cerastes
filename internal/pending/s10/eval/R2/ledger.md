# R2 (the rows that only cerastes decides: sequencing first): ledger

Programs: `internal/pending/s10/eval/R2/programs/` (P/ below), findings in `findings/` (F/). Bench output: `build/s10/eval/R2/out/<file>/`.
Outcome: held (the tool was right; the twin or the row is named), refuted (a finding), known class, not reached.
Rank: A = a record or a placement is missing by construction (read in `src/vir/lower.cpp`), B = two rules meet, C = cheap control.
LC = `src/vir/lower.cpp`, EC = `src/backend/encode.cpp`, CC = `src/vir/check.cpp`. Every hypothesis was written here before its run (H14's outcome came from its sweep).

| # | Rank | Hypothesis: "a program of shape X verifies although Y" | Rule | Outcome | Program |
|---|---|---|---|---|---|
| H01 | A | a pointer VALUE used by an operator (`==`, `!=`, a stored value, an aggregate leaf) whose OTHER operand holds `free` of it: `ptr_use` registers the `lv` read at the operator's own path, `order_rel` (LC 21138) calls an ancestor "ordered", and the `lifetime` row's set is only the pointer value's, so the row is proved before the `free` although the operator uses the value after it | 0028:3a, 13; 0032:6; 0047:9 | REFUTED: F-R2-03 (W3). `p == (free(p), q)`, `p != (free(p), NULL)`, `(struct W){p, (free(p), 0)}` verify in both modes; twin `lifetime` | F/F-R2-03.c, .twin.c, .leaf.c; P/h01_*.c |
| H02 | A | step 2 of record 0026 (base sets): a comma's value carries no floor in the base half, so where the exact sets are no chain the `lifetime` row of `(free(p), p)` stands before the `free` | 0026:1-3, 0028:3a | REFUTED: F-R2-01 (W1: ASan invalid-pointer-pair, C and C++). Twin `lifetime`. The READ form is status 3 (P/h02_step2_read.c) | F/F-R2-01.c, .twin.c; P/h02_*.c |
| H03 | A | a READ whose address operand holds a write with no sequence point (`*(p + x++)`, `p == &x`; in C `*(p + (x = 0))`): "ordered" by the ancestor rule, no row | 0039:3, 0020:4 | REFUTED: F-R2-04 (W3). Both verify in both modes with the value after the write proved; the sibling forms are `unsequenced` (s2 v011, v018) | F/F-R2-04.c, .assign.c |
| H04 | B | an initializer list in C whose element hides a call inside a compound literal is not refused, and each element is a full expression of its own | 0028:12,13; 0063:12 | REFUTED: F-R2-05 (W3, C23 only). Twin refused (`unsequenced_calls`) | F/F-R2-05.c, .twin.c |
| H05 | B | the same inside an array compound literal's list and a structure's initializer | 0063:12, 0044:5 | refuted, same cause as H04 (F-R2-05): C23 verified; the bench's "witness" is the C++ reading's, not one | F/F-R2-05.more.c |
| H06 | B | counsel 1: a structure value from a callee WITHOUT a body whose pointer leaf is live by `ensures(r.p == gp)`, passed on beside `free`: `struct_ptr_uses` registers no `lv` read | 0028:13, 0032:6, 0044:5 | REFUTED by cerastes's own rule only: F-R2-06 (verified in both modes, twin `lifetime`; no C undefined behaviour found behind it; the bench's native lines are no witness, `getw` has no body) | F/F-R2-06.c, .twin.c |
| H07 | B | a use of a pointer VALUE (compare, argument, truth, arithmetic, copy, a member's value) beside a callee that ends its block (`kill` with `owns_block`, `free`, through `h.p`) | 0047:9, 0052:6 | held: 21 forms `unsequenced` or `lifetime` in both modes, 1 refused (`comma_without_effect`), 1 c++20 refused (`char_subscripts`); an `owning` parameter and a block held by a global not run | P/sweeps/s1_use_end.c.in + .tab, s1b.tab |
| H08 | B | counsel 2, the skip for equal keys (LC 21461): a structure read whole beside a write of its member, `(&s)->a`, `*&x`, a global and a global structure by name and through its address, `*q` after `q = p`, `t[0]` against `t[x]`, `p[0]` against `*q` | 0039:2,3 | held: 12 forms `unsequenced`, 6 refused by the static rule (`unsequenced_modification`); none verified | P/sweeps/s2_keys.c.in + .tab |
| H09 | B | step 2 for an argument: `takep((free(p), p), 0) + 100 / (one(), d)` | 0026, 0032:6 | refuted, same cause as H02 (F-R2-01, W3 form): verified in both modes | F/F-R2-01.arg.c |
| H10 | B | a statement's store of a pointer whose ADDRESS holds the `free`: `pa[(free(p), 0)] = p;` | 0040:2, 0028:13 | refuted, same cause as H01 (F-R2-03): verified in both modes | F/F-R2-03.store.c |
| H11 | B | the call's designator beside its arguments (`tab[i++](i)`) is not paired by the static rule | 0020:4, 0076:5 | held: refused `unsequenced_modification` in both modes | P/h11_designator.c |
| H12 | C | a union's members get two keys and a row the model proves | 0043 | held by refusal: a union is `unsupported_declaration` | P/h12_union.c |
| H13 | B | `order_rel`'s write-under-write rule (LC 21106) lets an unsequenced pair of writes through (`*p = (*q)++`, through a `?:` arm, the right of a comma) | 0039:3, 0020:4 | held: `unsequenced` (s3 v001 to v003, v016, v018) | P/sweeps/s3_order.tab (template s2_keys.c.in) |
| H14 | B | counsel 3: an access in an operand lowered as a branch (`?:`, `&&`, `\|\|` with effects) against an access made AFTER the branch closed: the row is lost or guarded by a stale condition | 0039:3 (audit S5) | REFUTED for `\|\|` and `&&`: F-R2-07 (W1: the proved `CERASTES_CHECK` fails in every run; lint refuses the Viper). `?:` held (s3 v007, v009 to v011); the access made first held (twin) | F/F-R2-07.c, .and.c, .twin.c, .assign.c; P/h14_*.c |
| H15 | B | counsel 5: a callee whose contract takes a cell through a site the record does not see | 0039:4, 0060:10 | held for the four forms run (a `must_init` parameter, a range with an offset, `&g`, `&gs.a`: `unsequenced`, s2 v008, v009, v012, v013); a guard that reads memory, a count 0 range, member array and global array sites, a function type's contract: not reached | P/sweeps/s2_keys.tab |
| H16 | B | a compound store or `++` beside a call on the same cell (`*p += bump(q)`, `(*p)++ + bump(q)`, `*p += ((*q)++, 1)`) | 0039:4,5 | held: `unsequenced` (s3 v004, v005, v016); through a call's result (`*f(&x) += x`): not reached | P/sweeps/s3_order.tab |
| H17 | B | conditions of `if` and `switch` and a declaration's initializer draw the rows too | 0039:2, 0038:3 | held: `unsequenced` (s3 v012 to v014); loop conditions, `return`, a `for` step: not reached | P/sweeps/s3_order.tab |
| H18 | B | the null test of a formed address: `&(c ? &s : NULL)->y` draws no `null-dereference` row (`address_or_null`) | 0043:5 | REFUTED: F-R2-02 (W1: UBSan "member access within null pointer", 4 of 4 builds, C and C++). Twin `null-dereference` | F/F-R2-02.c, .twin.c, .local.c |
| H19 | B | a `lifetime` row whose set is smaller than the use in other consumers (truth test, `?:` value, `(rp = q) == r`, arithmetic) beside a sibling that frees | 0047:9, 0045:6 | held with H07's sweep (siblings are `unsequenced`); the hole is only where the free is BELOW the using node (H01) or the set is the base half (H02) | P/sweeps/s1_use_end.tab |
| H20 | C | A1's H24 in the positions it left (the freed block's cell through a member, an element, a pointer to pointer) | 0028:13 | not reached | - |

## Totals

20 hypotheses: 7 refuted as causes of their own (H01, H02, H03, H04, H06, H14, H18: findings F-R2-03, -01, -04, -05, -06, -07, -02), 3 refuted with one
of those causes (H05, H09, H10), 9 held (H07, H08, H11, H12, H13, H15, H16, H17, H19; parts of H07, H15, H16, H17 not reached, named in the rows),
1 not reached (H20). Witnesses: W1 for F-R2-01, F-R2-02, F-R2-07; W3 for F-R2-03, -04, -05; F-R2-06 by cerastes's own rule only.

## Fail closed and wrong message (one line each; not hunted)

- status 3 on a wrong program: `*(free(p), p) + 100 / (one(), d)` ends in "internal inconsistency ... a cell access of a full expression was emitted on the
  wrong side of a memory call (decision 0039 item 4)" in both modes, in place of `permission`: P/h02_step2_read.c (step 2 of 0026; the check works, the message is a tool failure).
- fail closed: `(q, 1)` as an argument is `comma_without_effect` (s1 v006); `a[q == r]` is `char_subscripts` in c++20 (s1 v013, F-R2-07.assign.c).
- a bench matter, not the tool's: for a callee without a body the native lines print a crash or a link error as a "witness" (F-R2-06.c); for an array
  compound literal the contracts build's C++ reading reports a use after scope (F-R2-05.more.c). Neither is a witness.
