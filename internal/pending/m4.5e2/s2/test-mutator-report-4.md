# test-mutator report 4 (Task 4 steps 1 to 5: Part X's close), M4.5e2 session 2, instance 2, 2026-12-03 17:14 to 17:45 UTC

Lane work (refs/tmp/e2-x20, HEAD a06640cd, `build/cerastes` md5 8a4e719c..., frozen binaries `build/e2s2-frozen/cerastes` md5 d92c8ec2...), 6 jobs, capped table.
`git status --short` in lane work: empty before the runs and after (checked, after the files of step 5 were copied in and removed again). No process of mine is left on the box. Nothing in src/ or scripts/ touched.
Steps 1 to 5 done. Step 6 (drafts) not started, waiting for your word.

## 1. THE MESSAGE-TEXT CHECK (result: NO existing test or doc example prints the Part X phrase; no console block is stale)

Ran: instead of only the candidates (the 45 tag-(ii) `permission` rows at a call or return), I ran **every must-fail file among the 425 changed files except the five `tests/long/` ones**:
216 files, 422 `cerastes verify` runs (one per `// mode:` of each file, with the file's `// verify-options:` where it has one), all on the lane's build (the Part X build), stderr kept in
`build/m4.5e2/s0/msg-new/<path with / as _>.<mode>.txt` (list: `build/m4.5e2/s0/msgcheck.list`, runner `msgcheck_run.sh`; 6 at a time, 5 to 16 s each, wall 17:19 to 17:35 UTC, load 17 to 53).
Every run exited 1 (a verification error), none 2 or 3.
- **Count of files whose output contains "which may point outside the structures this function holds": 0** (grep over all 422 outputs). So the frozen binaries were not needed for any file (nothing to put side by side).
- The phrase does occur in the build: it prints for the new files and for the auditor's probes (steps 3 and 5 below), so the grep would have found it.
- The five `tests/long/` must-fail files were not run: none has a tag-(ii) `permission` row at a call or return line (tag (ii) is "no" for `chain3_drop`, `chain3_free_mid`, `global_leaf_replace_member`; `invalid-free` heap rows for the other two), and they take 2 to 9 minutes each. Not run.
- Instance 1's Flips X re-run (all 425 files, every outcome as before) already showed no category or line changed; this adds that no text changed to the Part X text either.

**The doc examples (36 changed, 13 must-fail) against the pages' `console` blocks.** All 13 printed in both modes (the two modes print the same text for each). Six pages quote the output with `<basename>:<line>: error:`:
| example | page : line | quoted text equals printed text? |
|---|---|---|
| array_of_structs_alias_error.c:25 | memory.adoc:1124 | yes |
| owning_field_local_error.c:37 | error-messages.adoc:1039 | yes |
| aggregates_points_alias.c:31 | tutorial/arrays.adoc:222 | yes |
| heap_marked_buffer_error.c:26 | tutorial/heap.adoc:218 | yes |
| heap_owning_field_error.c:33 | tutorial/heap.adoc:187 | yes |
| structures_point_write_y_error.c:19 | tutorial/structures.adoc:43 | yes |
The other seven (array_member_alias_error, marked_pointee_local_error, owning_field_marked_read_error, owning_field_marked_untied_error, owning_field_unmarked_error, struct_overlap, struct_array_heap_error) have no console line in any page (searched by file name and by the printed message text). **No block is stale.**
(The new `range_struct_past_end_error.c`'s line is already at memory.adoc:1157: matches what the build prints, report 3.)

## 2. `tests/memory/negative/range_struct_past_end_live.c` corrected

It now carries two rows, `// expect: error permission @ L26` twice. The second row shifted the call from L25 to **L26** (the `// <- here` line); Pins and Pre-registered lines rewritten (the Pins line says the live row is the callee's own, second report, and
that the frozen build reports one error: step 3). Passes in both modes (step 5). Edited in the worktree only (copied into the lane for the run, the lane's copy restored by `git checkout`).

## 3. The auditor's five probes on the frozen binaries and on the lane's build (one run each, both modes; logs `build/m4.5e2/s0/probes-out/`, `probes-out.txt`)
The frozen build equals the auditor's emulated baseline in every probe where it ran.
| probe | frozen (pre-Part X), exit | lane build (Part X), exit |
|---|---|---|
| d01_owns_callee.c (`own(&p[n])`, callee `owns(*q)`), L21 | 1 error: `calls `own`, which needs to own `p[n]`, without owning it`; exit 1 | 2 errors at L21: the same message, then `passes `&p[n]`, which may point outside the structures this function holds`; exit 1 |
| g19_ret_atom_result.c (`return &p[1]`, `ensures(r, owns(*r))`), L15 | 1 error: `returns `*r` without holding it` (+ note at L13); exit 1 | 2 errors at L15: `returns `&p[1]`, which may point outside ...` first, then `returns `*r` without holding it`; exit 1 |
| g20_free_struct.c (`free(&p[n])`, C only; in c++20 the file does not compile: error #144 on `malloc`'s void*, the same in both builds, exit 2) | c23: `invalid-free: frees `&p[n]`, which may already be freed ...` at L25; exit 1 | c23: that, plus `permission: passes `&p[n]`, which may point outside ...` at L25; exit 1 |
| x28_matrix_ite_index.c (`gw(&v[c ? 1 : 0])` over `struct W v[2]`) | both modes: exit **3**, `Silicon's output is not a banner and one verdict (unexpected line: Prover warning: ... 'not' cannot be used in patterns.)` at Viper (2702,73) | the same exit 3, the same text, at (3006,73) (so the auditor's old-exit-3 claim, issue 5, is confirmed: it is not new) |
| range_struct_past_end_live.c, L25 of the original (L26 now) | **ONE error**: `calls `watch`, which needs `&p[n]` to point to a live object`; exit 1; **no error at the closing brace** | **TWO errors** at the call: that one, then `passes `&p[n]`, which may point outside ...`; exit 1 |
Answer to your question: the frozen build reports **one** error for the `live` callee, at the call line, none at the closing brace. Record 0064's "two false permission errors, one at the closing brace" is not reproduced (the auditor's observation holds); the 0064 sentence should not be quoted.
The probes' sources are copies of build/m4.5e2/audit-X/p/ in `build/m4.5e2/s0/probes/` (not in tests/).

## 4 and 5. Three more Part X files: registered rows (written before their run), then ONE timed run in lane work
Registered before the run (each file's header says so in its `Pre-registered` line):
| file | registered | UNSURE as registered |
|---|---|---|
| tests/memory/range_struct_pass_matrix_member.c | verified + native-ok, both modes (struct `W {int n; int m[2][2];}`; `pass_elements`: `gw(&v[0])`, `gw(&v[1])`, `gw(v)`; `pass_loop`: `gw(&v[i])` under a loop; `pass_cond`: `gw(c ? &v[0] : &v[1])`, `hw(...)` in `&&` and in `?:`; `pass_null`: `gw(NULL)`, `gw(c ? &v[0] : NULL)`) | `gw(NULL)` with a matrix-member structure (the audit had probed NULL only for a structure without a matrix) |
| tests/memory/negative/range_struct_past_end_cond.c | permission @ L24: `sink(c ? &p[n] : NULL);` under `owns_range(p, n) && 1 <= n`; message "passes a pointer, ..." | one error only (the false arm verifies) |
| tests/memory/negative/range_struct_past_end_owns_callee.c | permission @ L26, written twice: `own(&p[n])`, callee `owns(*q)`: `Pins:` says two reports (question 497) | the order of the two messages (the harness does not compare it) |
Run: 17:39:22 to 17:39:45 UTC, load 6, `run_tests.py -v` through the timing wrapper over the three files and the corrected `_live` file (6 jobs): **16 passed, 0 failed, 0 skipped** (8 verify runs, native-ok clang 2 and GCC 2 each in both modes, 4 canaries). First run, so question 160 corrected nothing:
all three registered as run. Times: verify runs 10.1 to 11.6 s each (matrix_member 11.6 / 11.6, cond 11.2 / 10.1, owns_callee 10.7 / 10.6, live 10.2 / 10.5 for c23 / c++20), nothing near 60 s; log `build/m4.5e2/s0/s5.log`, `s5.times`.
Printed (both modes identical):
- cond: `range_struct_past_end_cond.c:24: error: permission: passes a pointer, which may point outside the structures this function holds` (one error)
- owns_callee: `...:26: error: permission: calls `own`, which needs to own `p[n]`, without owning it` then `...:26: error: permission: passes `&p[n]`, which may point outside the structures this function holds`
- live: `...:26: ... calls `watch`, which needs `&p[n]` to point to a live object` then the Part X message
- matrix_member: `verified (6 functions; ...)`, and `gw(NULL)` with a matrix-member structure verifies (the registered UNSURE resolved).
`scripts/run_tests.py --check-headers` (local): "7040 of 7040 headers ok, 0 orphan golden files, 1 skipped" with the three new files and the edit (cond's `twin:` is the matrix file, so the positive has its must-fail twin).
Files are in the worktree only (untracked: the three new files; the live file modified); lane work holds none of them (removed; `git status --short` empty).
Not pinned (named for the next session, as asked): the quantified row's failing path (the auditor's x27/x18: a loop-assigned pointer to a matrix structure passed inside the loop); Part D changes its rows.
Other findings for you (no action by me): the auditor's issue 3 (`takes((struct H){&p[n], 0})`, exit 3) and x28's old exit 3 are unchanged by this work and still untested.

State: build/m4.5e2/test-mutator-state.md is current. Token count: about 120,000 estimated.
