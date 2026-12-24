# lint-owner report 2: Part L for Commit L, built and proved

`W` = the s12 worktree, `S` = `W/build/s12/s1`, `O` = `S/lint-owner`. [R] run or read here; [I] inferred.

## 0. Outcome

- Both shapes are admitted. Every base text gives the base lint's output line; 0 refused on all new-shape texts; the lint test scripts pass.
- **One battery finding for you to rule on (section 4): a landing with a pointer-target local's scope-exit `exhale` dropped lints clean, and a wrong program then verifies.**
  It is not S12's: the same drop on the base's in-place text lints clean and verifies too. By T-L's table row 4 it is "blocking: a rule, or a stop"; my recommendation is neither in Commit L.
- Kinds census over the base corpus (23,465 value tails, 367 `void` gotos with no `res :=`): **no kind outside the record's list** [R `O/census.py`, `census-vpr.log`].
  Value tails: `assert` 94135, `exhale` 15016, `if` of asserts 1467, fold on demand 1052, `t__` 959, `exm_` 440, `out_` 198, `assert false` 154, guarded `t__` 92, null fold 58.
  `void`: `assert` 614, guarded `t__` 32, `if` of asserts 18, `exhale` 18, fold on demand 6, `assert false` 2. The position-less statements above a `void` tail's first row
  (`var`, `v_t__0 := p_t__0`, an `exhale`) are either before the return or a listed kind.

## 1. Files (yours to add; `scripts/testdata/returns/` is untracked)

| File | Change |
|---|---|
| `scripts/lint_viper.py` | +271 -8 (md5 f2316bcb, the one the il-analyst linted with): `return_landings`, `block_chains`, `lint_return_landings`, `_landing_scope_exits`, the literal and read-only readers, `RO_GOTO_TARGET_RE` |
| `scripts/lint_mutate.py` | +61: the 8 `landing-*` classes (`--scope contracts`), placed before the S16 classes so that no slice constant moves |
| `scripts/test_lint_viper.py` | +215: `ReturnLandingTests` (9 tests) |
| `scripts/test_lint_mutate.py` | +49: `LandingClassTests` (3 tests) |
| `scripts/testdata/returns/` | 8 fixtures (`.c`, `.vpr`, `.map`; relative paths): base text moved by `move_ret.py`, said in each `.c` |
| `S/tools/lint_battery.py` | rewritten for landings, 39 mutants |

`scripts/check.sh` is modified in the tree and is not mine. The lint is above the survey's 150 to 200 lines.

## 2. Where it differs from the design (report 1) or the record

1. **Scope exits.** The design's "require the fall-through's exit only if the array is at body level" would have let an `if`-block array's dropped block-end exit through, and Viper's braces do not show a
   plain C block. Built instead: a *block-end exit* is an exhale of the array's liveness cell, in a block that encloses the point, that no `goto` of its own block follows (`lower.cpp` 22326 to 22329 writes it
   at every scoped block's end, after a jump too). In scope at a jump = allocated above it, in an enclosing block, and no block-end exit before it. The fall-through needs a block-end exit (or `assert false` after a `return`).
2. The run-follower tightening (`goto l_end` / `label l_end` only) applies in methods with landings only, so every other method is judged as before. Commit 1 may make it general.
3. 9a (4) as the record words it, plus: an expression holds no second statement (no `:=`, `;`, statement word or call of a method of the file). Without it `assert true f(x)` hides a call: the general call rule skips check lines.
4. `body_local_of` unchanged (Q1's default). `return_tail_reaches_end` unchanged (Commit 1).
5. Still refused, fail closed: a method with landings where an array's block has ended and a later `return` outside every loop follows it, if the function is `void` (report 1's P2, as on main).

## 3. Commit L's proofs [R, `O/proof/`]

