#include <cerastes.h>
struct k { const int id; const int tag; };
void f(struct k *p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  struct k *c = p;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && cerastes_owns(*c) && c == p && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
}
