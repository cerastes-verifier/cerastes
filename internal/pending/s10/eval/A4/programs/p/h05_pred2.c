#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cellp(struct cell *c, int full)
{
  return full == 0 || cerastes_owns_block(c);
}

struct cell *make(void)
    CERASTES_ENSURES(r, cellp(r, 0))
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 0;
  CERASTES_FOLD(cellp(c, 1));
  CERASTES_FOLD(cellp(c, 0));
  return c;
}

int main(void)
{
  struct cell *c = make();
  CERASTES_UNFOLD(cellp(c, 0));
  return 0;
}
