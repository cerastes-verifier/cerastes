// expect: error precondition @ L45
// mode: c23, c++20
// twin: tests/memory/fnptr_prog_comparator.c
// Pins: R9: a chooser that may give null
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
{
  return down ? descending : NULL;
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
  bool b = ascending(x, y);
  sort2(&x, &y, choose(b));  // <- here
  CERASTES_CHECK(x + y == 3);
  return 0;
}
