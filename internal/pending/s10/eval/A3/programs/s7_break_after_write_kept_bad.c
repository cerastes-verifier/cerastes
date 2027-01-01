#include <cerastes.h>

struct S {
  int a;
  int n;
};

int main(void)
{
  struct S s = {1, 5};
  struct S t = {2, 6};
  struct S *pt = &t;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.n = i;
    if (i == 1) {
      pt->a = 9;
      s.a = 7;
      break;
    }
    i = i + 1;
  }
  CERASTES_CHECK(s.a == 1 && t.a == 2);
  return 0;
}
// RIGHT: t.n == 6
// WRONG: s.a == 1 && t.a == 2
