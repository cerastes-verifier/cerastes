// expect: error out-of-bounds @ L17
// mode: c++20
// twin: tests/memory/struct_array_temporary_element.cpp
// Pins: 0063 item 13: an element of a braced temporary's array member has one `out-of-bounds` obligation: the index may equal the length
// Pre-registered from records 0044 item 6 and 0063 item 13 before the test's first run
#include <cerastes.h>

struct S {
  int a[2];
  int n;
};

int pick(int i)
    CERASTES_REQUIRES(0 <= i && i <= 2)
    CERASTES_ENSURES(r, r > 0)
{
  return S{{1, 2}, 3}.a[i];
}
