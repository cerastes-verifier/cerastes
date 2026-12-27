// expect: rejected cerastes-unsupported_expression @ L18
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_contract.c
// Pins: M8: a predicate that reads a member of the block
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

const struct point P = {3, 4};

CERASTES_PREDICATE bool is3(void)
{
  return P.x == 3;  // <- here
}

int main(void)
{
  return 0;
}
