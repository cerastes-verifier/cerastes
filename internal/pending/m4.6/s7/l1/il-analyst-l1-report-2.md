# il-analyst-l1 report 2 (question 657, code phase): frozen/l1 built and proved

Outcome: **Fix B and B-V built, every pre-registered proof holds, frozen into `$S/frozen/l1/`** (`cerastes`, `cerastes-fe`, `cerastes-vir-selftest`,
`SHA256`, `README`; src tree sha256 `0e31bdfff8b5b55cbc748266d3234ba544b4cbb1ba2f7f70f25c42e7f8bbc595`). One STOP-class finding to decide on (item 3 below, a
diagnostic, not a verdict) and one file outside my list that I touched (item 1). All [R] unless marked [I]; `S=$W/build/m4.6/s7`, scratch `$S/il-analyst-l1/`.

## Files changed
* `src/vir/lower.cpp`: `loop_carries_groups(const Stmt&)` (the old inline decision at the group rows, one definition now used twice), `struct HeldGroup` and
  `held_groups(f)` (lv term, share, block, first cell, count, field; read-only globals by id then literals by id = `held_group_rows` order),
  `place_live_snapshot`, `place_cell_snapshot`, `place_beside_groups` (all beside `held_group_rows`, ~13590-13700); the snapshot sites (`kl`; `kv`, `kd`) use
  them. The narrow predicate: `!pl.cell && !pl.heap && 0 <= pl.param < number of formals` (a parameter's place, the entry's `argv` included; a derived/loaded key,
  local, heap and global places keep their text). B-V only where `pl.mpath` is empty and the group's field equals `pl.suffix`.
* NEW `src/viper/selftest_cases72.inc` (`define_mb_cases`, 24 cases `mb_*`). **Registration, done by me** (you said to register with you; I could not message mid-run
  and needed it for the proofs): `src/viper/selftest.cpp` got `#include "selftest_cases72.inc"` after cases71 and `define_mb_cases();` after `define_ma_cases();`
  (2 lines). Please `git add -N src/viper/selftest_cases72.inc`.
