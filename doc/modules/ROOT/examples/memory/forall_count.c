// expect: verified
// expect: native-ok
// mode: c23, c++20
// tag::source[]
#include <cerastes.h>

struct stack {
  int items[4];
  int top;
};

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

void push(struct stack *s, int v)
    CERASTES_REQUIRES(cerastes_owns(*s) && 0 <= s->top && s->top < 4 && 0 <= v)
    CERASTES_REQUIRES(cerastes_forall(nonneg, s->items, s->top))
    CERASTES_ENSURES(cerastes_owns(*s) && s->top == cerastes_old(s->top) + 1)
    CERASTES_ENSURES(cerastes_forall(nonneg, s->items, s->top))
{
  s->items[s->top] = v;
  s->top = s->top + 1;
}

int peek(const struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && 0 < s->top && s->top <= 4)
    CERASTES_REQUIRES(cerastes_forall(nonneg, s->items, s->top))
    CERASTES_ENSURES(r, cerastes_reads(*s) && r >= 0)
{
  return s->items[s->top - 1];
}
// end::source[]
