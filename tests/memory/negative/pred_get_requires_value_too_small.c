// expect: error precondition @ L66
// mode: c23, c++20
// twin: tests/memory/pred_get_requires.c
// Pins: 0069 item 8 (the value clause at a call): the caller holds the instance (the framing row passes) but its value is 0
// Pre-registered from record 0069 item 8, before any run; one error: `precondition` at the call (the clause `cell_value(c) > 0` fails; the framing row before it passes)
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
  cell_set(c, 0);
  int t = cell_take_positive(c);  // <- here
  (void)t;
  cell_dispose(c);
  return 0;
}
