// wrong
#include <cerastes.h>
struct P { int x; int y; };
struct P ga[4];
void bump(void) CERASTES_REQUIRES(cerastes_owns(ga)) CERASTES_ENSURES(cerastes_owns(ga)) { ga[0].x = 9; }
void h(void) CERASTES_REQUIRES(cerastes_owns(ga)) CERASTES_ENSURES(cerastes_owns(ga))
{
  int i = 1;
  ga[0].x = 3;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { ga[i].x = 7; bump(); i++; }
  CERASTES_CHECK(ga[0].x == 3);
}
int main(void)
{
  int i = 1;
  ga[0].x = 3;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { ga[i].x = 7; bump(); i++; }
  CERASTES_CHECK(ga[0].x == 3);
  return 0;
}
