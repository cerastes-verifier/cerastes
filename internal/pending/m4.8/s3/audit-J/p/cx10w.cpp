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
int main()
{
  S v[3] = {{1, 2}, {3, 4}, {5, 6}};
  S& r = v[0];
  int k = 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(1 <= k && k <= 4 && k == i + 1)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { if (k < 3) { v[k].a = 5; } r.a = 7; k = k + 1; i++; }
  CERASTES_CHECK(v[0].a == 1); // wrong
  return 0;
}
