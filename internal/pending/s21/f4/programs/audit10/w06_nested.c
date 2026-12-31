// w06_nested.c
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
  int r0 = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      free(s.data);
      s.data = (int *)malloc(sizeof(int));
      s.n = j;
      j = j + 1;
    }
    if (s.data != NULL) {
      r0 = *s.data;
    }
    i = i + 1;
  }
  int r = 0;
  r = r0;
  free(s.data);
  s.data = NULL;

  return r;
}
