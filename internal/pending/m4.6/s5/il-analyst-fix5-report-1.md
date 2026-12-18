# il-analyst-fix5 report 1

Outcome: DONE. `lit_param_owned_fail` rewritten to the shape C reaches (pointer local tied to the literal, passed to `own`). It is still a must-fail case: `permission` at the call, 10 rows counted, the 4th (index 3, Viper line 92) fails. `fail_only("permission", c->loc, 10U, 3U)` is unchanged and was re-derived from the new emitted Viper, not tuned. All four checks pass. Patch: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s5/fix5.patch` (`git apply --check` from the repository root of the main worktree m4.6: OK). Only `src/viper/selftest_cases68.inc` in `fix5-wt` changed.

## Diff (against e51c70e7)
```
@@ -554,7 +554,7 @@
-    // void use(char *s) {}   void h() { use("abc"); }   |   void own(char *s) requires(owns(*s)) ensures(owns(*s)) {}   void h() { own("abc"); }
+    // void use(char *s) {}   void h() { use("abc"); }   |   void own(char *s) requires(owns(*s)) ensures(owns(*s)) {}   void h() { char *q = "abc"; own(q); }
@@ -567,7 +567,7 @@
-       "a literal for a parameter with `owns(*s)`: ...
+       "a pointer local tied to a literal passed for a parameter with `owns(*s)`: the caller owns nothing of it (the groups are shares of `write / (L + 1)`): the call's permission rows fail",
@@ -576,8 +576,9 @@
-           const Expr* c {k.call(o, {lit(k, S("abc"))})};
-           h->body = k.blkc({k.es(c)});
+           auto [q, d] {plocal(k, h, "q", lit(k, S("abc")))};
+           const Expr* c {k.call(o, {k.pn(q)})};
+           h->body = k.blkc({d, k.es(c)});
```
(full text in fix5.patch; `fail_only(..., 10U, 3U)` and its comment untouched.) [R]

## Derivation of fail_only(10, 3) [R]
Emitted Viper: `build/m4.6/s5/fix5-out/v1/lit_param_owned_fail.vpr` and `.vpr.map` (selftest output). The call is at t.c line 18. Map rows of category `permission` at line 18, in Viper line order (the `fail_only` count and index run over these, `selftest.cpp:1731-1752`):

| # | vpr line | assertion | map msg |
|---|---|---|---|
| 0 | 89 | `assert v_q__0 != null` | calls `own`, which needs to own `*q`, without owning it |
| 1 | 90 | `assert (v_q__0 == null) \|\| (... loc(block_of(..)) ...)` (pointer WF) | same |
| 2 | 91 | `assert offset_of(v_q__0) < len(block_of(v_q__0))` | same |
| 3 | 92 | `assert perm(v_q__0.v_schar) == write` | same |
| 4 | 93 | `assert perm(v_q__0.d_schar) == write` | same |
| 5 | 95 | `assert !((v_q__0.v_schar < (-128)) \|\| ...)` | same |
| 6 | 96 | `assert perm(lvloc(block_of(v_q__0)).lv) > none` | same |
| 7 | 98 | `assert none < ((t__0 < write/2 ? ..) / 2)` (lend cap) | same |
| 8 | 99 | `assert (cap) < write` | same |
| 9 | 100 | `assert perm(lvloc(..).lv) >= cap` | same |

Count = 10 (the selftest's count check passed with 10). Other rows at the call that are not `permission`: line 94 `assert v_q__0.d_schar` is category `uninitialized`; 101 `lifetime`; 102 `call.precondition` internal; 97 `t__0 :=` has no row. So 10 is the number of permission rows, unchanged from the old case.

Which one fails: `h`'s precondition (lines 67-83) gives `acc(loc(block_of(LIT_1()), k).v_schar, write / 2)`, only a share `write / 2` of the literal's cells (record 0075 item 8: shares of `write / (L + 1)`), never `write`. Rows 0 to 2 (non-null, WF, in-block) follow from the precondition and from `v_q__0 := LIT_1()`; row 3 `perm(v_q__0.v_schar) == write` is the first that does not hold, since the caller holds `write / 2`. So the 4th row (index 3) is the failing one, same index as the old case. The generated `// expect:` line in the .vpr reads `error assert:assertion.false @ L92`, which is row 3's line; Silicon agreed (run_tests below: PASS, i.e. exactly that error at that line and no other). The failure is `permission` at the call, no other category appears. The row-4 write row of the flag cell (93) would fail too but Silicon reports only the first failing assert in a method; the expectation names line 92 and passed.

Remark (not changed, as instructed): the existing comment says "the third of the callee's own rows"; index 3 is the 4th of the 10 counted rows (rows 0-2 are the pointer's non-null/WF/in-block rows, row 3 the first of the atom's own cell rows). The comment counts the callee's cell rows if the pointer rows are not counted; I left it.

## Checks [R]
All in `fix5-wt` (`. $W/build/env.sh` sourced), after `cmake --build build/cmake --target cerastes-vir-selftest -j 8` (under `flock build/m4.6/build.lock`).
- `scripts/format.sh --check` -> `format.sh: 133 files conform`.
- `build/cerastes-vir-selftest build/m4.6/s5/fix5-out/v1` -> `4536 lowering cases written to .../fix5-out/v1, 1228 rejection cases checked, 0 problems`.
- `python3 scripts/run_tests.py -j 8 fix5-out/v1/lit_*.vpr` -> `49 passed, 0 failed, 0 skipped` (includes `PASS .../lit_param_owned_fail.vpr`, rerun alone: `1 passed, 0 failed`).
- `CERASTES_JOBS=1 python3 scripts/lint_viper.py fix5-out/v1/lit_*.vpr` -> `lint_viper: 49 files clean`. (Line 102, `f_own__0(v_q__0, ...)`, now passes the local, so the substitution of `LIT_1()` into the callee's precondition rows no longer happens.)
- Not run (orchestrator's): the whole directory's run and lint.

## Seen, not changed
- `fix5-wt` `git diff --stat` shows `third_party/vlibc` as changed (a linked submodule, pre-existing; not mine).
- Processes: none started that remain (run_tests.py finished; I checked `ps`).
- Scratch: `build/m4.6/s5/fix5-out/v1` (9072 files) can be deleted.
