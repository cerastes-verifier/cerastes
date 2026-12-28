// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/scalar/enum_unary_plus.c
// Pins: 0018 item 6 (question 2022): an order between an enumeration value and a negative enumerator under `+` stays rejected. The C binary compares as unsigned and returns 0, the C++ binary compares as int and returns 1: no claim about `c > +NA` may be accepted
#include <cerastes.h>

enum color { RED, GREEN, BLUE };
enum neg { NA = -1, NB };

int f(enum color c)
    CERASTES_REQUIRES(c == GREEN)
    CERASTES_ENSURES(r, r == 1)
{
  return c > +NA;  // <- here
}
