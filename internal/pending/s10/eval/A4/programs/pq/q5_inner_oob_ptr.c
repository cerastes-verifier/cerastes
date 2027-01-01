#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct A { int a[2]; int n; };

int main(void)
{
  struct A s;
  s.n = 0;
  int *q = s.a;
  int j = 2;
  q[j] = 1;
  return s.n;
}
