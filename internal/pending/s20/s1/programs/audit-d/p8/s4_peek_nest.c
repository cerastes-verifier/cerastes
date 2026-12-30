// right
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
int peek(const struct P *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0].x) { return p[0].x; }
void fill(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n) CERASTES_ENSURES(cerastes_owns_range(p, n)) { p[0].x = 4; }
void set(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { *p = 4; }
int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  int s = 0;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4)
  {
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
    while (i < 3) { v[i].x = 7; s = peek(v, 4); i++; }
    s = peek(v, 4);
    CERASTES_CHECK(s == 0);
    i++;
  }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
