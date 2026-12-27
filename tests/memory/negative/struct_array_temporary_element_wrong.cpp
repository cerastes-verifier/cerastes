// expect: error postcondition @ L17
// mode: c++20
// twin: tests/memory/struct_array_temporary_element.cpp
// Pins: 0063 item 14: the value of the element is the one the braces write: the contract is one too small
// Pre-registered from records 0044 item 6 and 0063 items 13 and 14 before the test's first run
#include <cerastes.h>

struct S {
  int a[2];
  int n;
};

int pick(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
    CERASTES_ENSURES(r, r == i)
{
  return S{{1, 2}, 3}.a[i];
}
