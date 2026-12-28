// expect: error postcondition @ L17
// expect: error postcondition @ L23
// expect: error postcondition @ L29
// expect: error postcondition @ L35
// mode: c23, c++20
// twin: tests/scalar/enum_unary_plus.c
// Pins: question 2022: the values of the accepted `+` forms are the ones the program computes; each claim below is wrong
#include <cerastes.h>

enum color { RED, GREEN, BLUE };
enum fruit { APPLE, PEAR, PLUM };

int equal(enum color c)
    CERASTES_REQUIRES(c == GREEN)
    CERASTES_ENSURES(r, r == 0)
{
  return c == +PEAR;  // <- 1
}

int sum(void)
    CERASTES_ENSURES(r, r == 2)
{
  return GREEN + +PLUM;  // <- 2
}

int bits(void)
    CERASTES_ENSURES(r, r == 1)
{
  return GREEN | +PLUM;  // <- 3
}

int either(int x)
    CERASTES_ENSURES(r, r == 1)
{
  return x != 0 ? GREEN : +PLUM;  // <- 4
}
