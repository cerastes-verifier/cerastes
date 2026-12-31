// e03 without any static local: the same atoms written on a global, on Commit 1
#include <cerastes.h>
#include <stddef.h>
static const int LK[2] = {1, 2};
int n;
int* get(void)
    CERASTES_REQUIRES(cerastes_owns(n))
    CERASTES_ENSURES(cerastes_owns(n))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void put(int* p)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(n))
    CERASTES_ENSURES(cerastes_owns(n));
void use(void)
    CERASTES_REQUIRES(cerastes_owns(n))
    CERASTES_ENSURES(cerastes_owns(n))
{
  int lc = LK[0]; (void)lc;

  int* p = get();
  *p = 3;
  put(p);
}
