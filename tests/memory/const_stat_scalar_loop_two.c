// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop in `main` beside two read-only blocks
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int A = 1;
static const int B = 2;

int main(void)
{
  const int *p = &A;
  const int *q = &B;
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && s == 3 * i)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    s += *p + *q;
    i++;
  }
  CERASTES_CHECK(s == 12 && *p == 1 && *q == 2);
  (void)s;
  return 0;
}
