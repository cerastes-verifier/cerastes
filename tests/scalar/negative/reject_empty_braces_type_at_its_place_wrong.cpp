// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L16
// expect: rejected cerastes-unsupported_expression @ L17
// twin: tests/scalar/empty_braces_of_a_plain_type.cpp
// Pins: record 0084 C7 (v), the check at the constant's place, where every name is a plain alias or a fundamental type's words: a name of a plain alias counts only where every type of that name in the program is such an alias of the same type,
// and a macro's text does not. Each is harmless (every compiler reads what the function claims) and is refused all the same
#include <cerastes.h>

#define ZERO int{}
using Count = int;

int pick(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pick(long) CERASTES_ENSURES(r, r == 2) { return 2; }

int of_a_name_that_another_scope_has() CERASTES_ENSURES(r, r == 1) { return pick(Count{}); }  // <- 1
int of_a_local_alias_of_the_same_name() CERASTES_ENSURES(r, r == 2) { using Count = long; return pick(Count{}); }  // <- 2
int of_a_macro() CERASTES_ENSURES(r, r == 0) { return ZERO; }  // <- 3
