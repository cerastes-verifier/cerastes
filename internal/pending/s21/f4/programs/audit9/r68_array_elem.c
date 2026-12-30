// r68_array_elem.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int f(void)
{
  struct buf a[2] = { { NULL, 0 }, { NULL, 0 } };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a[1].data == NULL) {
      a[1].data = (int *)malloc(sizeof(int));
      if (a[1].data != NULL) {
        *a[1].data = i;
      }
    }
    a[0].n = i;
    i = i + 1;
  }
  int r = 0;
  if (a[1].data != NULL) {
    r = *a[1].data;
  }
  free(a[1].data);
  a[1].data = NULL;
  return r;
}
