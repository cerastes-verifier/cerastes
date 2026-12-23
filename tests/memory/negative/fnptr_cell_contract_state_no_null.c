// expect: error null-dereference @ L34
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_contract_state.c
// Pins: record 0076 item 6: the same without the null test of the member
#include <cerastes.h>
#include <stddef.h>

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

static void bump(struct state *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && 0 <= s->n && s->n < 100)
    CERASTES_ENSURES(cerastes_owns(*s) && 0 <= s->n && s->n <= 100)
{
  s->n += 1;
}

void click(struct widget *w)
    CERASTES_REQUIRES(cerastes_owns(*w))
    CERASTES_REQUIRES(0 <= w->state.n && w->state.n < 100)
    CERASTES_ENSURES(cerastes_owns(*w) && w->on_click == cerastes_old(w->on_click))
    CERASTES_ENSURES(0 <= w->state.n && w->state.n <= 100)
{
  w->on_click(&w->state);  // <- here
}

int use(void)
{
  struct widget w = {bump, {0}};
  click(&w);
  CERASTES_CHECK(w.on_click == bump && w.state.n <= 100);
  return w.state.n;
}
