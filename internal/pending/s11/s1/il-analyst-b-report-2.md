# il-analyst-b report 2: Part B built (S11 session 1)

W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11, S = W/build/s11/s1, B = S/il-analyst-b.
[R] = read in code or output produced this session; [I] = inferred.

## Outcome

**Part B (19b at its four sites) is built, proved and frozen in `S/frozen/b1/`. No stop.** 52 programs change, exactly
`vb-prediction-2.txt`; 15 self-test cases change, exactly `vb-selftest-2.txt` + its 2 new-cases lines; `nulltest_pairs.py`
0 failing; 12 new cases; the pinned false alarm still fails.

One departure from the record's letter, to check: **a value place beside a part of its OWN root keeps the bare
conjunct** (below). Also: **Part A's format fix is applied** to `selftest_cases75.inc`, separate from Part B.

## Changed [R]

| Where (`src/vir/lower.cpp`) | Line | What |
|---|---|---|
| new `apart_unless_null(mine, theirs, their_root)` and its comment (19b's premise) | 25945-25956 | `their_root != null ==> block_of(mine) != block_of(theirs)` |
| `add_token` | 26235 | uses it |
| heap place's `pl.gt` | 26610 | uses it; the `whole_place ?:` is gone |
| parts and range places, pairwise | 28271 | uses it; the `h.whole \|\| harrs[hj].whole` choice is gone |
| value place vs a part | 28283-28289 | non-whole: `(h.hb != null) ==> apart`, **except `own_root`** (`same_expr(pl.lroot, h.hb)`); whole: unchanged |

Lines 26198 and 26548 (receiver residual) untouched. `check.cpp` unchanged.

Also: `src/viper/selftest_cases76.inc` (new, 12 cases), `selftest.cpp` (include, `define_s11b_cases()`),
`scripts/check.sh` `VIR_CASES_MIN` 4826 -> 4838 (`WiringCheckTests` 9/9).

**The departure (`own_root`).** A parameter's or loaded root's cell stands beside an array member of the SAME
structure (`eb_1`'s member 0 and member 1); "another root" does not hold there, the place's own guard already says
`O != null`, and `nulltest_pairs.py` refuses the test with X's own root. My first build added it and the four
`e1e2d_loop_owner_member*` cases failed the script (5 lines each) [R]; with `own_root` the script passes and those
cases still change by their other conjuncts. A heap place beside its own block's parts is skipped or split as before.
Record 0065 item 19b says "another root O", so I read this as within it.

## Part A's format fix (for the cut)

`scripts/format.sh` on `selftest_cases75.inc` only [R: sha256 of all of `src/` and `include/` before and after: one
file]. Token stream identical to `aa555bda` (5,195 tokens, comments included) [R: `B/tokens.py`]. Copy:
`B/selftest_cases75.formatted.inc` (identical to the working file). `s11a_*` Viper and maps: byte-identical to `S/a1/st`
except `s11a_beside_array_part{,_vacuity}`, which Part B changes (predicted; they meet the rule) [R].
Cause, for the record: `format.sh` reads `git ls-files`, so an untracked file is never checked.

**Part B's diff alone: `B/partb.patch`** (`lower.cpp`, `selftest.cpp`, `check.sh`, `selftest_cases76.inc`), against the
a1 text kept in `B/a1src/`. `selftest_cases47.inc` is as in a1.

## Proofs [R]

- Build `-Werror`, 0 warnings. `format.sh --check`: 141 files conform (run after `git add -N` of the 76 file).
- Self-test: 4,838 lowering cases, 1,418 rejection cases, **0 problems**.
- Self-test against `S/a1/st`: 15 changed, 24 new-only files' entries (12 cases, `.vpr` + `.map`), no `.map` changed, base
  lines not found in order 0; `nulltest_pairs.py`: 15 files, 0 failing, 67 lines, 67 conjuncts.
- Full regeneration against `S/a1/vpr` (12,768 files, 0 missing, 823 s at `-j 2`, `B/vpr`): 12,672 entries identical,
  96 differ (`.vpr` only, no map); `nulltest_pairs.py`: 96 files, **0 failing**, 527 lines, 749 conjuncts. The 96 are
  52 programs, equal to `vb-prediction-2.txt` (nothing outside, nothing predicted and unchanged).
- Silicon, one run at a time (`B/silicon/`, checker `B/check_vpr.py`):
  - 12 new cases: all as their `expect:` lines (4 verified, 4 `check`-shaped, 4 leak);
  - 15 changed cases: all as their `expect:` lines;
  - **fail-before controls**, the 4 `s11b_*` verify cases with the tests stripped (`B/strip.py`): each reports one
    permission error (`perm(v_x.v_int) != write` for the cell; the token for local, param, loaded).
- `negative/struct_array_loop_owner_member_reassign_false_alarm.c` with `frozen/b1`: its six expected errors, both modes.

## The cases (`s11b_*`)

`cell_beside_null_part`, `local_beside_null_local`, `param_beside_null_param`, `loaded_beside_null_loaded` (two derived
keys: `add_token`), each with `_vacuity` and `_leak`. The first also pins the pairwise guard of two parts by text
(part against part verifies without the test, so no case can fail before for it).

## Times, for the time rule (machine load 9 to 11)

`s11b_cell_beside_null_part` 33.0 s, `_leak` 51.2 s, `_vacuity` 27.4 s. **`s11a_beside_array_part` 38.6 s, `_vacuity`
29.4 s** (both changed by Part B): I did not time them on the base. Every other case is under 21 s.

## Not run

The lint (lint-owner's: the new files are `B/st/s11b_*.vpr`, the changed ones per `vb-selftest-2`; `check.sh` lints
them); `rejections.py`; Silicon over the 52 programs; the time rule; `run_tests.py` over any test; `check.sh`.
No process of mine is running.
