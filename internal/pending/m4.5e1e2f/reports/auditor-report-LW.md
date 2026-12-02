# Audit round LW (lint and lowering): soundness-auditor report

Run from 21:29 to 22:50 UTC on 2026-12-01 (times from the Mac's `date -u`).

**What was audited**
- The snapshot refs/tmp/e1e2f-j2a = ae2b1a9c (the audit worktree; lane `audit`, built).
- The item-6 delta: refs/tmp/e1e2f-lint39 and the final joined tree refs/tmp/e1e2f-j2 = 14953034. j2's lint ran from `git archive refs/tmp/e1e2f-j2 scripts internal/decisions` under build/audit-LW/j2/. Its md5 is bd13cec9…, equal to the blob. The lane stayed at j2a.
- The base lint is `git archive 8ae0d0f2 scripts internal/decisions` under build/audit-LW/base/. A copy of scripts/ alone misreads every decision tag; my first base run made that mistake, and it was redone.

**How it ran**
- Everything ran through `scripts/box_lane.sh run audit …` in the container, inside the window, at 30 jobs or fewer.
- Exceptions, all read-only:
  - strip.py, split.py and analyze_clean.py ran on the box host's python 3.14 over raw ssh.
  - The probe files under build/audit-LW/{fn,pf} and the fixture sources were placed with ssh, `cp` and `awk`.
  - The five sources in build/audit-LW/fx were copied from other lanes' build/ directories: I read those lanes and wrote only into my own directory.
  - One scratch copy of check5.py was written to the box host's /tmp and deleted at once.
- Nothing of mine is running on the box now; `ps` in the container shows no python.
- "Ran" means I executed it. "Read" means I only read it.
- Line numbers are j2's: `scripts/lint_viper.py` at j2 is j2a's plus 21 lines in `bound_locals`. `src/` is the same in j2a and j2.

## Findings

### 1. BLOCKING: verified programs are newly refused by the lint (item 2, the extra class)
**What I ran:** build/audit-LW/x/runx.sh, real Silicon, both modes.

**Programs:**
- build/audit-LW/x/x3_global.c: `struct Q { int n; int a[2]; }`, `struct P { struct Q *q; int a[3]; }`, `static struct Q gq0 = {...}; static struct P gp = {&gq0, ...}`, and `main` reads `gp.a[1]` and `gp.q->a[1]`.
- build/audit-LW/x/x4_global_zero.c: the same types, a zero-filled `static struct P gp;` and a local `struct Q`.

**Results:**
- Both programs `verified` (rc 0) in c23 and c++20.
- The base lint finds them clean.
- j2a's and j2's lints each refuse one line, x4.c23.vpr:55 and x3.c23.vpr:63: "the rows of `GB_gp__…` in `program_start` are read under the tables of the structure type its witness names and of the types of the pointers its lines load, and no single table's run holds them all (… question 433: fail closed)".
- The unit has two allocation variants, {struct_0_Q} and {struct_1_P}. **Each run reports 0 problems** (perrun.py).

**Cause:**
- `loaded_types` (lint_viper.py:11324) takes the `program_start` row that only states the pointer member's initial value as a load of struct Q. That row is `… && (loc(member(loc(GB_gp__0(), 0), 0), 0).v_ptr_struct_0_Q == null)` at x4 line 56.
- `authoritative` (11557) then needs one run that holds both P and Q, and there is none.
- The combine (11568) judges every `program_start` group, including one that every run clears.
- The same types with a formal root stay clean: x1_contract_body.c (with `owns(*p->q)`), x2_body_load.c and x5_wrong.c. An `f_` group is judged only when some run reports a problem in it.

**Why it blocks:**
- Record 0064 item 17 (433) describes this rule as built. The design itself refuses verified programs.
- The proof "no real file newly refused" was measured only over the tests, and no test has the shape: two structure types whose array members share a member index with different counts, and a global of the type that points to the other.

**Fix to consider (the lint owner's call):**
- Count a load only where the group uses the loaded pointer as a block root (`member(<term>.v_ptr_struct_T, k)`, `block_of(…)`), not where a row states the cell's value.
- Or apply the loaded condition only to a group that some run refuses.
- Pin x4's text as a twin either way.

**Related (note):**
- x2/x6_garr_contract.c and x2/x7_range.c both verify. The base lint already refuses them ("`forall` outside the shapes of decision 0059").
- j2a adds lines with the new message: x6:55 and x6:70 (f_peek's `GB_gpa__0` group), and x7:69. These are new lines, not newly refused files.

### 2. SHOULD-FIX: a group that reads a type table survives both ablations, so the witness can be dropped and question 405's shape passes (item 1)
**What I ran:** build/audit-LW/y/y1_arrays_beside.c.
- It has `struct A { int n; int a[2]; }` and `struct B { int n; int b[3]; }`, `fa(struct A *p)` and `fb(struct B *q)` under `owns`, a range function over A, and local arrays `struct A va[2]` and `struct B vb[2]`.
- It `verified` in both modes, and both lints find it clean.

**The mutants** (mkhole.py; files in build/audit-LW/y/; built from the c23 output only):

| File | Edit | j2a and j2 | Base |
|---|---|---|---|
| M0_dropped.vpr | `f_fa__0`'s entry `p_p__0=struct_0_A` dropped | clean | clean |
| M2_restated_dropped.vpr | p's 13 rows restated from A's 2 to B's 3, entry dropped | **clean** | clean |
| M1_restated.vpr | the same restatement, entry intact | refused at 5 lines ("… of the type `struct_0_A` its term's type witness names") | — |

The two-edit battery (twoedit.py) finds the same in `f_fa__0__wf`, `f_fb__1`, `f_fb__1__wf` and `f_fra__2__wf`: 4 holes on y1 (te_y1.tsv).

**Cause:**
- `_ablated_texts` (11291/11296) blanks and bumps only the clauses of `alloc_struct_*`.
- `lint_contract_length_counts` (10959) pins its counts from every `alloc_*` and `zero_arr_*` method (`_ALLOC_LIKE_PREFIXES`, 10914).
- `alloc_arr_struct_struct_0_A` restates `len(member(loc(block_of(r), k), 1)) == 2`, so (1, 2) survives both ablations.
- The group therefore "reads no table", and `lint_witness_needs` (11363) accepts the dropped entry.

**Control:** y2/y2_control_no_arrays.c is the same unit without the local arrays (no `alloc_arr_struct_*`). It was only emitted, with the `silicon_timeout` hook; Silicon did not run on it. There the dropped entry is refused (M0 refused), and every two-edit mutant is refused (te_y2.tsv).

**Severity and status:**
- The base accepts M2 too. This is not a regression, and no verdict depends on it.
- It falsifies the j2 record's sentence (0064 item 17, line 1722) "a dropped entry or a dropped comment is a refusal, in a file with one structure type too (otherwise question 405's mutants pass again by deleting the witness)". It also falsifies the plan's Part W proof "an entry dropped … refused". **The record cannot be committed with that sentence as written.**
- Fix:
  - Include in `_ablated_texts` every allocation method that states `len(member(…))`: `alloc_arr_struct_*`, `zero_arr_struct_*`, and the row and matrix forms.
  - Or count a direct `len(member(<root>, k)) == N` (N ≠ 1) on a root's line as reading a table, without measuring it.
- On the corpora: 0 such holes (finding list under item 5). The shape needs two types with different counts at one member index plus a local array of one of them.

### 3. SHOULD-FIX: the record and the lint disagree on `pf_…__wf` heads (item 7)
**The disagreement:**
- Record (j2:1693): "A `pure` function's definition check (the `pf_…` method) is a method built from the function's parameters and is read like the others."
- The lowering writes the witness there: `wf_method`, lower.cpp:30470, also serves pure functions. il-analyst's self-test probe produced `method pf_one__0__wf(...) // cerastes:struct-types p_p__0=struct_1_B`.
- `lint_struct_witness` (11255) refuses a witness on any head that is not `f_` or `program_start`.

**What I ran:** pf/pf_entry.vpr, which is range_struct_pure_beside.c.c++20 with `// cerastes:struct-types p_a__0=struct_1_B` added to `pf_first__0__wf`. j2a and j2 both refuse it: "`// cerastes:struct-types` stands only on the head of a method built from a C function's parameters … not on `pf_first__0__wf`".

**Impact:**
- It fails closed, and no C program reaches it: there are 0 witnesses on `pf_` heads in the 11,287 regenerated and self-test files (strip.py).
- One of the two texts must change before M4.5f1 lifts structure pointers in `pure` functions. Right now the lowering emits text that the lint refuses.

### 4. NOTE: item 6 (c), the pointer-form rows over a bound local, is a lint admission and not a wrong-program risk
**What I ran:** boundsurvey3.py over 11,287 files, keywords assert, exhale, inhale, assume, invariant, fold and unfold.

**Rows over a local bound to a witnessed root's member** (the formal, or a single copy of it):

| Root | Row kind | Rows |
|---|---|---|
| formal with an entry | `assert`, pointer form | 3712 |
| formal with an entry | `invariant`, pointer form | 422 |
| copy of a formal with an entry | `assert`, pointer form | 230 |
| copy of a formal with an entry | `assert`, from 0 | 156 (130 `acc` rows; 26 non-`acc` `d_int` flag rows) |
| copy of a formal with an entry | `invariant`, pointer form | 45 |
| copy of a formal with an entry | `assert`, other | 25 |

**There are 0 `exhale`, `inhale` or `assume` rows over such locals.**

**A correction to the j2 record (note).** The 26 non-`acc` from-0 rows are all over copies of a witnessed formal, for example `v_s__1 := p_s__1` and `t__2 := loc(member(v_s__1, 0), 0)` in tests/memory/struct_array_copy_pointers.c.c23.vpr:166 (`… ==> loc(block_of(t__2), k).d_int`). None is over the formal itself (check5.py). j2's reader consults them because of lint-owner-3's copy branch. In those units the typed count equals the union, so no verdict moves: j2's lint and j2a's give identical problem lines on every corpus. The record's sentence "no real row of that form stands over a witnessed root's bound local" is true for direct roots only, and should say "no real row reads a count that the witness changes". The only `exhale` rows over bound locals are the scope exits of allocation or variable locals.

**Why that means no wrong program:**
- An `assert` adds no assumption. Example: part_w/e1e2f_nested_member_counts:300–307 are return-time pre-checks, "returns without owning `p->v`".
- Silicon's own exhale of the method's `ensures`, or of a callee's `requires`, checks again, and those counts are the lint-tied contract rows.
- Silicon checks an `invariant` at entry and on preservation before it assumes it:
  - A smaller count frames more cells out of the loop, which is sound; a body write there fails.
  - A larger count fails the entry check.
- A wrong count therefore costs a missed error category or gives a false alarm, never a verdict.

**Could an existing reader tie these rows?** None does. `method_len_facts` (it reads a method's `len(B) == N`, for example `len(member(p_p__0, 0)) == 2`) together with the binding `t := loc(member(p_p__0, 0), 0)` could tie `offset_of(t) + N` to N = 2, but that is a new rule (S9). I agree with question 438's default.

### 5. NOTE: item 6 (b) holds as described; the union still admits another type's count
**What I ran:** item6.py, on lint-owner-3's own `BoundLocalRowTests.member_case` fixture with j2's lint. p is a `struct S *` (S has 4 cells) and the unit also allocates U (8 cells); each row below is the from-0 non-`acc` rows written at 4, then at 8.

| Chain | Rows at 4 | Rows at 8 |
|---|---|---|
| direct formal | clean | refused |
| `c := p` copy | clean | refused |
| copy of a copy (`d := c`) | clean | **clean** (union) |
| a copy assigned twice | refused | refused |
| member of a member | refused | refused |

- A chain through a load keeps the union. I only read this (`witnessed_type`, 7943–7955): the field `v_ptr_struct_T` would type it, but the reader does not use it.
- Both admissions are equal to the base and fall under the record's "Every other chain keeps the union".
- I found no real from-0 non-`acc` row over a copy of a copy or a chain through a load (surveys above). The 26 such rows in finding 4 are over single copies, which j2 types.

### 6. NOTE: smaller points
- Entries added to the `hv_` ghost formals of a `__wf` head are accepted by the form rule (`witness_roots` lists every `Ref` formal). `witness_groups` ignores `hv_` roots. In the added-entry battery, 482 rows added such an entry; none of them made refused text clean. The record's list of what the lint does not do could name this.
- repoint-table.md row 2303 still says "swap to M8 | inferred". The orchestrator's ruling, its count and the code all leave it at M4.5e2 (two homes). The table text is stale.
- check.cpp 3107 and encode.cpp 15359 (`cerastes_old` as a quantifier's trailing argument) are read as question 248's, so M8. That reading is argued in the table, not settled by plan.md's row (d).

## Items: verdicts

### The plan's list
**The witness on formals the rows' walker would type differently: HOLDS (ran).** I emitted w/w1_shapes.c with j2a in both modes, using the `silicon_timeout` hook.

| Formal or global | Entry |
|---|---|
| `const struct S *` | `=struct_0_S` |
| `typedef struct S *SP` | `=struct_0_S` |
| `S_t *` | `=struct_0_S` |
| `typedef const struct S *CSP` | `=struct_0_S` |
| `struct S *f_res(...)` | `p_p__0=… res=struct_0_S` on the head and on `__wf` |
| `struct S **` | none |
| `int *` | none |
| bodiless declaration | entry |
| by-value `struct H` with a pointer leaf | `p_h__0_m0=struct_0_S` |
| `struct T *` (T has no array) | `=struct_1_T` |
| `program_start` | `GB_gt__0=struct_1_T GB_gs__1=struct_0_S GB_counter__sl__3=struct_0_S GB_counter__st__4=struct_1_T` |
| pointer global `gp` | none |

Both lints give the same 8 problems on this file, all pre-existing "`forall` outside the shapes" lines for `reads(**pp)`. The record's text matches the lowering.

**A method the search missed: HOLDS.**
- Read: lower.cpp has four `LMethod` sites with C formals: `program_start` (1865, inserted at 1998), `function()` (28053; the bodiless branch at 28145 and the bodied one at 28351 share `m`) and `wf_method` (30470). Every other construction is `alloc_*`, `zero_arr_*`, `copy_arr_*` or `alloc_struct_*`. emit.cpp has one `method()` emitter.
- Ran: strip.py found 0 witnesses off a `method ` line.

**The stripped comparison: HOLDS (ran on all files, not a sample).** strip.py is my own script, independent of stripcmp.py; it compared base/regen and base/vir with j2a's.

| Corpus | `.map` | `.vpr` identical | witness comment only | otherwise | new files |
|---|---|---|---|---|---|
| regen | 7631 equal | 6194 | 1437 | 0 | 24 (the six tests) |
| VIR | 3631 equal | 2905 | 726 | 0 | 26 (13 `e1e2w_*` cases) |

The regeneration was `regen_vpr.py` at -j 24: 7643 expected, 7643 written, 0 missing. The VIR self-test gave 3644 / 586 / 0 problems.

**The battery reproduced: HOLDS (ran).** All with `--base`; 0 regressions in every row below.

| Class | Scope | Mutants | Clean (new) | lint-owner's figure |
|---|---|---|---|---|
| witness-entry-renamed (VIR) | contracts | 280 | 157 | 279 / 157 |
| witness-type-bogus (VIR) | contracts | 1788 | 852 | 1787 / 852 |
| witness-entry-dropped (VIR) | contracts | 360 | 125 | 360 / 125 |
| witness-comment-dropped (VIR) | contracts | 1607 | 781 | 1606 / 781 |
| ensures-false (VIR) | trusted, cap 30, seed 1 | 9038 | 1018 | 9024 / 1017 |
| count-restated (VIR) | trusted, cap 30, seed 1 | 1692 | 71 | 1688 / 70 |

- The +1 file is il04's case.
- ensures-false by kind: `alloc_struct_` 0 of 4252, `program_start` 0 of 1836.

**The plan's named proof, on the 25 two-type units** (12 `lint_two_types_*` regen files and 13 `e1e2w_*`), trusted scope:

| Class | Mutants | Clean |
|---|---|---|
| ensures-false, `alloc_struct_` | 350 | 0 |
| ensures-false, `program_start` | 430 | 0 |
| ensures-false, `f_` | 86 | 81 (all base-clean) |
| count-restated, `program_start` | 238 | 0 |
| count-restated, `f_` | 40 | 4 (all restated as 1, admission 6) |

- 0 regressions. The contracts scope on these units **timed out** at my 280 s limit, with no output.

**Extended to classes the lint-owner did not run:**
- (i) All six witness classes on the witnessed regeneration files, contracts scope: 0 regressions.
  - ref-bogus 0 of 5706 clean; doubled 0 of 5706 clean.
  - renamed 614 of 1034, bogus 4243 of 5706, dropped 442 of 684, comment-dropped 4010 of 5359 clean.
- (ii) **A two-edit class** (twoedit.py: a root's counts restated to another count the allocations state, with and without that root's entry). A hole is M1 refused and M2 clean.

  | Corpus | Mutants | Holes |
  |---|---|---|
  | VIR | 3027 | 0 |
  | regen, 422 of the witnessed files (**timed out** at 600 s) | 3637 | 0 |
  | targeted: the 74 uncovered candidate roots | 316 | 0 |
  | files with a count on `member(p_…, k)` in a line that also loads; 107 of the 109 were already covered | 28 | 0 |
  | x1, x2, x5 | — | 0 |
  | y1 | — | **4 (finding 2)** |

  A first rerun on 10 candidate files also timed out at 600 s with no output; the targeted run replaced it.
- (iii) The added-entry class (item 3).

**Whether any admission got wider: HOLDS for the corpora; finding 1 lies outside them.** cmp2.sh is my own CLI set difference, independent of lintcmp.py; base against j2a over j2a's own outputs:

| Corpus | Files newly refused | Lines gone |
|---|---|---|
| VIR | 0 | 20 (4 files) |
| regen | 0 | 60 (12 files) |

- The 16 files are the two-type global units, all named.
- The 80 gone lines carry three messages only: 32 "length facts … not followed by its row group", 32 "the first row is not the value permission", 16 "read by no table's run".
- j2 against j2a (cmp3.sh): identical problem lines over regen, VIR and the x probes. This reproduces lint-owner-3's "no real file changes". I did not reproduce its 211/0 count.

**Question 357's boundary: HOLDS.**
- Read: the hunks touch `lint_globals` (the table switch), `bound_locals`, `_len_member_facts`, `lint_contract_length_counts`, the witness functions, `_lint_vpr_variants`' combine, `_lint_vpr_once`'s table load and `lint_vpr`. No guard, amount or kept-flag rule is among them.
- Ran: no gone line is a guard, amount or kept-flag message.

**The fixtures edited by hand: HOLDS on a sample (ran).** I re-emitted 5 of the 26 sources with j2a: G2.cpp, p1.c, e1_two_sarr_explicit.c, v1c_reassign_fill.c and qq03_348.c. Every head's (name, witness) equals the fixture's. edg-backend report 5 covers all 26 at j1; I read it.

### The eight added items
- **Item 1: DOES NOT HOLD. Built (finding 2).**
- **Item 2: DOES NOT HOLD. Blocking (finding 1).**
- **Item 3: HOLDS (ran, on j2a's lint = lint34).** addedit.py added an entry `root=T`, for each declared T, to each root that had none (Ref formals and results that are not structure pointers, including `hv_`; `GB_` globals that are not structure-typed), alone and together with a count restatement of that root.

  | Corpus | Entry added alone | Added entry + restatement |
  |---|---|---|
  | VIR (176 files) | 639 mutants: 638 clean, 1 refused | 144 mutants: 101 refused either way, 43 clean either way |
  | regen (513 files) | 2348 mutants: 2324 clean, 24 refused | 508 mutants: 360 refused either way, 132 clean either way, 16 clean without the entry and refused with it |

  - **"Refused without the entry, clean with it": 0.** An added entry only narrows.
  - Read: the four places an entry is read.
    - `authoritative`: an entry restricts the runs.
    - The per-fact reader: `by_type[t] | others` is a subset of `pinned`.
    - `lint_globals`: `{t}`'s tables are no wider than the run's own for runs that hold t. A run without t has the group excluded by `authoritative`. The run then reads further into `program_start`, which is legitimate.
    - `lint_witness_needs`' candidate filter: an entry skips the check that would require one. Ran: it never made refused text clean.
  - j2's `witnessed_type` (an entry gives a single count instead of the union, or a refusal) was read, not run.
- **Item 4: clean (ran).** `fn/req7.vpr`, range_struct_pure_beside.c.c++20, adds `&& (len(member(p_a__0, 0)) == 7)` to `pf_first__0`'s `requires`. No allocation states 7, and the formal is a pointer to int. Base and j2a are both clean: **no rule decides**, because no reader looks inside a `function`. That is acceptable: Silicon checks a function's `requires` at each application and its body against its `ensures`, so a wrong count is a failed check, never an assumption. An `ensures` variant broke the file's map and `decreases`; it is kept only as fn/ens7_BROKEN_decreases_dropped.vpr and decides nothing.
- **Item 5: HOLDS (ran).**
  - The mechanical split (split.py) of j2a's clean witness mutants: a candidate states a count directly on `member(<root>, k)` with N > 1, the line loads nothing (`.v_ptr_`, `hv_`), and the method is not `program_start`.

    | Corpus | Candidates | Verdicts |
    |---|---|---|
    | VIR | 58 (15 comment-dropped, 28 renamed, 15 bogus) | each opened against its root's two-edit rows: 0 holes |
    | regen | 196 | 0 holes (84 from te_regen, 112 from the targeted run) |

  - Joined back (check5.py): the 43 distinct candidate roots of VIR and the 154 of regen all have two-edit rows; none is left undetermined. te_t.tsv holds the 74 roots the first regen run missed.
  - The verdict is "0 holes among the restatements the unit's own allocations allow": many units state only the counts 1 and 2.
  - split.py counts body lines as a direct count, but the two-edit battery restates only `requires` and `ensures` rows. Body rows are covered only by finding 4's survey.

  - On VIR, every candidate root's restatements are refused with and without the entry, or clean either way. The clean ones are restated as 1 (admission 6), or as 4 in `f_*__wf` of `struct T { struct W v[2]; }`, which is admission 4, the (index, count) key.
  - Example opened by hand: `e1e2e_rrcall_t_alias` `f_g__0`, renamed T→W. W and T both state 2 at member 0, so the rename changes no count.
  - Reconciliation: analyze_clean.py on my VIR mutants gives the lint-owner's 184 "state a count" (50, 84, 50). My 58 is the briefing's narrower split, which leaves out `program_start` and lines that load. te_vir.tsv restates the rows of every witnessed root of every method in the VIR output and finds 0 holes, but I did not join the 184 list to it one by one.
- **Item 6: holds for (a) and (b); (c) is a lint admission only (findings 4 and 5).**
  - (a) Built as the j2 record says, including the single copy of a formal (lint-owner-3's tightening).
  - The twins refuse what they claim: j2's full `test_lint_viper.py` ran 1471 tests, OK. `test_lint_mutate.py` 33 OK, `test_lintcmp.py` 12 OK.
- **Item 7: mostly holds.**
  - Every refusal the record lists exists in the lint: no entry where a table is read; an alloc-less type where a table is read; a root named twice; an undeclared root; a non-`Ref` root; a malformed entry; the comment off a C-built head; "no single table's run".
  - The lint refuses one thing the record allows (finding 3).
  - One sentence of the record is false (finding 2).
  - The 433 combine refuses verified programs (finding 1).
  - The admissions in "What it does not do" are each no wider than the base by the batteries above. Two are not listed: the copy-of-a-copy union (covered by "every other chain") and entries on `hv_` formals (note 6).
- **Item 8 (question 429): HOLDS (ran on the Mac).**
  - tokdiff.py paired every removed and added line of `git diff 8ae0d0f2 refs/tmp/e1e2f-edg01` (49 lines) and of `git diff e1e2f-il02 e1e2f-il03` (14 lines). Each pair differs only in one session token inside a C string literal: 48 M4.5e2→M8 and 1 M4.5e2→M4.5e4 (line 15690, question 397) in encode.cpp; 14 M4.5e2→M8 in check.cpp.
  - No condition changed: no other token differs; no code compares these strings (`git grep`); no `expect:` line names them.
  - Every literal ruled two homes, unnamed or staying is unchanged in the snapshot, checked at its line: encode.cpp 2303, 8232, 8234, 13792, 13807, 14551, 14552, 1569, 1728, 2433, 4987, 14023, 14567, 178, 5758, 8136, 10032; check.cpp 2039, 2874, 2875, 5998, 2845, 2868, 4285, 4710.
  - Each swap was compared with the table "Where each form deferred to M4.5e2 lives now" in plan.md as the session's own context shows it (the version that still says "M4.5e5 across the seam" in row (b)). The orchestrator's later edit of row (b) touches no re-pointed form, since no token went to M4.5e5. Notes in finding 6.

## Closing questions
- **A wrong program that verifies:** none found.
  - x5_wrong fails its postcondition as it should; x1, x3, x4, x6, x7 and y1 verify, and they are correct programs.
  - x2 gave a `lifetime` error ("uses `p->q` after the object it points to may have ended") that I did not examine. It fails closed.
  - y2 and w1 were only emitted, not verified. Findings 2 and 4 are lint admissions equal to the base; no Silicon verdict rests on them.
- **Internal errors:** none.
  - rc 3 came only from the `silicon_timeout` hook.
  - x8 had rc 2, a front-end error in my own probe (EDG #3605, "attribute cerastes::invariant requires an iteration statement"): I used the macro wrongly.
- **Rejected forms that are accepted:** none seen. `static struct T gtt[2][2]` was rejected with the question-363 diagnostic.
- **Trusted text that is unsatisfiable, states a pair twice or states a fact not true of C:** Part W changes no trusted text. Every `.vpr` is byte-identical to the base after the head-line comment is removed, and every `.map` is identical.
- **Not read:**
  - selftest_cases39.inc (410 lines), beyond its outputs.
  - Five of the six new tests; I read lint_two_types_atoms.c.
  - The doc pages, encoding.md §6, and the box_lane.sh, bootstrap.sh and check.sh diffs.
  - lint_mutate.py and lintcmp.py beyond `generate`, `count_positions`, `judge_file` and `load_lint`.
  - test_lint_viper.py beyond item 6's delta and `BoundLocalRowTests`.
- **Not run:**
  - The contracts-scope battery on the two-type units (timeout).
  - The full two-edit sweep of the regen (timeout at 422 files).
  - lint_mutate on j2's lint. Its `lint_viper.py` gives problem lines identical to j2a's on every corpus I have, and the battery mutates `requires` and `ensures` only.

## Standing checks
- **No `inhale`, `assume` or `axiom` was added.** This follows from the stripped comparison: every `.vpr` equals the base once the head-line comment is removed, and the 24 new regen files and 26 new VIR files are the new tests and cases. The lint's tag rules ran clean on all of them.
- **Must-fail twins.** The new rule has must-fail twins: the self-test's `_fail` cases (`e1e2w_two_globals_wrong_value_fail`, `e1e2w_defined_two_formals_wrong_claim_fail`) and `tests/memory/negative/lint_two_types_*`. I only read their names and the test-mutator's runs (report 3 and 4); I did not run them.

## Session claims I did not reproduce
- The lintcmp over the twelve stale corpora: 0 lines gone, 6,017 files newly refused.
- The runs R2b and the loaded-restated class.
- row-dropped, row-doubled, clause-regrouped and clause-regrouped-equiv on the full VIR set. I ran row-dropped and row-doubled on the 25 two-type units only.
- Question 430's count, "0 groups read a table"; only the item-4 probe was run.
- Question 432's count, and lint-owner-3's 211/0 count.
- `rejections.py --base` for Part W and for the re-pointing (question 429): read only.
- The six tests' runs on the box (test-mutator reports 3 and 4).
- il-analyst's five conditions and its two lowering mutants.
- `lintcmp.py` itself: its numbers were cross-checked only by my independent cmp2.sh, not run.

## Probes (lane audit, build/audit-LW/)
- **Probe programs:**
  - x/ (x1–x5) and x2/ (x6–x8; x8 is malformed): the extra class.
  - y/y1_arrays_beside.c: finding 2, with M0_dropped.vpr, M1_restated.vpr and M2_restated_dropped.vpr. y2/y2_control_no_arrays.c is its control.
  - w/w1_shapes.c: the lowering probe.
  - fn/: item 4. pf/pf_entry.vpr: finding 3. fx/: the fixture sample.
- **Base and j2 copies:** base/ is the 8ae0d0f2 lint; j2/ is the j2 lint and tests.
- **Generated corpora:** regen/ and vir/ are j2a's regeneration and self-test output; wvir/ and wregen/ link to their witnessed files.
- **Scripts:** runx.sh, lint2.sh, perrun.py, strip.py, cmp2.sh, cmp3.sh, twoedit.py, twoedit_t.py, addedit.py, split.py, loadlines.py, boundsurvey{,2,3}.py, item6.py, mkhole.py, more.sh, fx.sh, check5.py. analyze_clean.py is a copy of the lint-owner's.
- **Outputs:**
  - Two-edit: te_vir, te_regen, te_t, te_load, te_x, te_y1, te_y2 (.tsv).
  - Witness classes: wm_vir.tsv, wm_regen.tsv. Other batteries: r1b_vir.tsv, two_trusted.tsv.
  - Added entries: add_vir.tsv, add_regen.tsv.
  - Splits and surveys: split_vir.out, split_regen.out, split_regen2.out, boundsurvey{2,3}.out.
  - Comparisons: cmp{vir,regen}.*, c3{vir,regen,x}.*.
- tokdiff.py ran on the Mac. It is at /private/tmp/claude-501/-Users-mattborland-Documents-cerastes-cerastes/59333985-63e6-42e0-8d0a-b22a69613bb1/scratchpad/lw/tokdiff.py and should be copied with the probes.
