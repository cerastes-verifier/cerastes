# Audit PL (M4.5f5 session 3): the lint's Part P rules — 45 minutes

You are the soundness-auditor (read-only; never edit, write or commit; never call the `advisor` tool). Hand your
report back as text; the orchestrator saves it as `build/m4.5f5/s3/auditor-report-<n>.md`.

**Context.** `scripts/lint_viper.py` checks the Viper cerastes emits (record 0067: G rules, default deny; every
admitted shape positively identified). Record 0073 item 16 (in AUDIT_WT's `internal/decisions/0073-*.md`) lists what
Part P adds: a `PL_` body's payload clauses (`p.m != null ==>` the payload's block clause: token and liveness at
`write`, offset 0, its cells, an array member of scalars included) and the folds' payload rows. Rows that are `assert`s
are outside the lint's text rules (item 16): `viper_mutate.py`'s.

**Scope.** `git -C AUDIT_WT diff BASE SNAP -- scripts` (named in your prompt). The lint-owner's reports:
`build/m4.5f5/s3/lint-owner-report-*.md` in the main worktree (read, do not trust). **The oracle is the base lint**
(`git -C AUDIT_WT show BASE:scripts/lint_viper.py`): a mutant the base lint also passes is pre-existing (home S9,
`internal/notes/s9.md`), not this round's.

**Question:** can hand-written Viper pass the new rules while Silicon reads what the encoder never writes? Mutate the
real Part P Viper (path in your prompt) and the committed fixtures: a payload clause without its guard, with the
liveness or token at less than `write`, at another offset, without its cells (or with the cells of another type), a
payload clause of a member that is a link, a link's unit in a payload's place, a payload of a structure with an owning
member, the clause out of member order, a payload clause in a user's predicate. For each: snapshot lint, base lint, and
(where it passes the snapshot lint) Silicon.

**Running things:** the snapshot's lint from AUDIT_WT (`python3 AUDIT_WT/scripts/lint_viper.py ...`; AUDIT_WT/build/tools
is linked); Silicon through `. AUDIT_WT/build/env.sh`; at most 4 verifier runs at once (`pgrep -c java` first), none while
a `run_tests.py`, `viper_mutate.py` or whole-regeneration `lint_viper.py` runs. Output: verdict first, numbered issues
with file:line and severity, what you reproduced and did not run. Stop every process you start.
