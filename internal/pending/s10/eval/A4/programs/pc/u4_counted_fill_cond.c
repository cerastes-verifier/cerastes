#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct vec { int a[4]; int n; };
struct txt { char text[8]; int n; };

CERASTES_PREDICATE bool vecp(struct vec *v)
{
  return cerastes_owns_block(v) && 0 <= v->n && v->n <= 4;
}

CERASTES_PREDICATE bool txtp(struct txt *t)
{
  return cerastes_owns_block(t);
}

int f(size_t n, int c)
    CERASTES_REQUIRES(2 <= n && n <= 100)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  size_t i = 0;
  CERASTES_INVARIANT(i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (c != 0 || i != 1) {
      p[i] = 0;
    }
    i++;
  }
  int r = p[1];
  free(p);
  return r;
}
int main(void)
{
  if (f(4, 0) != 0) {
    return 1;
  }
  return 0;
}
