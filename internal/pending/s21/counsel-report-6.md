# Counsel 3: before the row's close

**Proceed after the changes.** Four answered, none sent back.

## 1. Drafts
**Blocking**
1. **Two runs were unfinished.** M2 had no second report; its log shows passes for only some of the four new files. `late.log` had 10 of 14, all exit 1 `permission`; open: d05_st_body_late, g6_freed, g7_two_freed, g7_two_rev_freed. Close after both and rewrite "Not measured". A `verified` is the owner's at once.
2. **The last code commit will not be `80464ef1bb`.** Four new test files are not committed, and the handoff counts S15's tests-only `e02a6c4aa1` as its last code commit. Commit them first; that hash goes in status, handoff §1, notes (twice) and the message.
3. **Status title and first bullet: "is refused now".** True on `s21` only. Add: `main`, also as pushed, accepts it until the joined tree is in. Same clause in handoff §3.
4. **Notes, inverse tool "and the same for the self-test's files".** Against the base it refuses two: `mb_beside_heap_lit.vpr`, `mb_beside_heap_ro.vpr` (`orch/unlive-r5-base-st.log`; comment lines, 2304). Name them.

**Should fix (status)**
5. "a wrong program that only the row at the end of a body catches" contradicts "No program was found whose body does something wrong". Its body is right, its claim false: say "a false claim".
6. "Such a read is a `permission` error now": three false claims that verified end in exit 3 (Audit R on r2, N1).
7. "What a user can lose" omits a claim that reads a cell of a *later* claim (way out: write that one first). "such an owner" reads as F5's; it is any that is global or whose address is taken.
8. "mutants of the five long tests": three are must-fail. Add: no C++20 mutants but for the two `.cpp` tests.

## 2. Plan §8
E4, E21, F5 are built; E9, F3, F4 have their home in `m8.md`, "From S21". Gaps:
- **End-to-end line** (plan l. 495): the approved plan is amended on `m4.8`, not here. Put the text in `notes/s21.md`; the last session enters it in §8 and in M4's status item: "F3's pin stays a false alarm (2312, M8). S21 is shown by `lit_heap.c`'s form (`heldgroup_loop_literal_pointer_read.c`), `owning_field_loop_taken_data.c` with `_dfree`, and `g9_range_guard_plain.c` = `permission`."
- `m4.8-triage.md` section 12 still homes E9, F3, F4 in S21; step 5 builds M8's list from it. Add "*Corrected (S21)*", as M4.8 did at F22.
- `m8.md`, E9: no program named. Add `internal/pending/s21/e9/`.
- `plan.md` l. 166 still gives the row F3, F4 and E9.

## 3. What the join lacks
- **Conflicts with the row's final commits** (my text merge, nothing built): `scripts/lint_viper.py` with `m4.8`, in `_lint_vpr_once` (`unrewritten = src` against `written`, `written_decls`: keep both); `test_lint_mutate.py` with `s15`, `s19`, `m4.8`; `lint_mutate.py` with `s19`, `m4.8`; `test_lint_viper.py` with `s19`; `selftest.cpp` with `s19`, `s20`, `m4.8`. `lower.cpp` and `check.cpp` merge clean with all five.
- **Shared functions not listed:** `written_atoms` (S15 too), `loop` (S20 too). In `check.cpp`: `owning_member_read`, `taken_owner_field`, `loop_atom_sites`.
- **Item 7 never saw the other branches' tests.** By a text scan one has an atom that reads memory: `m4.8`'s `owns_block_invariant_cond_site_leak_wrong.c` (`*pp`). Run it on the joined tree; a changed `expect:` is the owner's.
- **The false claim with S15's form does not exist yet.** Recipe: `const_mem_loop_owns_guard.c`, guard `a[0] == 0 ||` over a held range, `a[0] == 1`, `c` at an object not held; member and array part.
- Owed to step 4: mutants of the three long must-fail tests.
- "Stay open: none that is known": add the exit 3 forms (`m03_rng`, `n06_merged_lost`, `l1_reads`).

## 4. The full check
Said in status (title, "Not run"), notes, handoff §1 and §3, `plan.md`, the tool's commit; nowhere as passed. Only the hash is wrong (finding 2).

## Checked
State log, drafts, record 0087, the plan, M2's report 1, Audits R to R4, branch diffs. No existing test changed since `1a51161637`. **Unverified:** audit runs, suite totals, timings. **Needs:** M2's second report; the last four of `late.log`.
