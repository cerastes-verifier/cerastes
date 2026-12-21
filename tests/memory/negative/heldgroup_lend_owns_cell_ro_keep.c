// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_owns_cell_ro.c
// Pins: the callee keeps the cell beside a const array: one permission error at the closing brace
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: permission at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

static const int K[2] = {1, 2};

void keep(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  (void)p;
}

void f(int *p, int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  (void)K[i];
  keep(p);
}  // <- here

int main(void)
{
  return 0;
}
