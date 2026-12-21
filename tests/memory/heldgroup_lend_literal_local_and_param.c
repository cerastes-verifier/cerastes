// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668 and 670 (the pointer local that stays out): `q` initialized from a literal and lent beside `p`, a parameter's `reads` cell, in one function (q keeps its current text, p takes its own amount)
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
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  const char *q = "abc";
  char a = get(q);
  char b = get(p);
  CERASTES_CHECK(a == 97);
  (void)a;
  CERASTES_CHECK(b == *p);
  return b;
}

int main(void)
{
  return 0;
}
