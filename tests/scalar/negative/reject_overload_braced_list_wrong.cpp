// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L25
// expect: frontend-warning nonstd_braces @ L23
// mode: c++20
// twin: tests/scalar/overload_string_literal.cpp
// Pins: record 0084 C8, re-read B2 (B4): a braced list that builds a class, as an argument of an overloaded name, is refused: which overload a narrowing or a nested list excludes is what compilers disagree about. The first is the found program: verified as 1, clang 21 returns 4
// (g++ 16 returns 1). The others are refused with it: a list that narrows a variable (clang refuses the program, g++ warns) and a list that every compiler reads alike
#include <cerastes.h>
struct Point { int i; char c; };
struct Nested { Point p; int k; };
struct Pair { int x; int y; };
struct Shorts { short a; short b; };
struct Ints { int a; int b; };

int g(Nested, long) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(Pair, int) CERASTES_ENSURES(r, r == 4) { return 4; }
int n(Shorts, int) CERASTES_ENSURES(r, r == 1) { return 1; }
int n(Ints, long) CERASTES_ENSURES(r, r == 4) { return 4; }
int m(Pair) CERASTES_ENSURES(r, r == 1) { return 1; }
int m(int) CERASTES_ENSURES(r, r == 4) { return 4; }

int of_a_nested_list() CERASTES_ENSURES(r, r == 1) { return g({{{1}}}, 1); }  // <- 1
int of_a_narrowing_list(int x) CERASTES_ENSURES(r, r == 4) { return n({x, x}, 1); }  // <- 2
int of_a_list_that_all_read_alike() CERASTES_ENSURES(r, r == 1) { return m({1, 2}); }  // <- 3
