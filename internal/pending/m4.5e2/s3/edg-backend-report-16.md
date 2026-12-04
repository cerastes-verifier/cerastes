# edg-backend report 16 (session 3 of M4.5e2, Task 17: the joined proof again on refs/tmp/e2-j43, and encoding.md), 2026-12-04, instance 15

All runs "local" (this workstation; no ssh tried). Nothing committed; in the session worktree only `internal/encoding.md` was edited; no test, `expect:` line, src/ or scripts/ file touched; no ref created or re-pointed; no job of mine left running (the java/Silicon processes on the machine at the end are the test-mutator's `timed_run_tests.py`).

## (a) The joined proof on refs/tmp/e2-j43 (4aa7a2f4)
Command: `bash build/m4.5e2/edg/proof-local.sh e2-j43 e57` (checks the ref out detached in the lane, builds `-j 8`, then under `local-run.lock` the self-test, the rejection corpus, the regeneration); summary `build/m4.5e2/logs/e57-proof.done`; outputs in the lane `build/e2s3-e57/{vir,rej.txt,regen}`.

**THE DIFF OF THE REJECTION RECORD IS EMPTY**: `diff <lane>/build/e2s3-e57/rej.txt <lane>/build/e2s3-e56/rej.txt` printed nothing (both 4215 lines against the baseline's 4221). So the differing runs against the baseline are exactly report 14's 22 runs; no new line, no line that differs. Nothing to report on an invariant 1 matter. (The proof script's tail prints only the last "changed:" line, `reject_range_at_offset.c [c23]`, a staging pin of question 501: expected.)

- VIR self-test (15 s local, uptime load 5.95): "4082 lowering cases written to build/e2s3-e57/vir, 708 rejection cases checked, 0 problems". Against the baseline's vir directory: 7,476 files (3,738 cases), 0 missing, 0 differ, 688 new files (344 new .vpr). (il74: 4080/698; the il-analyst's report 17 says the same 4082/708 and 0 differ.)
- Rejection corpus (66 s local, 8 jobs): as above.
- Regeneration (65 s wall, 49 s at -j 8, uptime load 21.3 at its start: the test-mutator's run beside it): "files expected 7832, written 7832, missing 0"; `vprdiff`: "7832 identical, 0 differences".
- Lane: `git -C <lane> rev-parse --short HEAD` = 4aa7a2f4, `git status --short` empty (0 lines), built; the script's last line "constants: 0 gate-false, 0 lowered-false" is right.
- `git rev-parse` of `src/backend/encode.cpp` in e2-edg56 and e2-j43: both 6d6388e9 (the encoder did not change).

## (b) internal/encoding.md (session worktree, uncommitted; before-copy `build/m4.5e2/encoding.md.before16`; edit scripts `build/m4.5e2/edit16.py`, `edit16b.py`, each run once)
Diff size: 82 insertions, 5 deletions.
(i) The wrong sentence of the §3 Part C bullet ("Call rows"): "the markers and `owning(n)`'s merge follow the bounds; none stays refused at an offset" now says the markers follow the bounds, no loop or marker form stays refused, and `owning(n)` on a parameter beside a range atom at an offset (or an element atom) on the SAME parameter is refused by the encoder at the parameter's line (`unsupported_annotation`; `owning(n)` is `p == NULL || owns_range(p, n)`; a second range on one parameter, item 1, M4.8; `check.cpp` behind it; probes r46, r47; `ptr_spec_reject_owning_n_offset.c`, lines 9 and 15).
(ii) What round three changed:
 - X1: a new paragraph in the `pure` application section (the text of the refusal, `apply()`, `read_not_indexed_by_bound`, `ptr_spec_reject_apply_unindexed_read.c` L22, L33, L41, the bare argument verifying in a contract, N1's older exit 3 in a `check` for M4.8, the value-use clause accepted at an offset).
 - V1: "A constant negative offset is refused in two places" became "...in two places, and an offset built of constants that the checker cannot compute in a third", with the third place's text, tag (`unsupported_expression`), its pins (`..._shifts.c` L10, L17; `..._enumerator.cpp` L11) and the il-analyst's report 17 section 3 table quoted (one markdown table, mode by mode). The earlier sentence "Still accepted: ... an unsigned wrap (`0u - 1`)" was WRONG after round three (`0u - 1` is rejected now) and is removed.
 - `c + p`: the sentence "`c + p` is not listed by the record and no test or probe names it ... not claimed here" replaced by the accepted form (one node, byte-identical Viper, `ptr_spec_argument_constant_first.c` and its `_wrong` twin; an atom's base keeps rejecting `k + p`).
 - The quoted text of the refusal of a non-constant argument offset re-worded to the new text ("not written as an integer constant (a number or a named constant, as in `p + 1`; not `p + k`, `p + (2 - 1)` or `p + true`: ...)"), both the quantifier's and the application's; the list of spellings gains `p + (2 - 1)` and `p + true`.
 - §8's last bullet gains V1 and X1 among what the checker refuses; the first lines of the §3 bullet and of the §8 paragraph say the encoder is unchanged at e2-j43 and the checker/lowering differ.
(iii) Check of every statement about what is refused or accepted against record items 7 to 10 as in the worktree (read items 7, 8, 9, 10 in full). Disagreements found:
 1. FIXED: the two above (the wrong sentence; `0u - 1` accepted).
 2. FIXED: the `c + p` "not claimed" sentence (record item 10, question 539).
 3. NOT FIXED, the record's: item 8 "As built" says the bool/enumerator offset spellings are "(pinned)": "an enumerator is accepted in C23 and refused in C++20; an enumeration parameter is refused in both (pinned)". `grep -l enum tests/memory/ptr_spec_* tests/memory/negative/ptr_spec_*` finds only `ptr_spec_reject_negative_constants_enumerator.cpp`, which is an enumerator INSIDE an operator (`p + (QM + 0)`, V1). No test names a bare enumerator or an enumeration parameter as an offset, so the record's "pinned" is not true for those two; encoding.md now says so in words. Fail closed either way (the encoder refuses; C23's accepted bare enumerator is the only open side). For the orchestrator: either a pin is added or the record's word is changed.
 4. Not disagreements, checked: items 7's bases (pointer parameter only; global, array member, row, result refused), the ordering as a statement, the overflow row's drop rule and "no conversion peeled", the qualifier refusal, the value form over structures, `*(p ± i)` in a contract and `(p + i)->x` rejected, the invariant's `*(p + i)` rejected until Part D, the measure; item 8's offset operand, partner rule, row-pointer refusal, markers, loops, block sites (F1); item 9's respelling refusal (F4) and spellings in messages; item 10's two-roots tie, `&*(p + c)` per mode, `p - c`, negative `c`, the global-plus-constant rule (question 510), the integer-constant rule (question 536). The text of those statements agrees with the record.
 5. The Viper lines quoted in §3 are from the e2-edg56 probe (kept Viper `probe56k`); the e57 regeneration is identical to the baseline and the checker's three changes (X1, V1, N5's text) emit no Viper for any program that verified before, so the quoted lines stand; I did not re-run the probe on e2-j43 (not asked).

## (c) The lane
LOCAL LANE AT e2-j43 (the joined tree), built: HEAD 4aa7a2f4, status clean, built by proof-local.sh; outputs `build/e2s3-e57/` (kept). State file updated.

## Runs (all "local")
1. `bash build/m4.5e2/edg/proof-local.sh e2-j43 e57` (build in the lane, then the three comparisons): see (a) for times and uptimes.
2. `diff <lane>/build/e2s3-e57/rej.txt <lane>/build/e2s3-e56/rej.txt` (empty); `git rev-parse` of the two encode.cpp blobs; `git diff --stat refs/tmp/e2-edg56 refs/tmp/e2-j43` (4 files: the record, selftest_cases43.inc, check.cpp, lower.cpp).
3. Nothing through Silicon beyond the proof's own regeneration.
