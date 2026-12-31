#include <cerastes.h>
#include <stddef.h>
struct one { const int x; int y; };
int main(void)
{
  struct one v[3] = {{1, 2}, {3, 4}, {5, 6}};
  struct one *c = v;
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3 && c == v)
  CERASTES_INVARIANT(cerastes_owns(c->y))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v[i].y = 9; if (i == 2) { c->y = 8; } i++; }
  CERASTES_CHECK(v[0].y == 2); // wrong
  return 0;
}
