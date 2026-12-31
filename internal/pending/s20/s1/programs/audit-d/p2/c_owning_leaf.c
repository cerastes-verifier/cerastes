// right
#include <cerastes.h>
struct O { int x; int *p; };
#include <stdlib.h>
int tail(void)
{
  struct O v[3] = {{0, NULL}, {0, NULL}, {0, NULL}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v[i].x = 7; v[i].p = NULL; i++; }
  CERASTES_CHECK(v[0].x == 0 && v[0].p == NULL);
  return 0;
}