* `scripts/format.sh --check`: "136 files conform" (after the formatter's 3 hunks in `lower.cpp`, mine).

## Proofs (pre-registered)
1. VIR self-test on `frozen/l1` (`cerastes-vir-selftest <dir>`): "4689 lowering cases written ..., 1323 rejection cases checked, 0 problems"; `diff -rq $S/m3/st $S/il-analyst-l1/st`: 48 lines, every one `Only in ...: mb_*.vpr` or `mb_*.vpr.map` (24 cases x 2 files); no other file differs.
   (First run had 5 problems, all in my cases' expectations: the emitter prints the chain as `(perm(..) - (c1 ? S : none)) - (c2 ? S : none)`, the literal+global
   shares are both `write / 2`, and the back-edge rows of the consume twin are at the body's end; fixed in the cases, not in the encoder.)
2. `regen_vpr.py` with the frozen binaries over every test and doc example (`$S/il-analyst-l1/regen.py`, `-j 3`, 379 s): "files expected 12208, written 12208, missing
   0"; `vprdiff.py $S/m3/vpr $S/il-analyst-l1/vpr`: "compared 12208 entries (12186 in both): **12186 identical, 0 differences**, 22 only in new" (the 22 are 11 tests added
   after m3: `main_args_callee_keeps.c`, `main_args_free_heap_cell.c` and 9 negatives), "0 allowed, 0 unexpected". `grep -rlE '^  k[lvd]_.* := .*\? \(write' vpr` finds
   nothing: no program in the suite has the new text.
3. The 24 new cases through Silicon directly on the written `.vpr` (`sil.sh`; expectations are the headers' `// expect:` lines): all 24 as expected
   (`stv/*.sil`): the 9 verifying cases verify, each vacuity twin fails at its `check(false)` line, the twins fail at the pinned rows (`mb_entry_lit_store_argv`,
   `mb_entry_lit_store_literal`, `mb_range_lit_write` at the store; `mb_entry_lit_wrong` at the check; `mb_range_lit_consume` at the two back-edge rows 170 and 171).
   I did not run `run_tests.py` (one runner rule: no go from you); this is the same check by hand.
4. Driver runs on the frozen binary (`n/*.c.out`, exit codes at the end of each): `a_lit_in_main.c`, `b_lit_elsewhere.c`, `c_lit_elsewhere_called.c`, `w1_argv_const_global.c`
   (a `static const` array, no literal), `t2_two_lits.c`, `r1_char_cell_lit.c` (B-V char), `r2_int_cell_const_global.c` (B-V int), `r3`..`r6`, `q4`, `owns` variants: **verified,
   exit 0**; `x1_consume.c` (callee consumes `reads_range(p, n + 1)`) fails with "error: permission: an iteration of this loop ends without the permission to `p[0..n + 1)`
   that it began with", exit 1, as its literal-free twin `x0`; the local/global/heap shapes `s1`..`s4`, `u2` still verify. `litloop.c` (the base's reproducer) now reports its
   real error, `lifetime: uses p[i] after the object it points to may have ended` (it reads a pointer cell `p[i] != NULL` with no `ARGV_LIVE`): a correct rejection, not 657.

## 3. A finding you must know (a diagnostic, fail closed; no wrong verdict)
A must-fail program that **stores through a `reads` place of the SAME field as a carried group's cells** (`reads(*p)` on a `char` or `reads_range(char *p, n)` store, beside a
literal; an `int` store beside a `const int` array) now reports its user-level error AND an internal check, exit 3 (`n/cs_store.c.out`, `n/cr_store_char.c.out`,
`n/cr_store_int.c.out`): after the failed store row Silicon assumes `perm == write`, which is satisfiable only in the model where the cell is the group's (the
literal's share completes it), and in that model the loop's automatic value invariant is then violated too. Without the literal the same program is a clean exit 1
(`n/cs_store_nolit.c.out`). Before the fix such programs were exit 3 always, so nothing regressed; **correct programs are unaffected** (`owns` + store + literal verifies:
`n/co_store_char.c.out` exit 0). Consequences: (a) I dropped the same-field store twin from the self-test (a `Kit` expectation cannot name an internal check); (b) the
test-mutator must not write a must-fail test with a same-field store through a `reads` place beside a group expecting exit 1: such a test sees an internal check. Different-field
stores (argv cells are `ptr_schar`, a literal's `schar`: `mb_entry_lit_store_argv`; an `int` store beside a `char` literal: `mb_range_lit_write`) are clean. [I] not removable
without changing the automatic invariants' shape; pin it in the record as a listed limit if you want it written down.

## Emitted text of the new rows, for the lint (from `st/mb_*.vpr`)
```
one literal (mb_entry_lit):
  kl_p_argv__1__0 := perm(lvloc(block_of(p_argv__1)).lv) - ((lvloc(block_of(p_argv__1)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)
two literals (mb_entry_lit_two), the chain is LEFT-nested and parenthesised once per extra term:
  kl_p_argv__1__0 := (perm(lvloc(block_of(p_argv__1)).lv) - ((lvloc(block_of(p_argv__1)) == lvloc(block_of(LIT_1()))) ? (write / 3) : none)) - ((lvloc(block_of(p_argv__1)) == lvloc(block_of(LIT_2()))) ? (write / 3) : none)
a read-only global and a literal (mb_entry_lit_ro): the global first, both groups at write / 2:
  kl_p_argv__1__0 := (perm(lvloc(block_of(p_argv__1)).lv) - ((lvloc(block_of(p_argv__1)) == lvloc(GB_K__0())) ? (write / 2) : none)) - ((lvloc(block_of(p_argv__1)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)
a parameter place (mb_range_lit): kl_p_p__0__0 := perm(lvloc(block_of(p_p__0)).lv) - ((lvloc(block_of(p_p__0)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)
a cell place over a literal's field (mb_cell_char_lit), the literal "x" has 2 cells:
  kv_p_p__0__0 := perm(p_p__0.v_schar) - ((((block_of(p_p__0) == block_of(LIT_1())) && (offset_of(LIT_1()) <= offset_of(p_p__0))) && (offset_of(p_p__0) < (offset_of(LIT_1()) + 2))) ? (write / 2) : none)
  kd_p_p__0__0 := perm(p_p__0.d_schar) - (the same condition) ? (write / 2) : none)
a cell place over a read-only global (mb_cell_int_ro): kv_p_p__0__0 := perm(p_p__0.v_int) - ((((block_of(p_p__0) == GB_K__0()) && (0 <= offset_of(p_p__0))) && (offset_of(p_p__0) < 2)) ? (write / 2) : none)   (kd likewise with d_int)
```
The invariant rows, the catch-all, the loop-end asserts and the guards are byte-unchanged. The lint-owner needs: `kl`/`kv`/`kd` locals of a method that holds groups accept
`perm(...)` followed by one `- (<cond> ? <share> : none)` per carried group, left-nested (parentheses around the chain so far), in group-rows order (globals by id, then literals by id),
`X` the same in the `perm` and the conditions, `G`/`share` equal to a group row's `lvloc` term and share of that method, `none` in the else arm; for `kv`/`kd` the condition
`((block_of(X) == B) && (F <= offset_of(X))) && (offset_of(X) < F + N)` (a literal: `F = offset_of(LIT_k())`, `N` = size, written `(offset_of(LIT_k()) + N)`; a global: `F = 0`
omitted, the bound the bare count); `kv`/`kd` only on a cell place of the group's field. Part M's `part_m_args/argv_loop.vpr` fixture (no literal) is unchanged.

## C tests I propose (test-mutator; the expectations are from my runs on frozen/l1, to be re-measured on their first run)
verified, `tests/memory/` (C; the same in C++ except where a C-only spelling): `main_args_lit_loop.c` (= `n/a_lit_in_main.c`), `main_args_lit_elsewhere.c` (`b`),
`main_args_lit_elsewhere_called.c` (`c`), `main_args_const_global_loop.c` (`p/w1_argv_const_global.c`), `reads_range_lit_loop.c` (`p/r6`, char range; an int-range one: `p/q2` with `c == i`
fixed), `owns_range_lit_loop.c` (`r4`), `owns_cell_lit_loop.c` (`r5`), `reads_cell_char_lit_loop.c` (`r1`), `reads_cell_int_ro_global_loop.c` (`r2`), `reads_range_two_lits_loop.c`
(`t2`), `reads_range_lit_loop_untouched.c` (`p1`: no place carried). Must-fail, `tests/memory/negative/`: `reads_range_lit_loop_consume.c` (`x1`: line 13 `permission`, "an iteration of
this loop ends without the permission to `p[0..n + 1)` that it began with", exit 1), `main_args_lit_loop_store.c` (`argv[i] = NULL` in the loop: `permission` at the store, the verified
shape of `mb_entry_lit_store_argv`; not run as C by me), `main_args_lit_loop_vacuity.c` (`check(count == argc - 1)`: `check` at the line), `reads_range_int_lit_loop_write.c` (an `int` range
written beside a char literal: `permission` at the store; NOT a same-field store, see item 3). Do not write the same-field store twins as exit-1 tests.

## Not done / for you
* Not run: `run_tests.py` over the new C tests (none exist yet), the lint, C++ mode of the reproducers, heap-array parts and derived-key places beside a group (unchanged by the narrow
  predicate, so still exit 3 if met; unprobed [I]).
* Processes: none running (`ps` shows no `regen.py`/`silicon.jar` of mine). Scratch is under `$S/il-analyst-l1/` (regen output `vpr/` is 12208 files; delete when you no longer need it).
