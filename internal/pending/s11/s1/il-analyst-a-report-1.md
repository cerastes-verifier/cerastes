# il-analyst-a report 1: Part A (S11 session 1)

W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11, S = W/build/s11/s1, A = S/il-analyst-a.
[R] = read in code or output produced this session; [I] = inferred.

## Outcome

**Part A is built and frozen (`S/frozen/a1/`). No stop.** Only the 38 `va-list` programs and the 30 `va-selftest` cases
change (plus 24 new cases); no base line is removed or moved; **no kind-5 line in any of the 38 programs or the 30 base
cases** [R: `A/kind5.py`, 0 and 0].

For the orchestrator:
1. `h1c_free_in_the_loop` 3U -> 4U, your three conditions, below.
2. T-C: row 1 for residual 3; **one correct program fails for another reason** (a liveness share given away), on the base
   too. Proposed: pin it in `notes/m8.md`; the owner told at the close.
3. `git add -N src/viper/selftest_cases75.inc` (new). Another session may also add a `..75.inc` [I].
4. `S/frozen/a1/` was re-frozen once before this hand-back (two new test programs fixed). Only `cerastes-vir-selftest`
   changed; `cerastes` and `cerastes-fe` are byte for byte the first freeze [R: sha256]. **The copy overwrote the three
   files while edg-backend's full regeneration with `frozen/a1/cerastes` was running** [R: `ps`; its elapsed time]: if
   it reports a MISSING file, rerun that file before reading anything into it [I]. A self-test output taken from `a1`
   before the re-freeze is stale for the `stepped` and `int_and_char` cases.

## Changed (`src/vir/lower.cpp`, line numbers as now) [R: git diff]

| Where | Lines | What |
|---|---|---|
| `struct Place` | 2747-2748 | `bool whole` |
| `loop_places` | 26506-26508 | `cell_less` loses `whole_place`; the `tk_` name `held` moved above the cell loop (its `var` and assign stay) |
| `loop_places` | 26527-26534 | `pl.whole`, `gv && !tk`, `wg = !tk` (conjuncts 1, 2 and the read arms) |
| `loop` | 28276-28279 | conjunct 4: `other_whole` |
| `loop` | 28572, 28616-28624 | the first part split skips `pl.whole`; a second loop after the holders' splits |
| `loop` | 28780-28785 | the `B == R` split's superset condition (`old_suffix`) |
| `flag_follows` | 32398-32399 | early return removed, comment rewritten |

Also: `src/viper/selftest_cases75.inc` (new), `selftest.cpp` (include, `define_s11a_cases()`), `selftest_cases47.inc`
(one token), `scripts/check.sh` `VIR_CASES_MIN=4826`. `check.cpp` unchanged. Every change is under `whole_place`,
`Place::whole` or `h.whole`, or removes a branch taken only for an array-allocated type [R].

## Proofs [R]

Each of sub-steps 1, 2, 3 and 5 (`A/prove.sh`): build `-Werror`; `format.sh --check` 139 files conform; self-test 0
problems; `regen_vpr.py -j 2` over the 38 and 300 others (`A/sample300.txt`: 200 heap programs with a loop, 100 other;
seed 11), 657 files, 0 missing; 76 `.vpr` + 76 `.map` changed = the 38 exactly, 1,162 files identical; **base lines not
found in order: 0** (each base line is a token subsequence of its new line, in order; `classify_va.py` is the strict
check); changed base self-test cases = `va-selftest.txt` exactly.
- Sub-step 1 needed the pin below. Sub-step 2 changed only programs with two roots' range places. Sub-step 3 changed no
  program or case of the sets; `S/il-analyst/p/handoff_unit.c`, which fails on the base, verifies.
- Final: self-test 4,826 cases (4,802 + 24), 0 problems; `lint_viper.py` over the 24 new and the 31 `h1c_*` files: 55
  clean. `test_run_tests.py WiringCheckTests` 9/9. `VIR_CASES_FLOOR` (2448, a lower bound) not touched.
- The floor was 4197 against 4,802 cases on the base; I set it to the new total.

## `h1c_free_in_the_loop` (accepted on conditions)

1. It is in `S/lists/va-selftest.txt` [R: `grep -x`].
2. The mapped rows with "without the permission to `*p`" at `t.c:63` [R: the two `.map`s]:
```
base: 131 range v | 132 range d | 135 liveness                        (3)
new:  150 range v | 151 range d | 154 THE CELL PLACE'S | 157 liveness  (4)
153: if (!(((v_p__1 != null) && (!tk_h1__0)) ==> (!((perm(v_p__1.v_int) < kv_h1__0) || (perm(v_p__1.d_int) < kd_h1__0))))) {
154:   assert false
```
   Line kind 1 (1d: it names `kv_`/`kd_` of a tag with a `tk_`). Index 0, the failing one, is still the range row.
