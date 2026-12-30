// m05_function_pointer
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

static int *made(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  int *p = (int *)malloc(sizeof(int));
  if (p != NULL) {
    *p = 3;
  }
  return p;
}
typedef int *maker(void) CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));

int f(void)
{
  struct buf s = { NULL, 0 };
  maker *mk = made;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int *x = (int *)malloc(sizeof(int));
    free(x);
    if (s.data == NULL) {
      s.data = mk();
      s.n = i;
    }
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
