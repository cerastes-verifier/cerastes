#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int f(void)
    CERASTES_ENSURES(res, res == 0)
{
  char buf[8];
  char *w = buf;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 8 && w == buf + i)
  CERASTES_DECREASES(8 - i)
  while (i < 8) {
    *w = 'x';
    w++;
    i++;
  }
  return 0;
}
int g(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  char *p = (char *)malloc(n * sizeof(char));
  free(p);
  return 0;
}
