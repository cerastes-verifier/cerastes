// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 7: the guard reads a member of a global that the contract owns
#include <cerastes.h>
#include <stdlib.h>
struct G { int flag; };
struct G g;
void f(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g.flag == 1)
    CERASTES_ENSURES(cerastes_owns(g))
{
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return;
  }
  *q = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(g.flag == 0 || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(q);
}
int main(void)
{
  g.flag = 1;
  f();
  return 0;
}
