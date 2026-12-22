# auditor-e (M4.6 session 11): re-read of two closing rules, build c3e, 25 minutes

Read first: `$S/briefings/common.md` (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11`). You cannot write in the repository: your report goes to a scratch file; hand back its path, the verdict (PASS / PASS WITH
SHOULD-FIX / BLOCKING) and the blocking list. Never call the advisor. Machine share: 2 processes, hook runs (`--cerastes_verify_selftest=silicon_timeout`), at most 2 full `cerastes verify` runs, no `run_tests.py`.

**Scope: the diff `diff -ru $S/c3d-src $S/c3e-src`** (build `$S/frozen/c3e`; the implementer's report `$S/edg-backend-683c-report-1.md`). It closes Audit D (`$S/auditor-report-d-1.md`, probes `$S/audits/d/`): decision 0011 item 4, last sub-item, (i) a
macro's name is ASCII and (j) no string literal in a condition (working copy).
1. Audit D's B1, B2 and its "another cause" on c3e; and the SAME two causes in another dress: a quote or a comment that `pp_defined_uses` reads otherwise than the compilers in a condition (character literals `'"'`, `'('`, `L')'`, digit separators, a line comment,
   a block comment over lines, a splice), a macro that the lookups of (c) to (h) do not find under the name the condition writes (`$` names, UCNs, a name through `push_macro`, a macro defined after the condition or in a header read twice, one that is
   predefined and redefined, one from `-D` and redefined).
2. Whether anything c3d refused passes on c3e.
3. An over-refusal an ordinary program meets.
Not in scope: anything else. A shape of another cause: one line, no verdict.
