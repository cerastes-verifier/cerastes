#include <cerastes.h>
#include <stddef.h>
int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int* p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));

struct box { int* p; };
static void pass(struct box b)
    CERASTES_REQUIRES(cerastes_live(b.p))
{
  give(b.p);
}
void where(void)
{
  static int s;
  int* g = get();
  s = 3;
  *g = 5;
  CERASTES_CHECK(s == 3);
  struct box b;
  b.p = &s;
  pass(b);
}
