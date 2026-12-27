// expect: rejected cerastes-unsupported_annotation @ L22
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_contract.c
// Pins: M8: a member as the argument of a quantifier
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

CERASTES_PURE bool above(int i, int v)
{
  return i < v || i >= v;
}

int f(void)
    CERASTES_REQUIRES(cerastes_forall(above, P.x))  // <- here
{
  return 0;
}

int main(void)
{
  return 0;
}
