// expect: verified
// expect: native-ok
// mode: c23, c++20
// A const object can be read, lent to a function that reads it, and copied from: it is never written.
// Derived from tests/memory/const_obj_local_scalar.c, const_obj_local_array_loop.c, const_obj_local_copy.c and const_obj_param_copy.c.
// tag::source[]
#include <cerastes.h>

struct point { int x, y; };

int load(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{ return *p; }

int sum3(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 3) && a[0] == 1 && a[1] == 2 && a[2] == 3)
    CERASTES_ENSURES(r, cerastes_reads_range(a, 3) && r == 6)
{ return a[0] + a[1] + a[2]; }

int use(const int limit)
    CERASTES_ENSURES(r, r == limit)
{
  const int a[3] = {1, 2, 3};
  const struct point origin = {0, 0};
  struct point p = origin;       // a copy of a const structure is writable
  p.x = sum3(a);
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= s && s <= 3 * i)
  CERASTES_DECREASES(3 - i)
  for (; i < 3; i++) { s += a[i]; }
  CERASTES_CHECK(p.x == 6 && origin.x == 0 && s <= 9 && a[1] == 2);
  (void)(p.x + s);
  return load(&limit);           // the parameter's copy is const too
}
// end::source[]
