// w21
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int f(void)
{
  struct buf s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(s.data);
    s.data = (int *)malloc(sizeof(int));
    s.n = i;
    i = i + 1;
  }
  int r = 0;
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= 2)
  CERASTES_DECREASES(2 - j)
  while (j < 2) {
    if (s.data != NULL) {
      r = *s.data;
    }
    s.n = j;
    j = j + 1;
  }
  free(s.data);
  s.data = NULL;
  return r;
}
