# Audit P (M4.5f3 session 2): the VeriFast ports `reverse.c` and `sum_full.c`, 30 minutes

You are the soundness-auditor (read-only). Never call the `advisor` tool. Write nothing but your notes and probes under
`build/m4.5f3/s2/audit-p/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s2/auditor-report-4.md` (as well as handing it back). Machine share: at most 2 verifier
runs, none while a `run_tests.py` run is active. Stop every process you start.

**What you read:** the ports `tests/memory/verifast/reverse.c` and `tests/memory/verifast/sum_full.c` and their 12 twins
(`tests/memory/negative/reverse_*.c`, `sum_full_*.c`), in the session worktree; VeriFast's originals, in full, in
`internal/pending/m4.5f3/planning/ports.md` §1.1 and §1.2 (VeriFast at `0fb63506`), and §2 (how the sibling ports
turned value parameters and binders into getters and entry values); the sibling port `tests/memory/verifast/sum.c`
(the header format); the author's reports `build/m4.5f3/s2/test-mutator-p-report-1.md` and `-2.md` (the first run on
the frozen build `b3`: 40 passed, 0 failed); record 0074 items 1 to 10 (`internal/decisions/0074-ghost-sequences-and-
ghost-code.md`).

**The question:** does each port claim what VeriFast's original claims, function by function: every `requires` and
`ensures` at least as strong as VeriFast's (a weaker postcondition, a stronger precondition, a dropped clause or a
missing function is a port that proves less than it says); is every adaptation in the `Adaptation:` paragraph true to
the file and justified; is every omission in the `Left out:` line (VeriFast's two lemmas of `reverse.c` called "not
needed": is that so in the file as written?); is the line map right; do the twins each fail for the one cause they
name (not for a side effect of the edit)? Lead with the verdict (blocking / should-fix / notes), mark each claim [R]
or [I].
