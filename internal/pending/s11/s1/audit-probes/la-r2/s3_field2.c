// Audit LA-r2 scratch probe (not a test): doc/modules/ROOT/examples/memory/owning_field_local.c with a loop over a heap int array in main, before the call that takes the struct with the owning field
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int len;
};

void buf_init(struct buf *b CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*b))
{
  b->data = NULL;
  b->len = 0;
}

void buf_put(struct buf *b, int v)
    CERASTES_REQUIRES(cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*b))
{
  free(b->data);
  b->data = (int *)malloc(sizeof(int));
  if (b->data != NULL) {
    *b->data = v;
  }
}

int main(void)
{
  struct buf s;
  buf_init(&s);
  int n = 3;
  int *a = (int *)malloc(n * sizeof(int));
  if (a != NULL) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) { a[i] = i; i++; }
  }
  free(a);
  buf_put(&s, 1);
  free(s.data);
  return 0;
}
