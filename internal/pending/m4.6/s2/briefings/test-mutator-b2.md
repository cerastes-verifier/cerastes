# test-mutator (a fresh instance for Part B's runs), M4.6 session 2

Read first: `build/m4.6/s2/briefings/common.md`; `part-b-common.md`; your predecessor's state file
`build/m4.6/s2/test-mutator-b-state.md` (written so you can take over from it alone: the list, the generators
`build/m4.6/s2/test-mutator-b/gen_all.py`, every `[I]` expectation, the run pattern) and its reports
`test-mutator-b-report-1.md` to `-3.md`; the edg-backend-b3's report `build/m4.6/s2/edg-backend-b3-report-1.md`
(it ran the 40 pins and the first four tests with their twins). Role name `test-mutator-b2`: report
`build/m4.6/s2/test-mutator-b2-report-1.md`, state `build/m4.6/s2/test-mutator-b2-state.md`. **Your files:**
`tests/memory/str_*`, `tests/memory/negative/str_*`, new `tests/viper-smoke/memory/s61_a_*.vpr`. **Share: 5
verifier runs; you hold the session's one `run_tests.py` runner** (the Part A instance has finished its runs).

1. Pre-run corrections from the edg-backend-b3's report (each listed with its reason): `str_reject_atom_predicate.c`
   and `str_reject_strlen_in_pure.c` print "nothing to verify" (no function with a body): add a user function that
   uses the `pure` function / predicate, and set the predicate pin's tag and line to what the encoder gives
   (`cerastes-predicate` at the predicate's declaration line, a refusal under another tag: fail closed);
   `str_reject_atom_lemma.c` reports L10 and L11 (one per atom): drop the `ensures` atom so the pin names one line.
2. Run every Part B file on **`build/m4.6/s2/frozen/b1/bin/`** (sha256 of `cerastes` 1f5a3287…): P01 to P05 first,
   then the rest, each once, `-j 5`, timed. Corrections after the run only per question 160, reason in the header,
   each listed. A positive that does not verify, or a twin that fails for another cause than its own, is a finding:
   report it at once in your state file and go on with the rest; do not weaken a test to make it pass.
3. `python3 scripts/run_tests.py --check-headers` (now with the tag `string` in `diagnostics.def`: expect 0 bad).
4. `viper_mutate.py` on Part B's must-fail twins in a private `--vpr-dir` under `build/m4.6/s2/test-mutator-b2/`,
   within your share; classify the survivors against `build/m4.6/s2/base/vpr` (the Part A instance's
   `build/m4.6/s2/test-mutator/owed.md` shows the method): every **new row kind** of Part B (the ghost's rows, the
   atom's value rows, the call's NEW-Q/NEW-B/NEW-P/NEW-T/NEW-N rows, `str_fz`'s precondition) must be killed by some
   twin; write a twin for any that is not.
5. Last, S61 (a)'s fixtures into `tests/viper-smoke/memory/s61_a_*.vpr` with twins, regenerated to the emitted text
   (`build/m4.6/s2/part-b-vir.md` §3; better: copy the encoder's own Viper of the matching test from your run's
   `--vpr-dir`), as your predecessor's state file plans (19 files); run them once.
Report outcome first. If your context passes about 330k tokens, write the state file and hand back.
