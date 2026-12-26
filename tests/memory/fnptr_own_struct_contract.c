// expect: verified
// expect: native-ok
// mode: c23
// c-only: C++ refuses `cerastes_owns(*self)` while the structure is incomplete (question 1019)
// Pins: record 0076, behind item 12 (question 745): a contract type owns the structure that stores it, written before the structure is completed; `main` puts `reset` in the callback and the call goes through the member
// Pre-registered from record 0076 (the amendment) before the run: verifies
#include <cerastes.h>
#include <stddef.h>

struct widget;

typedef void widget_fn(struct widget *self, int step)
    CERASTES_REQUIRES(cerastes_owns(*self) && step > 0)
    CERASTES_ENSURES(cerastes_owns(*self));

struct widget {
  widget_fn *on_click;
  int n;
};

static void reset(struct widget *self, int step)
    CERASTES_REQUIRES(cerastes_owns(*self) && step > 0)
    CERASTES_ENSURES(cerastes_owns(*self))
{
  self->n = 0;
  (void)step;
}

void click(struct widget *w)
    CERASTES_REQUIRES(cerastes_owns(*w) && w->on_click != NULL)
    CERASTES_ENSURES(cerastes_owns(*w))
{
  w->on_click(w, 1);
}

int main(void)
{
  struct widget w = {reset, 3};
  click(&w);
  return 0;
}
