// r40_inner_loop.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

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
    if (s.data == NULL) {
      s.data = (int *)malloc(sizeof(int));
    }
    if (s.data != NULL) {
      int j = 0;
      CERASTES_INVARIANT(0 <= j && j <= 2)
      CERASTES_DECREASES(2 - j)
      while (j < 2) {
        *s.data = j;
        j = j + 1;
      }
      *s.data = 1;
    }
    s.n = i;
    i = i + 1;
  }
  int r = 0;
  if (s.data != NULL) {
    r = *s.data;
  }
  free(s.data);
  s.data = NULL;
  return r;
}
