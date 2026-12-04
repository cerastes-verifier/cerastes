# edg-backend report 6 (Task 7) — M4.5e2 session 3, instance 5, box DOWN (local fallback)

Edited: `src/backend/encode.cpp` only (formatted with the pinned clang-format, `--dry-run` clean). Nothing committed. Everything below is "local (fallback)": single-file `build/cerastes verify` runs in the local lane, one runner at a time under `flock build/m4.5e2/local-run.lock`, sequential (1 job); no run_tests.py, no tests/ directory, no ssh.

## FIRST: what needs attention
1. **Nothing VERIFIES against a registered error row.** Every file with an `error` row printed errors (the table's DIFFER rows are listed below with their cause); no program verified that a registered row says should fail.
2. **Exit 3 is only the expected "caller: C3 B2".** The four whole files with a caller of an offset-range function (ptr_spec_range_offset_get_set.c, ptr_spec_range_offset_var.c, ptr_spec_elem_atom_get_set.c, ptr_spec_offset_struct.c, both modes = 8 runs) stop with the loud internal errors, three per callee atom: "a range permission atom at an offset reached `call` (the interval of a call beside an access)", "... reached `call_atoms`" and "... reached `site_root` (a reader of the range atom's base)", each "(record 0065 item 8: Part C3 builds it)", reported at the callee's `requires` line (L9, L17, ...). 28 of each text over the 8 runs. No other exit 3 anywhere. `site_root` is a third loud site beside the two the briefing named; it is reached by the same caller shapes only (the callee-only copies never print it).
3. **A false alarm that is NOT about offsets (pre-existing, fail closed):** `ptr_spec_elem_atom_zero.c` (registered `verified`) fails in both modes: `:28: error: postcondition: the postcondition of use_first may not hold` (caller `use_first` lends `owns(p[0])`, a plain range of one, to `set_first` and `get_first` and returns `r == 7`). The same program with `owns(p[0])` rewritten to `owns_range(p, 1)` (`probe49c/zero_variant_range1.c`, no offset, no pointer arithmetic) fails identically, **also on the session's base commit aeffe16c** (ran: lane at aeffe16c, both modes, same error at L28; the original spelling `owns(p[0])` is rejected there at L9 with "an atom on one element ..." as before Part C). Dropping `&& r == 7` verifies, so the lend/return of the range is sound and the failing part is the VALUE link: the callee's `p[0] == v` and `r == p[0]` read the lent one-element range, the caller's `q[0]` is a cell of a symbolic-count range. Not an offset-atom rule; the caller side is C3 B2's anyway. Registered `verified` therefore cannot hold until that call row is fixed (a test row or a fix; the orchestrator's).
4. The registered rows of three negative files and the test-mutator's pins differ from the encoder's tags (all REJECT/ERROR, so fail closed): see section 2 rows marked `*`.

## 1. (a) The composed trees
Script: `build/m4.5e2/edg/snap49.sh` (git commit-tree on a temporary index; names never used before).
| ref | commit | content |
|---|---|---|
| refs/tmp/e2-edg49 | 28065939 | refs/tmp/e2-il58's tree + the worktree's encode.cpp (blob a25401c1): BOTH constants false. `git diff e2-edg48 e2-edg49 -- src/backend/encode.cpp` is 5 lines: the new constant with its comment and the changed test. e2-edg48's blob faa05656 is NOT equal to a25401c1: the difference is exactly these lines (the briefing's "must equal faa05656" held before the constant was added) |
| refs/tmp/e2-edg49p | 954df954 | the same with `kPointerArithmeticAnnotations {true}` and `kOffsetAtomsLowered {true}`. PROBE ONLY: never a candidate for a commit. `git diff e2-edg49 e2-edg49p` is exactly the two constant lines |
src/vir and src/viper of e2-edg49 are byte-identical to e2-il58's (cmp of vir.h, lower.cpp, check.cpp, selftest.cpp).
**The exact edit (worktree src/backend/encode.cpp):**
- beside the gate (line 2489 `static constexpr bool kPointerArithmeticAnnotations {false};`): a three-line comment and `static constexpr bool kOffsetAtomsLowered {false};` (the new line is 2493);
- at the end of `finish_atoms` (the "has no lowering yet" refusal, ~line 17455): `if (kPointerArithmeticAnnotations)` became `if (kPointerArithmeticAnnotations && !kOffsetAtomsLowered)`.
The `p` tree is the worktree's text with `sed` flipping `kPointerArithmeticAnnotations {false}` -> `{true}` and `kOffsetAtomsLowered {false}` -> `{true}`. In the worktree and in e2-edg49 both stay false, so the closed encoder accepts exactly what e2-edg48 accepted (a constant-false test added to a branch already behind a constant-false test).
Local lane: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local, built at e2-edg49p (git status clean). (It was moved to aeffe16c for finding 3 and back.)

## 2. (b) Probe table. Runner build/m4.5e2/edg/run49.sh <lane> <dir> <kdir> <out>; outcome in build/m4.5e2/edg/probe49-out/ and probe49c-out/; comparison build/m4.5e2/edg/cmp49.py; one-line table build/m4.5e2/edg/probe49-sum.txt. Files copied unedited into probe49/ (35 files) and probe49c/ (my programs and the cut copies). Every run in the modes the file's `// mode:` row names (a .cpp: c++20 only); a MATCH means the set of (outcome, category, line) equals the file's registered rows. Both modes gave the same outcome unless a row says so.
### Task 7's files
| file | registered | outcome (c23 and c++20) | |
|---|---|---|---|
| ptr_spec_range_offset_get_set.c | verified | exit 3, caller: C3 B2 (L9, L17) | expected |
| ptr_spec_range_offset_get_set_calleeonly.c (cut: `caller` removed) | verified | VERIFIED | MATCH |
| ptr_spec_range_offset_var.c | verified | exit 3, caller: C3 B2 (L10, L18, L26, L44) | expected |
| ptr_spec_range_offset_var_calleeonly.c (cut: use, use_reads, use_zero) | verified | VERIFIED | MATCH |
| ptr_spec_elem_atom_get_set.c | verified | exit 3, caller: C3 B2 (L9, L16, L32, L39) | expected |
| ptr_spec_elem_atom_get_set_calleeonly.c (cut: use, use_spelled) | verified | VERIFIED | MATCH |
| ptr_spec_elem_atom_zero.c | verified | `L28 postcondition` (finding 3 above) | DIFFER, false alarm, pre-existing |
| ptr_spec_offset_struct.c | verified | exit 3, caller: C3 B2 (L14, L22, L39, L46) | expected |
| ptr_spec_offset_struct_calleeonly.c (cut: use_range, use_elem) | verified | VERIFIED | MATCH |
| ptr_spec_range_offset_write_wrong.c | error postcondition L15, L23 | `L15 postcondition: the postcondition of wrong may not hold`, `L23 postcondition: ... bump_wrong ...` | MATCH |
| ptr_spec_range_offset_read_below_wrong.c | error permission L14 | `L14 permission: reads p[0] without owning it: the object it points to may have ended` | MATCH |
| ptr_spec_elem_atom_other_element_wrong.c | error permission L12 | `L12 permission: reads p[i - 1] without owning it: ...` | MATCH |
| ptr_spec_reject_partner_offsets.c | 5 rejected unsupported_annotation (L14, 22, 30, 39, 47) | the same five, "an `ensures` `owns_range(p + 1, n)` with another count or offset than the `requires` atom ..." | MATCH |
| ptr_spec_reject_range_forms.c | 13 rejected | all 13 and two more: `L51`, `L58` unsupported_expression "a pointer to a row (a parameter `int a[][3]`) used as a value ..." at the `(void)m;` of `row_add` and `row_addr` (the BODIES; the registered rows L49 and L56 are the `requires` lines, both also reported) | DIFFER*: extra rows, a test-file cause (`(void)m;` of a row-pointer parameter is the older rule's) |
| ptr_spec_reject_elem_forms.c | 10+ rejected unsupported_annotation | the same set | MATCH |
| ptr_spec_reject_negative_constants.c | 5 rejected unsupported_annotation | the same set | MATCH |
| my elem_read_add.c: `requires(owns_range(p, n) && n > 2 && *(p + 1) == 0)`, `ensures(... *(p + 1) == cerastes_old(*(p + 1)) + 1)`, body `p[1] = p[1] + 1` | verified | VERIFIED | MATCH |
| my elem_read_add_wrong.c (body adds 2) | error postcondition | `L12 postcondition: the postcondition of inc1w may not hold` (L12 is the closing brace, as in the registered *_wrong files) | the failure is the right one; its row in my file said L7, my guess |
### Regression files (predecessor's 15 and the test-mutator's eight pins)
| file | registered | outcome | |
|---|---|---|---|
| ptr_spec_check_add.c | verified | VERIFIED | MATCH |
| ptr_spec_check_add_wrong.c | error out-of-bounds L12 | c23: `L12 out-of-bounds: forms a + k ...` MATCH; c++20: REJECT `L13 unsupported_expression: the array a used as a value` (`(void)a;`, record 0059 item 10, older) | DIFFER in c++20 (known since report 4: a test-file cause) |
| ptr_spec_diff_no_order.c | error pointer-comparison L10 | the registered error and, extra, `L10 overflow: the difference r - p may not fit in long` and `L15 lifetime: uses the pointer after the object it points to may have ended` | DIFFER (the overflow row of an annotation difference, report 4 finding 1; il-analyst's item 7 amendment of question 528 not in e2-il58's lowering? not measured here) |
| ptr_spec_global_const_offset.c | verified | REJECT L10 (an element read under a quantifier whose pointer argument is not a variable), L34, L35, L36 (record 0061 item 3 and 0062 item ...: `&a[1]`/`p + 1` as pure-application argument: C4's) | DIFFER, fail closed, C4 |
| ptr_spec_global_const_offset_wrong.c | error check L20 | REJECT L20, the same text | DIFFER, fail closed, C4 |
| ptr_spec_invariant_unbounded_wrong.c | error out-of-bounds L15 | the error, text "this loop invariant forms p + m before the start or beyond ..." | MATCH |
| ptr_spec_invariant_walk.c | verified | VERIFIED | MATCH |
| ptr_spec_order_check_no_leak_wrong.c | error check L16, pointer-comparison L17 and L30 | `L16 check`, `L30 pointer-comparison`; NO error at L17 | DIFFER (report 4's finding: the registered L17 row) |
| ptr_spec_order_negation_wrong.c | error check L12 | the error | MATCH |
| ptr_spec_order_statement.c | verified | VERIFIED | MATCH |
| ptr_spec_reject_new_forms.c | 8 rejected | the same set | MATCH |
| ptr_spec_result_add.c | verified | VERIFIED | MATCH |
| ptr_spec_result_add_bound_wrong.c | error out-of-bounds L12, L16, L19 | the three (`forms p + i`, `p + -1`, `&p[1]`) and, extra, `L40 lifetime: the address of an element of a may still be in use when its lifetime ends` | DIFFER (report 4's finding) |
| ptr_spec_result_add_wrong.c | error postcondition L14 | the error | MATCH |
| ptr_spec_result_order.c | verified | `L18 overflow` and `L26 overflow: the difference r - p may not fit in long` | DIFFER, false alarm, fail closed (report 4 finding 1, still there) |
| ptr_spec_reject_static_pairs.c | 9 rejected unsupported_expression | the nine | MATCH |
| ptr_spec_local_array_pairs_c.c | 4 rejected unsupported_expression | the four | MATCH |
| ptr_spec_local_array_pairs.cpp (c++20) | verified | REJECT L11, L18, L25, L33 unsupported_expression "a difference of pointers ... of two addresses inside one global, static or local-array object at constant offsets" | DIFFER*: the registered row says verified, the orchestrator's refusal (report 5 finding 3: one verdict across modes, C++ too) refuses it: a pin that is the old verdict |
| ptr_spec_reject_addr_value_positions.c | 4 rejected unsupported_expression | the four | MATCH |
| ptr_spec_reject_diff_qualifiers.c | rejected unsupported_expression L10 | `cerastes: error: ... nothing to verify (no function with a body, and none called through a contract, in this file or its user headers)` rc=2, no row | DIFFER*: the file declares `unconst` with no body and no caller, so no contract is encoded (a refusal inside a bodiless declaration's `ensures` needs a caller or a definition; the same refusal on a version with a body was shown in report 5: t01b.c). A test-file cause |
| ptr_spec_reject_diff_operands.c | L17 and L25 rejected `unsupported_annotation`, L33, L40, L51 `unsupported_expression` | L17 and L25 `unsupported_expression` (the difference form's text, question 515), L33 and L51 as registered; L40: `error #cerastes-forall_argument_mismatch: ... argument 2 has type "long", but the parameter "n" has type "int" (decision 0061)` | DIFFER*: two wrong tags in the registered rows (annotation vs expression: the encoder's text is the item-7 form text), and L40's `q - p` is a `long`, the quantifier's trailing parameter an `int`: the test never reaches the form it pins; both fail closed |
| ptr_spec_order_members_wrong.c | error check L19 | the error | MATCH |
| ptr_spec_static_neighbours.c | verified | VERIFIED | MATCH |
`*` = a registered row to change or a test to fix (the test-mutator's; invariant 1 says I do not touch an `expect:`; I changed nothing under tests/).

## 3. (c) Kept Viper
build/m4.5e2/edg/probe49k/ (98 files = 49 kept runs x `.vpr` + `.vpr.map`; names `<source>.<mode>.vpr`, e.g. `ptr_spec_range_offset_var_calleeonly.c.c23.vpr`). The index with the method names and line numbers of the offset atoms, element atoms, the structure pointee, `reads_range` and the element read: **build/m4.5e2/edg/probe49k/INDEX.md**. Shape of an offset atom in the text (get1, c23 l. 29 of ptr_spec_range_offset_get_set_calleeonly.c.c23.vpr): the shape rows `0 <= 1`, `0 <= p_n`, `((offset_of(p) + 1) + p_n) <= len(block_of(p))`, then four `forall k: Int :: { loc(block_of(p), k) } (((offset_of(p) + 1) <= k) && (k < ((offset_of(p) + 1) + p_n))) ==> ...` rows (v, d, d-bool, bounds) in requires AND ensures, the `lvloc` liveness cell, and the element read of the ensures as an in-range-conditioned `block_of(loc(block_of(p), offset_of(p) + 1)) == ...` value. Both the readable `.vpr` and the `.map` of each run are there; Silicon was run on each by `cerastes verify` itself (the verdicts above).
PROBE49 KEPT VIPER READY is written in the state file.

## 4. (d) NOT RUN (the box is down)
- Closed-gate neutrality of e2-edg49: `. build/m4.5e2/box.env && scripts/box_lane.sh ship edg refs/tmp/e2-edg49 && scripts/box_lane.sh build edg --fast`, then in lane edg `python3 scripts/rejections.py … --base build/e2s3-rejected-base.txt -j <lane>` (expect "identical", 4221 lines), `python3 scripts/regen_vpr.py --out build/e2s3-e49-regen` and `python3 scripts/vprdiff.py build/e2s3-base-regen build/e2s3-e49-regen` (expect 7832 identical), and `build/cerastes-vir-selftest build/e2s3-e49-vir` against the lane il's baseline. `build/m4.5e2/edg/proof45.sh refs/tmp/e2-edg49 e49` runs the set. Not run here: any directory of tests/, any mutation, the lint, the VIR self-test of e2-edg49 (src/vir and src/viper are the il-analyst's and byte-identical to e2-il58, whose self-test is the il-analyst's).
- Every run of this report is "local (fallback)": `bash build/m4.5e2/edg/run49.sh <lane> build/m4.5e2/edg/probe49 build/m4.5e2/edg/probe49k build/m4.5e2/edg/probe49-out` (and `.../probe49c ... probe49c-out`), then `python3 build/m4.5e2/edg/cmp49.py <out> <dir>` and `summ49.py`. The baseline check of finding 3 was `checkout aeffe16c` in the lane, build, `cerastes verify probe49c/zero_variant_range1.c --std=c23|c++20`.

## 5. For the orchestrator
- The callee's side of items 8 and 9 and the element read are end-to-end verified (Silicon) over structure pointees, `reads_range`, symbolic and negative-capable offsets, `&p[k]` and `p + k`, the zero-offset pairing, the element atom and its pairing, in both modes; the wrong twins fail for the right reason at the registered lines. Vacuity: the three `_wrong` files of the set show the requires is not vacuous; the cut copies' verdicts come only from the programs themselves (no `check(false)` probe was added).
- Questions (all fail closed): (1) the registered rows of ptr_spec_reject_diff_operands.c (L17, L25 tag; L40 type), ptr_spec_reject_range_forms.c (the `(void)m;` rows), ptr_spec_reject_diff_qualifiers.c (no body), ptr_spec_local_array_pairs.cpp (the pin that says verified against report 5's refusal) are the test-mutator's to settle; (2) finding 3's call row is C3 B2's: does the plan fix it there or flip the row?
- State file: build/m4.5e2/edg-backend-state.md. No background job of mine is left.
