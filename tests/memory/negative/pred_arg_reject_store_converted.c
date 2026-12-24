// expect: rejected cerastes-unsupported_expression @ L38
// mode: c23, c++20
// twin: tests/memory/pred_arg_positions.c
// Pins: record 0076 item 20 (Audit A, should-fix 3): a converted result (`bool` into an `int` member) is not a call that stands alone, and with a pure read among its arguments it is refused once, at the statement, with no word about a variable the program never declared
// Written at session 6 after Part A's code (Audit A): not a pre-registered one
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

struct box {
  int count;
};

bool positive(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  return v > 0;
}

void stored(struct cell *c, int i)
    CERASTES_REQUIRES(cell(c) && 0 <= i && i < 10)
    CERASTES_ENSURES(cell(c))
{
  struct box *b = (struct box *)malloc(sizeof(struct box));
  if (b == NULL) {
    abort();
  }
  b->count = positive(c, i + 1);  // <- here
  free(b);
}
