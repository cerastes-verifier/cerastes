// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_two_pointers_loop.c
// Pins: a loop whose invariant says the pointer is one of two members of two `const` structures, read after the loop: a claim that is false when the program runs
// Pre-registered from record 0078 items 5 and 6 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {5, 1};
static const struct point Q = {6, 2};

static int pick_last(void)
{
  const int *k = &P.x;
  const int *l = &Q.x;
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
