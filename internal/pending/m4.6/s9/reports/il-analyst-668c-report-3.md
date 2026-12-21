# il-analyst-668c report 3: question 668 ported into $W, frozen as frozen/q2

Outcome: all pre-registered checks held; no STOP. [R] all from this session's commands.
- Pre-checks: `git diff --quiet HEAD -- src/vir/lower.cpp` clean at HEAD d73ea998; 663's commit did not touch lower.cpp (`git diff --stat e27bfed6 HEAD`: selftest.cpp +2 only); wt-668's lower.cpp = e27bfed6's lower.cpp + the lower.cpp part of il-analyst-668b/q0.diff (patched copy `cmp`-identical).
- Ported: lower.cpp copied; selftest_cases74.inc copied from $S/tools and `git add -N`; selftest.cpp: #include after selftest_cases73.inc, `define_mc_cases();` after `define_pe_cases();`, then selftest-override.diff applied (`cmp` identical to wt-668's selftest.cpp). `git diff HEAD --stat -- src`: selftest.cpp 15, selftest_cases74.inc 641, lower.cpp 240.
- Build in $W (cerastes, cerastes-fe, cerastes-vir-selftest, -j 8) ok; frozen to $S/frozen/q2/ (SHA256SUMS verified, README last).
- Self-test into $S/il-analyst-668c/st2: 4802 lowering cases, 1418 rejection cases, 0 problems.
- `scripts/format.sh --check`: 139 files conform.
- Regeneration (regen_vpr.py --cerastes frozen/q2/cerastes -j 3, 12692 files, 0 missing, 390 s) vs $S/base/vpr via vprdiff.py with the allow list: 12380 in both, 12376 identical, 4 differences all allowed (the two old_loop_entry tests, both modes, vpr and map), 0 unexpected; 312 entries only in new (624 files): all trusted_ptr_cmp_* (224 files) or heldgroup_lend_* (400 files), none other; none missing from new.
- Files changed in $W: src/vir/lower.cpp, src/viper/selftest.cpp, src/viper/selftest_cases74.inc (add -N). Nothing committed. No processes left. Scratch: $S/il-analyst-668c/.
