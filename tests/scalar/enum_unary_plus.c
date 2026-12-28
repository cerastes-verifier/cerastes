// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 2022 (the owner: "A"; 0022 item 5 as amended on 2026-12-27): a unary `+` on an enumerator makes it an `int`, so that beside a value or an enumerator of another enumeration nothing is rejected, in C as in C++. The front end keeps the `+` since the fork's 0044. `c == PEAR` stays rejected (negative/reject_enum_eq_other_enumerator.c, `c == NB`). Twin: negative/enum_unary_plus_post.c
#include <cerastes.h>

enum color { RED, GREEN, BLUE };
enum fruit { APPLE, PEAR, PLUM };

int equal(enum color c)
    CERASTES_REQUIRES(c == GREEN)
    CERASTES_ENSURES(r, r == 1)
{
  return c == +PEAR;
}

int sum(void)
    CERASTES_ENSURES(r, r == 3)
{
  return GREEN + +PLUM;
}

int bits(void)
    CERASTES_ENSURES(r, r == 3)
{
  return GREEN | +PLUM;
}

int either(int x)
    CERASTES_ENSURES(r, (x != 0 && r == 1) || (x == 0 && r == 2))
{
  return x != 0 ? GREEN : +PLUM;
}
