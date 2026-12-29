// expect: rejected cerastes-unsupported_expression @ L15
// twin: tests/scalar/empty_braces_of_a_structure_alias.cpp
// Pins: record 0084 C7 (v): an alias that ends in a class through a template argument is no evidence of the class. The front end takes `First` and picks the overload that returns 1, as claimed; with libstdc++ g++ and clang++ take `Second` and return 2
#include <cerastes.h>
#include <string>
#include <type_traits>

struct First { int a; };
struct Second { int b; };
using Chosen = std::conditional_t<(sizeof(std::string) == 24), First, Second>;

int c(First) CERASTES_ENSURES(r, r == 1) { return 1; }
int c(Second) CERASTES_ENSURES(r, r == 2) { return 2; }

int of_a_computed_structure() CERASTES_ENSURES(r, r == 1) { return c(Chosen{}); }  // <- 1
