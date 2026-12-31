#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct mix { const int id; const int tag[2]; int k; };
static struct mix g = {1,{2,3},4};
void f(int n) CERASTES_REQUIRES(0 <= n && n <= 9)
{
  struct mix *c = &g;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &g && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c->k = i;
    i++;
  }
}
