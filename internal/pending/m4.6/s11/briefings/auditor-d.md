# auditor-d (M4.6 session 11): re-read of one fix, build c3d, 25 minutes

Read first: `$S/briefings/common.md` (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11`). You cannot write in the repository: your report goes to a scratch file; hand back its path, the verdict (PASS / PASS WITH
SHOULD-FIX / BLOCKING) and the blocking list. Never call the advisor. Machine share: 2 processes, hook runs (`--cerastes_verify_selftest=silicon_timeout`), at most 2 full `cerastes verify` runs, no `run_tests.py`.

**Scope: the diff `diff -ru $S/c3c-src $S/c3d-src` only** (build `$S/frozen/c3d`; the implementer's report `$S/edg-backend-683b-report-2.md`). It closes Audit C's N1 (`$S/auditor-report-c-1.md`, probes `$S/audits/c/`): `defined NAME` inside a macro's
argument in a condition, which the front end evaluates otherwise than gcc 16 and clang 21. The rule: decision 0011 item 4, last sub-item, (h) (working copy).
1. N1's 17 forms on c3d; a further form of the SAME cause that still passes: a `defined` whose operand gcc or clang expands and the front end does not, reached through an ACCEPTED form (on the line, in a list the line reaches, through a
   system macro, a `-D` macro, a macro redefined between, a parenthesis or `defined` that comes from a macro, C++ operator words, a comment, a splice or a newline between `defined` and its operand).
2. Whether the change lets anything through that c3c refused.
3. An over-refusal an ordinary `#if` with `defined` meets (try 15 usual conditions, include guards and `#if defined X && X > 3`, `#if !defined(A) || (defined(B) && !defined(C))`, HAS_X macros).
Not in scope: anything else. A shape of another cause: one line in the report, no verdict on it.
