# Audit F2 (M4.5f3 session 2): the scoped re-read of Audit F's fixes in the ghost series, 60 minutes

You are the soundness-auditor (read-only). Never call the `advisor` tool; never build, commit, push or check anything
out in the fork clone. Write nothing but your probes under `build/m4.5f3/s2/audit-f2/` of the session worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3` and your report
`build/m4.5f3/s2/auditor-report-5.md` (as well as handing it back). At most 4 concurrent processes of yours, batches
through `xargs -P` only; work locally; stop every process you start.

**What you read.** Audit F's report `build/m4.5f3/s2/auditor-report-2.md` (yours to check against: B1 to B6, S1 to
S6) and its probes `build/m4.5f3/s2/audit-f/`; the fix diff `git -C /home/mborland/Documents/cerastes/cerastes/.claude/
worktrees/m4.5f3-fork diff a338c80771 0d814cfd06` (15 commits, `src/` +566 −15 in `attribute.c`, `attribute.h`,
`decl_spec.c`, `decls.c`, `error_msg.txt`, `expr.c`, `statements.c`, the `pending_changes` entries; the rest tests and
recordings); the rule text: record 0074 item 14 as amended this session (the Audit F paragraph, (ix) to (xi), B5:
`internal/decisions/0074-ghost-sequences-and-ghost-code.md`) and item 18 (i) restated; the fork agent's reports
`build/m4.5f3/s2/edg-fork-report-4.md` and `-report-5.md` (its deviations: (xi) in spec-only code proper only; (x)
covers lambda bodies; B5 option P only, the mixed set left to cerastes's item 16 and M5; two crashes of its own found
by the suites and the corpus compare, fixed). Binaries at the tip `0d814cfd06`: `build/m4.5f3/s2/edg-fork/final/`
(`cpfe`, `cpfe-cp`; `cerastes-fe` with `cerastes::ghost` registered by the probe row, never committed; how to run
each: report 5, "Binaries"); the parent `a338c80771`'s: `build/m4.5f3/s2/edg-fork/bins/c12`.

**The questions:** (1) does each of B1 to B6 and S1, S3, S5 now give its error, in C23 and C++20 where the shape
exists, with the front end alone (`--no_code_gen`) as well as with code generation (rerun your Audit F probes; the
agent's `series/probecmp*.out` claims 33 changed); (2) is any fix weaker than the rule it claims, or does it open a new
route: the B2 predicate (`in_spec_only_code()` false while an instantiation scope pushed after the spec-only code was
entered is on the stack) against templates, lambdas, deferred bodies and nested registered attributes; B1 against
redeclarations and `using` in every form; (ix) against enumerators, anonymous structures, C's tag scopes; B5's
`spec_only_overload_set` against using-declarations, ADL, operators, a set that becomes mixed later; (3) does any fix
refuse a correct shape cerastes needs (a ghost local, a lemma, a lemma call, a ghost assignment, a class-type ghost
local of item 12's `cerastes::seq<T>`: the agent's cerastes front-end cases); (4) the two crash fixes
(`f9d171a3bb`, `0d814cfd06`): is each guard complete (every route into the code it guards)? Lead with the verdict
(blocking / should-fix / notes), mark each claim [R] or [I], and say what you reproduced and what not.
