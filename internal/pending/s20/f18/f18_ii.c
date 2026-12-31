// F18 (ii): a pure application over a pointer into an array of structures, in a loop invariant.
#include <cerastes.h>
struct s { int x; int y; };
CERASTES_PURE int getx(struct s *p)
    CERASTES_REQUIRES(cerastes_reads(p->x))
{
  return p->x;
}
int f(void)
{
  struct s v[3] = {{1, 2}, {3, 4}, {5, 6}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && getx(&v[0]) == 1)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return 0;
}
