// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0078 item 2: a C++ `case` value may name a frozen local whose address is taken (its value cannot change)
// Pre-registered from record 0078 item 2 (Part L), before any run: verified (C++20)
#include <cerastes.h>

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int pick(int a)
    CERASTES_ENSURES(r, (a == 5 && r == 5) || (a == 6 && r == 0) || r == 0)
{
  const int k = 5;
  const int *q = &k;
  switch (a) {
  case k:
    return get(q);
  case k + 1:
    return 0;
  default:
    return 0;
  }
}
