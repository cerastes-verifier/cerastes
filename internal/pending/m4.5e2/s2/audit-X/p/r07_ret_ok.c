#include <cerastes.h>
#include <stddef.h>
struct P {
  int x;
  int y;
};
void sink(struct P *)
{
  (void)0;
}
struct P *nul(void)
{
  return NULL;
}
struct P *self(struct P *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, cerastes_live(p) && r == p)
{
  return p;
}
struct P *via(struct P *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, cerastes_live(p))
{
  return self(p);
}
struct P *several(struct P *p, int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  if (k == 0) {
    return &p[0];
  } else if (k == 1) {
    return p;
  } else if (k == 2) {
    return n > 5 ? &p[0] : NULL;
  }
  switch (k) {
  case 3:
    return p + (n - 1);
  default:
    break;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == k) {
      return &p[i];
    }
    i = i + 1;
  }
  struct P *q = &p[0];
  return q;
}