3. Silicon, `--numberOfErrorsToReport 0`:
```
base  [0] insufficient permission to access loc(block_of(v_p__1), k).v_int (@131.16)
      [1] Assertion (forperm t: Ref [t.tok] :: false) might not hold.     (@143.10)
new   [0] insufficient permission to access loc(block_of(v_p__1), k).v_int (@150.16)
      [1] Assertion (forperm t: Ref [t.tok] :: false) might not hold.     (@168.10)
```
No other existing expectation needed a change.

## T-C (`S/tc-report.md`)

Under a true range guard the base is non-null and the range holds a share of its block's liveness cell; the whole-block
place is on only where the token is held, so the blocks differ; under a false guard the test is false. Residual 3: no
correct program fails (row 1). Pair for the test-mutator: `A/tc/pair_range_maybe_null.c` (verified, base and new) and
`..._wrong.c` (`22: check`, both).
**Row 3 shape:** `A/tc/t4e_abort_norange.c` (`keep(p)` takes `reads(*p)` for good, a loop writes `p[1]`, `abort()`):
`permission` at the loop on base and new; without the loop it verifies (`t4f_noloop.c`). Cause: the range place takes
every slot's amount from slot 0 (S53 F1). Not the range test; fail closed; no range parameter needed.
Not run: an array part of a global structure (crashes on the base).

## Self-test cases `s11a_*` (24; `selftest_cases75.inc`)

Verify + `_vacuity`: `cell_member`, `cell_token_held`, `array_and_member`, `either`, `beside_range_param`,
`beside_array_part`, `cell_param_alias`, `stepped`, `written_site`, `owner_flag`, `int_and_char`; and `invariant_reads` +
`invariant_reads_wrong`. Each verify case pins a guard or a line.
- **run_tests, `--jobs 1`, `frozen/a1`: 24 passed, 0 failed** (`A/a1-run_tests.log`). The first run had 4 failures, both
  my programs' fault: `int_and_char` leaked `p` when `c` was null; `stepped` had no invariant for `r` after the loop head
  (now `r0 = r`, invariant `r == r0`). Their `.inc` text was fixed, not an expectation.
- Six mutants of `lower.cpp` (no conjunct 4; old split order; no `wg`; no `old_suffix`; early return restored; no `!tk`)
  are each caught by a text check [R: `A/mut.py`; run before the two program fixes; `lower.cpp` restored, same sha256].

## Differences from the design (report 1)

None in the rule. Not covered by a case: two range places of `long` and `long long` (one suffix, two types; conjunct 4
comes by the older path, the split by the parts' loop) [I].

## Kind-4 lines (for the lint-owner)

`A/kind4-lines.tsv`: file, line, statement, arms (value arm, flag arm, framing disjunct, with counts): 428 lines in 44
`.vpr` files of 22 programs (the other 16 of the 38 have no user read chain over such a place) [R: `A/kind4.py`; Viper of
these binaries]. Lines (both modes unless said):
```
doc .../memory/heap_array_fill_sum.c                105,122-124,152,180,199-201,229
doc .../tutorial/heap_array.c                       95,112-114,142
doc .../tutorial/heap_array_leak_error.c            92,109-111,139
tests/long/memory/merge_sort_array.c                527-531,553-565,596-600
tests/long/memory/negative/merge_sort_array_flip.c  527-531,553-565,596-600
tests/long/memory/negative/merge_sort_array_leak.c  134-138,160-172,203-207
tests/long/memory/negative/merge_sort_array_wrong.c 528-532,554-566,597-601
tests/memory/heap_array_borrow.c                    149,166-168,196
tests/memory/heap_array_fill_read.c                 105-106,123-126,154-155,183-184,203-206,234-235
tests/memory/heap_array_walk_pointer.c              136,168-170,218
tests/memory/heap_char_borrow_range.c               203,220-222,251
tests/memory/heap_char_calloc_reads_zero.c          94,111-113,140,235,252-254,281
tests/memory/heap_char_fill_loop.c                  96,113-115,144,249,266-268,296
tests/memory/heap_char_literal_fill.c               90,107-109,138
tests/memory/heap_char_loop_local_array.c           196,258
tests/memory/heap_char_walk_pointer.c               135,167-169,218
tests/memory/negative/heap_array_fill_read_wrong_value.c  105-106,123-126,154-155,183-184,203-206,234-235
tests/memory/negative/heap_char_borrow_wrong.c      149,166-168,197
tests/memory/negative/heap_char_calloc_read_past.c  94,114-117,144
tests/memory/negative/heap_char_fill_loop_wrong.c   94,111-113,142
tests/memory/negative/heap_char_loop_local_array_wrong.c  197,259
tests/memory/negative/heap_char_unterminated_filled.c     c23 266,283-285,314 / c++20 397,414-416,444
```

## Not run (others' proofs)

Silicon over the 38 programs and over the changed base cases (only `h1c_free_in_the_loop` run); the lint over the 38;
`rejections.py`; the time rule; `check.sh`. No process of mine is running (the regeneration in `ps` is not mine).
