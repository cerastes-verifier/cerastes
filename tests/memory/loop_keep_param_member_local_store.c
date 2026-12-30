// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 "Not built" (question 2261): the invariant states p->k, which a loop that stores a local's member of another structure type does not keep by itself
#include <cerastes.h>
#include <stddef.h>

struct T {
  int k;
};

struct S {
  int n;
};

int f(struct T *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->k = 7;
  struct S s = {0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && p->k == 7)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.n = i;
    i = i + 1;
  }
  CERASTES_CHECK(p->k == 7);
  return s.n * 0;
}
