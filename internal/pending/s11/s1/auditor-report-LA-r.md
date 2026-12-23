# Audit LA-r (S11 session 1): the fix of Audit LA's B1, scoped re-read. Verdict: BLOCKING (1, by the briefing's criterion), 2026-12-22 02:49Z

Diff read: `git diff 0d4543c1 df905660 -- scripts` in `$S/c1-wt` (`scripts/lint_viper.py` there, in `$S/c1/` and in `$W/scripts/` are one
text, sha1 90f777f7). Oracle: `$S/base-wt/scripts/lint_viper.py`. Probes: `$S/audit-la-r/` (`src/` C probes, `vpr/` their text from
`frozen/a1`, c23, no Silicon; `sil/` the mutants run through Silicon with their `.slog`; `battery.py`, `off.py`). Every lint run with
`CERASTES_JOBS=1`, no whole-corpus lint. 6 Silicon runs, one at a time, foreground. [R] = output I produced this session; [I] =
inferred. Nothing in the repository was edited; no process of mine is running.

## Outcome

- **Q1: B1 as reported is closed** [R]. All of Audit LA's mutants are refused, the unmutated texts are clean.
- **Q2: the rule holds an occurrence to its framing for its CELL arms only, and only where a chain is still there.** One mutant of a
  real a1 file lints clean and verifies (blocking by the criterion you gave me); the same cause on the other arm of the same chain
  verifies a must-fail probe. Every attack on the loop binding itself held, except on `decreases` lines.
- **Q3: yes, it refuses correct text** [R]: a measure that reads through the cell pointer (`CERASTES_DECREASES(... *r ...)`).
  Introduced by this diff.
- **Q4: yes for the two variants asked** [R] (15 and 4 failures, the lint-owner's figures); two other weakenings go unnoticed.

**Decision needed.** B1 below meets your criterion as written (real `$S/a1/vpr` text, lints clean, Silicon verifies a must-fail). Its
real-text form replaces a whole read by its dummy, which you may rule outside table T-L's fault classes; its arm-level form (the range
arm, token held) is on probe text only. If you rule both outside Commit 1, the verdict is "passed with should-fix" (S1 to S3). I did
not round it down myself: Audit LA's N1 (base as silent as new) did not unblock the first B1 either.

## Blocking

**B1. `scripts/lint_viper.py:15683-15702` (the occurrence loop): only cell-place arms are counted (`arms_here`, 15686-15689), and an
occurrence with no chain is not seen (`_chain_occurrences`, 15536).** The framing names two disjuncts for `q` (cell place, range
place); the chain must hold both arms or it yields its dummy where the framing passes. The rule compares one of the two, so the other
copy of the clause (the prior of the next row) still vouches for the rest, as in the first B1.

