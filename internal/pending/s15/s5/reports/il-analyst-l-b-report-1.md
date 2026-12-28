# il-analyst-l-b report 1 (S15 session 5): Part M in the lowering, steps 0 to 5 (18:30Z)

**Outcome: Part M is in `src/vir/lower.cpp`; the self-test has 0 problems; no older Viper changes. Owed by others: the lint's Part M rules, and the map word.** Counsel calls: none.
Files (uncommitted over `76ce1aea34`) [R]: `src/vir/lower.cpp`, `src/viper/selftest_cases114.inc` (new, `git add -N` done), `src/viper/selftest.cpp` (include and call). No process left.
## Built [R] (the flag is `StructLeaf::is_const`, carried by Cell, ArrLeaf, ElemLeaf, ElemMat, RLeaf; nothing works it out again)
- `local_share` and `owns_share` are the two answers. freeze_rows, scope_exit, ap_perm and loop array places, program_start (cells, array leaves), atom, call rows and array parts, return rows and the output
  quotient, range places of `const` array parts, the "`s.id` is a `const` object" wording. A written loop atom keeps `write` (record, Limits).
- Distinctness fact: `amounts_fit`; a conjunct of the `requires` for pairs of two `requires` atoms, cells and array parts; `f__wf` takes none from such a pair of the `ensures`. No `const` leaf: no text.
- `internal` stops (`refuse_const_elements`): an array of structures with a `const` leaf that is not itself `const`, wherever it would get an amount. The 101 reader functions by group: `il-analyst-l-b/readers-groups.md`.
## Map (lint-owner-b must take or change it)
`cerastes:const-leaves <type>=<path>:<suffix>[,..]` before the other words on the head line of `alloc_<type>` and of each method whose witness names the type (row-shapes.md, "map").
## Proof [R]
- cerastes-vir-selftest: 0 problems, 5993 lowering and 1934 rejection cases. Against `$S/base/st`: 11894 files identical, 0 differ, 0 gone; new files are `const_mem_*` and Part P's `const_ptr_init_*`.
- regen_vpr over 615 of the `struct_*`/`const_*`/`fnptr_*` tests: 2330 files identical to `$S/base/vpr`, 0 differ, 0 missing (the encoder was work in progress).
- Silicon, 22 `const_mem_*` texts: all as their `expect:` lines (each verifying case verifies, each twin fails at its one row). 19 `const_mem_rej_*`, one per rule of `v-cases.md`.
## Against the hand texts
Same shapes as a_ok, b_ok, d_all, d_nested, e_ok. Return rows are `>= write / 2` (hand b had `==`); no `fz_carr_item` (arrays of structures are refused).
## Limits found (fail closed; for the record or the page)
1. [R] A `const` ARRAY member's values are lost over a loop that writes any cell of its element type (`s.n = i` for `int`): an array place keeps values only where `!reach`, as for every array member today.
   A written invariant states them. A scalar `const` member keeps its value.
2. [I, lower.cpp "if (!pl.reach)"] A loop that lends a local whole (`bump(&s)`) to a callee whose `ensures` does not restate `p->id` fails at the loop's own value row (`0 < kv < write ==> same`), even if
   `s.id` is never read. Not tried; no case pins it.
## Not run
- The lint passes on no `const_mem_*` freeze yet [R: `scripts/lint_viper.py` reports the members-only freeze, the array exits and `program_start`'s half]: lint-owner-b's Part M rules are not in `scripts/`.
- The full suite; `fnptr_call_`/`fnptr_ext_` carriers of the fact have no case [I: the same `atom`, Method mode]; no case for `reads` beside `owns` over a `const` type (hand text (i) has it).
