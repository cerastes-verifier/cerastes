#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct S {
  int a;
  int b;
  int c;
};

struct H {
  int *p;
  int n;
};

bool next(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p))
{
  *p = 9;
  return true;
}

int work(void)
    CERASTES_REQUIRES(true)
{
  struct S s = {1, 2, 3};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3 && next(&s.a)) {
    i = i + 1;
  }
  return 1 / (s.b == 2) - 1;
}

int main(void)
{
  return work();
}
