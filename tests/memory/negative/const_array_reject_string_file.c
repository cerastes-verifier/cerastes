// expect: rejected cerastes-unsupported_declaration @ L9
// expect: frontend-warning declared_but_not_referenced @ L9
// mode: c23, c++20
// twin: tests/memory/const_array_global_string_macro.c
// Pins: a const char array initialized from __FILE__ (a fact of cerastes's own run, not of the program): refused with Part A's text, as for a mutable array
// Pre-registered from record 0075 item 11 (b), item 2 (Part C2), before any run: rejected cerastes-unsupported_declaration at the declaration
#include <cerastes.h>
#include <stddef.h>
static const char F[] = __FILE__;  // <- here
