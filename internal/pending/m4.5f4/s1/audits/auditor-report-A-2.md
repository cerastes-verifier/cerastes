# Re-read of Audit A's and Audit AL's fixes (soundness-auditor, fresh) - report A-2

Snapshot S = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/build/m4.5f4/s1/audit-A2 (b8827f41), diff 0d050da1..b8827f41. Frozen binaries: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/build/m4.5f4/s1/a2fix/bin. Wall clock 15:48 to 16:17 EST (29 of 45 minutes). Advisor not called. Nothing edited or committed.

## Verdict

**No blocking finding.** AL B1 and B2 are closed. Four should-fix, four nits. Check 4 FAILS in part: SF2's new refusal depends on the order of declarations, and a program it should refuse verifies.

## How I ran

- Lint run from the worktree: `scripts/lint_viper.py`, `scripts/test_lint_viper.py` and `scripts/testdata/predicates/` are byte-identical to S's.
- `build/cerastes` and `build/cerastes-fe` were byte-identical to the frozen ones (`cmp`) at the start and before and after my rejection run.
- **A `viper_mutate.py --jobs 4` lane (PID 761445) was active the whole time.** I ran one driver or Silicon run at a time. Two batch tools ran beside it without Silicon verification: `regen_vpr.py -j 3` (Silicon timeout zero, 117 s) and `rejections.py -j 2`.
- **S's tests/ is stale for four files** (pre-run drafts); the worktree holds the test-mutator's first-run corrections (nit N1). `test-mutator-report-9.md` did not exist.
- Scratch: /tmp/claude-1000/s/641816129558/scratchpad/a2 (432 MB: `regen/`, `selftest/`, `run/`, `p/`, the attack files). No process of mine is running; `git status --short` of the worktree is 113 lines before and after, S is clean, no new `.pyc`.

## Checks

**1. AL B1 and B2 closed; two-return output lints clean - HOLDS.**
- Rebuilt on new Viper: `fh.vpr`, `dr.vpr` (frozen driver, c23) and S's `list_stack.vpr`, which is byte-identical to the frozen self-test's `listpl_stack.vpr`.

| Attack | Lint | Silicon alone |
|---|---|---|
| e1_forget_head_snapshot_moved.vpr | refused, 3 problems (lines 87, 47, 87) | verifies |
| e2_push_drops_rest_second_snapshot.vpr | refused, 4 problems | verifies |
| a1_moved_snapshot.vpr | refused, 3 problems | not run |
| a2_extra_snapshot.vpr | refused, 5 problems (one is the new value-rule rule) | not run |
| b8_snapshot_in_if.vpr | refused, 3 problems | not run |

- Controls `fh`, `dr`, `base`, `a1_control` are clean; `fh.vpr` fails in Silicon at the list row (line 87).
- My own further attempts were all refused: a store hidden on an `assert` line of the tail (0067 item 17, 4 problems), `inhale` in the tail, `var exm_L0__0: Ref := ...`, the snapshot as a call target, a bare `fold`/`unfold` over a link.
- Reading `snapshot_tail_end` (scripts/lint_viper.py:5024) and `list_snapshots` (:5050): every assignment is followed only by snapshots and `assert` lines up to `goto l_end` or `label l_end`. A path without a tail leaves the name arbitrary, which fails closed.
- AL SF1: `/tmp/claude-1000/al/tr/two_returns.c` verifies on the frozen binary and its Viper is lint clean (snapshots at lines 88 and 157). My `p/r2.c` (two stacks, a `switch`, four returns) verifies and is lint clean.

**2. AL SF2 to SF5, N1, N2 - HOLDS.**
- `python3 scripts/test_lint_viper.py ListPredicateTests`: 9 tests OK (24.7 s).
- The mutants are in the diff: T1 to T7, B1 to B3, U18 to U25, V7 to V9, A1 to A4, L18, SP1 to SP4.
- Round-1 attempts rebuilt on new Viper: b2a, b2b, b2b_mapped, b2c refused (SF2); b6a refused, 2 problems (SF3); b4 refused (SF4); b9 refused (N1).
- b11 (bare-name unit over a parameter) is clean by design: the encoder writes it (`list_bare.vpr`). Over a result the lint refuses it (A1), and the encoder's own refusal is pinned by `own_list_reject_instance_over_result.c`.
- N2: both dead pieces are gone.

