// CH2O, p.102 (6.3.2): undefined: s.a - s.b are two array objects. Note: Part P must keep it reported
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
  int *y = s.b;
  return (int)(x - y);
}
