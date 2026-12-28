// expect: error postcondition @ L35
// mode: c++20
// twin: tests/memory/const_stat_constant_front_end_made.cpp
// Pins: record 0020, question 1614, and record 0078 item 5: the second member of the `static const` structure is 0, as written, so the sum is 1 and not 2
#include <cerastes.h>

namespace local_name
{
int f()
    CERASTES_ENSURES(r, r == 2)
{
  static const int k = (int)sizeof(char[2]);
  return k;
}
}

namespace local_addr
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  static constexpr int k = (int)sizeof(char[2]) - 2;
  const int* p = &k;
  return *p;
}
}

namespace local_struct
{
struct S { int x; int y; };
int f()
    CERASTES_ENSURES(r, r == 2)
{
  static const S g = {1, (int)sizeof(char[2]) - 2};
  return g.x + g.y;  // <- here
}
}

namespace local_array_member
{
struct S { int a[2]; };
int f()
    CERASTES_ENSURES(r, r == 2)
{
  static const S g = {{(int)sizeof(char[2]), 0}};
  return g.a[0] + g.a[1];
}
}

namespace global_struct
{
struct S { int x; int y; };
constexpr S g = {2, 0};
static_assert(g.x == 2 && g.y == 0);
int f()
    CERASTES_ENSURES(r, r == 2)
{
  const S* p = &g;
  return g.x + p->y;
}
}

namespace case_label
{
struct S { int x; };
constexpr S g = {2};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  switch (n * 0 + 2)
  {
  case g.x:
    return 2;
  default:
    return 0;
  }
}
}
