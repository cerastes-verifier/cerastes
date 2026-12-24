# edg-backend, briefing 1: Step 0 (build, tools, frozen base, baseline, watchdog), then Table T-V

Read `$S/briefings/common.md` first; then the plan's §0, §1, §2 (item 18 and the table), §3 "Step 0" and "Part V", §5, §6. **Your files:** `src/backend/`, `src/driver/`, `internal/encoding.md`, `internal/il-inventory.md`, `$S/tools/`. Role name `edg-backend`. **Share here:** 2 verifier runs at a time (none is needed for Steps A to C).

**Step A, the build and the tools.**
1. Submodules: `git -C $W submodule update --init --reference <the main checkout's module dir> <path>` for `third_party/edg`, `third_party/silicon` (with its own submodule `silver`), `third_party/vlibc`; the modules of the main checkout stand in `/home/matt/Documents/cerastes/cerastes/.git/modules/third_party/*`. (Read only there. `internal/notes/side-sessions.md`
   and the memory of the project say the same recipe.) Then `scripts/bootstrap.sh --build-only` from `$W` through a script file, under `flock $W/build/s13/build.lock`.
2. Copy from `$W/internal/pending/m4.7/s6/tools/` to `$S/tools/`, with this worktree's paths (`.claude/worktrees/s13`, `build/s13/s1`, refs `refs/tmp/s13-s1-*`, branch `s13` in `land.sh`, the lock `build/s13/build.lock`): `memrun`, `watchdog-m47.sh` (as `watchdog.sh`), `baseline.sh`, `mkwt.sh`, `devwt.sh`, `testwt.sh`, `sidecut.sh`, `snap.sh`, `land.sh`,
   `postland.sh`, `prove.sh`, `proof.sh`, `runtests.sh`, `rejtexts.py`, `rowdiff.py`, `cmpvpr.py`, `cmptexts.py`, `static-stages.sh`. `memrun` uses the slice `cerastes-s13.slice` with `MemoryMax=20G` (12G a run). **No copied tool may still name `m4.7`** (`grep -rn 'm4\.7\|m47' $S/tools` is empty but for comments on their origin); the watchdog's patterns
   name `worktrees/s13/` only. shellcheck them.
   **`memrun` first of all (it takes a minute): other agents wait for it.**
3. Start the watchdog detached (`setsid nohup $S/tools/watchdog.sh 50400 >/dev/null 2>&1 < /dev/null &`), and give its pid in your state file. It is the one process that outlives your hand-back.
**Step B, the frozen base:** `$S/tools/baseline.sh base HEAD <jobs>`: the frozen binaries `$S/frozen/base` (README last), the VIR self-test's files `$S/base/st`, the regeneration `$S/base/vpr`, `$S/base/rejections.txt`, the raw texts `$S/base/rej-out`. 10 jobs (no Silicon). Tell the counts.
**Hand back after Step B** (report 1), so that the others can start on the base; I resume you for Step C.

**Step C, Table T-V** (30 minutes; report 2). For every form of item 18 a probe program in C23 and C++20 (the plan's §3 Part V lists them: `s->head->value`, `n->next->value`, `n->next->value = 3`, `n->next->value += 1`, `n->next->value++`, `t->left->right->value`, `*`-forms (`(*n->next).value`, `*chain`), `free(t->left)`, `free(n->next)`, a `check`, an `if`
with `&&`, an `else if`, a `return`, a declaration, a `for` initialization, a ghost statement, `switch (n->value)`, `switch (n->next->value)`, and each form of "Not built"): the VIR of the chain as the reader builds it today (which `Deref`/`MemberAddr` nesting, what C++ adds), the outcome today, and what the positive reader must accept. Which loops
`is_predicate_loop` names before and after (predicted) in the corpus: which corpus programs hold a `switch` in a loop over a node's member, and a chain in a loop. Expected: chains of `Deref(MemberAddr(...))`; no loop of the corpus, and not `programs/loop_switch.c`, becomes a predicate loop. **Anything else: stop and report.** Say also which corpus programs
item 18 changes at all (expected: `own_list_strict_owner_direct.c`, its `_leak` twin, and the flips `own_list_limit_load_deref.c`, `own_list_limit_switch.c`).
