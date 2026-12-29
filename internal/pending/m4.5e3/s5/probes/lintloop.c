#include <cerastes.h>

struct stack {
  int items[4];
  int top;
};

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int f(void)
{
  [[maybe_unused]] int a[4] = {1, 2, 3, 4};
  struct stack x;
  x.top = 1;
  [[maybe_unused]] const struct stack *q = &x;
  int i = 0;
  CERASTES_INVARIANT(cerastes_forall(nonneg, a, x.top) && 0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  return x.top;
}
