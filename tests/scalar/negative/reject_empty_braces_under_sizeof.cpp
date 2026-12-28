// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L17
// expect: frontend-warning set_but_not_used @ L15
// twin: tests/scalar/empty_braces_that_hide_no_type.cpp
// Pins: record 0084 C7 (v): empty braces under `sizeof` and `__typeof__`, where nothing unusual is written, in a value, an array's size, an enumerator and a declared type. The front end takes `int` (size 4), as claimed; g++ and clang++ take `long` (8)
#include <cerastes.h>
#include <string>
#include <type_traits>

enum Sized { FOUR_OR_EIGHT = sizeof(std::conditional_t<(sizeof(std::string) == 24), int, long>{}) };  // <- 1

int in_a_value() CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::conditional_t<(sizeof(std::string) == 24), int, long>{}); }  // <- 2
int in_the_size_of_an_array() CERASTES_ENSURES(r, r == 4) { char b[sizeof(std::conditional_t<(sizeof(std::string) == 24), int, long>{})] = {}; return (int)sizeof(b); }  // <- 3
int in_an_enumerator() CERASTES_ENSURES(r, r == 4) { return FOUR_OR_EIGHT; }
int under_typeof() CERASTES_ENSURES(r, r == 4) { __typeof__((std::conditional_t<(sizeof(std::string) == 24), int, long>{})) x = 1; return (int)sizeof(x) * (int)x; }  // <- 4
