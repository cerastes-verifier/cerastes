# Audit L (S12 session 1): the lint learns the landings. Auditor-L report

Audited: `git show HEAD` of `S/audit-L1-wt` (eff60f04), oracle `S/base-wt/scripts/lint_viper.py`. [R] read or run here, [I] inferred.
`A` = `S/auditor-L`. Both lints were run in process (`lint_vpr`, no token-level JVM check) through `A/lint1.py`.

## Verdict: one blocking finding (F1); the rest passes with notes

### F1. BLOCKING, unsound (shown): a dropped block-end exit of an array of structures lints clean in the landing shape; the base lint refused the old-shape twin; Silicon verifies the wrong program
- Where: `scripts/lint_viper.py:10097`, `_landing_scope_exits`: `if not (returned and above == "assert false") and not left_before(pt)`.
  The `assert false` waiver is applied to an array of an INNER Viper block too (`pt` = the `}` of its block), where the fall-through's
  `assert false` says nothing about the block's end. A landing asks for an exit only when the array is in scope at its jump, so when the
  array's `if`/loop block does not enclose a later jump, nothing asks for the block-end exit: value function, no in-place `goto l_end`
  after the block (every later `return` is inside a loop, the end is the missing-return `assert false`).
- Base: every `goto l_end` textually after the allocation needs an exit since the previous one, so the in-place `return` in the loop refused the drop.
- Program `A/s1/blockexit.c`: `while (i < 3) { struct pt *p = 0; if (i >= 0) { struct pt a[2]; a[0].x = 2; p = &a[0]; } if (i == 2) { return p->x; } i++; }`
  (invariant `0 <= i && i < 3`, no `return` after the loop): a read through a dangling pointer.
- Runs [R]: real lowering's text `A/s1/blockexit.new.vpr` (il-analyst's binary): new lint 0 problems; Silicon: 1 error, `perm(...) > none` at the read (line 86): correct.
  Lines 73 to 82 dropped (the block-end exit: lifetime rows, exhales, liveness exhale), `A/s1/blockexit.new.exitdropped.vpr`: **new lint 0 problems; Silicon "finished verification successfully"**.
  Same drop on the base emitter's text `A/s1/blockexit.base.exitdropped.vpr`: base lint (and new lint) refuse, line 80, "is not exhaled before this `goto l_end`" (0064 item 6).
- No test covers it: `test_the_scope_exits_of_an_array_of_structures` drops the in-loop block-end exit only in the `void` fixture; `aggregate_array_value` is caught by its in-place `return 0` and by landing 2 (plain C block, same Viper block).
- Fix tried in memory (`A/fixsim.py`, nothing written): waiver kept only when `pt == landings.fall`. Refuses the mutant, admits the unmutated probe, 0 refused of 159 real texts
  (the 113 changed programs of `il-analyst/regen1`, the 38 `st6/s12_*`, the 8 fixtures). Needs a fixture and a twin (value function, array in an `if` block of the loop, no `return` after the loop).
  Not determined: the full corpus with the fix (only methods with landings reach this code [I]).

