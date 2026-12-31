# il-analyst-W, S15 session 7, briefing 1: the three open points of Part W
SOURCE IS FINAL (cut w4 from W now). Files: src/vir/lower.cpp, src/viper/selftest_cases118.inc (selftest.cpp unchanged by me). W/build holds this source.
Binaries: `bin-pw` = W before my change, `bin-fix` = with it, in S/il-analyst-W/; probes in S/il-analyst-W/pts/, outputs out/<run>/.

## Point 1, g321 (array-only local): REPAIRED for the const and the plain form
- Cause (out/pw/g321_arrc_ok_c.vpr): line 109 the array place states `acc(lvloc(block_of(t__2)).lv, kl_..)`; line 123 the written atom states `acc(lvloc(block_of(v_c__1)).lv, aw_l0__0)` unguarded, with c == &a.
  `written_notauto_l` compared the atom's liveness only with `places`; a structure local with array members only has no place there: its `ArrayPlace` (live) carries the liveness. Held twice.
- Repair: `holds_struct` + `written_array_roots` (lower.cpp 34491-34522), used in `written_notauto_l` and `written_splits`: a cell-less written `owns` atom's liveness stands only where its block is not the
  block of a live `ArrayPlace` of a STRUCTURE local or parameter's copy whose type holds the atom's structure by value. About 47 added lines (over the "about 40").
  Arrays of structures (walking pointer, record 0078 item 10 last bullet) are left out on purpose: still exit 3, the record's text stays true.
- Viper changes only where: a loop clause `owns(*c)` over a structure with array members only AND a live array place of a structure local that holds that structure. Before: exit 3 where c names it;
  where c names another object, the Viper gains a true guard. Measured: 463 programs of tests/ and doc examples with a loop clause and `cerastes_owns(*` (Viper without prover, bin-pw vs bin-fix): no .vpr differs;
  self-test output: all old files byte-identical, only the 3 new cases.
- Runs (C; C++ copies of g321, r1, w1, w2, w3, w8 give the same outcomes):
  verified: g321 (pw exit 3, base/old `permission`), nc_g321 (base/old/pw exit 3), r1_const_array_only (c=&param copy, c=&o.in, c moving a->b; pw exit 3), r2_plain_array_only (base exit 3), nc_w321 (right: no const).
  fail: w1 store permission; w2 wrong check: check; w3 check(0): check; w4 callee keeps c: permission at back edge; w5 two atoms one object: permission; w8 store into const b after loop (pw exit 3): permission;
  w9 c dangling at entry: permission; w10 c -> body local at back edge: permission; w12 free(&local): invalid-free; w13 null then local: permission; w14 free in body (const and plain): permission. No wrong program verifies.
## Point 2, g803 (`c = cur()` in the body): OLDER, nothing built
- nc_g803 (no const) is exit 3 on base and old; g803 is `permission` on base and old (refused before the question), exit 3 on pw and fix, same row as nc_g803 (line 18).
  Lines for m8.md: "A loop with `cerastes_owns(*c)` whose body assigns `c` from a call that ensures `owns(*r)` (`c = cur();`) ends in the internal check (exit 3) on a right program: the atom's liveness `acc` is not
  preserved (`lvloc(block_of(c)).lv`), for every structure; older than S15 (ff9789120b without `const`)."
## Point 3 (written_checks skipped when a predicate loop has no by-reference cell): NOT REACHABLE
- A predicate loop accepts one atom only: `owns(*n)` of record 0076 item 23's pair, which IS a `by_ref.cells[].atom` (vir.cpp `predicate_loop_by_ref` sets cell.atom and pushes the cell together), so cells is non-empty.
  Shut three times: encode.cpp 54376 (`loop_atom_beside_instance`, `unsupported_statement`), check.cpp 16788-16827 (`place_atoms`), lower.cpp 35546 (internal error "a written site of its invariants").
  Test: tests/memory/negative/pred_loop_reject_carrier_invariant_atom.c. Probes pl2, pl3 (const struct local, atom beside an instance / with fold in the body): exit 2 on base, old, pw. That `*n` is a pointer: no const leaf either.
## Then
- Self-test: new `const_mem_written_bare`, `_bare_store`, `_bare_plain` (cases118). 6233 lowering + 2012 rejection cases, 0 problems; format.sh --check 191 conform.
- run_tests.py -j 2 on the 5 `const_mem_written_{array,bare}*.vpr`: 5 passed (bare cases verify as intended: verified/expected failure).
- Lint: the current scripts refuse Part W's Viper (known); a scratch copy with part-w/lint-w.diff is clean on the 3 bare, 2 array, g321, nc_g321, r1 files (8 files).
- Suggested for test-mutator, if wanted: a source pair from g321 / w1 (the self-test has the pair already).
- NOT run: the 94 const_mem_loop_owns_* runs (yours), run_tests.py over tests/, whole-tree regeneration, lint suites, mutation lane, run_contracts. counsel: no call.
