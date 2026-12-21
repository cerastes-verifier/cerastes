// expect: error postcondition @ L21
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_owns_to_reads_int_lit.c
// Pins: the function promises `r == 5` of what the callee returned (it returns `*p`): one postcondition error at the return
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: postcondition at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p) && r == 5)
{
  (void)"abc"[0];
  return get(p);  // <- here
}

int main(void)
{
  return 0;
}
