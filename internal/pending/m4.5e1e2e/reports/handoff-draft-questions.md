<!-- DRAFT for internal/handoff.md section 8, written during the session (first cut 03:02 UTC, 2026-12-01).
     Goes in under the earlier "Settled with the advisor ..." blocks. Extend as questions arise. -->

**Questions of the fourth session of M4.5e1e2's continuation (2026-12-01), for the owner's review.** Each says
first whether the matter is fail closed or unsound; none is unsound. 395 and 400 were answered by the owner
in the session; 396 to 399 were settled with the advisor before the owner's overnight rule; from 401 on the
owner's overnight rule applied ("If you have questions default accept the recommended answer, but document
the question in the handoff for my review tomorrow", about 02:08 UTC): the advisor first, then the
recommended answer, the fail-closed one wherever soundness is in play.

- **395, two Part E pins failed on macOS** (fail closed: both platforms reject all twelve programs; only the
  rejection tag differs). `tests/memory/negative/matrix_row_truth_const.cpp` and `matrix_row_truth_const_c.c`
  failed in GitHub's `macos-27` job on `main` after PR #39 and on the Mac, and passed on Linux; the last
  session's full check ran on Linux only. The twelve failing rows are the files' `assert(...)` lines, and
  `assert` is the platform's macro. **The owner, 2026-12-01: "Follow recommendation for 395."** *Taken:* the
  twelve rows moved into four platform-tagged files (decision 0031's `platform:` lines); in the originals a
  comment stands in place of each lost `expect:` row and no line moved. *Alternative:* one tag on both
  platforms, by reading through the macro's expansion in the encoder. *As built* (Commit 8): the two
  originals pass on both platforms, the Linux pair on the box, the macOS pair on the Mac. One departure: in
  the two functions over a `static` local matrix the `assert` line became a cell read, since an unreferenced
  `static` matrix adds two front-end warnings.
- **396, whole structure values at three dimensions** (fail closed; it would be unsound only if the lowering
  read such a value without its matrix cells, which it does not: see the measurement). Record 0064 item
  13 as first written listed only the element copy `v[i] = v[j]` as not built; the encoder also accepted
  `f(v[i])` and `return p[0];` of an element with a matrix member. *Taken (advisor):* one predicate, not a
  list of forms: a structure is never read or written as a whole when a leaf path through it, counted from
  the root object of its place, has three index steps; the encoder rejects every whole-value position at
  its C line (`unsupported_type`). *Alternative:* reject only the copy statements. *Measured:* every such
  position reaches the VIR cell by cell or as an `Aggregate` of cell reads, which `check.cpp` cannot see, so
  the encoder's rejection is the only one and is a matter of scope, not a guard of soundness. Through a
  pointer the predicate does not apply (`struct W *p = &v[i]; t = *p;` stays accepted, with a pair).
- **397, a range atom under a guard at three dimensions** (fail closed: rejected). `z == 0 || owns_range(p,
  n)` over structures with a matrix member or over rows that are matrices is rejected by question 384's
  rule (`unsupported_annotation`). **Not measured:** guarded ranges over rows and over structures are
  accepted at two dimensions, and whether the guarded form's Viper at this depth passes the lint as it
  stands was not run. *Alternative:* accept it if a slice shows the guarded form lints clean. For the owner
  beside 384.
- **398, three choices of the three-dimension lowering** (no soundness content beyond the record). The
  trusted `alloc_arr_mat_<t>_<R>_<C>` states its length facts nested, as the record's layout paragraph has
  them (*alternative:* the spike's two flat quantifiers); the three bound rows say first, second and third
  index and name `c`, `c[i]`, `c[i][j]`; one past the end is allowed only at the last index of an address
  taken as a value. The words and the one-past rule entered the record after the first lowering snapshots
  had been built on them as their owner's stated defaults (a deviation from invariant 6's order; both are
  the stricter reading).
- **399, how the lint's per-type runs are combined** (lint only: no verdict passes through the lint). The
  first cut of the type-keyed table reported a problem line only when every per-type run reported that
  line, which let a receiver stated at one type's count in one clause and at the other's in another pass.
  *Taken (advisor):* the runs are combined per (declaration, receiver) group; a refusing twin was written
  first and is in the self-test. Also settled: fixtures under `scripts/testdata/`; up to ten single-file
  probes on the frozen build for real text. *Residue, listed:* a bare formal cannot be typed from the text,
  so a row stated wholly at another declared structure's shape passes.
- **400, the lint's type-keyed table and question 357's boundary** (lint only; nothing unsound). With the
  table keyed by type, a unit that declares two structure types with array members at one member index is
  no longer refused wholesale; with that, about 3,650 lines at guard, amount and kept-flag sites of the
  earlier audit rounds' kept Viper are no longer refused, by the same unedited rules that admit them in a
  unit with one such type. **The owner, 2026-12-01: "400: accept as built".** Audit round A1 afterwards:
  "stands" (6,262 newly clean line numbers in 228 files, each left clean by the unchanged lint on the unit
  cut down to one type; 0 unexplained). *Alternative:* revert, and keep "one such structure type per test
  unit".
- **401, the lint's kept rows on loops over an array of structures with a matrix member** (lint only; no
  verdict passes through the lint; taken on the overnight rule, with the advisor). Every loop over such an
  array emits "values kept / flags kept" rows over the matrix leaf, and the lint first refused them
  ("`old[label]` outside item 8's loop conjuncts"): a kept-flag site, so question 357's boundary. The
  advisor held the ruling until it was measured. *Measured:* once the lint has the ordinary rule for that
  shape's allocation (tied to the allocation's own clauses), every loop file is clean, with no edit in any
  kept-flag, guard or amount function; three refusing twins on real loop text (a kept row at the wrong
  member index, with a wrong count, over a leaf the allocation does not state) are in the self-test. So
  nothing was loosened and there was nothing to rule. *The alternative that was held ready:* the checker
  refuses a loop in a function that holds such an array. (Question 375 of the last session, which this
  resembles, is still an unreviewed exception of that session, not an answer of the owner's.)
- **402, three dimensions is not completed in this session** (fail closed: what is not built is rejected
  with a diagnostic and a pin; taken on the overnight rule, with the advisor, at 05:06 UTC, 4 h 36 in). The
  plan's rule starts the next part unless the remaining work would pass twelve hours, and sends a stop
  INSIDE a part already begun to the owner. Three dimensions was begun and is built for automatic locals of
  both shapes and for a row parameter whose row is a matrix (ranges, contract reads, calls, returns, loops,
  two places in one contract). *Taken:* the lowering stops there; a range over structures with a matrix
  member (`struct W *p`, `p[e].m[j][l]`), globals and `static` locals, and members are not begun and nothing
  of them is built ahead; they go to the planning session with a matrix of structures and Part F.
  *Reason:* what the built part still owed at that hour (lint rules, tests, a joined proof, two audit
  rounds and their fixes, the pages, the preflight, the full check, status and handoff) was reckoned at
  six to seven hours. *Alternative, the one the owner took in the third session:* go past twelve hours
  while the orchestrator's context holds, and build the three pieces here.
- **403, what the lint audit found, and what was done with it** (lint only: no verdict passes through the
  lint; taken on the overnight rule; the first item concerns what the owner accepted in question 400).
  Audit round L3 read the lint changes made after round A1. **(a) A hole in the type-keyed table of Commit
  8** (blocking; round A1 had judged that table "stands" and did not find it): in a file with two structure
  types that have array members, each per-type run stopped reading the trusted `program_start` at the
  first group it could not read, and the lint took a run's silence about the rows below as an explanation.
  So in such a file `ensures false` in place of a later `program_start` row linted clean, and Silicon then
  verified the file. The session's base lint refused such files whole. No test of the suite and no
  self-test case is a two-table file, so nothing was wrongly passed in practice; the auditor showed it on
  kept Viper of its earlier probes (1,841 of 2,417 `program_start` lines in 130 files). *Taken:* closed
  fail closed (a row a run did not read is never explained); a file with two global arrays of structures
  of two element types is refused again, as on the base. *Alternative:* revert the type-keyed table whole.
  **(b) One admission broke question 357's boundary by effect** (an element copy whose source is an element
  of a global array of structures, question 390's first shape): it made kept-flag-shaped rows clean that
  were refused before, on text the lowering does not emit. *Taken:* the admission is removed whole; the
  shape is again an accepted program whose Viper the lint refuses, listed. *Alternative:* the auditor's
  narrower rule, untested and unaudited. **(c) An older weakness, with a verdict flip shown:** several
  trusted clause sets are compared with their grouping parentheses dropped, so a clause regrouped from
  `(X && Y) ==> C` to `X && (Y ==> C)` lints clean, and with such a `program_start` row Silicon verifies a
  check that must fail. The lowering does not emit such text; the lint would not notice if a printer change
  made it. Tightened this session for the array allocations; @for `program_start`'s one-binder rows,
  `alloc_arr_struct_*`'s length facts, `alloc_struct_*` and `copy_arr_*`: tightened / still open, listed@.
  **(d) For the owner's eye, at guard and amount sites, older than this session and unchanged by it:** the
  row grammar admits a guard that holds no permission before a loop conjunct, a heap-free amount on a
  marked `assert` row, and a pair of permission rows that gives one field twice (round L3, finding 7).
- **404, a staging pin retired** (invariant 1, for the owner's eye; taken on the overnight rule).
  `tests/memory/negative/matrix_reject_slice4_staging.c` was the third session's pin for "three dimensions
  are rejected", with two rows left: a local `int c[2][3][4]` (L20) and a row parameter `int a[][2][3]`
  (L25). This session builds both forms, each with a positive and an error twin
  (`tests/memory/matrix_depth3.c`, `array_rows_param_depth3.c` and their twins), so both rows were lifted
  and the file, left with no row, was deleted, as the third session's six staging pins were at its Commit
  5. Audit round A3 noted that it found no line for this file among the plan's listed flips. *Alternative:*
  keep the file with comments in place of its rows.
- **405, what the type-keyed lint table cannot tell** (lint only: no verdict passes through the lint;
  listed on the overnight rule, nothing changed; it concerns what the owner accepted in question 400). The
  closing audit read showed the table's residue on a TRUSTED method. In a file that declares two structure
  types with array members (`struct Q { int n; int a[2]; }`, `struct R { int n; int a[5]; }`), the
  `program_start` rows of a zero-filled global `struct Q gq[2]` restated wholly with 5, the other type's
  count, lint clean; so do a declared function's `owns_range` rows over `struct Q` restated with 5. In a
  file with one such type each is refused, and a count neither type states is always refused. The cause:
  the emitted text holds no witness of the structure type of a global's group or of a pointer formal, so
  the lint can only ask that ONE declared type explain the whole group. Before this session the lint
  refused such two-type files whole. The lowering emits no such text; the lint would not notice if it did,
  and nothing else checks a trusted or bodiless method. *Recommended, for the planning:* the lowering names
  the type in the emitted text (a witness per global group and per pointer formal), and the lint ties each
  group to its own type; that also lets a file with two global arrays of two element types lint clean,
  which is refused today (fail closed). *Alternative:* revert the type-keyed table, with "one such
  structure type per test unit" as before.
- **406, a late lint admission that skipped a tie** (lint only; taken on the overnight rule; fail closed).
  The closing audit read found that the lint refused the Viper of a verifying program with a parameter
  whose matrix has one row (`int a[][1][3]`). The rule added for it (after that read) was itself read by a
  last short round (H5), which found it wider than stated: at a row count of 1 it added the count without
  the receiver-and-field tie that every other row count gets, so a permission row over that block could be
  stated twice and stay clean: an admission with an amount consequence, i.e. question 357's boundary.
  *Taken:* the auditor's own one-line change, which it had tested, made before the commit, with refusing
  twins on real text. *Alternative:* remove the one-row admission and list the shape as one the lint
  refuses.
