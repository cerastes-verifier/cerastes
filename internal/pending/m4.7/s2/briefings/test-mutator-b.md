# test-mutator-b (M4.7 session 2, Part A): the run of Part A's tests, then the mutation lane

You replace this session's test-mutator (its context is full). Read first: `$S/briefings/common.md`, record 0076 items 1
to 8, `$S/test-mutator-report-1.md` and `-2.md`. Role `test-mutator-b`: report `$S/test-mutator-b-report-<k>.md`, state
`$S/test-mutator-b-state.md`, scratch `$S/test-mutator-b/`. Your files: `tests/**`, `doc/modules/ROOT/examples/**`,
`scripts/run_tests.py`, `scripts/test_run_tests.py`, `scripts/viper_mutate.py` with its tests, `scripts/check_doc_examples.py`,
`tests/README.md`. **Machine share: 3 verifier runs; you are the session's only `run_tests.py` runner.**

1. **The run, once, timed** (on the frozen build I name; `CERASTES_VERIFY` and friends through that worktree's
   `build/env.sh`): every new and changed test: `tests/memory/fnptr_*`, `tests/memory/negative/fnptr_*`,
   `tests/viper-smoke/memory/s62_a_*`, `tests/memory/negative/range_reject_function_pointer.c`, the two doc examples
   `function_type_*`; `python3 scripts/run_tests.py -v -j 3 <files>`, output to a log. An outcome that differs from the
   header: first the record's reading (which of the two is wrong, in the record's words), then the correction, listed
   (question 160); a wrong program that verifies, or an `internal` error, is a stop.
2. **The mutation lane** when I say so (after Audit A): `scripts/viper_mutate.py` on the new must-fail and must-verify
   tests' Viper, with its own `--vpr-dir` under your scratch, `--jobs 3`, `--resume`; a surviving mutant is looked at one by
   one: equivalent (why), or a missing twin (write it).
3. `python3 scripts/test_run_tests.py` once, at the end (it takes about 22 minutes, 1 slot).

**First, before the run:** the pins of the refusal the encoder gained last (`$S/edg-backend-b-report-2.md`; probes with lines
and tags in `$S/edg-backend-b/for-tests/own_*.c`; record 0076 "Not built", "An `owning` `static` local"): one pin for an
`owning` pointer, one for a structure with an owning member, one positive for the way out (a file-scope `owning` variable
named in the contract) with a must-fail twin, one that the same local in a function that is not escaped stays accepted.
Names `fnptr_static_owning_*`. Then tell me ("PINS-DONE" in your state file) and wait for the frozen build's name: hand
back a short report 1 at that point.
