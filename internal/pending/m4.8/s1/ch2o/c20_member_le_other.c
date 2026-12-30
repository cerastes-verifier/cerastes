// CH2O, p.101 (6.3.1): undefined: s1.a <= s2.a. Note: Part P must keep it reported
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
  return s1.a <= s2.a;
}
