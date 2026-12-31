// right: s = make() read after the loop (the page's sentence)
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};
int *mk1(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  int *p = (int *)malloc(sizeof(int));
  if (p != NULL) {
    *p = 4;
  }
  return p;
}

struct buf make(void)
    CERASTES_ENSURES(r, r.data == NULL || cerastes_owns_block(r.data))
{
  struct buf b = { NULL, 0 };
  b.data = mk1();
  return b;
}

int main(void)
{
  struct buf s = { NULL, 0 };
  int i = 0;
  int r = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(s.data);
    s.data = NULL;
    s = make();
    i = i + 1;
  }
  if (s.data != NULL) {
    r = *s.data;
  }
  free(s.data);
  s.data = NULL;
  return r * 0;
}
