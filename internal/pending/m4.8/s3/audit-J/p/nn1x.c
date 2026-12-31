#include <cerastes.h>
#include <stddef.h>
struct one { const int x; int y; };
int main(void)
{
  struct one v[3] = {{1, 2}, {3, 4}, {5, 6}};
  struct one a = {3, 4};
  struct one *c = &a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_owns(*c))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    int j = 1;
    CERASTES_INVARIANT(1 <= j && j <= 3)
    CERASTES_INVARIANT(cerastes_owns(*c))
    CERASTES_DECREASES(3 - j)
    while (j < 3) { v[j].y = i; c->y = j; c = &v[0]; j++; }
    i++;
  }
  CERASTES_CHECK(v[0].y == 2); // wrong
  return 0;
}
