Verdict: NOTHING BLOCKING. No wrong text of Part P's rules that I built hands out permission; the group, the amounts, the range row, `program_start`'s row and the bodyless/entry contracts hold. FIVE should-fix. The two that matter are in the lines that closed Audit L1's S1 (already in f41651cd1b): the order rule refuses natural right contracts that the base lint accepts (SF1), and it does not see two LEAVES of one element exchanged, where Silicon then verifies a division by zero (SF2). SF3 and SF4 are false refusals of Part P's own real output (fail closed). SF5: the "arrays too" half of the store rule does not match the spelling the lowering writes.

# Audit PL (Opus): the lint for Part P, and L1's two fixes
2026-12-28, 08:12Z to 08:32Z. Final lint: `$S/l2-wt/scripts/lint_viper.py` (sha256 0877a38d82d8, equal to d7bc8f4928 and to the worktree). Base: `$S/base-wt` (5ce420dd50). [R] = run or read by me; [I] = inferred. Everything is under `$S/audit-pl/`: `src/` my programs, `v/` their text from `frozen/p3`, `e/` edited texts, `t*.py` the edits, `f/`, `f2/` fuzz.

## Blocking
None.

## Should fix
**SF1. The order rule refuses right contracts (new; base clean; fails closed).** [R] `lint_viper.py`, end of `ro_element_ghost_problems` (`found = sorted(...)`). The lowering numbers ELEMENTS; the members of one element share the number (`hv_e0_m0`, `hv_e0_m1`). The rule wants every (number, first position) pair in order, so reading `T[i].x`, then another element, then `T[i].y` is "two ghosts have each other's places".
- `src/o4.c`: `T[i].x < T[j].x && T[i].y < 9` in `requires`, `T[i].x < T[j].x && r == T[i].y` in `ensures`. `src/o5.c`: a lookup between two rows. Both verify (rc 0); the final lint gives 1 report on each, in c23 and c++20; the base lint 0. `src/o6.c` (an owned range of structures beside a `const` array) verifies too: new 2, base 1.
- Fuzz (`fz.py`, 49 emitted texts of random contracts over const tables and owned ranges, ghost rule alone): 60 reports, all this one. The suite's 0 reports only say that no test has the shape.
- Fix, tried (`fixidea.py`): one position per NUMBER, the smallest of its leaves. 0 reports on 58 texts as emitted (66 reports as built), and L1's seven exchanged texts (`h1 h2 r4 r5 s2x x1 x2`) are still refused. It needs SF2's check beside it.

**SF2. Two leaves of ONE element exchanged in every row are clean, and Silicon verifies a division by zero (what is left of L1's S1; base clean too).** [R] The leaves share a number, so their exchange never changes the order. `src/p1.c`: `T[0]` is `{1, 0}`, the contract says `i == j && T[j].x == 1 && 60 / T[i].y >= 0`. Real text (`e/p1_real.vpr`): Silicon 1 error, the division. `e/p1_leaf.vpr` (`hv_e0_m0` and `hv_e0_m1` exchanged in the check's `requires`): lint 0, Silicon "finished verification successfully".
- Fault it takes: the lowering ties the ghost of one member at the place of another, consistently. Silicon alone does not see it.
- Fix without a heuristic: a ghost's `_m<k>..` path equals the trailing member path of its place. Over 223 texts, 9,090 tie sides: 0 differences (`path.py`).

