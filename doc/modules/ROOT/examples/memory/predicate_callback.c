// expect: verified
// expect: native-ok
// mode: c23, c++20
// A widget whose predicate owns its block and says the callback is there, so a press calls it without a test.
// tag::source[]
#include <cerastes.h>
#include <stdlib.h>

typedef int handler_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

struct widget {
  handler_fn *on_click;
};

CERASTES_PREDICATE bool widget(struct widget *w)
{
  return cerastes_owns_block(w) && w->on_click != NULL;
}

int positive_part(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  return x > 0 ? x : 0;
}

struct widget *widget_make(void)
    CERASTES_ENSURES(r, widget(r))
{
  struct widget *w = (struct widget *)malloc(sizeof(struct widget));
  if (w == NULL) {
    abort();
  }
  w->on_click = positive_part;
  CERASTES_FOLD(widget(w));
  return w;
}

int widget_press(struct widget *w, int x)
    CERASTES_REQUIRES(widget(w))
    CERASTES_ENSURES(r, widget(w) && r >= 0)
{
  CERASTES_UNFOLD(widget(w));
  int r = w->on_click(x);
  CERASTES_FOLD(widget(w));
  return r;
}

void widget_destroy(struct widget *w)
    CERASTES_REQUIRES(widget(w))
{
  CERASTES_UNFOLD(widget(w));
  free(w);
}
// end::source[]
