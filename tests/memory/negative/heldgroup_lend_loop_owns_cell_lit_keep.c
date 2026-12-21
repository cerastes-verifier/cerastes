// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_loop_owns_cell_lit.c
// Pins: the callee keeps the cell in an iteration: the iteration ends without owning `*p` (one permission error at the loop body's closing brace, as heldgroup_loop_consume.c)
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: permission at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

void keep(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  (void)p;
}

void f(int *p, int n)
    CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  (void)"abc"[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    keep(p);
    i++;
  }  // <- here
}

int main(void)
{
  return 0;
}
