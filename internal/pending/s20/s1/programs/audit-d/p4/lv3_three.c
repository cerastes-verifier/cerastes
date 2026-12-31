// time
#include <cerastes.h>
struct B { int a; int b; int c; };
int tail(void)
{
  struct B v[4] = {{0, 1, 2}, {0, 1, 2}, {0, 1, 2}, {0, 1, 2}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { v[i].a = i; v[i].b = i; v[i].c = i; i++; }
  i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { v[i].a = i; v[i].b = i; v[i].c = i; i++; }
  i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { v[i].a = i; v[i].b = i; v[i].c = i; i++; }
  return 0;
}
