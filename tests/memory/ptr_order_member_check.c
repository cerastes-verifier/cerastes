// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 1c: in a check C's order holds: as declared, under a negation, under || and in the condition of ?:
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: verifies
#include <cerastes.h>
struct S {
  int x;
  int y;
};

void checks(void)
{
  struct S s = {1, 2};
  int *p = &s.x;
  int *q = &s.y;
  CERASTES_CHECK(p < q);
  CERASTES_CHECK(p <= q);
  CERASTES_CHECK(q > p);
  CERASTES_CHECK(q >= p);
  CERASTES_CHECK(!(q < p));
  CERASTES_CHECK(!(q <= p));
  CERASTES_CHECK(!(p > q));
  CERASTES_CHECK(!(p >= q));
  CERASTES_CHECK(p < q || false);
  CERASTES_CHECK(q < p || p < q);
  CERASTES_CHECK((p < q) ? true : false);
  CERASTES_CHECK((q < p) ? false : true);
  *p = 0;
  *q = 0;
}
