#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct cell { int x; };
CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}
CERASTES_PURE int get(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);
}
static void set5(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  c->x = 5;
  CERASTES_FOLD(cell(c));
}
int idx(void)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    return 0;
  }
  c->x = 1;
  CERASTES_FOLD(cell(c));
  CERASTES_CHECK(get(c) == 1);
  set5(c);
  CERASTES_CHECK(get(c) == 1);
  CERASTES_UNFOLD(cell(c));
  int r = c->x;
  free(c);
  return r;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx()];
}
