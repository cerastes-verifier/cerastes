// right: a callee without arguments fills the global's block
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};
static struct buf g;
static int k;

void fill(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_REQUIRES(g.data == NULL || cerastes_owns_block(g.data))
    CERASTES_ENSURES(cerastes_owns(g))
    CERASTES_ENSURES(g.data == NULL || cerastes_owns_block(g.data))
{
  if (g.data != NULL) {
    *g.data = 1;
  }
}

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (g.data != NULL) {
      k = *g.data;
    }
    free(g.data);
    g.data = (int *)malloc(sizeof(int));
    fill();
    i = i + 1;
  }
  free(g.data);
  g.data = NULL;
  return 0;
}
