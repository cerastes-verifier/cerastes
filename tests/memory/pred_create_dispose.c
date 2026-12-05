// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 items 4 to 7 (VeriFast's cell.c without values: create, set, dispose, main): an instance in an `ensures` of a function with a body and in the `requires` and `ensures` of others; the caller holds the liveness cell beside each instance (item 5), so the arguments' own liveness rows hold
// Pre-registered from record 0069 item 4, 6 and 7, before any run; verifies in both modes: `create_cell` returns an instance (the return rows of item 4: held, non-null, liveness cell), `cell_set` and `cell_dispose` take one (the call rows), nothing leaks (item 7's rows hold)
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

int main(void)
{
  struct cell *c1 = create_cell();
  struct cell *c2 = create_cell();
  cell_set(c1, 5);
  cell_set(c2, 10);
  cell_dispose(c1);
  cell_dispose(c2);
  return 0;
}
