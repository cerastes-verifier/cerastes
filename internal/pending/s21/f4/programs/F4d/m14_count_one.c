#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int f(size_t n)
    CERASTES_REQUIRES(n == 1)
{
  struct buf s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(s.data);
    s.data = (int *)malloc(n * sizeof(int));
    s.n = i;
    i = i + 1;
  }
  free(s.data);
  s.data = NULL;
  return 0;
}
