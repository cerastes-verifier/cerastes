#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

void fill(struct buf *b)
    CERASTES_REQUIRES(cerastes_owns(*b) && b->data == NULL)
    CERASTES_ENSURES(cerastes_owns(*b))
{
  b->data = (int *)malloc(sizeof(int));
  if (b->data != NULL) {
    *b->data = 1;
  }
  b->n = 1;
}

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct buf s;
    s.data = NULL;
    s.n = 0;
    fill(&s);
    i++;
  }
  return 0;
}
