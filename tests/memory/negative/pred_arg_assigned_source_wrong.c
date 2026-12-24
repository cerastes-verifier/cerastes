// expect: error check @ L76
// mode: c23, c++20
// twin: tests/memory/pred_arg_assigned_source.c
// Pins: record 0076 item 20: the value of `p->v` the callee got is the one before the statement
// Pre-registered from record 0076 item 20 before Part A's code (session 6); the program or its expectation was corrected after its first run (question 160)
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

struct pos *renew(struct cell *c, [[maybe_unused]] struct pos *old, int v)
    CERASTES_REQUIRES(cell(c) && -1000 <= v && v <= 1000)
    CERASTES_ENSURES(r, cell(c) && cell_val(c) == v && r == NULL)
{
  cell_set(c, v);
  return NULL;
}

int main(void)
{
  struct cell *c = create_cell();
  struct pos *p = (struct pos *)malloc(sizeof(struct pos));
  if (p == NULL) {
    abort();
  }
  p->v = 7;
  struct pos *keep = p;
  p = renew(c, p, p->v);
  CERASTES_CHECK(p == NULL);
  CERASTES_CHECK(cell_val(c) == 8);  // <- here
  free(keep);
  cell_dispose(c);
  return 0;
}
