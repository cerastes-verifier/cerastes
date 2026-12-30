// expect: error check @ L14
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_unrelated.c
// Pins: 0088 item 1e: two complete objects are not ordered by a statement
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: one check error
#include <cerastes.h>

void unrelated(void)
{
  int u = 0;
  int v = 0;
  int *p = &u;
  int *q = &v;
  CERASTES_CHECK(p < q);  // <- here
  (void)!p;
  (void)!q;
}
