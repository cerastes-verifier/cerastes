#include <cerastes.h>
#include <stddef.h>
int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int* p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));

static int* cfg(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int s;
  return &s;
}

void where(void)
{
  int* g = get();
  give(g);
}
void other(void)
{
  int* c = cfg();
  (void)c;
}
