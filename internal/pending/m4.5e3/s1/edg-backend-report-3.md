# edg-backend report 3 (session 1: snapshot k1, V-0, Audit K's tree; the fixes after Audit K; the joint box check)

## V-0 on k1: nothing differs
self-test:    5615 lowering cases, 1792 rejection cases, 0 problems; 11230 files compared (5615 .vpr, 5615 .map), 0 differ, none only on one side
viper:        17738 compared, 0 differ byte for byte; 17748 written of 17748 expected; 10 further, the five new tests in C23 and C++20
maps:         17738 compared, 0 differ; 10 further
new tests:    their 20 files (10 .vpr, 10 .map) are identical from the base binary too, checkout paths normalized (k1/cmp-new-tests.txt)
rejections:   records byte-identical, 9534 lines of 6720 runs
raw texts:    6720 compared, 0 differ, none only on one side; all 6720 exit 2 (k1/cmp-rej-texts.txt)
format:       format.sh --check on k1-wt: 175 files conform
headers:      run_tests.py --check-headers on k1-wt: 14805 of 14805 ok, 0 orphan goldens, 1 directory skipped
trial merges: trial-merges.md (main and m4.5e1f clean; s18, m5b-keep-written, cxx-library documents only)
not in k1:    the lint (scripts/ is HEAD's); no lint run and no Silicon run over k1

Snapshot: `tools/snap.sh s1-k1` with `SNAP_PATHS="src tests"` (new in the tool): 5 src files and 5 new tests against
HEAD. Checkout `k1-wt` (detached), binaries `frozen/k1` (SHA256SUMS, README), `k1-wt/AUDIT-READY`. Proof by
`tools/proof.sh k1 k1-wt k1 2 4` (now takes S/regen.lock and runs the self-test under memrun); logs `k1-logs/`.
The base is complete too: `base/READY`, corpus lint 17738 files clean, self-test lint 5615 files clean.

## Fixes after Audit K (my paragraph)
- `encode.cpp`: the comment at the counter's internal error now says it sees a total loss only, and that two counted
  reads of which the walkers find one pass it. Comment only; format checked.
- `scripts/check.sh`: `VIR_REJECTIONS_MIN` 1792 -> 1795; `VIR_CASES_MIN` stays 5615. shellcheck clean. With the tree
  as it stood at the build (`-Werror`, `edg-backend/fix/`): 5615 lowering, 1795 rejection cases, 0 problems; the 11230
  self-test files identical to `base/st`. I did not run check.sh.

## The joint full check: `tools/boxcheck.sh` (prepared, not run on the box)
`look` (read only, run once), `prep <branch>`, `run <branch> [jobs] [maxload]`, `rest`, `status`, `fetch`, `clean`.
- `prep`, `run`, `rest`, `clean` refuse without `E1F_IS_OURS=1`; they also require e1f-check to mount
  `~/cerastes-e1f/base`, run with an init and 160 GB and hold nothing but `sleep infinity`.
- `run` removes the lane's cerastes build (build/cmake, the three binaries, build/vpr*), keeps tools, Silicon and EDG's
  build, then `CERASTES_LONG=1 CERASTES_CHECK_KEEP_GOING=1 scripts/check.sh` with 24 jobs (refuses more).
- Our files there are `build/joint-*`; `fetch` also copies their `build/e1f-*`, so that `clean` loses nothing.
- Tested: shellcheck; `rest`'s rewrite of check.sh (on today's text, syntax checked); `look`. NOT tested: every
  changing step. The session before's `rest` no longer matched check.sh (fixed here; the old script is kept as
  `boxcheck-alone.sh`, its `rest` still stale).
- Seen at 05:58Z (`look`): e1f-check up 27 min, idle, init, 160 GB, mounting the lane; lane at `87a88f54`, clean; three
  containers of others (EDG suites) running, load 41.
