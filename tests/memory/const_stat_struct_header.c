// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 841 (record 0076 item 8): a header's contract reads an integer member of a header's `static const` structure (its value), while this file takes its address
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include "headers/const_stat_struct_header.h"

int measure(void)
{
  return 1;
}

int holder(void)
    CERASTES_ENSURES(r, r == 6)
{
  const int *p = &hcfg.limit;
  return *p + hcfg.step[1];
}

int main(void)
{
  int r = measure();
  int v = holder();
  CERASTES_CHECK(r <= hcfg.limit && v == 6 && hcfg.on);
  return (r - r) + (v - 6);
}
