# The leading-attribute table (question 1010): old pin (S16 build) against the new pin `76cfd06573`

## Summary

- 166 programs (18 attribute variants, C23 and C++20 counted apart), each on both builds.
- Accepted by both builds: 34; of those, the walk listing differs in 0.
- Accepted by the S16 build and refused by the new one: 6 (decreases with-after, ensures with-after, requires with-after).
- Refused by the S16 build and accepted by the new one: 0.
- Rows of the table below whose output differs: 6.

Program in every row (no includes), `X` the attribute, `f` declared as the row says on line 1 (empty line when not declared before):

    int f(int) [[cerastes::X]];                      // "with it, behind"; "with it, in front": [[cerastes::X]] int f(int);
    [[cerastes::X]] int f(int), g(int);              // line 2

`scripts/cerastes-fe.sh --c23|--c++20 --display_error_number --cerastes_walk`. `#c-` is `#cerastes-`. "walk g" is the attribute list of `g`;
"same output" compares exit status, the whole walk listing and the whole stderr of the two builds. C23 and C++20 are one row when both
give the same cells (the rows say which).

| X | f before | mode | S16 build | new build | walk g: S16 / new | same output |
|---|---|---|---|---|---|---|
| `requires` | with it, behind the parameters | both | accepted | L2 error #c-contract_not_after_parameters | - / requires | **NO** |
| `requires` | with it, in front | both | L1 error #c-contract_not_after_parameters | L1 error #c-contract_not_after_parameters; L2 error #c-contract_not_after_parameters | - / requires | **NO** |
| `requires` | with another argument, behind | both | L2 error #3607 | L2 error #3607 | - / - | yes |
| `requires` | without it | both | L2 error #c-contract_not_after_parameters | L2 error #c-contract_not_after_parameters | requires / requires | yes |
| `requires` | not declared before | both | L2 error #c-contract_not_after_parameters | L2 error #c-contract_not_after_parameters | requires / requires | yes |
| `ensures` | with it, behind the parameters | both | accepted | L2 error #c-contract_not_after_parameters | - / ensures | **NO** |
| `ensures` | with it, in front | both | L1 error #c-contract_not_after_parameters | L1 error #c-contract_not_after_parameters; L2 error #c-contract_not_after_parameters | - / ensures | **NO** |
| `ensures` | with another argument, behind | both | L2 error #3607 | L2 error #3607 | - / - | yes |
| `ensures` | without it | both | L2 error #c-contract_not_after_parameters | L2 error #c-contract_not_after_parameters | ensures / ensures | yes |
| `ensures` | not declared before | both | L2 error #c-contract_not_after_parameters | L2 error #c-contract_not_after_parameters | ensures / ensures | yes |
| `ensures(r,..)` | with it, behind the parameters | both | L2 error #3610 | L2 error #3610 | - / - | yes |
| `ensures(r,..)` | with it, in front | both | L1 error #3610; L2 error #3610 | L1 error #3610; L2 error #3610 | - / - | yes |
| `ensures(r,..)` | with another argument, behind | both | L2 error #3610 | L2 error #3610 | - / - | yes |
| `ensures(r,..)` | without it | both | L2 error #3610 | L2 error #3610 | - / - | yes |
| `ensures(r,..)` | not declared before | both | L2 error #3610 | L2 error #3610 | - / - | yes |
| `invariant` | with it, behind the parameters | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `invariant` | with it, in front | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `invariant` | with another argument, behind | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `invariant` | without it | both | L2 error #1835 | L2 error #1835 | - / - | yes |
| `invariant` | not declared before | both | L2 error #1835 | L2 error #1835 | - / - | yes |
| `decreases` | with it, behind the parameters | both | accepted | L2 error #c-contract_not_after_parameters | - / decreases | **NO** |
| `decreases` | with it, in front | both | L1 error #c-contract_not_after_parameters | L1 error #c-contract_not_after_parameters; L2 error #c-contract_not_after_parameters | - / decreases | **NO** |
| `decreases` | with another argument, behind | both | L2 error #3607 | L2 error #3607 | - / - | yes |
| `decreases` | without it | both | L2 error #c-contract_not_after_parameters | L2 error #c-contract_not_after_parameters | decreases / decreases | yes |
| `decreases` | not declared before | both | L2 error #c-contract_not_after_parameters | L2 error #c-contract_not_after_parameters | decreases / decreases | yes |
| `check` | with it, behind the parameters | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `check` | with it, in front | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `check` | with another argument, behind | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `check` | without it | both | L2 error #1835 | L2 error #1835 | - / - | yes |
| `check` | not declared before | both | L2 error #1835 | L2 error #1835 | - / - | yes |
| `fold` | with it, behind the parameters | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `fold` | with it, in front | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `fold` | with another argument, behind | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `fold` | without it | both | L2 error #1835 | L2 error #1835 | - / - | yes |
| `fold` | not declared before | both | L2 error #1835 | L2 error #1835 | - / - | yes |
| `unfold` | with it, behind the parameters | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `unfold` | with it, in front | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `unfold` | with another argument, behind | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `unfold` | without it | both | L2 error #1835 | L2 error #1835 | - / - | yes |
| `unfold` | not declared before | both | L2 error #1835 | L2 error #1835 | - / - | yes |
| `owning` | with it, behind the parameters | both | accepted | accepted | owning / owning | yes |
| `owning` | with it, in front | both | accepted | accepted | owning / owning | yes |
| `owning` | without it | both | accepted | accepted | owning / owning | yes |
| `owning` | not declared before | both | accepted | accepted | owning / owning | yes |
| `owning(n)` | with it, behind the parameters | both | accepted | accepted | owning / owning | yes |
| `owning(n)` | with it, in front | both | accepted | accepted | owning / owning | yes |
| `owning(n)` | with another argument, behind | both | accepted | accepted | owning / owning | yes |
| `owning(n)` | without it | both | accepted | accepted | owning / owning | yes |
| `owning(n)` | not declared before | both | accepted | accepted | owning / owning | yes |
| `uninit` | with it, behind the parameters | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `uninit` | with it, in front | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `uninit` | without it | both | L2 error #1835 | L2 error #1835 | - / - | yes |
| `uninit` | not declared before | both | L2 error #1835 | L2 error #1835 | - / - | yes |
| `ref_to_uninit` | with it, behind the parameters | both | accepted | accepted | ref_to_uninit / ref_to_uninit | yes |
| `ref_to_uninit` | with it, in front | both | accepted | accepted | ref_to_uninit / ref_to_uninit | yes |
| `ref_to_uninit` | without it | both | accepted | accepted | ref_to_uninit / ref_to_uninit | yes |
| `ref_to_uninit` | not declared before | both | accepted | accepted | ref_to_uninit / ref_to_uninit | yes |
| `must_init` | with it, behind the parameters | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `must_init` | with it, in front | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `must_init` | without it | both | L2 error #1835 | L2 error #1835 | - / - | yes |
| `must_init` | not declared before | both | L2 error #1835 | L2 error #1835 | - / - | yes |
| `not_invalidating` | with it, behind the parameters | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `not_invalidating` | with it, in front | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `not_invalidating` | without it | both | L2 error #1835 | L2 error #1835 | - / - | yes |
| `not_invalidating` | not declared before | both | L2 error #1835 | L2 error #1835 | - / - | yes |
| `predicate` | with it, behind the parameters | both | L1 error #c-predicate_not_bool; L2 error #c-predicate_not_bool | L1 error #c-predicate_not_bool; L2 error #c-predicate_not_bool | predicate / predicate | yes |
| `predicate` | with it, in front | both | L1 error #c-predicate_not_bool; L2 error #c-predicate_not_bool | L1 error #c-predicate_not_bool; L2 error #c-predicate_not_bool | predicate / predicate | yes |
| `predicate` | without it | both | L2 error #c-predicate_not_bool x2 | L2 error #c-predicate_not_bool x2 | predicate / predicate | yes |
| `predicate` | not declared before | both | L2 error #c-predicate_not_bool x2 | L2 error #c-predicate_not_bool x2 | predicate / predicate | yes |
| `pure` | with it, behind the parameters | both | accepted | accepted | pure / pure | yes |
| `pure` | with it, in front | both | accepted | accepted | pure / pure | yes |
| `pure` | without it | both | accepted | accepted | pure / pure | yes |
| `pure` | not declared before | both | accepted | accepted | pure / pure | yes |
| `ghost(decl)` | with it, behind the parameters | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `ghost(decl)` | with it, in front | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `ghost(decl)` | with another argument, behind | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `ghost(decl)` | without it | both | L2 error #1835 | L2 error #1835 | - / - | yes |
| `ghost(decl)` | not declared before | both | L2 error #1835 | L2 error #1835 | - / - | yes |
| `ghost(expr)` | with it, behind the parameters | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `ghost(expr)` | with it, in front | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `ghost(expr)` | with another argument, behind | both | L1 error #1835; L2 error #1835 | L1 error #1835; L2 error #1835 | - / - | yes |
| `ghost(expr)` | without it | both | L2 error #1835 | L2 error #1835 | - / - | yes |
| `ghost(expr)` | not declared before | both | L2 error #1835 | L2 error #1835 | - / - | yes |
