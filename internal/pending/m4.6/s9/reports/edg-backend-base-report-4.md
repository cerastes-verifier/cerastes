# edg-backend-base report 4 (session 9): question 668's fix built from its cut (refs/tmp/m4.6-s9-qa), frozen/q and the proofs

S = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s9. [R] = from commands I ran.

**Outcome: the build, regeneration, rejections, format and headers all pass as pre-registered. One non-pre-registered result: the BASE lint (q-wt's own `scripts/lint_viper.py`, = the tip's) refuses 34 of the 47 new `mc_lend_*` self-test cases (79 problems); this is the expected gap that the separate lint rule for 668's lends closes, but you did not pre-register a lint outcome for q, so I report it.**

## Build and freeze [R]
- Side worktree S/q-wt, detached at refs/tmp/m4.6-s9-qa = 63029ae87447458959bae3104ccf5811d9db92df (HEAD checked); third_party/* and build/{edg,tools} symlinked to $W's; own build/cmake (Debug, Ninja, clang-21, CERASTES_* from $W's cache, output q-wt/build). `ninja -j 8 cerastes cerastes-fe cerastes-vir-selftest`: 65 s, no failure (edg-backend-base/q-build.log).
- Frozen into S/frozen/q/ (cerastes, cerastes-fe, cerastes-vir-selftest, SHA256SUMS verified OK, README). q-wt/build/env.sh and q-wt/build/{cerastes,cerastes-fe,cerastes-vir-selftest} point at the frozen files. The binaries compile q-wt's include/ and tests/vlibc/negative in: keep q-wt, and run vlibc-fixture tests from it.

## Proofs (outputs in S/proof-q/; scripts run from q-wt) [R]
- **VIR self-test:** 4748 lowering cases written (4701 + 47), 1323 rejection cases checked, **0 problems** (14 s; st.log).
- **Regeneration** (`regen_vpr.py --cerastes frozen/q/cerastes -j 2`): 12580 files expected, written 12580, missing 0 (504 s). `vprdiff.py base/vpr proof-q/vpr`: **12380 entries compared, 12380 identical, 0 differences** (Viper and map); 200 entries only in new, all `heldgroup_lend_*` (the 100 new tests x 2 modes: `grep -c heldgroup_lend` of the new-only list = 200). Nothing else. (vprdiff.txt)
- **Rejections** (`rejections.py -j 1 --base base/rejections.txt`): 4602 runs, 6742 lines, **"identical to base"**, exit 0 (324 s). No added entry, so none of the 100 new tests is a rejection test. (rejections.log; I did not run rejtexts: not asked.)
- `scripts/format.sh --check` from q-wt: 138 files conform, exit 0. `run_tests.py --check-headers`: 10813 of 10813 headers ok, 0 orphan golden files, 1 skipped, exit 0.
- **Self-test lint** (extra, with q-wt's lint = the tip's, CERASTES_JOBS=1, `st/*.vpr`): "79 problems in 4748 files", exit 1 (291 s; st-lint.log). All 79 problems are in 34 new `mc_lend_*` cases (of the 47 new; the 13 others and all 4701 old files are clean): 26 "uses a literal block's pointer in a place the lowering does not write it", 18 "a read-only block's address in a place the lowering does not write it", and 35 `Perm` local-snapshot messages ("a snapshot is perm(...)", e.g. `t__0` assigned `perm(lvloc(block_of(v_p__0)).lv) - ...`). The corresponding lint rule is the other agent's (lint rule for 668's lends); the base lint cannot accept the new emitted shapes. [I] Re-run the lint of these 34 with the new lint when it lands.

## Notes
- Nothing of mine is running (ps checked). Nothing under $W src/tests/scripts/internal/doc touched. q-wt kept until you remove it (`git -C $W worktree remove --force $S/q-wt`).
