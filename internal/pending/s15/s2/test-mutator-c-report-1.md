# test-mutator-c, report 1: Part G2's tests are green on frozen g2a; all four pins flipped

## Outcome
[R] Final run (`test-mutator-c/run_all.sh`, log `run_all.log`): all `const_stat_*` of G1 and G2, `const_obj_local_ended*`, both doc pairs, 228 files: **677 passed, 0 failed**, both modes, native-ok clang 115 / GCC 115; no test file changed after it.
443 verifier runs, **none over 60 s**; slowest 49.8 s (`const_stat_struct_nested.c` c23); 3 jobs, all through `memrun`, frozen `$S/frozen/g2a`. `--check-headers` 14584 of 14584; `check_doc_examples.py` 0 problems.
`run_contracts.py --sweep` over the 28 new verified programs with a `main`: level 1 all 56 same; level 2: 18 same, 38 not built (`a value parameter used in a postcondition must be const`, so not comparisons). 0 stopped or different.

## Files (all in `$G/tests/` and `$G/doc/modules/ROOT/examples/`; `$W` untouched; `viper_mutate.py` unchanged)
- `tests/memory/const_stat_struct_*`: 27 positives; `negative/`: 93 (56 `error` twins, 37 `rejected`); 4 headers `headers/const_stat_struct_header*.h`.
- `const_stat_scalar_two_pointers_{loop,body,result}.c` with `_wrong.c` (Audit G1 should-fix 1), and the same for members of two structures (`const_stat_struct_two_pointers_{loop,result}`): all as expected on g2a.
- `doc/.../memory/const_struct.c` and `const_struct_error.c` (L20). Its message, for the page: `const_struct_error.c:20: error: permission: writes `m->scale` without owning it: the object it points to may have ended, or `m` may be one past the end of its object`
- `tests/README.md`: one clause in the `memory/` row for `const_stat_struct_*`.
- **Liveness:** `const_stat_struct_live_{1,2,3,4,10}` and `_false` (four `check(false)` each: holder, behind a loop, behind a lend, end of `main`), and `_blocks_false` (three blocks): every `check(false)` fails.
- Structure sizes: no structure lent whole has more than two leaves; the larger ones lend members.

## Flips (table T-F: `$S/t-f-g2.md`, Silicon, base and g2a, both modes)
[R] All four exactly `verified` in both modes: `reject_struct_global_const.c`, `reject_struct_static_const_local.c` (approved), `fnptr_cell_reject_const_struct_global.c` (1526), `fnptr_cell_reject_const_struct_local.c` (1527).
Applied: the four `negative/` files deleted (no `git rm`), program unchanged in `const_stat_struct_{global,local_name,fn_global,fn_local}.c`, each with a new `error` twin. No `twin:` line or script named them. The four `fnptr_kconst_reject_*` pins do not move.

## How the expectations were made (so nobody takes them as more than they are)
- Refusals: tag and line read from a no-Silicon front-end run of the same form before the file was written (their header says so). The header/`.h` ones and the leaf shapes likewise.
- First Silicon run: 37 of 373 results red. All were faults of my tests; each corrected, no category or line claim of the record turned out wrong:
  - a twin's wrong claim was also used by a later claim (9 twins): the later claim was taken out;
  - `blocks`: lending `&A` to a function that reads `A` by name is refused (`permission`, record 0075 item 11). Kept as a new twin `const_stat_struct_lend_and_hold.c` (measured, not predicted; its header says so);
  - a function type without a contract says nothing of a call's result (`leaves`, `table`): the table's types now carry contracts;
  - `pure`/predicate refusals: C warns on an internal object in an `inline` function: external linkage there; `nested`: `copy_of` says nothing of `d.arr[0]`.

## Found, not fixed (for you; every one fails closed)
1. [R] **C++: a namespace-scope `static_assert(P.x == 3)` over a member of a `const`/`constexpr` structure is refused** (`unsupported_expression`, "in a constant expression before its initializer is read"). The same in a function body is accepted, and a `const` array's element at namespace scope is accepted. Probe `test-mutator-c/probe/r/sa_ns.cpp`. A natural way to check a configuration structure. My `constexpr` test has it in a function. Not pinned: it looks like a gap for edg-backend, not a rule.
2. [R] **C: a function-pointer member of a `const` structure read by name as a value is refused**: `unop f = T.f;`, `f = T.f;`, `app(T.f)`, `int v = T.f == inc;` (`probe/r/fp_const.c`, `fp2.c`, `fp4.c`, `fp5.c`). C++ accepts all four; `p->f`, `T.f(1)` and `CERASTES_CHECK(T.f == inc)` work in C; a mutable structure's member works (`fp_mut.c`). The C front end folds the read to the function's address. A `const struct ops` table is one of the main consumers, so I would fix it or name it on the page. Not pinned.
3. [R] A leaf shape that stays refused (array of `bool`, enumerations, pointers, structures, a matrix, a compound literal, `extern const`) still prints `the type "... (a `const` struct global: const objects: S15, decision 0044 item 8)" is not supported`, which reads as if no `const` structure were.
4. [R] The doc error's message (above) does not say the object is `const` (record item 13 asks that where the root is a frozen local, not here): the page should not promise it.

## Mutation check (`viper_mutate.py`, default check rows, 60 must-fail tests, `--new-vs` G1's Viper)
[R] 684 mutants, 0 invalid; 163 groups, 103 unkilled, 80 of them new by shape, 23 old (`vmutate.log`, `vmutate-owed.md`, `vmutate.jsonl`). No further twin added; the new groups are:
- the give-back `assert`s of a leaf's value and flag (and an array leaf's two `forall` rows) at a `return`: every atom that takes a leaf's value or flag also takes the block's one liveness share, so the liveness row reports the same `permission` at the same line. That the liveness row has its own twins is `keep_live`, `keep_live_then_call`. [I] no annotation can take one without the other;
- the ordinary read and lend rows of the block (permission, flag, non-null, bounds, range, a lend's amount rows), true by construction, those of `lend_and_hold` included;
- scope-exit `exhale`s of local structure copies and temporaries: existing lowering that G2 does not change (all 172 `exhale-dropped` mutants survive, as in G1);
- overflow, precondition and invariant well-formedness obligations that the leaf values make true.
I did not repeat G1's group mutants (all rows of one position at once) for the structure's rows.

## Processes, counsel
Nothing of mine is running. counsel calls: none. Do not rerun `test-mutator-c/gen_g2.py` (files were edited after it).
