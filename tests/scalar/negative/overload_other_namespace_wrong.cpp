// expect: error postcondition @ L9
// twin: tests/scalar/overload_other_namespace.cpp
// Pins: record 0084 C8, the must-fail side of overload_other_namespace.cpp: the call is the one of the namespace it is in, so the other function's value is reported
#include <cerastes.h>

namespace Far { int k(int*) CERASTES_ENSURES(r, r == 1) { return 1; } }
int k(unsigned short) CERASTES_ENSURES(r, r == 4) { return 4; }

int of_a_namespace_that_is_not_reached() CERASTES_ENSURES(r, r == 1) { return k((long)0); }  // <- 1
