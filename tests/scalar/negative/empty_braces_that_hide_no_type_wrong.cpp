// expect: error postcondition @ L17
// expect: error postcondition @ L18
// expect: error postcondition @ L19
// expect: error postcondition @ L20
// expect: error postcondition @ L21
// expect: error check @ L22
// twin: tests/scalar/empty_braces_that_hide_no_type.cpp
// Pins: record 0084 C7 (v), the must-fail side of empty_braces_that_hide_no_type.cpp: the accepted forms keep their values, so another claim is reported and nothing is refused
#include <cerastes.h>
#include <string>
#include <vector>

using Count = int;

int pick(int) CERASTES_ENSURES(r, r == 1) { return 1; }

int of_a_declarator() CERASTES_ENSURES(r, r == 1) { Count n{}; return n; }  // <- 1
int of_a_value() CERASTES_ENSURES(r, r == 2) { return pick(Count{}); }  // <- 2
int of_an_initialized_local() CERASTES_ENSURES(r, r == 1) { int n = {}; return n; }  // <- 3
int of_a_pointer_named_like_a_library_alias() CERASTES_ENSURES(r, r == 1) { int* pointer{}; return pointer == nullptr ? 0 : 1; }  // <- 4
int of_a_variable_named_like_a_library_alias() CERASTES_ENSURES(r, r == 1) { Count size_type{}; return size_type; }  // <- 5
void of_a_class_template_of_cerastes_h() { CERASTES_CHECK(cerastes::seq<int>{}.size() == 1); }  // <- 6
