# Audit round LW2: re-audit of round LW's fixes (soundness-auditor, fresh)

(Saved by the orchestrator from the auditor's hand-back at 00:40 UTC on 2026-12-02; the auditor wrote no report file in
the lane. Probes: ~/cerastes-e1e2/audit/build/audit-LW2/, copied to build/m4.5e1e2f/audit-LW2/.)

I worked from 23:52 to 00:39 UTC (2026-12-01/02, Mac `date -u`), in lane `audit` on the window table, with no more than 32 jobs running at any time. **"Ran"** below means I executed it; **"read"** means I only read it.

**Snapshot:**
- Lane HEAD is `c7b40662`, `git status` is clean, and `lint_viper.py` has md5 `e827f39f…` (lint42). The audit worktree is at `c7b40662` too.
- `git diff refs/tmp/e1e2f-j2 refs/tmp/e1e2f-j3 -- src tests` is empty (ran).

**The three lints:**
- Base: `build/audit-LW/base`, md5 `97304c69…`, equal to the `8ae0d0f2` blob.
- lint39: `build/audit-LW/j2`, md5 `bd13cec9…`.
- lint42: the lane's `scripts/`.

**Disclosure:**
- I placed probe files with raw ssh+tar into `build/audit-LW2/`.
- I copied the lint lane's `e1e2f-j2sets/twotype` into `build/audit-LW2/twotype` (read there, written only into my own directory).
- Nothing of mine is running; `ps` in the container is empty.
- These probes are **not evidence** and are kept only for the record:
  - `r/r1*`, `r/r2*`: they fail verification because my contracts were too weak, and the base already refuses them for a `forall` shape.
  - The first versions of `z1` and `z2`: they failed for my own sequencing and precondition mistakes.

## Findings

### 1. BLOCKING: the 433 combine still refuses verified programs that the base accepts. Fix (a) does not close the class (present since lint39).

**Program:** `build/audit-LW2/r3/r3d_no_cross.c`.
- Types: `struct A { int n; int a[2]; }`, `struct B { int n; int b[3]; }`, `struct C { struct B *q; }`.
- The function:
  ```c
  int fra(struct A *p, struct C *c)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && cerastes_owns(*c) && cerastes_owns(*c->q) && p[1].a[1] == 4)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && cerastes_owns(*c) && c->q == cerastes_old(c->q) && cerastes_owns(*c->q) && r == 4)
  ```
- `main` calls it on a local `struct A va[2]` and a local `struct C` that points to a local `struct B`.

**Results (ran):**
- `verified`, rc 0, in c23 and c++20.
- The base lint finds it clean in both modes.
- lint42 and lint39 both refuse line 78 of `r3d_no_cross.c23.vpr`: "the rows of `p_p__0` in `f_fra__0` are read under the tables of the structure type its witness names and of the types of the pointers its lines load, and no single table's run holds them all (decision 0064 item 17, question 433: fail closed)".
- `r3` (with `p[1].a[1] == c->q->b[2]`) and `r3c` (the same comparison reversed) give the same result: verified in both modes, base clean, lint42 and lint39 refuse.

**Mechanism (ran `perrun2.py`, uncapped, output in `perrun2_r3d.out`):**
- The unit has three variants, {A}, {B} and {C}.
- Run {A} reports 0 problems.
- Runs {B} and {C} report 14 problems each: 13 in group (`f_fra__0`, `p_p__0`), which are A's range rows read under B's or C's table, and 1 in `f_main__1`.
- So the group is judged, and `authoritative` needs one run that holds both A and B. No run does.
- The B "load" comes from two rows of p's own group that read no table (ran `grouploads.py`):
  - Line 225, the liveness-amount assert: `... ((lvloc(block_of(p_p__0)) == lvloc(block_of(loc(member(p_c__1, 0), 0).v_ptr_struct_1_B))) ? amt_2 : none)`.
  - Line 125, the framed read of `p[1].a[1]`, which guards against `c->q`'s member blocks (`member(<c->q>, 0)`, `block_of(loc(member(<c->q>, 1), 0))`).
- Runs {B} and {C} report nothing on lines 125 or 225.

**Control:** `r3o_owns.c` (`owns(*p)` instead of the range) verifies and is clean under all three lints. Every run reports 0 problems, so the group is never judged.

