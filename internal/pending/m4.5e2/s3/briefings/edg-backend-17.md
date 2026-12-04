[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md.]

Your role is edg-backend (instance 17). Yours: the local lane, every composed snapshot and joined proof,
internal/encoding.md. Never yours: tests/, scripts/lint_*, src/vir, src/viper; no edit of src/backend (the
encoder is final: blob 6d6388e9).

You continue from build/m4.5e2/edg-backend-state.md; read it first, then build/m4.5e2/edg-backend-report-17.md
(the joined proof on e2-j44: e58) and build/m4.5e2/il-analyst-report-19.md: the checker changed ONE LAST TIME
(the second re-read's finding S1; record 0065 item 10's last "Amended before the code" paragraph, commit
6dcad27c: the rejection of an application of a quantified callee is exactly what the base did not accept; a
matrix row for a parameter the callee does not name is accepted as before; one predicate shared by the
checker and the lowering's guard). The orchestrator has cut refs/tmp/e2-j45 (46ee349a) = e2-il78's tree + the
unchanged encoder = the session worktree's src/.

Task 19:
(a) THE JOINED PROOF, on refs/tmp/e2-j45 in the lane (check it out, build, status clean; proof-local.sh, tag
    e59): the VIR self-test (0 problems; the baseline's 3,738 cases' files byte-identical); the regeneration
    (7,832 identical); the rejection corpus: `diff` of your e59 record against e57's (the lane's
    build/e2s3-e57/rej.txt) must be EMPTY; if not: every differing line FIRST, change nothing.
(b) internal/encoding.md (yours; the session worktree, uncommitted): (i) the paragraph on question 543's rule
    gets the rule as it is now (the two conditions; the row of a matrix for an unnamed parameter accepted as
    at the base; the shared predicate `quantified_callee_offset`; the two older internal errors behind the
    workaround, from record item 10); (ii) the stale sentence about L1389 that names
    ptr_spec_apply_offset_quant.c and its wrong twins as pins (they were removed) and lists
    ptr_spec_loop_offset_apply.c and its twin as hit (they were repaired): name the pins that exist now
    (`ls tests/memory/negative/ptr_spec_reject_apply_quantified_callee.c tests/memory/
    ptr_spec_apply_quantified_callee_second_pointer.c`); list every sentence you changed.
(c) Leave the lane at e2-j45, built, clean: "LOCAL LANE AT e2-j45 (the joined tree), built" in your state file.
Report 18 (build/m4.5e2/edg-backend-report-18.md): (a) with the diff's result FIRST; (b); every run with its
command, as "local".
