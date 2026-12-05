// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 item 4 (the return rows for an `ensures` that names a parameter's entry value and the result: held for each instance, `a != b` per pair)
// Pre-registered from record 0069 item 4, before any run; verifies in both modes: an `ensures` with the instance of a parameter and the instance of the result (a fresh cell), so the return row `a != b` holds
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

void cell_set(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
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

struct cell *companion(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(r, cell(c) && cell(r))
{
  (void)c;
  struct cell *d = create_cell();
  return d;
}

int main(void)
{
  struct cell *c = create_cell();
  struct cell *d = companion(c);
  cell_dispose(c);
  cell_dispose(d);
  return 0;
}
