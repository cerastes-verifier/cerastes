#include <cerastes.h>
#include <stddef.h>
struct one { const int x; int y; };
struct S { int a[3]; int b[3]; };
static struct S gs = {{1, 2, 3}, {4, 5, 6}};
int rd(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p) { return *p; }
void eat(const int *p) CERASTES_REQUIRES(cerastes_reads(*p));
void f(struct one *q)
    CERASTES_REQUIRES(cerastes_owns(gs.a) && cerastes_reads(gs.b) && cerastes_reads(*q) && gs.b[0] == 4)
    CERASTES_ENSURES(cerastes_owns(gs.a) && cerastes_reads(gs.b) && cerastes_reads(*q))
{
  struct one *c = q;
  int i = 0;
  int t = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(gs.b[0] == 5 || cerastes_owns(*c)) // wrong: the clause claims `*c`
  CERASTES_DECREASES(3 - i)
  while (i < 3) { gs.a[i] = rd(&gs.b[i]); t = rd(&c->x); i++; }
  t = t * 0;
}
int main(void) { return 0; }
