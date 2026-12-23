// expect: rejected cerastes-pure_function @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_contract_designator.c
// Pins: record 0076 item Not built: a getter with a function pointer parameter
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int value(struct cell *c, int (*g)(int))  // <- here
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);
}

void use(struct cell *c, int (*g)(int))
    CERASTES_REQUIRES(cell(c) && value(c, g) == 0)
    CERASTES_ENSURES(cell(c))
{
}
