You audit one snapshot of cerastes, a C/C++ -> Viper verifier (EDG front end -> VIR -> Viper/Silicon -> Z3),
for unsoundness, in the fourth session of the continuation of milestone M4.5e1e2. This is the CLOSING SHORT
READ before the session's main commit: it reads only what changed AFTER the snapshots that rounds A1, A2, A3
(the verifier) and L3 (the lint) read. Aim to report within fifty minutes; say what you did not reach. You
are read-only in the repository: never edit, write or commit there. Your report is returned as text; the
orchestrator saves it. The owner is away overnight: say exactly what you ran, read and did not.

THE SNAPSHOT is the commit 696e2b0f (refs/tmp/e1e2e-j5), checked out, source only, in
/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e-audit, and BUILT in the x86-64
box's lane `audit` (matt@clang4.cpp.al, ~/cerastes-e1e2/audit, container cerastes-e1e2-audit; HEAD 696e2b0f,
`git status --short` empty). Run there only: from the session worktree
/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e, every shell call that uses
scripts/box_lane.sh starts with `. build/m4.5e1e2e/box.env &&`, and `scripts/box_lane.sh run audit bash -c
'<cmds>'` is the form that works (inside: build/cerastes verify <file> --keep-vpr [--std=c23|c++20]). Keep
everything you write in ONE directory of that lane, build/audit-C4/ (create it; build/audit-A1/, -A2/, -L3/
are earlier rounds': read them, change nothing in them), and put the load-bearing texts INLINE. Do NOT run
`cerastes-vir-selftest --help`; run it as `build/cerastes-vir-selftest <dir>`. Stop any probe past ten
minutes. The box is shared and loaded. Its `tail` is uutils (`tail -n 3`). Run nothing on the Mac but reads.
Delete nothing. If a permission is denied, stop that action and say so.

THE EARLIER ROUNDS (their reports are in the session worktree's build/m4.5e1e2e/: auditor-report-A1.md,
-A2.md, -A3.md, -L3.md; read the verdict and findings of each first; do not repeat a finding that is
fixed; DO check that each fix named below holds):
- A1 read the encoder at refs/tmp/e1e2e-edg3 (in snapshot a5995ae1); A3 read the lowering through
  refs/tmp/e1e2e-il110 (in snapshot c260a8b0); L3 read the lint at d1957893 (refs/tmp/e1e2e-tm-f1).
THIS ROUND'S DIFF, three parts, each small:
 (E) THE ENCODER since A1: `git diff refs/tmp/e1e2e-edg3 696e2b0f -- src/backend` (encode.cpp, about 100
     lines). (1) THE GATE SPLIT BY POSITION (the author's account: build/m4.5e1e2e/edg-backend-report-10.md,
     Part B): the one constant kOpenDepth3 became six switches read through a `DepthSite` argument of
     `array_vtype`: Local and RowParam OPEN; StructRange (a range over structures with a matrix member),
     Static (globals and `static` locals), Member and Literal (an array compound literal) CLOSED, each
     rejected by the encoder at its C line. What can go wrong: a depth-3 type reaching the lowering through
     a position whose site is classified as Local or RowParam although it is one of the closed ones (a
     `static` local read as Local; a member reached through a typedef; a parameter that is a pointer to
     structures with a matrix member read as RowParam; a compound literal; a global through a typedef; a
     `typeof`; a structure declared inside a function); or a closed position that no longer rejects. Behind
     the encoder, check.cpp still refuses the same forms (the lowering owner's table of 19 forms:
     build/m4.5e1e2e/il-analyst-report-6.md and -7.md), so a miss should end as a rejection with another
     tag, never a proof: find any that ends in exit 3 or verifies. (2) A MESSAGE FIX
     (build/m4.5e1e2e/edg-backend-report-12.md): a `row_base` flag keeps the two-dimension "folded decay"
     text rewrite away from a real index through a row parameter (round A3's finding 4). Text only by its
     author's proof (every .vpr and .map of 7,577 programs identical to the build before it): check that
     the flag cannot change which ADDRESS is built, only the place text.
 (V) THE LOWERING since A3: `git diff refs/tmp/e1e2e-il110 696e2b0f -- src/vir src/viper` (check.cpp about
     46 lines, lower.cpp 10 lines, 231 lines of cases; the accounts: build/m4.5e1e2e/il-analyst-report-6.md,
     -7.md, -8.md): refusal TEXTS re-pointed (their author's proof: every lowering output byte-identical by
     sha256 over 7,236 files); a new BACKSTOP in check.cpp's `range_sites` that refuses a range atom under a
     guard over the matrices of a row parameter or over structures with a matrix member (question 397; the
     encoder rejects the form first); 13 cases `e1e2f_mrows_*` for round A3's finding 2 (a range over
     matrices against a range over ROWS), which their author says fail under A3's mutant m1 (nine of 13);
     four rejection cases for the backstop; comments. What can go wrong: a re-pointed refusal that no
     longer fires; the backstop refusing a form that is built and must stay accepted (a guarded range over
     ROWS at two dimensions, `z == 0 || owns_range(b, n)` with `int b[][3]`; a guarded range over structures
     WITHOUT a matrix member; both are accepted today and must still verify).
 (L) THE LINT since L3: `git diff d1957893 696e2b0f -- scripts/lint_viper.py scripts/test_lint_viper.py`
     (lint +130 -?; the account: build/m4.5e1e2e/test-mutator-report-10.md): L1, THE FIX OF L3's BLOCKING
     FINDING 1 (in `lint_vpr`: a group of `program_start` is cleared only by a run that READ every line of
     it and reported no problem there; lines with no receiver form a group of their own; a group no run
     read gets a synthesized line): re-run L3's own evidence (its probe pf/f1_sarr_then_others.c and
     mutants are in the lane's build/audit-L3/pf/ and its tools in build/audit-L3/tools/): `ensures false`
     in each `program_start` row, and its five other mutants, must now be refused in the two-table file and
     in the one-table control; then look for what the fix does NOT cover: a mutant that stands BEFORE the
     first problem of a run and is cleared by a run under the wrong table; a two-table unit whose trusted
     rows outside `program_start` can still be silenced (the author's measurement of that was not
     finished); L2, ADMISSION (1) REMOVED (L3's finding 3): its two grafts must be refused again and exactly
     its 22 corpus lines refused; G2, an element with TWO MATRIX MEMBERS is now admitted (L3's finding 5):
     twins at the other member's index and counts; G3, SLICE 2's rules (the two-level length fact of a
     matrix row parameter; three-binder range rows): can they pass a range row whose inner counts are not
     the length fact's, or a length fact at the wrong member? Its author reports 440 of 5,760 mutants
     accepted, "all call-site `assert` rows over the argument temporary", as at two dimensions: confirm the
     class and say whether anything stands behind those rows (Silicon's own check of the callee's
     precondition).

WHAT COUNTS MOST, in this order: a program that is wrong and verifies; a depth-3 form in a CLOSED position
that is accepted and reaches Silicon; an internal error (exit 3) from a form a user can write; a built form
that this diff newly rejects; the lint's blocking finding not closed. A wrong program that verifies and is
not of this diff is reported too, first.

REPORT: numbered findings with file:line and severity (blocking / should fix / note); a ONE-LINE VERDICT each
for (E)'s gate split, (E)'s message fix, (V), and (L)'s fix of the blocking finding ("closed" / "not
closed": how); then what you reproduced, what you could not, and what you did not read.
