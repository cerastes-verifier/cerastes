# Audit CL round 1 (the lint for Part C) — saved by the orchestrator (condensed)

Snapshot e2963ad4 over 0bb151a7; ~26 of 45 min; output /tmp/claude-1000/auditCL/ (70 probe .vpr in atk/); lint run
from a byte-identical copy with the worktree's build/tools; the pre-diff lint in pre/ for comparison; Silicon with
`--exhaleMode=2`, one at a time; nothing edited.

**B1 (blocking by the briefing's definition; this diff's regression on an older, declared limit).** `loop_has_fold`
(lint_viper.py:6475-6488) skips every fold-on-demand block, so a loop whose only list statement is a fold on demand is
an ordinary loop (`is_predicate_loop` :6503; `lint_loop_row_presence` :6353; the token row `false` only for a predicate
loop :6743; `forperm_exemption_problem` :4894 checks shape only). Probes: r10 (list_loop_alloc.vpr without the inner
dispose loop; a fold on demand over a null body variable; the token row exempts the leaked node) refused by the pre-diff
lint, CLEAN now, Silicon VERIFIES (a leak per iteration); r08 (the fold on demand over the leaked node) refused before,
clean now, Silicon fails at `x == null`; s01/s02 (the encoder's output for a loop with a hand-over call,
c/c1_consume_null.c, back-edge rows deleted) refused before, clean now. Older, unchanged by the diff: t02 (an ordinary
loop without `free`, token row exempting the body's node: clean before and after, VERIFIES), t04 (a `return` in a loop,
the end token row exempting a local: VERIFIES), r07 (as r10 without any fold on demand: VERIFIES). Root cause: the
content of a token row's exemption is not checked (lint_viper.py:110, "the exemption is the encoder's"). Record 0071
item 8 makes the hand-over loop a predicate loop for the reader, checker and lowering; the lint no longer agrees. Fix
(read only, untested): skip a fold-on-demand block in `loop_has_fold` only when `return_tail_reaches_end` holds for it,
or make a call whose callee's contract holds a list instance a trigger of `is_predicate_loop`.
**S1.** Docstrings (lint_viper.py:260; `lint_list_loops` :6872-6876) state the stricter rule (a form only when the
innermost loop holds `(PL, v)`; "atk2a, atk2b, atk2d are no output of the encoder"; a fold on demand in three places
incl. "right before a loop that holds (PL, a)") while the code's rule is `mine` (:6891: a holder or a body-declared
variable, `body_local_of` :6852); record 0071 item 14 and internal/encoding.md do not state the body-declared rule.
**N1.** `body_local_of` is textual (any `var v` with no mention outside the braces); a mention in the loop's invariant
disqualifies it (q02 refused). No wrong program found through it. **N2.** test_lint_viper.py:25516's test asserts only
the clean fixture (docstring claims D1, D5, D12); :25446 dead `if False else`, unused `nxt`. **N3.** fragment matched
anywhere, no count (:25499; guarded by the no-op test). **N4.** a `label l_cont__0` after the fold on demand and held
rows but before the leak rows, with a goto to it: lint clean (m13c), Silicon reports the leak; after/between the rows:
refused. **N5.** presence of the fold on demand and held rows not a lint rule (e01, e04, x02, x03 clean; Silicon fails
closed: x02 "Loop invariant might not hold on entry").
**Held:** the measure (m01-m06, d01-d05, q07 refused; m09, m10 clean and Silicon "might not terminate"); the back-edge
list row's exact exemption (m07, m08a-e, r02, q04, q05, m17-m19 refused); laundering (m13, m13b, m14, m15, m16, p03-p06,
q01 refused); body-declared variables and atk2b/c/d (clean; Silicon fails at the list row); unit forms refused; the
`requires` site stays in the frame; A-2 S3's list_return_in_loop.vpr clean (Silicon: the permission false alarm).
**Reproduced:** self-test 4264/962/0; the four fixtures cmp-identical to listpc_*; 11 listpc_* lint clean;
ListLoopTests 16 OK. **Not reproduced:** the full lint tests; the corpus counts; the 16 teeth.
