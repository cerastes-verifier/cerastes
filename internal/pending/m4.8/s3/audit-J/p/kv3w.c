#include <cerastes.h>
#include <stddef.h>
struct one { const int x; int y; };
void poke(struct one *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { p->y = 5; }
int main(void)
{
  struct one a = {3, 4};
  struct one b = {5, 6};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { poke(i == 0 ? &a : &b); i++; }
  CERASTES_CHECK(a.y == 4); // wrong
  CERASTES_CHECK(b.y == 6); // wrong
  return 0;
}
