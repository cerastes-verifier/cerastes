// n11_compound_literal.c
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
    if (i == 0) {
      free(s.data);
      s = (struct buf){ w.data, 1 };
      w.data = NULL;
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
  free(w.data);
  w.data = NULL;
  return r;
}
