// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 8 (A1): a loop invariant whose count reads memory and whose body changes the count: `fill` grows it, `drain` shrinks it (preserved only with the current count), `count_up` keeps it in *n, `fill_first` in a[0], `fill_global` in a global
// Pre-registered from record 0082 item 8 (A1), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct stack {
  int items[4];
  int top;
};

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

void fill(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s) && s->top == 4 && cerastes_forall(nonneg, s->items, s->top))
{
  s->top = 0;
  CERASTES_INVARIANT(0 <= s->top && s->top <= 4 && cerastes_forall(nonneg, s->items, s->top))
  CERASTES_DECREASES(4 - s->top)
  while (s->top < 4) {
    s->items[s->top] = s->top;
    s->top = s->top + 1;
  }
}

void drain(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && 0 <= s->top && s->top <= 4 && cerastes_forall(nonneg, s->items, s->top))
    CERASTES_ENSURES(cerastes_owns(*s) && s->top == 0)
{
  CERASTES_INVARIANT(0 <= s->top && s->top <= 4 && cerastes_forall(nonneg, s->items, s->top))
  CERASTES_DECREASES(s->top)
  while (s->top > 0) {
    s->top = s->top - 1;
    s->items[s->top] = -1;
  }
}

void count_up(int *a, int *n)
    CERASTES_REQUIRES(cerastes_owns_range(a, 4) && cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns_range(a, 4) && cerastes_owns(*n) && *n == 4 && cerastes_forall(nonneg, a, *n))
{
  *n = 0;
  CERASTES_INVARIANT(0 <= *n && *n <= 4 && cerastes_forall(nonneg, a, *n))
  CERASTES_DECREASES(4 - *n)
  while (*n < 4) {
    a[*n] = *n;
    *n = *n + 1;
  }
}

int length;
int data[4];

void fill_first(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 5))
    CERASTES_ENSURES(cerastes_owns_range(a, 5) && a[0] == 4 && cerastes_forall(nonneg, a + 1, a[0]))
{
  a[0] = 0;
  CERASTES_INVARIANT(0 <= a[0] && a[0] <= 4 && cerastes_forall(nonneg, a + 1, a[0]))
  CERASTES_DECREASES(4 - a[0])
  while (a[0] < 4) {
    a[a[0] + 1] = a[0];
    a[0] = a[0] + 1;
  }
}

void fill_global(void)
    CERASTES_REQUIRES(cerastes_owns(length) && cerastes_owns(data))
    CERASTES_ENSURES(cerastes_owns(length) && cerastes_owns(data) && length == 4 && cerastes_forall(nonneg, data, length))
{
  length = 0;
  CERASTES_INVARIANT(0 <= length && length <= 4 && cerastes_forall(nonneg, data, length))
  CERASTES_DECREASES(4 - length)
  while (length < 4) {
    data[length] = length;
    length = length + 1;
  }
}
