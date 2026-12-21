// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668 (design c3): the caller owns a `char` cell and lends it as `reads` beside a literal (liveness, value and flag amounts of the group's field)
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
#include <cerastes.h>
#include <stddef.h>

char get(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

char f(char *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p) && r == *p)
{
  (void)"abc"[0];
  char v = get(p);
  CERASTES_CHECK(v == *p);
  return v;
}

int main(void)
{
  return 0;
}
