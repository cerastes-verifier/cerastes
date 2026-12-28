// expect: rejected cerastes-unsupported_expression @ L16
// verify-options: -DPAIR={}
// twin: tests/scalar/empty_braces_that_hide_no_type.cpp
// Pins: record 0084 C7 (v), the check behind the macro expansion: the braces written by a macro of the command line, whose text stands in no file
#include <cerastes.h>
#include <string>
#include <type_traits>

#ifndef PAIR
#define PAIR {}
#endif

int g(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(long) CERASTES_ENSURES(r, r == 2) { return 2; }

int braces_from_the_command_line() CERASTES_ENSURES(r, r == 1) { return g(std::conditional_t<(sizeof(std::string) == 24), int, long> PAIR); }  // <- 1
