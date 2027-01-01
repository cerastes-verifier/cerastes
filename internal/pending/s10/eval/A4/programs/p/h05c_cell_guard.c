#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct cell {
  int x;
};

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

void maybe_keep(struct cell *c, int keep)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(keep == 0 || cell(c))
{
  (void)c;
  (void)keep;
}

int main(void)
{
  struct cell *c = create_cell();
  maybe_keep(c, 0);
  return 0;
}
