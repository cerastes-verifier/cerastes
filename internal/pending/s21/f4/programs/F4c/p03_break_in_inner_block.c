#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int f(void)
{
  struct buf s = { NULL, 0 };
  int r = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (s.data == NULL || i < 3))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (s.data != NULL) {
      r = *s.data;
    }
    free(s.data);
    s.data = (int *)malloc(sizeof(int));
    s.n = i;
    {
      if (s.n == i) {
        break;
      }
    }
    i = i + 1;
  }
  free(s.data);
  s.data = NULL;
  return r - r;
}
