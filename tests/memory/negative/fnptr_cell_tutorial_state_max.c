// expect: error precondition @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_tutorial.c
// Pins: record 0076 item 6: the type's `requires` at the call of the member: `*state < INT_MAX` is not known
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef void handler_fn(int *state)
    CERASTES_REQUIRES(cerastes_owns(*state) && *state < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*state) && *state == cerastes_old(*state) + 1);

struct button {
  handler_fn *on_click;
  int clicks;
};

void click(struct button *b)
    CERASTES_REQUIRES(cerastes_owns(*b) && b->on_click != NULL)
    CERASTES_ENSURES(cerastes_owns(*b))
{
  b->on_click(&b->clicks);  // <- here
}
