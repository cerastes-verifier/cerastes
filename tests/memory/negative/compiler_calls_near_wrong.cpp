// expect: error check @ L26
// twin: tests/memory/compiler_calls_near.cpp
// Pins: 0076 item 8, question 838: the twin of compiler_calls_near.cpp: the mangled names that stay accepted are still verified.
#include <cerastes.h>

int memmove(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

namespace n
{
const int strlen = 3;

int memcpy(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
}  // namespace n

int main()
{
  int a = memmove(2) + n::memcpy(1) + n::strlen;
  CERASTES_CHECK(a == 7);  // <- here
  return a == 6 ? 0 : 1;
}
