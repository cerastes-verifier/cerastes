#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct A { int a[2]; int n; };

int main(void)
{
  struct A v[2];
  int j = 2;
  v[0].n = 0;
  v[0].a[j] = 1;
  return v[0].n;
}
