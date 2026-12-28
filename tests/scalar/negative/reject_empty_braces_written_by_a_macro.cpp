// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L16
// twin: tests/scalar/empty_braces_that_hide_no_type.cpp
// Pins: record 0084 C7 (v), the check behind the macro expansion: the braces, or the whole operand with its type, written by a macro. The front end takes `int` and picks `g(int)`, as claimed; g++ and clang++ take `long` and return 2
#include <cerastes.h>
#include <string>
#include <type_traits>

#define PAIR {}
#define WHOLE (std::conditional_t<(sizeof(std::string) == 24), int, long>{})

int g(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(long) CERASTES_ENSURES(r, r == 2) { return 2; }

int braces_from_a_macro() CERASTES_ENSURES(r, r == 1) { return g(std::conditional_t<(sizeof(std::string) == 24), int, long> PAIR); }  // <- 1
int operand_from_a_macro() CERASTES_ENSURES(r, r == 1) { return g(WHOLE); }  // <- 2
