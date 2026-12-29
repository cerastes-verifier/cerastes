// expect: rejected cerastes-unsupported_expression @ L33
// expect: rejected cerastes-unsupported_expression @ L34
// expect: rejected cerastes-unsupported_expression @ L35
// expect: frontend-warning deprecated_string_conv @ L33
// expect: frontend-warning nonstd_braces @ L35
// mode: c++20
// twin: tests/scalar/overload_reach_of_one_function.cpp
// Pins: record 0084 C8, question 2038 (B): a function with C linkage has one entry however many namespaces declare it, so a call in the second namespace reaches it beside the second declaration there. A string literal, a zero that is not written `0`, and a
// braced list; each function claims the front end's choice, g++ and clang++ choose the C function, so only the refusal fails the test
#include <cerastes.h>

struct P { int i; char c; };
struct PP { P p; int k; };
struct PD { int x; int y; };

namespace First
{
extern "C" int s(bool) CERASTES_ENSURES(r, r == 4) { return 4; }
extern "C" int z(unsigned short, long) CERASTES_ENSURES(r, r == 2) { return 2; }
extern "C" int b(PD, int) CERASTES_ENSURES(r, r == 4) { return 4; }
}

namespace Second
{
extern "C" int s(bool);
extern "C" int z(unsigned short, long);
extern "C" int b(PD, int);

int s(char*) CERASTES_ENSURES(r, r == 1) { return 1; }
int z(int*, int) CERASTES_ENSURES(r, r == 1) { return 1; }
int b(PP, long) CERASTES_ENSURES(r, r == 1) { return 1; }

int of_a_string_literal() CERASTES_ENSURES(r, r == 1) { return s("ab"); }  // <- 1
int of_a_zero() CERASTES_ENSURES(r, r == 1) { return z(int{}, 1); }  // <- 2
int of_a_braced_list() CERASTES_ENSURES(r, r == 1) { return b({{{1}}}, 1); }  // <- 3
}
