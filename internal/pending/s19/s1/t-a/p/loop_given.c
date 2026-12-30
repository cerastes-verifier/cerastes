#include <cerastes.h>
#include <stddef.h>
int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int* p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));

void where(int n) CERASTES_REQUIRES(0 <= n)
{
  int* g = get();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_live(g))
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    int* h = get();
    give(g);
    (void)h;
    i = i + 1;
  }
}
