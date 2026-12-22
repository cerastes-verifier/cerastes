# lint-owner report 2 (S11 session 1): the read-chain classes (advisor report 1, finding 10), 2026-12-21

## Outcome

- `$S/tools/lint_battery.py` has six new classes: `frame-drop-tk`, `frame-flip-tk`, `value-drop-tk`, `value-flip-tk`,
  `flag-drop-tk`, `flag-flip-tk`. One mutant per method, token ghost and role, editing **every** occurrence of that role
  at once (so the line count is unchanged and the map still holds). The single occurrences stay among `drop-tk`/`flip-tk`,
  whose `kind` column now names the role. All of these are run with Silicon, none sampled.
- Tested without Silicon [R]: `$S/lint-owner/arm-example/` (the base's `read_inv` probe, the spike's cell places, arms
  added by hand to the flag line, the two value lines and the two framing asserts). The six mutants edit exactly those
  lines and atoms (`frame-*` L192 and L269, `value-*` L221 and L222, `flag-*` L220); role detection checked on 8 forms
  (4 arms or disjuncts, 4 place rows it must not take). **All six lint clean**, as does the unmutated example.
  The spike files give the same 295 mutants as before. Not tested: the lowering's real text (it does not exist yet).
- The second judge is written: `$S/lint-owner/twin_about_zero.c` (`*r == 0` while the cell is 1;
  `// expect: error invariant-entry @ L25`, c23 and c++20). Emitted by the frozen base through the no-Silicon hook in both
  modes; **its expectation is not run**. A scratch file, not a test of the suite.

## One thing to settle before the runs

[I] **`value-flip-tk` is predicted to make the twin verify.** With the value arm on only where the token is held, and the
framing disjunct unchanged, the read of `*r` passes framing and yields the dummy 0, so `*r == 0` proves. The same is
predicted for no other class (`flag-flip-tk` yields `false` for the flag: an `uninitialized` error; `frame-flip-tk`
fails the framing assert; the three drops widen a condition over the same heap term, harmless wherever another arm or
place covers the read). Read literally, T-L's third row then makes this "blocking: a rule, or a stop". Two readings:
- **(a, recommended)** the twin is the protection: a lowering with that defect fails the twin in the suite (what
  `viper_mutate.py` counts as killed). The twin goes into `tests/memory/negative/` (the test-mutator's), no lint rule.
  The lint has no such rule today for any read chain (cell places without arrays, range places).
- **(b)** a new lint rule: in a user row, each value or flag arm's condition equals its framing disjunct. It is a new
  rule over text the lint does not judge today (record 0067 item 3 writes no new row rule; whether this one is a gate
  rule, a fact in an assumed position, is the question), with tests and Audit LA.
