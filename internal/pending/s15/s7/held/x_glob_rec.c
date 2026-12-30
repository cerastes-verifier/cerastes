#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct rec { const int tag[2]; long n; };
static struct rec g = {{1,2},3};
void f(int n) CERASTES_REQUIRES(0 <= n && n <= 9)
{
  struct rec *c = &g;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &g && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c->n = i;
    i++;
  }
}
