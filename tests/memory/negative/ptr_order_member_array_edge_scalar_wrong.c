// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_array.c
// Pins: 0088 item 1a: the edge of a scalar before an array
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: one check error
#include <cerastes.h>

struct A {
  int a[3];
  int n;
};

struct B {
  int n;
  int a[3];
};

void arrays(void)
{
  struct A s = {{1, 2, 3}, 4};
  struct B t = {4, {1, 2, 3}};
  CERASTES_CHECK(&t.n + 1 < &t.a[0]);  // <- here
  s.n += 0;
  t.n += 0;
}
