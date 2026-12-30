// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 1a: two members of one nested structure are ordered; members of two parents inside one object are neither ordered nor unordered (code is right for both answers)
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: verifies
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
  struct In *pa = &t.a;
  struct In *pb = &t.b;
  int r = 0;
  CERASTES_CHECK(&s.in.u < &s.in.v);
  CERASTES_CHECK(&t.b.v > &t.b.u);
  CERASTES_CHECK(pa < pb);
  if (&s.in.v < &s.w) {
    r = 1;
  }
  else {
    r = 2;
  }
  CERASTES_CHECK(r == 1 || r == 2);
  (void)!pa;
  (void)!pb;
  (void)!r;
}
