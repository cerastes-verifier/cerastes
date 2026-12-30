// w12_uaf_after.c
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
  int *q = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(s.data);
    s.data = (int *)malloc(sizeof(int));
    s.n = i;
    q = s.data;
    i = i + 1;
  }
  int r = 0;
  free(s.data);
  s.data = NULL;
  if (q != NULL) {
    *q = 1;
  }
  free(s.data);
  s.data = NULL;

  return r;
}
