# edg-backend report 18 (session 3 of M4.5e2, Task 19: the joined proof on refs/tmp/e2-j45, and two corrections to encoding.md), instance 17

All runs "local". Nothing committed; in the session worktree only `internal/encoding.md` was edited; no src/, tests/, doc/ or scripts/ file touched, no `expect:` line changed, no ref created or re-pointed, no job of mine left running.

## (a) The joined proof on refs/tmp/e2-j45 (46ee349a): THE DIFF OF THE REJECTION RECORD IS EMPTY
`diff <lane>/build/e2s3-e59/rej.txt <lane>/build/e2s3-e57/rej.txt` printed nothing (rc 0; both 4215 lines). No differing line. (The proof script's tail prints only the last "changed:" line, `reject_range_at_offset.c [c23]` cerastes-unsupported_annotation 10 -> verified: the owner-retired staging pin of question 501, the same as at e57 and e58.)

Command: `bash build/m4.5e2/edg/proof-local.sh e2-j45 e59` (checks the ref out detached in the lane, builds `-j 8`, then under `local-run.lock` the three comparisons); summary `build/m4.5e2/logs/e59-proof.done`; outputs in the lane `build/e2s3-e59/{vir,rej.txt,regen}`.
- VIR self-test (11 s local, uptime load 1.08 at its start): "4081 lowering cases written, 726 rejection cases checked, 0 problems". Against the baseline's vir directory: 7,476 base files, 0 missing, 0 differ, 686 new files (343 new .vpr).
- Rejection corpus (64 s local, 8 jobs): 4215 lines, identical to e57's (and to e58's).
- Regeneration (52 s local at -j 8, uptime load 20.1 at its start, 37 s at -j 8 by the script's own count): "files expected 7832, written 7832, missing 0"; `vprdiff`: "7832 identical, 0 differences".
- Lane: HEAD 46ee349a, `git status --short` empty (0 lines), built; "constants: 0 gate-false, 0 lowered-false" (encoder unchanged, blob 6d6388e9).

## (b) internal/encoding.md (session worktree, uncommitted; before-copy `build/m4.5e2/encoding.md.before18`; edit script `build/m4.5e2/edit18.py`, run once; 8 replacements, each asserted to match exactly once, plus one `sed`)
Read: record 0065 item 10's last "Amended before the code" paragraph (S1, S2), `quantified_callee_offset` in vir.cpp (L2322) and its use at check.cpp L6483 and lower.cpp L29702.
Sentences changed:
1. §3, question 543's paragraph, its bold heading: "audit rounds C-c and C-d" -> "C-c, C-d and C-e".
2. §3, the same paragraph, the rule: "whenever an argument is an element address of pointer type ... and a `cerastes_forall` occurs anywhere ..." replaced by the rule as it is now: a `cerastes_forall` anywhere in a `requires` or `ensures` (presence test) AND (i) the argument for a parameter the callee's contract names (a `requires` atom's base, or a pointer parameter among the trailing arguments of a quantified `requires` clause) is any element address, or (ii) the argument for any other pointer parameter is one of Part C's forms (`p + c`, `&p[c]`, `a + c`, `&a[c]`, `c + p`); the row of a matrix (`m[1]`) for a parameter the callee does not name is accepted as before; and one new sentence: the shared predicate `quantified_callee_offset(g, args)` (vir.h, defined in vir.cpp) is called by `check.cpp`'s `apply()` and by `lower.cpp`'s guard in `apply_site_forall`, so the two cannot disagree. (The dropped clause "an argument the callee never names is refused too" was wrong and is gone.)
3. §3, "What is unchanged": added the matrix-row case (`mu(a, m[1], 3)` verifies as at the base; `ptr_spec_apply_quantified_callee_row.c` and its twin `_row_wrong.c`, one `check` error) and the two older internal errors behind the workaround (record item 10's (a) a call from code of a function whose `requires` applies a quantified callee to a pointer parameter no written quantifier subscripts, when the argument is not a variable, "the pointer a quantified read subscripts is not a variable"; (b) note N1), both fail closed, for M4.8.
4. §3, the stale pins sentence ("Pins whose forms this rule turns into rejections ... `ptr_spec_apply_offset_quant.c` ... `ptr_spec_loop_offset_apply.c` (one) ..."): replaced by "The pins that exist now": rejections `ptr_spec_reject_apply_quantified_callee.c` (nine rows) and `ptr_spec_reject_apply_unindexed_read.c`; accepted `ptr_spec_apply_quantified_callee_second_pointer.c` (+ `_second_pointer_wrong.c`), `ptr_spec_apply_quantified_callee_row.c` (+ `_row_wrong.c`), and for a callee without a quantified clause `ptr_spec_loop_offset_apply.c` (+ `_wrong.c`, `_frame_wrong.c`); the removed `ptr_spec_apply_offset_quant*` named as removed. (Existence checked by `ls`: the brief's two files, plus `_row.c`, `_row_wrong.c`, `ptr_spec_reject_apply_unindexed_read.c`, `ptr_spec_loop_offset_apply{,_wrong,_frame_wrong}.c`, `ptr_spec_apply_quantified_callee_second_pointer_wrong.c`. I did not read their `expect:` bodies beyond heads.)
5. §3, "What is refused": the question-543 entry now carries the two conditions and the matrix-row exception.
6. §8, last bullet ("what the encoder does not check"): "of any pointer argument at an offset when the callee's contract holds a quantified clause" replaced by the two conditions (question 543 and round C-e's S1; the one predicate serves checker and guard).
7. §3 head (Part C bullet) and 8. §8 paragraph head: "e2-j44" -> "e2-j45" (`sed`, two places); the §3 head also "C-c and C-d" -> "C-c, C-d and C-e".
Not changed: the record's item 8 "As built" still says the bare enumerator spellings are "(pinned)" (reported in reports 16 and 17); the pin counts "nine rows" is read from the test's head `expect:` lines (L38..L106, nine).

## (c) The lane
LOCAL LANE AT e2-j45 (the joined tree), built: HEAD 46ee349a, status clean, outputs `build/e2s3-e59/` (kept; e57's and e58's also kept). State file updated.

## Runs (all "local")
1. `bash build/m4.5e2/edg/proof-local.sh e2-j45 e59` (build in the lane, then the three comparisons): times and uptimes in (a).
2. `diff <lane>/build/e2s3-e59/rej.txt <lane>/build/e2s3-e57/rej.txt` (empty, rc 0); `git rev-parse --short HEAD` and `git status --short | wc -l` in the lane (46ee349a, 0).
3. `python3 build/m4.5e2/edit18.py` (once). Nothing else through Silicon.
