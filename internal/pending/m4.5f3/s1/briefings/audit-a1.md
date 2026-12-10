# Audit A1 (M4.5f3 session 1): Commit R and Part A1, one round, 45 minutes (60 at most)

You are the soundness-auditor (read-only). A wrong program reported as verified is the worst outcome this project
has. Never call the `advisor` tool. Do not edit any file; write nothing but your probes, under
`/tmp/claude-1000/` scratch, which the orchestrator copies into `build/m4.5f3/s1/audit-a1/` with your hand-back
(saved as `build/m4.5f3/s1/auditor-report-1.md`). Machine share: at most 4 concurrent verifier runs (a `cerastes
verify` or a Silicon `java` each count), batches through `xargs -P` only, and none while a `run_tests.py` or
`viper_mutate.py` run is active (`ps -eo args | awk '$1 ~ /python/ && /run_tests.py|viper_mutate.py/'`). No-Silicon
probes go through the regeneration hook (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`
does). Stop every process you start before you hand back.

**What you read.** Two snapshots against the base `fff1fa2f` (the branch's start; `main`):
- `R` = `094843c830029edadf656ed4869a9ac5fea201e5` (refs/tmp/f3-r): Commit R, string-only (the plan's Flip F1: every message, comment and page sentence
  that named M4.5f3 as a home now names its real home; the table: `build/m4.5f3/s1/briefings/commit-r-homes.md`).
- `A1` = `edaad65c1f4e3124f936e439a3c498bf800ff362` (refs/tmp/f3-a1, parented on `R` plus the record commit `105b537d`): Part A1, the behaviour-neutral
  plumbing of record 0074 item 11 (`vir::Type::Kind::Seq`, `LType::SeqInt`, eight `Expr` kinds, an explicit branch or
  an internal error at every site that switches on a type kind, an `LType`, an `Expr` kind or a `Stmt` kind).
The audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit` is detached at `A1`;
its `build/cerastes`, `build/cerastes-fe`, `build/cerastes-vir-selftest` are the frozen A1 binaries
(`build/m4.5f3/s1/frozen/a1/` of the session worktree), and `. build/env.sh` there points at them. **Caution:** the frozen `cerastes` has the session worktree's include
directory compiled in, so `cerastes verify` reads `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/include/cerastes.h`,
which Part A2 is extending with the sequence macros while you audit (new names only; no existing program uses them);
`scripts/cerastes-fe.sh` in the audit worktree reads the audit worktree's `include/` (`CERASTES_INCLUDE_DIR`). The base's
binaries and outputs are in the session worktree's `build/m4.5f3/s1/base/` (`bin/`, `vpr/`, `selftest/`,
`rejections.txt`, `rej-out/`; caution: the base binaries read the session worktree's live `include/`); R's proof
outputs in `build/m4.5f3/s1/commit-r/`; A1's in `build/m4.5f3/s1/a1/`. The rule text: record 0074
(`internal/decisions/0074-ghost-sequences-and-ghost-code.md`), item 11 above all; the il-analyst's survey of the sites
`build/m4.5f3/s1/il-analyst/a1-survey.md` (with its grep scripts) and its A1 report
`build/m4.5f3/s1/il-analyst-report-2.md`; the traps the planning listed, `internal/pending/m4.5f3/planning/backend.md`
§7 (T1 to T5, E1 to E4, S1 to S3).

**Attacks (report each: held / broken, with evidence):**
1. **No site is missed.** Make your own fresh grep (do not reuse the survey's scripts first) for every `switch` with a
   `default:` arm and every if-chain or fallback over `Type::Kind`, `LType`, `Expr::Kind` and `Stmt::Kind` in
   `src/vir`, `src/viper` and `src/backend`, at `A1`. For each site the survey or the diff does not handle: can a
   sequence type or one of the eight kinds reach it once Parts A2 and A3 produce them, and what would it do (fall to
   an integer reading, a `0` dummy, an `Int` type name, a silent "reads no memory")? A silent fallback a sequence can
   reach is blocking; an unreachable one is a note with its reason.
2. **`Type::operator==` and the type's identity.** Two sequence types with different element types compare unequal;
   a sequence never equals an `Int`, `Ptr` or `Struct` type; `Type::str` and every hash or key of a type (look for
   them) tell sequences apart by element.
3. **Behaviour-neutral.** `git diff fff1fa2f A1 -- src/` changes nothing an existing program can observe: the
   regeneration `build/m4.5f3/s1/a1/vpr` against `base/vpr` byte-identical, the VIR self-test's old cases identical,
   the rejection corpus identical by tag, line and text (R's reworded texts aside). Check the proofs' outputs, and
   spot-check by your own regeneration of a dozen files of your choice.
4. **Commit R is string-only.** `git diff fff1fa2f R` line by line: every change a string literal, a comment, a page
   sentence or a test comment; no `expect:`, `mode:` or `twin:` line; no line added or removed in a test; each new
   home agrees with the table and with record 0074's "Not built" (`internal/notes/m8.md`, `s14.md`).

Lead with the verdict (blocking / should-fix / notes), mark each claim [R] (read or run, with file:line or the
command) or [I] (inferred), and say which claims you reproduced and which you could not.
