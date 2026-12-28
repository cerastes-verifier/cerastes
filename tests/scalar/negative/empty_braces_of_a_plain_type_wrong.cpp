// expect: error postcondition @ L14
// expect: error postcondition @ L15
// expect: error postcondition @ L16
// twin: tests/scalar/empty_braces_of_a_plain_type.cpp
// Pins: record 0084 C7 (v), the must-fail side of empty_braces_of_a_plain_type.cpp: the accepted forms keep their values, so another claim is reported
#include <cerastes.h>

enum Mode { OFF, ON };
using Count = int;

int pick(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pick(long) CERASTES_ENSURES(r, r == 2) { return 2; }

int of_a_fundamental_type() CERASTES_ENSURES(r, r == 2) { return pick(int{}); }  // <- 1
int of_an_enumeration() CERASTES_ENSURES(r, r == ON) { return Mode{}; }  // <- 2
int of_a_plain_alias() CERASTES_ENSURES(r, r == 2) { return pick(Count{}); }  // <- 3
