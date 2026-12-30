// r51_array_member_elems.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct ar {
  int v[3];
  int k;
};
struct buf {
  struct ar *data CERASTES_OWNING;
  int n;
};

int f(void)
{
  struct buf s = { NULL, 0 };
  struct ar w = { { 0, 0, 0 }, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct ar z = { { 1, 2, 3 }, 4 };
    if (s.data == NULL) {
      s.data = (struct ar *)malloc(sizeof(struct ar));
      if (s.data != NULL) {
        s.data->v[0] = 1;
        s.data->v[1] = 1;
        s.data->v[2] = 1;
        s.data->k = 1;
      }
    }
    w = z;
    s.n = i;
    i = i + 1;
  }
  int r = 0;
  if (s.data != NULL) {
    r = s.data->v[1];
  }
  free(s.data);
  s.data = NULL;
  return r;
}
