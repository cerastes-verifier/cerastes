# lint-owner-b report 1 (S15 session 5): Audit L1 S1-S4 and Audit L2 B1, SF1, SF2 closed in the lint; the diff for the re-read is /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s5/lint-owner-b/since-l2.diff

[R] read or run this session; [I] inferred. Counsel calls: none. No Silicon run (texts through the silicon_timeout hook). Briefing 3 (Part M rows): NOT taken, my context is past 300k tokens (an estimate, not measured): give it to a fresh agent.

Files and sha256: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s5/LINT7-READY (its last block). New fixtures to git add: scripts/testdata/part_sp/{ro_gp_{two_guarded,two_members,two_calls,range_behind_call,three_calls,two_statements,two_guards,two_ranges},ro_guard_two}.vpr(.map) [R].

## What each rule now accepts
- S1, stored address: a value in a v_ptr_* store names a read-only block (GB_K, ga_K) or a temporary holding its address only inside a cell read, offset_of, len or a parenthesized comparison. Cost: storing what a pure function returns for K's address is refused [I].
- S2, guards of a gp lend: the antecedent of the call's own `G ==> (perm(X) > none)` row for that place: amounts, holding rows, range row, `if` of the range rows. S3: divisor = 1 + the callee's amt formals; a second place's share behind its own guard.
- B1 (not the auditor's trial; no pattern of a group's first row): each holder call takes one liveness row per tagged block the callee holds, in call order (ro_body's own pending logic); its rows run from there to the next call's liveness row or the next holder call, plus its line. A call that finds none is refused.
- SF1, cover guard: the G of a conjunct `G ==> .. acc(lvloc(block_of(p)).lv, ..) ..` of the method's clauses or loop invariants (a __wf takes its method's), p the cover's pointer; a cover behind any other condition is refused where it stands (a __wf line of a const array has no other rule).
- SF2: the own tie behind parentheses.
- Mutant classes: ro-gp-address-spelled, ro-gp-guard, ro-gp-other-call, ro-guard-cover-atom; wf-own-tie has a parenthesized form. New tests fail on the lint before each fix [R]; 0 survivors over the fixtures [R].

## Proof [R]
- On the final files: 1450 regenerated const_*/str_* texts and 1425 read-only-tagged texts of base/vpr and base/st: 0 reports (/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s5/lint-owner-b/lint-regen2.log, lint-tagged2.log). GuardedRow/OwnTie/PointerGlobal 33 OK; 14 affected lint_viper classes (202 tests) OK; 10 affected lint_mutate classes (42 tests) OK after one message word ("read-only") and a rerun of RoGuardClassTests.
- Whole suites: stopped on your order. Before the stop (lint sha 644063): lint_viper 11 of 12 shards ran; 10 OK, shard 8 had one failing test (my signature change to _held_lend_context_ok, restored); shard 9 and lint_mutate unfinished.
- NOT run: whole base/vpr + base/st. Untagged files cannot differ: every change is gated on a read-only tag [I].

## Open, fail closed (none new)
- K[1] beside a cell atom whose guard reads memory or a global (audit src3/c_field, c_glob, c_idx: 2, 3, 2 reports) and the string-literal holder g6s (3) [R].
- `grd(c ? gp : gp)`: 60 reports, the lint demands an own amount the lowering does not write (older lint the same; g/mix.c:717) [R].
- A range lend and another holder call in ONE expression: the record 0081 item 7 rule refuses the lm__ lines (older lint the same; g/kinds.c) [R].
- Not built (audit notes): N3 (the call's amount argument is not compared with its rows' amount), N4, N5, one wrong guard in all rows of a call.
