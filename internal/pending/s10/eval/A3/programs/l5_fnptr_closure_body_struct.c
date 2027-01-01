#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

typedef void fill_fn(struct buf *b)
    CERASTES_REQUIRES(cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*b));

void fill(struct buf *b)
    CERASTES_REQUIRES(cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*b))
{
  if (b->data == NULL) {
    b->data = (int *)malloc(sizeof(int));
    if (b->data != NULL) {
      *b->data = 0;
    }
  }
}

void run(fill_fn *f)
    CERASTES_REQUIRES(f != NULL)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct buf b;
    b.data = NULL;
    b.n = 0;
    f(&b);
    i = i + 1;
  }
}

int main(void)
{
  run(fill);
  return 0;
}
