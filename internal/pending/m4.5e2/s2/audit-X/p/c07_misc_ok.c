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
int cnt(struct P *)
{
  return 0;
}
void ext(struct P *q)
    CERASTES_REQUIRES(cerastes_live(q))
    CERASTES_ENSURES(cerastes_live(q));
void rec(struct P *q, int n)
    CERASTES_REQUIRES(cerastes_live(q) && 0 <= n)
    CERASTES_ENSURES(cerastes_live(q))
    CERASTES_DECREASES(n)
{
  if (n > 0) {
    rec(q, n - 1);
  }
}
int f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int z = cnt(&p[0]) % 2 + p[0].x % 2;
  ext(&p[n - 1]);
  rec(p, 3);
  return z;
}
