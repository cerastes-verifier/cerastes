#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct two { long a; long long b; };
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(res, res == 0 || res == -1)
{
  long *p = (long *)malloc(n * sizeof(long));
  if (p == NULL) { return -1; }
  struct two *s = (struct two *)malloc(sizeof(struct two));
  if (s == NULL) { free(p); return -1; }
  s->a = 1; s->b = 1; p[0] = 1;
  long *r = &s->a;
  long long *t = &s->b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (i == 0 || (*r == 9 && *t == 9 && p[0] == 9)))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    *t = 9;
    p[0] = 9;
    i++;
  }
  CERASTES_CHECK(s->a == 9 && s->b == 9 && p[0] == 9);
  free(s);
  free(p);
  return 0;
}
