// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 1a: an array member beside a scalar: by member index everywhere but at the edge (the lower member one past its end and the other at offset 0)
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: verifies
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
  CERASTES_CHECK(&s.a[0] < &s.n);
  CERASTES_CHECK(&s.a[2] < &s.n);
  CERASTES_CHECK(s.a + 3 < &s.n + 1);
  CERASTES_CHECK(&s.n > &s.a[2]);
  CERASTES_CHECK(&t.n < &t.a[0]);
  CERASTES_CHECK(&t.n + 1 < &t.a[1]);
  CERASTES_CHECK(&t.a[0] > &t.n);
  s.n += 0;
  t.n += 0;
}
