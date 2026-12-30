// F18 (iv-b): a loop that frames a structure local with an owning member out and reaches its int member field otherwise.
#include <cerastes.h>
#include <stdlib.h>
struct s { int n; CERASTES_OWNING int *data; };
int f(void)
{
  struct s s = {3, NULL};
  s.data = (int *)malloc(sizeof(int));
  struct s t = {0, NULL};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    t.n = i;
    i++;
  }
  CERASTES_CHECK(s.n == 3);
  free(s.data);
  return 0;
}
