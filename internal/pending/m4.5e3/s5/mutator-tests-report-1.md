# mutator-tests, report 1 (M4.5e3 session 5, phase A)

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s5; base HEAD 155d4237e9; frozen driver `build/m4.5e3/s4/frozen/m3`, hook `silicon_timeout` only. No verifier run, no build, nothing edited outside `S/mutator-tests/`, this report and the state file.

## 1. T-F (`S/mutator-tests/t-f.md`)
- Outcome changes: exactly F-4 (the two files and `fq_rej_argument_reads_memory`). No other value argument in `tests/` or the doc examples reads memory, but for two that stay refused (`cerastes_old(a[0])`, `P.x`).
- Text only: the three of `common.md`, **plus `forall_reject_base_loaded.c` L15** (a pointer argument, same encoder text): it is on the plan's §2 "Stay, text only" list and missing from `common.md`'s.
- **For edg-backend and il-analyst-v:** rows that must not move, because they pass through the gates A1 edits (`no_read`, `pointer_argument`, `in_count_`): a call, `q - p`, `&p[1] != p`, `2 * cerastes_strlen(s)` as the argument (`reject_pure_call_in_forall_argument.c` L19, `ptr_spec_reject_diff_operands.c` L40, `ptr_spec_reject_addr_value_positions.c` L24, `str_reject_strlen_quantifier_count.c` L18); self-test `e2c0_forall_trailing_ptr_diff`, `e2cf_value_subscript_forall_trailing`, `fq_rej_old_argument` ("holds `old`"), `fql_rej_base_address_taken_pointer` ("reads memory").
- **For the orchestrator:** three encoder texts name "a trailing argument" as a position that reads no memory (the call text, the pointer difference, `&p[e]`). Re-wording any moves raw text outside the approved list. Recommended: leave them.
- To be run again on J's baseline (`mutator-tests/tf_args.py`, and the message search).

## 2. Tests (drafts, `S/mutator-tests/drafts/tests/memory/`, pre-registered before any prover run)
14 files and 2 pins, `forall_argument_reads_*`, all `c23, c++20`:
- positives (4): `stack` (push, pop, peek, guard `s == NULL ||`, caller, a post-state carrier), `loop` (count grows, shrinks, in `*n`), `check` (after writes, address-taken local, global, `a + 1` with `a[0]`), `forms` (`*n`, `a[0]`, global, arithmetic at the int boundary, `bool`/enum/`char` members, F-4's first program under `1 <= n`, a later wf obligation, `*m <= *n`);
- must-fail (10): `pre_wrong`, `post_wrong`, `loop_wrong`, `check_wrong` (second pointer, a call, stale count, global, past the array), `unframed_wrong` (6 rows), `facts_wrong` (division-by-zero, another count), `uninit_wrong`, `overflow_wrong`, `first_element_wrong` and `global_wrong` (F-4's two programs);
- pins (2, `unsupported_annotation`): `reject_use` (parameter as index, in index arithmetic, under `cerastes_old`, in a `check`, in a loop), `reject_forms` (pointer argument, application, `cerastes_old`, quantifier, pure contract, callee's quantified parameter, `const` array element, `const` structure member).
The 4 positives and 10 must-fail files are the cap of 14; the 2 pins stand beside it.

**Seen on the frozen driver:** every positive and must-fail draft is refused today only by "an argument of a quantifier that reads memory or names `cerastes_old`" at its quantifier lines. The pins are refused at exactly the pre-registered lines; the application, pure-contract, callee-parameter and quantifier rows print other texts of the same tag (call; quantifier position; `counted`'s 0062 item 7). Positives compile clean with `-Werror` on gcc 16 and clang 21 in both languages.
**Not run:** no Silicon; no outcome of a must-verify or must-fail draft is confirmed. `run_tests.py --check-headers` on the drafts: only the dangling `twin:` paths (they point into `tests/`).

**Phase B, when landing:** `tests/README.md`'s `memory/` row, the count pins of `scripts/test_run_tests.py`, retiring F-4's two files, the text-only rows' headers if any prose names a lifted text.

## 3. Pages (`S/mutator-tests/pages.md`)
One sentence becomes wrong (`annotations.adoc` 1633); three passages of `memory.adoc` want the new form. Tutorial drafts `mutator-tests/drafts/doc/arrays_stack.c` and `arrays_stack_error.c` (`postcondition` L25).

## Findings beside the task (fail closed, pre-existing, not A1's)
- `cerastes_old(x)` in a loop invariant outside a quantifier (and as a quantifier's argument there) is refused as "a conversion to or from a pointer type" plus "type `const void *`", not as an `old` refusal. Probe `mutator-tests/probe_loopold.c`. So the pins have no "`cerastes_old` argument in a loop invariant" row; a pin of that text would freeze a bad message.
- `(void)a;` on a local array is refused in c++20 ("the array `a` used as a value") and accepted in c23.
- A `char` member for an `int` parameter of `f` stays `forall_argument_mismatch` (the documented rule): `char` counts need a `char` parameter.

Counsel calls: none.
