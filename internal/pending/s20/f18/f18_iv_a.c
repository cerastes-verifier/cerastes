// F18 (iv-a): a loop that frames a structure local out and writes the same int member of another object.
#include <cerastes.h>
#include <stddef.h>
struct s { int n; int *data; };
int f(void)
{
  struct s s = {3, NULL};
  struct s t = {0, NULL};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    t.n = i;
    i++;
  }
  CERASTES_CHECK(s.n == 3);
  return 0;
}