Form 1, real a1 text [R]: `tests/memory/negative/heap_array_loop_cell_invariant_about_zero.c.c++20.vpr` (`expect: error
invariant-entry @ L20`). Mutant `sil/about_zero.chain_to_dummy_L97.vpr`: on line 97 only, the chain becomes its dummy (`invariant 0 ==
0`); line 98's prior and the framings (79, 119) untouched. New lint `1 files clean`; base lint `1 files clean`. Silicon: **`Silicon
finished verification successfully in 5.10s.`** (unmutated: 1 error, Audit LA's `real/about_zero.slog`, not re-run).

Form 2, the arm-level one, probe text [R]: `src/range_bad.c` (about-zero's shape with `int *r = p`, `p` from `malloc`, `p[0] = 1`: the
function holds the token, so the RANGE arm is the one that is on). Unmutated `sil/range_bad.vpr`: lint clean, Silicon `1 error` (the
loop invariant). Mutant `sil/range_bad.range_arm_removed.vpr`: on line 124 only, the range arm replaced by the dummy, the cell arm kept
(`invariant (((((!tk_h2__0) && ((v_r__2 == v_r__2) && (kv_h2__0 > none))) ? v_r__2.v_int : 0) == 0) ? 1 : 0) != 0`). New lint clean,
base lint clean. Silicon: **`Silicon finished verification successfully in 4.99s.`** This is the battery's class `value-arm-removed` on a
program that holds the token; the lint-owner's battery removed cell arms only, over programs where the cell arm is the one that is on.

Breadth [R] (`battery.py`, my own text mutator, not the lint's parser): whole value chain to dummy, one occurrence: 59 of 76 clean on my 9
probes, 39 of 77 clean on the 16 real a1 texts and `two.vpr` (the others refused, some by other rules of the lint; flag chains: N4).

Pre-existing [I]: before Part A the chain of such a pointer had the range arm alone, so form 2 on base text is form 1; the base lint is
clean on both mutants [R]. The diff does not weaken here; the rule is incomplete, as Audit LA's N1 said of B1.

What would close it (not built, not tested): judge the clause, not the arm. Either (a) each chain occurrence holds an arm for EVERY
disjunct of its loop's framing for `q` (range disjuncts too), and a framing bound to a loop requires a chain over `q` on that loop's
clause line; or (b) one text comparison: the clause of each `invariant` line stands verbatim as a conjunct in every later prior and in
the entry and back-edge rows of the same loop (line 97's `(chain) == 0` against line 98's prior). (b) needs no arm parsing and would
have refused the first B1 too. Whether every row of the corpus repeats the clause verbatim: **not determined** (a rule-only run over
`$S/a1/vpr` would settle it).

## Should fix

**S1. A chain on a `decreases` line is bound to the wrong loop or to none (`_loop_of_line`, `lint_viper.py:15587-15596`;
`_loop_of_invariant` at 15296 knows `invariant` lines only, `INV_LINE_RE` at 3826).** Three consequences [R]:
- Correct text refused. `src/measure_ok.c` (one loop, `CERASTES_DECREASES((n - i) * *r)`): `measure_ok.vpr:99: the value chain over
  v_r__1 has a cell-place arm and stands in no loop`. `src/guard_ok.c` (two loops, the first with `CERASTES_DECREASES(*r - i)`): line
  109 is held to the SECOND loop's framing (`h1__1` "0 times", `h1__0` "which no framing of its loop names"). Base lint clean on both;
  the rule with the occurrence part off: 0 problems on both, so this diff introduces it. 30 a1 files hold a chain over a place's amount on a
  `decreases` line, none of them (a1, b1) with a `!tk_` arm: that is why the corpus is clean.
- The lost arm passes where the right text is refused. `src/measure_bad.c` (`CERASTES_DECREASES((n - i) * (1 - *r))`, `*r` is 1):
  unmutated `sil/measure_bad.vpr` refused by the lint, Silicon `1 error` (termination, 100.15). `sil/measure_bad.decreases_arm_removed.vpr`
  (arm removed on line 100 only): lint `1 files clean` (line 15692: no loop, no cell arm, `continue`), Silicon **verified in 5.22s**.
- In `guard_ok.vpr` the arm of line 109 rewritten with the next loop's ghosts (`h1__1`) lints clean (`mut/guard_ok.vpr.value-arm-other-tag.L109.0.vpr`;
  not run through Silicon).
Why should-fix and not blocking: probe text, not `$S/a1/vpr`; and a measure with a lost arm is still a function of the state, so its
descent still proves that the loop terminates [I]: what is lost is the error on the user's stated measure. Promote it if T-L counts
that. Fix: a line with `lp.head < n < lp.open` belongs to `lp`. Tests: a fixture with a measure through the cell pointer, one loop and
two.

**S2. The new tests do not pin the binding beyond two loops in sequence** [R] (`off.py`, 19 tests of `CellPlaceChainOccurrenceTests`
and `CellPlaceChainTests`): with an inner loop's entry rows bound to the enclosing body's loop (`body-first`): **0 failures**; with
chains on `assert` and `decreases` lines not judged at all: **1 failure**, the synthetic no-loop test. The fixtures hold no nested loop
and no `decreases` chain; only `cell_chain_two` has `assert`-line chains with a cell arm (2) and no test edits them. My battery covers
them (below), the unit tests do not.

**S3. `lint_viper.py:15692-15695`: a chain that no loop holds is passed unjudged when it has no cell arm** ("everything but"). In a
method with token ghosts the lint-owner's coverage found no chain outside a loop (not re-run), so refusing every such chain would cost
nothing once S1 is fixed [I].

## What held (Q2's attacks) [R]

`battery.py` over my 9 probes and over 16 real a1 texts (14 must-fail programs of `tests/memory/negative` and 2 positives, c23) plus
`two.vpr`; one occurrence per mutant; "refused" is by `lint_cell_place_chains` itself:

| class | probes: refused / all | real: refused / all |
|---|---|---|
| value arm removed (`invariant`, `assert`) | 75 / 75 | 77 / 77 |
| flag arm removed | 24 / 24 | 29 / 29 |
| arm with another tag of the file (the other loop's, the other pointer's) | 66 / 66 | 72 / 72 |
| arm kept, its then-branch the dummy | 99 / 99 | 106 / 106 |
| arm kept, `!tk` turned to `tk` | 99 / 99 | 106 / 106 |
| the same on a `decreases` line (1 line, `guard_ok`) | removed, dummy, flip refused; other tag CLEAN (S1) | none |

By shape: two loops with the same clause (`twoloops_bad`, fixture `cell_chain_loops`); nested loops, the false clause inner, outer, and
an inner loop without the read between (`nested_bad_inner`, `nested_bad_outer`, `nested_outer_only`); a clause with two reads of one
pointer and a third clause (`tworeads_bad`, `tworeads_ok`: each read's chain judged on its own, entry rows 80-82 and back-edge rows
128-130 included); two pointers of one type (`two.vpr`); a read inside a quantifier body (`quant.c`: `*r` in a `cerastes_forall`
predicate; and `heap_array_fill_read_wrong_value`'s `loc(...)` reads); `continue`, `break`, `for`, `do`/`while`, a read in the loop
guard (`flow_ok`, `guard_ok`).
- **Both sides changed alike** (`sil/about_zero.both_alike.vpr`: the cell disjunct out of lines 79 and 119, the arm out of 96, 97, 98):
  lint clean, as it must be, and Silicon refuses: `1 error`, `Assert might fail` on the entry framing. Fail closed.
- Framing kept on one row only: the loop's set is the union of its entry, `invariant` and back-edge rows, so the chain is still held to
  it [I from 15662-15663; the per-row removals were not run].

## Q3: false alarms [R]

Unmutated, new lint against base lint: `flow_ok`, `nested_*` (3), `quant`, `twoloops_bad`, `tworeads_*` (2), `range_bad`: clean in
both. `guard_ok`, `measure_ok`, `measure_bad`: refused by the new lint, clean in base (S1). Lint only; none of the correct probes was
run through Silicon.

## Q4 [R]

| variant (in memory) | failures (subtests counted; 19 test methods run) |
|---|---|
| unpatched | 0 |
| the per-method comparison restored (`_chain_occurrences` empty) | 15 (the lint-owner's figure) |
| one loop for every line | 4 (the lint-owner's figure) |
| an arm missing refused, twice or foreign not | 5 (my variant; the lint-owner's "first arm only" not reproduced) |
| `lint_cell_place_chains` off | 36 |
| `body-first`; `assert`/`decreases` chains unjudged | 0; 1 (S2) |

## Notes

N1. `norm_viper` drops grouping parentheses, so "the disjunct's whole text" is equal up to grouping: `(!(tk && (q == B)) && (kv >
none))` compares equal to the framing's text, and the older per-condition clause skips it (no top-level equality, line 15631). It only
widens the arm (it reads in more states, where Silicon checks the permission) [I]. Not run.
N2. `scripts/check.sh:164`, `VIR_CASES_MIN` 4197 to 4826, is in the diff: the count the tool states was **not determined** (no
self-test run; outside "the lint only"). Raising a minimum cannot pass a smaller set.
N3. `scripts/testdata/s11b/` is untracked in `$W` and not mine.
N4. A flag chain turned into its dummy `false` on one occurrence lints clean (29 of 39 across both sets); the row then reads `prior ==>
false`, which must be proved [I]. Not run.

## Reproduced, and not

- Reproduced: every Audit LA mutant refused (`fixture/arm_removed_L97`, `_L98`, `_all`; `real/about_zero_drop1`, `aam_wrong_swap`;
  `two/two_drop`, `two_swap`), `about_zero.vpr`, `two.vpr` and the three fixtures clean; 15 and 4 failures; the identity of the three
  copies of the lint.
- Not run: the whole `test_lint_viper.py` (2579), `test_lint_mutate.py`, `test_viper_tokens.py`, `format.sh --check`; the rule-only
  corpus runs (0 problems over base, a1, b1) and `coverage.py`; the 356 battery mutants; c++20 text of my probes; the first B1's
  unmutated Silicon run; form 2 on a real a1 file (the one real candidate, `heap_array_fill_read_wrong_value`, keeps an error in its
  second loop under one edit [I]); form 2 on text of the base binary.
