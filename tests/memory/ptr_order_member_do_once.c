// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0088 items 1c and 1d: the invariant of a `do { } while (0)` is classified like any invariant: a positive ordering says one array, a negated one (`!!`) has C's order of two members
// Pre-registered from record 0088 items 1c and 1d, before any run of the file (M4.8 session 1, test-mutator-H-3): verifies
#include <cerastes.h>

struct S {
  int x;
  int y;
};

int once(void)
{
  struct S s = {1, 2};
  int a[3] = {1, 2, 3};
  int *p = &s.x;
  int *q = &s.y;
  int *b = a;
  int *w = a + 1;
  int n = 0;
  CERASTES_INVARIANT(b <= w)
  CERASTES_INVARIANT(!!(p < q))
  do {
    n += 1;
  } while (0);
  (void)!p;
  (void)!q;
  (void)!b;
  (void)!w;
  return n;
}
