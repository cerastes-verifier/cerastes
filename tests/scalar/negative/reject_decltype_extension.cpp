// expect: rejected cerastes-unsupported_expression @ L16
// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L20
// expect: frontend-warning set_but_not_used @ L18
// expect: frontend-warning set_but_not_used @ L19
// expect: frontend-warning set_but_not_used @ L20
// twin: tests/scalar/sizeof_operand_types.cpp
// Pins: record 0084 C7, question 2026: `__extension__` under `decltype`, in the initializer of a `decltype(auto)` or in the `return` of a function that deduces its type so, is refused: for g++ and clang++ `__extension__ x` is no name, so that the deduced type is a
// reference, while the front end drops the word. Each program verified with the old value of its object (1); the binaries of clang 21 return 5 in all four, those of g++ 16 in the first and the third (1 in the other two, where
// it keeps a value). Each claim is the front end's own, so only the refusal fails the test
#include <cerastes.h>

struct S { int m; };

decltype(auto) a_returned_member(S s) { return __extension__ s.m; }  // <- here

int of_a_name() CERASTES_ENSURES(r, r == 1) { int x = 1; decltype(__extension__ x) y = x; y = 5; return x; }  // <- here
int of_a_deduced_type() CERASTES_ENSURES(r, r == 1) { int x = 1; decltype(auto) y = __extension__ x; y = 5; return x; }  // <- here
int of_a_member() CERASTES_ENSURES(r, r == 1) { S s = {1}; decltype(__extension__ s.m) y = s.m; y = 5; return s.m; }  // <- here
int of_a_returned_type() CERASTES_ENSURES(r, r == 1) { S s = {1}; [[maybe_unused]] decltype(a_returned_member(s)) y = s.m; y = 5; return s.m; }
