#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct pair { int a; int b; };
struct outer { struct pair in; int z; };
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  struct outer *s = (struct outer *)malloc(sizeof(struct outer));
  if (s == NULL) {
    return -1;
  }
  s->in.a = 1;
  s->in.b = 1;
  s->z = 1;
  int *r = &s->in.b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    i++;
  }
  free(s);
  return 0;
}

int cerastes_s11_unit_int(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
