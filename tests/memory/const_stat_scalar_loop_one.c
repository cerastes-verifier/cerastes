// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop in `main` beside one read-only block, read through a pointer in the body
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 2;

int main(void)
{
  const int *p = &K;
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 5 && s == 2 * i)
  CERASTES_DECREASES(5 - i)
  while (i < 5) {
    s += *p;
    i++;
  }
  CERASTES_CHECK(s == 10 && *p == 2);
  (void)s;
  return 0;
}
