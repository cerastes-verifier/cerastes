# edg-backend-f, report 1 (S15 session 1): Part C is in the tree, c1 is cut, its proof stands

All [R] unless marked. No decision needed, no counsel call, no commit, no process of mine left.

- **In W:** `edg-backend-d/part-c.patch` applied (`src/backend/encode.cpp`, `src/vir/vir.h` comments, `internal/encoding.md`); the switch `kConstCastOfLiteral` and `is_peeled_literal_cast` are out (`literal_node_of` calls `is_const_only_pointer_cast`: the same as `true`, question 1522 (a)); formatted; no warning. New readers, positive: `pointees_differ_only_in_const` (one type but for top-level `const`, never an array), `is_const_only_pointer_cast` (an `eok_cast` between two such pointer types, no reference), `pointee_volatile_or_const_row`.
- **T-F again** (`t-f-c2.md`): 84 runs on HEAD's test texts, no difference from `t-f-c.md`.
- **c1** = `d71601028b01782ce7872105230b208d4c2a9a2c` (ref `refs/tmp/s15-s1-c1`), checkout `c1-wt`, binaries `frozen/c1`; `c1-ready.md` written 19:58Z or so, with test-mutator-e's files in it.
- **Proof** (`proof-c1.md`): regeneration (33944 files) and self-test (10994) byte for byte the merge's; rejections differ in tag/line in exactly the 39 approved files, in text only in 14 listed ones; record over c1's own tests rc 0.
- **After c1:** one comment in `src/driver/verify_main.cpp` (#546: a jump past a frozen local is refused too). It is not in c1 and `W/build` was not rebuilt for it (test-mutator-e uses that build).
- For the commit (yours): `build/cerastes` in W has sha256 in `edg-backend-f/build.sha256`; the worktrees `c1-wt`, `c1p-wt` and `frozen/c1p` are scratch once the audit is over (c1p-wt now; c1-wt after Audit C).
- Not run: `run_tests.py`, the doc build, `check.sh`, the lint and its suites (no change of emitted text).
