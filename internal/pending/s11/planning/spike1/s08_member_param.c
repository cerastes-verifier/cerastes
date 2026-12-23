#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a; int b; };
void f(struct S *s, int n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= n && n <= 100)
{
  int *x = &s->b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *x = i;
    i += 1;
  }
  free(s);
}
