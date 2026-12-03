// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 7: p + i and &p[i] as values in an ensures, after the range atom (the atom's clause comes first, so the null and bound rows of p + i hold under it), and the caller's check of the substituted value over a local array (a + 1, a + 3 one past the end); at_bounded is the bodiless declaration whose contract the twin ptr_spec_result_add_bound_wrong.c weakens to 0 <= i alone (its contract is read once a caller calls it)
// Pre-registered from record 0065 item 7 (Part C), before any run: verifies
#include <cerastes.h>

int *at(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + i)
{
  (void)n;
  return p + i;
}

int *addr(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == &p[i])
{
  (void)n;
  return &p[i];
}

int *at_bounded(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + i);

void use(void)
{
  int a[3] = {1, 2, 3};
  int *e = at(a, 3, 1);
  int *f = addr(a, 3, 3);
  int *g = at_bounded(a, 3, 2);
  CERASTES_CHECK(e == a + 1);
  CERASTES_CHECK(f == a + 3);
  (void)e;
  (void)f;
  (void)g;
}
