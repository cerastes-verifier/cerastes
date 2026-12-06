// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 item 8 (a getter in the ensures of a function with a body, at calls and returns): `cell_value(c)` states the value inside `cell(c)`; `cell_get` keeps it with `cerastes_old_value` (no keep fact: item 8), so the caller learns the value through the calls
// Pre-registered from record 0069 items 8 and 10, before any run; verifies in both modes: create gives 0, set gives v, get returns the entry value and leaves it (the three checks in main); the getter's definition check passes (a read under the unfolding is a ghost value)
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

int cell_get(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(r, cell(c) && r == cerastes_old_value(cell_value(c)) && cell_value(c) == r)
{
  CERASTES_UNFOLD(cell(c));
  int v = c->x;
  CERASTES_FOLD(cell(c));
  return v;
}

void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}

int main(void)
{
  struct cell *c = create_cell();
  int u = cell_get(c);
  CERASTES_CHECK(u == 0);
  cell_set(c, 5);
  int v = cell_get(c);
  CERASTES_CHECK(v == 5);
  cell_set(c, 7);
  int w = cell_get(c);
  CERASTES_CHECK(w == 7);
  (void)u;
  (void)v;
  (void)w;
  cell_dispose(c);
  return 0;
}
