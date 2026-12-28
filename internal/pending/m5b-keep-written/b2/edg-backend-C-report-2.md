# edg-backend-C, report 2: part 2, record 0084 C4 with question 2019 (b)

Built: `S/drafts/c4.diff` (on top of c7.diff), binaries `S/frozen/dev5`. In C++ a `sizeof` operand inside a bound is accepted when C7 accepts it,
nothing names the C++ library at any depth (nested `sizeof` too), and no lambda, statement expression, allocation, run-time size or effect but a
direct call of a program file's function stands in it (`bound_sizeof_operand`); the effect check of record 0020 lets such a call pass while a bound
is read. `bound_form` lost its `operand` mode (dead with this).

Evidence: P1's commit3 drafts give their lines but three: `reject_array_bound_call_argument_effect_wrong`, `..._call_pointer_wrong`,
`..._operand_side_effect_wrong` expect `side_effect_not_evaluated` and get `unsupported_expression` ("an expression of kind enk_sizeof is not
supported"): a bound that names a local takes another path, which C7 alone answers the same way. All three are refused; their expect lines (new
tests) should say `unsupported_expression`. The 1230 verified tests: nothing newly refused on dev5.

Limit (older, unchanged): a `sizeof` in a bound that names a local or a parameter is still refused by that path, though C4 would accept it.
