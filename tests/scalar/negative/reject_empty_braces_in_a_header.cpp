// expect: rejected cerastes-unsupported_expression @ tests/scalar/headers/empty_braces_behind_parentheses.h:L9
// twin: tests/scalar/empty_braces_that_hide_no_type.cpp
// Pins: record 0084 C7 (v), every pair of braces of a verified file: one that stands in a header of the program is judged too
#include "../headers/empty_braces_behind_parentheses.h"

int of_a_header() CERASTES_ENSURES(r, r == 1) { return in_a_header(); }
