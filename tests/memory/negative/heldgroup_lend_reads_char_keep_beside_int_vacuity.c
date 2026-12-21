// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_reads_char_keep_beside_int.c
// Pins: vacuity: after the callee kept the read share a CERASTES_CHECK(false) must fail, so the state is satisfiable (the kept share is not taken from the literal's group)
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: check at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

void keepr(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  (void)p;
}

void f(const char *p, const int *r)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*r))
    CERASTES_ENSURES(cerastes_reads(*r))
{
  (void)"abc"[0];
  (void)r;
  keepr(p);
  CERASTES_CHECK(false);  // <- here
}

int main(void)
{
  return 0;
}
