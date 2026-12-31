// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 3 A: a by-value structure parameter is a named object: a store to p.n keeps a local's member and p.m
#include <cerastes.h>
#include <stddef.h>

struct S {
  int n;
  int m;
};

int f(struct S p)
{
  struct S s = {0, 7};
  p.m = 3;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p.n = i;
    i = i + 1;
  }
  CERASTES_CHECK(s.m == 7);
  CERASTES_CHECK(p.m == 3);
  return s.n * 0 + p.n * 0;
}

int main(void)
{
  struct S a = {1, 2};
  return f(a);
}
