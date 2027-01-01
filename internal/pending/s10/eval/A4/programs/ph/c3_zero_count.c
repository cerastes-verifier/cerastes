#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct A { int a[2]; int n; };
struct buf { int *data CERASTES_OWNING; int n; };

int f(size_t n)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  p[0] = 7;
  int r = p[0];
  free(p);
  return r;
}
int main(void)
{
  return f(0) == 7 ? 0 : 1;
}
