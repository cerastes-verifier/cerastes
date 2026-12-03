# edg-backend (instance 3), report 4: the flip proof of Part X on refs/tmp/e2-il25 -- PROVED, 0 failures

Token count: about 60k (estimate). Nothing under src/ touched. Files I hold: box.env, edg-backend-state.md, logs/, edg/inverse_regen.py.

## 0. The audit lane (done first)
`box_lane.sh ship audit refs/tmp/e2-x20` (a06640cd18) and `build audit` (57 s): ran; `git status --short` in the lane: empty; the three binaries (build/cerastes, cerastes-fe, cerastes-vir-selftest) were rebuilt at 16:55-16:56 CET. "LANE audit READY at e2-x20" was written to the state file before any regeneration started.

## 1. Ship and build (ran)
`ship work refs/tmp/e2-il25` (5bf1cbf4f5, parent 3d50a84a; lowering and self-test only), `build work` (57 s); lane work `git status --short`: 0 lines. The frozen binaries (lane work build/e2s2-frozen) were left as they are. The baseline (`base/build/e2s2-base/{regen,vir}`) was copied with `cp -a` on the box host into lane work `build/e2s2-base/` (nothing was run in lane base). The tests tree of e2-il25 is the baseline's (3d50a84a differs from ac8e9027 in documents only), so the same 7808 programs are regenerated.

## 2. Regeneration (ran, lane work, -j 6, box load 10 to 35 during the runs)
- `python3 scripts/regen_vpr.py --out build/e2s2-x25/regen -j 6`: **7808 expected, 7808 written, 0 missing** (64 s). Run id 20261203T155854Z-495c38d7 (same manifest hash as the baseline's).
- `build/cerastes-vir-selftest build/e2s2-x25/vir`: **3738 lowering cases written, 641 rejection cases checked, 0 problems** (3725 + 13 e2x cases; 640 + 1).
- `vprdiff.py build/e2s2-base/regen build/e2s2-x25/regen`: compared 7808 entries (all in both): **6982 identical, 826 differ** (`vpr and vpr.map` each), none only in one tree.

## 3. The exact inverse rule (ran: build/m4.5e2/edg/inverse_regen.py, also in lane work build/e2s2-x25/)
For every differing entry: the Part X rows are the new map entries of category `permission` whose message ends ", which may point outside the structures this function holds"; the binding lines are `var b__<n>: Ref` and `b__<n> := ...` (the baseline holds no `b__` name in any file; checked by grep over both baselines). Removing the row lines and binding lines from the .vpr, the row entries from the .map and renumbering every other map line (and every `// expect: error ... @ Lnn` line, in the self-test) gives, **byte for byte, the baseline's .vpr and .map**. Further checks that fail the entry: a removed row line that is not an `assert`, two rows on one line, a non-row map entry on a removed line, an expectation naming a removed line, binding declarations not equal to assignments, an entry only in one tree.

### Programs (regen): `build/e2s2-x25/regen` vs baseline
- 7808 entries, **6982 unchanged, 826 changed, 826 reduce exactly: 0 failures**, 0 only in base, 0 only in new.
- Rows: **1729** (826 entries; 425 test files). By rule: **call argument 1637** (`passes `x``: 1622; `passes a pointer`: 15), **return 92** (`returns `x``: 76; `returns a pointer`: 16).
- Bindings: **4** (4 declaration + 4 assignment lines), all in `tests/memory/matrix_depth3_member_pointer.c` and `tests/memory/negative/matrix_depth3_member_pointer_wrong.c`, one per mode.

### Self-test (VIR cases): `build/e2s2-x25/vir` vs baseline
- 3725 baseline cases: **3385 unchanged, 340 changed, 340 reduce exactly: 0 failures**; 0 only in base; the 13 only in new are the e2x cases (`e2x_pass_*` x7, `e2x_return_*` x6), listed by the script as "only in new" (these 13 lines are its only output besides the totals, not failures).
- Rows **431**: call argument 416 (`passes `x``: 377, `passes a pointer`: 39), return 15 (`returns `x``: 7, `returns a pointer`: 8). Bindings **13** (13 + 13 lines). Same figures as the il-analyst's report 1b (340 cases, 431 rows, 13 bindings).

## 4. The test lists (ran: set comparison in python)
`build/m4.5e2/s0/flipsx-actual.txt`: the changed test files, mode suffix dropped, **425** (389 under `tests/`, of which 6 in `tests/long/`; 36 under `doc/`).
- Compared with flipsx-expected.tsv (325 files) and flipsx-borderline.tsv (100 files; heap views such as `free(p)` only): **files changed but not expected: 0. Files expected but not changed: 0. Actual = expected + borderline exactly (325 + 100 = 425, the two lists disjoint).**
- Borderline: **all 100 changed**: the row reached every one (e.g. `tests/vlibc/vlibc_calloc_zero.c`: `passes `s`, which may point outside the structures this function holds` at the `free(s)` line, before the heap view's own rows).
- Nothing the rule fails to explain. Rows per entry are in build/m4.5e2/edg/regen-rows-per-entry.json.

## 5. For the lint-owner
Flipped regeneration: lane work `~/cerastes-e1e2/work/build/e2s2-x25/regen` (container `/work/cerastes/build/e2s2-x25/regen`, 7808 .vpr + 7808 .map, MANIFEST inside); self-test output `build/e2s2-x25/vir` (3738 + 3738). New text: the row `assert <WF over the argument or the returned value>` after the call's/return's value is computed, and in 4 regen files + 13 self-test lines `var b__<n>: Ref` / `b__<n> := <expr>` immediately before the row. Baseline copy in the same lane: `build/e2s2-base/{regen,vir}`.

## 6. Not done / leftovers
- The baseline was NOT retaken (as instructed). Wait for the orchestrator.
- Leftovers in lane work to clean at session end: `build/e2s2-x25/` (keep until the lint has run) and `build/e2s2-base/` (a copy of the baseline).
- Logs: build/m4.5e2/logs/{ship-audit-x20,build-audit-x20,ship-work-il25,build-work-il25,x25-regen,x25-vir,x25-vprdiff-regen,x25-inv-regen,x25-inv-vir}.log.
