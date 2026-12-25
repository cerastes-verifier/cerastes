#include <cerastes.h>
#include <stddef.h>
#include <stdint.h>
int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
static int* cfg(void)
{
  static int s;
  return &s;
}

struct ops { int* (*f)(void); };
void sink(struct ops* o) CERASTES_REQUIRES(cerastes_live(o)) CERASTES_ENSURES(cerastes_live(o));
void where(void)
{
  int* g = get();
  int* c = cfg();
  *c = 3;
  *g = 5;
  CERASTES_CHECK(*c == 3);
  struct ops o = {cfg};
  sink(&o);
}
