// expect: error check @ L32
// mode: c23, c++20
// twin: tests/memory/const_mem_forall_global.c
// Pins: the twin: `main` asks one element more than the values hold. `cerastes_forall` over the array member of a global and of a pointee beside a `const` member: a caller, a loop and `main` (the program the lint's count of rows was made on)
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct s { const int n; int items[4]; };
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
void setb(struct s *p, int i, int v)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= p->n && p->n <= 4 && 0 <= i && i < 4 && v >= 0)
    CERASTES_REQUIRES(cerastes_forall(nonneg, p->items, p->n))
    CERASTES_ENSURES(cerastes_owns(*p) && p->n == cerastes_old(p->n) && cerastes_forall(nonneg, p->items, p->n))
{ p->items[i] = v; }
// internal linkage: in C++ `main` does not know the initial value of a global that another unit can name
static struct s g = {3, {1, 2, 3, -4}};
void use_g(void)
    CERASTES_REQUIRES(cerastes_owns(g) && 0 <= g.n && g.n <= 4 && cerastes_forall(nonneg, g.items, g.n))
    CERASTES_ENSURES(cerastes_owns(g) && g.n == cerastes_old(g.n) && cerastes_forall(nonneg, g.items, g.n))
{ setb(&g, 0, 7); CERASTES_CHECK(cerastes_forall(nonneg, g.items, g.n)); }
void loop_g(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g.n == 3 && cerastes_forall(nonneg, g.items, g.n))
    CERASTES_ENSURES(cerastes_owns(g) && g.n == 3 && cerastes_forall(nonneg, g.items, g.n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(nonneg, g.items, g.n))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { g.items[i] = 5; i = i + 1; } }
int main(void)
{ CERASTES_CHECK(cerastes_forall(nonneg, g.items, g.n));
  loop_g();
  CERASTES_CHECK(cerastes_forall(nonneg, g.items, 4));  // <- here
  return 0; }
