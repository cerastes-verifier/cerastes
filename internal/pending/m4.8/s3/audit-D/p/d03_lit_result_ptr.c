#include <cerastes.h>
#include <stddef.h>
int len(const char *s) CERASTES_REQUIRES(cerastes_string(s)) CERASTES_ENSURES(r, cerastes_string(s) && r >= 0);
void set(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p) && *p == 1) { *p = 1; }
int f(int *p, int *q, int c) CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*q))
{
  int *t = p;
  if (c) { t = q; }
  int k = len("ab");
  set(t);
  return k;
}
