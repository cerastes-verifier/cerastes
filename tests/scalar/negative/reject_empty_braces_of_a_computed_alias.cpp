// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L30
// twin: tests/scalar/empty_braces_that_hide_no_type.cpp
// Pins: record 0084 C7 (v): an alias whose target is computed, behind parentheses: an alias template that yields an enumeration or a pointer (the front end takes the first of each pair and picks the overload that returns 1; g++ and clang++ return 2),
// and a plain name of a computed type, which every compiler reads alike and which is refused all the same, since the name is no evidence; so is `decltype(n){}`. Refused though right too, the price of points (2) of the record: a plain alias whose name a computed alias
// elsewhere in the program has, because a name is asked, not what lookup finds at the place
#include <cerastes.h>
#include <string>
#include <type_traits>

enum First { A1 };
enum Second { A2 };
using Deduced = decltype(0);
using Nil = void;

int c(First) CERASTES_ENSURES(r, r == 1) { return 1; }
int c(Second) CERASTES_ENSURES(r, r == 2) { return 2; }
int p(int*) CERASTES_ENSURES(r, r == 1) { return 1; }
int p(long*) CERASTES_ENSURES(r, r == 2) { return 2; }

int of_an_enumeration() CERASTES_ENSURES(r, r == 1) { return c((std::conditional_t<(sizeof(std::string) == 24), First, Second>{})); }  // <- 1
int of_a_pointer() CERASTES_ENSURES(r, r == 1) { return p((std::conditional_t<(sizeof(std::string) == 24), int*, long*>{})); }  // <- 2
int of_a_plain_name() CERASTES_ENSURES(r, r == 0) { return (Deduced{}); }  // <- 3
int of_a_builtin_in_front() CERASTES_ENSURES(r, r == 0) { int n = 0; return (decltype(n){}) + n; }  // <- 4

// every compiler reads `void` here; the computed `Nil` is another function's
auto behind_a_trailing_alias() -> Nil {}  // <- 5
int of_a_computed_alias_of_the_same_name() CERASTES_ENSURES(r, r == 0) { using Nil = decltype(0); Nil n = 0; return n; }
