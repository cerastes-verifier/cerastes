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
void f(struct T *s) CERASTES_REQUIRES(cerastes_owns(*s) && 0 <= s->a && s->a <= 100) CERASTES_ENSURES(cerastes_owns(*s))
{
  long c0 = s->c;
  CERASTES_INVARIANT(0 <= s->a && s->a <= 100)
  CERASTES_DECREASES(s->a)
  do { if (s->a == 0) { break; } s->a = s->a - 1; s->c = 5; } while (peek(s) > 0 && rd(&s->b) == rd(&s->b));
  CERASTES_CHECK(s->c == c0); // wrong
}
int main(void) { return 0; }
