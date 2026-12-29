#include <cerastes.h>
struct k { int id; };
int f(void)
{
  struct k a[2] = {{1}, {2}};
  struct k *c = &a[0];
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a[0] && 0 <= i && i < 2)
  CERASTES_DECREASES(2 - i)
  while (i < 1) {
    c->id = 7;
    i++;
  }
  return 0;
}
