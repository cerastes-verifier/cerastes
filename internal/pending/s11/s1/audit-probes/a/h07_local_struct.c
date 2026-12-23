#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct pair { int a; int b; };
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(res, res == 5)
{
  struct pair loc;
  loc.a = 0; loc.b = 0;
  int *r = &loc.b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (i == 0 || loc.b == 5))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 5;
    loc.a = i;
    i++;
  }
  return loc.b;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
