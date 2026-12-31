#include <cerastes.h>
#include <stddef.h>
struct T { int n; int a[3]; };
int len(const char *s) CERASTES_REQUIRES(cerastes_string(s)) CERASTES_ENSURES(r, cerastes_string(s) && r >= 0);
void set(struct T *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p) && p->n == 1) { p->n = 1; }
int f(struct T *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && p->n == 1)
{
  int c = len("ab");
  set(p);
  return c;
}
