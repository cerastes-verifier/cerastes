// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L19
// twin: tests/scalar/empty_braces_of_a_plain_type.cpp
// Pins: record 0084 C7 (v): of `T{}` over a scalar type the front end keeps the type alone, so the braces are refused unless the text shows a type that every compiler reads alike. These stand behind names that the whole program cannot vouch for: the
// first two are the found programs (`std::string` has another size in libstdc++: the front end takes `int`, g++ `long`), and a `decltype` behind a name does not count
#include <cerastes.h>
#include <string>
#include <type_traits>

using Count = int;
using Deduced = decltype(0);

int pick(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pick(long) CERASTES_ENSURES(r, r == 2) { return 2; }

int of_an_evaluated_alias_template() CERASTES_ENSURES(r, r == 1) { return pick(std::conditional_t<(sizeof(std::string) == 24), int, long>{}); }  // <- 1
int of_a_decltype() CERASTES_ENSURES(r, r == 1) { decltype(std::conditional_t<(sizeof(std::string) == 24), int, long>{}) q = 0; return pick(q); }  // <- 2
int of_a_decltype_behind_the_name() CERASTES_ENSURES(r, r == 0) { return Deduced{}; }  // <- 3
