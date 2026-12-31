#include <cerastes.h>
#include <stdlib.h>

union u {
  int *data CERASTES_OWNING;
  long x;
};

int f(void)
{
  union u s = { NULL };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.data = (int *)malloc(sizeof(int));
    s.x = 0;
    i = i + 1;
  }
  return 0;
}
