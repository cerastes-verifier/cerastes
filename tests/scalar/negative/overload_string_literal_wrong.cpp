// expect: error postcondition @ L17
// expect: error postcondition @ L18
// expect: error postcondition @ L19
// twin: tests/scalar/overload_string_literal.cpp
// Pins: question 2038 (B), record 0084 C8, the must-fail side of overload_string_literal.cpp: the accepted calls call the function that the compilers call, so the other one's value is reported
#include <cerastes.h>

int s(const char*) CERASTES_ENSURES(r, r == 1) { return 1; }
int s(int) CERASTES_ENSURES(r, r == 4) { return 4; }
int b(const char*) CERASTES_ENSURES(r, r == 2) { return 2; }
int b(bool) CERASTES_ENSURES(r, r == 3) { return 3; }

struct Pair { int x; int y; };
int q(Pair) CERASTES_ENSURES(r, r == 5) { return 5; }
int q(int) CERASTES_ENSURES(r, r == 6) { return 6; }

int of_a_literal() CERASTES_ENSURES(r, r == 4) { return s("ab"); }  // <- 1
int of_const_char_beside_bool() CERASTES_ENSURES(r, r == 3) { return b("ab"); }  // <- 2
int of_a_temporary() CERASTES_ENSURES(r, r == 6) { return q(Pair{1, 2}); }  // <- 3
