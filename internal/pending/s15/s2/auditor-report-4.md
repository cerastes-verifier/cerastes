# Audit GL2 (Opus): the lint of the read-only structure, snapshot 875773d538

`$S/audit-gl2` = here. Lints: new = 79024d94 (`gl2-wt`), "C3" = dc0364ec (Commit 3's, `$W/scripts`). Silicon: the pinned jar through `memrun`, one at a time. [R] = output I produced; [I] = inferred.

## Verdict
**Two blocking points.** B1: the new lint accepts a file that Commit 3's lint refused and in which a wrong claim (a read outside an array member) verifies; it also loosens files of an OLDER kind. B2: it refuses two tests of the snapshot itself, so `check.sh` would be red.
The group, the one liveness row, the leaves, the return and call rows, and the places where a text is assumed outside `__wf` all held.

## Blocking

**B1. The facts row's exemption drops record 0064 item 17's check of the witness entries** (`lint_viper.py:21332`, `:21352`; briefing point 6). In a file with any `cerastes:read-only-global` tag (a `const` ARRAY's too), the facts row is no longer read for its witness, so a dropped `// cerastes:struct-types` entry, or one naming a type the file does not declare, passes. Without the entry, question 380 compares a member length with EVERY allocation's counts, not with its own type's.
Files `struct Q {int n; int a[3];}` and `struct R {int n; int a[5];}`, global `M` of type Q; edit: `M`'s entry dropped, its member length 3 -> 5 in all rows, elements 3 and 4 zero:

| file (`edits/`) | C3 | new | Silicon |
|---|---|---|---|
| `oobHM-5-dropped.vpr`: `M` MUTABLE beside a `const` array (an older kind of file) | refused (2: "no type witness entry names `GB_M__0`") | **clean** | **verifies** `M.a[i]`, i == 4, as 0 (6.5 s) |
| `oobHK-5-dropped.vpr`: `M` a `const` structure, read by a holder | refused (35, the shape) | **clean** | **verifies** `M.a[4] == 0` (7.0 s) |
| the same two, entry kept | refused | refused (question 380) | - |
| `oobHM-5-bogus.vpr`: the entry names `struct_7_Q` | refused | **clean** | not run |
| unedited `c/oobHM.vpr`, `c/oobHK.vpr` | - | clean | fail at the bounds row, as they must |

The project's own mutator says it: `lint_mutate.py --new <new> --base <C3>`, `witness-*` classes, on `c/twoold.vpr` and `c/oobHM.vpr`: **4 regressions** (`witness-comment-dropped` 2, `witness-type-bogus` 2). The lint-owner's "no existing file changes" is true of verdicts on unedited files only: no file of the base or of Part G1 has both a tag and a witness entry for a global, so his base run could not show it.
In proportion: an entry that names the OTHER real type (`=struct_1_R`) with that type's length passes both lints (an older admission), and the fault needs two errors in the lowering at once. But this is a check the lint had.
**Fix, tried in memory (`a14.py`):** keep the exemption, and require in such a file an entry for every global with a `len(member(..))` atom in the facts row. It refuses all the dropped edits above; real files: all 132 such globals in the tagged files have an entry (`a13.py`). It does not refuse the bogus type: a real file (`const_stat_struct_constexpr.cpp`) names a type without an allocation, so either list that or compare with the declared types. Add a tagged file to the `witness-*` mutation tests.

**B2. The lint refuses correct emitted files, two of the snapshot's own tests among them** (fail closed, not unsound). New lint over the 109 files of the `const_stat_*` tests: 14 reports in 4 files [R: `cross-new-g2.txt`]:
 - `const_stat_struct_two_pointers_result.c` (both modes, lines 190-195) and `const_stat_struct_blocks.c` (both modes, line 640).
 - Causes: (a) `RO_STRUCT_OTHER` (`:24433`) knows a name, `loc(GB_x(), 0)` and an address of the SAME block, not a member's cell or an element of another object; (b) `ro_struct_wf_row` (`:24468`) does not know a parameter's member, `loc(member(p_p__0, 0), 0)`.
 - 34 probe programs (`c2/`): 2 refused by the encoder as documented, 32 emitted, **20 refused by the lint**: two `reads` lends of `&P.x` with another structure's member, a mutable or local structure's member, an array element or a nested member; `r == p->x + Q.x` with `p` a structure pointer.
 - **Commit 3 has the same gap for a scalar** (landed): `two(&S, &M.x)`, `&l.y`, `&T[1]`, `&l[1]`: 8 of 11 probes (`c3/`) refused by both lints. No test has one, so nothing is red.

## Should fix

**S1. The `__wf` implication rows take any two ghosts** (`ro_ghost_implication`, `:24491`; `ro_struct_wf_row`). A condition that starts `(((block_of(` is accepted unread, and neither form ties the ghosts to the condition. `edits/wfbad-guard.vpr`: `ensures 100 / (K.n - 5) >= 0` with `K.n == 5`; one added row, (a true bounds guard) `==> (hv_g0_m0_post == hv_g0_m1_post)`, i.e. 5 == 6. New lint clean, **Silicon verifies** (2.4 s); without the row it fails at the division [R]. Also clean: `(((..) || true)) ==> ..`, `(loc(GB_h(), 0) == loc(GB_h(), 0 + 0)) ==> ..`.
Not blocking: `requires false` in a `__wf` is clean in both lints (the S9 admission, `internal/notes/s9.md:142`). But the rule's docstring calls itself the ghosts' only check. An exact rule fits every real row: a guard row equates the pre and post of ONE ghost (30 of 30, `a18.py`); in an `(A == B)` row a structure ghost's own leaf address is A or B (16 of 16, `a19.py`).

**S2. The pointer ghost's row: any count** (`ro_ghost_pointer_row`, `:24505`). Its docstring says that the row contradicts no value row. It can: `edits/ptrleaf-208-1-1.vpr`, `len(member(h, 1)) == 1` for 4 beside `h == loc(GB_M(), 0)`: clean, **verifies** the same division by zero (3.1 s) [R]. Question 380 stops only counts that no type of the unit has.

**S3. `ro_contradicted_value` (Audit GL's S2): narrow it, else remove it.** As written it is not worth it.
 - It refuses the correct lowering of a wrong user program (`requires(K.n == 6)`), the natural must-fail test for `precondition`.
 - It stops one spelling: `!= 3`, `> 5`, `(L == 6) && true`, `((L == 6) ? 1 : 0) != 0`, `L == L2` and `false` are all clean in a `requires` [R: `a7.py`].
 - A false `requires` is the user's; every caller proves it.
 - Narrow form: refuse the row only where its map entry has the position of the group's rows (the function), not of a clause. In `contra_req.vpr.map` the group is at 7:6 and the user's row at 8:5 [R], so the lowering's own stray row is still caught and the test is possible. If it goes: list `ro-clause-value-added` in a `requires` as a survivor by design.

**S4. A length in `program_start` alone is compared with no type** (older for a mutable structure, now also for the `const` one). `edits/oobK-5.vpr`: entry KEPT, no function but `main`, length 5 for 3: clean, **verifies** `M.a[4] == 0` (5.7 s); the mutable twin `oobM-5.vpr` is clean in both lints [R]. With a holder question 380 catches it. Fix: question 380's comparison on `program_start`'s facts row too.

## Notes
- N1. A clause may hold `len(member(K.., k)) == N` bare (`:24374` runs for clauses too); no clause writes it. With an allocation question 380 judges the count; without one, `== 2` in a `requires` is clean.
- N2. `ro_alias_split` takes any one `loc(..)` term as a side, and `if (v == L.v_T) { }` passes by the general path. An empty split assumes nothing: harmless.
- N3. A loop's `!(true ? A.d_T : false)` is clean; an invariant is proved.
- N4. A row about an ELEMENT's ghost (`hv_e0_pre == 5`, `hv_e0_post != 0`) and `res == 5` in a `__wf` are clean: the S9 admission. The rule's text should say that it covers `hv_g` only.

## The brief's points
1. **Liveness: held.** 783 edits (own block, each member's block, `block_of(..)`, `parent_of(..)`, `-2`, nested member, `forall`, guarded, conjoined to a leaf row or to the facts, in a mutable global's row, in `__wf`; `program_start`, `requires`, `ensures`, loop): all refused.
2. **Leaves: held.** 743 row edits on two files and 761 on 26 test files: refused, but 11 value edits in `program_start` of blocks that no other method states (0041 item 3's admission, as before). A CONSISTENT wrong value, null or dropped leaf in all places is clean, by the same admission; a consistent wrong length is B1 and S4.
3. **`__wf` values: held** (another value, a second one, no leaf, a mutable object's, reversed, conjoined, a range without the value). Older files: only stricter, 0 reports on the base. Open: S1, S2.
4. **Empty splits: held** (`&&`, `!=`, a body, an `else`, a second statement: refused). N2.
5. **Audit GL:** S1, S2, S3, S4 (the `res := loc(block_of(L), ..)` form), N1 closed: of its 352 edits 9 changed, all from clean to refused, none the other way. N2, N5 read in the code; N4: no empty fragment is left. S2's worth: S3 above.
6. **The exemption:** B1.
7. **`lint_mutate.py`:** each class does what it says; for 26 classes on 4 test files I checked that a rule of record 0075 or 0078 kills every mutant, not the position map (`a17.py`). All `ro-*` classes, sampled, both scopes, 9 other files: 0 clean. Missing: a class for the implication rows and the pointer ghost's row (S1, S2), a tagged file under `witness-*` (B1).
8. **The two lints crossed:**

| files | new | C3 |
|---|---|---|
| base `vpr` + `st`, 22,755 | 0 | 0 (Audit GL's run of the same file dc0364ec; mine was stopped) |
| Part G1's `vpr` + `st`, 5,658 | 0 | 0 |
| Part G2's `vpr` + `st`, 5,706 | 14 in 4 files (B2) | 115 files, each with a structure block |

(One "no MANIFEST" notice for each `st` directory apart.) No unedited file of the base or of Part G1 changes its report.

## Not reached
The two whole lint suites (yours, running). Silicon on `oobHM-5-bogus`. Loop snapshots and lend amounts over a member's block beyond the mutator's classes. C++ files but the one `constexpr` test.
