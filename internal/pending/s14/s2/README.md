# S14, session 2: what is kept

- `orchestrator-state.md`: the log. The reports of every agent and auditor (`*-report-*.md`, `audit-*/report.md`), the briefings.
- `part-f-rows.md`, `part-e-rows.md`: the emitted text of Commits 3 and E with its map rows.
- `audit-*/`: the auditors' own programs and scripts (no Viper, no outputs; `audit-rf/` without its generated files: `fuzz2.py`, `rdgen.py`, `constgen*.py` make them again).
- `tools/`: only what session 1's `../s1/tools/` does not have, or has in another form (change `s14/s2` to the new session's directory). New: `unopen.py` (the inverse of Commit E: takes the guarded `unfold`s out and demands the base's text), `lintsuites.sh` (every unittest class of the named suites in a process of its own), `chkcut.sh` (the static stages on a cut's own checkout), `cut3.sh`, `cute.sh`, `cut4.sh` (how the three commits were taken apart), `boxcheck.sh` with `fullcheck-plan.md` (the full check on clang4: written, `look` tried, never run).
- `lane/`: the mutation lane of the walks over a user's predicate (`k2drop.py`: the drops that `viper_mutate.py` has no class for).
