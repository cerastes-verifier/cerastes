// expect: rejected cerastes-unsupported_annotation @ L17
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_contract.c
// Pins: M8: a member in a function's `decreases`
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

int f(int n)
    CERASTES_DECREASES(P.x)  // <- here
{
  return n;
}

int main(void)
{
  return 0;
}
