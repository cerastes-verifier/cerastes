# test-mutator-b report 1 (S11 session 1): Part B's tests written and pre-registered

**Outcome.** 15 new test files `tests/memory/heap_loop_null_root_*.c` (7 positives, 8 twins under `negative/`), both modes,
pre-registered in `S/test-mutator-b/prereg.md`. **No verifier run yet** (not run: every outcome in the table is a prediction).

## What is checked without Silicon [R]
- `python3 scripts/run_tests.py --check-headers`: 10988 of 10988 ok.
- All 15 compile with clang-21 and gcc-16 in both modes, `-Wall -Wextra -Werror`, `__CERASTES__` undefined.
- `frozen/a1` (checksums OK) accepts all 30 (file, mode) pairs with no diagnostic (hook `silicon_timeout`).
- c23 Viper of every file (`S/test-mutator-b/vpr-a1f/`): each has a `block_of(..) != block_of(..)` between two roots, none with a
  null antecedent, so each file reaches a site 19b changes (`alias_both`: a site whose meaning 19b does not change).

## The files
| file | expect | 19b site / what the twin pins | predicted on `a1` |
|---|---|---|---|
| `heap_loop_null_root_param` | verified | parameter token place (spike r1) | permission L22 |
| `heap_loop_null_root_local` | verified | pointer-local token place beside a parameter (r2), a field carried | permission L31 |
| `heap_loop_null_root_two_nulls` | verified | beside a null local and a null parameter (r2b) | permission L28 |
| `heap_loop_null_root_array_member` | verified | `char` array member: the pairwise guard of two heap array places | permission L22 (+L26?) |
| `heap_loop_null_root_assigned` | verified | the null root is assigned in the loop (`hb_`) | permission L27 |
| `heap_loop_null_root_alias` | verified | two roots one block beside a null root: one token place | permission L23 |
| `heap_loop_null_root_loaded` | verified | roots read through a pointer | permission L24 |
| `negative/..._param_kept` | permission L30 | callee keeps the block: back-edge row | permission L25 |
| `negative/..._local_wrong` | check L37 | false check on the carried field | permission L31, check L37 |
| `negative/..._local_never_freed` | leak L40 | borrowed block never freed | permission L31, leak L40 |
| `negative/..._two_nulls_dropped` | leak L40 | block dropped per iteration: the back-edge leak row beside null roots | permission L28, leak L40 |
| `negative/..._array_member_past_end` | out-of-bounds L26 | precondition one wider | out-of-bounds L26, permission L22 |
| `negative/..._assigned_freed` | permission L32 | block freed through the formerly null root | permission L27 (+L30?) |
| `negative/..._alias_both` | permission L26 | one block, two roots, both non-null, token needed twice | **permission L26, and it stays** (no null root: the conjunct is the old one) |
| `negative/..._loaded_wrong` | check L30 | false check, loaded roots | permission L24, check L30 |

UNSURE (details in prereg.md): the loaded-root program and the carried field of `local` are not in spike 4, so either could fail
for another reason; `array_member_past_end` must report out-of-bounds alone.

## Choices to know about
- The "`char` or array variant" is a `char` array MEMBER of a structure: a `char` buffer local (`malloc(n)`) already has the null
  test (audit H1), so it would not exercise 19b.
- `alias_both` behaves the same before and after, so it is not evidence that 19b was built.
- If T-B adds the cell-place-against-array-part site (the il-analyst's constructed program), it needs a pair of its own: not written.

## What needs running (with the slot)
1. Before column: the 15 files on `frozen/a1`, 30 verify runs, `--jobs 1`, about 4 minutes by Part A's per-file times.
2. Optional, recommended: Silicon on `S/test-mutator-b/oracle/*.new.vpr` (15 runs, c23): the same Viper with spike 4's hand edit, a
   check of the `expect:` column before Part B's binary exists (the hand edit is not Part B's code, so it is a prediction check only).
3. After Part B's freeze: the 15 files once on it (30 runs).

**Decision needed:** only the slot (and whether to run step 2). Steps 1 and 2 are separate batches of at most 30 each.

---

## Addendum (00:02 UTC): T-B's fourth site, and the "before" column of all 21 files

**Outcome.** Six more files, pre-registered before their run. All 21 files ran once on `frozen/a1` (checksums OK), both modes,
`--jobs 1`: **on a1 every positive that needs 19b fails with `permission`; the control, the false alarm and `alias_both`
pass, as predicted**. The outcomes that differ from a prediction are listed below. No `expect:` line was changed. The slot
is given back; no process of mine is left.

| batch | UTC | harness totals [R] | log |
|---|---|---|---|
| 15 files | 23:52:32 to 23:59 | 34 passed, 28 failed, 0 skipped; native-ok clang 14, GCC 14 | `S/test-mutator-b/before-a1.log` |
| 6 files | 00:00:07 to 00:02:14 | 20 passed, 8 failed, 0 skipped; native-ok clang 6, GCC 6 | `S/test-mutator-b/before2-a1.log` |

New files (`tests/memory/`, prefix `heap_loop_null_root_`), errors on a1 identical in both modes [R]:

| file | expect | on a1 |
|---|---|---|
| `beside_part_param.c` | verified | permission L22 (the write of `*x`) |
| `negative/..._beside_part_param_wrong.c` | check L29 | permission L23, check L29 |
| `beside_part_local.c` | verified | permission L30 |
| `negative/..._beside_part_local_wrong.c` | check L36 | permission L30, check L36 |
| `receiver_nonnull.c` | verified | passes |
| `negative/..._receiver_false_alarm.c` | permission L35 | passes (the false alarm, stays) |

First batch [R]: positives fail with `permission` at the call only (alias L23, array_member L22, assigned L27, loaded L24, local
L31, param L22, two_nulls L28); `alias_both` passes (L26, as before 19b). Twins: array_member_past_end permission L22 +
out-of-bounds L26; assigned_freed permission L27 + L32; loaded_wrong permission L24 + check L30; local_never_freed permission
L31 + leak L40; local_wrong permission L31 + check L37; param_kept permission L25 + L30; two_nulls_dropped permission L28 + leak L40.

**Differences from the predictions.**
1. `assigned_freed` also reports the back edge on a1:
   `...:32: error: permission: an iteration of this loop ends without the permission to `q->bal` that it began with`.
2. The two `beside_part_*_wrong` twins also report the check on a1 (I predicted the write alone). Full error lines:
   `beside_part_param_wrong.c:23: error: permission` (the write of `*x`) and `:29: error: check: this `check` may not hold`;
   `beside_part_local_wrong.c:30` and `:36`, the same two categories. Full text in `before2-a1.log`.

**Corrections.**
- Report 1 said `array_member` exercises the pairwise guard of two heap array places. It does not: on a1 only the call fails (L22),
  the store (L26) is not reported, which agrees with il-analyst-b report 1 (`d_part_beside_part.c` verifies on a1). I corrected that
  file's `Pins:` comment (one line). **No test of mine needs the null test at the part-against-part site**; if the mutation lane
  reports it as a survivor, the reason is that the conjunct is already provable there (member blocks told apart by their parents;
  [I] that no program can need it).
- `receiver_nonnull.c` is `p28/e_control.c` with the parameter `c` and its `requires` removed: the parameter is unread there and
  `native-ok` (`-Wextra -Werror`) rejects it.
- The six files: check-headers 10994 of 10994 ok, native compile ok, no diagnostic from `a1`.

Nothing is needed from you now. Next for me: the 21 files once on Part B's frozen binary.
