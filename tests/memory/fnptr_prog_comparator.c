// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R9: a comparator chosen by a function and passed to a two-element sort
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef bool less_fn(int a, int b);

static bool ascending(int a, int b)
{
  return a < b;
}

static bool descending(int a, int b)
{
  return b < a;
}

static less_fn *choose(bool down)
    CERASTES_ENSURES(r, r != NULL)
{
  return down ? descending : ascending;
}

static void sort2(int *a, int *b, less_fn *less)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*b) && less != NULL)
    CERASTES_ENSURES(cerastes_owns(*a) && cerastes_owns(*b))
    CERASTES_ENSURES((*a == cerastes_old(*a) && *b == cerastes_old(*b)) || (*a == cerastes_old(*b) && *b == cerastes_old(*a)))
{
  if (less(*b, *a))
  {
    int t = *a;
    *a = *b;
    *b = t;
  }
}

int main(void)
{
  int x = 2;
  int y = 1;
  sort2(&x, &y, choose(false));
  CERASTES_CHECK(x + y == 3);
  return 0;
}
