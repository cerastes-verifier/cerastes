#include <cerastes.h>
#include <stddef.h>
int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int* p);

struct box { int* p; };
static struct box mk(int* p)
{
  struct box b;
  b.p = p;
  return b;
}
void where(void)
{
  static int s;
  int* g = get();
  s = 3;
  *g = 5;
  CERASTES_CHECK(s == 3);
  struct box b = mk(&s);
  give(b.p);
}
