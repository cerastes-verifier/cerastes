// F18 (i-b2): a loop invariant that reads an element of an allocated array of structures (count in a variable).
#include <cerastes.h>
#include <stdlib.h>
struct s { int x; int y; };
int f(void)
{
  size_t n = 3;
  struct s *a = (struct s *)malloc(n * sizeof(struct s));
  if (a == NULL) {
    return 0;
  }
  a[0].x = 1;
  a[0].y = 2;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && a[0].x == 1)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  CERASTES_CHECK(a[0].x == 1);
  free(a);
  return 0;
}
