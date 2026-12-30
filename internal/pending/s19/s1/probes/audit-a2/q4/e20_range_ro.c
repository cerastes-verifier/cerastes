#include <cerastes.h>
#include <stddef.h>
static const int LK[2] = {1, 2};
int* mk(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns_range(r, 3));
void use(int* p) CERASTES_REQUIRES(cerastes_owns_range(p, 3)) CERASTES_ENSURES(cerastes_owns_range(p, 3));

void where(void)
{
  int lc = LK[0]; (void)lc;

  int* g = mk();
  int* h = mk();
  use(g);
  (void)h;
}
