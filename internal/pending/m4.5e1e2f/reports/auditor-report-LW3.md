# Audit round LW3 (third reading of LW): soundness-auditor report

**Verdict: no blocking finding.** One should-fix (text only: one record sentence and one test docstring misstate what pins the entry-pinned run; no lint change, no test change needed), three notes. No verified program is refused by lint47 that the base accepts; no wrong program verifies; no internal error.

Run from 01:57 to 02:50 UTC on 2026-12-02 (Mac `date -u`; the box's clock agrees), in lane `audit` on the window table, never more than 32 jobs.
"Ran" means I executed it; "read" means I only read it.

**Roots.** Lane: `/home/matt/cerastes-e1e2/audit` on the box (`/work/cerastes` in its container); every `build/audit-LW3/…` path below is under it. Audit worktree (the snapshot, read): `/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2f-audit`; `scripts/…` and `internal/…` citations with line numbers are against it (= the lane's tree). Lint-owner logs: `/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2f/build/m4.5e1e2f/lint-owner/data/`.

## Snapshot and setup
- Lane HEAD `00c5611b` (= refs/tmp/e1e2f-j4), `git status --short` empty before and after; `scripts/lint_viper.py` md5 `aa146907…` (lint47). The audit worktree is at the same commit.
- `git diff refs/tmp/e1e2f-j3 refs/tmp/e1e2f-j4 -- src tests` is empty (ran): src/ and tests/ unchanged. The built binaries of j2 stand.
- Three lints: base = `build/audit-LW/base` (md5 `97304c69…` = 8ae0d0f2's blob); lint47 = the lane's `scripts/`; **weak1** = `build/audit-LW3/weak1`, `git archive HEAD scripts internal/decisions` with ONE line changed: `authoritative` returns `list(range(len(runs)))` (the pinning to the entry's type removed: "any run clears").
- Disclosure: probe files and scripts were placed under `build/audit-LW3/` with raw ssh+tar (nothing else written; the lane's tracked tree is untouched, `git status --short` empty at the end). At 02:27 I stopped my own over-time battery inside the audit container with `pkill -f build/audit-LW3/batch3.sh`, `pkill -f "lint_mutate.py --new build/audit-LW3/weak1"` and `pkill -f multiprocessing.forkserver` (the last is broad, but only my processes ran in that container; `ps` showed nothing else before and nothing at all after). Nothing of mine is running.

## Findings

### 1. SHOULD-FIX (text only): the pinned run is the ONLY refusal of a real-text restatement class, and an existing real-text test already depends on it; the record says the pinned run is "a second refusal" and that "a unit test over scripted runs is what pins it" (item 1 (f))
**What I ran:** `build/audit-LW3/pinmut.py` (hand mutants of one group, entry intact), on real fixtures, judged by base, lint47 and weak1.

The mutant `restate-q`: the group's quantified rows restated at the other declared type's count (`(j < 2)` → `(j < 3)`) **and** the quantified per-element length facts restated (`forall k :: … ==> (… len(member(loc(block_of(p_p__0), k), 1)) == 3)`), while the root's own unquantified facts (`len(member(p_p__0, 1)) == 2`) are left at the entry's type's count.

| Fixture, method, root | base | lint47 | weak1 |
|---|---|---|---|
| part_w/e1e2f_lw2_r3d_no_cross_c23, `f_fra__0`, `p_p__0` (A 2 → B 3) | clean | **13 lines** | clean |
| part_w/e1e2f_lw2_r3d_no_cross_cpp20, same | clean | **13** | clean |
| e1e2w_declared_ranges, `f_fa__0`, `p_p__0` (2 → 3) | clean | **12** | clean |
| e1e2w_declared_ranges, `f_fb__1`, `p_p__0` (3 → 2) | clean | **12** | clean |
| e1e2w_defined_two_formals, `f_g__0`, `p_p__0` (2 → 3) | clean | **13** | clean |
| e1e2w_defined_two_formals, `f_g__0`, `p_q__1` (3 → 2) | clean | **13** | clean |

- lint47's lines come from A's own run (e.g. "`forall` outside the shapes of decision 0059" and "the row ranges `j` over `0 <= j && j < 3`, which no length fact … states"): the right reason, the entry's type's table.
- Why weak1 and the base accept it: the per-fact reader of question 380 reads only the facts that stand before the line's first `forall` (`_len_member_fact_terms`/`_len_member_facts`, lint_viper.py:10923 and the docstring at 10960, "A fact under a quantifier of the line itself is not read"); the root's unquantified facts are the right type's; the quantified facts and the rows agree with each other at B's count, and B's run reads them under B's table.
- Controls (ran, same script): rows and ALL facts restated → base clean, lint47 17, weak1 4 (the per-fact reader, as report 7 says); the entry dropped with `restate-q` → refused by "no type witness entry names `p_p__0`" in lint47 and weak1; the entry renamed to `struct_1_B` with `restate-q` → refused by the per-fact reader (the unquantified fact at 2 under B).
- (Read, not run:) the text states the root element's member 1 at 2 and, through the range, at 3, so it is contradictory where it is assumed. I did not run it through Silicon, and the lint is not what guards a user's declaration `ensures` (lint_mutate's `ensures-false` on `f_` heads is mostly clean, 3948 of 4364 in my run below, as in every earlier round); the point is only that this is question 405's shape (the encoder writing a group at another type's counts), which the pinned run alone catches here.

**Status.** Not a hole in lint47: the pinning closes a hole the base has, it is pinned by a real-text test as well as the scripted one, and nothing in `lint_viper.py` or the tests needs to move. But the account is wrong:
- record 0064:1758–1761 (the orchestrator's sentence of 01:55): the per-fact reader and the row-to-fact tie refuse question 405's restatements "in every run, so the pinned run is a second refusal there; a unit test over scripted runs is what pins it". The first half is true as scoped to the 88 measured restatements ("there"); the second half is false (two tests pin it, one on real text), and the sentence leaves out that for the partial restatement the pinned run is the ONLY refusal.
- lint-owner report 7 ("FINDING: no real twin is decided by the entry-pinned run"; "The scripted-runs test is the only killer of 'any run clears'") and the docstring of `test_433_…` ("found NO real text that decides it") say the same; the snapshot's own test file contradicts them.
- **The full self-test against weak1 fails TWO tests, not one** (ran: `test_lint_viper.py` from `build/audit-LW3/weak1/scripts`, the snapshot's own tests and fixtures, 1482 tests, `selftest_weak1.log`): the scripted `test_433_the_combine_clears_a_witnessed_group_by_the_run_of_its_entrys_type_only` and the real-text `PartESrangeTests.test_one_receivers_requires_at_one_type_and_ensures_at_the_other_is_refused` (scripts/test_lint_viper.py:16303–16335; it fails at 16330, `self.assertTrue(self.problems("\n".join(both), mp))`, "[] is not true"). Its `both` text is this same partial restatement: `real_srange_code_rw` with a hand-appended `alloc_struct_1_Q` of 4 cells, the `(j < 3)` rows and the `LENS` (quantified) facts of `f_` restated at 4, the pointer's own well-formedness fact left at 3, the entry still P. Report 7 says weak1 "survived every real text I tried (all 32 WitnessTests passed …)" and "With it, weak1 FAILS (1 test)": that was `WitnessTests` only, not the whole file. lint_mutate's classes do not generate this mutant (ran: lint_mutate with NEW = weak1 and BASE = lint47, so that a "regression" is a mutant the pinning decides: over the 738 witnessed VIR files, contracts scope, nine classes, cap 12, seed 3: **0**; over the 43 two-type files (LW2's `twotype` set and `scripts/testdata/part_w`), contracts scope, all 15 classes, cap 12, and trusted scope, cap 30: **0** both, clean(weak1) = clean(lint47) in every class; `count-restated` restates every count of the receiver, facts included, which the per-fact reader refuses in every run).

**Fix (text; does not block):** amend the 433 paragraph so it says the pinned run is the only refusal of the partial restatement (rows and quantified facts at the other type, the root's own unquantified fact left) and is pinned by `PartESrangeTests.test_one_receivers_…` (real text) and the scripted `test_433_…`; correct `test_433_…`'s docstring the same way when the test file is next opened. Optional: a twin on fully EMITTED two-type text (the existing one appends its second allocation by hand), e.g. `restate-q` of r3d c23, and a `lint_mutate` class for the shape.

### 2. NOTE: one sentence of the 433 paragraph is imprecise about loaded pointers (item 6)
- Record 0064:1768–1769: "a loaded pointer's lines are read under the root's run like the group's other lines". In the code (`_receiver_of_line`, lint_viper.py:11445), a line whose first `member(`/`block_of(`/`offset_of(`/`lvloc(` argument is a loaded pointer has the loaded term as its receiver: such lines form their own group, which has no entry and is cleared by any run. Only the lines of the ROOT's group that also name a loaded pointer (r3d's framed read at line 125 and liveness assert at 225) are read under the root's run. `test_admission_433_…`'s docstring states it correctly.
- Measured (ran, `pergroup_par.py`): in no probe of mine and in no corpus file did a run report a problem on a loaded pointer's own rows (e3b/e4: B's member-1 rows over `c->q` are silent in A's run, where member 1 is absent from the table).

### 3. NOTE: the y3 admission test pins one of the eight holes (item 3)
`test_admission_lw2_y3_…` pins `f_fa__0` of the c23 text. twoedit finds 4 per mode (`f_fa__0`, `f_fb__1` and their `__wf`), the same class (question 440). As a representative that is adequate; the record's exception names the class.

### 4. NOTE (pre-existing, base-equal, fail closed; outside the delta): a verified program refused by every lint
**Program (ran):** `build/audit-LW3/ps2/p6_garray_a_and_s.c`: `struct A { int a[2]; int n; }`, `struct S { int n; int s[5]; }`, `static struct A gaa[2]; static struct S gs;`, `main` writes and checks `gaa[1].a[1]` and `gs.s[4]`.
- Verified, rc 0, both modes. Refused by the base, lint47 and weak1 alike (ran, the same line 59 under each), one line: "the row group of an array global in `program_start` (decision 0063 item 9): the row after the length facts is not the value permission of the leaf (1,) over `0 <= k && k < 2` and `0 <= j && j < 5`".
- Cause (read): the number-keyed tables keep every key that only one allocation states, so S's member 1 (5 cells) is in every run's table and in `_tables_of_type(A)` (lint_viper.py:11170, which only decides COLLIDING keys by A); A's element has a cell at member 1, which the array-global reader takes for S's array leaf.
- Controls (ran): p7 (global arrays of A and B colliding at member 0, no S) is clean under lint47 and weak1 and refused by the base (Part W's gain); p8 (a structure global of A beside a LOCAL S) is clean under all three. p5 (p7 plus S) is refused by all three (4 lines).
- Fail closed and equal to the base; not Part W's to fix. I did not find it in the record's lists (grep). For the owner or S9: "a global array of structures whose element has a cell at a member index where another structure type of the unit has an array" is refused.

## Items: verdicts

**Item 1 (a): HOLDS (ran).** Re-verified from source with the lane's binaries (built at j2; `src/` is unchanged since) (build/audit-LW3/a, run_a.txt): r3_range_member_ptr, r3c_reversed, r3d_no_cross, x3_global, x4_global_zero, shape_a_global_array, shape_b_formal_compare: **verified, rc 0, in c23 and c++20 (14 of 14)**; base, lint47 and weak1 all clean on each. The four new fixtures lint clean under base, lint47 and weak1. Fixture provenance (ran `cmp`): my emission of r3d at the lane's build equals `scripts/testdata/part_w/e1e2f_lw2_r3d_no_cross_{c23,cpp20}.vpr` byte for byte once my source directory is stripped from its comments; `e1e2f_lw2_y3_m2_restated_dropped.vpr` and `e1e2f_lw2_g1_gp_at_4.vpr` equal LW2's `y3/M2_restated_dropped.vpr` and `g/g1_gp_at_4.vpr`.

**Item 1 (b): HOLDS for `f_` groups and for the battery's `program_start` restatements; question 405's shape on a structure global stated wholly at the other type's counts is the listed admission 439 (ran).**
- twoedit M1 (counts restated, entry intact) over the 12 `e1e2w_*` units of the witnessed VIR set: 135 refused, 15 clean, **all 15 restated as 1** (admission 6, Rule A's understated length).
- `WitnessTests`: 32 tests OK; the full self-test 1482 OK.
- The full restatement (rows and facts) of r3d's and e1e2w_declared_ranges' groups is refused by lint47 (17 / 15 lines) and by weak1 (4 / 3, the per-fact reader); see finding 1 for the partial one.
- `build/audit-LW2/x4_gp_at_Q2.vpr` (LW2's: x4's two-type unit with `GB_gp`'s group restated wholly at Q's count, entry intact) is clean under base, lint47 and weak1: that is question 405's original shape on a structure global, admitted as question 439 (`test_admission_lw2_g1_…` pins the one-type form). Not new; it bounds this verdict.

**Item 1 (c): HOLDS (ran `twin433.py`).** In `real_srange_two_receivers` with `f_two`'s row replaced:

| Row | base | lint47 | weak1 |
|---|---|---|---|
| p at P's 3, the loaded Q at Q's 2 (the twin) | clean | **clean** | clean |
| the load at P's 3 | clean | refused, "of the type `struct_1_Q` its term's type witness names" | refused (same) |
| p's fact at Q's 2 | clean | refused, "… `struct_0_P` …" | refused (same) |
| both swapped | clean | refused (2 lines) | refused |

The twin is clean under both lints as the lint-owner says; the two variants are refused by the per-fact reader, not by the combine (weak1 refuses them too).

**Item 1 (d), the advisor's probe: HOLDS (the programs ran; the no-allocation branch by reading and by scripted runs).** d1 (`static struct B sb`, `static struct C sc = {&sb}`, local `struct A va[2]`), d2 (zero-filled `static struct C sc` set in `main` to a local B) and d3b (d1 with `p[1].a[1] == c->q->b[2]`):
- **verified, rc 0, both modes**;
- the emitted text has `alloc_struct_0_A` and `alloc_struct_1_B` and **no `alloc_struct_2_C`**, while both heads carry `p_c__1=struct_2_C` / `GB_sc__…=struct_2_C`: the premise is reached;
- base, lint47 and weak1 are all clean;
- per run (`pergroup_par.py`): two variants {A}, {B}; `c`'s group is reported by no run; `p`'s group is reported by B's run only (13 lines) and cleared by A's.
- So the group whose entry type has no allocation (`p_c__1`) is never judged in these texts: the branch is not reached by a real run. By the code it takes every run (`own` is empty), so its combine is the base's; the only new refusal possible there is `lint_witness_needs`' "names `T`, which no `alloc_T` … declares", which needs the group to read a table (C has no array member).
- Scripted runs (ran `scripted_d1.py`, the lint-owner's method, on d1 c23 and d2 c++20): a problem in ONE run's report on a `p_c__1` line is cleared whichever run reports it; on a `p_p__0` line it is refused when A's run reports it and cleared when B's does. The branch behaves as the record says.

**Item 1 (e): HOLDS, nothing found (ran).** Every probe below verified in both modes and is clean under base, lint47 and weak1:

| Probe | Shape |
|---|---|
| e1_global_fn_owns | static global P → static global Q (collide at member 1), `f(&gp)` under `owns(*p)`, `owns(*p->q)` |
| e2b_three_types_global | three types: a range over A beside a static global C (with its own `int c[4]`) pointing to a static B; read across |
| e3b_noncolliding_root | A states member 0 only; B and D collide at member 1; range over A beside a loaded B |
| e4_noncolliding_owns_loop | A states member 0 only; B and D collide at member 1; `owns(*p)` beside a loaded B, a loop over `c->q->b` (first version; it verified) |
| e5b_two_ranges_cross | ranges over A and B (colliding), a read across them |
| e6b_owns_beside_range_loaded | `owns(*p)` (P) beside a range over Q reached also through a loaded pointer |
| e7b_owns_beside_range_loop | `owns(*p)` (P) beside a range over Q, loop invariant naming both |
| e8b_owns_beside_range_call | the same passed on through a call |
| e9_globals_in_contract | `owns(gp)`, `owns(gq)` of colliding global types in a contract beside a range formal |
| e11_byvalue_leaf | a by-value structure's pointer leaf (Q) beside a range over P |
| d1, d2, d3b | item (d) |
| ps/p1 to p4 | the `program_start` branch (the advisor's shape): A `{int a[2]; int n;}` and B `{int b[3]; int n;}` colliding at member 0, S `{int n; int s[5];}` (array at member 1 only, its own `alloc_struct_` and a third variant); globals `static int gm[2][3]` then `static struct S gs` (p1), plus `static struct A ga` after them (p2), plus `static struct B gb` between them (p3), a 2×2 matrix (p4) |

(The first versions e2, e3, e5, e6, e7, e8 and d3 failed verification (rc 1) for my own missing value facts; they also lint clean under all three lints and are kept, not evidence. Over all `run_*.txt`: 56 runs rc 0, 14 rc 1, none other.)
- The discriminating case of lint47 against "any run clears" is a group whose own run reports and another run does not ("PIN"). `pergroup_par.py`: **0 PIN groups** in every probe text (a/, d/, e/, f/, g/, ps/: 64 texts, all with two or more variants) and in the witnessed corpora (2187 files of `wvir` and `wregen`, 24 with two or more variants: 86 judged witnessed groups, every one cleared by its own run and reported only by others; 50 judged groups have no entry, all locals; no `program_start` group is reported by any run).
- The `program_start` branch: the shape suggested to drive it (p1 to p4) did not; no run reports anything in their `program_start` (the matrix global is not read run-dependently). The one text that drives the path is p5 (note 4: global arrays of A and B plus a structure global of S): every run reports `GB_gaa`'s and `GB_gba`'s groups and `GB_gs` goes through "read by no table's run"; lint47's lines there equal weak1's line for line, and the base refuses the file too, so it does not move this verdict. In the witnessed corpora no `program_start` group is reported by any run. Beyond p5 the pinned `program_start` path rests on reading (`read`/`clear` take only `allowed` runs, each of which must read every line of the group).
- `diffw.py` (lint47 against weak1, line sets) over wvir, wregen and every LW/LW2/LW3 probe output: 2264 files, **0 files differ**.

**Item 1 (f): the pinning DOES decide a text (finding 1); it decides no emitted text.** On emitted text: 0 differences between lint47 and weak1 (above). On lint_mutate's classes: 0 mutants decided (above). On `restate-q`: decided in 6 of 6 groups tried. In the self-test: weak1 fails 2 of 1482 tests, the scripted one and a real-text one (finding 1).

**Item 2: HOLDS (ran `twoedit.py` with lint47 as NEW).**
- wvir: 738 files, 3027 mutants, **0 holes**; the M1/M2/M0 table is identical to lint42's (12 / 351 / 275 / 86 / 2303); `diff` of the two TSVs on their first seven columns is empty.
- y1: 24 mutants per mode, **0 holes**.
- y3: **8 holes** (4 per mode: `f_fa__0`, `f_fb__1`, `f_fa__0__wf`, `f_fb__1__wf`), the same as lint42's; they are question 440's admission, pinned by `test_admission_lw2_y3_a_dropped_entry_beside_scalar_matrices_lints_clean` (note 3).

**Item 3: HOLDS (ran).** `e1e2f_lw2_y3_m2_restated_dropped` and `e1e2f_lw2_g1_gp_at_4` lint clean under base, lint47 and weak1; both tests exist under the names given and pass; the g1 test asserts the fact-alone and rows-alone refusals by message ("is not the trusted start of decision 0041 item 4"), the y3 test asserts that the entry put back is refused ("its term's type witness names"). Test names, j3 → j4 (ran `diff` of the `def test_` lists): one removed (`test_lw1_a_pointer_used_as_the_root_of_a_block_is_still_a_load`), six added; 1368 → 1373 definitions; 1477 → 1482 tests run.

**Item 4: HOLDS (ran and read).**
- Read: the lint-owner's `data/B/*.log` against `data/B42/*.log`, all ten, with wall times masked: identical except `selftests.log` (1477 → 1482 tests). `data/B42` is report 6 (checked figures: R1 witness-type-bogus 1788/837, comment-dropped 1607/766, count-restated 1692/71/675/74; lintcmp j2 11,287 files, 0 newly refused, 80 gone; stale regen 384 files / 1838 lines; self-tests 1477/33/12). Every figure of report 8 equals report 6's; the one move is explained.
- Ran: `lintcmp.py --base build/audit-LW/base --new scripts` over j2a's regeneration and VIR outputs (src j2a = j2 = j4): 11,287 files, **0 newly refused**, 0 new-not-in-base lines, 80 gone (regen 60: guard 24, other 36; VIR 20: guard 8, other 12), 12 + 4 files newly clean. The GONE files are byte-identical to LW2's lint42 run (`diff` empty).
- Ran: self-tests `test_lint_viper.py` 1482 OK (153 s), `test_lint_mutate.py` 33 OK, `test_lintcmp.py` 12 OK.

**Item 5: HOLDS (read and ran).** The `lint_viper.py` hunks: `_lint_vpr_variants`' docstring, `authoritative` (body and docstring), and the removal of `_LOADED_PTR_RE`, `_BLOCK_ROOT_CALL_RE`, `loaded_types`, the `alloc_types` and `group_lines` locals and the "no single table's run" branch. `lint_mutate.py`: one docstring entry. No amount, guard or kept-flag rule is touched; the 80 gone lines are the same lines as at lint42.

**Item 6: HOLDS for the amended sentences, with finding 1 and note 2.**
- "a witnessed group is cleared when the run of the variant that holds its root entry's type finds no problem on any line of the group": the code (`own or all runs`; a type with an `alloc_struct_` is in exactly one variant, `_allocation_variants`) does exactly that for `f_` groups; `program_start` groups keep the L3 read condition (`ps_stop`), which the record states separately.
- "A group whose entry's type has no allocation … is cleared as before": `own` is empty, every run (ran: d1/d2).
- The exception to "a dropped entry … is a refusal": ran `pinsrc.py` over the 11,287 files: the only methods the question-380 reader pins a count ≠ 1 from that the ablation does not perturb are `alloc_arr_row_*` and `alloc_arr_mat_*` (int, pointer to int, bool, enum, short), all at member key 0. The record's list is complete for these corpora (a pointer is a scalar type in C, so "of scalars" covers the `ptr_int` rows).
- encoding.md's five hunks say the same as the record (read).
- The orchestrator's sentence at line ~1617 ("Part W built it … such a unit lints clean since") matches lintcmp (16 files newly clean, the two-type global units).
- The second 01:55 sentence ("the pinned run is a second refusal there"): see finding 1.
- "never stricter than it except where the entry's own type's table refuses the group": no verified program found where it is (item 1 (e)).

## Closing
- **A wrong program that verifies:** none. Every probe I verified is a correct program.
- **Internal errors:** none (rc 0 or 1 only).
- **No `inhale`, `assume` or `axiom` added:** the delta touches no `src/` and no emitted text; the fixtures were linted clean (tag rules included) by all three lints.
- **Not read:** the doc diffs, the test-mutator reports, the record outside item 17, `test_lint_viper.py` beyond the delta and the `WitnessTests` tests it names.
- **Not run:** the two-edit battery on the regeneration's witnessed files; lint_mutate with weak1 against lint47 on the regeneration files.
- **Claims not reproduced:** report 7's `kill_search` (88 of 88 restatements over nine fixtures; I ran other mutants, finding 1); report 8's R1, R2b, R3b and the twelve stale corpora (compared only as logs, `data/B` against `data/B42`); report 7's lintcmp over its lw-probes corpora (I re-linted the same programs myself). Reproduced: lintcmp over j2's outputs, the three self-tests, the fixtures' provenance.
- **Timeout:** the uncapped lint_mutate of weak1 against lint47 on the 43 two-type files (contracts scope) passed ten minutes and was stopped at 02:27 with no output (the trusted run queued behind it never started); both scopes were rerun capped (contracts cap 12, 158 s; trusted cap 30, 235 s; finding 1), each with 0 mutants decided by the pinning.

## Probes (lane audit, `build/audit-LW3/`)
- Programs: `a/` (item (a), copies of the LW/LW2 sources), `d/` (item (d)), `e/` (first versions, not evidence), `f/` (corrected, verified), `g/` (e9, e11). Outputs in each `out/`; summaries `run_{a,d,e,f,g}.txt`.
- Lints: `weak1/` (the pinning removed; built by `setup.sh`).
- Scripts: `setup.sh`, `runx3.sh`, `lint3.sh`, `pergroup.py`, `pergroup_par.py`, `diffw.py`, `twoedit.py` (LW2's, NEW = lint47), `twin433.py`, `pinmut.py`, `pinsrc.py`, `batch1.sh` to `batch3.sh`.
- Outputs: `te47_{vir,y1,y3}.tsv`, `lintcmp47.*`, `diffw_corpora.out`, `pergroup_corpora.out`, `mutw_vir_contracts.*`, `mutw_two_contracts12.*`, `mutw_two_trusted30.*` (`mutw_two_contracts.log` is the stopped uncapped run, empty), `selftest_*.log`, `batch*.log`.
- More programs: `ps/` (p1 to p5, the `program_start` branch) and `ps2/` (p6 to p8, note 4); scripts `scripted_d1.py`; `selftest_weak1.log` (the self-test against weak1).
