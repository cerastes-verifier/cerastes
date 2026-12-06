// expect: verified
// expect: native-ok
// mode: c23, c++20
// The same program, fixed: the member is written before the fold.
// tag::source[]
#include <cerastes.h>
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
// end::source[]

int main(void)
{
  struct cell *c = create_cell();
  CERASTES_UNFOLD(cell(c));
  free(c);
  return 0;
}
