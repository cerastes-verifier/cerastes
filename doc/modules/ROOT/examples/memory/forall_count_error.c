// expect: error postcondition @ L25
// mode: c23, c++20
// twin: doc/modules/ROOT/examples/memory/forall_count.c
#include <cerastes.h>

struct stack {
  int items[4];
  int top;
};

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

// tag::bad[]
void push(struct stack *s, int v)
    CERASTES_REQUIRES(cerastes_owns(*s) && 0 <= s->top && s->top < 4 && 0 <= v)
    CERASTES_REQUIRES(cerastes_forall(nonneg, s->items, s->top))
    CERASTES_ENSURES(cerastes_owns(*s) && s->top == cerastes_old(s->top) + 1)
    CERASTES_ENSURES(cerastes_forall(nonneg, s->items, s->top))
{
  (void)v;
  s->top = s->top + 1;
}
// end::bad[]
