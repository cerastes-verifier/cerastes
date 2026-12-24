// expect: error check @ L82
// mode: c23, c++20
// twin: tests/memory/pred_arg_member.c
// Pins: record 0076 item 20: the value the callee got is the one `p->v` held at the call, not a later one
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

struct wrap {
  struct pos at;
};

int main(void)
{
  struct cell *c = create_cell();
  struct pos q;
  q.v = 3;
  cell_set(c, q.v);
  CERASTES_CHECK(cell_val(c) == 3);
  struct wrap w;
  w.at.v = 4;
  cell_set(c, w.at.v);
  CERASTES_CHECK(cell_val(c) == 4);
  struct pos *p = (struct pos *)malloc(sizeof(struct pos));
  if (p == NULL) {
    abort();
  }
  p->v = 5;
  cell_set(c, p->v);
  CERASTES_CHECK(cell_val(c) == 5);
  cell_set(c, (*p).v + 1);
  CERASTES_CHECK(cell_val(c) == 6);
  p->v = 9;
  CERASTES_CHECK(cell_val(c) == 9);  // <- here
  free(p);
  cell_dispose(c);
  return 0;
}
