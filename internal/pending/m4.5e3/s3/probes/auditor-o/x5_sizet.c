#include <cerastes.h>
#include <stddef.h>
struct P { unsigned char c; signed char d; };
CERASTES_PURE bool kept(size_t k, const struct P *p, size_t m)
{
  return !(k < m) || p[k].c == cerastes_old(p[k].c);
}
void good(struct P *p, size_t n)
    CERASTES_REQUIRES(n < 1000 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(kept, p, n))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= n && cerastes_forall(kept, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].d = 1; i = i + 1; }
}
void bad(struct P *p, size_t n)
    CERASTES_REQUIRES(n < 1000 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= n && cerastes_forall(kept, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].c = 1; i = i + 1; }
}
