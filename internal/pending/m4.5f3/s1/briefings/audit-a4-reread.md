# Audit A4r (M4.5f3 session 1): the scoped re-read of Audit A2r's three fixes, 30 minutes (45 at most)

You are the soundness-auditor (read-only). Never call the `advisor` tool. Write nothing but your probes, under
`/tmp/claude-1000/` (name the directory; the orchestrator copies it into `build/m4.5f3/s1/audit-a4r/`). At most 4
concurrent verifier or lint runs, none while a `run_tests.py` or `viper_mutate.py` run is active (gate on it in your
script). The lint-owner's `test_lint_viper.py` and a lint over `build/m4.5f3/s1/a2/vpr` may still be running when you
start (they are not gated runs; count their `java` in your share). Stop every process you start.

**Scope: the diff between snapshots A2 and A4 only** (`git diff refs/tmp/f3-a2 refs/tmp/f3-a4 -- src/ scripts/`: four
files, about 120 lines). Snapshot A4 = `7c401d05f9393fe7c6d25c9415a2f5f1c6a26f40`, checked out in the audit worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit` with its frozen binaries
(`build/m4.5f3/s1/frozen/a4/`: cerastes `9b41de3d…`) in `build/`. The findings these fix are Audit A2r's three
should-fix items (`build/m4.5f3/s1/auditor-report-4.md`; its probes `build/m4.5f3/s1/audit-a2r/c/` and `v/`):
1. `src/backend/annotation_checks.cpp`: R4a decides the four `cerastes_seq_*_` routines by name alone (a program's own
   routine of a reserved name is refused in a type in code too); `build/m4.5f3/s1/edg-backend-report-9.md`.
2. `src/backend/encode.cpp`, `seq_shape`: a routine type with an exception specification, a does-not-return flag, a
   `this` parameter or class, certain attributes, a non-default calling convention, a printf pragma or an alignment
   other than EDG's default 1 is not a sequence type (the report lists them; `extern "C"` typedefs stay accepted: EDG's
   `f_identical_types` does not tell them from the header's type).
3. `scripts/lint_viper.py`: `lint_wf_sequence_ranges` skips only a clause that applies a declared `hva_` ghost
   (`hva_applied`), and a new `lint_hva_formal_names` refuses an `hva_`-prefixed formal or method result;
   `build/m4.5f3/s1/lint-owner-report-4.md` (when written) or `lint-owner-state.md`, "Round 4".

**Attacks:** each fix closes its probes (A2r's r01–r09 where they reach the rule, q07/q13/q14, v/w05b, w05c, w05d,
x2, y2–y4) and refuses nothing the encoder writes or the record admits (the real type in every spelling `q10` uses,
`extern "C"`, the excusal's admitted forms `e01`–`e05`, `e08`; the 144 sequence programs of the final regeneration,
`build/m4.5f3/s1/a4/vpr`, lint clean); the name-alone rule cannot be turned into an over-excusal or an escape; the
lint's new rules are positive identification and keep every refusal snapshot AL had. Lead with the verdict (blocking
/ should-fix / notes), each item with file:line or probe and [R] or [I]. This is the third round on these items: a
finding that fails closed and is not a wrong verification may be pinned with a home rather than fixed again.
