# il-analyst-l1 (M4.6 session 7): question 657, the literal-plus-loop internal error, design then code

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s7`). Role `il-analyst-l1`: report
`$S/il-analyst-l1-report-<k>.md`, state `$S/il-analyst-l1-state.md`, scratch `$S/il-analyst-l1/`. **Machine share 2;
builds `-j 6` through the flock.** Your files (code phase, after `$S/go-l1.md`): `src/vir/` (the one holder of
`lower.cpp`), `src/viper/` (a new `selftest_cases72.inc`: tell the orchestrator, who registers it). **Phase 1 is design
only.** The worktree's `src/` holds Part M uncommitted (= snapshot `refs/tmp/m4.6-s7-m3`, frozen `$S/frozen/m3/`);
your fix goes on top of it and is its own commit after Part M's (Commit 9).

**The problem** (`internal/questions.md` question 657; the owner chose to fix it now). On `frozen/m3`, a loop over
`argv` in `main(int argc, char **argv)` ends in exit 3 whenever the program has a string literal anywhere:
"internal check: an automatic permission invariant of this loop (decision 0038 item 3) (cerastes bug: Loop invariant
`p_argv__1 != null ==> acc(lvloc(block_of(p_argv__1)).lv, kl_p_argv__1__0)` might not hold on entry ...)". Reproducers:
`/tmp/claude-1000/s/069860729182/scratchpad/l1/{a_lit_in_main,b_lit_elsewhere,c_lit_elsewhere_called}.c` (copy them
into your scratch). The same limit predates Part M: a function with a `reads_range` place over pointer cells, a string
literal and a loop (`$S/il-analyst-m2/c/litloop.c`, exit 3 on `$S/frozen/base/`). The likely cause: the loop's
automatic invariant re-asserts the liveness cell of the place's block at the snapshot `kl = perm(...)` taken before the
loop, while the invariants of the held literal groups also ask for the liveness cells of the literal blocks; in a model
where the place's block equals a literal's block, `kl` already counts the literal's share, so the two together ask for
more than is held. Confirm or correct this from the emitted Viper.

**Design** (`$S/design-l1.md`, then report 1 and hand back), each claim [R] with file:line or emitted Viper:
1. The cause, shown on the emitted Viper of the reproducers (and whether every program with a range or entry place, a
   held literal group (or a read-only `const` global group) and a loop hits it, or only some).
2. The fix: positive identification of exactly the case (for instance: when a held group of literals or read-only
   globals is carried by the loop, the automatic invariant of a place's liveness asks for the place's own amount, not
   the snapshot; or the snapshot is taken of the place's amount only). Why it is sound: decision 0038 item 3's purpose
   for the snapshot (what it frames), and that the loop then still holds every permission it held before, no more.
3. **Byte-identity:** which existing programs' Viper changes. Pre-registered: none may change but programs that today
   end in this internal error (no passing test can have that shape); if the fix's natural guard would change others,
   narrow it and say so.
4. The self-test cases (the reproducers' shapes, a twin each that must still fail: a callee that consumes part of the
   place inside the loop, a loop that frees, a write through the place), and the C tests the test-mutator should write.
5. The lint: does the fix change text the lint pins (the loop's automatic invariants, Part M's entry rows; Part M's lint
   rules are `$S/lint-owner-m2/part-m.diff`)? Say exactly what the lint must learn.
Then wait for `$S/go-l1.md`.
