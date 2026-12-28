// expect: rejected cerastes-unsupported_expression @ L31
// expect: rejected cerastes-unsupported_expression @ L32
// expect: rejected cerastes-unsupported_expression @ L33
// expect: frontend-warning deprecated_string_conv @ L31
// expect: frontend-warning nonstd_braces @ L33
// mode: c++20
// twin: tests/scalar/overload_reach_of_one_function.cpp
// Pins: record 0084 C8, question 2038 (B): an argument that names a function with more than one declaration leaves the reach unknown, because argument-dependent lookup takes the namespaces of every one of them. A string literal, a zero that is not written
// `0` (under `&`), and a braced list; each function claims the front end's choice (the global function), g++ and clang++ choose the one in `Tags`, so only the refusal fails the test
#include <cerastes.h>

struct P { int i; char c; };
struct PP { P p; int k; };
struct PD { int x; int y; };

namespace Tags
{
struct Tag { int v; };
int s(void (*)(int), bool) CERASTES_ENSURES(r, r == 4) { return 4; }
int z(void (*)(int), unsigned short, long) CERASTES_ENSURES(r, r == 2) { return 2; }
int b(void (*)(int), PD, int) CERASTES_ENSURES(r, r == 4) { return 4; }
}

void h(int) {}
void h(Tags::Tag) {}

int s(void (*)(int), char*) CERASTES_ENSURES(r, r == 1) { return 1; }
int z(void (*)(int), int*, int) CERASTES_ENSURES(r, r == 1) { return 1; }
int b(void (*)(int), PP, long) CERASTES_ENSURES(r, r == 1) { return 1; }

int of_a_string_literal() CERASTES_ENSURES(r, r == 1) { return s(h, "ab"); }  // <- 1
int of_a_zero() CERASTES_ENSURES(r, r == 1) { return z(&h, int{}, 1); }  // <- 2
int of_a_braced_list() CERASTES_ENSURES(r, r == 1) { return b(h, {{{1}}}, 1); }  // <- 3
