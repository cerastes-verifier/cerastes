#include <cerastes.h>
#include <stddef.h>
struct Q {
  int n;
  int a[3];
};
void sq(struct Q *)
{
  (void)0;
}
void ok(struct Q *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  struct Q v[2] = {{0, {0, 0, 0}}, {0, {0, 0, 0}}};
  sq(&p[i]);
  sq(p + i);
  sq(&v[1]);
  sq(&v[2]);
}
void bad(struct Q *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  sq(&p[n]);
}
