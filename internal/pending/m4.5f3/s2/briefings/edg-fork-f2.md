# edg-fork #3 (a fresh instance), M4.5f3 session 2: Audit F2's fixes in the ghost series

Read first: `build/m4.5f3/s2/briefings/common.md` (rules; 1 verifier run locally, EDG builds at `-j 6` at most
locally); your predecessors' briefings `build/m4.5f3/s2/briefings/edg-fork-s2.md` (the lane's rules: never push,
never rebase or force-push, no Claude trailer, no `cerastes` string in EDG, the clone `~/Documents/compiler`'s own
checkout on `219` untouched, nothing under a cerastes worktree's `third_party/`) and `edg-fork-f.md`; the state
`build/m4.5f3/s2/edg-fork-state.md` (take it over) and reports `build/m4.5f3/s2/edg-fork-report-4.md` and `-5.md`;
**Audit F2's report** `build/m4.5f3/s2/auditor-report-5.md` and its probes `build/m4.5f3/s2/audit-f2/` (`aN.txt`,
`out/`, `gen/`, `cfe/`); record 0074 item 14's Audit F2 sentences (`internal/decisions/0074-ghost-sequences-and-ghost-
code.md`: (xii) and B1 by kind). Reports continue: `edg-fork-report-6.md`.

**State:** `cerastes-ghost` = `0d814cfd06` in `.claude/worktrees/m4.5f3-fork`; the fork's `cerastes` = `53fc340af0`
(the first merge; local). The tip's binaries: `build/m4.5f3/s2/edg-fork/final/`.

**The work** (each its own commit on `cerastes-ghost`, failing on its parent and passing on itself, tests in both
modes where the shape exists, proved three ways: `edgy` where you can run it locally or by reading the box's last suite
logs, `--no_code_gen`, and the cerastes front end against the series in `m4.5f3-edg`, with a corpus compare over the
7130 cerastes test files at the end):
1. **(xii), N1 (blocking):** a spec-only operator function, literal operators included, is an error
   (`attach_spec_only_attribute`, `src/decls.c:21339`, or where the declaration is classified); tests from the
   auditor's `a4/o01`, `o04`, `a6/t02`, `t04`.
2. **N2:** B1 decided by what the declaration is: a `using`-declaration in spec-only code, or a spec-only declaration
   whose symbol this declaration did not create, is an error; the position test stays as a second net; test from
   `a6/p01`, `p03` in `GH-spec-only-using`.
3. **E1 (determine, then decide with me):** `GH-spec-only-stmtexpr-ok` case 2 aborts the local `cpfe-cp` with code
   generation ("IL entry write-read difference ... Internal error: read_memory_region", rc 134) at the tip and at the
   parent `a338c80771`. Read the box's result for that case in `~/cerastes-edg-suites/runs/suite-final2`
   (`edg_x86_64_cp`; read only, no run), and say whether the local and box `cpfe-cp` builds differ. If the defect is
   EDG's own and older than the series (reproduce on the pin `f0ed5525af`'s `cpfe-cp`), report it and propose either
   dropping that case from the test or an `internal/edg_bugs/` draft; do not fix EDG's IL writer without my word.
4. **No box suites now** (the box is reserved for cerastes's full check from about 05:30 UTC for about 4 hours; EDG
   suites never run beside it). Report 6 with the commits, the three-way proofs, the corpus compare, and E1's facts;
   then STOP. The suites at the new tip, a scoped re-read and the second merge follow after the full check or in
   session 3.
