// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/lit_reads_star_param_pointer_local.c
// Pins: the same program with the check of what f read changed to 98 (the read is 97): check at the check
// Pre-registered from record 0075 item 10 ((k), session 6 pins of the re-read FIX5's issue 2, question 640), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
int f(const char *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(r, cerastes_reads(*s) && r == *s)
{
  return *s;
}

int h(void)
    CERASTES_ENSURES(r, r == 0)
{
  const char *q = "abc";
  int v = f(q);
  CERASTES_CHECK(v == 98);  // <- here
  return v - 97;
}