**3. Audit A SF1 - HOLDS, with one consequence (S2).**
- Code: `separation_rows` (src/vir/lower.cpp:10068) is called at :10170 before the folds (:10183) and `instance_rows` (:10189) at a call, and at :10252 before :10262 and :10275 at a return.
- Emitted (`regen/tests/memory/own_list_pair.c.c23.vpr`): four separation rows at 237 to 240, folds at 241 and 260, held rows 279 and 281, pair row 283, snapshots 284 and 285, `label l_end` 287.
- No other row moved: `a8/vpr` (Part A as audited) against my regeneration with the frozen binary: 8944 compared, 8876 identical, 68 differ only in where their separation rows stand (same rows, same line count, all else in the same order), 0 other.
- `own_list_hand_twice_return.c`, `_swapped.c`, `_call.c`: exactly one `permission`, exit 1, no `internal`, in c23 and c++20.
- The lint reads the new order: 117 files clean (114 kept `own_list_*` and `pred_two_chunks_*` Viper of the frozen regeneration, plus the three `listpl_*` self-test files).

**4. Audit A SF2, SF3 - FAILS in part (S1).**
- SF2 as probed by the fixer holds: m1 to m4 at L4, h1.c at L5, `unsupported_annotation`, M8, exit 2. The pins `own_list_reject_marked_leaf.c` and `_marked_holder.c` pass in both modes.
- **SF2 is bypassed by declaration order: `p/m9.c` verifies in c23 and c++20.**
- SF3 holds: s3.c and s3b.c at L6, `unsupported_annotation`, M4.8; `own_list_reject_written_clause_beside_list.c` keeps D8's message; a depth-2 holder and a by-value holder give the same message on the old and new binary.
- Nothing correct is newly refused: the 12 `own_list_*` positives verify in c23 and c++20 on the frozen binary.

**5. SF4, SF5, messages - HOLDS, with a test gap (S4).**
- SF4: `fa/mix.c` (L31) and `fa/l3.c` (L8) give `cerastes-unsupported_expression ... (record 0071: the loops over such a list are built in M4.5f4 Part C)`, exit 2. The check (src/vir/check.cpp:7947) and the lowering's backstop (lower.cpp:21825) test the same condition.
- SF5 (b): `own_list_store_unowned_live.c` gives one `permission` at L26 in both modes.
- SF5 (a): `tests/viper-smoke/memory/s58_value_rule_offset_fail.vpr` gives one error at 499.12; my copy without `(offset_of(t__3) == 0) &&` verifies.
- Messages: no nested backticks in the 114 maps. The fold's entries read "Viper's own fold of the list `X` owns" and "... of the empty list that ends the list `X` owns".

**6. Behaviour-neutral - HOLDS, reproduced myself.**
- `regen_vpr.py --cerastes a2fix/bin/cerastes`: 8968 written, 0 missing. `vprdiff.py base/vpr`: 8854 in both, 8854 identical, 0 differences, 114 only in new.
- `rejections.py --base base/rejections.tsv`: removed only `reject_owning_field_recursive.c` [c23, c++20]; 67 added, all `own_list_*`; no changed line; no MISMATCH.
- Frozen `cerastes-vir-selftest` (output into scratch): `4245 lowering cases ..., 940 rejection cases checked, 0 problems`. All base files are byte-identical; six new files (three `listpl_*` with maps).

## Findings

### Blocking
None.

### Should fix

