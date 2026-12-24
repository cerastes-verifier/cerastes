// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 20: a read of a variable that lives in memory (a global, a local whose address is taken, a global pointer as the instance's argument) as an argument; the last three lines of `main` are the two pins of record 0069 item 4 that this lifts
// Pre-registered from record 0076 item 20 before Part A's code (session 6); an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int cell_val(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);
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
    CERASTES_REQUIRES(cell(c) && -1000 <= v && v <= 1000)
    CERASTES_ENSURES(cell(c) && cell_val(c) == v)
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

int limit;
struct cell *g;

int main(void)
{
  struct cell *c = create_cell();
  limit = 5;
  cell_set(c, limit);
  CERASTES_CHECK(cell_val(c) == 5);
  int k = 6;
  int *pk = &k;
  *pk = 7;
  cell_set(c, k);
  CERASTES_CHECK(cell_val(c) == 7);
  struct cell *d = c;
  struct cell **pd = &d;
  cell_set(d, 1);
  CERASTES_CHECK(cell_val(c) == 1);
  if (pd == NULL) {
    abort();
  }
  g = c;
  cell_dispose(g);
  return 0;
}
