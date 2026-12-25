#include <cerastes.h>
#include <stddef.h>
#include <stdint.h>
int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
static int* cfg(void)
{
  static int s;
  return &s;
}

void sink(void* p) CERASTES_REQUIRES(true);
void where(void)
{
  int* g = get();
  int* c = cfg();
  *c = 3;
  *g = 5;
  CERASTES_CHECK(*c == 3);
  sink((void*)cfg);
}
