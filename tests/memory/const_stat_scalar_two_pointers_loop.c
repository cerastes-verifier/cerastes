// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop whose invariant says the pointer is one of two `const` scalars, read after the loop (record 0078 item 4; Audit G1, should-fix 1)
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
  return *p;
}

int main(void)
{
  int v = pick_last();
  return v - v;
}
