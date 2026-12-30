// n12_global_move.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

static struct buf g;

int f(void)
{
  struct buf w = { NULL, 0 };
  w.data = (int *)malloc(sizeof(int));
  if (w.data != NULL) {
    *w.data = 1;
  }
  g = w;
  w.data = NULL;
  struct buf s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int *tmp = (int *)malloc(sizeof(int));
    free(tmp);
    if (i == 0) {
      free(s.data);
      s = g;
      g.data = NULL;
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
