// expect: error check @ L21
// mode: c23, c++20
// twin: tests/memory/heldgroup_alias_reads_kept_char_lit.c
// Pins: vacuity: a CERASTES_CHECK(false) in the branch after the kept lend fails, so the branch is satisfiable
// Pre-registered from record 0075 item 9 (Amended in S16) and table T-C1/T-C2 of S16, before any run of lane C's binary: check at the marked line, that error alone
#include <cerastes.h>
#include <stddef.h>

void keepr(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  (void)p;
}

void f(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  const char *q = "abc";
  if (p == q) {
    keepr(p);
    CERASTES_CHECK(false);  // <- here
  }
}

int main(void)
{
  return 0;
}
