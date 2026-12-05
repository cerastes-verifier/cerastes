// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 item 7: `forperm x: Ref [P(x)] :: x == c1 || ...` exempts the ensures instances only, in any order; a function that disposes what it holds ends with nothing held
// Pre-registered from record 0069 item 7, before any run; verifies in both modes: a held instance that an `ensures` instance hands back (the exemption of item 7's row is the disjunction `x == a` over the ensures instances) or that a callee consumes; none is a leak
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

void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}

void keep(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  (void)c;
}

void keep_both(struct cell *c1, struct cell *c2)
    CERASTES_REQUIRES(cell(c1) && cell(c2))
    CERASTES_ENSURES(cell(c2) && cell(c1))
{
  (void)c1;
  (void)c2;
}

void consume(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  cell_dispose(c);
}

int main(void)
{
  struct cell *c1 = create_cell();
  struct cell *c2 = create_cell();
  keep(c1);
  keep_both(c1, c2);
  consume(c1);
  consume(c2);
  return 0;
}
