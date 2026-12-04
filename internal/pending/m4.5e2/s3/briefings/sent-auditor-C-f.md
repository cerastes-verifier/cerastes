You audit one small diff of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3), read-only.
A wrong program reported as "verified" is the worst outcome; say plainly what you ran and what you only read.

THIS IS THE LAST RE-READ OF ONE CONDITION. Read first, in
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/: auditor-report-C-e.md (the
second re-read, on refs/tmp/e2-j44: the rule of question 543 holds; finding S1: it also rejected a program
the base verified: a matrix ROW passed for a pointer parameter the callee's atoms and quantified clauses do
not name; its probes: build/m4.5e2/audit-C-e/d/, h/, table-xb.txt) and il-analyst-report-19.md (the fix).
Record 0065 item 10 (the session worktree's internal/decisions/0065-..., its two paragraphs "Amended before the
code" on question 543 and on round C-e's S1) states the rule: an application of a `pure` function whose
contract holds a quantified clause is rejected at the application's line exactly where the BASE did not
accept the argument: (i) any element address for a parameter that an atom or a quantified clause of the
callee names; (ii) one of Part C's forms (`p + c`, `&p[c]`, `a + c`, `&a[c]`, `c + p`) for any other pointer
parameter. A matrix row for a parameter the callee does not name is accepted as before this milestone.

THE SNAPSHOT is refs/tmp/e2-j45 (46ee349a); source in /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/
m4.5e2-audit; THE DIFF is `git diff refs/tmp/e2-j44 refs/tmp/e2-j45 -- src/` (vir.h, vir.cpp, check.cpp,
lower.cpp: 169 insertions, 105 deletions; self-test cases). The built binary of this tree is the session
worktree's build/cerastes (check that `diff -rq` of that worktree's src against the audit worktree's src is
empty and that the binary is not older than src/vir/vir.cpp; do not build):
  cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3 && . build/env.sh && \
  export TMPDIR=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/tmp && \
  build/cerastes verify <file> --std=c23|c++20
Keep ALL your probe files under that worktree's build/m4.5e2/audit-C-f/ (it exists); write nowhere else; at
most 4 probes in parallel (a proof and a test run are on this machine: no time is a finding). The pre-session
binary for dating is /home/mborland/Documents/cerastes/cerastes/build/cerastes (read-only use, as before).

Items:
 1. THE ONE PREDICATE (`quantified_callee_offset` in vir.h/vir.cpp, used by check.cpp's apply() and by the
    guard at the top of lower.cpp's apply_site_forall): read it. (a) `named`: is it the base's set exactly
    (`git show aeffe16c:src/vir/check.cpp`, apply(): the base of a requires atom; a pointer formal among a
    requires quantifier's trailing arguments)? A callee whose quantified clause is ONLY in its ENSURES names
    nothing by that set: what happens to `g(a + 1, n)` and to `g(m[1], n)` for it, and is each right (the
    lowering does not instantiate an ensures clause at an application)? (b) `matrix_row_decay`: Subscript
    form, constant index 0, over a row: can anything that is NOT a base-accepted row pass it (an index 0 of
    a non-row; a row at a NON-constant index `m[i]`; a row of a row parameter; a row of a member matrix; a
    three-dimensional `c[1][0]` and `c[1]`; a row at an offset `m[1] + 1`, `&m[1][1]`; a cast or a
    conditional of rows), and is every base-accepted form passed (run the base binary on each form you try:
    what the base verified must verify now, what the base rejected must be rejected now, for an UNNAMED
    parameter of a quantified callee, in a check, a loop invariant and a contract)?
 2. THE CRITERION AGAIN, mechanically: rerun EVERY class Q file of your round C-e table (table-xb.txt and the
    h-probes): each still exits 2 with one error at the application's line, both modes (one table: file,
    mode, C-e outcome, now); your d-probes: d03, d05, d09, d12, d13 verify, d10 fails as at the base, d11,
    d01, d02, d07, d08 as at the base; N1's b5c, x07n, x07x byte for byte; the workarounds and their twins.
    No exit 3 that is not N1's or the older call-binding error.
 3. The guard and the checker cannot drift (one predicate): is there any OTHER path into apply_site_forall
    or any other place where the lowering reads an application's arguments into a callee's quantified
    clause; with the guard removed in your head, what would an unnamed row do (the il-analyst: with the
    guard off all 8,162 output files are byte-identical)?
 4. The diff holds nothing else (collect_quantified_formals moved from check.cpp's class to vir.h/vir.cpp: is
    the moved function identical; a re-worded comment).
For every item: holds / does not hold / not determined, with the probe or the lines. Findings marked blocking,
should-fix or note; a wrong program that verifies, or a program the base verified that is now rejected, or
an exit 3 that is not an older one, FIRST. You never edit, commit or push. Return the complete report as
your final message; the orchestrator saves it.
