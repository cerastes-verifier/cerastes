// expect: error postcondition @ L20
// mode: c++20
// twin: tests/memory/struct_array_temporary_case.cpp
// Pins: M5b's question 1605: the label's value is the element's (5), so `x == 4` takes the default and the contract is wrong
// Pre-registered from records 0044 item 6 and 0063 item 14 before the test's first run
#include <cerastes.h>

struct T {
  int a[2];
};

int f(int x)
    CERASTES_REQUIRES(x == 4)
    CERASTES_ENSURES(r, r == 1)
{
  switch (x) {
    case T{{4, 5}}.a[1]:
      return 1;
    default:
      return 0;
  }
}
