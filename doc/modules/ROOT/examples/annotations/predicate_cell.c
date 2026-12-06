// expect: verified
// expect: native-ok
// mode: c23, c++20
// A predicate that owns one allocation, a getter that names the value inside it, and the functions of VeriFast's cell.c.
#include <cerastes.h>
#include <stdlib.h>

// tag::predicate[]
struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}
// end::predicate[]

// tag::getter[]
CERASTES_PURE int cell_value(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);
}
// end::getter[]

// tag::fold[]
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
// end::fold[]

// tag::unfold[]
void cell_set(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c) && cell_value(c) == v)
{
  CERASTES_UNFOLD(cell(c));
  c->x = v;
  CERASTES_FOLD(cell(c));
}
// end::unfold[]

// tag::old_value[]
void cell_inc(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c) && 0 <= cell_value(c) && cell_value(c) <= 1000 && 0 <= v && v <= 1000)
    CERASTES_ENSURES(cell(c) && cell_value(c) == cerastes_old_value(cell_value(c)) + v)
{
  CERASTES_UNFOLD(cell(c));
  c->x += v;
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
// end::old_value[]

// tag::dispose[]
void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}
// end::dispose[]

// tag::main[]
int main(void)
{
  struct cell *c = create_cell();
  cell_set(c, 5);
  cell_inc(c, 3);
  int v = cell_get(c);
  CERASTES_CHECK(v == 8);
  (void)v;
  cell_dispose(c);
  return 0;
}
// end::main[]
