// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_owns_cell_int_lit.c
// Pins: the caller holds only `reads(*p)` and the callee needs `owns(*p)`: one permission error at the call (Audit-style d2)
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: permission at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 7;
}

void f(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  (void)"abc"[0];
  set(p);  // <- here
}

int main(void)
{
  return 0;
}
