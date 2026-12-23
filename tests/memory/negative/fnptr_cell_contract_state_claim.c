// expect: error check @ L36
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_contract_state.c
// Pins: record 0076 item 4: a state the type does not promise: its `ensures` says the range of the new value, not that it went up by one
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
    CERASTES_REQUIRES(cerastes_owns(*w) && w->on_click != NULL)
    CERASTES_REQUIRES(0 <= w->state.n && w->state.n < 100)
    CERASTES_ENSURES(cerastes_owns(*w) && w->on_click == cerastes_old(w->on_click))
    CERASTES_ENSURES(0 <= w->state.n && w->state.n <= 100)
{
  int before = w->state.n;
  w->on_click(&w->state);
  CERASTES_CHECK(w->state.n == before + 1);  // <- here
  w->state.n += before * 0;
}

int use(void)
{
  struct widget w = {bump, {0}};
  click(&w);
  CERASTES_CHECK(w.on_click == bump && w.state.n <= 100);
  return w.state.n;
}
