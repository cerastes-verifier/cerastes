# Audit W (S15 session 6, Part W): status PARTIAL
Stopped by the orchestrator (Part W moves to the next session), 2026-12-29, 14:47 to about 15:10 New York. **No verdict on the part as a whole.**
S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s6. Snapshot w1 (binary 0abfea68bad8, equal to its SHA256SUMS). Programs S/audit-w/p*, outputs and `.vpr` S/audit-w/r*.
My runner was stopped by process id; none of my runs is left. No repository file was written.

## Wrong programs that verify
**None found** in what ran. 227 runs on w1: 41 verified, 123 refused by a row (exit 1), 10 exit 3, 53 refused by the front end (exit 2: they say nothing about Part W).
All 41 verified programs are right by my reading; `w421_two_heap_move.c` is among them (its name is wrong: `p` and `q` are two owned blocks, each freed once).

## The main limit of this evidence (read before relying on the above)
- **Most probes did not reach the atom's own rows.** Where an automatic place holds the object, the atom's `acc` and value conjuncts stand under `q != q` and are void. I opened five saved `.vpr`: in four
  (`g801_cur`, `g604_guard_mal`, `w501_lose1`, `w502_lose0`) that is so, for a malloc'ed block, a function's result and a parameter's block alike. Only in `g803_cur_again` can the atom hold by itself, and that one is exit 3.
  Batch p7 was written for that path; 9 of its 34 programs finished.
- No wrong program was confirmed by gcc or g++; "wrong" is by reading.
- Nearly all programs ran on w1 only. Base: 6 runs, e2: 5 runs (below).

## Findings
1. **Should fix: exit 3 on a right program.** `S/audit-w/pn/g321_arrc_ok.c`: a local of `struct arrc { const int tag[2]; }` (only array members), clause `cerastes_owns(*c) && c == &a`:
   `internal check: .. Loop invariant acc(lvloc(block_of(v_c__1)).lv, aw_l0__0) might not hold on entry`. w1: exit 3. Base and e2: `permission` at the clause. Its twin without `const` is exit 3 on the base, so the defect
   is older and Part W lets the `const` form reach it. The record's limit (a pointer that names an element) does not cover it. As a parameter (`g322`), a global (`g610`) and a malloc'ed block (`g611`) it is verified.
2. **Not determined: exit 3 on a right program.** `S/audit-w/p7/g803_cur_again.c`: `c = cur()` in the body, `cur` ensures `cerastes_owns(*r)`: "might not be preserved .. insufficient permission to access lvloc(..).lv".
   Not run on base or e2, nor without `const`; those runs settle whether it is Part W's.
3. Note: exit 3 where `c` names or moves to an element (`w120`, `w301`, `w304`, `w305`, `w307`, `w308`): the record's stated limit (T-W 7). `w304` and `w307` without `const` are exit 3 on the base too.
   With `const`, e2 gives exit 3 for `w304` and `permission` for `w307`.
4. Note, text: `w507_share_in_body.c`: the body lends `p->tag[1]`; the row says "without the permission to `p->n`". Not compared with the base.
5. Note: `g216_two_store_m_half.c`: at the half, a loop that writes `int m[2]` forgets `const int tag[2]` (`check` fails, fail closed). The test const_mem_loop_owns_array.c says so in a comment; this diff's page text does not.
6. Note, by reading, not run: `loop_cell_rows` (lower.cpp 41801) returns before it calls `written()` if a predicate loop has no by-reference cell; `written_checks`, the only place that asks the half at a back edge of a cell,
   would then not stand. My four probes of an atom beside an instance are refused by the front end, so I have no program that reaches it.

## By reading the diff
No `inhale` or `assume` is added: the new lines are assertions, invariants and assignments to ghost amounts. In the saved Viper 12 `inhale` lines stand in 6 files, all tagged `cerastes:inhale-ok` (record 0081).
Since the invariant takes exactly `perm(..)` as measured, Silicon itself bars a loop from giving back more than it took. That is an argument, not a run; `h_walk_half.vpr` was not run again.
Must-fail tests: I saw them by name (tests/memory/negative/const_mem_loop_owns_*, const_mem_written_*) and ran none. Of the new tests I ran one, const_mem_loop_owns_local.c: verified.

