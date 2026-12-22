// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 671, C2 (record 0075 item 9, Amended in S16; Audit Q's w8b): in the then-branch of `if (p == q)`, `q` a literal's, `p` is lent with the text of before question 668 and the read value is the literal's
// Pre-registered from record 0075 item 9 (Amended in S16) and table T-C1/T-C2 of S16, before any run of lane C's binary: verifies in both modes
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
    v = get(p);
    CERASTES_CHECK(v == 97);
  }
  return v;
}

int main(void)
{
  return 0;
}
