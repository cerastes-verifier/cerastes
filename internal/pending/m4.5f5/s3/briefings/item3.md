# Item 3 (the owner's): nested ordinary loops that read a structure's first node — briefing

Read with `build/m4.5f5/s3/briefings/common.md`; record 0073 item 13 (as amended for item 3 before its code: the
amendment text is `build/m4.5f5/s3/item3-amendments.md`, applied to the record by the orchestrator at Commit 4's cut)
and decision 0045 item 14 (its amendment note, same file); session 2's Audit LL issue 1 and re-read L-2
(`internal/pending/m4.5f5/s2/audits/auditor-report-8.md`, `-9.md`). Its own commit, after Commit 4.

**Why.** The owner reversed item 13's narrowing at session 2's close (question 4, "Build it in session 3", against the
recommendation): an ordinary loop nested in another loop that reads `s->head` of a `requires` block site with one link
leaf gets item 13's liveness-only place too. Today such a loop reports `lifetime` (the gate in `leaf_place_key`,
`src/vir/lower.cpp`; pinned by `tests/memory/negative/own_list_loop_ordinary_nested_loads_head.c`), and the lint refuses
the snapshot inside an enclosing loop's body (decision 0045 item 14).

**Settled:**
- **The rule** (record 0073 item 13 as amended): a nested ordinary loop carries the place when every enclosing loop
  carries the same place (every enclosing loop is an ordinary loop that reads the leaf, directly or through the loops it
  holds); its snapshot `lb_ := null; if (<guard>) { lb_ := <leaf> }` and amount `kl_lb_ := perm(<liveness cell>)` stand
  inside the enclosing loop's body before its own loop, after the alias splits, once per entry. A loop nested in a
  predicate loop is refused (the holder rule of a predicate loop, at any depth). The only-inner-loads shape verifies
  (the enclosing loop carries the place through its inner loop).
- **The lint** (decision 0045 item 14 as amended): that pair of assignments inside an enclosing loop's body is admitted
  by positive identification (the `lb_`/`kl_lb_` pair of one place, the `while` that follows carrying `lb_ != null ==>
  acc(<that cell>, kl_lb_)` and its not-lost row, every enclosing loop carrying a place of the same leaf); no other `lb_`
  ghost is assigned inside a loop's body: the older in-loop `lb_` of a nested loop's place through a heap read (over
  `cerastes_owns(*b)`) stays refused, with a twin.
- **Pre-approved by the owner's rule for the row:** the pin `own_list_loop_ordinary_nested_loads_head.c` retired and
  replaced by a positive and a twin; the self-test cases `partl13_nested_inner_loop_gets_no_place` flipped (positive +
  a twin that stays refused). Any other change to an existing test, Viper, map, self-test or lint case: STOP.
- **Pages:** the Memory page's "in a loop not nested in another" sentence (the orchestrator's) changes in this commit.

**By agent:**
- **il-analyst2:** the gate (`leaf_place_candidate`, every enclosing loop with the same candidate key) from the drafts
  `build/m4.5f5/s3/il-analyst-drafts/item3/`; the self-test cases; Silicon on the new lc cases.
- **lint-owner2:** the in-loop snapshot rule with twins (the older `cerastes_owns(*b)` form stays refused, a twin);
  fixtures from the real output of the item-3 tests.
- **test-mutator:** the 20 files in `build/m4.5f5/s3/item3-tests/` moved into `tests/`, the nested pin retired; run
  once each on the item-3 build.
- **edg-backend:** the regeneration and the proofs (vprdiff: only the nested-loop tests' files and the retired pin;
  rejections; self-test; the lint over the whole regeneration).

**Audit I3** (one full round, 60 minutes; new semantics): the nested place holds no more than liveness and is given
back at every level; no predicate loop gets one at any depth; the snapshot inside the enclosing body cannot read a
cell the enclosing loop does not frame; vacuity; the lint's in-loop rule (positive identification, the older form still
refused) and, as an extra question, the lint fix of Commit 4 (`git diff eec3ddba <Commit 4> -- scripts`: a `PL_`
predicate must lie on a cycle). **No-Silicon probes: the regeneration hook** (`--cerastes_verify_selftest=silicon_timeout`,
as `regen_vpr.py`); `CERASTES_JAVA=/bin/false` is ignored by the driver.
