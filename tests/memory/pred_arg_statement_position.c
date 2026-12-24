// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 20: the call as the unbraced body of an `if` and of an `else`, after a `case` and after a label: the argument is read where the call stands, under the branch's condition, not before the statement that holds it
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

struct pos {
  int v;
};

void forms(int k)
    CERASTES_REQUIRES(-100 <= k && k <= 100)
{
  struct cell *c = create_cell();
  struct pos *p = NULL;
  if (k > 0) {
    p = (struct pos *)malloc(sizeof(struct pos));
    if (p == NULL) {
      abort();
    }
    p->v = 5;
  }
  if (p != NULL)
    cell_set(c, p->v);
  if (p == NULL)
    cell_set(c, -k);
  else
    cell_set(c, p->v + 1);
  CERASTES_CHECK(cell_val(c) == (k > 0 ? 6 : -k));
  switch (k) {
  case 1:
    cell_set(c, p->v);
    CERASTES_CHECK(cell_val(c) == 5);
    break;
  default:
    break;
  }
  if (k > 50) {
    goto done;
  }
  cell_set(c, k);
done:
  cell_set(c, k + 1);
  CERASTES_CHECK(cell_val(c) == k + 1);
  cell_dispose(c);
  free(p);
}

int main(void)
{
  forms(1);
  forms(-1);
  return 0;
}
