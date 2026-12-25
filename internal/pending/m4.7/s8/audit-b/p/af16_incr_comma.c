#include <cerastes.h>
#include <stddef.h>
int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int* p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));

void where(void)
{
  static int s[2];
  int* g = get();
  s[1] = 3;
  *g = 5;
  CERASTES_CHECK(s[1] == 3);
  int* p = s;
  int* q = p++;
  int* z = (give(q), p);
  (void)z;
}
