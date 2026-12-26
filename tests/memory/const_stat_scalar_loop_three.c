// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop in `main` beside three read-only blocks: two globals and a `static const` local of a called function
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int A = 1;
static const int B = 2;

int third(void)
    CERASTES_ENSURES(r, r == 3)
{
  static const int C = 3;
  const int *p = &C;
  return *p;
}

int main(void)
{
  const int *p = &A;
  const int *q = &B;
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && s == 6 * i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += *p + *q + third();
    i++;
  }
  CERASTES_CHECK(s == 18);
  (void)s;
  return 0;
}
