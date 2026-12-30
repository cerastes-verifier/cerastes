#include <cerastes.h>
#include <stddef.h>
int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void take(int* p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(true);

void where(void)
{
  int* g = get();
  int* h = get();
  take(g);
  take(g);
  (void)h;
}
