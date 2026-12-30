// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/ptr_spec_order_members.c
// Pins: record 0088 item 1a and 1c: two members of one structure are ordered as they are declared, so `q < p` in a check is reported
// Pre-registered from record 0088 item 1, before any run of a build with Part P: one `check` error at the marked line
#include <cerastes.h>

struct G {
  int x;
  int y;
};

struct G gs;

int main(void)
{
  int *p = &gs.x;
  int *q = &gs.y;
  CERASTES_CHECK(p < q);
  CERASTES_CHECK(q < p);  // <- here
  *p = 0;
  *q = 0;
  return 0;
}
