#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct buf { int *data CERASTES_OWNING; int n; };

void dispose(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
{
  free(p->data);
  free(p);
}
int main(void)
{
  struct buf *b = (struct buf *)malloc(sizeof(struct buf));
  if (b == NULL) {
    return 0;
  }
  b->n = 0;
  dispose(b);
  return 0;
}
