// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/scalar/enum_unary_plus.c
// Pins: 0022 item 5 (question 2022): the `+` takes the enumerator's mark off, and a NEGATIVE one is then a signed operand that may be negative beside an enumeration whose values C compares as unsigned: gcc and clang warn (-Wsign-compare)
#include <cerastes.h>

enum color { RED, GREEN, BLUE };
enum neg { NA = -1, NB };

int f(enum color c)
    CERASTES_REQUIRES(c == GREEN)
    CERASTES_ENSURES(r, r == 0)
{
  return c == +NA;  // <- here
}
