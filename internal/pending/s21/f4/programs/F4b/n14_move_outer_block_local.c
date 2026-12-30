// n14_move_outer_block_local.c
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
    struct buf t = { NULL, 0 };
    t.data = (int *)malloc(sizeof(int));
    if (t.data != NULL) {
      *t.data = i;
    }
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 1)
    CERASTES_DECREASES(1 - j)
    while (j < 1) {
      int *tmp = (int *)malloc(sizeof(int));
      free(tmp);
      if (j == 0) {
        free(s.data);
        s = t;
        t.data = NULL;
      }
      s.n = j;
      j = j + 1;
    }
    free(t.data);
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
