// CH2O, p.101 (6.3.1): defined: s1.a == s1.b + 3, one object
#include <cerastes.h>
#include <stdlib.h>

struct S {
  int a[3];
  int b[3];
};

int main(void)
{
  struct S s1 = {{0}, {0}};
  int *x = s1.a;
  int *y = s1.b;
  int e = x == y + 3;
  CERASTES_CHECK(e == 0);
  return 0;
}
