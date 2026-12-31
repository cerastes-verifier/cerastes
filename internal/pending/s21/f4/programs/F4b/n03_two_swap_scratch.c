// n03_two_swap_scratch.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int f(void)
{
  struct buf a = { NULL, 0 };
  a.data = (int *)malloc(sizeof(int));
  if (a.data != NULL) {
    *a.data = 1;
  }
  struct buf b = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int *tmp = (int *)malloc(sizeof(int));
    free(tmp);
    struct buf t = a;
    a = b;
    b = t;
    t.data = NULL;
    a.n = i;
    i = i + 1;
  }
  struct buf s = b;
  b.data = NULL;
  int r = 0;
  if (s.data != NULL) {
    r = *s.data;
  }
  free(s.data);
  s.data = NULL;
  free(a.data);
  a.data = NULL;
  return r;
}
