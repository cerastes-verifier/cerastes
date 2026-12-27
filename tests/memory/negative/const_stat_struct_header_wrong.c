// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_header.c
// Pins: `*p + hcfg.step[1]` is 6, not 5
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include "../headers/const_stat_struct_header.h"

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
  CERASTES_CHECK(v == 5);  // <- here
  return (r - r) + (v - 6);
}
