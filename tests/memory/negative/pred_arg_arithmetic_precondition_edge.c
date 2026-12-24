// expect: error precondition @ L31
// mode: c23, c++20
// twin: tests/memory/pred_arg_arithmetic.c
// Pins: record 0076 item 20: an argument under operators that is one below the callee's bound (`-1000 - (i > 0)` with `0 < i` is -1001) is the call's error
// Written at session 6 after Part A's code (the mutation lane): not a pre-registered one
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void cell_set(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c) && -1000 <= v && v <= 1000)
    CERASTES_ENSURES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  c->x = v;
  CERASTES_FOLD(cell(c));
}

void edge(struct cell *c, int i)
    CERASTES_REQUIRES(cell(c) && 0 < i && i < 100)
    CERASTES_ENSURES(cell(c))
{
  cell_set(c, -1000 - (i > 0));  // <- here
}
