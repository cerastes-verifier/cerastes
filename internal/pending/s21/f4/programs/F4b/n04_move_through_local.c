// n04_move_through_local.c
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
  s.data = (int *)malloc(sizeof(int));
  if (s.data != NULL) {
    *s.data = 1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int *tmp = (int *)malloc(sizeof(int));
    free(tmp);
    int *d = s.data;
    s.data = NULL;
    struct buf u = { NULL, 0 };
    u.data = d;
    u.n = i;
    free(s.data);
    s.data = u.data;
    u.data = NULL;
    s.n = u.n;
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
