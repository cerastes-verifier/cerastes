// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/heldgroup_alias_reads_int_ro.c
// Pins: C2, read-only global: the callee keeps the share in the branch that tested the alias: one `permission` error at the return
// Pre-registered from record 0075 item 9 (Amended in S16) and table T-C1/T-C2 of S16, before any run of lane C's binary: permission at the marked line, that error alone, no internal check
#include <cerastes.h>
#include <stddef.h>

static const int K[2] = {1, 2};

void keepr(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  (void)p;
}

int f(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  const int *k = K;
  if (p == k) {
    keepr(p);
  }
  return 0;  // <- here
}

int main(void)
{
  return 0;
}
