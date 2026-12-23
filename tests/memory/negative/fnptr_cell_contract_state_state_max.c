// expect: error precondition @ L28
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_contract_state.c
// Pins: record 0076 item 6: the type's `requires` on the nested structure at the call of the member: `w->state.n < 100` is not known
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct state {
  int n;
};

typedef void on_click_fn(struct state *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && 0 <= s->n && s->n < 100)
    CERASTES_ENSURES(cerastes_owns(*s) && 0 <= s->n && s->n <= 100);

struct widget {
  on_click_fn *on_click;
  struct state state;
};

void click(struct widget *w)
    CERASTES_REQUIRES(cerastes_owns(*w) && w->on_click != NULL)
    CERASTES_REQUIRES(0 <= w->state.n && w->state.n <= 100)
    CERASTES_ENSURES(cerastes_owns(*w))
{
  w->on_click(&w->state);  // <- here
}
