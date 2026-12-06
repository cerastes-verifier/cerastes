// expect: error uninitialized @ L23
// mode: c23, c++20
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