**Trigger:** a row in the root's group that a table's run reads (here a range over a structure whose table collides), plus any atom over a pointer, loaded from memory, of a colliding type in another variant.

**What this contradicts:**
- lint-owner report 5: "no shape remains that the base accepts and (a) refuses".
- Report 5 §4's reading of the same message on x6/x7 as "fail closed, as intended". Here the file is verified and base-clean.
- That lint39 also refuses it is context, not mitigation.

**Fix (the lint owner's call):**
- Option (b) of round LW would not help, because runs {B} and {C} do refuse the group.
- Possible rule: a group is cleared when the root's own run clears every line of it and each loading line is clean in a run that holds its loaded type. r3d meets that rule.
- Or measure the load as question 432 does, with the loaded type's table ablated.
- Pin r3d (both modes) as a clean twin.

### 2. SHOULD-FIX: finding 2's class is still open through the scalar matrix allocations. Record line 1724 is false again.

**Program:** `build/audit-LW2/y3/y3_matrix_beside.c`.
- Types: `struct A { int a[2]; int n; }` and `struct B { int b[3]; int n; }`.
- `fa` and `fb` take the structure under `owns`.
- `main` has locals `int m2[2][2]` and `int m3[2][3]`.
- Ran: verified in both modes; base and lint42 both clean.

**Why the hole remains:**
- `alloc_arr_row_int_2` and `alloc_arr_row_int_3` state `len(member(loc(block_of(r), k), 0)) == 2` and `== 3`.
- `lint_contract_length_counts` pins counts from every `alloc_*`/`zero_arr_*` method (`_ALLOC_LIKE_PREFIXES`).
- `_ablated_texts` does not perturb row or matrix methods.

**Mutants (ran `mkhole3.py` on c23, the first auditor's `mkhole.py` adapted):**

| File | Edit | Base | lint42 |
|---|---|---|---|
| `y3/M0_dropped.vpr` | entry dropped | clean | **clean** |
| `y3/M2_restated_dropped.vpr` | restated at B's 3, entry dropped | clean | **clean** |
| `y3/M1_restated.vpr` | restated, entry intact | clean | refused, 5 lines, "… of the type `struct_0_A` its term's type witness names" |

**Two-edit battery (`te42_y3.tsv`):**
- y3: 4 holes per mode (`f_fa__0`, `f_fb__1`, `f_fa__0__wf`, `f_fb__1__wf`). This is y1's pattern before the fix.
- Control y3c (no matrices): 0 holes, and the dropped entry is refused everywhere.
- y3b (only `m3`): the dropped entry is clean on `f_fb__1` and `f_fb__1__wf`, but there is no hole.

**Status:**
- Base-equal; no verdict depends on it.
- The 432 paragraph does limit the ablation to structure-typed allocations.
- But "a dropped entry or a dropped comment is a refusal, in a file with one structure type too" is still unqualified, at record 0064:1724–1726, `internal/encoding.md:1422` and plan line 604.
- "What it does not do" lists no admission for row and matrix allocations. Report 5's "the record says the same" is not borne out.

**Fix:** the first auditor's second option (count a direct `len(member(<root>, k)) == N`, N ≠ 1, on a root's line as reading a table), or pin a candidate root's counts only from structure allocations in the ablated runs.

### 3. SHOULD-FIX (pre-existing, base-equal, outside the delta): a structure global's array-member count in the trusted `program_start` is tied to no type table

This was found while trying the briefing's "a global's `program_start` facts".

**Probe:** `g/g1_one_type_global.c`.
- One type, `struct P { int n; int a[3]; }`, with `alloc_struct_0_P` present, a zero-filled `static struct P gp;`, and no collision.
- Verified in both modes; both lints clean.

**Restatements (ran `g/restate2.py`):**
- Restating `GB_gp__0`'s group consistently at 4 cells (the length fact in the first row plus the four `(k < 3)` rows) lints **clean under both the base and lint42**, with the entry `GB_gp__0=struct_0_P` intact. Saved as `g/g1_gp_at_4.vpr`.
- Restating only the fact, or only the rows, is refused (decision 0041 item 4). So the lint is live, but checks only internal consistency.
- The same holds in x4 at 1, 2 and 4 cells (`x4handN.py`, `x4_gp_at_{1,2,4}.vpr`).
- This also reproduces report 5's discarded twin (`x4_gp_at_Q2.vpr`): clean under both lints.

**Why it matters:**
- `program_start`'s `ensures` are assumed.
- Such text, if emitted, would make an out-of-bounds `gp.a[3]` verify.
- The battery's "`program_start` count-restated 0 of 238/718" restates one row group at a time, so it does not cover this.
- Unlisted in "What it does not do".
- Report 5's pinned replacement twin is refused by 0063 item 9, not by a type table, so it does not exercise fix (a).

### 4. NOTE: `loaded_types` misses a load wrapped in a conditional

- `_LOADED_PTR_RE` needs the first argument to end with `.v_ptr_struct_T`.
- The encoder does emit `member(((c) ? X.v_ptr_struct_T : Y), k)`: 122 regen+VIR files contain `member((` (3,903 such lines carry a `v_ptr_struct_` field).
- In those corpora (witnessed files only), `wrapsurvey.py` finds 0 wrapped block roots in any witnessed group (1,335 witnessed-group lines lose a type from lint39 to lint42, all value-only uses). Unwitnessed groups were not surveyed; `authoritative` applies the load set there too, so lint42 may be looser than lint39 there as well.
- `wraptwin.py` puts test_433's twin row with the load wrapped into `real_srange_two_receivers`:

  | Row | lint42 | lint39 | Base |
  |---|---|---|---|
  | wrapped p+Q | clean | refused (433) | clean |
  | the wrong count on the wrapped Q term | refused (question 380 reader, which types the term by its field) | — | clean |

- Never weaker than the base. The record's "uses it as the root of a block" is implemented for the unwrapped spelling only.

### 5. NOTE: text points
- Record 0064:1740–1742 says `zero_arr_struct_…` methods "restate the element's member lengths". 0 of the 222 corpus files with such a method state `len(member(` in it (ran grep). Ablating them is harmless.
- The docstring of `authoritative` (`lint_viper.py:11580–11583`) still describes the old load rule ("`<term>.v_ptr_struct_<T>` outside an `acc(...)`").
- `encoding.md`'s "a pure function's definition check (its pf_ method) takes none either" reads as if the lowering wrote none. The record correctly says `wf_method` would write one and the lint refuses it.
- `test_lw2_question_405s_mutant_cannot_pass_by_deleting_the_witness` asserts only that M2 has some problem, not which one.

## Items: verdicts

**Item 1: DOES NOT HOLD (finding 1).**
- **The fix is what the record says: holds.** Read `lint_viper.py:11334–11348` against record 1750–1753. The `loaded_types` unit test passes.
- **x3, x4, A and B: hold (ran).**
  - All verified, rc 0, in c23 and c++20.
  - Base and lint42 are clean in both modes.
  - The five new fixtures equal my j3 emissions: the `.vpr` files are byte-identical. The `.map` files are identical apart from source-path text (the path column and, in shape B's map, paths inside the message column).
- **The 433 twin is still refused: holds (ran).** `WitnessTests` 27 OK, including `test_433` and the three `test_lw1`/three `test_lw2` tests. The full `test_lint_viper.py` gave 1477 OK. In `wraptwin.py` the plain row is refused.
- **A verified program that this lint refuses and the base does not: found** (r3, r3c, r3d).

**Item 2: DOES NOT HOLD for its purpose (finding 2).**
- The ablation covers every structure-typed allocation: holds as worded (read). `alloc_arr_ptr_struct_` and `copy_arr_*` state no `len(member(` (0 files, ran grep).
- y1: M0 and M2 are refused and M1 is still refused under lint42; the base is clean on all three (ran).
- y2 is unchanged (ran): clean under both lints; per file the two-edit battery gives 5 rows of M1 clean/M2 refused/M0 refused and 19 rows refused in all three, as in `te_y2`.
- **`twoedit.py` on lint42, rerun at 32 jobs:**
  - `wvir` (738 files): 3027 mutants, **0 holes** (78 s).

    | M1 / M2 / M0 | lint42 | lint39 |
    |---|---|---|
    | clean / clean / clean | 12 | 27 |
    | clean / clean / refused | 351 | 347 |
    | clean / refused / refused | 275 | 264 |
    | refused / refused / clean | 86 | 101 |
    | refused / refused / refused | 2303 | 2288 |

  - y1: 0 holes.
  - y3: 8 holes (finding 2).
- **Fix 2 for false refusals: none found (ran).** z1 (a cell-only T used only as a local array, so no `alloc_struct_T`, with entry `p=T`) and z2 both verify and are clean under both lints. 0 corpus files have an entry type that has an array allocation but no `alloc_struct_`.

**Item 3: HOLDS.**
- **Reproduced (ran):**
  - `lintcmp`, base against lint42, over the first auditor's j2a regeneration (`src` identical to j2) and VIR: 11,287 files, **0 newly refused**, 80 gone lines, 12 + 4 files newly clean.
  - R3b subset (trusted scope, count-restated and ensures-false, 24 two-type files, `--by-kind`): `program_start` count-restated **0 of 238**, ensures-false **0 of 430**, `f_` count-restated 3 of 36, ensures-false 852/81, 0 regressions.
  - Self-tests: 1477 OK.
- **Diffed lint-owner `data/B39/*.log` against `data/B/*.log` (all ten logs):** only these moved, and each is explained in report 6:
  - witness-type-bogus 852→837 (`f_` 782→767);
  - comment-dropped 781→766 (`f_` 712→697);
  - added-formal 396→397 (`program_start` 10→11);
  - the expected-class total 1790→1760;
  - R3b added-formal 11→12 (`program_start` 3→4);
  - the same three witness classes and the same total in R1c;
  - the stale totals 6017→6048 files and 44,350→45,532 lines (per-corpus figures match report 6);
  - self-tests 1471→1477.
- R2b, R2c, `lintcmp_j2` and `plain_j2` are identical apart from wall time.
- Caveat: the 0 of 238 is measured with single-group restatements (see finding 3).

**Item 4: partly holds.**
- The pf_ sentence holds (ran `pf/pf_entry.vpr`: refused).
- The 432 and 433 paragraphs describe the code as written (read), with the text slips in note 5.
- "A dropped entry or a dropped comment is a refusal" is **false** (finding 2).
- "Never weaker than the fourth session's lint" is true, but the rule still refuses verified programs (finding 1).
- The 436 paragraph's counts (211, 26) are not reproduced; they come from the first auditor's note 4.

**Item 5: HOLDS (read).** The `lint_viper.py` hunks are `_ARR_STRUCT_ALLOC_PREFIXES`, `_is_type_table_source`, the spans line and docstring of `_ablated_texts`, `_LOADED_PTR_RE`, `_BLOCK_ROOT_CALL_RE` and `loaded_types`. No amount, guard or kept-flag rule is among them, and lintcmp's 80 gone lines are the same as at lint39.

## Closing
- **A wrong program that verifies:** none. Every probe I verified is a correct program.
- **Internal errors:** none (rc 0 or 1 only).
- **No `inhale`, `assume` or `axiom` added:** the delta touches no `src/`, and the fixtures equal j3's emission.
- **Not read:** the doc and script diffs outside the five files, the test-mutator reports, and the record outside item 17.
- **Not run:** R1, R2b and the stale lintcmp myself; the two-edit battery on the regeneration's witnessed files; the full R3b.

## Probes (lane audit, `build/audit-LW2/`)
- **Programs:** `s/` (x3, x4, shapes A and B), `r3/` (r3, r3c, r3d, r3o), `y3/` (y3, y3b, y3c, plus M0/M1/M2), `z/`, `g/`, and `r/` (non-evidence).
- **Scripts:** `runx2.sh`, `lint2.sh`, `grouploads.py`, `perrun2.py`, `mkhole3.py`, `twoedit.py` (the first auditor's, with lint42 as NEW), `wraptwin.py`, `wrapsurvey.py`, `x4twin.py`, `x4hand.py`, `x4handN.py`, `g/restate.py`, `g/restate2.py`.
- **Outputs:**
  - Runs: `run_*.txt`, `perrun2_r3d.out`, `wrapsurvey.out`.
  - Two-edit: `te42_{vir,y1,y2,y3}.tsv`.
  - Reproductions: `lintcmp_j2.*`, `r3b_sub.trusted.{log,tsv}`, `selftest_lint_viper.log`.
  - Mutant texts: `x4_gp_at_*.vpr`, `g/g1_gp_at_4.vpr`.
