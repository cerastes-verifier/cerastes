// F18 (i-a): a loop invariant that reads an element of a member array of an allocated structure.
#include <cerastes.h>
#include <stdlib.h>
struct s { int v[4]; int n; };
int f(void)
{
  struct s *p = (struct s *)malloc(sizeof(struct s));
  if (p == NULL) {
    return 0;
  }
  p->v[0] = 1;
  p->n = 4;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && p->v[0] == 1)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i++;
  }
  CERASTES_CHECK(p->v[0] == 1);
  free(p);
  return 0;
}
