// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/heldgroup_alias_join.c
// Pins: the same program with a check of the literal's value after the join, where the alias is not known: one `check` error
// Pre-registered from record 0075 item 9 (Amended in S16) and table T-C1/T-C2 of S16, before any run of lane C's binary: check at the marked line, that error alone
#include <cerastes.h>
#include <stddef.h>

char get(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

char f(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  const char *q = "abc";
  char v = 0;
  if (p == q) {
    v = 1;
  }
  v = get(p);
  CERASTES_CHECK(v == 97);  // <- here
  return v;
}

int main(void)
{
  return 0;
}
