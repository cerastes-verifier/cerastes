#include <cerastes.h>
#include <stdlib.h>
struct pt { int x; int y; };
int probe(struct pt *s, int n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= n && n <= 10 && s->x == 7)
    CERASTES_ENSURES(r, cerastes_owns_block(s) && s->x == 7 && 0 <= r && r <= 10)
{
  s->x = 8;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      return i;
    }
    i++;
  }
  s->x = 7;
  return 0;
}