**S1. SF2's refusal depends on declaration order; a marked list leaf is still accepted.**
- Where: src/backend/encode.cpp:35268-35277. The test is `holds_list(*mt.t.pointee->struct_type)` on the VIR structure, which has no members yet while the pointee's own `struct_info` is in progress.
- Program (/tmp/claude-1000/s/641816129558/scratchpad/a2/p/m9.c): `struct node;` then `struct stack { CERASTES_OWNING CERASTES_REF_TO_UNINIT struct node *head; };` then `struct node { struct stack *owner; CERASTES_OWNING struct node *next; int value; };` with round 1's m2 function. Result: `verified` in both modes.
- The same with `next` before `owner` (m9c.c), or the node declared first (m6.c, m7.c), or no back pointer (m8.c), is refused.
- Not shown unsound: this is round 1's SF2 state again, where five probes found no wrong program; I added none. The unmarked twin (m10.c) verifies with its list instance, so the instance itself is not order dependent.
- Fix: decide from the EDG type (walk the pointee's field list for an owning member that points to the pointee, through owning members, as `owning_reaches` does), or defer the test until every `struct_info` has returned. Add a second line in `close_source` (near :7657): a marked cover whose pointee holds a list is rejected at the atom, where every type is complete. Pin m9.c as `rejected cerastes-unsupported_annotation @ L4`.

**S2. SF1's order adds a `permission` error where the leaf is unset or not held.**
- `own_list_create_head_unset.c` and `own_list_store_through_alias.c` (worktree versions): the pre-fix binary (`a/bin`) reports two errors, the frozen one three. The new one is "promises the list `r->head` owns on return, but it may share a block with a block site of the `ensures`", for an indeterminate or unheld pointer.
- The test-mutator changed the pre-registered `expect:` lines of both after the first run; the header of the first says "for the orchestrator's confirmation". That is yours to confirm under invariant 1.
- Option (a): accept, confirm the two corrections, and say so in record 0071 item 4.
- Option (b): write each instance's separation rows inside its fold-on-demand block, right before the `fold` statement. Tested on Viper (`sepin.py` in scratch):
  - hand-twice at a return and at a call: one error each, the separation row, no `if.failed`.
  - create_head_unset and store_through_alias: the separation row no longer fails; only the flag row and the fold's own rows do.
  - `own_list_pair` and `own_list_push`: still verify.
  - Cost: `lint_list_separation` (scripts/lint_viper.py:5565), the fixtures and S58's order follow again.

**S3. The lint refuses the encoder's output for a `return` inside an ordinary loop of a function whose `ensures` hands back a list.**
- `p/r1.c`: the driver reports the known false alarm (`permission` at the return, exit 1). The lint on its Viper gives 2 problems at line 95: "the back edge of this predicate loop has 0 token leak rows" and "0 rows `assert forperm x: Ref [PL_node__0(x)]`".
- `lint_loop_row_presence` (scripts/lint_viper.py:6230) reads the fold on demand in the return's tail as making the loop a predicate loop; the encoder does not.
- Outside the fix diff; found while testing AL SF1's claim. Fail closed, no such test today, but check.sh goes red at the first one.
- Fix: the lint's loop classification skips a fold-on-demand block that ends in `goto l_end`; or the reader refuses the form naming Part C. Either way with a pin.

**S4. SF4's refusal has no C-level test.**
- Only the self-test case `listpl_predicate_loop_names_part_c` (src/viper/selftest_cases53.inc:533) holds its text. `own_list_reject_loop_calls_push.c` is refused earlier by the reader with another message.
- Fix: file `fa/mix.c` as a must-reject test (`rejected cerastes-unsupported_expression @ L31`).
- The tag is `unsupported_expression` for a loop, where the briefing said `unsupported_statement` (il-analyst report 7 flags it): decide or record it.

### Nits

- N1. Four test files differ between S and the worktree: `own_list_create_head_unset.c`, `own_list_create_next_unset.c`, `own_list_store_through_alias.c`, `pred_two_chunks_alias_unheld.c`. The drafts in S fail on the frozen binary; the corrected versions match it in c23 and c++20. `create_next_unset` lost its `leak` and `alias_unheld` gained a `lifetime` at L28. All four are `expect:` edits after a first run.
- N2. The C sources of `list_two_returns.vpr`, `list_bare.vpr` and `list_pair.vpr` are not in the repository (two_returns.c is round 1's /tmp file), and `list_two_returns.vpr` is the c++20-mode output. Store each `.c` beside its fixture.
- N3. Message wording, not in the diff: "... and folding one node back needs this function `s->head->next` to have a value; it may not have one here" (map of `own_list_fold_at_call_value_unset.c`).
- N4. A waiter shell that is not mine (PID 558366, `until ! pgrep -f "viper_mutate.py --vpr-dir"`) matches its own command line and will not end by itself. I left it.

## Reproduced / not reproduced

Reproduced: everything under checks 1 to 6 above, including the regeneration, the rejection record and the self-test on the frozen binaries; the row-order comparison against `a8/vpr`; 105 c23 runs (every `own_list_*` and `pred_two_chunks_*` test of S, 4 stale files failing) and 29 c++20 runs, one at a time, none with `internal` in its output.

Not reproduced: the full `test_lint_viper.py` (1904), `test_lint_mutate.py` (59), `test_viper_tokens.py` (110); the lint over the 4245-file self-test corpus; the fixers' 191-run `own_list` pass; any `viper_mutate.py` evidence.

Not determined:
- Whether m9.c's accepted shape can verify a wrong program. A leak probe through the marked leaf under that declaration order would settle it.
- Option (b) of S2 at a loop's entry or back edge (Part C).
- c++20 for the negative tests outside the 29 files run.