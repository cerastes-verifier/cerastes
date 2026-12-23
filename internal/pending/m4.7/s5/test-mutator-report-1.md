# test-mutator, M4.7 session 5, report 1 (parts A and B)

S = $W/build/m4.7/s5. [R] = read or run this session; [I] = inferred. Nothing under $W/tests/ was written.

## Outcome
- **A (merge tests), ready: 13 files** in S/merge-tests/memory/ (and negative/), the il-analyst's pair h included (common.h inlined, as fnptr_ext_static_cover_fact_leaf{,_wrong}.c). Every one gives its expected verdict on S/frozen/m1 in c23 and c++20 [R: S/test-mutator/m1-sil/].
  On base0, c23 [R: S/test-mutator/m-sil/]: fnptr_ext_static_cover_fact_wrong VERIFIES (the hole, in M4.7's form), the correct fnptr_ext_static_cover_fact fails its check, the two contract-type ones exit 3, the two block-clause ones report invalid-free.
  "With a block clause": on a handed-out static structure the form is refused by item 8 (B), so it is a rejected pin (..._block_handed_out.c) and a counter pair (verified / leak).
- **B (Part R), written, not run** (no Part R build): S/part-r-tests/ with INDEX.md. 315 files: 104 verified, 144 error, 67 rejected. 287 outside q749 (196 of them in core.txt: every rule once, and all of the advisor's (a) to (f); the other 91 are further twins and variants, land or drop as you like) and 28 in q749/ (commit 6b, with (g)). This is far over the "about 90" of the briefing: even core.txt is twice that; say if I should cut it.
  Every verified positive has an error twin, every error twin differs from its positive in code. Positives compile warning-free with gcc-16 and clang-21 (-Wall -Wextra -Werror); native errors only in the two files that are meant to be one (reject_write, reject_drop_const*). Front-end diagnostics only in rejected files, where they are the expectation or listed as frontend-warning [R: test-mutator/fewarn.py, native2.py; a few lines read on m1].
  The retired pins (R12, ten files to remove) are listed at the end of INDEX.md.

## Needs your decision
1. **A form that ends in an internal error on base0 and m1** [R: m-sil, m1-sil]: two handed-out `static int` locals beside one `int *` output of a declared-only function whose `ensures` states `*r == 7` -> exit 3 ("well-formedness of the contract of `get` ... insufficient permission to access res.v_int" and an unmapped call.failed). Fail closed, but no diagnostic (invariant 3). The program has no function pointer. Files: S/merge-tests-limit/ (2, written as verified / check: not for tests/ as they are). I take it for S16's "two cells" limit [I]; record 0076's "read right since Part X" holds for the atom's own facts, not for a user's clause on `*r`. I would refuse it with a diagnostic or route the clause; else a row in m8.md.
2. **Record item 10, "an atom that names a global or a member array" stays refused**, reads wider than the models: `cerastes_reads(gt)` over a static global array of enumerations verifies on base0 [R: test-mutator/analog/e_all.c], and tests/memory/global_array_calls.c uses `owns(g)`. fnptr_tab_global_owns, _global_external, _redecl_index rely on the whole-array atom for K too. If only range atoms are meant, reword; else those flip.
3. **The flip of fnptr_cell_reject_subscript is not the same program verified:** in the object-pointer model `pp + 1` and `pp++` on a parameter with no atom report `lifetime` and `null-dereference` on `pp` itself [R: analog/a_sub.c, base0], so fnptr_tab_fence_subscript gives those two functions `reads(*pp)`.

## Doubts (predictions to watch at the first run)
- An out-of-range index through a pointer PARAMETER (range atom, row parameter, `*(t + 3)`, `pp[1]` on one cell) is written as two errors at the line, `out-of-bounds` and `permission`; through an array by name, a member array or a local pointer into a known object as one [R: analog/c_idx.c, c_cidx.c, base0].
- Positives assume an element of K draws no `lifetime` row (object-pointer elements do).
- The C front end folds: the (a) refusal files over `ct[2]`, the past-end arithmetic and the folded contract are c23 only (C++ folds less; what C++ does with them I did not pin). `ct[3]`, `ct[4]`, `ct[-1]` give the front end's `subscript_out_of_range` in both modes [R, m1].
- Guessed tags: designator or call inside a quantifier's function (`unsupported_expression`; a call might be `call_in_annotation`); K parameter of a quantifier's function (`forall_function`); by-value structure in a function type's signature, static table handed out, VLA, `extern` table without initializer (`unsupported_declaration`); union, function-pointer result as a designator, const struct / `K **` / matrix tables, q749's refused positions (`unsupported_type`); two Ks in one redeclaration (`annotation_mismatch`); designator initializer, counted heap, folded contract (`unsupported_expression`); table under `old`, `owns`, a bodiless contract (`unsupported_annotation`); predicate (`predicate`).
- fnptr_tab_reject_static_handed_out (a static ARRAY returned as `&tab[0]`): whether that hand-out is seen depends on `implicit_cover` for array locals; if it verifies, read it as a finding, not as a wrong test.

## Forms left without a test
- `return table;`, `table == p`, `table` as a `pure` argument or under a quantifier (0075 item 11's list): each needs a `K *const *` spelled, refused by its type before 6b; pinned are `&table`, `old`, `owns`, bodiless, index expression, write. A measure that reads `table[i]`: none.
- A quantifier in a contract over a global or member table (refused in both models): none. A folded element of a local C++ `constexpr` table ("ordinary element or refused"): none. A static initializer that reads a folded element before the functions are numbered: none.

## Runs
Silicon through tools/memrun, one at a time: merge tests 12 on base0 and 30 on m1; about 12 analogue files on base0. No runner, no build, no process of mine left (a suite run on frozen/m1 seen at the end is another agent's).
