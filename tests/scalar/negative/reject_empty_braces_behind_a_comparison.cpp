// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L29
// expect: rejected cerastes-unsupported_expression @ L30
// expect: rejected cerastes-unsupported_expression @ L31
// expect: rejected cerastes-unsupported_expression @ L32
// expect: rejected cerastes-unsupported_expression @ L33
// expect: frontend-warning deprecated_string_conv @ L33
// twin: tests/scalar/empty_braces_that_hide_no_type.cpp
// Pins: record 0084 C7 (v), a name is asked before its surroundings (re-read Z2, two roads verified wrongly): a comparison in front of the braces led the walk back from the name astray. `a[0] < typename ..` was taken for a lambda's template
// parameters, and in `.. < 5 && m > ::Y{}` the walk stepped over the `>` back to the first `<` and took what stood there for a declarator. Each function claims the value that the front end computes, `std::string` of libc++ and `int` for `Y`; with
// libstdc++ `std::string` has another size, `Y` is the other type, and g++ and clang++ return 2 (in the last function only clang++ does, which picks `hh(bool)`). Only the refusal fails the test
#include <cerastes.h>
#include <string>
#include <type_traits>

#define ZERO(...) __VA_ARGS__{}

int g(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(long) CERASTES_ENSURES(r, r == 2) { return 2; }
int id(int x) CERASTES_ENSURES(r, r == x) { return x; }
int two(bool, bool b) CERASTES_ENSURES(r, r == (b ? 1 : 2)) { return b ? 1 : 2; }
int hh(char* p);
char hh(bool p);
constexpr int a[1] = {25};

int behind_a_subscript_and_typename() CERASTES_ENSURES(r, r == 1) { return g((std::conditional_t<a[0] < typename std::make_signed<int>::type(sizeof(std::string)), long, int>{})); }  // <- 1
int behind_a_call() CERASTES_ENSURES(r, r == 1) { int m = 0; int x = 1; return id(x) < 5 && m > ::std::conditional_t<(sizeof(std::string) == 24), int, unsigned>{/**/} - 1 ? 1 : 2; }  // <- 2
int behind_sizeof() CERASTES_ENSURES(r, r == 1) { int m = 0; return (int)sizeof(int) < 5 && m > ::std::conditional_t<(sizeof(std::string) == 24), int, unsigned>{/**/} - 1 ? 1 : 2; }  // <- 3
int written_by_a_macro() CERASTES_ENSURES(r, r == 1) { int m = 0; int x = 1; return id(x) < 5 && m > ZERO(::std::conditional_t<(sizeof(std::string) == 24), int, unsigned>) - 1 ? 1 : 2; }  // <- 4
int with_a_digraph_pair() CERASTES_ENSURES(r, r == 1) { int m = 0; int x = 1; return id(x) < 5 && m > ::std::conditional_t<(sizeof(std::string) == 24), int, unsigned><%%> - 1 ? 1 : 2; }  // <- 5
int in_two_arguments() CERASTES_ENSURES(r, r == 1) { int m = 0; int x = 1; return two(id(x) < 5, m > ::std::conditional_t<(sizeof(std::string) == 24), int, unsigned>{/**/} - 1); }  // <- 6
int where_the_compilers_split() CERASTES_ENSURES(r, r == 1) { int m = 0; int x = 1; return id(x) < 5 && m > ::std::conditional_t<(sizeof(hh("ab")) == 4), int, unsigned>{/**/} - 1 ? 1 : 2; }  // <- 7
