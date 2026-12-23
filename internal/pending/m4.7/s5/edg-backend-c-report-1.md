# edg-backend-c report 1 (M4.7 s5, Commit 6b, question 749: `K *const *`)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7, S = W/build/m4.7/s5, D = S/edg-backend-c. [R] = read or run this session, [I] = inferred.

## Outcome
Built in S/q749-wt, not in W. `K *const *` is read for a function's parameter (body or declared only, a quantifier's `pure` function) and for a local whose address is not
taken; a `const` table is lent to a read range and to a pointer local. Patch: D/q749.diff (441 lines; `git -C W apply --check` passed [R]). It contains a new file,
`src/viper/selftest_cases84.inc`: run `git -C W add -N` on it after applying. Files: encode.cpp, check.cpp, selftest.cpp, selftest_cases83.inc (two rejection cases removed:
they pinned "never lent"), selftest_cases84.inc (7 lowering cases, 1 rejection), internal/encoding.md. [R]

## The change [R]
- `fn_type_of(.., const_cells)`: `const` on the pointer to the function one level down only. `fn_signature_type` passes it for a parameter (never a result),
  `fn_local_type` when `!v->address_taken`. Every other caller keeps the old refusal and text.
- `fn_pointer_conversion`: a generated conversion that adds `const` to the immediate pointee is read in code and refused in a contract; one that drops it has its own text.
  `peel_fn_casts` now peels only casts that keep every cell's qualifiers (`same_cell_quals`).
- `check.cpp` `ro_walk`: `ro_fn_table` removed (the one line for 6b). `vir.cpp`, `lower.cpp`: nothing.

## Sites
| site | accepts | refuses (tag) |
|---|---|---|
| parameter, `kref *`, `fn_t *const *`, `K *const t[]`, `*const p` | yes | `K *const **`, rows `K *const t[][2]` (`unsupported_type`) |
| local (incl. `auto`) | address not taken | address taken, `static` local, global, member, element, result |
| quantifier `pure` parameter | `K *const *` | `K **` parameter given a `K *const *` (`forall_argument_mismatch`); `check(f(t))` of such an `f` (`pure_function`) |
| function type's parameter | | `unsupported_type` |
| `K *const *` to `K **`: argument, initializer, assignment, `?:`, struct and array initializer, global | | front end errors 167/144/513 (argument, initializer, assignment in C and C++; `?:`, struct, array, global probed in C only) |
| the same by `return` in C | | front end warns only; `unsupported_expression` |
| explicit cast, `void *`, `free`, `memcpy`, `memset`, store, `malloc` view | | cast and view refused; the rest front end errors or existing texts |
| `owns`, `owning`, `must_init` | | `unsupported_annotation` (existing `const` texts) |
| K1 against K2 through `const` | | initializer, assignment, argument, `?:`, `==` (`unsupported_expression`); redeclarations (`annotation_mismatch`) |
| `const` table as argument or local's value | lent | callee that reads it and receives it (`permission`); owning callee (check.cpp) |

## Proof [R]
- Self-test: 5119 lowering, 1529 rejection, 0 problems; every file of p1's binary byte-identical (only the 7 new `fnptr_kc_*` are added); those 7 pass Silicon and W's lint.
- `fnptr_*`, `const_array_*`: 1249 Viper/map entries identical to p1's binary; 244 rejected tests (455 runs): only the pin differs.
- q749 tests (copies in D/q749, `// twin:` lines blanked because they name the landed paths; S/part-r-tests not edited): 83 runs pass, 3 fail (below). Own probes
  D/probe3 (adding `const` at each site, two wrong-value twins, the lend conflict): 16/16. Viper of both sets: 44 files clean under W's lint.
- Format: encode.cpp and my new file are clean. `format.sh --check` still names selftest_cases83.inc and check.cpp, in hunks that are not mine and that it names in W
  too: run `scripts/format.sh` before the commit.

## Predictions that are wrong
1. `fnptr_kconst_callee_holds` [c23] verifies. C folds `table[0] != NULL` to the constant 1 (the kept Viper reads no `table` cell), so the callee holds nothing; C++ gives the
   predicted `permission`. Fix: read `table[i] != NULL` with an `int i`, which gives `permission` in both modes (D/probe3/fold.c).
2. `fnptr_kconst_reject_member`: the line is right, the tag is `cerastes-unsupported_declaration` (the struct member reader's existing text), both modes.

## The pin
`tests/memory/negative/fnptr_cell_reject_pointer_to_const_cell.c` (not mine to edit): L16 is now accepted; drop `// expect: rejected cerastes-unsupported_type @ L16`
and keep `@ L23` (refused at `p`: a `const` local whose address is taken). Its header and the comment's "as a parameter" need rewording. Its twin line stays.

## For you, none blocking
1. A quantifier's `pure K *const *` parameter takes a `K **` argument, as `int *const *` takes `int **` (`forall_argument_type_ok`, first level); ordinary contract
   conversions refuse the addition. The record's "a contract neither adds nor drops" reads wider than that. Recommendation: keep, and say "drops" for the quantifier.
2. An explicit `(K *const *)pp` is refused (record: every cast of a `K **`); integers accept `(const int *)p`. Fail closed.
3. For the Part R audit: on p1, `return pp;` of a `K **const *` as `K ***` (C, warning only) was accepted, because `peel_fn_casts` read through the cast. It is
   refused now. I saw no way to write a `const` object with it [I]. `K **const *` itself (a pointer to a `const` `K **` cell) was and is accepted as a parameter,
   although "Not built" sends a `const` array of `K **` to S15 [R: D/probe/kk.c]; I did not change it.
4. For the page: in C, `table[0] != NULL` in code is a constant and reads no table.

## Not run
`check.sh`, the whole test suite, `test_lint_viper.py`, the documentation examples. No process of mine is left.
