#include <cerastes.h>
#include <stddef.h>
int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int* p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));

struct pt { int x; int y; };
void where(void)
{
  static struct pt s;
  int* g = get();
  s.y = 3;
  *g = 5;
  CERASTES_CHECK(s.y == 3);
  struct pt* q = &s;
  int* m = &q->y;
  give(m);
}
