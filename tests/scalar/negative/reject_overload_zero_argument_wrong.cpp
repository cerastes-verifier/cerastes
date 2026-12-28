// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L16
// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L19
// mode: c++20
// twin: tests/scalar/overload_zero_argument.cpp
// Pins: question 2038 (B): compilers disagree whether `int{}`, `int{0}`, `long(0)`, `long{}` or `(long)0` is a null pointer constant, so a call of an overloaded function with such a zero as an argument can call another function than the one verified; refused
// at the call. Each claim is the front end's own, so only the refusal fails the test
#include <cerastes.h>

int g(int*, int) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(unsigned short, long) CERASTES_ENSURES(r, r == 4) { return 4; }

int of_int_braces() CERASTES_ENSURES(r, r == 1) { return g(int{}, 1); }  // <- here
int of_long_braces() CERASTES_ENSURES(r, r == 1) { return g(long{}, 1); }  // <- here
int of_a_cast_of_zero() CERASTES_ENSURES(r, r == 4) { return g((long)0, 1); }  // <- here
int of_int_braced_zero() CERASTES_ENSURES(r, r == 4) { return g(int{0}, 1); }  // <- here
int of_a_functional_cast() CERASTES_ENSURES(r, r == 4) { return g(long(0), 1); }  // <- here
