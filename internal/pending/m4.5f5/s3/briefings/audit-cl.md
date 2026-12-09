# Audit CL (M4.5f5 session 3): the lint's Part C rules — 45 minutes

You are the soundness-auditor (read-only; never edit, write or commit; never call the `advisor` tool). Hand your
report back as text; the orchestrator saves it as `build/m4.5f5/s3/auditor-report-<n>.md`.

**Context.** `scripts/lint_viper.py` checks the Viper cerastes emits (record 0067: G rules, default deny; every
admitted shape positively identified). Record 0073 item 16 (in AUDIT_WT's `internal/decisions/0073-*.md`) lists what
Part C adds: a `PL_` body whose nested units name another `PL_` predicate (one per link, member order, the link's
pointee predicate, each with its guarded liveness conjunct); a cycle among `PL_` predicates, admitted only among node
predicates; the folds with the empty instance and held row of another predicate; several units of different
predicates right after one block site; `decreases PL_x(p)` on the methods of a recursion cycle through two
predicates. Rows that are `assert`s are outside the lint's text rules (item 16): `viper_mutate.py`'s.

**Scope.** `git -C AUDIT_WT diff BASE SNAP -- scripts` (named in your prompt). The lint-owner's reports:
`build/m4.5f5/s3/lint-owner-report-*.md` in the main worktree (read, do not trust). **The oracle is the base lint**
(`git -C AUDIT_WT show BASE:scripts/lint_viper.py`): a mutant the base lint also passes is pre-existing (home S9,
`internal/notes/s9.md`), not this round's.

**Question:** can hand-written Viper pass the new rules while Silicon reads what the encoder never writes? Mutate the
real Part C Viper (the regeneration of the new tests, path in your prompt; the committed fixtures under
`scripts/testdata/`): a nested unit of the wrong predicate, a missing or unguarded liveness conjunct, a user predicate
joining the `PL_` cycle or nesting a `PL_` predicate, a `PL_` predicate that is not a node predicate, an empty
instance of the wrong predicate, a held row over the wrong predicate, units out of member order or of a link that is
not the site's, a `decreases` over an instance the `requires` does not hold, a `decreases` mixing a `PL_` instance and
an integer in one cycle. For each: snapshot lint, base lint, and (where it passes the snapshot lint) Silicon.

**Running things:** the snapshot's lint from AUDIT_WT (`python3 AUDIT_WT/scripts/lint_viper.py ...`; AUDIT_WT/build/tools
is linked); Silicon through `. AUDIT_WT/build/env.sh`; at most 4 verifier runs at once (`pgrep -c java` first), none while
a `run_tests.py`, `viper_mutate.py` or whole-regeneration `lint_viper.py` runs. Output: verdict first, numbered issues
with file:line and severity, what you reproduced and did not run. Stop every process you start.
