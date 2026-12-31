#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct ga { int a[2]; int b[2]; };
struct ga gs = {{1, 2}, {3, 4}};
void inc(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { *p = 9; }
void f(int *q) CERASTES_REQUIRES(cerastes_owns(gs.a) && gs.a[0] == 1 && q == gs.a) CERASTES_ENSURES(cerastes_owns(gs.a))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { inc(&q[0]); i++; }
  CERASTES_CHECK(gs.a[0] == 1); // wrong
}
int main(void) { return 0; }
