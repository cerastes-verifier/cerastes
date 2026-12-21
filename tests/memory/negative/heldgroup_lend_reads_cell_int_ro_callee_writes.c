// expect: error permission @ L15
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_reads_cell_int_ro.c
// Pins: the callee stores through its `reads(*p)` int parameter, while `f` holds a const array and lends its `reads(*p)` int cell: one permission error at the store, in the callee
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: permission at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {5, 6, 7};

void put(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  *p = 1;  // <- here
}

void f(int *p, int i)
    CERASTES_REQUIRES(0 <= i && i < 3 && cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  (void)K[i];
  put(p);
}

int main(void)
{
  return 0;
}
