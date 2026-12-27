// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop whose invariant says the pointer is one of two members of two `const` structures, read after the loop (the case split for held cells)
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
  return *p;
}

int main(void)
{
  int v = pick_last();
  return v - v;
}
