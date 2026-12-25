#include <cerastes.h>
#include <stddef.h>
int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int* p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));

static int* cfg(void)
{
  static int s;
  return &s;
}
static int* again(void)
{
  return cfg();
}
int* out(void)
{
  int* g = get();
  int* c = again();
  *c = 3;
  *g = 5;
  CERASTES_CHECK(*c == 3);
  give(c + 0);
  return NULL;
}
