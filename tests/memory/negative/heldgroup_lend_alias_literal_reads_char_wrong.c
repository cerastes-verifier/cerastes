// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_alias_literal_reads_char.c
// Pins: the real-alias program with a check that the byte read through the aliased pointer is 98 ('a' is 97): one check error
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: check at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

char g(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  (void)"abc"[2];
  return *p;
}

char f(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  (void)"abc"[1];
  return g(p);
}

int h(void)
    CERASTES_ENSURES(r, r == 0)
{
  const char *q = "abc";
  char v = f(q);
  CERASTES_CHECK(v == 98);  // <- here
  return v - 97;
}

int main(void)
{
  return 0;
}
