#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct rec { char c; int k; };
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  char *r = NULL;
  struct rec *s = (struct rec *)malloc(sizeof(struct rec));
  if (s == NULL) {
    return -1;
  }
  s->c = 1;
  s->k = 1;
  r = &s->c;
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

int cerastes_s11_unit_char(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  char *p = (char *)malloc(n);
  free(p);
  return 0;
}
