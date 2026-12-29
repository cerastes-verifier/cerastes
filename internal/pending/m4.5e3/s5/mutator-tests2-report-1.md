# mutator-tests2, report 1 (M4.5e3 session 5): the drafts of Part A1, brought to what is settled

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s5. Drafts: `S/mutator-tests2/drafts/tests/memory{,/negative}/forall_argument_reads_*` (18 files; `mutator-tests/drafts` is left as it was, do not land it). Nothing outside `S/mutator-tests2/`, this report and the state file was edited. All `c23, c++20`.

## Files and pre-registered outcomes
Positives (verified, native-ok): `stack` (+ a global struct caller; `keep_first` now states `s->top == 1`), `loop` (+ count in a[0], in a global), `check`, `forms`, `roots` (new: local pointer in a check and a loop, result `*r`, global struct, member of a member, bodiless callee, `bool`/`unsigned` counts, two counts in one clause).

Must-fail:
- `check_wrong`: check L42, L56, L69, L77, L101, L138; out-of-bounds L89, L118; null-dereference L108; uninitialized L130
- `facts_wrong`: division-by-zero L24, L49, L57; postcondition L39
- `first_element_wrong`: permission L15 (F-4) ; `global_wrong`: check L20 (F-4)
- `loop_wrong`: invariant-entry L29; invariant-preserved L41, L54, L70, L83
- `overflow_wrong` (twin now `roots`): overflow L24, L33, L43, L53, L63 (L63 is an unsigned `*n - 1u`)
- `post_wrong`: postcondition L33, L41, L49, L57, L64, L75
- `pre_wrong`: precondition L76, L82, L89, L95, L104, L111, L118
- `unframed_wrong`: permission L33, L40, L49, L56, L63, L73, L83
- `uninit_wrong`: uninitialized L26, L38, L49

Pins (`cerastes-unsupported_annotation`):
- `reject_forms`: L54, L61, L70, L77, L84, L93, L98, L105, L112 (atom as a bool argument), L120 (function-pointer type), L167 (`CERASTES_KEEPS`)
- `reject_loaded` (new, question 1987): L35 `s->hdr->len`, L44 `*s->np`, L55 global `gp->top`, L66 address-taken local pointer, L75 `s->next->top` in a loop, L86 `**pp`
- `reject_use`: L29, L37, L46, L56, L66

## Carriers for the lint's limits (to be shown by planting in the emitted Viper, part 2; NOT shown yet)
- L1: `unframed_wrong` (`keeps` does not use the count, so the `f__wf` framing row is the one guard)
- L2: `facts_wrong` `pop_state` (one ghost for two states) and `two_structs` (one ghost for two counts)
- L3: `post_wrong` `raise_only`; `pre_wrong` `bad_raised` (call row)
- L4: `post_wrong`/`check_wrong` `other_count`, `pre_wrong` `bad_other`
- L5: `check_wrong` `past`, `unwritten_element`; `unframed_wrong` `past`

## What was run
- Front end and encoder of HEAD (frozen m3, `silicon_timeout`): every row of the three pins is refused at exactly the listed lines, both modes (for most rows with today's "reads memory or names `cerastes_old`" text, so this shows the line, not A1's gate). Positives and must-fail files are refused only at quantifier lines.
- gcc 16 and clang 21, `-Wall -Wextra -Werror`, c23 and c++20: the positives compile.
- `run_tests.py --check-headers` over a copy of the drafts in a scratch root: 18 of 18 ok.
- Real Silicon once: the two new quantifier functions (`below_u`, `in_window`) with a parameter as the count verify in both modes.
- NOT run: no verified/error outcome of any draft (A1 has no code in a built driver); no lint; no planting; no timing; `tests/README.md`, `test_run_tests.py` count pins, F-4's removals (part 2); doc examples (part 3).

## To watch at the first run
- `unframed_wrong` rows for `*n`: T-S saw an extra "contract might not be well-formed" error when the method's own text reads an unheld `*n`; the rows use a count that the function does not use so that this text should not arise. If a second error or exit 3 appears, I report it.
- `roots` `local_pointer_loop` (a loop invariant over `q->top` of a local structure) has no precedent I checked.
- `check_wrong` has ten functions; if a file is over 60 s I split it.
- A bodiless contract whose `requires` clause is refused also reports "`ensures` reads with no `requires` reads" (a consequence of the dropped clause, not a finding).

Counsel calls: none. No process of mine is running.
