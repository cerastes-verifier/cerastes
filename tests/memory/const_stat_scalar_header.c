// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (question 841) beside record 0078 item 4: a header's contract names a `static const` by name (its value), while this file takes its address
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include "headers/const_stat_scalar_header.h"

int holder(void)
    CERASTES_ENSURES(r, r == 4)
{
  const int *p = &limit;
  return *p;
}

int main(void)
{
  int r = measure();
  int v = holder();
  CERASTES_CHECK(r <= limit && v == 4);
  (void)(r + v);
  return 0;
}
