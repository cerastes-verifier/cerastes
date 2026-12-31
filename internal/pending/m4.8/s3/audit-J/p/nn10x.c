#include <cerastes.h>
#include <stddef.h>
struct S { int a[3]; int b[3]; };
static struct S gs = {{1, 2, 3}, {4, 5, 6}};
int rd(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p) { return *p; }
void eat(const int *p) CERASTES_REQUIRES(cerastes_reads(*p));
void f(void)
    CERASTES_REQUIRES(cerastes_owns(gs.a) && cerastes_reads(gs.b))
    CERASTES_ENSURES(cerastes_owns(gs.a) && cerastes_reads(gs.b))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { gs.a[i] = rd(&gs.b[i]); eat(&gs.b[1]); i++; }
} // wrong: a share of gs.b was kept
int main(void) { return 0; }
