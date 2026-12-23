// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: a contract type that owns a structure of its own (`struct state`), kept beside the callback in an outer structure, which a contract type cannot own itself: the call hands `&w->state` to it and the callback stays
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
  w->on_click(&w->state);
}

int use(void)
{
  struct widget w = {bump, {0}};
  click(&w);
  CERASTES_CHECK(w.on_click == bump && w.state.n <= 100);
  return w.state.n;
}
