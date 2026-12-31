#include <cerastes.h>
#include <cstddef>
#include <cstdlib>
struct S { int a; int b; };
struct K { const int x; int y; };
struct A { int a[3]; int b[3]; };
void inc(int& p) CERASTES_REQUIRES(cerastes_owns(p)) CERASTES_ENSURES(cerastes_owns(p)) { p = 9; }
void poke(K& p) CERASTES_REQUIRES(cerastes_owns(p)) CERASTES_ENSURES(cerastes_owns(p)) { p.y = 9; }
void look(const int& p) CERASTES_REQUIRES(cerastes_reads(p)) CERASTES_ENSURES(cerastes_reads(p));
void eat(const int& p) CERASTES_REQUIRES(cerastes_reads(p));
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
void f(K& q, const int* w) CERASTES_REQUIRES(cerastes_reads(q) && cerastes_reads(*w) && *w == 1) CERASTES_ENSURES(cerastes_reads(q) && cerastes_reads(*w))
{
  K* c = &q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(*w == 0 || cerastes_owns(*c))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {  i++; }
}
int main() { return 0; }
