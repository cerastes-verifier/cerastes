#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct s { int a; int b; };
void inc(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { *p = 9; }
int main(void)
{
  struct s x = {1, 2};
  struct s y = {3, 4};
  int c = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    inc(&(c ? &x : &y)->b);
    i = i + 1;
  }
  CERASTES_CHECK(y.b == 4); // wrong
  return x.a * 0;
}
