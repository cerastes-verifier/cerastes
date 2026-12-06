// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 item 8 (a getter in the `requires` of a function with a body and at its calls): the callee needs a positive value; the caller sets 3 first
// Pre-registered from record 0069 item 8, before any run; verifies in both modes: the framing row (the caller holds `cell(c)`) and the value clause `cell_value(c) > 0` at the call; in the callee the getter's guard is true (the instance is in the requires), so `r > 0` follows from the unfolded field
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int cell_value(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);
}

struct cell *create_cell(void)
    CERASTES_ENSURES(r, cell(r) && cell_value(r) == 0)
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 0;
  CERASTES_FOLD(cell(c));
  return c;
}

void cell_set(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c) && cell_value(c) == v)
{
  CERASTES_UNFOLD(cell(c));
  c->x = v;
  CERASTES_FOLD(cell(c));
}

void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}

int cell_take_positive(struct cell *c)
    CERASTES_REQUIRES(cell(c) && cell_value(c) > 0)
    CERASTES_ENSURES(r, cell(c) && r > 0 && r == cerastes_old_value(cell_value(c)) && cell_value(c) == r)
{
  CERASTES_UNFOLD(cell(c));
  int v = c->x;
  CERASTES_FOLD(cell(c));
  return v;
}

int main(void)
{
  struct cell *c = create_cell();
  cell_set(c, 3);
  int t = cell_take_positive(c);
  CERASTES_CHECK(t == 3);
  (void)t;
  cell_dispose(c);
  return 0;
}
