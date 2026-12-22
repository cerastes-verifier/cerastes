// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 671, C2: a CORRECT program the older text rejects: the same keeper in the branch that tested `p == q`, with nothing promised back
// Pre-registered from record 0075 item 9 (Amended in S16) and table T-C1/T-C2 of S16, before any run of lane C's binary: verifies in both modes (as today); the rule as filed (C2) reports `permission`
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
  }
}

int main(void)
{
  return 0;
}
