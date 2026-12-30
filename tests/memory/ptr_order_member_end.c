// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 1a, the edge: one past the earlier member against the later one at offset 0 is undecided (padding), so code must be right for both answers; one past against a later offset is decided
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: verifies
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
  int r = 0;
  if (p < q) {
    r = 1;
  }
  else {
    r = 2;
  }
  CERASTES_CHECK(r == 1 || r == 2);
  CERASTES_CHECK((p < q) == (q > p));
  CERASTES_CHECK(&s.x + 1 < &s.y + 1);
  CERASTES_CHECK(&s.x < &s.y + 1);
  (void)!r;
}
