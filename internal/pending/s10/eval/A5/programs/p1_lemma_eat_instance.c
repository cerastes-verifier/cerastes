#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_LEMMA(void cell_eat(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
})

int main(void)
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    return 0;
  }
  c->x = 1;
  CERASTES_FOLD(cell(c));
  CERASTES_GHOST(cell_eat(c));
  return 0;
}
