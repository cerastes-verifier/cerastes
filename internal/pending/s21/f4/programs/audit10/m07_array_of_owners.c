// m07_array_of_owners
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int f(void)
{
  struct buf a[2] = { { NULL, 0 }, { NULL, 0 } };
  struct buf t = { NULL, 0 };
  t.data = (int *)malloc(sizeof(int));
  if (t.data != NULL) {
    *t.data = 9;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int *x = (int *)malloc(sizeof(int));
    free(x);
    if (a[0].data == NULL) {
      a[0].data = t.data;
      a[0].n = i;
      t.data = NULL;
    }
    i = i + 1;
  }
  int r = 0;
  if (a[0].data != NULL) {
    r = *a[0].data;
  }
  free(a[0].data);
  a[0].data = NULL;
  free(t.data);
  t.data = NULL;
  return r;
}
