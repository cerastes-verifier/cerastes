# Soundness audit BL: M4.6 Part B's lint rules (record 0075 item 18), 60 minutes

You are a soundness-auditor of cerastes M4.6 session 2. You read and probe; you never edit any repository file, and
you never call the advisor. Put your full report in your hand-back (the orchestrator saves it to
`build/m4.6/s2/auditor-report-4.md`). Start with one line: PASS, or BLOCKING with the count.

**Why the lint matters** (record 0067): every emitted Viper program is linted by positive identification, so a row the
encoder never writes (an `assume`, an `exists` that makes a precondition free, a weakened row) is refused even if a
bug in the lowering printed it. Part B adds string rules B1 to B7 (record 0075 item 18): the `str_fz_schar` /
`str_fz_uchar` prelude blocks fixed, `exists` confined to them, an application only as the ghost-binding line at a
call with its `application.precondition` map id, the string atom's rows with the ghost formal `sl_<p>`, the
permission row NEW-P, and a user's terminator `check` (lint-owner-2's rule 2).

**What to read.** `git diff refs/tmp/m4.6-s2-b1 refs/tmp/m4.6-s2-bl1 -- scripts` in
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6` (`lint_viper.py`, `lint_mutate.py`,
`viper_tokens/allowed.txt`, tests, fixtures `scripts/testdata/part_s/`); the audit worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s2/audit-b` is checked out at
`refs/tmp/m4.6-s2-bl1` (`124fb9c6`) with the frozen b1 binaries and its own `build/env.sh`. The reports:
`build/m4.6/s2/lint-owner-report-1.md` (the rules' design, §B1 to B7) and `lint-owner-2-report-1.md` (the proof: 11029
regenerated programs and 4474 self-test files clean; two rule changes); the emitted text `build/m4.6/s2/b1/vpr/*str_*`
and `build/m4.6/s2/part-b-vir.md` §3. The base oracle is the lint at `7246a705` (`git show 7246a705:scripts/lint_viper.py`).

**What to decide** (the plan's Audit BL): hand-write Viper (start from an emitted `str_*` program and its `.map`) that
**passes** the new rules while it (1) holds an `exists` outside the blocks, or an `exists` that makes a precondition
free; (2) holds a second `str_fz` block, or an altered one (a weaker precondition, a different body, a renamed field);
(3) uses a ghost length the encoder never writes (an `sl_` formal assigned or assumed, a `t__g` bound to something
other than the `str_fz` application, a ghost passed at a call that no binding line wrote); (4) drops or weakens a string
row (the bound row, the terminator or nonzero row in a `requires` or an owned `ensures`, NEW-Q, NEW-B, NEW-P, NEW-T,
NEW-N) or adds an `assume`/`inhale` near them; (5) passes rule 2 (a plain terminator-shaped `assert`) in a way that
turns a check into knowledge. Each program that passes the lint while one of these holds is a blocking item (give the
program and the lint command). Also say whether each new rule has a mutant that would pass it (the lint-owner's
mutation check: 55 of 57 and 6 of 7 killed; survivors argued equivalent).

Runs: `CERASTES_JOBS=1 python3 <audit-b>/scripts/lint_viper.py <file.vpr>` on your scratch files (a directory needs a
MANIFEST); Silicon only if you need to show a program verifies, at most 2 concurrent verifier runs; write only under
your scratch directory; stop every process you start.
