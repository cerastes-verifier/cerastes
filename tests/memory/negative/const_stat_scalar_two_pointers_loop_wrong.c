// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_two_pointers_loop.c
// Pins: a loop whose invariant says the pointer is one of two `const` scalars, read after the loop: a claim that is false when the program runs
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;
static const int L = 6;

static int pick_last(void)
{
  const int *k = &K;
  const int *l = &L;
  const int *p = k;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (p == k || p == l))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p = l;
    i++;
  }
  CERASTES_CHECK(*p == 5);  // <- here
  return *p;
}

int main(void)
{
  int v = pick_last();
  return v - v;
}