**SF3. A GUARDED lend through `gp` to a holder is refused (Part P's own output; fails closed).** [R] `src/g9.c`: `p == 0 || cerastes_reads(*p)`, the call `grd(gp, 2)` with `gp = M`. It verifies; the final lint gives 12 reports (lines 146 to 152). The same call with `&x` and no `gp` (`g16.c`) is clean under both lints, and `p != 0 && cerastes_reads(*p)` through `gp` (`g17.c`) is clean. Two causes: the amount `((G ? <chains> : write) / 2)` is outside the grammar of a line with a chain; in `G ==> (perm(..) >= A)` the left `perm(..)` is read as an amount (the row test of `_held_lend_bare_perm` knows only `assert perm(`).
- The range form (`g7.c`, verifies): 9 reports. 4 of them the base gives without `gp` too (`g6.c`: the `if (G) {..}` around the range rows), so that half is older than Part P; the other 5 are this finding's.

**SF4. A scalar's designation in a definition check is refused (fails closed).** [R] `src/g14.c`: `cerastes_reads(gn) && gn == &N && 0 < n` in `requires`, `r == 60 / n` in `ensures`. It verifies; the lint gives 2 reports in both modes ("a definition check holds no group, and this line names the `const` object `GB_N__1`"). There the designation is `hv_g<k>_pre == loc(GB_N(), 0)`, through `gp`'s ghost, which `ro_designated` does not know. A structure and an array are clean (`g15.c`). Any contract on a scalar's `gp` with something to check behind `gn == &N` meets it.

**SF5. The store rule misses an array's address as the lowering writes it.** [R] The report says a store of a read-only block's address into any cell is refused, "arrays too". `ro_body` looks for `loc(GB_K(), 0)`; code writes a plain array's address as `loc(block_of(ga_K), offset_of(ga_K) + 0)` (`const_ptr_init_global_moved`, lines 86 and 143). `t__0.v_ptr_int := loc(block_of(ga_K__0), offset_of(ga_K__0) + 0)`, the same with `+ 1`, `ga_K__0` alone and `loc(GB_K__0(), 1)` are clean (`t4b.py`); a structure, and a table of structures in both spellings, are refused.
- Fault it takes: the encoder letting `gp = K;` through (refused today, record item 9). The text it would then give is right for that program, so no wrong verdict follows [I]; but record item 13's sentence "the one place where a read-only block's address is a stored value" is not held for arrays, and the test (`test_the_value_row_is_the_only_place_the_address_is_stored`) tries only the spelling that is never written.

## Notes
- N1. `program_start`'s value row at another `const` block of the same type is clean where `main` alone names the pointer. [R] `e/m2_K2.vpr`: a program whose check is wrong verifies (the real text: 1 error). Known: the lint-owner lists it, only the source can say. Where another function names `gp`, its groups no longer fit and it is refused.
- N2. In a definition check the lint reads nothing of an ARRAY's designation: `hv_g3_pre == loc(GB_K__1(), 1)` for `.., 0)` is clean (`t9.py`). A wrong guard there weakens a definedness check, and Silicon does not see it [I]. The base reads no array line of a `__wf` body either.
- N3. A `__wf` `requires` with `gp == K` ASSUMED is clean; Silicon refuses the text (no permission to `gp`'s cell). [R] No real check has such a row (0 in the texts I scanned), so `said` could be empty for `__wf`.
- N4. Clean although the encoder refuses the form: `old(gp == K)` in a holder's `ensures`. It is proved, not assumed. Harmless.
- N5. The range row under `false ==>` or under another guard is clean (`h.endswith(" ==> (" + w + ")")` reads no guard). [R] On the wrong program (`lend_holder`) Silicon still fails at `none < t__3`, and with that row gone too, at the callee's precondition. Fails closed.
- N6. `assert none < A`, `assert A < write` and `perm(..) >= A` of a lend can be dropped; so they can without `gp` (`b1.c`). The callee's `requires` stands behind them.
- N7. A `const` array beside a pointer loaded from a global that has NO target (C++, not `static`) is refused: `g4.cpp`, and `const_ptr_init_global_external.c` in c++20 (that test is c23 only). The base refuses it too. Likewise a whole-structure atom beside a `const` structure with an array member (`g13.c`).
- N8. The brief says `$S/p3/vpr` has the new `const_ptr_init_*` tests. It has none (0 in its MANIFEST). I emitted them myself with `frozen/p3`.

## Questions
1. **The loosened row rule: no hole found.** [R] 30 edits of `of_k`'s atom rows (`t1.py`). Refused beside the atom: `acc` or `perm` of `K`'s cell or liveness, `K` in an amount, `old` of a read, a quantified `r == K ==> acc`, `p == K`, `block_of(p) == K`, a bare read, a flag; a cover or a read of another element, a cover that gives a value. Clean, and refused by the base: another VALUE of a framed read, a guard that reads `K` before an `acc` of `p`, a cover of `null`. Each is another contract, proved by the body or asked of the caller. Where a clause is assumed it stays refused: a bodyless method's `ensures`, `program_start`'s rows (`t2.py`). Every mention of `K` is still a framed read, and no `acc`, `perm` or `old` argument names it.
2. **The group.** [R] 48 edits (`t3.py`): missing, its liveness row missing, at `write`, its liveness at `write`, its liveness twice, the group twice; in `program_start`, in `requires` and `ensures` of three functions that name `gp` and, but for the designation, not `K`, and in the loop of one. All refused.
3. **Amounts and range row.** [R] Refused: no subtraction (all, value, liveness, one, only the call's argument, only one row), `write`, `write / 4`, another block, another bound, another place, `+`, twice; with two held blocks one block's terms gone or the other's again. The range row dropped, `==`, `true ||`, `< 0`, `<= 1`, another count, another block, one block missing, `||`, order changed, `gp`'s value through a temporary: refused. Its guard: N5.
4. **Stored address.** SF5 and N1. The value row at `K`'s element 1, at a member, `!=`, reversed, `true`, `null`, `block_of` only, two values in one row, `gp` at `write / 2`, a second row of `gp`: refused, also where `main` alone names `gp` (`m1.c`).
5. **The designation.** [R] `assume` and `inhale` of it, tagged or not, refused; another element, `block_of` only, an ordering, `old(gp) == K`, `forall`, in `main`'s contract: refused. In an `ensures` or an `assert` another MUTABLE block, `!=`, or the row dropped: clean, and Silicon proves what is left. `__wf`: N2, N3.
6. **False refusals.** SF1, SF3, SF4, N7. Clean [R]: 97 of the 99 texts I emitted from the tree's `const_ptr_init_*` and the page's examples (the two: N7), and 140 of 140 fuzzed programs with lends, designations and moves over five blocks and five pointers (`fz2.py`, two seeds; 34 with own amounts). Clean in both modes too: `g1.c` (seven pointers), `g12.c` (loop, recursion).
7. **S1's order rule.** SF1, SF2.

S2 of L1 is closed as described [R, read; the core pattern takes the block of a member of a global's element 0]; I did not re-run L1's S2 programs against it.

## Reproduced
The final lint's sha256; the base lint refusing Part P's texts (65 of the 99); `PointerGlobalTests` and `KeepRowOwnerTests`: 24 tests OK. The two changed old lint tests: read, record item 11 (b) allows what they refused.

## Not reached
The lint over all of `p3/vpr`, `base/vpr`, `base/st`; the two suites whole; `lint_mutate.py`'s new classes; edits of structure-table designations in code; `check.sh`. `g1.c` did not finish in 280 s in the verifier: no verdict. `g2.c`, `g3.cpp` and `g11.c` do not verify (errors of my programs: overflow, lifetime, comparison), so only their TEXTS count.

## Conduct
For about 100 s I had two verifier runs at once (my share was one): a loop I took for dead was alive. I stopped it by its process ids; nothing of it is left. One Bash call held a `cd /`, against the rule; it touched nothing. No process of mine is running. I wrote only under `$S/audit-pl/`.
