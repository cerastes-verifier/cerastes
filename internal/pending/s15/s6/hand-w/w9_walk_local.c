#include <cerastes.h>
struct pt { int id; int count; };
int f(void)
{
  struct pt a[3] = {{1, 0}, {2, 0}, {3, 0}};
  struct pt *c = &a[0];
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a[i] && 0 <= i && i < 3)
  CERASTES_DECREASES(3 - i)
  while (i < 2) {
    c->count = 1;
    i++;
    c = &a[i];
  }
  return 0;
}
