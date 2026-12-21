# il-analyst-668c report 2: done

Outcome: the 3 expectations now read `precondition:insufficient.permission`; self-test 0 problems; Silicon confirms each. [R] all below produced this session.

- src/viper/selftest.cpp (wt-668 only): `Kit::reasons` map (category, line) -> reason and `Kit::fail_reason(category, loc, reason)` (calls `fail`, records the reason); the expect-line writer overrides the reason when one is recorded. Default unchanged. (An `Expect::reason` field was tried first: it broke the aggregate initializers in selftest_cases37.inc:10247 under -Werror=missing-field-initializers, so a Kit map is used.) Patch: $S/il-analyst-668c/selftest-override.diff (selftest.cpp alone, against wt-668's pre-change file; `patch --dry-run -p1` on $W's selftest.cpp: see output in my session, applies at an offset only).
- src/viper/selftest_cases74.inc: mc_lend_local_assigned_lit, mc_lend_local_two_level_lit, mc_lend_local_addr_taken_lit use `k.fail_reason("internal", m.call_loc, "insufficient.permission")`; each description notes "Silicon's reason is insufficient permission at the call ... question 160's correction after the first run". Copied to $S/tools/selftest_cases74.inc.
- Build (wt-668/build/cmake, ninja -j 6 cerastes-vir-selftest) ok. `wt-668/build/cerastes-vir-selftest $S/il-analyst-668c/st`: 4793 lowering cases, 1381 rejection cases, 0 problems.
- `diff -r` st against $S/test-mutator-668/stq: the only differing files are the 3 .vpr (header description line and expect reason only; lines L121/L114/L127 unchanged). The other differences are only-in-st files: the pe_ok_* cases (question 663's cases present in wt-668's tree, not in frozen/q). No .map differs.
- `scripts/format.sh --check` in wt-668: "138 files conform".
- Silicon directly (java -Xss128m, --numberOfParallelVerifiers 1, timeout 300 setsid --wait), each "found 1 error":
  - assigned @121: "The precondition of method f_set__0 might not hold. There might be insufficient permission to access lvloc(block_of(v_r__2)).lv"
  - two_level @114: same, lvloc(block_of(v_r2__2)).lv
  - addr_taken @127: same, lvloc(block_of(t__0)).lv
- Processes: none left. Changed files: wt-668 selftest.cpp and selftest_cases74.inc only; scratch under $S/il-analyst-668c/.
