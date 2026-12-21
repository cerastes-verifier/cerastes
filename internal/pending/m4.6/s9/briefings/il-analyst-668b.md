# il-analyst-668b (M4.6 session 9): question 668's fix in the lowering (replaces il-analyst-668, the designer)

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s9`). Role `il-analyst-668b`: report
`$S/il-analyst-668b-report-<k>.md`, state `$S/il-analyst-668b-state.md`, scratch `$S/il-analyst-668b/`. **Machine
share: 1 verifier run** until the orchestrator raises it (another agent's test runner is active); builds `-j 6`.

**Read:** the design `$S/668/design-668.md` (all), its report `$S/il-analyst-668-report-1.md`, state
`$S/il-analyst-668-state.md`, probes `$S/668/p/`, hand-edited Viper `$S/668/e/`; the rule as filed: record 0075 item 9,
the paragraph "Amended in session 9 (question 668 ...)" (`$W/internal/decisions/0075-chars-and-strings.md`; it wins over
the design) and decision 0038 item 9's line "Amended by record 0075 item 9 (M4.6 session 9, question 668)".

**Where you work: your own worktree, not `$W`.** Question 663's change (`src/vir/check.cpp`) is cut but not landed and
may need fixes built in `$W/build/cmake`; a half-edited `lower.cpp` there would break them. So:
1. `git -C $W worktree add --detach $S/wt-668 refs/tmp/m4.6-s9-p` (663's snapshot); symlink its `third_party/*`,
   `build/edg`, `build/tools` to `$W`'s; its own `build/cmake` configured from `$W/build/cmake/CMakeCache.txt`'s
   `CERASTES_*` settings with its own output paths (session 8's recipe:
   `internal/pending/m4.6/s8/reports/edg-backend-base-report-1.md`, "Build and freeze"; a separate build directory: not
   under `$W`'s build lock). Build `cerastes cerastes-fe cerastes-vir-selftest` there once, before any edit.
2. **Phase A, before any edit of `src/` (the owner's answer to question 670 (a), which the design left pinned):** write
   `$S/668/addendum-670.md`:
   - **the predicate**, positive: a pointer `Local` with exactly one initializer that is a formal's own place (the
     design's §2.2 (c)), never assigned, its address never taken, one level only (a local copied from a local does not
     qualify); read from the initializer as the encoder's string-root chain is (`encode.cpp:22144` is the model);
   - **probe `c8`** (`$S/668/p/`): hand-edit its Viper with the own amount and run it in Silicon (your 1 run);
   - **rescan** `$S/base/vpr/` (12380 files) for lends rooted at a pointer local beside a held group: list them and
     pre-register each byte-identical, among them `tests/memory/lit_reads_star_param_pointer_local.c` and question 657's
     walking-pointer tests (`heldgroup_loop_*`, `main_args_loop_*`);
   - why a pointer local tied to a literal must never qualify (it would lend nothing and flip a verifying test: a STOP).
   If the probe fails or a verifying program would change, write that first: narrowing the owner's answer is his call.
   Hand back report 1 when the addendum is written.
3. **Phase B, after `$S/go-668.md` exists:** implement in `$S/wt-668` (`src/vir/lower.cpp`; a new
   `src/viper/selftest_cases74.inc` with one case per row of the design's §2.2 table and the addendum's forms, each with
   the exact printed form in a `has` line; its registration in `src/viper/selftest.cpp`); self-test 0 problems;
   `scripts/format.sh --check`; the regeneration without Silicon (`regen_vpr.py` from `$S/wt-668`, `-j 1`) compared with
   `$S/base/vpr` by `scripts/vprdiff.py`: pre-registered byte-identical but the new tests; freeze into `$S/frozen/q0/`
   (SHA256SUMS, README last). The orchestrator ports your diff to `$W` after 663 lands and freezes `q` there.
