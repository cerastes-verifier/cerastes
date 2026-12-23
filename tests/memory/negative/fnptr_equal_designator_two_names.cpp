// expect: error check @ L32
// mode: c++20
// twin: tests/memory/fnptr_equal_designator_two_names.cpp
// Pins: record 0076 item 2: the same: that the two names are two pointers is not provable
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

namespace a {
extern "C" int cf(int x);
int f(int x)
{
  return x;
}
}

namespace b {
extern "C" int cf(int x);
}

extern "C" int cf(int x)
{
  return x;
}

using a::f;

int use()
{
  int (*p)(int) = a::cf;
  int (*q)(int) = b::cf;
  CERASTES_CHECK(p != q);  // <- here
  return p == q ? 0 : 1;
}
