#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct s { int a; int b; };
void inc(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { *p = 9; }
int main(void)
{
  struct s v[3] = {{1, 2}, {3, 4}, {5, 6}};
  int c = 0;
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v[i].a = 7;
    inc(&v[c ? 1 : 0].a);
    i = i + 1;
  }
  CERASTES_CHECK(v[0].a == 1); // wrong
  return 0;
}
