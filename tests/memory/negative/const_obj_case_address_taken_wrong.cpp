// expect: error postcondition @ L17
// mode: c++20
// twin: tests/memory/const_obj_case_address_taken.cpp
// Pins: a `case` on a frozen local: the `default` branch returns 0, not the local's value
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>

int case_cell(int a)
    CERASTES_ENSURES(r, r == 5)
{
  const int k = 5;
  const int *q = &k;
  switch (a) {
  case k:
    return *q;
  default:
    return 0;  // <- here
  }
}
