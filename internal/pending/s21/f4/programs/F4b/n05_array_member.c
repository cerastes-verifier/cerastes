// n05_array_member.c
#include <cerastes.h>
#include <stdlib.h>

struct arr {
  int a[2];
};
struct buf {
  struct arr *data CERASTES_OWNING;
  int n;
};

int f(void)
{
  struct buf w = { NULL, 0 };
  w.data = (struct arr *)malloc(sizeof(struct arr));
  if (w.data != NULL) {
    w.data->a[0] = 1;
    w.data->a[1] = 2;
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
      s = w;
      w.data = NULL;
    }
    s.n = i;
    i = i + 1;
  }
  int r = 0;
  if (s.data != NULL) {
    r = s.data->a[1];
  }
  free(s.data);
  s.data = NULL;
  free(w.data);
  w.data = NULL;
  return r;
}
