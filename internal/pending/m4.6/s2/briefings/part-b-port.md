# Part B: port, build and prove (for the fresh il-analyst-b3 and edg-backend-b3)

`build/m4.6/s2/GO-PART-B` exists. Part A's `src/` is final as snapshot `refs/tmp/m4.6-s2-a2` (its tests still run on
the frozen copy `build/m4.6/s2/frozen/a2/`, which your builds never touch; Commit 1 is composed from that snapshot).
The orchestrator has **staged Part A's `src/` in the main worktree's index**, so `git apply --3way` works (it stages
what it applies: that is expected; never commit).

Your predecessors wrote Part B in the source-only worktree `build/m4.6/s2/aux-b` (detached at the Part A snapshot a1)
and handed back at the end of their contexts. Read: `part-b-build.md` (the decisions), `part-b-aux.md`, your
predecessors' state files and last reports (`il-analyst-b2-state.md`, `il-analyst-b2-report-2.md`;
`edg-backend-b2-state.md`, `edg-backend-b2-report-2.md`), and the design files `part-b-vir.md` / `part-b-encoder.md`
only where you need them.

1. **il-analyst-b3 ports first:** from the main worktree, regenerate the patch (`git -C build/m4.6/s2/aux-b diff --
   src/vir src/viper > build/m4.6/s2/il-analyst-b3/aux.patch`, the new `.inc` included by its `add -N` there) and
   `git apply --3way` it; then write "PORTED" with the time into `il-analyst-b3-state.md` and tell the orchestrator
   (a line in the state file is enough) that `src/viper/selftest_cases66.inc` needs `git add -N` (the apply may have
   staged it already: say which).
2. **edg-backend-b3 ports second** (wait for "PORTED" in `il-analyst-b3-state.md`; check with `grep`, a short sleep
   between checks, never a background waiter): regenerate its patch from aux-b (`src/backend src/driver include`),
   `git apply --3way`, resolve any conflict in `encode.cpp` against Part A's fix (Part A's code wins where they touch:
   it is audited), insert `edg-backend-b2/encoding-paragraph.md` into `internal/encoding.md` before "**Memory
   prelude**". Then **one build** under the flock (`flock build/m4.6/build.lock cmake --build build/cmake`), compile
   fixes in each agent's own files (the il-analyst-b3 fixes `src/vir`/`src/viper`, the edg-backend-b3 `src/backend`,
   `src/driver`, `include`), probes through the regeneration hook first, then Silicon within the share.
3. **il-analyst-b3:** the VIR self-test into `build/m4.6/s2/b/selftest` against `build/m4.6/s2/base/selftest` (old
   outputs identical; Part A's `fql_*` and the new `str_*` cases listed); the new lowering cases through Silicon.
4. **edg-backend-b3:** probes of the encoder's readers and every refusal (one per row of `part-b-encoder.md`'s tables
   A, T, C) through the regeneration hook; the first four Part B tests (`str_strlen_index.c`, `str_call_array.c`,
   `str_call_offset.c`, `str_upcase.c` in `tests/memory/`) through `build/cerastes verify` one at a time (not
   `run_tests.py`: another agent holds the runner). Note: `scripts/rejections.py` fails on two Part B pins today
   ("nothing to verify": `str_reject_atom_predicate.c`, `str_reject_strlen_in_pure.c`); say what they print once the
   tag exists.
When both agree the build is complete, say so in your reports (`il-analyst-b3-report-1.md`, `edg-backend-b3-report-1.md`)
and hand back: the orchestrator freezes `build/m4.6/s2/frozen/b1/` and starts the proofs and the test run.
Shares: il-analyst-b3 3 verifier runs, edg-backend-b3 1. Never call the advisor. If your context passes about 330k
tokens, write your state file and hand back.
