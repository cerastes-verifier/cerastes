#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct A { int a[2]; int n; };
struct buf { int *data CERASTES_OWNING; int n; };

int f(size_t n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
{
  size_t m = n;
  int *p = (int *)malloc(m * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  size_t i = 0;
  m = m + 1;
  CERASTES_INVARIANT(i <= m)
  CERASTES_DECREASES(m - i)
  while (i < m) {
    p[i] = 0;
    i++;
  }
  free(p);
  return 0;
}
int main(void)
{
  return f(1);
}
