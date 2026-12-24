// expect: rejected cerastes-unsupported_declaration @ L77
// expect: rejected cerastes-unsupported_declaration @ L85
// mode: c23, c++20
// twin: tests/memory/pred_arg_positions.c
// Pins: record 0076 item 20: the local made for the argument stands before the declaration it rewrites, so a variable read in its own initializer is still refused, as in any declaration (`x->next` and `k + 1`)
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

struct node {
  struct node *next;
};

struct node *after([[maybe_unused]] struct cell *l, [[maybe_unused]] struct node *n)
    CERASTES_REQUIRES(cell(l))
    CERASTES_ENSURES(r, cell(l) && r == NULL)
{
  return NULL;
}

int cell_take(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c) && -1000 <= v && v <= 1000)
    CERASTES_ENSURES(r, cell(c) && r == v)
{
  cell_set(c, v);
  return v;
}

void own_pointer(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  struct node *x = after(c, x->next);  // <- here
  (void)x;
}

void own_integer(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  int k = cell_take(c, k + 1);  // <- here
  (void)k;
}
