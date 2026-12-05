// expect: rejected cerastes-unsupported_expression @ L48
// mode: c23, c++20
// twin: tests/memory/pred_set_call.c
// Pins: 0069 item 4 (home M4.5f2: a call of an instance-holding function that is not a statement of its own): tag `unsupported_expression` at the call
// Pre-registered from record 0069 item 4, before any run; a call of a function whose contract holds an instance, as an operand of `+` (item 4's stand-alone rule); the tag is `unsupported_expression` at the call (item 4)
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

int take(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  (void)c;
  return 1;
}

int main(void)
{
  struct cell *c = create_cell();
  int v = 1 + take(c);  // <- here
  cell_dispose(c);
  return v;
}
