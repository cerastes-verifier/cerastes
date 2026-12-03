You audit one snapshot of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3), read-only.
A wrong program reported as "verified" is the worst outcome; say plainly what you ran and what you only read.

This is the SHORT CLOSING READ of audit round X of M4.5e2 (session 2): Part X, question 343's explicit `permission`
row for a structure-pointer argument and result (record 0065 item 11). Round X itself ran on refs/tmp/e2-x20 and
found no wrong program that verifies and no new internal error; its report is
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2/build/m4.5e2/auditor-report-X.md (read it
first: it is your predecessor's, a fresh instance per round). You read ONLY what changed after it. Budget: about
twenty minutes; do not re-audit the lowering.

The snapshot is refs/tmp/e2-x21 (c80c7ba120) in the worktree
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-audit (detached, checked out at it) and in the
box lane ~/cerastes-e1e2/audit on matt@clang4.cpp.al (shipped and built from it; `git status --short` empty).
Drive the lane, if you need a run, with
`cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2 && export TMPDIR=$PWD/build/m4.5e2/tmp &&
. build/m4.5e2/box.env && scripts/box_lane.sh run audit sh -c '<command>'` (4 jobs; one run at a time; you may read
the session worktree but never write it; `build/cerastes verify <file> --keep-vpr`, `--std=c++20` for C++). Your
predecessor's probes are in the lane under build/audit-X/.

What changed, `git diff refs/tmp/e2-x20 refs/tmp/e2-x21` in the audit worktree:
1. src/vir/lower.cpp: NOTHING (check it: `git diff --quiet refs/tmp/e2-x20 refs/tmp/e2-x21 -- src/vir/lower.cpp`).
   So the flip proof (826 regenerated entries, 1,729 rows, 4 bindings, each file reducing exactly to its baseline)
   and the re-run of all 425 changed test files (826 verify runs, every outcome as before) stand on the same
   lowering your predecessor read.
2. src/viper/selftest.cpp (+4 -2 against e2-x20): `is_struct_pointer_row` keyed tighter, on round X's note 7: a row
   is excluded from the hits of an expectation that names no message only if its category is `permission` AND its
   message STARTS with "passes " or "returns " AND ENDS with ", which may point outside the structures this function
   holds". The il-analyst's proof: self-test 3738 / 641 / 0 problems, output byte-identical, and with the start
   test inverted 17 older cases report problems (build/m4.5e2/il-analyst-report-4.md in the session worktree).
3. Tests (the test-mutator's reports build/m4.5e2/test-mutator-report-3.md and -4.md):
   tests/memory/negative/range_struct_past_end_live.c now registers TWO `permission` rows at its call line (round
   X's blocking item 1; settled with the advisor: where the callee holds an atom on the parameter the line reports
   the new row and then the callee's own row; the frozen pre-flip build reports one error at that line and none at
   the closing brace); three new files: tests/memory/range_struct_pass_matrix_member.c (verified: the binding from
   C, NULL, a `?:` argument), tests/memory/negative/range_struct_past_end_cond.c (a `?:` argument, one error,
   "passes a pointer, ..."), tests/memory/negative/range_struct_past_end_owns_callee.c (round X's d01 shape: two
   rows at the call, pinning the two-report shape); the doc example
   doc/modules/ROOT/examples/memory/range_struct_past_end_error.c. All ran once and pass as registered.
4. Documents: record 0065 item 11's "As built" paragraph (internal/decisions/0065-…md), the amendment lines at the
   ends of records 0064 and 0028, doc/modules/ROOT/pages/memory.adoc ("Ranges of structures": the new paragraph
   and the narrowed limit), error-messages.adoc (the permission bullet), dev/architecture.adoc, internal/encoding.md.
5. NOT your subject, though the diff shows them: the 40 tests/viper-smoke/memory/s52_*.vpr files and the
   il-inventory sections (hand-built Viper of spike S52 for the NEXT session's parts; committed on the branch
   between the two snapshots) and the record's amendments of items 1, 7 to 10 and 14 (rules for Part C and Part
   D, which are not built).
What was decided on round X's findings (do not re-open, but say if a statement below is FALSE): issue 2 (two
reports at one line where the callee also holds an atom) stays as built and is said in the record and on the
page; issue 3 (the exit 3 through a by-value structure's pointer leaf) is listed with a question to the owner;
issue 4's failing path of the quantified row is pinned next session with Part D; issue 5 (the old exit 3 of
`gw(&v[c ? 1 : 0])`) is listed for M4.8, its cure not taken because the lint does not read the binding.

Your items, each with a verdict (holds / does not hold / not determined) and what is behind it (ran or read):
A. lower.cpp is unchanged between the two snapshots.
B. `is_struct_pointer_row` as tightened: it excludes exactly Part X's two message forms; the "passes a pointer, …"
   and "returns a pointer, …" texts are covered; no other row of the lowering can match; anything an older
   self-test case can still hide that round X's note 7 did not already say.
C. The four test files of item 3: each must-fail row is the report it names, once per registered row, at the
   line it names (run them if you doubt a row; they passed in lane work); the positive exercises the binding
   (check its kept Viper has a `b__` line) and has a failing twin; the `Pins:` comments say what is true.
D. The documents of item 4 state nothing false about what the snapshot does: check each sentence of record 0065
   item 11's "As built" paragraph and of the Memory page's new paragraph against round X's report and, where a
   sentence can be checked by one run, by a run (for example: the page says a callee that asks for
   `cerastes_live(q)` makes the same line carry "calls `watch`, which needs `&p[n]` to point to a live object" as
   well; that a pointer not written as a name, an element or a sum is reported as "passes a pointer, …"; the
   record says the leaf form still exits 3).
E. Anything in the diff that should not be there (a file outside Part X; an `expect:` line of an existing test
   changed: there must be none).
Mark each finding blocking, should-fix or note, and end with what you did not read. Return the report as your
final message (the orchestrator saves it).
