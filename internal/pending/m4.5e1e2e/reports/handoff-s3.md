**From the fourth session of M4.5e1e2's continuation (2026-12-01; what the planning must know):**
- **Read first:** record 0064 item 13 (its bullets "Three dimensions" and "As built in the continuation's
  fourth session"), item 14 (Part F) and item 17 ("The lint step as built"); `internal/pending/m4.5e1e2e/`
  (its README lists this session's reports: the lowering owners' state file and reports 1 to 8, the encoder
  owners' 1 to 13, the test-mutators' 1 to 12, the six audit reports with their probe sources).
- **What exists for the rest of three dimensions.**
  - *The encoder* accepts and rejects depth 3 by POSITION (`DepthSite` in `array_vtype`; six switches in
    `src/backend/encode.cpp`: Local and RowParam open; StructRange, Static, Member and Literal closed).
    Opening a position is one constant; what the encoder then lacks for it is unknown beyond the last
    session's draft, which accepted all positions behind one gate (edg-backend report 2 has its re-read
    position by position, and report 10 Part B the split).
  - *The lowering* has a distinct leaf type per shape (`MatLeaf` for an array of matrices,
    `ElemMat`/`elem_leaves_deep` for an element's matrix member, `RLeaf` for a range over matrices), so that
    no older walker can read a matrix as a row; every walker not taught stops loudly. `check.cpp` refuses
    the unbuilt forms: the table of 19 refusals by form, with file, line, text and pinning case, is
    il-analyst report 6 (corrected in 7).
  - *A range over structures with a matrix member:* design notes in the lowering's state file ("2i"): open
    only the range and `p[e]` positions of `element_arrays_direct_scalars` (it also gates members and
    globals); take `range_rleaves` through `elem_leaves_deep`; give `p[e].m[e2][e3]` a contract key
    (`member_of_param_elem` handles one index after the member). Questions 377, 383, 346, 381 and 397 stay
    rejected for it.
  - *Globals, `static` locals and members:* nothing beyond the refusals. **Two branches of `check.cpp`'s
    `row_whole_argument` (`GlobalAddr`, `MemberAddr`) would accept a three-dimensional global or member
    passed whole to a row parameter today and are unreachable only because the declarations are refused:
    re-argue them before the declarations open.** `holds_matrix_range` is unused, kept for this.
- **What does not exist:** anything for a matrix of structures (question 363); a long-tier test for the
  whole copy through a pointer into an array of structures with a matrix member; a type witness in the
  emitted Viper (question 405).
- **How this session built it** (the third session's method held; plan for it, not for "one agent, one
  proof, one audit round per part"): proved sub-steps of 15 to 45 minutes, each a snapshot ref with five
  conditions run; a lowering instance replaced at 340k to 500k tokens (five instances for two slices); an
  end-to-end probe of the encoder's real output through each slice BEFORE its tests are written; the lint
  MEASURED over each lowering snapshot's self-test output as it lands; an audit round per half slice, each
  on a snapshot composed from the agents' refs (five rounds and a short read; one of them on the lint
  alone). **The lint and the tests were the critical path, not the lowering:** seven test-mutator instances
  against five il-analysts, and the role is one holder of one file (`scripts/lint_viper.py`). A plan that
  gave the tests and the lint to two roles with disjoint files would have saved about two hours here; this
  session did not do so, because adding agents is not the orchestrator's to decide.
- **What the audits teach about the lint** (record item 17 has each): a rule proved "clean on everything we
  have" can still be vacuous (the per-type runs' silence; found only by mutating trusted rows in two-table
  files, which neither the suite nor the self-test contains); an admission written from one real text can
  be wider than that text (the copy from a global array); a clause comparison that drops grouping can pass
  text that flips a Silicon verdict. **For any plan that touches the lint: a mutation battery over the
  trusted methods of the audit corpora is part of each rule's proof, and at least one two-table unit
  belongs in the self-test's regenerated output** (today none of its 3,631 cases is one).
- **Costs measured** (record item 13, "Costs measured, listed"): a row or matrix of a fully initialized
  24-cell cube passed to a range callee 125 to 190 s; one function holding an initialized array of
  structures with a matrix member beside an initialized structure of the element type 273 to 408 s; a
  whole copy through a pointer with a read back: no verdict in 300 s (532 s with a longer limit). The
  tests use `[2][2][2]` cubes, zero-filled arrays and one initialized object per function. The slowest new
  test took 98 s at a load of 20 (`negative/array_rows_param_depth3_pairing_matrices_wrong.c`).
- **Listed limits this session added** (each fail closed; record item 13): an invariant read through a
  matrix parameter with any index outside is reported as `permission`, not `out-of-bounds`; an element
  index outside the array in a loop invariant reports two rows; after a loop that passes `c[i]` to a range
  callee a true claim about another cube fails (reach by field; pinned as a false alarm); a write of an
  element's scalar member in a loop reaches its `int` matrix cells; a fill loop followed by a read is
  `uninitialized` (as at two dimensions: it needs a quantifier, Part F); the checker's text for
  `p[e].m[j][l]` in a contract is an older one about heap reads (misleading; the encoder rejects first).
- **Should-fix items of the audits not taken, with their reasons:** sixteen rows of audit A3's table of
  probes are not tests (the cap; test-mutator report 11 lists them: ghosts per cell, `cerastes_old` and
  `decreases`, counts of zero, the forwarder pairings, amounts, loop callees, sequencing beside an access,
  `bool` cells, C++); the new `check.cpp` Store rule for a whole-structure store through an index step and
  the guarded-range backstop cannot be reached from C (the encoder rejects first) and are pinned by
  self-test cases only; `--strict-init` cannot declare a local array of structures with a matrix member
  without an initializer (an older rule: `uninit` on an array of aggregates is M4.8's).
- **The session's tools** are scratch, under `internal/pending/m4.5e1e2e/tools/` for the ones worth
  keeping (the lint's set-diff and mutation scripts `shardlint.sh`, `lintcmp.sh`, the auditors' `mutlint.py`
  and `variant_check.py`, the encoder owner's `lintmeas.sh`): a plan that gives the lint a mutation battery
  as a standing proof should promote them to `scripts/` with a self-test (question 193's rule).
