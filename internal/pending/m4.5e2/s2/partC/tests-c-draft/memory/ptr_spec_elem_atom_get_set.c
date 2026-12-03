// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 9 (S52 (b)): `owns(p[i])` is the range of one element at offset `i`: a setter and a getter on one element with the index a parameter, and a caller that owns the whole range and lends element 2
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: verifies
#include <cerastes.h>

void set_at(int *p, int i, int v)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(cerastes_owns(p[i]) && p[i] == v)
{
  p[i] = v;
}

int get_at(int *p, int i)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(r, cerastes_owns(p[i]) && r == p[i])
{
  return p[i];
}

int use(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(q, n) && r == 5)
{
  (void)n;
  set_at(q, 2, 5);
  return get_at(q, 2);
}
