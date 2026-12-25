#include <cerastes.h>
#include <stddef.h>
void give(int* p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));

static int* cfg(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int s;
  return &s;
}
static void take(int* p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p))
{
  (void)p;
}
void where(void)
{
  int* c = cfg();
  take(c);
}
