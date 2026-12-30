// F18 (ii-b): a pure application over a pointer into an array of structures, in a loop invariant.
#include <cerastes.h>
struct s { int x; int y; };
CERASTES_PURE int get(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return *p;
}
int f(void)
{
  struct s v[3] = {{1, 2}, {3, 4}, {5, 6}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && get(&v[0].x) == 1)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return v[1].y - v[1].y;
}
