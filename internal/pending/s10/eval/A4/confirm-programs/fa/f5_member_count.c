#include <cerastes.h>
#include <stddef.h>

struct stack {
  int data[8];
  int top;
};
CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}
// the count that the quantifier reads from memory is raised
void raise_bad(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && 0 <= s->top && s->top < 8 && cerastes_forall(nonneg, s->data, s->top))
    CERASTES_ENSURES(cerastes_owns(*s) && 0 <= s->top && s->top <= 8 && cerastes_forall(nonneg, s->data, s->top))
{
  s->top = s->top + 1;
}
void push_ok(struct stack *s, int v)
    CERASTES_REQUIRES(v >= 0 && cerastes_owns(*s) && 0 <= s->top && s->top < 8 && cerastes_forall(nonneg, s->data, s->top))
    CERASTES_ENSURES(cerastes_owns(*s) && 0 <= s->top && s->top <= 8 && cerastes_forall(nonneg, s->data, s->top))
{
  s->data[s->top] = v;
  s->top = s->top + 1;
}
void push_bad(struct stack *s, int v)
    CERASTES_REQUIRES(cerastes_owns(*s) && 0 <= s->top && s->top < 8 && cerastes_forall(nonneg, s->data, s->top))
    CERASTES_ENSURES(cerastes_owns(*s) && 0 <= s->top && s->top <= 8 && cerastes_forall(nonneg, s->data, s->top))
{
  s->data[s->top] = v;
  s->top = s->top + 1;
}
// reads the element at the count
int top_bad(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && 0 <= s->top && s->top < 8 && cerastes_forall(nonneg, s->data, s->top))
    CERASTES_ENSURES(r, cerastes_owns(*s) && r >= 0)
{
  return s->data[s->top];
}
int top_ok(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && 0 < s->top && s->top <= 8 && cerastes_forall(nonneg, s->data, s->top))
    CERASTES_ENSURES(r, cerastes_owns(*s) && r >= 0)
{
  return s->data[s->top - 1];
}
// the count falls below what was said, then rises again over an element that was written in between
void dip_bad(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && 2 <= s->top && s->top < 8 && cerastes_forall(nonneg, s->data, s->top))
    CERASTES_ENSURES(cerastes_owns(*s) && 2 <= s->top && s->top < 8 && cerastes_forall(nonneg, s->data, s->top))
{
  int k = s->top;
  s->top = 1;
  s->data[1] = -1;
  CERASTES_CHECK(cerastes_forall(nonneg, s->data, s->top));
  s->top = k;
}
int main(void)
{
  return 0;
}
