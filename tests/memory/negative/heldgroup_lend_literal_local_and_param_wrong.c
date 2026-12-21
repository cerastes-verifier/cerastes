// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_literal_local_and_param.c
// Pins: a check that the literal's first byte is 98 ('a' is 97): one check error
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: check at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

char get(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

char f(char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  const char *q = "abc";
  char a = get(q);
  char b = get(p);
  CERASTES_CHECK(a == 98);  // <- here
  (void)a;
  return b;
}

int main(void)
{
  return 0;
}
