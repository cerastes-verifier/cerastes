# edg-backend-b (S11 session 1): Part B's proofs, the box lane, the full check

You take over from edg-backend. Read first `$S/briefings/common.md`; `$S/edg-backend-state.md`,
`$S/edg-backend-report-1.md` and `-2.md`; `$S/briefings/edg-backend-2.md` (section B is the shape of these proofs); the plan's
§1 (V-B), §4 "Proofs", §5, §0's box rules; `$S/il-analyst-b-report-2.md`. Role `edg-backend-b`: reports
`$S/edg-backend-b-report-<k>.md`, state `$S/edg-backend-b-state.md`, scratch `$S/edg-backend-b/`. You own `$S/tools/`, the
frozen binaries, `internal/encoding.md`, the box lane. You edit nothing under `src/`, `tests/`, `scripts/`, `doc/`.

**Phase 1, now, no Silicon** (regenerations `-j 2`), all with `$S/frozen/b1/` into `$S/b1/`, **V-B's base is Part A's
output `$S/a1/`**:
1. the VIR self-test: 4,838 lowering cases, 0 problems; changed against `$S/a1/st` = `$S/lists/vb-selftest-2.txt` and its
   new-cases list; new = the 12 `s11b_*`; `nulltest_pairs.py` over them: 0 failing;
2. the full regeneration; differing programs = `$S/lists/vb-prediction-2.txt` (52) exactly, plus the new tests' own files;
   every `.map` identical; `nulltest_pairs.py` 0 failing;
3. `scripts/rejections.py --base` (`$S/a1/rejections.txt`) and `rejtexts.py`: no difference;
4. `format.sh --check` (every new `.inc` is `add -N`'d: say how many files it read), `run_tests.py --check-headers`,
   `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc`;
5. the lint is the lint-owner's: do not run it.
Report 1 with these. A difference outside the lists that meets the rule is listed; one that does not is a stop.

**Phase 2, prepared now, run only on the orchestrator's word: the box.** M4.6 session 10's full check is running there
(container `m4.6-s10-check`, on the lane `~/cerastes-e1e2/base`): **nothing of ours may start there until it has ended**, no
copy, no container; `ssh ... uptime; docker ps` is all you may do. Write the scripts and test them locally with `bash -n`:
- the lane `~/cerastes-s11/base` (a `cp -a` of `~/cerastes-e1e2/base` only while no container is on that lane), our commit
  by bundle, submodule pins EDG `f6ef17b29e`, Silicon `6b540aa45e`, vlibc `3e4d20f`; container `s11-check` (`docker run
  --init`), `scripts/bootstrap.sh --build-only`; recipe `internal/pending/m4.6/s6/briefings/full-check.md`;
- **Part B's set:** the 52 programs in both modes, Part A's binary against Part B's, back to back, same jobs: outcome against
  `expect:`, §5's rule (`new <= 1.5 x base + 10 s`; over it twice more on each side, minima; a long test under half its
  `timeout:`); the 15 changed self-test cases too;
- the full check, `CERASTES_LONG=1 scripts/check.sh`, once, at the final tip;
- cleanup of each step.
Nothing runs on the box without the orchestrator naming the commit.
