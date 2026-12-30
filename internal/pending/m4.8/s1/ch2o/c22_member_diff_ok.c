// CH2O, p.102 (6.3.2): defined: (s.a + 3) - s.a
#include <cerastes.h>
#include <stdlib.h>

struct S {
  int a[3];
  int b[3];
};

int main(void)
{
  struct S s = {{0}, {0}};
  int *x = s.a;
  int d = (int)((x + 3) - x);
  CERASTES_CHECK(d == 3);
  return 0;
}
