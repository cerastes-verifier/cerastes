// expect: error function-type:postcondition @ L30
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_tutorial.c
// Pins: record 0076 item 5: a handler that adds two does not meet the type's `ensures`: `function-type` at the member assignment
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef void handler_fn(int *state)
    CERASTES_REQUIRES(cerastes_owns(*state) && *state < 1000)
    CERASTES_ENSURES(cerastes_owns(*state) && *state == cerastes_old(*state) + 1);

struct button {
  handler_fn *on_click;
  int clicks;
};

static void count_twice(int *state)
    CERASTES_REQUIRES(cerastes_owns(*state) && *state < 1000)
    CERASTES_ENSURES(cerastes_owns(*state) && *state == cerastes_old(*state) + 2)
{
  *state += 2;
}

int use(struct button *b)
    CERASTES_REQUIRES(cerastes_owns(*b))
    CERASTES_ENSURES(r, cerastes_owns(*b))
{
  b->on_click = count_twice;  // <- here
  return 0;
}
