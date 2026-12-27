// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `static const` scalar locals, one that is only named (its uses fold) and one whose address is taken (a block of the function's)
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>


static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int plain(void)
    CERASTES_ENSURES(r, r == 9)
{
  static const int k = 9;
  return k;
}

int through(void)
    CERASTES_ENSURES(r, r == 24)
{
  static const int k = 12;
  const int *p = &k;
  return *p + get(&k);
}

int main(void)
{
  int a = plain();
  int b = through();
  CERASTES_CHECK(a == 9 && b == 24);
  (void)(a + b);
  return 0;
}
