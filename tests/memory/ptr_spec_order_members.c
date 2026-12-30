// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 7 as amended by record 0088 item 1c: in a check C's order holds, so `p < q` over two members of one structure (declared x, then y) verifies; the order the other way is reported (twin: negative/ptr_spec_order_members_reversed_wrong.c). The pointers are locals because the written `check(&gs.x < &gs.y)` is an integer constant the front end folds, refused at its C line (question 478)
// Until M4.8 this program was negative/ptr_spec_order_members_wrong.c, which expected a `check` error there; flipped by the owner's word (question 2201, 2026-12-29)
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
  *p = 0;
  *q = 0;
  return 0;
}
