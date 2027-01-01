#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct A { int a[2]; int n; };
struct buf { int *data CERASTES_OWNING; int n; };

int f(size_t n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  n = n + 10;
  p[n - 1] = 7;
  int r = p[n - 1];
  free(p);
  return r;
}
int main(void)
{
  return f(1) == 7 ? 0 : 1;
}
