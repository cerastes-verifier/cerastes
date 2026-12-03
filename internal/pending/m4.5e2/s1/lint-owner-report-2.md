# lint-owner report 2 (M4.5e2 session 1, Part A), 2026-12-02 18:45 UTC

"ran" = executed in lane `lint`; "read" = I opened the text. Outside the window, lane lint at 6 jobs, one run at a time.

## Result in one paragraph
**The current lint already passes every row of items 2 to 5 on real text: 0 problem lines, nothing to admit, no rule written, `scripts/lint_viper.py` unchanged
(md5 aa1469078ea236105ae3cf3144f5f195, the base lint).** What I added is proof and pins: `scripts/test_lint_viper.py` +8 tests (class `PartAPointerArithmeticTests`) and
`scripts/testdata/part_a/` (9 real fixtures with maps). The boundary stands: no amount, guard, kept-flag or offset-zero rule was touched or needed. **Not done yet:
the Flips P check (e2-il08 is not final, see section 5) and the update of the lint_step maps.**

## 1. The VIR self-test of refs/tmp/e2-il07 (ran)
- Shipped e2-il07 to lane lint (`git status --short` empty; my scripts equal b9a35f5c's), `build lint --fast` (48 s), `build/cerastes-vir-selftest build/e2-il07-vir`:
  "3674 lowering cases written, 627 rejection cases checked, 0 problems". `diff -rq` against the baseline `build/e2-base/vir`: every one of the 3,644 old files
  byte-identical; the only differences are 60 files "Only in" the new directory (30 `.vpr` + 30 `.map`: `e2a_a3_*` 17, `e2a_a4_*` 13).
- `lintcmp.py --base build/lint-base-b9a35f5c --new . build/e2-il07-vir`: **3,674 files, base 0 problem lines, new 0, newly refused 0, newly clean 0.**
  (The frozen base lint is the reference; the Step 0 reference files are empty.)

## 2. The end-to-end probe's real C-level Viper (refs/tmp/e2-a01; edg-backend-6)
Copied the 13 kept `.vpr` + `.map` of lane edg's `build/e2-a01/` (ptr_arith_{sub,diff(c++20),order,struct_elem,deref_forms,add_bounds,diff_two_objects}, both modes where kept)
to `lint/build/e2-a01/` (a read of the edg lane's directory; raw cp). Ran `lint_viper.py` on each file: **13 of 13 clean**; `lintcmp.py` base against new: 0 lines, 0 files refused.
Read of the real text: the new rows are exactly the shapes the self-test writes except for the operands. At C level the one-object row has the address expressions as written, e.g.
`assert ((loc(block_of(v_a__0), offset_of(v_a__0) + 1) != null) && (loc(block_of(v_b__1), ...) != null)) && (block_of(loc(...)) == block_of(loc(...)))`
(ptr_arith_diff_two_objects.c23.vpr line 85), not the self-test's `v_p__2 != null`; the `Sub` bound row is `assert !(((offset_of(v_e__1) - 1) < 0) || (len(block_of(v_e__1)) <= (offset_of(v_e__1) - 1)))`
(ptr_arith_sub.c23.vpr line 69); the overflow row ends `... < (-9223372036854775808)) || (9223372036854775807 < ...)` for `long`. Maps: `pointer-comparison`/`overflow`/`out-of-bounds` entries, id `assert.failed`.
**Not read:** the programs edg-backend-6 says it could not run (rejected files have no Viper) and the Part B / `ptr_arith_deref_forms` later version.
The earlier draft reading (report 1) agrees: the hand fixtures predicted the self-test text, and the C-level text differs only in the operands.

## 3. Why nothing is admitted, and what the lint does and does not do with the rows (read + ran)
- The lint has no rule over the plain `assert`s of a body: its body rules are the flags of locals, jumps, ghost amounts, cell writes by place, the marked/quantified range rows, the heap
  token, the allocations, and map-keyed marks. Part A adds no trusted (bodiless) text and no quantified row, so none of those rules has anything new to read. (Read: the rule list of `lint_vpr`;
  ran: 3,674 + 13 files clean.)
- **What the lint judges of the new rows** (pinned by the new twins): each check line has a map entry of an id its kind can produce (`assert` -> `assert.failed`), nothing is assumed untagged.
- **What it does not judge (admissions, by name):**
  1. **A missing row** of item 4 or 5 (the one-object `pointer-comparison` row of `p - q` and of an ordering, the `overflow` row of `p - q`, the `lifetime` rows, the `out-of-bounds` row of `p ± i`)
     is not noticed: the row replaced by a comment line with its map entries dropped lints clean (pinned as `test_listed_admission_*`, on the self-test's text and on real C-level text).
     What stands there is the harness's must-fail programs (`ptr_arith_diff_two_objects`, `e2a_a4_*_two_arrays_fail`: without the one-object row they would verify).
  2. The row's **category and message** in the map are not judged (an entry `lifetime` on the `pointer-comparison` row passes), and the **offset's sign** in a row or value (`+` for `-`) is not judged.
  This is the same as record 0059 item 4's rows today (an `out-of-bounds` row is equally unjudged).
- **Optional hardening, not built, ask if wanted (fail-closed vs unsound):** a body rule "a value `x := offset_of(P) - offset_of(Q)` has directly before it, in order, the one-object row on `P` and `Q`
  and the overflow row" would turn admission 1 into a refusal for the difference. It is defense in depth against a LOWERING regression that drops a row (the wrong program would verify: unsound),
  guarded today only by the must-fail tests; it tightens only (cannot loosen anything). I did not build it: the plan's column asks for admitted shapes, and a body-row rule is new scope
  (a pattern over lowering-written text, with the operands as C-level expressions of any depth). Say so if you want it in this session.

## 4. Proofs (the three parts) for "no rule written"
1. **Refusing twins on real text** (ran, `python3 scripts/test_lint_viper.py PartAPointerArithmeticTests`: 8 tests OK, 0.5 s; fixtures `scripts/testdata/part_a/*`, from the e2-il07 self-test (6 files)
   and e2-a01's C-level run (3 files `real_c_ptr_arith_*`, mode c23)): the 9 files lint clean; the one-object row's map entry dropped is refused at exactly that line ("has no entry in the position map",
   on every such row of two C-level files and two self-test files); the overflow row's entry with id `postcondition.violated` is refused ("a `assert` line cannot produce"); an untagged `assume` in place of
   the row is refused; the `Sub` bound row's entry dropped is refused; two admission pins are the converse. The full `test_lint_viper.py` was NOT re-run after adding them (the suite's 1,482 tests ran at Step 0; my
   additions are a separate class: the preflight will run it).
2. **lintcmp against the frozen base**: 3,674 + 13 files, 0 lines either way, 0 newly refused, 0 newly clean (a rule-free change: base = new by construction, so this shows the lint's verdict on the
   new text, not a difference between two lints).
3. **lint_mutate** (ran: `--new . --base build/lint-base-b9a35f5c --scope trusted` over the 30 new `e2a_*` files; 3 s): rows present 341, 30 files clean; mutants ensures-false 216, row-dropped 309,
   row-doubled 309, clause-regrouped 215: **0 clean, 0 regressions**; the regrouped-equivalent control 47 mutants, 1 clean (a control, never a hole). These are the trusted methods in those files
   (`alloc_arr_*`, `zero_arr_*`): Part A adds none, and the battery shows the lint holds on them in the new files. No rule means no rule-specific mutant class.

## 5. What is not done
- **Flips P check (A5).** e2-il08 is A5 on e2-il07, but il-analyst-3's state (read 18:40) says the order changed: A2c (`e2-il09`) first, then A5 redone as `e2-il10`; refs `e2-il09t1/t2` are trials.
  Per "run nothing on a build a queued fix will replace" I have not built e2-il08. When you name the final Flips P snapshot I will: ship it, run the VIR self-test, compare with e2-il07's/il09's output
  (every `.vpr` byte-identical, `.map` differing only in the clause), lint it (lintcmp base vs new), and update the lint_step testdata maps below.
- **The testdata maps that quote the old message** (read: `grep` of `scripts/testdata`): all in `scripts/testdata/lint_step/*.vpr.map` (14 maps; 25+ lines "...without owning it: the object it points to
  may have ended"), on element places (`a[1]`, `gq[1].n`, `q->a[3]`...), which by il-analyst-3's A5 patch (`one_past_end_clause`, read in e2-il08: no clause when the chain ends at an `ElemAddr`, `AddrOf` or
  `GlobalAddr`) may not change at all; the test-mutator found six lines that do. Their C sources are mostly in lane lint's `build/` (`audit-L3/pe`, `audit-A1/lintsrc`, `e1e2e-lint3/probes`); `h3c.c` is missing.
  I will take the emitted text from a real `cerastes verify` run of the final snapshot and change only message text in the maps (the lint keys no rule on it: read, no match in `lint_viper.py`).
- The C-level reading is of a probe whose eight shipped files changed after e2-a01 was composed, and of the Part A files only; Part B text (`p++`) is not read (no B snapshot yet).

## 6. Files and state
- Changed: `scripts/test_lint_viper.py` (new class before `if __name__`), new `scripts/testdata/part_a/` (18 files: 9 `.vpr` + 9 `.map`). Lane snapshot `refs/tmp/e2-lint05` (on e2-il07; only those paths differ) is
  shipped in lane lint. Untracked in lane lint's `build/`: e2-il07-vir, e2a-new, e2a-mut.txt, e2-a01, e2-il07-lc.*, plus Step 0's. Nothing committed by me.
- Deviations: raw `scp`/`ssh` for copying probes and fixtures; lint_mutate run is not a battery of a rule (no rule).
