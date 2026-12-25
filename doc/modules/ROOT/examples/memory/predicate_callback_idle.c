// expect: verified
// expect: native-ok
// mode: c23, c++20
// A widget in two states, each with its own predicate: `idle` has no handler, `armed` has one.
// tag::source[]
#include <cerastes.h>
#include <stdlib.h>

typedef int handler_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

struct widget {
  handler_fn *on_click;
};

CERASTES_PREDICATE bool idle(struct widget *w)
{
  return cerastes_owns_block(w) && w->on_click == NULL;
}

CERASTES_PREDICATE bool armed(struct widget *w)
{
  return cerastes_owns_block(w) && w->on_click != NULL;
}

struct widget *widget_make(void)
    CERASTES_ENSURES(r, idle(r))
{
  struct widget *w = (struct widget *)calloc(1, sizeof(struct widget));
  if (w == NULL) {
    abort();
  }
  CERASTES_FOLD(idle(w));
  return w;
}

void widget_arm(struct widget *w, handler_fn *f)
    CERASTES_REQUIRES(idle(w) && f != NULL)
    CERASTES_ENSURES(armed(w))
{
  CERASTES_UNFOLD(idle(w));
  w->on_click = f;
  CERASTES_FOLD(armed(w));
}

int widget_press(struct widget *w, int x)
    CERASTES_REQUIRES(armed(w))
    CERASTES_ENSURES(r, armed(w) && r >= 0)
{
  CERASTES_UNFOLD(armed(w));
  int r = w->on_click(x);
  CERASTES_FOLD(armed(w));
  return r;
}

void widget_disarm(struct widget *w)
    CERASTES_REQUIRES(armed(w))
    CERASTES_ENSURES(idle(w))
{
  CERASTES_UNFOLD(armed(w));
  w->on_click = NULL;
  CERASTES_FOLD(idle(w));
}

void widget_destroy(struct widget *w)
    CERASTES_REQUIRES(idle(w))
{
  CERASTES_UNFOLD(idle(w));
  free(w);
}
// end::source[]

int positive_part(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  return x > 0 ? x : 0;
}

int main(void)
{
  struct widget *w = widget_make();
  widget_arm(w, positive_part);
  int r = widget_press(w, 3);
  widget_disarm(w);
  widget_destroy(w);
  return r >= 0 ? 0 : 1;
}
