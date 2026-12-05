// expect: rejected cerastes-unsupported_expression @ L78
// expect: rejected cerastes-unsupported_expression @ L79
// expect: rejected cerastes-unsupported_expression @ L89
// expect: rejected cerastes-unsupported_expression @ L99
// expect: rejected cerastes-unsupported_expression @ L109
// expect: rejected cerastes-unsupported_expression @ L116
// mode: c23, c++20
// twin: tests/memory/pred_set_call.c
// Pins: 0069 item 4 (home M4.5f2: a call of an instance-holding function that is not a statement of its own; audit A should-fix 1: the encoder admitted the right side of an assignment nested in an expression, or to a global or static local, and only the checker stopped them): the six calls of the file, one error each
// Pre-registered from record 0069 item 4 and audit A should-fix 1, before any run; item 4's stand-alone rule where the call is the right side of an assignment that is itself part of an expression, or the target is not an automatic local: `unsupported_expression` at each call (UNSURE: the line of a call written over two lines is the line of its name); the auditor's c9 (0028 item 13's unsequenced case), c9c, c9d, c16 and c6
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PREDICATE bool icell(int *p)
{
  return cerastes_owns_block(p);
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

int cell_get(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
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

int two(int a, int b)
{
  return a + b;
}

int g;

void two_assigned_calls(void)
{
  struct cell *c = create_cell();
  int y = 0;
  int z = 0;
  int r = two(y = cell_get(c),  // <- here
              z = cell_get(c));  // <- here
  if (y < z || r < 0) { abort(); }
  cell_dispose(c);
}

void chained_assignment(void)
{
  struct cell *c = create_cell();
  int y = 0;
  int z = 0;
  z = y = cell_get(c);  // <- here
  if (z < y) { abort(); }
  (void)z;
  cell_dispose(c);
}

void assignment_in_condition(void)
{
  struct cell *c = create_cell();
  int y = 0;
  if ((y = cell_get(c)) == 0) {  // <- here
    y = 1 + y;
  }
  cell_dispose(c);
}

void static_local_target(void)
{
  struct cell *c = create_cell();
  static int s;
  s = cell_get(c); if (s < 0) { abort(); }  // <- here
  cell_dispose(c);
}

void global_target(void)
{
  struct cell *c = create_cell();
  g = cell_get(c);  // <- here
  cell_dispose(c);
}
