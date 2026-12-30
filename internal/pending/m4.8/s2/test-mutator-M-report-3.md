# test-mutator-M instance 3, Part 1

## Verdict
(a) both features are built in `scripts/mutate.py`, with self-tests, and no existing mutant id changed. (b) doc examples + mask positives are about 73
slot-hours; tests/memory is about 1,016 +/- 262 slot-hours, so it does not fit two windows beside the mutation run and lane F. (c) the runner is on
clang4 and ran a 10-minute sample; the full run is not started. Nothing committed or staged.

## a. The tool (scripts/mutate.py, scripts/test_mutate.py; patch: lane-m/mutate-markers.patch)
- `drop-marker`, `swap-marker`: `CERASTES_REF_TO_UNINIT`, `CERASTES_MUST_INIT`, `CERASTES_UNINIT` and the sole-attribute `[[cerastes::...]]` forms;
  swap between `ref_to_uninit` and `must_init`; `uninit` dropped only under `--strict-init` (else it changes nothing).
- Outcome `undecided`: a `literal` mutant of a mask constant whose run ends only at the time limit. Verdicts are never changed (verifies = survived,
  errors = killed); a time limit on anything else stays a tool failure.
- My readings, for you to overrule: (1) "the markers" = M4.5b2b's three; `owning`, `owning(n)`, `not_invalidating` are NOT mutated. (2) "mask
  constant" = an operand of `& | ^ &= |= ^=`, by syntax, in any file (not only `*mask*`); a mask written as `%` or a shift is not one.
- Lists (C locale): tests/scalar 19,818 -> 19,818; doc 11,198 -> 11,264 (+34 drop, +32 swap); tests/memory 141,567 + 220 marker ids; 0 ids removed
  in all three (the further +251 in today's working tree are test-mutator-V's four new files). Mask positives: 25 tests, 1,281 ids, 207 of them of a mask constant.
- Ran: test_mutate.py 408 OK; 14 hand mutations of the new logic, each caught (the first run left one uncaught: a redundant guard, removed, now
  pinned); `--validate` clean (19,818, 838 equivalents); `--check-headers` green.
- test_run_tests.py: 1735 ran, 3 FAILURES, all `VerifyPathsTests` (expected path `build/libc++/vpr`, got `build/vpr`); the class passes alone (7 OK).
  It does not import mutate.py and run_tests.py is unchanged, so I take it for an order dependence in the suite; not investigated, not run at HEAD alone.

## b. Estimate (40 mutant runs per set drawn uniformly, on clang4 at our 4 jobs, host load 17 to 56; 95% from that sample)
| set | mutant runs + originals (both modes) | mean run | slot-hours |
|---|---|---|---|
| doc examples | 21,923 + 622 | 10.0 s | 63 +/- 18 |
| mask positives | 2,562 + 50 | 13.5 s | 10 +/- 11 (one 300 s time-out in 40) |
| tests/memory | 277,820 + 6,022 | 12.9 s | 1,016 +/- 262 |
At 64 jobs a run is likely slower than sampled (not measured). Doc + mask: about 1.5 h at 48 jobs, or about 18 h at the day's 4.

## c. The runner (lane-m/mutate_run.py; clang4 `~/cerastes-lanes/m4.8-mutate`)
Own copy of HEAD's (ae00c4b00f) scripts, tests, doc, include, my mutate.py, and `bin/` = the lane's `frozen/head`; the lane clone is mounted
read-only for Silicon, Z3, headers and vlibc: **lane F must not rebuild `third_party/` there while this runs**. V's new tests are not in it.
Resumable per verifier run; day/night limits and `jobs`/`open-days` as the mutation run's; `progress.txt`; `report.txt` at the end
(`--report` any time). tests/memory runs only if the file `run-memory` stands in the folder. Smoke-tested locally with a fake verifier
(run, resume, report, undecided, sample).

Start (after your word; not started):

    ssh matt@clang4.cpp.al 'docker run -d --init --name cerastes-m4.8-mutate --memory 80g -v $HOME/cerastes-lanes/m4.8:/work/cerastes:ro -v $HOME/cerastes-lanes/m4.8-mutate:/work/mutate cerastes-e1d:26.04 sh -c "cd /work/mutate && exec python3 mutate_run.py >> run.log 2>&1"'

Watch: `ssh matt@clang4.cpp.al cat cerastes-lanes/m4.8-mutate/progress.txt`. Stop: `docker stop -t 30 cerastes-m4.8-mutate`; resume: `docker start cerastes-m4.8-mutate`.
It takes its share by the host's load beside the mutation run (each gate counts the other as load); `echo N > .../m4.8-mutate/jobs` fixes it.

## To know
- `mutate.py`'s own `main` runs NOTHING when any selected test has a function body with no mutation target (1 doc example,
  `memory/owning_global_marked_tied.c:14`; tests/memory has 59 such messages): the doc examples cannot be run as one selection with the tool as it
  stands. The runner mutates those files' other places and lists the messages.
- From the sample, a finding (fail closed, not soundness): doc `tutorial/lists_pop.c` mutant `22:41 relop ==->!=` gives exit 3,
  "Silicon's output is not a banner and one verdict (Could not resolve expression loc(member(p_n__0, 0), 0)...)": a wrong `pure` function gets an
  internal error instead of its error. Not reproduced by hand, not checked against the known-limits list.
- The one mask time-out: `tests/scalar/mask_or_xor_wide.c:26:64 literal 64->65` (a shift count in a contract): a tool failure by my reading (2).
- Mutation run at 13:46Z: phase 1 58,766 of 95,825 mutants (tests 5,744 of 6,249), limit 4.

## Left
Processes of mine: none (the sample container is removed). counsel calls: none. Part 2 not begun.