### F2. note [I, not run]: `have` is no longer reset by a `return` inside a loop
`_landing_scope_exits`, loop over `at+1 .. fall-1` (10084 to 10091): a `goto l_ret__k` sets `returned` but does not reset `have`. An exit left in the loop before a landing's jump
(the battery's "row-back" shape, which lints clean) then also satisfies a later in-place `return`'s `goto l_end`, whose own exit could be dropped; the base reset `have` at the in-loop `goto l_end`.
Needs two deviations of the lowering at once. Settle with one mutant of `aggregate_array_body`; resetting `have` at a landing jump would over-refuse the `st6/s12_array_of_structs_scope` shape (see below), so the mend is not that.

### F3. note [R]: an `exhale` after a fold on demand is now admitted where the base's tail rule refused it
Differential run: `list_return`, landing row `assert X ==> (perm(lvloc(..).lv) == write)` turned into `exhale` (pure, a no-op): new lint clean, base refuses the twin through `return_tail_reaches_end` (only asserts, leaf snapshots, folds).
A landing is read as the base read a `return` after a loop, where the base admits the same `exhale`. The harmful ones (token, list instance) are refused by the linear rules per the battery (not rerun by me).

### F4. note [R]: the base lint judges the new-shape fixture `two_returns.vpr` clean (0 problems)
The base had no rule over `l_ret__` labels outside read-only holders, so "default deny" did not cover them before this diff; consistent with report 2 ("the few subtests the base passes"). Nothing to do.

## The row-4 finding (briefing item 7)
- "The landing rules weaken nothing here": TRUE for that probe [R]: new lint 0 problems on `O/sil/dangling-exit-dropped.vpr`, base lint 0 problems on `O/sil/base-dangling-exit-dropped.vpr`; both Silicon logs say verified, the unmutated one 1 error (logs read, not rerun).
  The dropped line is `exhale (acc(v_x.v_int) && acc(v_x.d_int)) && acc(lvloc(block_of(v_x)).lv)`: a scalar local, which no scope-exit rule reads in either shape.
- A test is the minimum and is enough as S12's guard for that one shape; make it three (scalar local, structure local, a local of the function's level), because `scope_exit`, `array_scope_exit` and `owners_exit` write different rows.
- A narrow rule can be stated, and its surface is NOT the whole corpus: `_landing_scope_exits` already computes "in scope at the jump"; widened from `LIVE_EXHALE_RE` to every local whose liveness cell some exit of the
  method exhales ("in scope at the jump => exhaled once in the landing"), it reads only methods with landings (113 programs and the new tests). Not determined: its false refusals (the conjunction spelling of a scalar's exit, guarded exits);
  what would settle it: the same in-memory run as `fixsim.py` over regen1's 113 and st6. I would take the tests in S12 and the rule only if that run shows 0 refusals; F1 shows the cost of leaving exits to the lowering alone.

## What I ran
- Differential mutation (`A/mutgen.py`, `A/basecmp.py`): one-row mutants of every landing row and of the end rows/exhales outside (drop, `true`, assert<->exhale, amounts, guards, right sides of `t__`/`out_`/`exm_`, duplicate, swap, landing emptied);
  each mutant the new lint judges clean is inverted (unland's `invert`) and given to the base lint.
  Fixtures `two_returns`, `list_return`: 661 mutants, 563 clean under the new lint, 562 twins clean under the base, 1 refused (F3).
  Real lowering, 7 of `st6/s12_*` (out_, guarded t__, exm_/fold, literal and read-only holders, arrays): 768 mutants, 531 clean, 503 twins clean under the base, 3 not invertible (`res :=` dropped before the jump), 25 refused:
  24 are every invertible mutant of `s12_array_of_structs_scope`, whose UNMUTATED twin the base refuses (its known over-refusal: block ended, later `return` after another `goto l_end`), so none is a weakening;
  1 is `s12_predicate_loop`, the same pure `exhale` after a fold on demand as F3.
  So outside F1 and F3 no mutant was found that the new lint admits in a landing and the base refused in place. The rows both lints leave unread (plain `assert` rows, amounts in them, `t__ := null`) are the same set in both shapes; Silicon reads them.
- A macro call hidden in a row (`assert true m__x()` with `define m__x() { inhale false }`): refused by both lints (`define`, `inhale`) [R].
- Read, not run [I]: the structure rule (labels at top level, numbered, one jump each inside a `while`, before the fall-through's `goto l_end`; a landing holds no `goto`; `label l_end` once after the landings): I found no text that passes it with a
  landing reached from outside a loop, from a landing, twice, or falling through. The holders' readers: without landings the follower regex and the end-label branch are the base's text, so an old-shape text is judged as before;
  with landings the `assert false` exemption is the fall-through's line only, and a path through it has failed: sound.

## Not checked
`test_lint_viper.py`, `test_lint_mutate.py` not run (the 9 + 3 new tests read by name only; F1 has none); the 8 `landing-*` classes of `lint_mutate.py` not read; the token-level check; the full corpus (by instruction);
`body_local_of`; the Silicon runs of the battery's other survivors (summary read: rc 1 each, error lines not re-read); mutants of the other 106 changed programs and 31 self-test cases.
