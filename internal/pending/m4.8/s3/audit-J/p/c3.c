#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct one { const int x; int y; };
void f(struct one **pq) CERASTES_REQUIRES(cerastes_owns(*pq) && *pq != NULL) CERASTES_ENSURES(cerastes_owns(*pq))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(cerastes_owns(**pq))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
}
int main(void) { return 0; }
