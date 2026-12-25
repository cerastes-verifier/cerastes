#include <cerastes.h>
#include <stddef.h>
int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void set(int* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 1)
{
  *p = 1;
}
void where(void)
{
  int* g = get();
  int* h = get();
  set(g);
  (void)h;
}
