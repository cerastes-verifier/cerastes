// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_end.c
// Pins: 0088 item 1a: one past s.x may equal &s.y: not below it for sure
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: one check error
#include <cerastes.h>

struct S {
  int x;
  int y;
};

void edge(void)
{
  struct S s = {1, 2};
  int *p = &s.x + 1;
  int *q = &s.y;
  CERASTES_CHECK(p < q);  // <- here
  (void)!p;
  (void)!q;
}
