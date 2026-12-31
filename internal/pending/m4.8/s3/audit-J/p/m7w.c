#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct T { int a; int b; long c; };
struct K { const int x; int y; int m[2]; };
int rd(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p) { return *p; }
int rdk(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, r == cerastes_old(*p)) { return *p; }
int peek(const struct T *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->a) { return p->a; }
int peekk(const struct K *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->m[0]) { return p->m[0]; }
int keepk(const struct K *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, r == cerastes_old(p->m[0])) { return p->m[0]; }
int keept(const struct T *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, r == cerastes_old(p->a)) { return p->a; }
void f(struct K *s) CERASTES_REQUIRES(cerastes_owns(*s)) CERASTES_ENSURES(cerastes_owns(*s))
{
  struct K *c = s;
  int t = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(cerastes_owns(*c))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { c->m[0] = i; t = peekk(c); CERASTES_CHECK(t == 0); /* wrong on the second iteration */ i++; }
  t = t * 0;
}
int main(void) { return 0; }