| Set | Result |
|---|---|
| base `S/base/vpr` (directory form) | `lint_viper: 13086 files clean (run 20261223T162018Z-d89b391c)`, identical to `S/base/vpr-lint.log` |
| base `S/base/st` (glob, as the baseline) | `lint_viper: 4890 files clean`, identical. Directory form: the one `no MANIFEST` problem, as on base |
| `S/moved/st` 37, `S/moved/vpr` 113, `S/test-mutator/moved-vpr` 78 | clean |
| `il-analyst/st1` 4890, `il-analyst/regen1` 13086 (the real lowering) | clean |
| `il-analyst/st6/s12_*` 38 (36 with landings: guarded `t__`, `t__`, `out_`, `exm_` all occur) | clean |
| `test_lint_viper.py` | 2648 tests OK |
| `test_lint_mutate.py` | 107 OK |
| `test_viper_tokens.py` | 121 OK, 1 skipped (the corpus test, needs `CERASTES_TOKEN_CORPUS`: **not run**) |
| `test_lintcmp.py` | 13 OK |
| `check.sh`, `run_tests.py`, `test_run_tests.py` | not run (not mine) |

The new twins fail against the base lint (`O/oldlint/run_old.py`), so they bite; the few subtests the base passes are rows its linear rules already refuse.

## 4. The battery (`S/tools/lint_battery.py --out O/battery`; 39 mutants, 32 refused, 7 clean)

Refused: every structure mutant; store, call, `inhale`, `while`, `res :=`, bare `fold`, `exhale` in an `if`; array exit dropped/added, the fall-through's rows (holder, array); the holder runs dropped/left/copied;
a row moved between landings (position); the fold on demand dropped; **the advisor's mutant: a leaked block's token exhale (0047 item 6's rule) and a leaked list instance's exhale (the predicate-shapes rule)**. No new rule was needed for it.

Silicon on the clean ones (`O/sil/`, one run at a time through memrun; `summary.txt`):

| Mutant | Must-fail run (expect) | Silicon | Verdict by T-L |
|---|---|---|---|
| two landings' bodies exchanged | `three_second` (postcondition@22) | postcondition@**19** | does not verify; the twin's line goes wrong: row 3 |
| one body copied over another | `three_second` | postcondition@19 | row 3 |
| the `ensures` row dropped from a landing | `three_second` | internal@11 (Silicon's own postcondition check) | row 3 |
| a landing's rows moved back before its `goto` | `three_second` | permission@22 | row 3 |
| the leaked block's **liveness** cell exhaled | `heap_leak` (leak@31) | leak@31 | row 3 |
| a permission row dropped | **not run**: no twin in which that row alone fails; a dropped `ensures` row is still checked by the method's own `ensures` (the line above) [I] |
| **a local's scope-exit `exhale` dropped** (`two_returns` clean; probe `O/fx-new/src/dangling.c`: `int *p = &x; return p;` in a loop, `ensures owns(*r)`) | the probe (permission@13 unmutated) | **VERIFIED** | **row 4** |

**The row-4 finding.** The lint's only scope-exit rule is for arrays of structures (0064 item 6); no rule asks that the cell of another local is exhaled at a `return`. On the base's in-place text of the same probe
(`O/sil/base-dangling-exit-dropped.vpr`) the same drop lints clean and verifies [R]. So the landing rules weaken nothing, and the guard today is the lowering plus tests, not the lint. I did not search the suite for a test that would
catch it. A rule would be the scope-exit rule extended to every `alloc_*` local, for both shapes: not in 9a, and its false-refusal surface is the whole corpus. **I would not build it in S12**: one line in `internal/questions.md` and a home in `m8.md`.

## 5. For Commit 1's step (nothing prepared in `scripts/`)

9a (1) for every method; `return_tail_reaches_end` removed; the two old-shape fixtures and their tests; the returns fixtures replaced by the emitter's output (on the 7 probes the real lowering's text equalled the moved one for 6;
`move_ret.py` leaves `out_` and the exits in the loop where the method has an `out_` result, so do not use it for such a method).
