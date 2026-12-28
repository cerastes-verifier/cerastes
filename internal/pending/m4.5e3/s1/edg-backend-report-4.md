# edg-backend report 4 (session 1: snapshot k2 and V-0 on it)

## V-0 on k2: nothing differs
against k1:   8 files changed, 123 insertions(+), 10 deletions(-): the fixes after Audit K (encode.cpp, check.cpp, lower.cpp, vir.h), selftest_cases109.inc and
              selftest.cpp's two lines, check.sh's floor, one line of tests/memory/negative/forall_unindexed_root_loop_wrong.c; nothing else
self-test:    5615 lowering cases, 1795 rejection cases, 0 problems; 11230 files compared, 0 differ, none only on one side
viper:        17738 compared, 0 differ byte for byte; 17748 written of 17748 expected; 10 further, the five new tests in C23 and C++20
maps:         17738 compared, 0 differ; 10 further
new tests:    their 10 .vpr and 10 .map are identical from the base binary too (k2/cmp-new-tests.txt); all 17748 .vpr and maps identical to k1's
rejections:   records byte-identical, 9534 lines of 6720 runs
raw texts:    6720 compared, 0 differ, none only on one side; all 6720 exit 2 (k2/cmp-rej-texts.txt)
format:       format.sh --check on k2-wt: 176 files conform
headers:      run_tests.py --check-headers on k2-wt: 14805 of 14805 ok, 0 orphan goldens, 1 directory skipped
silicon:      tests/memory/negative/forall_unindexed_root_loop_wrong.c, C23 and C++20: 2 passed (invariant-preserved at L23), no warning (k2-logs/silicon-loop-wrong*.log)
not in k2:    the four lint files and scripts/testdata/fq; no lint run over k2

Snapshot: `SNAP_PATHS="src tests scripts/check.sh" tools/snap.sh s1-k2`; checkout `k2-wt` (detached), binaries
`frozen/k2` (SHA256SUMS verified after the proof), `k2-wt/AUDIT-READY`. Proof: `tools/proof.sh k2 k2-wt k2 2 4`, logs
`k2-logs/`. Comparisons: `tools/cmpvpr.py` (new), `tools/cmprej.sh`, `tools/cmptexts.py`, `tools/cmpreg.py`.

## For the merge (trial-merges.md)
main clean. m4.5e1f (87a88f54dc) conflicts in scripts/check.sh (floors: merged 5691 cases, 1795 rejections) and
src/viper/selftest.cpp (keep both includes and both define calls). s18, m5b-keep-written (now ad34371d50),
cxx-library: documents only. The merged tree is not built or tested.

## Seen
- W's index holds intent-to-add entries (` A` in `git status --short`: selftest_cases109.inc and the five tests). Not
  mine; snap.sh uses its own index and is not affected.
- One command of mine held a no-op `cd /tmp && cd -` (against the never-cd rule); it ended where it began.
