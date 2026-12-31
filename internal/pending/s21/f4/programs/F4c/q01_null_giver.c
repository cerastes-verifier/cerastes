// Right, and every iteration after the first gets past the last store: `none` always returns null.
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

CERASTES_REF_TO_UNINIT int *none(void)
    CERASTES_ENSURES(r, r == NULL)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  return NULL;
}

int main(void)
{
  struct buf s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (s.data != NULL) {
      s.n = *s.data;
      free(s.data);
      s.data = NULL;
    }
    if (i == 0) {
      s.data = (int *)malloc(sizeof(int));
      if (s.data != NULL) {
        *s.data = 1;
      }
      i = i + 1;
      continue;
    }
    s.data = none();
    i = i + 1;
  }
  free(s.data);
  s.data = NULL;
  return 0;
}
