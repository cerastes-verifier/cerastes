// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_nested.c
// Pins: 0088 item 1a: two parents: the negation is undecided too
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: one check error
#include <cerastes.h>

struct In {
  int u;
  int v;
};

struct Out {
  struct In in;
  int w;
};

struct Two {
  struct In a;
  struct In b;
};

void nested(void)
{
  struct Out s = {{1, 2}, 3};
  struct Two t = {{1, 2}, {3, 4}};
  CERASTES_CHECK(!(&s.in.v < &s.w));  // <- here
  s.w += 0;
  t.a.u += 0;
}
