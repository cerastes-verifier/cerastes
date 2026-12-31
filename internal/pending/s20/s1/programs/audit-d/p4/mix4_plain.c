// time: four leaves of four scalar types (four Viper fields)
#include <cerastes.h>
struct B { int a; unsigned b; long c; char d; };
int tail(void)
{
  struct B v[4] = {{0, 1, 2, 3}, {0, 1, 2, 3}, {0, 1, 2, 3}, {0, 1, 2, 3}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { v[i].a = 1; v[i].b = 1; v[i].c = 1; v[i].d = 1; i++; }
  return 0;
}
