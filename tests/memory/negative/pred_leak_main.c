// expect: error leak @ L44
// mode: c23, c++20
// twin: tests/memory/pred_create_dispose.c
// Pins: 0069 item 7: `main` has no `ensures`, so the exemption is `false` and a held instance is reported
// Pre-registered from record 0069 item 7, before any run; one error: `leak` at `main`'s closing brace: the second cell is never disposed (main's end is a leak site as any function's: question 123); UNSURE: the line (the return or the closing brace)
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
  cell_dispose(c1);
  (void)c2;
  return 0;
}  // <- here
