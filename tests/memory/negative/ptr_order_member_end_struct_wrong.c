// expect: error check @ L28
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_nested.c
// Pins: 0088 item 1a, the edge for a member that is itself a structure: one past t.a may equal &t.b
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
  struct Two t = {{1, 2}, {3, 4}};
  struct In *pa = &t.a;
  struct In *pb = &t.b;
  CERASTES_CHECK(pa + 1 < pb);  // <- here
  (void)!pa;
  (void)!pb;
  t.a.u += 0;
}
