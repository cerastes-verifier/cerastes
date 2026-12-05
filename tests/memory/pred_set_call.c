// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 item 4 (the call rows, each `permission`, and the ensures instance that comes back to the caller after a call)
// Pre-registered from record 0069 item 4, before any run; verifies in both modes: callers that hold the instance (from their own `requires`, and from a call's `ensures`) call `cell_set` twice in a row; the call rows (held, non-null, liveness cell) pass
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

void set_twice(struct cell *c, int a, int b)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  cell_set(c, a);
  cell_set(c, b);
}

int main(void)
{
  struct cell *c = create_cell();
  set_twice(c, 1, 2);
  cell_dispose(c);
  return 0;
}
