// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_alias_literal_reads_char.c
// Pins: the callee stores through its `reads(*p)` parameter, which `f` may alias to a literal: one permission error at the store, in the callee
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: permission at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

void put(char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  *p = 'x';  // <- here
}

void f(char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  (void)"abc"[1];
  put(p);
}

int main(void)
{
  return 0;
}
