// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/heldgroup_alias_reads_char_lit.c
// Pins: C2 (Audit Q's w8k): the callee keeps the share in the branch that tested the alias: one `permission` error at the return (the own amount ends in the internal check, exit 3)
// Pre-registered from record 0075 item 9 (Amended in S16) and table T-C1/T-C2 of S16, before any run of lane C's binary: permission at the marked line, that error alone, no internal check
#include <cerastes.h>
#include <stddef.h>

void keepr(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  (void)p;
}

char f(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  const char *q = "abc";
  if (p == q) {
    keepr(p);
  }
  return 0;  // <- here
}

int main(void)
{
  return 0;
}
