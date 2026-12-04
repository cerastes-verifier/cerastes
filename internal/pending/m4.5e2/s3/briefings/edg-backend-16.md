[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md.]

Your role is edg-backend (instance 16). Yours: the local lane, every composed snapshot and joined proof,
internal/encoding.md. Never yours: tests/, scripts/lint_*, src/vir, src/viper; no edit of src/backend in this
instance (the encoder is final: blob 6d6388e9).

You continue from build/m4.5e2/edg-backend-state.md; read it first, then build/m4.5e2/edg-backend-report-16.md
(the joined proof on e2-j43: e57) and build/m4.5e2/il-analyst-report-18.md: the checker changed ONCE MORE
(question 543, record 0065 item 10 as amended at commit d838002f: a `pure` application at an offset whose
callee's contract holds a quantified clause is REJECTED at the application's line; two message texts). The
orchestrator has cut refs/tmp/e2-j44 (174741ea) = e2-il76's tree + the unchanged encoder = the session
worktree's src/.

Task 18:
(a) THE JOINED PROOF ONCE MORE, on refs/tmp/e2-j44 in the lane (check it out, build, status clean;
    proof-local.sh, tag e58): the VIR self-test (0 problems; the baseline's 3,738 cases' files
    byte-identical); the regeneration (7,832 identical); the rejection corpus: `diff` of your e58 record
    against e57's (the lane's build/e2s3-e57/rej.txt) must be EMPTY (the new refusal can only meet an
    application at an offset, which no test of the base has); if not: every differing line FIRST, change
    nothing.
(b) internal/encoding.md (yours; the session worktree, uncommitted): your predecessor wrote X1 as "a refusal
    when the callee's quantified clause has an unindexed read": REPLACE it by the rule as it is now (record
    item 10's paragraph on question 543: the application at an offset is rejected whenever the callee's
    contract holds a quantified clause; a callee without one is applied at an offset as before; the
    workaround; N1 unchanged and older), and the two reworded checker texts (what to write for a
    constants-only offset; "in C++ an enumerator cannot be used in an offset": record item 8 now says that
    in C++20 NO spelling of an enumerator is an atom's offset: a cast enumerator verified before the rule:
    bring your table's C++ rows to that). Grep the file for "unindexed" and "quantified clause" and list
    every sentence you changed.
(c) Leave the lane at e2-j44, built, clean: "LOCAL LANE AT e2-j44 (the joined tree), built" in your state file.
Report 17 (build/m4.5e2/edg-backend-report-17.md): (a) with the diff's result FIRST; (b)'s changed sentences;
every run with its command, as "local".
