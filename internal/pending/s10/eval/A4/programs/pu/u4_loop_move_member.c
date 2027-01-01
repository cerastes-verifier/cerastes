#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct cell { int x; };
struct buf { int *data CERASTES_OWNING; int n; };

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

struct cell *create_cell(void)
    CERASTES_ENSURES(r, cell(r))
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 0;
  CERASTES_FOLD(cell(c));
  return c;
}

void h(struct buf *b)
    CERASTES_REQUIRES(cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*b))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    int *t = b->data;
    b->data = NULL;
    (void)t;
    i++;
  }
}
int main(void)
{
  struct buf b;
  b.n = 0;
  b.data = (int *)malloc(sizeof(int));
  h(&b);
  free(b.data);
  return 0;
}
