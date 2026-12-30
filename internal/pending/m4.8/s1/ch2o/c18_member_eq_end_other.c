// CH2O, p.101 (6.3.1): undefined: s1.a == s2.b + 3
#include <cerastes.h>
#include <stdlib.h>

struct S {
  int a[3];
  int b[3];
};

int main(void)
{
  struct S s1 = {{0}, {0}};
  struct S s2 = {{0}, {0}};
  int e = s1.a == s2.b + 3;
  return e;
}
