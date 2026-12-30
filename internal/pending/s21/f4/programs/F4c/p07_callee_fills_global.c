#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

CERASTES_REF_TO_UNINIT int *gp;

void fill(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && (gp == NULL || cerastes_owns(*gp)))
    CERASTES_ENSURES(cerastes_owns(gp) && (gp == NULL || (cerastes_owns(*gp) && *gp == 1)))
{
  if (gp != NULL) {
    *gp = 1;
  }
}

int main(void)
{
  struct buf s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(s.data);
    s.data = (int *)malloc(sizeof(int));
    gp = s.data;
    fill();
    gp = NULL;
    s.n = i;
    i = i + 1;
  }
  int r = 0;
  if (s.data != NULL) {
    r = *s.data;
  }
  free(s.data);
  s.data = NULL;
  return r - r;
}
