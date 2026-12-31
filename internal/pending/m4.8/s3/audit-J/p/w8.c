#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct ga { int a[2]; };
struct ga gs = {{1, 2}};
void inc(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 0) CERASTES_ENSURES(cerastes_owns_range(p, n)) { p[0] = 9; }
void f(void) CERASTES_REQUIRES(cerastes_owns(gs.a) && gs.a[0] == 1) CERASTES_ENSURES(cerastes_owns(gs.a))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { inc(gs.a, 2); i++; }
  CERASTES_CHECK(gs.a[0] == 1); // wrong
}
int main(void) { return 0; }
