// w03_copy_then_read.c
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
    free(s.data);
    s.data = (int *)malloc(sizeof(int));
    s.n = i;
    i = i + 1;
  }
  int r = 0;
  struct buf c = s;
  s.data = NULL;
  if (c.data != NULL) {
    r = *c.data;
  }
  free(c.data);
  c.data = NULL;
  free(s.data);
  s.data = NULL;

  return r;
}