## The six points
| Point | State | What is missing |
|---|---|---|
| 1 more held than taken | in part | elements of arrays and ranges (exit 3 or refused before the question); objects held by no automatic place |
| 2 value kept across a call | in part | done in C: body, inner loop, condition, step, function pointer. A `const` array: no pointer call, no check behind the inner loop; nothing on the atom's own value row |
| 3 a body or callee that writes a `const` leaf | covered in C, in part in C++ | - |
| 4 claimed twice | in part | two atoms done, also all-`const`; range atoms are refused in a clause; the argument "no half plus half" is only read |
| 5 slots at different amounts | in part | 14 programs in C; in the two I opened the automatic place's rows decide, not the atom's |
| 6 loop forms, C and C++ | in part | `do`, `for`, `continue`, never entered, `decreases` in C; only four of these in C++; the right `decreases` twin (`g609`) failed on an overflow of my own |

## Every program and its outcome on w1 (`w`: meant wrong, `g`: meant right, `x`: C++ of its own)
- **p (r1).** Verified: g109 g118. Permission: w101 w102 w103 w104 w105 w106 w107 w108 w111 w112 w113 w114 w115 w116 w117 w119 w121 w124 w125 w126. Postcondition: w110. Exit 3: w120. Exit 2: w122 w123.
- **p2 (r2).** Verified: g218 g219. Permission: w215 w501 w502 w503 w503b w504 w505 w505b w506 w506b w507 w508 w509 w510 w511 w512 w513 w601_do_local w603 w604b.
  Check: g216 w201 w202 w202b w203 w204 w205 w208 w209 w210 w211 (second run, r5b; exit 2 at first, my syntax) w212 w214 w217 w602 w604. Termination: w606 w607. Overflow first, then termination: w608.
  My own faults: g503 g509 (leak only, the block is never freed), g609 (overflow). Exit 2: w213.
- **p3 (r3).** Verified: g306 g325 g332. Permission: w311 w312 w313 w314 w315 w316 w317 w318 w319 w320 w322 w323 w326 w327 w328 w329 w330 w331 w333. Check: w324. Exit 3: w301 w304 w305 w307 w308 w321. Exit 2: g310 w302 w303 w309.
- **p5 (r5).** Verified: g401 g413 g434 w421. Permission: w401 w402 w403 w404 w405 w407 w411 w412 w417. Leak: w420. Overflow first, then permission: w422. Postcondition: w424 (my `ensures` is wrong).
  Exit 2: g408 g415 g418 g419 g430 g432 g435 g436 w406 w408 w409 w410 w414 w416 w418 w419 w423 w430 w431 w433 w437.
- **p6 (r6).** Verified: g601 g602 g603 g604 g605 (each _loc _locr _mal _malr) g606 g608 g609_static g610 g611 g612. Check: w601_cond (_loc _locr _mal _malr). Exit 2: g607 g614 w614.
- **p7 (r7).** Verified: g801 g809 g817. Exit 3: g803. Exit 2: g811 g813 g815 g816 g818 (each calls `curr`, whose contract without a body is refused at line 9). **Stopped, no result:** g821 g822.
- **pc (rc), C++ copies.** Permission: w102 w103 w105 w111 w116 w119 w125 w215 w312 w314 w315 w319 w322 w323 w330 w506 w506b w507 w601_do_local w604b. Postcondition: w110. Termination: w607. Exit 3: w321. Exit 2: w505b, x701 to x709.
- **pc2 (rc2), the x programs without the class.** Permission: x705. Check: x708. Exit 2: x701 x702 x703 x706 x707 x709.
- **pn (rn).** Verified: g322. Exit 3: g321.
- **Base (rnb).** Permission: g321 g322. Exit 3: nc_g321 nc_w304 nc_w307 nc_w321 (`nc_`: without `const`). **e2 (rne).** Permission: g321 g322 w307 w321. Exit 3: w304.

## What the next auditor should run first
1. The rest of S/audit-w/p7, the atom's own rows. Never started: w801 w801b w802 w803 w804 w804b w805 w806 w807 w808 w811 w811b w812 w813 w814 w818 w819 w820 w821 w822 w823 g824 w824; stopped: g821 g822.
   Give `curr` a body first (the five exit 2 above, and w811 to w814, w818, w820 use it). Then open each `.vpr` and see that the atom's `acc` is not under `q != q`.
2. `g803` on base and e2, and without `const` (finding 2).
3. `g321` once it is repaired, with its wrong twin `w321` in C and C++.
4. Point 5 again on an object that no automatic place holds; point 2 for a `const` array by a function pointer.
5. A loop with a predicate instance that reaches finding 6, or the front-end rule that shuts it out.
Command: `S/audit-w/run.sh <w1|e2|base> <output directory> <files>`, then `S/audit-w/sum.sh <output directory>`.
