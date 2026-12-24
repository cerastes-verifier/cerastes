// expect: error check @ L25
// twin: tests/memory/reserved_name_mangled.cpp
// Pins: 0076 item 8, question 836: the twin of reserved_name_mangled.cpp.
#include <cerastes.h>

namespace n {
int __v = 1;

int __first(int x)
  CERASTES_ENSURES(r, r == x)
{
  return x;
}
}

int __second(int x)
  CERASTES_ENSURES(r, r == x)
{
  return x;
}

int main()
{
  int a = n::__first(1) + __second(2);
  CERASTES_CHECK(a == 4);  // <- here
  return a == 4 ? 0 : 1;
}
