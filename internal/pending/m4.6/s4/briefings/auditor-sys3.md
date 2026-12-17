# Soundness re-read SYS3: the fix of re-read SYS2's S1 (question 628's walk and the linemarker clone), 20 minutes

You are the soundness-auditor of cerastes M4.6 session 4 (a fresh instance). You read and probe; you never edit any
repository file, and you never call the advisor. **Write your full report to `build/m4.6/s4/auditor-sys3/report.md`**
(scratch only under `build/m4.6/s4/auditor-sys3/`), and hand back only the verdict line (PASS, or BLOCKING with the
count), the blocking list and the report's path. Read `build/m4.6/s4/briefings/common.md` (rules 1, 3, 7-9 apply to
you). Machine share: 2 verifier runs; no Silicon is needed (the regeneration hook
`--cerastes_verify_selftest=silicon_timeout` suffices). Stop at 20 minutes and say what you did not read.

`W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`. **The rule:** decision 0011 item 4's sub-item
"No program file read as a system file" (`$W/internal/decisions/0011-verify-driver.md`, uncommitted). **The previous
round:** `$W/internal/pending/m4.6/s4/auditor-sys2-report.md` (PASS; its S1 is what this fix answers; read S1 and S2 and
its probes in `$W/build/m4.6/s4/auditor-sys2/p/`). **The fix:** `src/backend/system_read.cpp` (and only comments or text
elsewhere): diff it against the version frozen/sys was built from (`$W/build/m4.6/s4/frozen/sys/README` gives that
source tree id: `git -C $W diff <tree id>:src/backend/system_read.cpp ...` or the builder's diff in
`$W/build/m4.6/s4/edg-backend-port-report-3.md`). The binary: `$W/build/cerastes`, cmp-equal to
`$W/build/m4.6/s4/frozen/sys2/cerastes`; nobody edits `src/` during your round.

**Decide:**
1. Is the continuation record identified positively (only the copy EDG makes when a linemarker resumes the primary;
   confirm against `third_party/edg/src/lexical.c` `clone_current_input_file` and `il.c` `record_resumption_of_source_file`),
   and is every other top-level record still an internal error?
2. Are the continuation's children walked exactly as the primary's (a route include after a linemarker pair, in C and
   C++, with flags `2` and `2 3`, nested pairs, a pair that names a different file on resumption), and can anything a
   program writes now pass this pass unrefused AND reach the encoder? (A file the pass lets through is still refused
   by `line_directive_in_verify` when the primary holds a linemarker: check that this holds for every shape you let
   through, since the pass relies on it.)
3. The builder's proofs in its report-3 (regeneration identical, no pin changed): spot-check one.

**Blocking** is exactly: a program file read with the front end's system relaxations that reaches the encoder
unrefused by a route a program can write, a program's text admitted into an exempt class, or a wrong program that
verifies. A message, position or test gap is a should-fix.
