// expect: error precondition @ L40
// mode: c23
// c-only: C++ refuses `cerastes_owns(*self)` while the structure is incomplete (question 1019)
// twin: tests/memory/fnptr_own_struct_contract.c
// Pins: record 0076, behind item 12 (question 745): the type's contract names no member (none can before the structure is completed), so after one call the callback is no longer known to be there
// Pre-registered from record 0076 (the amendment) before the run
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
  click(&w);  // <- here
  return 0;
}
