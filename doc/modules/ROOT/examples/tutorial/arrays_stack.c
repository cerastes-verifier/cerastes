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

int pop(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && 0 < s->top && s->top <= 4)
    CERASTES_REQUIRES(cerastes_forall(nonneg, s->items, s->top))
    CERASTES_ENSURES(r, cerastes_owns(*s) && r >= 0 && 0 <= s->top && s->top < 4)
    CERASTES_ENSURES(cerastes_forall(nonneg, s->items, s->top))
{
  s->top = s->top - 1;
  return s->items[s->top];
}

int use_stack(void)
    CERASTES_ENSURES(r, r >= 0)
{
  struct stack s = {{0, 0, 0, 0}, 0};
  push(&s, 3);
  push(&s, 5);
  return pop(&s);
}
// end::source[]
