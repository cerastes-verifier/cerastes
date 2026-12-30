// n06_inner_loop_move.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int f(void)
{
  struct buf w = { NULL, 0 };
  w.data = (int *)malloc(sizeof(int));
  if (w.data != NULL) {
    *w.data = 1;
  }
  struct buf s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int *tmp = (int *)malloc(sizeof(int));
    free(tmp);
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 1)
    CERASTES_DECREASES(1 - j)
    while (j < 1) {
      if (i == 0) {
        free(s.data);
        s = w;
        w.data = NULL;
      }
      s.n = j;
      j = j + 1;
    }
    i = i + 1;
  }
  int r = 0;
  if (s.data != NULL) {
    r = *s.data;
  }
  free(s.data);
  s.data = NULL;
  free(w.data);
  w.data = NULL;
  return r;
}
