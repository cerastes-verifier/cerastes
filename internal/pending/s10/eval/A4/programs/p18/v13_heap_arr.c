#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct O { struct S in; int z; };
struct A { int a[2]; int n; };

int f(void)
{
  size_t n = 4;
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  p[0] = 0;
  p[1] = 0;
  p[3] = 0;
  int r = p[2];
  free(p);
  return r;
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}
