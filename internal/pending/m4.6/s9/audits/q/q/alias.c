// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668, real alias (design 7): `f` is passed a pointer into a literal (`h`'s `q`), reads its own literal and lends `p` to `g`, which also reads a literal and gives the read share back; the literals may be one block
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
#include <cerastes.h>
#include <stddef.h>

char g(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  char d = "abc"[2];
  (void)d;
  return *p;
}

char f(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  char c = "abc"[1];
  (void)c;
  return g(p);
}

int h(void)
    CERASTES_ENSURES(r, r == 0)
{
  const char *q = "abc";
  char v = f(q);
  CERASTES_CHECK(v == 97);
  return v - 97;
}

int main(void)
{
  return 0;
}
