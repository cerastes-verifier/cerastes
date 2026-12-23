# edg-backend-b report 1 (S11 session 1): Part B's no-Silicon proofs; box scripts

W = the s11 worktree, S = W/build/s11/s1. Times UTC (2026-12-22). [R] = output of my commands or files read; [I] = inferred.

## Outcome

**Part B's no-Silicon proofs pass on `S/frozen/b1`. No difference outside the lists; no stop.** The box scripts are
written and tested locally; nothing was sent to the box.

## Proofs (binaries and `src/` hashes of frozen b1 checked after the runs; `tests/`, `doc/`, `include/` unchanged over them) [R]

1. **Self-test** (`S/b1/st`): 4,838 lowering cases, 1,418 rejection cases, 0 problems. Against `S/a1/st`: 15 changed
   `.vpr` = `vb-selftest-2.txt` (13) + `vb-selftest-2-new-cases.txt` (2), no other file changed (maps identical), 0 only
   in the base; new = 12 `s11b_*` (and their maps). `nulltest_pairs.py`: 15 files, 0 failing, 67 lines, 67 conjuncts.
2. **Regeneration** (`S/b1/vpr`, `-j 2`): 12,810 expected and written, 0 missing. `vprdiff.py` against `S/a1/vpr`:
   12,672 identical, 96 differences, all `vpr` only (no `.map`): the programs are `vb-prediction-2.txt` (52) exactly.
   `nulltest_pairs.py`: 96 files, 0 failing, 527 lines, 749 conjuncts. Only new: 42 entries = test-mutator-b's 21 files
   in both modes.
   - Extra, no run: those 21 tests' a1 Viper (test-mutator-b's `vpr-a1f` + `vpr-a1h`) against `b1/vpr`: 42 files, 0
     failing, 240 lines, 270 conjuncts (`b1/nulltest-newtests.log`).
3. **Rejections** (`--base S/a1/rejections.txt`, `-j 2`): identical (4,731 runs, 6,873 lines). Raw outputs
   (`rejtexts.py`, `S/b1/rej-out` against `a1/rej-out`): 4,731 files, 0 differing modulo the binary directory.
4. `format.sh --check` rc 0, **141 files** conform (it reads `git ls-files`; both new `.inc` are in it; `git status` shows
   no untracked `.inc`/`.cpp`/`.h`). `run_tests.py --check-headers`: 10,994 of 10,994 ok, 0 orphans, 1 skipped.
   `build_docs.sh` rc 0; `check_doc_examples.py --html build/doc`: 31 files, 578 blocks, 0 problems.
5. Lint: **not run** (lint-owner's).

Logs: `S/b1/{st.log,st-diff.txt,nulltest-st.log,regen.log,vprdiff.log,nulltest-vpr.log,diff-programs.txt,rejections.log,
rejtexts-diff.txt,format.log,headers.log,build_docs.log,doc_examples.log}`; script `S/edg-backend-b/phase1.sh`.

## Phase 2, prepared (`S/tools/box.sh`, `box_remote.sh`, `box_pair_times.py`)

Tested [R]: `bash -n`, shellcheck clean; `box_pair_times.py --list` = 111 items (52 programs, 96 program/mode items, and
15 cases); its run path, over-rule retries, report and exit status with two stub binaries (no verifier). `box.sh status`
was run (read-only). **Not tested:** `lane`, `build`, `times`, `check`, `poll`, `fetch`, `cleanup` (they need the box).

    box.sh lane <Commit 2>          # refuses while another *-check container runs; cp -a of the e1e2 lane
    box.sh build <Commit 1> A       # container s11-check, bootstrap --build-only, freeze build/s11/frozen/A
    box.sh build <Commit 2> B
    box.sh times A B [jobs=8]       # both self-tests made on the box, then box_pair_times.py, detached
    box.sh poll | fetch             # results into S/b1/box/
    box.sh check <final tip> [jobs] # CERASTES_LONG=1 check.sh, detached; default jobs 48 (21-05 UTC, load <= 100) else 24
    box.sh cleanup step|row

- `lane`/`build`/`check` write a local ref `refs/tmp/s11-s1-box` (to bundle the named commit, full history);
  `cleanup` deletes it. No other git write in W.
- The lane copy removes `build/cmake`, `build/s11`, the three binaries and the old logs, so nothing of M4.6's build can
  pass for ours. It stops if the e1e2 lane is not a standalone repository or a container is on it.
- The guard refuses on any other running container whose name holds `-check`.
- [I] If the e1e2 lane is unusable, the plan's fallback (a clone from the bundle) is not scripted: `lane` stops and says why.
- Also possible before Commit 2 exists: any commit can be named (e.g. the snapshots `aa555bda`, `ca249124`).

## Box now [R] (01:19Z)

`m4.6-s10-check` is **still running** (up about an hour); load 116; 211 GB available; no lane of ours.

## Needed from the orchestrator

The commit hashes for `box.sh` (Commit 1 and Commit 2, later the final tip), once `m4.6-s10-check` is gone. No other
decision.

No process of mine is running.
