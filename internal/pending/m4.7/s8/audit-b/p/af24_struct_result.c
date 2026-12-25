#include <cerastes.h>
#include <stddef.h>
struct box { int* p; };
struct box get_box(void) CERASTES_ENSURES(r, r.p != NULL && cerastes_owns(*r.p));
void keep(int* p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void where(void)
{
  static int s;
  keep(&s);
  struct box b = get_box();
  s = 3;
  *b.p = 5;
  CERASTES_CHECK(s == 3);
}
