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

void f(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && (i != 0 || cell(c)))
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    CERASTES_UNFOLD(cell(c));
    i++;
  }
}
int main(void)
{
  struct cell *c = create_cell();
  f(c);
  return 0;
}
