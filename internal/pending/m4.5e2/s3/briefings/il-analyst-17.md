[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation, at most 8 jobs; runs
through Silicon, the self-test and regenerations under build/m4.5e2/local-run.lock; a single file through
Silicon needs no lock.]

Your role is il-analyst, instance 17. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, selftest_cases43.inc), build/m4.5e2/il/c3-mutations.md, and in
internal/encoding.md ONLY the two stale sentences named in item 5. Never yours: src/backend, tests/, scripts/.

You continue from build/m4.5e2/il-analyst-state.md; read it first (last PROVED snapshot refs/tmp/e2-il74; the
worktree's src/vir and src/viper equal it; next free name e2-il75), then build/m4.5e2/auditor-report-C-c.md IN
FULL (audit round three on the joined tree refs/tmp/e2-j42 = e2-il74 + the encoder's final form; its probe
sources are in build/m4.5e2/audit-C-c/{a,b,c,d,e,q,s,m,v,x,mut}/). THE SESSION WORKTREE IS NOW THE JOINED TREE:
src/backend/encode.cpp there is the encoder's final form with the gate OPEN (blob 6d6388e9: not yours, do not
touch it), tests/ holds Part C's new tests (not yours), and the build there is the joined build: so
`build/cerastes verify <file> --std=c23|c++20` in the session worktree now runs the real tool on a C file,
and you may use it for single-file probes of the auditor's programs (no lock for one file). The local
baseline for condition (d) is /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/
build/e2s3-base/vir (read-only; never write into that worktree).

YOUR TASK: THE FIXES OF AUDIT ROUND THREE in the checker and the lowering, in this order:
 1. X1, BLOCKING (exit 3 where the base rejects with a diagnostic: a regression): a `pure` application at an
    offset (`minfirst(p + 1, n - 1)`, `minfirst(a + 1, 3)`) whose CALLEE has a quantified clause with a read
    the bound variable does not index (ge_first reads `a[0]`), in a contract, a `check` and a loop invariant
    (auditor probes audit-C-c/b/b5a.c, b5b.c, b5d.c; the control b5e.c with a bare argument verifies; b5f.c:
    a clause that uses its pointers as values works at an offset). `forall_shape` (check.cpp about L2955)
    refuses such a read at a WRITTEN quantifier whose pointer argument is at an offset; `apply()` (about
    L6372 to L6427) has no such rule for a callee's quantified clause, so `apply_site_forall` hands the
    offset argument to `forall_expr`, whose backstop `fq_resolve` is an internal error. FIX, fail closed: in
    `apply()`, refuse an application whose pointer argument is at an offset when the callee's quantified
    clause, applied to that argument, would be refused by `forall_shape`'s offset-argument rules (the SAME
    predicate, not a copy of its text: factor it so that the two places cannot drift), at the application's
    C line, with a text that names the callee's clause and the home (M8). The auditor's note N4 says that
    such a refusal under a written quantifier is reported at the `pure` function's line: for the
    application, report at the APPLICATION. Rejection cases for the three positions; b5e and b5f's shapes as
    positives that still verify; the backstop in fq_resolve stays, with a comment that names the two
    checker rules in front of it. Is any OTHER rule of forall_shape's offset-argument family missing in
    apply() (the pointer argument used as a value; a dereference `*a` of the argument; two classes)? Go
    through forall_shape's rules one by one and say for each: applied in apply(), or why not needed, with a
    probe (the note N1 is an OLDER exit 3 with a BARE argument in a check: b5c.c: say what it would take, do
    not fix it: M4.8's list).
 2. V1 (W1's residue): a constant negative offset of an atom is still accepted where `eval_const` answers
    "unknown": a shift (`p + (-1 >> 1)`, `-(1 << 3)`), a 128-bit operand (`(__int128)0 - 1`), and in C++ an
    enumerator inside an operator (`QM + 0`, `0 - QP`); the function then verifies whatever its body does
    (audit-C-c/e/: e_r05, e_e01, e_r35, e_r36, e_r21, e_r17, e_r19, e_e05; table.txt lists 34 spellings that
    ARE refused). FIX, fail closed (the auditor's): in check.cpp's range-atom offset rule, an offset that is
    built ONLY of constants (no parameter, no variable: say how you decide it on the VIR) and whose value
    `eval_const` cannot give is refused at its C line: "write the offset as a constant the checker can
    compute" (M8). An offset with a parameter in it (`p + (k - 1)`, `p + (n - n + 1)`) stays accepted and
    held by the shape line. Do NOT extend eval_const. Rejection cases for the three classes; positives:
    `p + (2 - 1)`, `p + (N - 1)` with an enumerator N in C (what does C++ do with it today? say), a `bool`
    constant, `p + (k - 1)`. Does the same hole exist for the element atom's index and for a quantifier's
    or an application's argument (the auditor's A5 says every unfolded constant operator is refused there:
    confirm with one case each)?
 3. N5, a text: check.cpp's "at an offset that is not a constant" also answers `p + true`, `p + +1`,
    `p + -(-1)` and `p + (2 - 1)` as a quantifier's or an application's argument. Reword it to what the rule
    is: the offset must be written as an integer constant (a number or a named constant), with one example;
    no change to what is accepted.
 4. The mutation table (build/m4.5e2/il/c3-mutations.md): the auditor ran text mutants for X3a, X3b-1, X3b-2
    and M4 (none verified: Silicon's own precondition or postcondition check reports each): change those
    rows from "never verified (auditor; not run)" to "never verified (auditor; shown by a text mutant,
    round C-c)"; G2b and L-in-range stay "not run on their own cases".
 5. internal/encoding.md has two stale sentences that are yours (edg-backend's report 15): §2 about L218
    ("is not accepted yet (record 0065 item 7: Part C)") and about L65 ("a loop invariant admits it since
    Part D"): re-word each to what check.cpp does now; nothing else in that file.
Each fix: its cases; (d): THE BASELINE'S 3,738 CASES' FILES DO NOT CHANGE BY ONE BYTE, with a command whose
errors are visible; X1 and V1 are refusals, so their mutation is "the rule removed": the named rejection case
fails (run it). Snapshots from e2-il75, five conditions RUN locally. Hand back at a proved snapshot when done
or when your context passes about 35 minutes, with the state file exact.
Report 17 (build/m4.5e2/il-analyst-report-17.md): the snapshot row with the five conditions' outputs; item
1's rule-by-rule table; item 2's spellings table (refused / accepted, both modes, by a C probe each through
the session worktree's build/cerastes); every run with its command, as "local"; questions (fail closed or
unsound first); your token count.
