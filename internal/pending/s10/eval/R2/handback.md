claude-mythos-5-2

# R2 (the rows that only cerastes decides: sequencing first): hand-back

Frozen build `build/s10/frozen/eval/`, both modes, all runs through the bench with `S10_SHARE=R2 S10_RUNS=3`. No process was started that still runs; none was stopped.
Kept: `internal/pending/s10/eval/R2/` (`ledger.md`, `state.md`, `handback.md`, `findings/`, `programs/`). Scratch: `build/s10/eval/R2/out/`.

## Totals
20 hypotheses, all written in the ledger before their runs: 7 refuted as causes of their own, 3 refuted with one of those causes, 9 held, 1 not reached.
About 110 verifier runs (16 single programs with twins, 4 sweeps of 23, 2, 18, 18 and 2 variants, each in two modes).

## Findings (each: program, twin, `.claim.md`, `.cause.md` in `findings/`; every one was run again under its F name)

| | Witness | One line |
|---|---|---|
| **F-R2-07** | **W1** (the proved `CERASTES_CHECK` fails in 4 of 4 contract builds; all 8 native builds return the other value), C23 and C++20; the lint also refuses the C23 Viper | `v = two((x != 0 \|\| bump(p) > 0), *q);` with `p == q`: the `unsequenced` row of an access inside the right operand of `\|\|` or `&&` against a LATER access is guarded by the branch's temporary after the branch overwrote it (`branch_logical`, `lower.cpp` 27201-27246, 27132), so it says nothing when the operand ran and came out true (`\|\|`) or false (`&&`). The tool proves `v == 10`; every build computes 11. |
| **F-R2-01** | **W1** (ASan invalid-pointer-pair, gcc and clang `-O0`, C and C++), both modes | `((free(p), p) < e) + 100 / (one(), d)`: in step 2 of record 0026 (base sets) a comma's value carries no floor, and the `lifetime` row of `ptr_use` is placed before the `free` (`lower.cpp` 27100, 8805). Twin without the second summand: `lifetime`. Also as an argument (`F-R2-01.arg.c`, W3). |
| **F-R2-02** | **W1** (UBSan "member access within null pointer", 4 of 4 builds, C and C++), both modes | `int *q = &(c ? &gs : (struct S *)NULL)->y;` with `c == 0`: `member_addr` skips its null row under `address_or_null`, which a `?:` of an address and a null constant satisfies (`lower.cpp` 22530, 8753). Twin through a local: `null-dereference`. A1's H19 had the READ form as a wrong message only. |
| **F-R2-03** | W3 (C23 6.2.4p2; kept Viper: row, `free`, then the use), both modes | `p == (free(p), q)`, `pa[(free(p), 0)] = p;`, `(struct W){p, (free(p), 0)}`: the operator uses the pointer value after a `free` in its other operand, in every order; the `lv` record sits at the operator's path, an ancestor of the `free` ("ordered", `lower.cpp` 21138), and the row's set is the value's only. Twin: `lifetime`; siblings: `unsequenced`. |
| **F-R2-04** | W3 (C23 6.5.1p2 / C17 6.5p2; C++20 [intro.execution]/10), both modes | `int y = *(p + x++);` with `p == &x`: a read above a write with no sequence point is "ordered" for `order_rel` (only two writes are excepted, `lower.cpp` 21106-21138); `y == 1` is proved. `*(p + (x = 0))` the same (undefined in C only). |
| **F-R2-05** | W3 (C17 6.7.9p23, the same text in C23), C23 only | `int a[2] = {((struct S){bump(&x)}).v, x};`: the list's refusal does not see a call inside a compound literal (`first_effect`, `encode.cpp` 60701; `literal_write_under`, 45923), each element is a full expression of its own, and `a[1] == 1` is proved. Twin `{bump(&x), x}`: `unsequenced_calls`. Also a structure's initializer and an array literal's list. |
| **F-R2-06** | by cerastes's own rule only (0044 item 5, 0032 item 6); no undefined behaviour of C claimed | counsel's first: `use(getw(), (free(p), 0))`, `getw` without a body and `ensures(r.p == gp)`: `struct_ptr_uses` registers no `lv` record (`lower.cpp` 26777), so a structure with a dead leaf is passed on. Twin: `lifetime`. Not bug 0005's cause: no `cerastes_live` is involved, and an `lv` atom for calls would not draw this row. I found no way from it to real undefined behaviour (a callee that uses the leaf must ask `live`, which Silicon checks). The orchestrator decides whether it counts. |

None is a new program of bug 0005's cause.

## Known class
None met. (F-R2-02 stands beside A1's H19, a wrong message; it is the address form, verified with a witness.)

## Held (the ledger has the programs)
The skip for equal keys (18 forms: a row or the static rule caught each); pointer-value uses beside a sibling that frees (21 forms); `order_rel` on nested writes,
compound stores, `?:` branches, `if`/`switch` conditions and initializers (16 forms); callee sites `must_init`, a range with an offset, `&g`, `&gs.a`; the designator beside an argument; unions (refused).

## Fail closed, one line each
- Status 3 ("internal inconsistency ... wrong side of a memory call") on a wrong program in place of `permission`: `programs/h02_step2_read.c`.
- `(q, 1)` as an argument refused (`comma_without_effect`); `a[<comparison>]` refused in c++20 (`char_subscripts`).

## Not reached
H20 (A1's H24 through members, elements and a pointer to pointer). Parts of held lines: an `owning` parameter and a global-held block (H07); a guard that reads memory,
count 0 ranges, member and global array sites, a function type's contract (H15); a compound store through a call's result (H16); loop conditions, `return`, `for` steps (H17).
The breadth of F-R2-07 (the same stale guard for `lv` rows, for writes, for nested `&&`/`||`) and of F-R2-01 (other rows in the base half). Leak, overflow and flag rows: not
touched, as the briefing ranks them last.

## What I did not check
- The clause numbers of C23 against a copy of the standard (none is at hand): I give C17's numbers, of which I am sure, beside N3220's where I name them.
- F-R2-04's second program rests on the reading that C, unlike C++, does not order an assignment's side effect before the value of the assignment (C17 6.5.16p3). The `x++` program does not need it.
- No `--msan` run, no `--strict-init`/`--strict-owner`, no reduction below the programs as written (each is 12 to 25 lines), no second base.
- The map to hand over is right as far as I read it: records are made at `lower.cpp` 8786, 21553, 21654, 21831, 26748, 28272/28292 only. What the findings add: a record's PATH (the consumer's node, not the operand's) and a row's GUARD and SET decide as much as its existence.

## Questions
1. Does F-R2-06 count as unsound (it breaks records 0032 item 6 and 0044 item 5, not C)?
2. The bench prints a native "witness" for a program whose callee has no body (a crash or a link error) and for an array compound literal under the C++ reading: should `attack.py` say "no witness: bodiless callee"?
