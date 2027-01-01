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

void f(void)
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c != NULL) {
    c->x = 0;
    CERASTES_FOLD(cell(c));
  }
}
int main(void)
{
  f();
  return 0;
}
