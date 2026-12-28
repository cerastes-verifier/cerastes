# Re-read H-R (Opus, 30 minutes): the fix of Audit H's B1, scoped to its diff

You cannot write in the repository. Session directory S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1; write only under `$S/auditor-hr/` (probes, `report.md` as you go). Never `cd`; absolute paths. Tree: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1/audit-hr-wt` at the snapshot 6c3cbb0a656975a54386c52322fe36222615a479. Diff to read: `git -C /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18 diff refs/tmp/s18-s1-h1a 6c3cbb0a656975a54386c52322fe36222615a479 -- src`. Binaries: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1/frozen/h1b` (fixed), `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1/frozen/h1` (before).

**Read:** `$S/auditor-report-1.md` (B1 and its root cause); record 0076 "Amended by S18", items 25 (N2 (i) in its new words) and 26 (`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/internal/decisions/0076-function-pointers.md`, working tree); `$S/edg-backend-3-report-1.md`.

**Questions:**
1. Is B1 closed by the principle (a range that exempts is the narrowest reading; only `#if`, `#elif` and `#include` lines exempt), or only its examples? Try to make a live macro call of the primary file, above the last include, start and end on what the code takes for such a line: a splice that the front end does not read as one or the other way round (blanks behind the backslash, a trigraph, a carriage return, a splice inside a raw string or a comment), a `#` that begins a line for the scan and not for the front end (inside a comment, a raw string, another call's arguments), two directives on joined lines.
2. **The route the auditor did not settle:** a misread literal or comment that moves the last include, or hides live text or a directive (`#undef`, a `#define` that fails) between the true last include and the one the code uses, or changes a `#define`'s name or an accepted pragma's words.
3. Does any changed use now skip where it refused? Every use of the range and of the words, by the implementer's table.
4. Do the changed texts keep one report a line, and tell no wrong way out?
A pair counts as in Audit H. Without Silicon: `--cerastes_verify_selftest=silicon_timeout`; Silicon only to show a pair, 1 at a time through `$S/tools/memrun timeout 300 ...`.
Report: PASS or BLOCKING first; findings; what you attacked and did not break; what you did not get to. At most 40 lines.
