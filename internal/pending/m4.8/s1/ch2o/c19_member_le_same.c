// CH2O, p.101 (6.3.1): defined: s1.a <= s1.b. Note: Part P changes it
#include <cerastes.h>
#include <stdlib.h>

struct S {
  int a[3];
  int b[3];
};

int main(void)
{
  struct S s1 = {{0}, {0}};
  int e = s1.a <= s1.b;
  CERASTES_CHECK(e == 1);
  return 0;
}
