# edg-box, report 1: the lane, the baseline pin4-* and the scripts are ready; waiting for the fork's final tip

Marks: [R] run or read this session, [I] inferred. Paths under `build/m5b/s3/box/` (BOX) unless absolute.

## Outcome
- Lane `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-box`, detached at cerastes `2b89274e95` (your change of
  tree; no output at `ca07ae7178` existed), pin `c8a18a5c47`, built by `scripts/bootstrap.sh --build-only` [R].
- `pin4-*` is complete in `BOX/out/`, every step rc 0 (`out/pin4-steps.txt`), 04:35Z to 04:54Z, 8 jobs, `nice 15`,
  16 GB unit; load peaked at 19 [R].
- The scripts work: against session 2's packed `pin3` lists, every difference in the rejection record and the two readings
  is in a file that M4.7's session 6 changed [R: `scripts/sanity.py`].
- The row "Pc + A" patch applies to this tree (offsets only), also on top of the lane's own switches, and the patched
  `back_end.cpp` and `main.cpp` pass `-fsyntax-only` against the fork's headers at `707518db46` (`verify_main.cpp` against
  the pin's). Not built [R].

## The baseline [R]
| What | pin4 | session 2's pin3 |
|---|---|---|
| `regen_vpr.py` | 15,534 entries, all written | 15,272 |
| `rejections.py` | 5,880 runs, 8,330 lines, no accepted run | 5,806 / 8,225 |
| `rejtexts.py` | 5,880 runs, all exit 2 | 5,806 |
| other rejected and front-end runs | 162 | 134 |
| walker listing | 11,758 files | 11,575 |
| walker oracle | 136 goldens, 1,924 facts, 0 failed | the same |
| the two readings | 21,773 runs: 21,667 same, 82 differ, 24 "preprocessor failed" | 21,409: 21,303 / 82 / 24 |
| probes | 1,875: 1,834 exit 2, 40 exit 3 (accepted, no verdict), 1 time limit | 373 |
| `golden`/`frontend-*` files (for the one run at the tip) | 617 (`out/goldfe-tests.txt`), not run | 617 |

Against pin3: rejections 6 runs gone, 80 new, 4 differ; readings 41 gone, 405 new, 0 differ (all in files of
`git diff --no-renames 876c57f670 2b89274e95 -- tests doc`).

## What differs from session 2's set-up
- **Lane patch, uncommitted:** `src/driver/verify_main.cpp` (`scripts/apply-switches.py`): `CERASTES_PROBE_NOSILICON`
  (java is `/bin/false`) and `CERASTES_PROBE_READINGS`. Session 2's source of these two switches was not packed; written
  again. Inert without the variables [R read; I].
- **Probes:** all of `s1`, `s1b`, `s2/probes` and the five packed archives, so 1,875 and not 373. The groups that were not
  packed (tt, ce, p744, bi, bi2, ivdep) are **written again** (`scripts/remade_probes.py`), not byte copies: 37 of the 38
  programs with a packed `pin3` output give the same diagnostics; `ce/noexcept_op.cpp` hits another context (refused
  either way) [R]. bi/bi2 had no packed baseline without a probe row: not compared.
- **At the pin already** (to compare with the tip, not new): `audit-pa/internal_CC_2719.c` runs into the 400 s limit;
  internal errors in old audit probes (`x1010/b19`, `i1`, `audit-r-probes/p8/b14`, `b15`: #2656; `audit-i/e4`) [R].
- No download, no sbt: `build/tools`, `silicon.jar` and `doc/node_modules` copied from `m5b`'s build (same Silicon pin and
  lock file) [R].

## Sizes
Lane 5.7 GB; `BOX` about 5.5 GB (`compiler` clone 4.7 GB, `--shared`, at `707518db46`; `out/` 0.8 GB). 749 GB free [R].
No process or unit of mine runs [R].

## Next
Name the fork's final tip (a commit on `cerastes-m5b` or wherever it is in the clone) and, when it lands, the landed
cerastes commit (I check `git diff --stat 2b89274e95 <it>`; if anything under `tests/`, `doc/` or `src/` moved, I remake the
affected `pin4` outputs). Report 2 then takes about 45 to 60 minutes of wall time [I, from session 2's step times].
