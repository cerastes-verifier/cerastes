# il-analyst-l-c report 1 (S15 session 5), 19:15Z: a loop that lends a `const` member
**Outcome: fixed.** `lower.cpp` final, built, formatted (sha256 7e059cf5..; in FIX-READY). `selftest_cases114.inc` +20 cases. Counsel calls: none. No process left.
## Rule built [R] (`LoopWrites::unsaid`, `unsaid_const_fields`, `says_kept`, `reads_leaf`)
- By field: the `const` leaves of every struct `owns` atom of a callee's `requires`, for every `Call` in the loop (direct, dispatcher, lemma, nested loop).
- Not counted: a scalar leaf of which an unguarded `ensures` conjunct says `L == cerastes_old(L)`, `L` = member steps over a formal or global (no load). Anything else counts.
- Then no VALUE row for: cell, global and `owns` parameter places of a `const` leaf; heap places (also scalar pointees); written atoms; heap `const` array parts; the back-edge user row.
- Kept: a parameter cell held by `reads` alone; every flag and range row (`owns` states both); array and range places as before (a lend already sets their `reach`).
- `program_start` text ends "(a `const` member at the const share, write / 2: record 0078 item 10)" only with such a mutable global (tell lint-owner-c).
## Limit, for record 0078 "Limits" and the page (fail closed) [R]
- Without the restated clause the value is lost for EVERY `const` leaf of that field, other objects too (as mutable members are today); an invariant states it (probes p/other_obj_{unsaid,stated}.c).
## Proof [R]
- Self-test 0 problems (6013 + 1934); base/st 11894 and c7/st 11942 files identical, 0 differ. Silicon 20/20 new cases at their expected rows. Lint: the 42 `const_mem_*` clean.
- regen_vpr, 1583 `struct_*`/`const_*` tests, 2459 files, 0 missing: 4278 .vpr/.map identical to base/vpr, 0 differ, 640 new (run before the text edit, which changed only 5 new self-test globals).
- C probes (il-analyst-l-c/p): every wrong claim fails (`check(s.id == 1)` behind the loop; the invariant `s.id == 1` is not preserved). Earlier m1: "cerastes bug" on param, nested, global, written, reads.
- Audit M p21, p21b-f (il-analyst-l-c/am): each error at its /*X*/ line only; `l_local_keep` still knows `a.id == 1`.
## Not run
- `run_tests.py`; no tests/ files written; no probe of the heap-pointer place or heap array-part drop (dropping a row is only weaker).
