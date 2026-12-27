// expect: rejected cerastes-unsupported_expression @ L17
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_contract.c
// Pins: M8: a lemma whose contract reads a member
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

CERASTES_LEMMA(void three(void)
    CERASTES_ENSURES(P.x == 3)  // <- here
{ })

int main(void)
{
  return 0;
}
