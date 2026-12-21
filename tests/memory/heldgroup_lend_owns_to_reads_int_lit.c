// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668 (design c2): the caller owns `*p` and lends it as `reads` to a callee that reads it, beside a literal (the liveness amount is the one that was inflated)
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
#include <cerastes.h>
#include <stddef.h>

int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p) && r == *p)
{
  (void)"abc"[0];
  return get(p);
}

int main(void)
{
  return 0;
}
