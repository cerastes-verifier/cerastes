#include <cerastes.h>
#include <stddef.h>
int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int* p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));

struct box { int* p; };
void give_box(struct box* b) CERASTES_REQUIRES(cerastes_live(b)) CERASTES_ENSURES(cerastes_live(b));
void where(void)
{
  static int s;
  int* g = get();
  s = 3;
  *g = 5;
  CERASTES_CHECK(s == 3);
  give_box(&(struct box){&s});
}
